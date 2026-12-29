#include "Sandbox.h"
#include "Game.h"
#include "Funcs.h"
#include "BlockID.h"

struct SandboxState Sandbox;

/* Additional catalogue entries reflect modern sandbox content. New block variants are catalogued here; they need dedicated BlockID/texture definitions before they can be placed in-world. */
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
	{ "Sweet Berries",     64, false },
	{ "Raw Copper", 64, false },
	{ "Copper Ingot", 64, false },
	{ "Raw Gold", 64, false },
	{ "Gold Ingot", 64, false },
	{ "Diamond", 64, false },
	{ "Emerald", 64, false },
	{ "Lapis Lazuli", 64, false },
	{ "Redstone Dust", 64, false },
	{ "Nether Quartz", 64, false },
	{ "Amethyst Shard", 64, false },
	{ "Ancient Debris", 64, true },
	{ "Netherite Scrap", 64, false },
	{ "Netherite Ingot", 64, false },
	{ "Copper Ore", 64, true },
	{ "Gold Ore", 64, true },
	{ "Wooden Axe",  1, false },
	{ "Wooden Shovel",  1, false },
	{ "Wooden Hoe",  1, false },
	{ "Stone Pickaxe",  1, false },
	{ "Stone Axe",  1, false },
	{ "Stone Shovel",  1, false },
	{ "Stone Hoe",  1, false },
	{ "Iron Pickaxe",  1, false },
	{ "Iron Axe",  1, false },
	{ "Iron Shovel",  1, false },
	{ "Iron Hoe",  1, false },
	{ "Golden Pickaxe",  1, false },
	{ "Golden Axe",  1, false },
	{ "Golden Shovel",  1, false },
	{ "Golden Hoe",  1, false },
	{ "Diamond Pickaxe",  1, false },
	{ "Diamond Axe",  1, false },
	{ "Diamond Shovel",  1, false },
	{ "Diamond Hoe",  1, false },
	{ "Netherite Pickaxe",  1, false },
	{ "Netherite Axe",  1, false },
	{ "Netherite Shovel",  1, false },
	{ "Netherite Hoe",  1, false },
	{ "Leather Cap",  1, false },
	{ "Leather Tunic",  1, false },
	{ "Leather Pants",  1, false },
	{ "Leather Boots",  1, false },
	{ "Chainmail Helmet",  1, false },
	{ "Chainmail Chestplate",  1, false },
	{ "Chainmail Leggings",  1, false },
	{ "Chainmail Boots",  1, false },
	{ "Iron Helmet",  1, false },
	{ "Iron Chestplate",  1, false },
	{ "Iron Leggings",  1, false },
	{ "Iron Boots",  1, false },
	{ "Golden Helmet",  1, false },
	{ "Golden Chestplate",  1, false },
	{ "Golden Leggings",  1, false },
	{ "Golden Boots",  1, false },
	{ "Diamond Helmet",  1, false },
	{ "Diamond Chestplate",  1, false },
	{ "Diamond Leggings",  1, false },
	{ "Diamond Boots",  1, false },
	{ "Netherite Helmet",  1, false },
	{ "Netherite Chestplate",  1, false },
	{ "Netherite Leggings",  1, false },
	{ "Netherite Boots",  1, false },
	{ "Apple", 64, false },
	{ "Bread", 64, false },
	{ "Carrot", 64, false },
	{ "Potato", 64, false },
	{ "Baked Potato", 64, false },
	{ "Beetroot", 64, false },
	{ "Melon Slice", 64, false },
	{ "Cooked Beef", 64, false },
	{ "Cooked Chicken", 64, false },
	{ "Cooked Porkchop", 64, false },
	{ "Cookie", 64, false },
	{ "Pumpkin Pie", 64, false },
	{ "Wheat", 64, false },
	{ "Dried Kelp", 64, false },
	{ "Sweet Berries", 64, false },
	{ "Poplar Log", 64, true },
	{ "Poplar Planks", 64, true },
	{ "Red Poplar Leaves", 64, true },
	{ "Orange Poplar Leaves", 64, true },
	{ "Yellow Poplar Leaves", 64, true },
	{ "Shelf Mushroom", 64, true },
	{ "Red Shrub", 64, true },
	{ "Cushion", 64, true },
	{ "Straw Bed",  1, true },
	{ "Icicle Base", 64, true },
	{ "Icicle Middle", 64, true },
	{ "Icicle Tip", 64, true },
	{ "Chiseled Packed Ice", 64, true },
	{ "Packed Ice Slab", 64, true },
	{ "Packed Ice Stairs", 64, true },
	{ "Packed Ice Wall", 64, true },
	{ "Snow Brick Slab", 64, true },
	{ "Snow Brick Stairs", 64, true },
	{ "Snow Brick Wall", 64, true },
	{ "Calcite Pillar", 64, true },
	{ "Calcite Slab", 64, true },
	{ "Calcite Stairs", 64, true },
	{ "Calcite Wall", 64, true },
	{ "Polished Calcite", 64, true },
	{ "Polished Calcite Bricks", 64, true },
	{ "Chiseled Soulshale", 64, true },
	{ "Explorer Map",  1, false },
	{ "Music Disc - Flurry",  1, false }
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

static const struct SandboxItemDef sandboxBlockItems[BLOCK_MAX_CPE + 1] = {
	{ "Air", 0, false },
	{ "Stone", 64, true }, { "Grass", 64, true }, { "Dirt", 64, true },
	{ "Cobble", 64, true }, { "Wood", 64, true }, { "Sapling", 64, true },
	{ "Bedrock", 64, true }, { "Water", 64, true }, { "Still Water", 64, true },
	{ "Lava", 64, true }, { "Still Lava", 64, true }, { "Sand", 64, true },
	{ "Gravel", 64, true }, { "Gold Ore", 64, true }, { "Iron Ore", 64, true },
	{ "Coal Ore", 64, true }, { "Log", 64, true }, { "Leaves", 64, true },
	{ "Sponge", 64, true }, { "Glass", 64, true }, { "Red", 64, true },
	{ "Orange", 64, true }, { "Yellow", 64, true }, { "Lime", 64, true },
	{ "Green", 64, true }, { "Teal", 64, true }, { "Aqua", 64, true },
	{ "Cyan", 64, true }, { "Blue", 64, true }, { "Indigo", 64, true },
	{ "Violet", 64, true }, { "Magenta", 64, true }, { "Pink", 64, true },
	{ "Black", 64, true }, { "Gray", 64, true }, { "White", 64, true },
	{ "Dandelion", 64, true }, { "Rose", 64, true }, { "Brown Mushroom", 64, true },
	{ "Red Mushroom", 64, true }, { "Gold Block", 64, true }, { "Iron Block", 64, true },
	{ "Double Slab", 64, true }, { "Slab", 64, true }, { "Brick", 64, true },
	{ "TNT", 64, true }, { "Bookshelf", 64, true }, { "Mossy Rocks", 64, true },
	{ "Obsidian", 64, true }, { "Cobble Slab", 64, true }, { "Rope", 64, true },
	{ "Sandstone", 64, true }, { "Snow", 64, true }, { "Fire", 64, true },
	{ "Light Pink", 64, true }, { "Forest Green", 64, true }, { "Brown", 64, true },
	{ "Deep Blue", 64, true }, { "Turquoise", 64, true }, { "Ice", 64, true },
	{ "Ceramic Tile", 64, true }, { "Magma", 64, true }, { "Pillar", 64, true },
	{ "Crate", 64, true }, { "Stone Brick", 64, true }
};

static struct ScheduledTask2 sandboxTickTask;

const struct SandboxItemDef* Sandbox_GetItemDef(cc_uint16 itemId) {
	if (itemId == SANDBOX_ITEM_NONE) return NULL;
	if (itemId < SANDBOX_ITEM_COUNT) return &sandboxItems[itemId - 1];
	if (itemId > SANDBOX_ITEM_BLOCK_BASE &&
		itemId <= SANDBOX_ITEM_BLOCK_BASE + BLOCK_MAX_CPE)
		return &sandboxBlockItems[itemId - SANDBOX_ITEM_BLOCK_BASE];
	return NULL;
}

cc_uint16 Sandbox_BlockToItem(cc_uint16 blockId) {
	if (!blockId || blockId > BLOCK_MAX_CPE) return SANDBOX_ITEM_NONE;
	return SANDBOX_ITEM_BLOCK_BASE + blockId;
}

cc_bool Sandbox_ItemToBlock(cc_uint16 itemId, cc_uint16* blockId) {
	if (itemId <= SANDBOX_ITEM_BLOCK_BASE ||
		itemId > SANDBOX_ITEM_BLOCK_BASE + BLOCK_MAX_CPE) return false;
	*blockId = itemId - SANDBOX_ITEM_BLOCK_BASE;
	return true;
}

int Sandbox_GetItemCount(void) {
	return Array_Elems(sandboxItems) + BLOCK_MAX_CPE;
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

cc_bool Sandbox_SwapInventorySlots(int first, int second) {
	struct SandboxItemStack temp;
	if (first < 0 || first >= SANDBOX_INVENTORY_SLOTS ||
		second < 0 || second >= SANDBOX_INVENTORY_SLOTS || first == second) return false;
	temp = Sandbox.inventory[first];
	Sandbox.inventory[first] = Sandbox.inventory[second];
	Sandbox.inventory[second] = temp;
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
