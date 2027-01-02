---
tags:
  - Global
  - Class
---
# Global Class "Isaac"
## Modified Functions

### FindByType () {: aria-label='Modified Functions' }
#### [Entity](Entity.md)[] FindByType ( [EntityType](https://wofsauge.github.io/IsaacDocs/rep/enums/EntityType.html) Type, int Variant = -1, int SubType = -1, boolean Cache = false, boolean IgnoreFriendly = false ) {: .copyable aria-label='Modified Functions' }
Same as vanilla, but much faster.

___
### FindInRadius () {: aria-label='Modified Functions' }
#### [Entity](Entity.md)[] FindInRadius ( [Vector](Vector.md) Position, float Radius, [EntityPartition](https://wofsauge.github.io/IsaacDocs/rep/enums/EntityPartition.html) Partitions = 0xFFFFFFFF  ) {: .copyable aria-label='Modified Functions' }
Same as in vanilla, but much faster and with fixed search for effects.

___
### GetRoomEntities () {: aria-label='Modified Functions' }
#### [Entity](Entity.md)[] GetRoomEntities ( ) {: .copyable aria-label='Modified Functions' }
Same as vanilla, but much faster.

___
## Functions

### AllMarksFilled () {: aria-label='Functions' }
#### int AllMarksFilled ( [PlayerType](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerType.html) Character) {: .copyable aria-label='Functions' }
Checks if a given character has completed all marks and returns an integer representing the highest difficulty it was accomplished in.

???- info "Note"
	The difficulties are as follows:

	- `0` - None
	- `1` - Normal
	- `2` - Hard

___
### AllTaintedCompletion () {: aria-label='Functions' }
#### int AllTaintedCompletion ( [PlayerType](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerType.html) Character, [TaintedMarksGroup](enums/TaintedMarksGroup.md) Group) {: .copyable aria-label='Functions' }
Checks if a given character has completed all the tainted unlock-related marks and returns an integer representing the highest difficulty it was accomplished in.

???- info "Note"
	The difficulties are as follows:

	- `0` - None
	- `1` - Normal
	- `2` - Hard

___
### CanStartTrueCoop () {: aria-label='Functions' }
#### boolean CanStartTrueCoop ( ) {: .copyable aria-label='Functions' }

___
### CenterCursor () {: aria-label='Functions' }
#### void CenterCursor ( ) {: .copyable aria-label='Functions' }
Moves the windows mouse cursor to the center of the game's window. This is incredibly niche but useful if you want to use cursor controls for anything fancy and have full control over it. It wont move the cursor if Isaac.exe becomes out of focus.

???- info "Note"
    Take in mind the screen center is NOT the center of the room necessarily, it's just the center of the game's window(center of the actual screen if you are on fullscreen).

___
### ClearChallenge () {: aria-label='Functions' }
#### void ClearChallenge ( int challengeid) {: .copyable aria-label='Functions' }
Sets the challenge of the corresponding `challengeid` to completed.

___
### ClearCompletionMarks () {: aria-label='Functions' }
#### void ClearCompletionMarks ( [PlayerType](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerType.html) Character) {: .copyable aria-label='Functions' }
Deletes all completion marks for a given character.

___
### CreateTimer () {: aria-label='Functions' }
#### [EntityEffect](https://wofsauge.github.io/IsaacDocs/rep/EntityEffect.html) CreateTimer ( function Function, int Interval, int Times, boolean Persistent ) {: .copyable aria-label='Functions' }
Spawns a timer EntityEffect. This entity will starting running `Function` function after `Interval` frames, and will repeat it `Times` amount of times. `Persistent` controls whether or not this timer "dies" in the current room, or persists across rooms.

???- info "Timer behavior"
    This timer is called every game update. This means the timer only takes into consideration frames in which the game is actively running, not paused, and uses update frames for its Delay parameter (30 frames per second). 
	
	If your use case requires that a timer takes paused time into account, stick with a custom timer running on a RENDER callback.

___
### CreateWeapon () {: aria-label='Functions' }
#### [Weapon](Weapon.md) CreateWeapon ( [WeaponType](https://wofsauge.github.io/IsaacDocs/rep/enums/WeaponType.html) Type, [Entity](Entity.md) Owner ) {: .copyable aria-label='Functions' }
Creates and returns a [Weapon](Weapon.md) object. It is not automatically useable by `owner` and [EntityPlayer:SetWeapon](EntityPlayer.md#setweapon) must be used in tandem.
___
### DestroyWeapon () {: aria-label='Functions' }
#### void DestroyWeapon ( [Weapon](Weapon.md) Weapon ) {: .copyable aria-label='Functions' }
Destroys the provided [Weapon](Weapon.md) object.

___
### DrawLine () {: aria-label='Functions' }
#### void DrawLine ( [Vector](Vector.md) StartPos, [Vector](Vector.md) EndPos, [KColor](https://wofsauge.github.io/IsaacDocs/rep/KColor) StartColor, [KColor](https://wofsauge.github.io/IsaacDocs/rep/KColor) EndColor, int Thickness ) {: .copyable aria-label='Functions' }
Draws a line between the two given positions this render frame.

___
### DrawQuad () {: aria-label='Functions' }
#### void DrawQuad ( [Vector](Vector.md) TopLeftPos, [Vector](Vector.md) TopRightPos, [Vector](Vector.md) BottomLeftPos, [Vector](Vector.md) BottomRightPos, [KColor](https://wofsauge.github.io/IsaacDocs/rep/KColor) Color, int Thickness ) {: .copyable aria-label='Functions' }
Draws a line between the two given positions this render frame. Internally the game uses its own struct for this, DestinationQuad, but I haven't gotten to adding that to Lua yet :crocodile:

___
### FillCompletionMarks () {: aria-label='Functions' }
#### void FillCompletionMarks ( [PlayerType](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerType.html) Character) {: .copyable aria-label='Functions' }
Completes all completion marks for a given character.
___
### FindInCapsule () {: aria-label='Functions' }
#### [Entity](Entity.md)[] FindInCapsule ( [Capsule](Capsule.md) Capsule, [EntityPartitions](https://wofsauge.github.io/IsaacDocs/rep/enums/EntityPartition.html) Partitions = -1 ) {: .copyable aria-label='Functions' }
Return entities inside of given capsule, filtered by partitions mask.
___
### FindTargetPit () {: aria-label='Functions' }
#### int FindTargetPit ( [Vector](Vector.md) Position, [Vector](Vector.md) TargetPosition, int PitIndex = -1 ) {: .copyable aria-label='Functions' }

___
### GetAchievementIdByName () {: aria-label='Functions' }
#### int GetAchievementIdByName ( string Name ) {: .copyable aria-label='Functions' }
Gets the Achievement ID By Name.
___
### GetAllowedDoorsMaskForRoomShape () {: aria-label='Functions' }
#### [DoorMask](enums/DoorMask.md) GetAllowedDoorsMaskForRoomShape ( [RoomShape](https://wofsauge.github.io/IsaacDocs/rep/enums/RoomShape.html) RoomShape ) {: .copyable aria-label='Functions' }
Returns a [DoorMask](enums/DoorMask.md) representing all [DoorSlots](https://wofsauge.github.io/IsaacDocs/rep/enums/DoorSlot.html) allowed for the given [RoomShape](https://wofsauge.github.io/IsaacDocs/rep/enums/RoomShape.html).

___
### GetAxisAlignedUnitVectorFromDir () {: aria-label='Functions' }
#### [Vector](Vector.md) GetAxisAlignedUnitVectorFromDir ( [Direction](https://wofsauge.github.io/IsaacDocs/rep/enums/Direction.html) Direction = -1 ) {: .copyable aria-label='Functions' }

___
### GetBabyIdByName () {: aria-label='Functions' }
#### int GetBabyIdByName ( string CoopBabyName ) {: .copyable aria-label='Functions' }

___
### GetBackdropIdByName () {: aria-label='Functions' }
#### int GetBackdropIdByName ( string BackdropName ) {: .copyable aria-label='Functions' }

___
### GetBossColorIdxByName () {: aria-label='Functions' }
#### int GetBossColorIdxByName ( string Name ) {: .copyable aria-label='Functions' }
Gets the boss color idx By Name, the idx is usually the subtype the boss needs to become the desired color. Granted, you actually need to give your color entry a name on the xml for this to work (suffix wont work usually, since its not mandatory).
___
### GetBossIdByName () {: aria-label='Functions' }
#### [BossType](BossType.md) GetBossIdByName ( string Name ) {: .copyable aria-label='Functions' }
Allows getting the ID of a custom boss. See [bossportraits.xml](xml/bossportraits.md).

___
### GetButtonsSprite () {: aria-label='Functions' }
#### [Sprite](Sprite.md) GetButtonsSprite ( ) {: .copyable aria-label='Functions' }
Controllers buttons sprite

___
### GetClipboard () {: aria-label='Functions' }
#### string GetClipboard ( ) {: .copyable aria-label='Functions' }
Gets the contents of the clipboard as long as they are in text form, otherwise it will just return nil.
___
### GetCollectibleSpawnPosition () {: aria-label='Functions' }
#### [Vector](Vector.md) GetCollectibleSpawnPosition ( [Vector](Vector.md) Position ) {: .copyable aria-label='Functions' }

___
### GetCompletionMark () {: aria-label='Functions' }
#### int GetCompletionMark ( [PlayerType](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerType.html) Character, [CompletionType](enums/CompletionType.md) Mark) {: .copyable aria-label='Functions' }
Gets a completion mark value for a specific character, value from `0` to `2` (0 = not accomplished, 1 = normal, 2 = hard).

___
### GetCompletionMarkData () {: aria-label='Functions' }
#### table GetCompletionMarkData ( string ModId, string PlayerName ) {: .copyable aria-label='Functions' }
Returns a table containing all the marks for a character like `GetCompletionMarks`, but allows you to get the saved marked for a character that doesn't currently map to a `PlayerType`.

Can be used to obtain marks for a character from a disabled mod, OR to assist in tranferring marks if a character needed to be renamed.

"ModId" is usually the workshop ID of the mod as a string, or the mod's `directory` attribute for non-workshop mods.

___
### GetCompletionMarks () {: aria-label='Functions' }
#### table GetCompletionMarks ( [PlayerType](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerType.html) Character) {: .copyable aria-label='Functions' }
Returns a table containing all the marks for the character.

???- info "Table structure & usage"
	- The table has the following fields: 
		* PlayerType: containing the [PlayerType](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerType.html) associated to the marks
		* MomsHeart: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* Isaac: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* Satan: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* BossRush: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* BlueBaby: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* Lamb: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* MegaSatan: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* UltraGreed: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* Hush: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* UltraGreedier: Mostly redundant with UltraGreed when it has a value of 2, no need to set it
		* Delirium: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* Mother: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* Beast: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
			```lua
			local marks = Isaac.GetCompletionMarks(0)
			if (marks.MomsHeart > 0) then
				print("got mom")
			end
			if (marks.Lamb >= 2) then
				print("GOATED ON H4RD")
			end
			if (Isaac.GetCompletionMarks(0).Delirium > 0) then --doing it the lazy way, fitting deliriums theme
				print("Got Deli")
			end
			```

___
### GetCurrentStageConfigId () {: aria-label='Functions' }
#### [StbType](enums/StbType.md) GetCurrentStageConfigId ( ) {: .copyable aria-label='Functions' }
Gets the current stageconfigId/stbType, or whatever you wanna call the id of the stages.xml, for the current stage.
___
### GetCursorSprite () {: aria-label='Functions' }
#### [Sprite](Sprite.md) GetCursorSprite ( ) {: .copyable aria-label='Functions' }
Returns the cursor sprite that is rendered when ``Options.MouseControl`` is set to true. 

___
### GetCustomOffGridRoomIndex () {: aria-label='Functions' }
#### int GetCustomOffGridRoomIndex ( string Name ) {: .copyable aria-label='Functions' }
If the provided name was used to register a [custom off-grid room](examples/OffGridRooms.md) index, returns that index. Otherwise, returns nil.

___
### GetCustomOffGridRoomName () {: aria-label='Functions' }
#### int GetCustomOffGridRoomName ( int GridRoomIndex ) {: .copyable aria-label='Functions' }
If the provided negative index corresponds to a [custom off-grid room](examples/OffGridRooms.md), returns the name used to register that index. Otherwise, returns nil.

___
### GetCutsceneIdByName () {: aria-label='Functions' }
#### table GetCutsceneIdByName ( string Name ) {: .copyable aria-label='Functions' }
Gets the Cutscene ID By Name.

___
### GetDwmWindowAttribute () {: aria-label='Functions' }
#### [DwmWindowAttribute](enums/DwmWindowAttribute.md) GetDwmWindowAttribute ( ) {: .copyable aria-label='Functions' }

___
### GetEntitySubTypeByName () {: aria-label='Functions' }
#### int GetEntitySubTypeByName ( string Name ) {: .copyable aria-label='Functions' }
Gets the entity SubType by entity name.

___
### GetGiantBookIdByName () {: aria-label='Functions' }
#### int GetGiantBookIdByName ( string Name ) {: .copyable aria-label='Functions' }
Gets a GiantBook Id by name. For vanilla giantbooks, the png filename, from the gfx xml attribute, is used as the giantbook name.

___
### GetLoadedModules () {: aria-label='Functions' }
#### table GetLoadedModules ( ) {: .copyable aria-label='Functions' }
Returns a key - value table containing all loaded script files, where the key is the name or path of a given script file, and the value the return value of that file after loading. (In most cases its true or a table)

___
### GetLocalizedString () {: aria-label='Functions' }
#### string GetLocalizedString ( string Category, string Key, int Language ) {: .copyable aria-label='Functions' }
#### string GetLocalizedString ( string Category, string Key, string LanguageCode ) {: .copyable aria-label='Functions' }
Returns the translation string associated with the given key in the given category. The translation is given in the language ID/language code given as parameter.

___
### GetModChallengeClearCount () {: aria-label='Functions' }
#### int GetModChallengeClearCount ( int challengeid ) {: .copyable aria-label='Functions' }
Returns the number of times a custom challenge was cleared. It resets if its ever set as not Done.
___
### GetModChallengeCompletionData () {: aria-label='Functions' }
#### boolean GetModChallengeCompletionData ( string ModId, string ChallengeName ) {: .copyable aria-label='Functions' }
Allows checking if a specific modded challenge has been completed by name. Works for challenges from mods that are not currently enabled, or have been renamed.

"ModId" is usually the workshop ID of the mod as a string, or the mod's `directory` attribute for non-workshop mods.

___
### GetNanoTime () {: aria-label='Functions'}
#### int GetNanoTime ( ) {: .copyable aria-label='Functions' }
Returns a high-resolution timestamp in nanoseconds. Useful for evaluating the performance cost of functions in a non-test environment or for high-precision clocks.

???- info "Note"
	The clock is precise enough to detect the time that passed between two subsequent calls of `Isaac.GetNanoTime()`

___
### GetNullItemIdByName () {: aria-label='Functions' }
#### int GetNullItemIdByName ( string NullItemName ) {: .copyable aria-label='Functions' }

___
### GetPersistentGameData () {: aria-label='Functions' }
#### [PersistentGameData](PersistentGameData.md) GetPersistentGameData ( ) {: .copyable aria-label='Functions' }

___
### GetPoolIdByName () {: aria-label='Functions' }
#### [ItemPoolType](https://wofsauge.github.io/IsaacDocs/rep/enums/ItemPoolType.html) GetPoolIdByName ( string PoolName ) {: .copyable aria-label='Functions' }
Returns the ID of a given custom pool. Returns `-1` if the pool is not found.

___
### GetRenderPosition () {: aria-label='Functions' }
#### [Vector](Vector.md) GetRenderPosition ( [Vector](Vector.md) Position, boolean Scale = true ) {: .copyable aria-label='Functions' }       

___
### GetStageIdByName () {: aria-label='Functions' }
#### [StbType](enums/StbType.md) GetStageIdByName ( string Name ) {: .copyable aria-label='Functions' }
Allows getting the ID of a custom stage. See [stages.xml](xml/stages.md).

___
### GetString () {: aria-label='Functions' }
#### string GetString ( string Category, string Key ) {: .copyable aria-label='Functions' }
Returns the translation string associated with the given key in the given category. The translation is given in the currently selected language.

___
### GetWindowTitle () {: aria-label='Functions' }
#### string GetWindowTitle ( ) {: .copyable aria-label='Functions' }
Returns the appended text on the game's window title.

___
### IsChallengeDone () {: aria-label='Functions' }
#### boolean IsChallengeDone ( int challengeid ) {: .copyable aria-label='Functions' }
Returns `true` if the challenge of the corresponding challengeid is completed.

___
### IsInGame () {: aria-label='Functions' }
#### boolean IsInGame ( ) {: .copyable aria-label='Functions' }
Returns `true` if `Game` is non-nil and the current state is correct.

___
### LevelGeneratorEntry () {: aria-label='Functions' }
#### [LevelGeneratorEntry](LevelGeneratorEntry.md) LevelGeneratorEntry ( ) {: .copyable aria-label='Functions' }
Creates a new blank [LevelGeneratorEntry](LevelGeneratorEntry.md) object.

___
### LoadModDataFromFolder () {: aria-label='Functions' }
#### void LoadModDataFromFolder ( string FolderName ) {: .copyable aria-label='Functions' }
Similar to [LoadModData](https://wofsauge.github.io/IsaacDocs/rep/Isaac.html#loadmoddata), but lets you read the saveX.dat file from any existing mod data folder, even if that mod is not currently enabled.

___
### OpenConsole () {: aria-label='Functions' }
#### void OpenConsole ( ) {: .copyable aria-label='Functions' }
Opens the Imgui interface which pops up the console by default, similar functionality as hitting the Open Console key (idem ImGui.Show()).

___
### PlayCutscene () {: aria-label='Functions' }
#### int PlayCutscene ( int ID, boolean ClearGameState = false ) {: .copyable aria-label='Functions' }
Plays the Cutscene of the provided ID. Use Isaac.GetCutsceneIdByName to get the IDs, or the enum for the vanilla ones if you prefer.

___
### RegisterCustomOffGridRoomIndex () {: aria-label='Functions' }
#### int RegisterCustomOffGridRoomIndex ( string Name, bool Persistent = false ) {: .copyable aria-label='Functions' }
Reserves a custom off-grid room index (negative indices, like the Devil Room at index -1) for later use.

If the Name has already been used to register an index, the same index will be returned.

If `Persistent` is set to true, the room contents will persist between floors, like the Lil' Portal room added in Repentance+.

See [the documentation for custom off-grid rooms](examples/OffGridRooms.md) for more details.

___
### RenderCollectionItem () {: aria-label='Functions' }
#### void RenderCollectionItem ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, [Vector](Vector.md) Position, [Vector](Vector.md) Scale = Vector.One, [Color](Color.md) Color = Color.Default ) {: .copyable aria-label='Functions' }
Renders item collection sprite from collection menu/death screen. 
___
### RenderToWorld () {: aria-label='Functions' }
#### [Vector](Vector.md) RenderToWorld ( [Vector](Vector.md) Pos ) {: .copyable aria-label='Functions' }
Transfers Render coordinates into World coordinates.

Unlike [Isaac.ScreenToWorld](https://wofsauge.github.io/IsaacDocs/rep/Isaac.html#screentoworld) (which transfers Window coordinates into World coordinates), this is the true inverse of [Isaac.WorldToScreen](https://wofsauge.github.io/IsaacDocs/rep/Isaac.html#worldtoscreen) (which transfers World coordinates into Render coordinates).

???- info "Screen coordinate systems"
	The game uses 2 distinct coordinate systems when interacting with the Screen:

	- "Window" coordinates: the actual pixel position within the game window (OS-level).
	- "Render" coordinates: an abstract coordinate system independent of window size or scaling.

	Almost all functions that are used to interact with the screen use or return a position in **Render** coordinates.
	The only 2 exceptions are:

	- `Isaac.ScreenToWorld`: which converts **Window** coordinates into World coordinates.
	- `Input.GetMousePosition(false)`: which returns the mouse position in **Window** coordinates.

???- info "Pixel snapping behavior"
	Alongside converting the World coordinates into Render coordinates, `Isaac.WorldToScreen` snaps the render coordinates to the closest pixel perfect position.
	This means that converting Render coordinates into World coordinates, then back into Render coordinates is not guaranteed to return the original result; unless
	it is in a pixel perfect position.

___
### ReworkBirthright () {: aria-label='Functions' }
#### void ReworkBirthright ( [PlayerType](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerType.html) playerType ) {: .copyable aria-label='Functions' }
Marks the player's birthright as reworked, making the game not execute the item's original passive logic.
Can only be set during mod load.

___
### ReworkCollectible () {: aria-label='Functions' }
#### void ReworkCollectible ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) collectible ) {: .copyable aria-label='Functions' }
Marks the collectible as reworked, making the game not execute the item's original passive logic.
Can only be set during mod load.
**NOTE** Does not prevent the UseActiveItem logic from running.

___
### ReworkTrinket () {: aria-label='Functions' }
#### void ReworkTrinket ( [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) trinket ) {: .copyable aria-label='Functions' }
Marks the trinket as reworked, making the game not execute the trinket's original passive logic.
Can only be set during mod load.

___
### SetChallengeCompletion () {: aria-label='Functions' }
#### void SetChallengeCompletion ( int challengeid, boolean completed ) {: .copyable aria-label='Functions' }
Allows setting whether a challenge has been completed.

While setting completion to `false` does work with vanilla challenges, it is not recommended to use it on those, as there are no instances of challenges being uncompleted in vanilla, so it could lead to unexpected behaviour in specific scenarios. 

___
### SetClipboard () {: aria-label='Functions' }
#### boolean SetClipboard ( string ClipboardData ) {: .copyable aria-label='Functions' }
Sets the contents of the clipboard to the provided string.

___
### SetCompletionMark () {: aria-label='Functions' }
#### void SetCompletionMark ( [PlayerType](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerType.html) Character, [CompletionType](enums/CompletionType.md) Mark, int Value) {: .copyable aria-label='Functions' }
Sets a completion mark of a character to match a specific value from `0` to `2` (0 = not accomplished, 1 = normal, 2 = hard).

___
### SetCompletionMarks () {: aria-label='Functions' }
#### void SetCompletionMarks ( table Marks ) {: .copyable aria-label='Functions' }
Sets the completion marks of a character to match an input table. Requires a table containing all the marks for the character, getting it from [GetCompletionMarks](Isaac.md#getcompletionmarks) is advised for convenience.

???- info "Table structure & usage"
	- The table needs the following fields: 
		* PlayerType: containing the [PlayerType](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerType.html) asociated to the marks
		* MomsHeart: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* Isaac: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* Satan: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* BossRush: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* BlueBaby: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* Lamb: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* MegaSatan: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* UltraGreed: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* Hush: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* UltraGreedier: Mostly redundant with UltraGreed when it has a value of 2, no need to set it
		* Delirium: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* Mother: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
		* Beast: value of [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) 0-2 indicating the completion
			```lua
			local marks = Isaac.GetCompletionMarks(0) --getting the current table
			marks.MomsHeart = 2 --Isaac now will have the hard mark on MHeart
			marks.Satan = 1 --Isaac will now have the normal mark on Satan
			marks.BlueBaby = 0 --Removes the BlueBaby Mark if its present
			Isaac.SetCompletionMarks(marks) --Impacts the changes on the player
			```
___

### SetCurrentFloorBackdrop () {: aria-label='Functions' }
#### void SetCurrentFloorBackdrop ( int BackdropId ) {: .copyable aria-label='Functions' }
Changes the default room backdrop for the current floor to match the input id. This change wont persists on save/continue so make sure to account for that.

___
### SetCurrentFloorMusic () {: aria-label='Functions' }
#### void SetCurrentFloorMusic ( int MusicId ) {: .copyable aria-label='Functions' }
Changes the music track for the current floor to match the input id. This change wont persists on save/continue so make sure to account for that.
___

### SetCurrentFloorName () {: aria-label='Functions' }
#### void SetCurrentFloorName ( string Name ) {: .copyable aria-label='Functions' }
Changes the display name for the current floor to match the input id. This change wont persists on save/continue so make sure to account for that.

___
### SetDwmWindowAttribute () {: aria-label='Functions' }
#### void SetDwmWindowAttribute ( [DwmWindowAttribute](enums/DwmWindowAttribute.md) Attribute ) {: .copyable aria-label='Functions' }

___
### SetIcon () {: aria-label='Functions' }
#### void SetIcon ( int IsaacIcon OR string IconPath, boolean BypassSize) {: .copyable aria-label='Functions' }
Sets the 16x16 icon located on the game window. Does not update the icon elsewhere, such as the task bar.

`IsaacIcon` is `0` for the normal icon, `1` for the Tainted icon.

`IconPath` accepts a path to a .ico file.

`BypassSize` bypasses the 16x16 resolution cap.

___
### SetWindowTitle () {: aria-label='Functions' }
#### void SetWindowTitle ( string Title ) {: .copyable aria-label='Functions' }
Sets the appended text on the game's window title.

___
### ShowErrorDialog () {: aria-label='Functions' }
#### [DialogReturn](enums/DialogReturn.md) ShowErrorDialog ( string Title, string Text, [DialogIcons](enums/DialogIcons.md) Icon = DialogIcons.ERROR, [DialogButtons](enums/DialogButtons.md) Buttons = DialogButtons.OK ) {: .copyable aria-label='Functions' }
Displays a Win32 message box. Can be controlled with the `icon` and `buttons` parameters. Returns a [`DialogReturn`](enums/DialogReturn.md) value that indicates the button pressed.

???- info "Note"
	Take in mind that gamepad wont work for this popup, you'll need to use mouse/keyboard or touchscreen, and the window title wont show up on some enviroments like the steam deck, so dont rely on it too much.
___
### SpawnBoss () {: aria-label='Functions' }
#### [EntityNPC](EntityNPC.md) SpawnBoss ( int Type, int Variant, int SubType, [Vector](Vector.md) Position, [Vector](Vector.md) Velocity, [Entity](Entity.md) Spawner, int Seed = ? ) {: .copyable aria-label='Functions' }
Spawns an NPC forcing it to be a Boss, returning true for IsBoss(), giving it a boss bar, playing the boss end single on kill in appropiate rooms and other qualities that you may expect from a boss entity, even if the entity is normally not a Boss.

___
### StartNewGame () {: aria-label='Functions' }
#### void StartNewGame ( [PlayerType](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerType.html) Character, [Challenge](https://wofsauge.github.io/IsaacDocs/rep/enums/Challenge.html) Challenge = ChallengeType.CHALLENGE_NULL, [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) Mode = Difficulty.DIFFICULTY_NORMAL, int Seed = Random, boolean IsCustomRun = false ) {: .copyable aria-label='Functions' }
#### void StartNewGame ( [PlayerType](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerType.html) Character, [Challenge](https://wofsauge.github.io/IsaacDocs/rep/enums/Challenge.html) Challenge, [Difficulty](https://wofsauge.github.io/IsaacDocs/rep/enums/Difficulty.html) Mode, [Seeds](https://wofsauge.github.io/IsaacDocs/rep/Seeds.html) Seeds ) {: .copyable aria-label='Functions' }
Starts a new game using the specified arguments. Can be used from the main menu.

Setting IsCustomRun to true will disable achievements for the run. Alternatively, an overload accepts a [Seeds](https://wofsauge.github.io/IsaacDocs/rep/Seeds.html) object to use the current seed and all of its modifiers.

___
### TriggerWindowResize () {: aria-label='Functions' }
#### void TriggerWindowResize ( ) {: .copyable aria-label='Functions' }
Simulates a window resize, useful to refresh some option changes like `MaxRenderScale`.

___
### WorldToMenuPosition () {: aria-label='Functions' }
#### [Vector](Vector.md) WorldToMenuPosition ( [MainMenu](enums/MainMenuType.md) MenuId, [Vector](Vector.md) Position ) {: .copyable aria-label='Functions' }
Converts the World position from input to a pinned main menu position that varies depending on the enum selected. It's important to reconvert this every frame, in a similar fashion to WorldToRender, in order to properly render when menus are changed or the window is resized.

___
