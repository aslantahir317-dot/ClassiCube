# Modern Voxel Upgrade — Repository Audit

Audit date: 2026-12-28
Target fork: `aslantahir317-dot/ClassiCube`
Upstream: `ClassiCube/ClassiCube`

## 1. What this repository actually is

This repository is **ClassiCube**, a C implementation of a Minecraft Classic-style client. It is not the source code of an old Java Edition or Bedrock Edition release. Its network stack implements the original Classic protocol and ClassiCube Extensions (CPE), not the modern Java/Bedrock protocols.

The fork's `master` branch was compared with upstream `master`:
- Upstream head at audit time: `25a9f75c0edaa71efaf987be6d7ea6a4755fa422`
- Fork head at audit time: `9bcf832682dd7f940a176f811e1f86b602926998`
- Fork status: 5 commits ahead, 0 behind.
- The five fork-only commits add `.github/workflows/pages-webclient.yml` and `minecraft.html`; the original C game source remains unchanged from upstream.

The repository contains 1,103 tracked files. The main game is C, with platform backends for desktop, Android, iOS, consoles and WebAssembly.

## 2. Existing systems found

| Area | Existing implementation | Upgrade implication |
|---|---|---|
| Blocks | `src/BlockID.h` defines Classic and CPE block IDs through 65. `src/Block.c` stores block properties such as texture, collision, light, draw mode and sounds. | New block definitions need coordinated IDs, properties, textures and compatibility rules. |
| Textures | `src/TexturePack.c` loads texture packs into a 16×16 tile atlas (with optional extended atlas support). | Modern-looking textures require a compatible atlas/texture-pack path; changing IDs alone is insufficient. |
| World storage | `src/World.h` / `src/World.c` store a fixed-size 3D block array and subdivide it into chunks. | This is not an infinite, streamed modern world. World streaming and persistence need a designed migration. |
| World generation | `src/Generator.c` provides Flatgrass and the original Notchy/Classic generator. | Modern biomes, cave systems and structures need new generators, not just extra block IDs. |
| Rendering | `src/Builder.c` builds meshes for 16×16×16 chunks; `src/MapRenderer.c` manages visibility, sorting and mesh updates. | Existing renderer can be preserved, but modern lighting/material effects and larger worlds require careful performance work. |
| Inventory | `src/Inventory.h` / `src/Inventory.c` manage nine-slot hotbars and block selection/mapping. They do not implement stack counts, item entities or a crafting recipe system. | Survival inventory and crafting are substantial new gameplay systems. |
| Entities | `src/Entity.h` currently identifies network entity types as none/player. `src/Model.c` contains several legacy model definitions (including animal/creature-shaped models), but that is not a modern mob-spawning or AI system. | Mob models, entity simulation, AI, spawning, drops and combat logic are separate work. |
| Networking | `src/Protocol.h` / `src/Protocol.c` implement Classic and CPE packet handling. `src/GameVersion.c` selects old Classic versions (0.0.17a through 0.30) or CPE. | This cannot connect to current Java/Bedrock servers without a separate modern protocol implementation. |
| Touch controls | `src/Input.c`, `src/InputHandler.c`, `src/TouchUI.c` and the Android activity already implement multi-touch input and configurable on-screen controls. | Improve the existing controls; do not replace them with a second unrelated HTML control layer. |
| Android | Native Android project and Java activity are already present under `misc/android`. | Android builds should be tested independently from WebAssembly builds. |

## 3. Current Minecraft reference target

As of this audit date, the latest stable Java Edition release is 26.4.1 (17 December 2026). The 26.4 Deep Freeze update introduced Ice Caves, ice-related blocks and the Frostbite mob; 26.4.1 is a follow-up bug-fix release.

Official references:
- https://www.minecraft.net/tr-tr/article/minecraft-java-edition-26-4-1
- https://www.minecraft.net/da-dk/article/minecraft-java-edition-26-4

The release notes are a content reference only. They do not provide Mojang's source code or grant permission to copy proprietary assets. Any original-game implementation should use original code and original or properly licensed assets.

## 4. Upgrade sequence

The old engine should remain buildable while new systems are added in isolated, reviewable commits.

1. **Baseline and compatibility guardrails** — preserve the upstream Classic/CPE client; document current behavior and test the existing web/Android build paths.
2. **Modern sandbox architecture** — introduce a clearly separated local sandbox mode so new gameplay IDs and rules do not silently alter Classic/CPE network behavior.
3. **World model** — add world/chunk persistence and streaming in a backward-compatible layer; keep old fixed-map loading available.
4. **Blocks and content data** — add modern block definitions, texture assets, sounds and mining/placement properties through the new mode.
5. **Items, stacks and crafting** — add item definitions, stack counts, recipes, crafting UI and save/load support.
6. **Survival simulation** — add health/hunger, day/night, environmental rules and progression.
7. **Mobs** — add general entity types, spawning, movement/AI, animations and drops; existing model definitions may be reused where appropriate.
8. **Rendering and mobile UX** — improve lighting/materials, settings and touch layout while profiling low-memory Android devices.
9. **Multiplayer decision** — either retain Classic/CPE multiplayer or separately design a modern protocol gateway/client. Modern Java/Bedrock compatibility is not a consequence of adding blocks or mobs.

## 5. Important compatibility boundary

A standalone Minecraft-like sandbox can be built by extending this codebase while preserving its Classic/CPE client. A client that joins current Minecraft Java 26.4.1 or Bedrock servers is a different and much larger target: it needs modern login, encryption/compression, registry and data-driven block/item definitions, chunk-section palettes, entity metadata and current packet handling. These two targets must not be mixed accidentally.

No original C source files were changed as part of this audit. This document is the first staged upgrade commit.
