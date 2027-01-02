# Custom Off-Grid Rooms

Custom "Off-Grid" rooms are rooms similar to Devil/Angel rooms, existing separately from the main level layout and using negative GridIndex values. REPENTOGON allows you to dynamically reserve IDs for these rooms based on name strings, and create them as needed or warp the player to them. These rooms and their contents naturally persist on quit and continue, with no additional management required.

### Important Functions

- int Isaac.[RegisterCustomOffGridRoomIndex](../Isaac.md#registercustomoffgridroomindex)(string Name, bool Persistent = false)
    - Reserves an index for your custom off-grid room. If the given name is already registers, just returns the existing index.
    - Setting `Persistent` to `true` will make the room persist between floors, like the Lil' Portal room added in Repentance+.
- int Isaac.[GetCustomOffGridRoomIndex](../Isaac.md#getcustomoffgridroomindex)(string Name)
    - If the given name was used to reserve a custom off-grid room index, returns that index. Otherwise, returns nil.
    - Prefer to use this function over the registration function if you just want to fetch or check an index.
- int Game():GetLevel():[InitializeCustomOffGridRoom](../Level.md#initializecustomoffgridroom)(int GridRoomIndex, [RoomConfigRoom](RoomConfigRoom.md) Layout, [RNG](https://wofsauge.github.io/IsaacDocs/rep/RNG.html) OptionalRng = nil)
    - Initializes the targeted custom off-grid index with the provided room layout.
    - If the room is already initialized, the existing room and its contents will be deleted and reset.
    - Providing an RNG is optional. By default, the game's internal RNG object for level generation will be used.
- [GridEntityDoor](https://wofsauge.github.io/IsaacDocs/rep/GridEntityDoor.html) Game():GetRoom():[TrySpawnCustomSpecialDoor](../Room.md#tryspawncustomspecialdoor)(int TargetRoomIndex, [DoorSlot](https://wofsauge.github.io/IsaacDocs/rep/enums/DoorSlot.html) Slot = -1)
    - Allows spawning a temporary door that leads to (or from) custom off-grid rooms, similar to devil deal doors. Disappears after the player leaves the room.
- void Game():[StartRoomTransition](https://wofsauge.github.io/IsaacDocs/rep/Game.html#startroomtransition)(...)
    - `TrySpawnCustomSpecialDoor` above is useful, but since it requires unoccupied door slots it may be somewhat restrictive. `StartRoomTransition` is a good option for any more customized transitions to your custom off-grid room, including "fake" crawlspaces, ladders, or doors that you implemented.
    - Tip: Setting `Game():GetLevel().LeaveDoor` before starting the transition can help control the direction from which the player enters the new room.

### Example

The following example generates an off-grid library, and spawns a green door leading to it in every on-grid special room where the door can fit somewhere.

```lua
local mod = RegisterMod("Custom Off-Grid Room Test", 1)

-- A unique name is required to reserve an index.
-- It would cause issues to use the same string as another mod,
-- so include something distinct, like the name of your mod.
local OFF_GRID_NAME = "MY_COOL_OFF_GRID_ROOM"

-- Registering your index immediately on mod load is the easiest option in most cases,
-- but you can register indices at any time if you want to create rooms dynamically.
-- Attempting to register using the same name multiple times is not an issue, it will return the same ID.
local OFF_GRID_INDEX = Isaac.RegisterCustomOffGridRoomIndex("OFF_GRID_NAME", false)

mod:AddCallback(ModCallbacks.MC_POST_NEW_LEVEL, function()
	local rng = Game():GetLevel():GetDevilAngelRoomRNG()

	-- Fetch a library room layout.
	local room = RoomConfig.GetRandomRoom(rng:Next(), true, StbType.SPECIAL_ROOMS, RoomType.ROOM_LIBRARY, RoomShape.ROOMSHAPE_1x1, 0, -1, 0, 10, 15, -1, -1)

	-- Initialize the off-grid room.
	Game():GetLevel():InitializeCustomOffGridRoom(OFF_GRID_INDEX, room)
end)

mod:AddCallback(ModCallbacks.MC_POST_NEW_ROOM, function()
	-- Try to spawn a green door leading to the off-grid library inside every on-grid special room.
	if Game():GetLevel():GetCurrentRoomIndex() > -1 and Game():GetRoom():GetType() ~= RoomType.ROOM_DEFAULT then
		local door = Game():GetRoom():TrySpawnCustomSpecialDoor(OFF_GRID_INDEX)
		if door then
			-- Makes the door frame green
			door:GetSprite():GetLayer(3):SetColor(Color(1,1,1,1,0,0,0,0,1,0,1))
			door:SetLocked(false)
		end
	end
end)
```
