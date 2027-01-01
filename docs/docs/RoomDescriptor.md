---
tags:
  - Class
---
# Class "RoomDescriptor"

## Modified Variables

### AllowedDoors {: aria-label='Modified Variables' }
#### DoorSet AllowedDoors {: .copyable aria-label='Modified Variables' }
Now properly returns a value.

Returns a bitmask corresponding to which door slots are currently enabled.

Doors are typically only included in this bitmask when there is a door currently present, even if the room would allow a door in that slot.

???+ example "Example"
    This tests if the DoorSlot `LEFT0` is enabled.
    ```lua
    if roomDesc.AllowedDoors & (1 << DoorSlot.LEFT0) ~= 0 then
        print("Room has a door in slot LEFT0")
    end
    ```

___

## Functions

### AddRestrictedGridIndex () {: aria-label='Functions' }
#### void AddRestrictedGridIndex ( int GridIndex ) {: .copyable aria-label='Functions' }

___
### CreateGroup () {: aria-label='Functions' }
[ ](#){: .static .tooltip .badge }
#### static int CreateGroup ( string groupName ) {: .copyable aria-label='Functions' }

Creates a new unique group id for `SetGroup`

???+ warning "Errors"
    The function will error if a group with the specified name already exists.

___
### GetDecoSaveState () {: aria-label='Functions' }
#### [EntitiesSaveStateVector](EntitiesSaveStateVector.md) GetDecoSaveState ( ) {: .copyable aria-label='Functions' }

___
### GetDimension () {: aria-label='Functions' }
#### [Dimension](enums/Dimension.md) GetDimension ( ) {: .copyable aria-label='Functions' }
Returns the [Dimension](enums/Dimension.md) that this room exists in.

___
### GetEntitiesSaveState () {: aria-label='Functions' }
#### [EntitiesSaveStateVector](EntitiesSaveStateVector.md) GetEntitiesSaveState ( ) {: .copyable aria-label='Functions' }

___
### GetErrorTrinketEffect () {: aria-label='Functions' }
#### [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) GetErrorTrinketEffect ( ) {: .copyable aria-label='Functions' }
Returns the current effect that would be mimicked by the "Error" trinket (`TrinketType.TRINKET_ERROR`) for a player in this room.

Note that this effect is based entirely on the [SpawnSeed](https://wofsauge.github.io/IsaacDocs/rep/RoomDescriptor.html#spawnseed).

### GetGridEntitiesSaveState () {: aria-label='Functions' }
#### [GridEntitiesSaveStateVector](GridEntitiesSaveStateVector.md) GetGridEntitiesSaveState ( ) {: .copyable aria-label='Functions' }

___
### GetGroup () {: aria-label='Functions' }
#### int GetGroup ( ) {: .copyable aria-label='Functions' }

???- "Usage"
    `Group` is only used by effects that need to randomly select a room to warp to (e.g. Teleport, Gold Pill Teleport, etc.).
    A room can only be selected if its group is either RoomGroup.GROUP_NONE or matches the current room's group.

    By default, all rooms use `RoomGroup.GROUP_NONE`. The only exception is Ultra Secret Rooms, which are assigned a different group by the game during level generation.

___
### GetGroupByName () {: aria-label='Functions' }
[ ](#){: .static .tooltip .badge }
#### static int? GetGroupByName ( string groupName ) {: .copyable aria-label='Functions' }

Returns the group id tied to the specified name.

Returns `nil` if the name has not been registered.

___
### GetNeighboringRooms () {: aria-label='Functions' }
#### table GetNeighboringRooms ( ) {: .copyable aria-label='Functions' }
Returns a table that maps [DoorSlot](https://wofsauge.github.io/IsaacDocs/rep/enums/DoorSlot.html) to [RoomDescriptor](https://wofsauge.github.io/IsaacDocs/rep/RoomDescriptor.html) for all of the current neighbors of this room.

Don't use `ipairs` to iterate over this, use `pairs`!

???- example "Example Code"
	```lua
	-- Returns true if the room has a neighboring secret room.
	local function HasSecretRoomNeighbor(roomDesc)
		for doorSlot, neighborDesc in pairs(roomDesc:GetNeighboringRooms()) do
			local roomType = neighborDesc.Data.Type
			if roomType == RoomType.ROOM_SECRET or roomType == RoomType.ROOM_SUPERSECRET or roomType == RoomType.ROOM_ULTRASECRET then
				return true
			end
		end
		return false
	end
	```

___
### GetRestrictedGridIndexes () {: aria-label='Functions' }
#### int[] GetRestrictedGridIndexes ( ) {: .copyable aria-label='Functions' }

___
### GetTaintedKeeperCoinSpawns () {: aria-label='Functions' }
#### int GetTaintedKeeperCoinSpawns ( ) {: .copyable aria-label='Functions' }
Prevent coin spawn from killed enemies on room reenter when counter reaches 10.

___
### GetValidNeighborPlacementLocations () {: aria-label='Functions' }
#### int[] GetValidNeighborPlacementLocations ( [RoomConfigRoom](https://wofsauge.github.io/IsaacDocs/rep/RoomConfig_Room.html) RoomConfig, boolean AllowMultipleDoors = true, boolean AllowSpecialNeighbors = false ) {: .copyable aria-label='Functions' }
#### int[] GetValidNeighborPlacementLocations ( [RoomShape](https://wofsauge.github.io/IsaacDocs/rep/enums/RoomShape.html) RoomShape = 1, [DoorMask](enums/DoorMask.md) DoorMask = -1, boolean AllowMultipleDoors = true, boolean AllowSpecialNeighbors = false ) {: .copyable aria-label='Functions' }
Returns a table of room grid indices that would be valid locations to place the specified room as a neighbor of this room using [TryPlaceRoom](Level.md#tryplaceroom).

See [TryPlaceRoom](Level.md#tryplaceroom) for more information on room placement and example code.

___
### InitSeeds () {: aria-label='Functions' }
#### void InitSeeds ( [RNG](RNG.md) RNG ) {: .copyable aria-label='Functions' }

___
### SetGroup () {: aria-label='Functions' }
#### void SetGroup ( int group ) {: .copyable aria-label='Functions' }

It is suggested to use CreateGroup instead of setting an arbitrary group.

???- "Usage"
    `Group` is only used by effects that need to randomly select a room to warp to (e.g. Teleport, Gold Pill Teleport, etc.).
    A room can only be selected if its group is either RoomGroup.GROUP_NONE or matches the current room's group.

    By default, all rooms use `RoomGroup.GROUP_NONE`. The only exception is Ultra Secret Rooms, which are assigned a different group by the game during level generation.

___
### SetTaintedKeeperCoinSpawns () {: aria-label='Functions' }
#### void SetTaintedKeeperCoinSpawns ( int Num ) {: .copyable aria-label='Functions' }

___

## Minimap Icon Functions

### ClearMinimapIconOverride () {: aria-label='Minimap Icon Functions' }
#### void ClearMinimapIconOverride ( ) {: .copyable aria-label='Minimap Icon Functions' }
Removes any existing minimap icon override for this room.

___
### GetMinimapIcon () {: aria-label='Minimap Icon Functions' }
#### [MinimapIcon](MinimapIcon.md) GetMinimapIcon ( ) {: .copyable aria-label='Minimap Icon Functions' }
Gets the minimap icon that would currently be used for the room.

Returns `nil` if no icon would be shown.

___
### GetMinimapIconOverride () {: aria-label='Minimap Icon Functions' }
#### [MinimapIcon](MinimapIcon.md) GetMinimapIconOverride ( ) {: .copyable aria-label='Minimap Icon Functions' }
If the room has a minimap icon override set, returns it. Returns `nil` otherwise.

___
### HideMinimapIcon () {: aria-label='Minimap Icon Functions' }
#### void HideMinimapIcon ( ) {: .copyable aria-label='Minimap Icon Functions' }
Unique override that prevents this room from creating a minimap icon at all, if it normally would due to its type.

___
### SetMinimapIconOverride () {: aria-label='Minimap Icon Functions' }
#### void SetMinimapIconOverride ( string Animation, int Frame, [ModReference](https://wofsauge.github.io/IsaacDocs/rep/ModReference.html) Mod = nil ) {: .copyable aria-label='Minimap Icon Functions' }
Allows setting a persistent override to the icon for this specific room. Stays even if you quit and continue.

Providing your [ModReference](https://wofsauge.github.io/IsaacDocs/rep/ModReference.html) (the table returned by the `RegisterMod` function) is technically optional, but is reccomended in case multiple mods define animations with the same names in their respective content anm2s. Providing this guaruntees the icon only comes from your mod's content folder (unless you are using a vanilla icon).

___

## Variables

### BossDeathSeed {: aria-label='Variables' }
#### const int BossDeathSeed {: .copyable aria-label='Variables' }

___
### Doors {: aria-label='Variables' }
#### const int[] Doors {: .copyable aria-label='Variables' }
Allows you to check which level grid index each [DoorSlot](https://wofsauge.github.io/IsaacDocs/rep/enums/DoorSlot.html) in the room connects to.

For example, `roomdesc.Doors[DoorSlot.UP0]` provides the level grid index that the upwards door would connect to.

The value will be `-1` if the [RoomShape](https://wofsauge.github.io/IsaacDocs/rep/enums/RoomShape.html) does not allow a door in that slot.

Note that this typically provides a valid index even if there is no door present, and even if the room itself does not allow a door in that slot.

___
