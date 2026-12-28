#include "Sandbox.h"

struct SandboxState Sandbox;

static cc_bool Sandbox_Matches(const struct SandboxItemStack* stack,
							   cc_uint16 itemId, cc_uint8 variant) {
	return stack->itemId == itemId && stack->variant == variant;
}

void Sandbox_Reset(void) {
	int i;
	for (i = 0; i < SANDBOX_INVENTORY_SLOTS; i++) {
		Sandbox.inventory[i].itemId = 0;
		Sandbox.inventory[i].count  = 0;
		Sandbox.inventory[i].variant = 0;
	}

	Sandbox.player.health     = 20;
	Sandbox.player.hunger     = 20;
	Sandbox.player.experience = 0;
	Sandbox.player.alive      = true;
	Sandbox.worldTicks        = 0;
	Sandbox.seed              = 0;
	Sandbox.selectedHotbar    = 0;
	Sandbox.mode              = SANDBOX_MODE_SURVIVAL;
	Sandbox.active            = false;
}

void Sandbox_Init(cc_uint32 seed, enum SandboxMode mode) {
	Sandbox_Reset();
	Sandbox.seed   = seed;
	Sandbox.mode   = mode == SANDBOX_MODE_CREATIVE
		? SANDBOX_MODE_CREATIVE : SANDBOX_MODE_SURVIVAL;
	Sandbox.active = true;
}

void Sandbox_Tick(void) {
	if (!Sandbox.active || !Sandbox.player.alive) return;
	Sandbox.worldTicks++;
}

cc_bool Sandbox_SelectHotbar(int slot) {
	if (slot < 0 || slot >= SANDBOX_HOTBAR_SLOTS) return false;
	Sandbox.selectedHotbar = (cc_uint8)slot;
	return true;
}

cc_uint16 Sandbox_CountItem(cc_uint16 itemId, cc_uint8 variant) {
	int i, total = 0;
	if (!itemId) return 0;

	for (i = 0; i < SANDBOX_INVENTORY_SLOTS; i++) {
		const struct SandboxItemStack* stack = &Sandbox.inventory[i];
		if (Sandbox_Matches(stack, itemId, variant)) total += stack->count;
	}
	return (cc_uint16)total;
}

cc_bool Sandbox_AddItem(cc_uint16 itemId, cc_uint8 variant, cc_uint16 count) {
	int i, remaining;
	int capacity = 0;

	if (!itemId || !count) return false;

	/* Preflight capacity so an unsuccessful add never partially mutates. */
	for (i = 0; i < SANDBOX_INVENTORY_SLOTS; i++) {
		const struct SandboxItemStack* stack = &Sandbox.inventory[i];
		if (Sandbox_Matches(stack, itemId, variant)) {
			capacity += SANDBOX_MAX_STACK - stack->count;
		} else if (!stack->itemId) {
			capacity += SANDBOX_MAX_STACK;
		}
	}
	if (capacity < count) return false;

	remaining = count;
	for (i = 0; i < SANDBOX_INVENTORY_SLOTS && remaining > 0; i++) {
		struct SandboxItemStack* stack = &Sandbox.inventory[i];
		int add;
		if (!Sandbox_Matches(stack, itemId, variant)) continue;
		add = SANDBOX_MAX_STACK - stack->count;
		if (add > remaining) add = remaining;
		stack->count = (cc_uint8)(stack->count + add);
		remaining -= add;
	}

	for (i = 0; i < SANDBOX_INVENTORY_SLOTS && remaining > 0; i++) {
		struct SandboxItemStack* stack = &Sandbox.inventory[i];
		int add;
		if (stack->itemId) continue;
		add = remaining > SANDBOX_MAX_STACK ? SANDBOX_MAX_STACK : remaining;
		stack->itemId = itemId;
		stack->variant = variant;
		stack->count = (cc_uint8)add;
		remaining -= add;
	}
	return remaining == 0;
}

cc_bool Sandbox_RemoveItem(cc_uint16 itemId, cc_uint8 variant, cc_uint16 count) {
	int i, remaining;
	if (!itemId || !count || Sandbox_CountItem(itemId, variant) < count) return false;

	remaining = count;
	for (i = 0; i < SANDBOX_INVENTORY_SLOTS && remaining > 0; i++) {
		struct SandboxItemStack* stack = &Sandbox.inventory[i];
		int remove;
		if (!Sandbox_Matches(stack, itemId, variant)) continue;
		remove = stack->count < remaining ? stack->count : remaining;
		stack->count = (cc_uint8)(stack->count - remove);
		remaining -= remove;
		if (!stack->count) {
			stack->itemId = 0;
			stack->variant = 0;
		}
	}
	return remaining == 0;
}
