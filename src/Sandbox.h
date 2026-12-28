#ifndef CC_SANDBOX_H
#define CC_SANDBOX_H
#include "Core.h"
CC_BEGIN_HEADER

/*
 * Standalone survival sandbox state.
 * This module is deliberately separate from the Classic/CPE inventory and
 * network protocol so existing servers retain their original behaviour.
 */

#define SANDBOX_INVENTORY_SLOTS 36
#define SANDBOX_HOTBAR_SLOTS 9
#define SANDBOX_MAX_STACK 64

enum SandboxMode {
	SANDBOX_MODE_SURVIVAL,
	SANDBOX_MODE_CREATIVE
};

/* Item ID zero is reserved for an empty slot. */
struct SandboxItemStack {
	cc_uint16 itemId;
	cc_uint8 count;
	cc_uint8 variant;
};

struct SandboxPlayerState {
	cc_uint8 health;
	cc_uint8 hunger;
	cc_uint16 experience;
	cc_bool alive;
};

struct SandboxState {
	struct SandboxItemStack inventory[SANDBOX_INVENTORY_SLOTS];
	struct SandboxPlayerState player;
	cc_uint32 worldTicks;
	cc_uint32 seed;
	cc_uint8 selectedHotbar;
	enum SandboxMode mode;
	cc_bool active;
};

extern struct SandboxState Sandbox;

/* Starts a fresh standalone sandbox session. */
void Sandbox_Init(cc_uint32 seed, enum SandboxMode mode);
/* Clears sandbox state and restores safe default player values. */
void Sandbox_Reset(void);
/* Advances the sandbox simulation clock by one game tick. */
void Sandbox_Tick(void);

/* Selects one of the nine hotbar slots. Returns false for an invalid index. */
cc_bool Sandbox_SelectHotbar(int slot);

/* Counts, adds, or removes a matching item/variant across all slots. */
cc_uint16 Sandbox_CountItem(cc_uint16 itemId, cc_uint8 variant);
/* Add/remove are atomic: on failure, inventory contents remain unchanged. */
cc_bool Sandbox_AddItem(cc_uint16 itemId, cc_uint8 variant, cc_uint16 count);
cc_bool Sandbox_RemoveItem(cc_uint16 itemId, cc_uint8 variant, cc_uint16 count);

CC_END_HEADER
#endif
