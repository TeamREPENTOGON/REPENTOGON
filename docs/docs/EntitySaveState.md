---
tags:
  - Class
---
# Class "EntitySaveState"

## Functions

### GetB1 () {: aria-label='Functions' }
#### boolean GetB1 ( ) {: .copyable aria-label='Functions' }

___
### GetB2 () {: aria-label='Functions' }
#### boolean GetB2 ( ) {: .copyable aria-label='Functions' }

___
### GetDropSeed () {: aria-label='Functions' }
#### int GetDropSeed ( ) {: .copyable aria-label='Functions' }

___
### GetF1 () {: aria-label='Functions' }
#### float GetF1 ( ) {: .copyable aria-label='Functions' }

___
### GetF2 () {: aria-label='Functions' }
#### float GetF2 ( ) {: .copyable aria-label='Functions' }

___
### GetGridSpawnIdx () {: aria-label='Functions' }
#### int GetGridSpawnIdx ( ) {: .copyable aria-label='Functions' }

___
### GetI1 () {: aria-label='Functions' }
#### int GetI1 ( ) {: .copyable aria-label='Functions' }

___
### GetI2 () {: aria-label='Functions' }
#### int GetI2 ( ) {: .copyable aria-label='Functions' }
Used to store the charge of an active item pickup
___
### GetI3 () {: aria-label='Functions' }
#### int GetI3 ( ) {: .copyable aria-label='Functions' }
Used to store the shop price of pickups.

___
### GetI4 () {: aria-label='Functions' }
#### int GetI4 ( ) {: .copyable aria-label='Functions' }
Used to store the ShopItemId of pickups.
___
### GetI5 () {: aria-label='Functions' }
#### int GetI5 ( ) {: .copyable aria-label='Functions' }

___
### GetI6 () {: aria-label='Functions' }
#### int GetI6 ( ) {: .copyable aria-label='Functions' }

___
### GetI7 () {: aria-label='Functions' }
#### int GetI7 ( ) {: .copyable aria-label='Functions' }

___
### GetI8 () {: aria-label='Functions' }
#### int GetI8 ( ) {: .copyable aria-label='Functions' }

___
### GetInitSeed () {: aria-label='Functions' }
#### int GetInitSeed ( ) {: .copyable aria-label='Functions' }

___
### GetPos () {: aria-label='Functions' }
#### [Vector](Vector.md) GetPos ( ) {: .copyable aria-label='Functions' }

___
### GetSpawnerType () {: aria-label='Functions' }
#### [EntityType](https://wofsauge.github.io/IsaacDocs/rep/enums/EntityType.html) GetSpawnerType ( ) {: .copyable aria-label='Functions' }

___
### GetSpawnerVariant () {: aria-label='Functions' }
#### int GetSpawnerVariant ( ) {: .copyable aria-label='Functions' }

___
### GetSubType () {: aria-label='Functions' }
#### int GetSubType ( ) {: .copyable aria-label='Functions' }

___
### GetType () {: aria-label='Functions' }
#### [EntityType](https://wofsauge.github.io/IsaacDocs/rep/enums/EntityType.html) GetType ( ) {: .copyable aria-label='Functions' }

___
### GetU1 () {: aria-label='Functions' }
#### int GetU1 ( ) {: .copyable aria-label='Functions' }

___
### GetVariant () {: aria-label='Functions' }
#### int GetVariant ( ) {: .copyable aria-label='Functions' }

___
### SetB1 () {: aria-label='Functions' }
#### void SetB1 ( boolean B1 ) {: .copyable aria-label='Functions' }

___
### SetB2 () {: aria-label='Functions' }
#### void SetB2 ( boolean B2 ) {: .copyable aria-label='Functions' }

___
### SetF1 () {: aria-label='Functions' }
#### void SetF1 ( float Num ) {: .copyable aria-label='Functions' }

___
### SetF2 () {: aria-label='Functions' }
#### void SetF2 ( float Num ) {: .copyable aria-label='Functions' }

___
### SetI1 () {: aria-label='Functions' }
#### void SetI1 ( int Num ) {: .copyable aria-label='Functions' }

___
### SetI2 () {: aria-label='Functions' }
#### void SetI2 ( int Num ) {: .copyable aria-label='Functions' }
Used to store the charge of an active item pickup
___
### SetI3 () {: aria-label='Functions' }
#### void SetI3 ( int Num ) {: .copyable aria-label='Functions' }
Used to store the shop price of pickups.
___
### SetI4 () {: aria-label='Functions' }
#### void SetI4 ( int Num ) {: .copyable aria-label='Functions' }
Used to store the ShopItemId of pickups.
___
### SetI5 () {: aria-label='Functions' }
#### void SetI5 ( int Num ) {: .copyable aria-label='Functions' }

___
### SetI6 () {: aria-label='Functions' }
#### void SetI6 ( int Num ) {: .copyable aria-label='Functions' }

___
### SetI7 () {: aria-label='Functions' }
#### void SetI7 ( int Num ) {: .copyable aria-label='Functions' }

___
### SetI8 () {: aria-label='Functions' }
#### void SetI8 ( int Num ) {: .copyable aria-label='Functions' }

___
### SetPos () {: aria-label='Functions' }
#### void SetPos ( [Vector](Vector.md) Pos ) {: .copyable aria-label='Functions' }

___
### SetSubType () {: aria-label='Functions' }
#### void SetSubType ( int SubType ) {: .copyable aria-label='Functions' }

___
### SetType () {: aria-label='Functions' }
#### void SetType ( [EntityType](https://wofsauge.github.io/IsaacDocs/rep/enums/EntityType.html) Type ) {: .copyable aria-label='Functions' }

___
### SetU1 () {: aria-label='Functions' }
#### void SetU1 ( int Num ) {: .copyable aria-label='Functions' }

___
### SetVariant () {: aria-label='Functions' }
#### void SetVariant ( int Variant ) {: .copyable aria-label='Functions' }

___

## Minimap Icon Functions

### ClearMinimapIconOverride () {: aria-label='Minimap Icon Functions' }
#### void ClearMinimapIconOverride ( ) {: .copyable aria-label='Minimap Icon Functions' }
Removes any existing minimap icon override for this entity.

___
### GetMinimapIcon () {: aria-label='Minimap Icon Functions' }
#### [MinimapIcon](MinimapIcon.md) GetMinimapIcon ( ) {: .copyable aria-label='Minimap Icon Functions' }
Gets the minimap icon that would currently be used for the entity.

Returns `nil` if no icon would be shown.

___
### GetMinimapIconOverride () {: aria-label='Minimap Icon Functions' }
#### [MinimapIcon](MinimapIcon.md) GetMinimapIconOverride ( ) {: .copyable aria-label='Minimap Icon Functions' }
If the entity has a minimap icon override set, returns it. Returns `nil` otherwise.

___
### HideMinimapIcon () {: aria-label='Minimap Icon Functions' }
#### void HideMinimapIcon ( ) {: .copyable aria-label='Minimap Icon Functions' }
Unique override that prevents this entity from creating a minimap icon at all.

___
### SetMinimapIconOverride () {: aria-label='Minimap Icon Functions' }
#### void SetMinimapIconOverride ( [string](enums/MinimapIconGroup.md) Group, [MinimapIconPriority](enums/MinimapIconPriority.md) Priority, string Animation, int Frame, [ModReference](https://wofsauge.github.io/IsaacDocs/rep/ModReference.html) Mod = nil ) {: .copyable aria-label='Minimap Icon Functions' }
Allows setting a persistent override to the icon for this specific entity. Not entities of its type - this SPECIFIC one, for as long as that same instance of it persists, even if you leave the room or quit and continue.

Providing your [ModReference](https://wofsauge.github.io/IsaacDocs/rep/ModReference.html) (the table returned by the `RegisterMod` function) is technically optional, but is reccomended in case multiple mods define animations with the same names in their respective content anm2s. Providing this guaruntees the icon only comes from your mod's content folder (unless you are using a vanilla icon).

___
