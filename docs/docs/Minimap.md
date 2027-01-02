---
tags:
  - Global
  - Class
---
# Global Class "Minimap"

???+ info
    You can get this class by using the `Minimap` global table.

    **Note that to call these functions, you must use a `.` (period) instead of a `:` (colon)!**
    
    ???+ example "Example Code"
        ```lua
        local size = Minimap.GetDisplayedSize()
        ```
        
## Functions

### CustomIconEnabled () {: aria-label='Functions' }
#### bool CustomIconEnabled ( [ModReference](https://wofsauge.github.io/IsaacDocs/rep/ModReference.html) Mod, int Frame ) {: .copyable aria-label='Functions' }
See `EnableCustomIcon`.

___
### DisableCustomIcon () {: aria-label='Functions' }
#### void DisableCustomIcon ( [ModReference](https://wofsauge.github.io/IsaacDocs/rep/ModReference.html) Mod, int Frame ) {: .copyable aria-label='Functions' }
See `EnableCustomIcon`.

___
### EnableCustomIcon () {: aria-label='Functions' }
#### void EnableCustomIcon ( [ModReference](https://wofsauge.github.io/IsaacDocs/rep/ModReference.html) Mod, int Frame, [MapItemIconPriority](enums/MapItemIconPriority.md) Priority ) {: .copyable aria-label='Functions' }
Manually enables the custom [map item icon](examples/MinimapIcons.md) from the given mod corresponding to the given frame. Priority affects the order.

Note that manually enabled icons do not persist if the player quits to the main menu or continues a run.

___
### GetDisplayedSize () {: aria-label='Functions' }
#### [Vector](Vector.md) GetDisplayedSize ( ) {: .copyable aria-label='Functions' }
Returns the current display size of the minimap. When not expanded this is always `Vector(47,47)`.

___
### GetHoldTime () {: aria-label='Functions' }
#### int GetHoldTime ( ) {: .copyable aria-label='Functions' }

___
### GetIconsSprite () {: aria-label='Functions' }
#### [Sprite](Sprite.md) GetIconsSprite ( ) {: .copyable aria-label='Functions' }

___
### GetItemIconsSprite () {: aria-label='Functions' }
#### [Sprite](Sprite.md) GetItemIconsSprite ( ) {: .copyable aria-label='Functions' }

___
### GetMapItemIcons () {: aria-label='Functions' }
#### table GetMapItemIcons ( ) {: .copyable aria-label='Functions' }
Returns a table describing all of the [map icons](examples/MinimapIcons.md) that would currently show **below** the minimap (Compass, Treasure Map, Curse icons, etc), including hidden icons above the usual limit of 7 icons. The icons are already sorted in the render/priority order, though note that icons are rendered from right to left (so the first icon in this table is the far-right one, and has the highest priority).

The table is a list of sub-tables with the following elements:
- [Sprite](https://repentogon.com/Sprite.html)
- Animation (string)
- Frame (int)
- IsCurseIcon (boolean)
- IsCustomIcon (boolean)
- Priority (int)

???+ example "Example"
    ```lua
    for index, icon in ipairs(Minimap.GetMapItemIcons()) do
        print(index, icon.Animation, icon.Frame)
    end
    ```

___
### GetShakeDuration () {: aria-label='Functions' }
#### int GetShakeDuration ( ) {: .copyable aria-label='Functions' }

___
### GetShakeOffset () {: aria-label='Functions' }
#### [Vector](Vector.md) GetShakeOffset ( ) {: .copyable aria-label='Functions' }

___
### GetState () {: aria-label='Functions' }
#### [MinimapState](./enums/MinimapState.md) GetState ( ) {: .copyable aria-label='Functions' }

___
### Refresh () {: aria-label='Functions' }
#### void Refresh ( ) {: .copyable aria-label='Functions' }

___
### SetHoldTime () {: aria-label='Functions' }
#### void SetHoldTime ( int Time ) {: .copyable aria-label='Functions' }

___
### SetShakeDuration () {: aria-label='Functions' }
#### void SetShakeDuration ( int Duration ) {: .copyable aria-label='Functions' }

___
### SetShakeOffset () {: aria-label='Functions' }
#### void SetShakeOffset ( [Vector](Vector.md) Offset ) {: .copyable aria-label='Functions' }

___
### SetState () {: aria-label='Functions' }
#### void SetState ( [MinimapState](./enums/MinimapState.md) State ) {: .copyable aria-label='Functions' }

___
