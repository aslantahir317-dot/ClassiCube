#ifndef CC_SANDBOX_H
#define CC_SANDBOX_H
#include "Core.h"
CC_BEGIN_HEADER

/*
 * Standalone survival sandbox state.
 * Kept separate from Classic/CPE inventory and protocol behaviour.
 */

#define SANDBOX_INVENTORY_SLOTS 36
#define SANDBOX_HOTBAR_SLOTS 9
#define SANDBOX_CRAFTING_SLOTS 9
#define SANDBOX_MAX_STACK 64
#define SANDBOX_ITEM_BLOCK_BASE 64

struct IGameComponent;

enum SandboxMode {
	SANDBOX_MODE_SURVIVAL,
	SANDBOX_MODE_CREATIVE
};

enum SandboxItemId {
	SANDBOX_ITEM_NONE = 0,
	SANDBOX_ITEM_WOOD_LOG,
	SANDBOX_ITEM_WOOD_PLANKS,
	SANDBOX_ITEM_STICK,
	SANDBOX_ITEM_CRAFTING_TABLE,
	SANDBOX_ITEM_COBBLESTONE,
	SANDBOX_ITEM_STONE,
	SANDBOX_ITEM_COAL,
	SANDBOX_ITEM_IRON_ORE,
	SANDBOX_ITEM_IRON_INGOT,
	SANDBOX_ITEM_ICE_CRYSTAL,
	SANDBOX_ITEM_ICICLE,
	SANDBOX_ITEM_BRITTLE_ICE,
	SANDBOX_ITEM_PACKED_ICE_BRICKS,
	SANDBOX_ITEM_SNOW_BRICKS,
	SANDBOX_ITEM_CALCITE,
	SANDBOX_ITEM_ICE_BALL,
	SANDBOX_ITEM_WOODEN_PICKAXE,
	SANDBOX_ITEM_BERRY,
	SANDBOX_ITEM_COUNT
};

struct SandboxItemDef {
	const char* name;
	cc_uint8 maxStack;
	cc_bool isBlock;
};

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

struct SandboxRecipe {
	const char* name;
	cc_uint16 input[SANDBOX_CRAFTING_SLOTS];
	cc_uint16 outputId;
	cc_uint8 outputCount;
};

struct SandboxState {
	struct SandboxItemStack inventory[SANDBOX_INVENTORY_SLOTS];
	struct SandboxItemStack crafting[SANDBOX_CRAFTING_SLOTS];
	struct SandboxPlayerState player;
	cc_uint32 worldTicks;
	cc_uint32 seed;
	cc_uint8 selectedHotbar;
	enum SandboxMode mode;
	cc_bool active;
};

extern struct SandboxState Sandbox;
extern struct IGameComponent Sandbox_Component;

/* Starts a fresh standalone sandbox session. */
void Sandbox_Init(cc_uint32 seed, enum SandboxMode mode);
void Sandbox_Reset(void);
void Sandbox_Tick(void);
cc_bool Sandbox_SelectHotbar(int slot);
cc_bool Sandbox_SwapInventorySlots(int first, int second);

/* Item catalogue. Item ID zero is always empty/invalid. */
const struct SandboxItemDef* Sandbox_GetItemDef(cc_uint16 itemId);
cc_uint16 Sandbox_BlockToItem(cc_uint16 blockId);
cc_bool Sandbox_ItemToBlock(cc_uint16 itemId, cc_uint16* blockId);
int Sandbox_GetItemCount(void);

/* Inventory operations. Failed operations leave inventory unchanged. */
cc_uint16 Sandbox_CountItem(cc_uint16 itemId, cc_uint8 variant);
cc_bool Sandbox_AddItem(cc_uint16 itemId, cc_uint8 variant, cc_uint16 count);
cc_bool Sandbox_RemoveItem(cc_uint16 itemId, cc_uint8 variant, cc_uint16 count);

/* Crafting: move items from inventory to a 3x3 grid, then craft a matching recipe. */
cc_bool Sandbox_SetCraftingSlot(int slot, cc_uint16 itemId, cc_uint8 variant, cc_uint8 count);
cc_bool Sandbox_ClearCraftingSlot(int slot);
int Sandbox_GetRecipeCount(void);
const struct SandboxRecipe* Sandbox_GetRecipe(int index);
cc_bool Sandbox_Craft(void);

CC_END_HEADER
#endif
