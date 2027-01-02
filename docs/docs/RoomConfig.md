---
tags:
  - Global
  - Class
---
# Global Class "RoomConfig"

???+ info
    You can get this class by using the RoomConfig global table.

    **Note that to call these functions, you must use a `.` (period) instead of a `:` (colon)!**
    
    ???+ example "Example Code"
        ```lua
        local roomConfigStage = RoomConfig.GetStage(StbType.BASEMENT)
        ```
        
## Functions

### AddRooms () {: aria-label='Functions' }
#### [RoomConfigRoom](RoomConfigRoom.md)[] AddRooms ( [StbType](enums/StbType.md) Stage, int Mode, table[] Rooms ) {: .copyable aria-label='Functions' }

Adds the provided Lua Rooms to the specified RoomConfigSet. For details on how to generate Lua Rooms, refer to the [Custom StageAPI Github page](https://github.com/Meowlala/BOIStageAPI15/tree/master).

The function returns a table containing the placed RoomConfigRoom objects, in the same order as the input `Rooms` table. If a room at a given index could not be converted into a valid RoomConfigRoom, the corresponding entry in the returned table will be nil instead.

___
### GetMinimapIcon () {: aria-label='Functions' }
#### [MinimapIcon](MinimapIcon.md) GetMinimapIcon ( [RoomType](https://wofsauge.github.io/IsaacDocs/rep/enums/RoomType.html) Type, int SubType = -1, [StbType](enums/StbType.md) StageID = -1 ) {: .copyable aria-label='Functions' }
Returns the minimap icon that would be used for the specified room. Returns nil if no icon would be shown.

___
### GetRandomRoom () {: aria-label='Functions' }
#### [RoomConfigRoom](https://wofsauge.github.io/IsaacDocs/rep/RoomConfig_Room.html) GetRandomRoom ( int Seed, boolean ReduceWeight, [StbType](enums/StbType.md) Stage, [RoomType](https://wofsauge.github.io/IsaacDocs/rep/enums/RoomType.html) Type, [RoomShape](https://wofsauge.github.io/IsaacDocs/rep/enums/RoomShape.html) Shape = RoomShape.NUM_ROOMSHAPES, int MinVariant = 0, int MaxVariant = -1, int MinDifficulty = 0, int MaxDifficulty = 10, int RequiredDoors = 0, int Subtype = -1, int Mode = -1 ) {: .copyable aria-label='Functions' }
Returns a RoomConfigRoom corresponding to the given params.

___
### GetRoomByStageTypeAndVariant () {: aria-label='Functions' }
#### [RoomConfigRoom](https://wofsauge.github.io/IsaacDocs/rep/RoomConfig_Room.html) GetRoomByStageTypeAndVariant ( [StbType](enums/StbType.md) Stage, [RoomType](https://wofsauge.github.io/IsaacDocs/rep/enums/RoomType.html) Type, int Variant, int Mode = -1 ) {: .copyable aria-label='Functions' }
Returns a RoomConfigRoom corresponding to the given params.

___
### GetStage () {: aria-label='Functions' }
#### [RoomConfigStage](RoomConfigStage.md) GetStage ( [StbType](enums/StbType.md) Stage ) {: .copyable aria-label='Functions' }

___
### HideMinimapIcon () {: aria-label='Functions' }
#### void HideMinimapIcon ( [RoomType](https://wofsauge.github.io/IsaacDocs/rep/enums/RoomType.html) Type, int SubType, [StbType](enums/StbType.md) StageID ) {: .copyable aria-label='Functions' }
Makes the specified room not have a minimap icon at all, even if its type would normally have one.

___
### LoadStb () {: aria-label='Functions' }
#### [RoomConfigRoom](RoomConfigRoom.md)[] LoadStb ( [StbType](enums/StbType.md) Stage, int Mode, string StbFileName ) {: .copyable aria-label='Functions' }

Adds the rooms from the provided `.stb` file to the specified RoomConfigSet. Files can only be loaded starting from the `.../content(-repentogon)/rooms/` folder of all mods (so you should not include `content/rooms/` in your path).

If files from multiple mods match the filename, they will all be loaded.

___
### SetMinimapIcon () {: aria-label='Functions' }
#### void SetMinimapIcon ( [RoomType](https://wofsauge.github.io/IsaacDocs/rep/enums/RoomType.html) Type, int SubType, [StbType](enums/StbType.md) StageID, string Animation, int Frame, [ModReference](https://wofsauge.github.io/IsaacDocs/rep/ModReference.html) Mod = nil ) {: .copyable aria-label='Functions' }
Changes the minimap icon that would be used for a given room.

The SubType and StageID parameters allow you to set icons to a more specific set of rooms (-1 can be used as wildcards). The StageID in particular allows you to make it so that the icon is only applied to rooms of the given [RoomType](https://wofsauge.github.io/IsaacDocs/rep/enums/RoomType.html) that were loaded from the `.stb` file corresponding to the StageID. You can load a custom `.stb` file with a custom [StbType](enums/StbType.md) value using [stages.xml](xml/stages.md) (you can define a room set without actually making it an accessible stage, see the docs for [stages.xml](xml/stages.md)).

Providing your [ModReference](https://wofsauge.github.io/IsaacDocs/rep/ModReference.html) (the table returned by the `RegisterMod` function) is technically optional, but is reccomended in case multiple mods define animations with the same names in their respective content anm2s. Providing this guaruntees the icon only comes from your mod's content folder (unless you are using a vanilla icon).

___
