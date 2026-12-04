## 1.0.0 - 2026-11-06
### Added

- Java Edition-style advancement tabs around all four window edges: 8 above, 8 below, 5 left and 5 right. All visible roots remain accessible in groups of 26 with previous / next navigation.
- Per-group tab selection and per-tab canvas position memory while the screen is open. Reopening locates the group containing the last selected root.
- Cursor-following tab name tooltips, a window title that follows the selected tab, and a standalone root advancement example.
- Public C++ SDK (ABI v1) with a versioned DLL entry point, standalone header and matching import library. Supports definition enumeration, player / criterion progress queries, award / revoke, and custom trigger registration, dispatch and unregistration.
- Dormant custom-trigger listeners independent of provider registration order, callback reentrancy guards, and safe unregistration that waits for in-flight matchers.
- Chinese C++ API documentation and a compiled machine-completion example with its advancement definition. Release builds check the example against the actual import library and bundle the SDK, documentation and examples.

### Changed

- Placed group navigation below the entire panel and bottom tabs. Navigation uses arrow-only controls with hover, pressed and disabled feedback, plus centered page numbers without a background.
- Centered the complete layout to keep navigation on screen and preserve the title's full width. Unused tab buttons are hidden; the first and last groups disable their respective navigation arrows.

### Fixed

- Removed root-tab truncation and mapped tab clicks, icons, titles and selection to the current group's global tab indices.
- Kept the canvas background opaque during long-tree scrolling using repeated tiles with wrapped offsets and an opaque fallback.
- Corrected advancement tooltip layering so descriptions, titles and highlighted icons render above side tabs without viewport clipping or disappearing item icons.

## 0.3.0 - 2026-11-06
### Added

- A player-facing release README and data-driven integration, trigger, and predicate references, with four copyable advancement examples. The release script includes them in the ZIP and the release directory.

### Changed

- Adapted the client mod to Minecraft Bedrock 26.60.5 and LeviLamina 26.60.0.
- Updated the release package name and dependency range for the 26.60 series.
- Updated the advancement generator's default game installation to 26.60.05 and revalidated all 126 advancements (407 criteria).

### Fixed

- Construct advancement icons with `ItemStack::reinit`, as `ItemStackBase` is abstract in the 26.60 SDK.
- Updated the entity interaction hook for the new `HandSlot` argument and read the item from the hand used for the interaction.
- Added local construction and field-wise copying for `ItemRendererData`, whose constructors and assignment are unavailable as runtime imports in the 26.60 SDK.

## 0.2.0 - 2026-10-16
### Added

- Other mods can ship their own advancements in `mods/<mod>/data/<namespace>/advancements/`, laid out like a Java Edition data pack: `<path>.json` becomes `<namespace>:<path>`. Namespaces may only use `a-z0-9_.-`. Each mod that ships advancements gets a line in the log.
- This mod's own `data/advancements/` stays in the `minecraft` namespace, so existing progress is kept.
- Duplicate advancement ids are logged and the first one loaded is kept. This mod's advancements load first, so other mods cannot replace vanilla ones.

### Fixed

- Titles written as `{"text": ...}` showed the advancement id in the chat announcement and in the toast sent to players without the mod.

## 0.1.0 - 2026-10-16
### Added

- First release.
