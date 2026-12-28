#include "Sandbox.h"
#include "Game.h"
#include "Funcs.h"

struct SandboxState Sandbox;

static const struct SandboxItemDef sandboxItems[] = {
	{ "Wood Log",          64, true  },
	{ "Wood Planks",       64, true  },
	{ "Stick",             64, false },
	{ "Crafting Table",    64, true  },
	{ "Cobblestone",       64, true  },
	{ "Stone",             64, true  },
	{ "Coal",              64, false },
	{ "Iron Ore",          64, true  },
	{ "Iron Ingot",        64, false },
	{ "Ice Crystal",       64, false },
	{ "Icicle",            64, true  },
	{ "Brittle Ice",       64, true  },
	{ "Packed Ice Bricks", 64, true  },
	{ "Snow Bricks",       64, true  },
	{ "Calcite",           64, true  },
	{ "Ice Ball",          16, false },
	{ "Wooden Pickaxe",     1, false },
	{ "Berry",             64, false }
};

/* Recipes use a fixed 3x3 grid. Zero means an empty crafting cell. */
static const struct SandboxRecipe sandboxRecipes[] = {
	{
		"Wood planks",
		{ 0, 0, 0,
		  0, SANDBOX_ITEM_WOOD_LOG, 0,
		  0, 0, 0 },
		SANDBOX_ITEM_WOOD_PLANKS, 4
	},
	{
		"Sticks",
		{ 0, SANDBOX_ITEM_WOOD_PLANKS, 0,
		  0, SANDBOX_ITEM_WOOD_PLANKS, 0,
		  0, 0, 0 },
		SANDBOX_ITEM_STICK, 4
	},
	{
		"Crafting table",
		{ SANDBOX_ITEM_WOOD_PLANKS, SANDBOX_ITEM_WOOD_PLANKS, 0,
		  SANDBOX_ITEM_WOOD_PLANKS, SANDBOX_ITEM_WOOD_PLANKS, 0,
		  0, 0, 0 },
		SANDBOX_ITEM_CRAFTING_TABLE, 1
	}
};

static struct ScheduledTask2 sandboxTickTask;

const struct SandboxItemDef* Sandbox_GetItemDef(cc_uint16 itemId) {
	if (itemId == SANDBOX_ITEM_NONE || itemId >= SANDBOX_ITEM_COUNT) return NULL;
	return &sandboxItems[itemId - 1];
}

int Sandbox_GetItemCount(void) {
	return Array_Elems(sandboxItems);
}

static cc_bool Sandbox_Matches(const struct SandboxItemStack* stack,
							   cc_uint16 itemId, cc_uint8 variant) {
	return stack->itemId == itemId && stack->variant == variant;
}

static cc_bool Sandbox_CanAddItem(cc_uint16 itemId, cc_uint8 variant, cc_uint16 count) {
	const struct SandboxItemDef* def = Sandbox_GetItemDef(itemId);
	int i, capacity = 0;
	if (!def || !count) return false;

	for (i = 0; i < SANDBOX_INVENTORY_SLOTS; i++) {
		const struct SandboxItemStack* stack = &Sandbox.inventory[i];
		if (Sandbox_Matches(stack, itemId, variant)) {
			capacity += def->maxStack - stack->count;
		} else if (!stack->itemId) {
			capacity += def->maxStack;
		}
	}
	return capacity >= count;
}

void Sandbox_Reset(void) {
	int i;
	for (i = 0; i < SANDBOX_INVENTORY_SLOTS; i++) {
		Sandbox.inventory[i].itemId = 0;
		Sandbox.inventory[i].count = 0;
		Sandbox.inventory[i].variant = 0;
	}
	for (i = 0; i < SANDBOX_CRAFTING_SLOTS; i++) {
		Sandbox.crafting[i].itemId = 0;
		Sandbox.crafting[i].count = 0;
		Sandbox.crafting[i].variant = 0;
	}

	Sandbox.player.health = 20;
	Sandbox.player.hunger = 20;
	Sandbox.player.experience = 0;
	Sandbox.player.alive = true;
	Sandbox.worldTicks = 0;
	Sandbox.seed = 0;
	Sandbox.selectedHotbar = 0;
	Sandbox.mode = SANDBOX_MODE_SURVIVAL;
	Sandbox.active = false;
}

void Sandbox_Init(cc_uint32 seed, enum SandboxMode mode) {
	Sandbox_Reset();
	Sandbox.seed = seed;
	Sandbox.mode = mode == SANDBOX_MODE_CREATIVE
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
	if (!Sandbox_GetItemDef(itemId)) return 0;

	for (i = 0; i < SANDBOX_INVENTORY_SLOTS; i++) {
		const struct SandboxItemStack* stack = &Sandbox.inventory[i];
		if (Sandbox_Matches(stack, itemId, variant)) total += stack->count;
	}
	return (cc_uint16)total;
}

cc_bool Sandbox_AddItem(cc_uint16 itemId, cc_uint8 variant, cc_uint16 count) {
	const struct SandboxItemDef* def = Sandbox_GetItemDef(itemId);
	int i, remaining;
	if (!def || !Sandbox_CanAddItem(itemId, variant, count)) return false;

	remaining = count;
	for (i = 0; i < SANDBOX_INVENTORY_SLOTS && remaining > 0; i++) {
		struct SandboxItemStack* stack = &Sandbox.inventory[i];
		int add;
		if (!Sandbox_Matches(stack, itemId, variant)) continue;
		add = def->maxStack - stack->count;
		if (add > remaining) add = remaining;
		stack->count = (cc_uint8)(stack->count + add);
		remaining -= add;
	}

	for (i = 0; i < SANDBOX_INVENTORY_SLOTS && remaining > 0; i++) {
		struct SandboxItemStack* stack = &Sandbox.inventory[i];
		int add;
		if (stack->itemId) continue;
		add = remaining > def->maxStack ? def->maxStack : remaining;
		stack->itemId = itemId;
		stack->variant = variant;
		stack->count = (cc_uint8)add;
		remaining -= add;
	}
	return remaining == 0;
}

cc_bool Sandbox_RemoveItem(cc_uint16 itemId, cc_uint8 variant, cc_uint16 count) {
	int i, remaining;
	if (!Sandbox_GetItemDef(itemId) || !count ||
		Sandbox_CountItem(itemId, variant) < count) return false;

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

cc_bool Sandbox_SetCraftingSlot(int slot, cc_uint16 itemId, cc_uint8 variant, cc_uint8 count) {
	struct SandboxItemStack* target;
	const struct SandboxItemDef* def;
	if (slot < 0 || slot >= SANDBOX_CRAFTING_SLOTS || !count) return false;
	def = Sandbox_GetItemDef(itemId);
	if (!def || count > def->maxStack) return false;
	target = &Sandbox.crafting[slot];
	if (target->itemId && !Sandbox_Matches(target, itemId, variant)) return false;
	if (target->count + count > def->maxStack) return false;
	if (!Sandbox_RemoveItem(itemId, variant, count)) return false;

	target->itemId = itemId;
	target->variant = variant;
	target->count = (cc_uint8)(target->count + count);
	return true;
}

cc_bool Sandbox_ClearCraftingSlot(int slot) {
	struct SandboxItemStack* stack;
	if (slot < 0 || slot >= SANDBOX_CRAFTING_SLOTS) return false;
	stack = &Sandbox.crafting[slot];
	if (!stack->itemId || !stack->count) return false;
	if (!Sandbox_AddItem(stack->itemId, stack->variant, stack->count)) return false;
	stack->itemId = 0;
	stack->variant = 0;
	stack->count = 0;
	return true;
}

int Sandbox_GetRecipeCount(void) {
	return Array_Elems(sandboxRecipes);
}

const struct SandboxRecipe* Sandbox_GetRecipe(int index) {
	if (index < 0 || index >= Sandbox_GetRecipeCount()) return NULL;
	return &sandboxRecipes[index];
}

static cc_bool Sandbox_RecipeMatches(const struct SandboxRecipe* recipe) {
	int i;
	for (i = 0; i < SANDBOX_CRAFTING_SLOTS; i++) {
		const struct SandboxItemStack* stack = &Sandbox.crafting[i];
		if (recipe->input[i] == 0) {
			if (stack->itemId != 0) return false;
		} else if (stack->itemId != recipe->input[i] || stack->variant != 0 || !stack->count) {
			return false;
		}
	}
	return true;
}

cc_bool Sandbox_Craft(void) {
	int i, slot;
	const struct SandboxRecipe* recipe = NULL;
	for (i = 0; i < Sandbox_GetRecipeCount(); i++) {
		if (Sandbox_RecipeMatches(&sandboxRecipes[i])) {
			recipe = &sandboxRecipes[i];
			break;
		}
	}
	if (!recipe || !Sandbox_CanAddItem(recipe->outputId, 0, recipe->outputCount)) return false;
	if (!Sandbox_AddItem(recipe->outputId, 0, recipe->outputCount)) return false;

	for (slot = 0; slot < SANDBOX_CRAFTING_SLOTS; slot++) {
		struct SandboxItemStack* stack = &Sandbox.crafting[slot];
		if (!recipe->input[slot]) continue;
		stack->count--;
		if (!stack->count) {
			stack->itemId = 0;
			stack->variant = 0;
		}
	}
	return true;
}

static cc_bool Sandbox_TickTask(struct ScheduledTask2* task) {
	(void)task;
	Sandbox_Tick();
	return true;
}

static void Sandbox_OnInit(void) {
	Sandbox_Reset();
	sandboxTickTask.interval = 0.05f;
	sandboxTickTask.callback = Sandbox_TickTask;
	ScheduledTask2_Add(&sandboxTickTask);
}

static void Sandbox_OnFree(void) {
	Sandbox_Reset();
}

struct IGameComponent Sandbox_Component = {
	Sandbox_OnInit,
	Sandbox_OnFree,
	Sandbox_Reset,
	NULL,
	NULL
};
