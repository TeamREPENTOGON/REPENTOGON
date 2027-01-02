---
tags:
  - Global
  - Class
---
# Global Class "EntityConfig"

???+ info
    These functions can be accessed via the `EntityConfig` global table.

    **Note that to call these functions, you must use a `.` (period) instead of a `:` (colon)!**

    ???+ example "Example Code"
        ```lua
        local gaperConfig = EntityConfig.GetEntity(EntityType.ENTITY_GAPER)
        ```
        
## Functions

### GetBaby () {: aria-label='Functions' }
#### [EntityConfigBaby](EntityConfigBaby.md) GetBaby ( [BabySubType](https://wofsauge.github.io/IsaacDocs/rep/enums/BabySubType.html) Type ) {: .copyable aria-label='Functions' }
Returns nil if there is no co-op baby with the given ID.

___
### GetEntity () {: aria-label='Functions' }
#### [EntityConfigEntity](EntityConfigEntity.md) GetEntity ( [EntityType](https://wofsauge.github.io/IsaacDocs/rep/enums/EntityType.html) Type, int Variant = -1, int SubType = -1 ) {: .copyable aria-label='Functions' }
Returns nil if no entity exists with the specified Type.

Providing Variant and/or SubType is optional. If a non-existent Variant/SubType is requested, returns the base version of that entity.

___
### GetMaxBabyID () {: aria-label='Functions' }
#### int GetMaxBabyID ( ) {: .copyable aria-label='Functions' }
Returns the highest ID (corresponds to SubType) currently assigned to a valid co-op baby.

___
### GetMaxPlayerType () {: aria-label='Functions' }
#### int GetMaxPlayerType ( ) {: .copyable aria-label='Functions' }
Returns the highest PlayerType currently assigned to a valid character.

___
### GetMinimapIcon () {: aria-label='Functions' }
#### [MinimapIcon](MinimapIcon.md) GetMinimapIcon ( [EntityType](https://wofsauge.github.io/IsaacDocs/rep/enums/EntityType.html) Type, int Variant = -1, int SubType = -1 ) {: .copyable aria-label='Functions' }
Returns the minimap icon that would be used for the specified entity. Returns nil if no icon would be shown.

___
### GetPlayer () {: aria-label='Functions' }
#### [EntityConfigPlayer](EntityConfigPlayer.md) GetPlayer ( [PlayerType](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerType.html) PlayerType ) {: .copyable aria-label='Functions' }
Returns nil if no character exists with the specified PlayerType.

___
### HideMinimapIcon () {: aria-label='Functions' }
#### void HideMinimapIcon ( [EntityType](https://wofsauge.github.io/IsaacDocs/rep/enums/EntityType.html) Type, int Variant, int SubType ) {: .copyable aria-label='Functions' }
Makes the specified entity not have a minimap icon at all, even if it is a variant or subtype of an entity that would normally have one.

___
### SetMinimapIcon () {: aria-label='Functions' }
#### void SetMinimapIcon ( [EntityType](https://wofsauge.github.io/IsaacDocs/rep/enums/EntityType.html) Type, int Variant, int SubType, [string](enums/MinimapIconGroup.md) Group, [MinimapIconPriority](enums/MinimapIconPriority.md) Priority, string Animation, int Frame, [ModReference](https://wofsauge.github.io/IsaacDocs/rep/ModReference.html) Mod = nil ) {: .copyable aria-label='Functions' }
Changes the minimap icon that would be used for a given entity. Providing -1 for the variant/subtype allows the icon to apply for any variant/subtype, but only if the entity does not have an icon registered for their exact variant/subtype.

Providing your [ModReference](https://wofsauge.github.io/IsaacDocs/rep/ModReference.html) (the table returned by the `RegisterMod` function) is technically optional, but is reccomended in case multiple mods define animations with the same names in their respective content anm2s. Providing this guaruntees the icon only comes from your mod's content folder (unless you are using a vanilla icon).

___
