---
tags:
  - Class
---
# Class "EntityPlayer"

This class contains both new functions and modified reimplementations of existing ones.

## Class Diagram
--8<-- "docs/snippets/EntityClassDiagram_NewFunkyMode.md"
## Modified Functions

### AddCacheFlags () {: aria-label='Modified Functions' }
#### void AddCacheFlags ( [CacheFlag](https://wofsauge.github.io/IsaacDocs/rep/enums/CacheFlag.html) CacheFlag, boolean EvaluateItems = false ) {: .copyable aria-label='Modified Functions' }
Now accepts an optional `bool` to determine if [EntityPlayer](EntityPlayer.md):EvaluateItems() should be automatically called after adding cache flags. In most cases, you'll want to do this.

___
### AddCollectibleEffect () {: aria-label='Modified Functions' }
#### void AddCollectibleEffect ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) CollectibleType, bool ApplyCostume = false, int Cooldown = VanillaCooldown, bool Additive = true ) {: .copyable aria-label='Modified Functions' }
Shortcut of TemporaryEffects:AddCollectibleEffect with extra arguments to handle cooldown. The additive parameter determines if the cooldown should be added to the preexistent cooldown value or if it should be set for that value. You can use negative cooldown values with additive to reduce preexistent cooldown.

___
### AddNullItemEffect () {: aria-label='Modified Functions' }
#### void AddNullItemEffect ( [NullItemID](https://wofsauge.github.io/IsaacDocs/rep/enums/NullItemID.html) NullItemID, bool ApplyCostume = false, int Cooldown = VanillaCooldown, bool Additive = true ) {: .copyable aria-label='Modified Functions' }
Shortcut of TemporaryEffects:AddNullItemEffect with extra arguments to handle cooldown. The additive parameter determines if the cooldown should be added to the preexistent cooldown value or if it should be set for that value. You can use negative cooldown values with additive to reduce preexistent cooldown.

___
### AddTrinketEffect () {: aria-label='Modified Functions' }
#### void AddTrinketEffect ( [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) TrinketType, bool ApplyCostume = false, int Cooldown = VanillaCooldown, bool Additive = true ) {: .copyable aria-label='Modified Functions' }
Shortcut of TemporaryEffects:AddTrinketEffect with extra arguments to handle cooldown. The additive parameter determines if the cooldown should be added to the preexistent cooldown value or if it should be set for that value. You can use negative cooldown values with additive to reduce preexistent cooldown.

___
### ClearDeadEyeCharge () {: aria-label='Modified Functions' }
#### void ClearDeadEyeCharge ( boolean Force = false ) {: .copyable aria-label='Modified Functions' }
Now accepts a `Force` argument to forcefully reset the charge instead of only rolling for a change to reset.

___
### GetCollectibleNum () {: aria-label='Modified Functions' }
#### int GetCollectibleNum ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, boolean OnlyCountTrueItems = false, bool IgnoreSpoof = false ) {: .copyable aria-label='Modified Functions' }
Now accepts a `IgnoreSpoof` argument that ignores innate items.

___
### GetMultiShotParams () {: aria-label='Modified Functions' }
#### [MultiShotParams](MultiShotParams.md) GetMultiShotParams ( [WeaponType](https://wofsauge.github.io/IsaacDocs/rep/enums/WeaponType.html) WeaponType ) {: .copyable aria-label='Modified Functions' }
Now returns a proper `MultiShotParams` object.

___
### GetMultiShotPositionVelocity () {: aria-label='Modified Functions' }
#### [PosVel](https://wofsauge.github.io/IsaacDocs/rep/PlayerTypes_PosVel.html) GetMultiShotPositionVelocity ( int LoopIndex, [WeaponType](https://wofsauge.github.io/IsaacDocs/rep/enums/WeaponType.html) WeaponType, [Vector](Vector.md) ShotDirection, float ShotSpeed, [MultiShotParams](MultiShotParams.md) Params ) {: .copyable aria-label='Modified Functions' }
This magically vanished from the API some time after 1.7.8.

Compared to the vanilla function, this implementation has been further augmented to throw an error if LoopIndex is higher than [MultiShotParams:GetNumTears()](MultiShotParams.md#getnumtears).

___
### GetPocketItem () {: aria-label='Modified Functions' }
#### [PocketItem](PocketItem.md) GetPocketItem ( [PillCardSlot](enums/PillCardSlot.md) Slot ) {: .copyable aria-label='Modified Functions' }
Gets the card/pill/rune in the specified pocket slot.

Now returns a proper `PocketItem` object.

___
### HasCollectible () {: aria-label='Modified Functions' }
#### boolean HasCollectible ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, boolean IgnoreModifiers = false, boolean IgnoreSpoof = false ) {: .copyable aria-label='Modified Functions' }
Now accepts a `IgnoreSpoof` argument that ignores innate items.

___
### ShootRedCandle () {: aria-label='Functions' }
#### [EntityEffect](EntityEffect.md) ShootRedCandle ( [Vector](Vector.md) Direction ) {: .copyable aria-label='Functions' }
Now returns the EntityEffect for the flame.

___
### UseActiveItem () {: aria-label=' Modified Functions' }
#### [UseActiveItemResultFlags](enums/UseActiveItemResultFlag.md) UseActiveItem ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Item, [UseFlags](https://wofsauge.github.io/IsaacDocs/rep/enums/UseFlag.html) UseFlags = 0, [ActiveSlot](https://wofsauge.github.io/IsaacDocs/rep/enums/ActiveSlot.html) Slot = -1, int CustomVarData = 0 ) {: .copyable aria-label='Modified Functions' }
Now has a return value, a bitmask of [UseActiveItemResultFlags](enums/UseActiveItemResultFlag.md).

???+ note "Return behavior"
	`UseActiveItemResultFlags.REMOVE` is possible to not be passed even if the item would be removed normally. It will not be passed if any of the following conditions are met:
	- `UseFlag.USE_OWNED` is not passed for vanilla items.
	- `UseFlag.USE_VOID` is passed for any items.
___

## Modified Variables
___
### BabySkin {: aria-label='Modified Variables' }
#### [BabySubType](https://wofsauge.github.io/IsaacDocs/rep/enums/BabySubType.html) BabySkin  {: .copyable aria-label='Modified Variables' }
Same as default, but now returns a proper integer value instead of userdata.

___
### FriendBallEnemy {: aria-label='Modified Variables' }
#### [EntityDesc](EntityDesc.md) FriendBallEnemy  {: .copyable aria-label='Modified Variables' }
Same as default, but now returns a proper class instead of userdata.

___


## Functions

### AddActiveCharge () {: aria-label='Functions' }
#### int AddActiveCharge ( int Charge, [ActiveSlot](https://wofsauge.github.io/IsaacDocs/rep/enums/ActiveSlot.html) Slot = ActiveSlot.SLOT_PRIMARY, boolean FlashHUD = true, boolean Overcharge = false, boolean Force = false ) {: .copyable aria-label='Functions' }
Returns the true amount of charge added, which may have been capped by the targeted item's MaxCharge.

???- info "Info"
    `FlashHUD` appears to be redundant. Chargebar flashes regardless of using `true` or `false`.

___
### AddBoneOrbital () {: aria-label='Functions' }
#### [EntityFamiliar](EntityFamiliar.md) AddBoneOrbital ( [Vector](Vector.md) Position ) {: .copyable aria-label='Functions' }

___
### AddCandyHeartBonus () {: aria-label='Functions' }
#### void AddCandyHeartBonus ( [CacheFlag](https://wofsauge.github.io/IsaacDocs/rep/enums/CacheFlag.html) CacheFlag = 0, int Amount = 1 ) {: .copyable aria-label='Functions' }
Adds a random stat bonus as if the player had collected a heart with Candy Heart. Can specify a CacheFlag to force the bonus onto a specific stat. Stats are only applied while the player has Candy Heart.

___
### AddCustomCacheTag () {: aria-label='Functions' }
#### void AddCustomCacheTag ( string OR \{string, string, ...\}, boolean EvaluateItems = false ) {: .copyable aria-label='Functions' }
Add CustomCacheTag(s) to be evaluated next time EvaluateItems runs (which is right now, if the optional boolean is passed).

See [items.xml](xml/items.md) for more information on custom caches.

___
### AddInnateCollectible () {: aria-label='Functions' }
#### void AddInnateCollectible ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, int Amount = 1, string GroupKey = "", int Duration = -1, bool AddCostume = true ) {: .copyable aria-label='Functions' }
"GroupKey" is used to distinguish separate "groups" of innate items. Innate item functions can only modify items added under the specified group. Use a distinct GroupKey string to isolate your innate items from other sources, avoiding conflicts and making tracking easier.

If a GroupKey other than the default empty string is used, the innate item will persist across quit & continue, and interact properly with save state mechanics such as Glowing Hourglass.

Items added with a positive duration will automatically remove themselves (30 duration = 1 second).

___
### AddInnateTrinket () {: aria-label='Functions' }
#### void AddInnateTrinket ( [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) Trinket, int Amount = 1, string GroupKey = "", int Duration = -1, bool AddCostume = true ) {: .copyable aria-label='Functions' }
Same as AddInnateCollectible but for trinkets. Note that golden trinkets must be added/removed separately.

___
### AddLeprosy () {: aria-label='Functions' }
#### void AddLeprosy ( ) {: .copyable aria-label='Functions' }

???+ info "Info"
    This is currently still capped at a max of three familiars, and would require further modification to change this.

___
### AddLocust () {: aria-label='Functions' }
#### void AddLocust ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, [Vector](Vector.md) Position ) {: .copyable aria-label='Functions' }

???- info "Supported Items"
    There are a few items which spawn unique locusts.
    
    - Breakfast (default)
    - The Inner Eye
    - Spoon Bender
    - Cricket's Head
    - Number One
    - Blood of the Martyr
    - Halo of Flies
    - The Common Cold
    - Brimstone
    - Ipecac
    - Mutant Spider
    - Fire Mind
    - Scorpio
    - Holy Light
    - Jacob's Ladder
    - 120 Volt

___
### AddSmeltedTrinket () {: aria-label='Functions' }
#### boolean AddSmeltedTrinket ( [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) Trinket, boolean FirstTimePickingUp = true ) {: .copyable aria-label='Functions' }
Adds a smelted trinket directly to the player's inventory.

Returns ``true`` if the trinket was successfully added, otherwise ``false``.

___
### AddSoulLocketBonus () {: aria-label='Functions' }
#### void AddSoulLocketBonus ( [CacheFlag](https://wofsauge.github.io/IsaacDocs/rep/enums/CacheFlag.html) CacheFlag = 0, int Amount = 1 ) {: .copyable aria-label='Functions' }
Adds a random stat bonus as if the player had collected a heart with Soul Locket. Can specify a CacheFlag to force the bonus onto a specific stat. Stats are only applied while the player has Soul Locket.

___
### AddUrnSouls () {: aria-label='Functions' }
#### void AddUrnSouls ( int Count = 0 ) {: .copyable aria-label='Functions' }  

___
### BlockCollectible () {: aria-label='Functions' }
#### void BlockCollectible ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible ) {: .copyable aria-label='Functions' }  
Blocks the provided [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html). This will make it so the game thinks you don't have the item, even if it's in your inventory.

___
### BlockTrinket () {: aria-label='Functions' }
#### void BlockTrinket ( [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) Trinket ) {: .copyable aria-label='Functions' }  
Blocks the provided [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html). This will make it so the game thinks you don't have the trinket, even if it's in your inventory.

___
### CanAddCollectibleToInventory () {: aria-label='Functions' }
#### boolean CanAddCollectibleToInventory ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible ) {: .copyable aria-label='Functions' }
Used to determine which items can be added to Tainted Isaac's limited inventory.

___
### CanCrushRocks () {: aria-label='Functions' }
#### boolean CanCrushRocks ( ) {: .copyable aria-label='Functions' }

???- info "Info"
    Returns `true` if the player has one of the following items / effects / transformations.
    
    - The Nail
    - Leo
    - Thunder Thighs
    - Mega Mush
    - Stompy

___
### CanOverrideActiveItem () {: aria-label='Functions' }
#### boolean CanOverrideActiveItem ( [ActiveSlot](https://wofsauge.github.io/IsaacDocs/rep/enums/ActiveSlot.html) Slot ) {: .copyable aria-label='Functions' }
Returns `true` if the active slot is empty, or contains only Book of Virtues or Book of Belial from Judas' Birthright.

___
### CanUsePill () {: aria-label='Functions' }
#### boolean CanUsePill ( [PillEffect](https://wofsauge.github.io/IsaacDocs/rep/enums/PillEffect.html) ID ) {: .copyable aria-label='Functions' }
By some conditions, usually health-related, determines whether a player can use a given pill effect.

___
### CheckFamiliarEx () {: aria-label='Functions' }
#### [EntityFamiliar](EntityFamiliar.md)[] CheckFamiliarEx ( int [FamiliarVariant](https://wofsauge.github.io/IsaacDocs/rep/enums/FamiliarVariant.html) Familiar, int TargetCount, [RNG](RNG.md) rng, [ItemConfigItem](ItemConfig_Item.md) SourceItemConfigItem = nil, int FamiliarSubType = -1 ) {: .copyable aria-label='Functions' }

A version of [CheckFamiliar](https://wofsauge.github.io/IsaacDocs/rep/EntityPlayer.html#checkfamiliar) that returns all familiars spawned by the function as a table.

___
### ClearCollectibleAnim () {: aria-label='Functions' }
#### void ClearCollectibleAnim ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible) {: .copyable aria-label='Functions' }

___
### ClearInnateItemGroup () {: aria-label='Modified Functions' }
#### void ClearInnateItemGroup ( string GroupKey ) {: .copyable aria-label='Modified Functions' }
Remove all innate collectibles and trinkets added under the specified group.

___
### ClearQueueItem () {: aria-label='Functions' }
#### void ClearQueueItem ( ) {: .copyable aria-label='Functions' }

___
### CreateAfterimage () {: aria-label='Functions' }
#### void CreateAfterimage ( int Duration, [Vector](Vector.md) Position ) {: .copyable aria-label='Functions' }
Creates an afterimage of the player that fades over the course of the given duration, similar to those created by items such as A Pony and Mars.

___
### DropCollectible () {: aria-label='Functions' }
#### [EntityPickup](EntityPickup.md) DropCollectible ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, [EntityPickup](EntityPickup.md) ExistingPedestal = nil, boolean RemoveFromPlayerForm = false ) {: .copyable aria-label='Functions' }

If `ExistingPedestal` is set, the collectible it contains will be swapped out for the dropped collectible instead of a new pedestal spawning.

___
### DropCollectibleByHistoryIndex () {: aria-label='Functions' }
#### [EntityPickup](EntityPickup.md) DropCollectibleByHistoryIndex ( int Idx, [EntityPickup](EntityPickup.md) ExistingPedestal = nil ) {: .copyable aria-label='Functions' }

If `ExistingPedestal` is set, the collectible it contains will be swapped out for the dropped collectible instead of a new pedestal spawning.

___
### EnableWeaponType () {: aria-label='Functions' }
#### void EnableWeaponType ( [WeaponType](https://wofsauge.github.io/IsaacDocs/rep/enums/WeaponType.html) Weapon, boolean Set ) {: .copyable aria-label='Functions' }

___
### FireBrimstoneBall () {: aria-label='Functions' }
#### [EntityEffect](EntityEffect.md) FireBrimstoneBall ( [Vector](Vector.md) Position, [Vector](Vector.md) Velocity, [Vector](Vector.md) Offset = Vector.Zero ) {: .copyable aria-label='Functions' }

???+ info "Info"
    If the player has Tech X, this function will fire an [EntityLaser](EntityLaser.md) as well. The laser will have the Brimstone ball effect as a parent, it's unclear if the effect also links back to the laser.

___
### GetActionHoldDrop () {: aria-label='Functions' }
#### int GetActionHoldDrop ( ) {: .copyable aria-label='Functions' }
How long the player holds the drop-button.
___
### GetActiveItemDesc () {: aria-label='Functions' }
#### [ActiveItemDesc](https://wofsauge.github.io/IsaacDocs/rep/PlayerTypes_ActiveItemDesc.html) GetActiveItemDesc ( [ActiveSlot](https://wofsauge.github.io/IsaacDocs/rep/enums/ActiveSlot.html) Slot = ActiveSlot.SLOT_PRIMARY ) {: .copyable aria-label='Functions' }

___
### GetActiveItemSlot () {: aria-label='Functions' }
#### [ActiveSlot](https://wofsauge.github.io/IsaacDocs/rep/enums/ActiveSlot.html) GetActiveItemSlot ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible ) {: .copyable aria-label='Functions' }

___
### GetActiveMaxCharge () {: aria-label='Functions' }
#### int GetActiveMaxCharge ( [ActiveSlot](https://wofsauge.github.io/IsaacDocs/rep/enums/ActiveSlot.html) Slot ) {: .copyable aria-label='Functions' }

___
### GetActiveMinUsableCharge () {: aria-label='Functions' }
#### int GetActiveMinUsableCharge ( [ActiveSlot](https://wofsauge.github.io/IsaacDocs/rep/enums/ActiveSlot.html) Slot ) {: .copyable aria-label='Functions' }

___
### GetActiveWeaponNumFired () {: aria-label='Functions' }
#### int GetActiveWeaponNumFired ( ) {: .copyable aria-label='Functions' }

___
### GetBagOfCraftingContent () {: aria-label='Functions' }
#### [BagOfCraftingPickup](enums/BagOfCraftingPickup.md)[] GetBagOfCraftingContent ( ) {: .copyable aria-label='Functions' }

___
### CalculateBagOfCraftingOutput () {: aria-label='Functions' }
[ ](#){: .static .tooltip .badge }
#### static [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html), [ItemPoolType](https://wofsauge.github.io/IsaacDocs/rep/enums/ItemPoolType.html) CalculateBagOfCraftingOutput ( [BagOfCraftingPickup](enums/BagOfCraftingPickup.md)[] pickups ) {: .copyable aria-label='Functions' }

___
### GetBagOfCraftingOutput () {: aria-label='Functions' }
#### [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) GetBagOfCraftingOutput ( ) {: .copyable aria-label='Functions' }

___
### GetBagOfCraftingSlot () {: aria-label='Functions' }
#### [BagOfCraftingPickup](enums/BagOfCraftingPickup.md) GetBagOfCraftingSlot ( int SlotID ) {: .copyable aria-label='Functions' }
Gets the current content of the bag in the given `SlotID`.
___
### GetBladderCharge () {: aria-label='Functions' }
#### int GetBladderCharge ( ) {: .copyable aria-label='Functions' }
Returns the current charge for when the player stops shooting and charges the Kidney Stone item.

___
### GetBlinkLockTime () {: aria-label='Functions' }
#### int GetBlinkLockTime ( ) {: .copyable aria-label='Functions' }
How long player's head will play fired frame sprite?

___
### GetBloodGushSprite () {: aria-label='Functions' }
#### [Sprite](Sprite.md) GetBloodGushSprite ( ) {: .copyable aria-label='Functions' }
Sprite used for things like Scissors and The Intruder.

___
### GetBloodLustCounter () {: aria-label='Functions' }
#### int GetBloodLustCounter ( ) {: .copyable aria-label='Functions' }

___
### GetBodyMoveDirection () {: aria-label='Functions' }
#### [Vector](Vector.md) GetBodyMoveDirection ( ) {: .copyable aria-label='Functions' }

___
### GetBombPlaceDelay () {: aria-label='Functions' }
#### int GetBombPlaceDelay ( ) {: .copyable aria-label='Functions' }
Default bomb place delay is `30 frames`.

___
### GetBodyScale () {: aria-label='Functions' }
#### [Vector](Vector.md) GetBodyScale ( ) {: .copyable aria-label='Functions' }
Gets the body scale vector, mostly used for rendering the head. This value can be reset by the game when evaluating cache, so you'll need to re-set it then.
Alternatively use the RenderBody callback

___
### GetBodySprite () {: aria-label='Functions' }
#### [Sprite](Sprite.md) GetBodySprite ( ) {: .copyable aria-label='Functions' }
Temporary copy of body player sprite while null animation is active.

___
### GetCambionConceptionState () {: aria-label='Functions' }
#### int GetCambionConceptionState ( ) {: .copyable aria-label='Functions' }
Returns how many times the player has taken damage with the Cambion Conception item.

___
### GetCandyHeartBonus () {: aria-label='Functions' }
#### table GetCandyHeartBonus ( ) {: .copyable aria-label='Functions' }
Returns a table of fields corresponding to each stat that Candy Heart can increase and the active amount of bonuses tied to each stat.

The fields are: `FireDelay`, `Damage`, `TearRange`, `ShotSpeed`, `Luck`, `MoveSpeed`.

___
### GetCambionPregnancyLevel () {: aria-label='Functions' }
#### int GetCambionPregnancyLevel ( ) {: .copyable aria-label='Functions' }
Corresponds to the current visible state of Cambion Conception's costume (0-2).

___
### GetCharmOfTheVampireKills () {: aria-label='Functions' }
#### int GetCharmOfTheVampireKills ( ) {: .copyable aria-label='Functions' }

___
### GetCollectiblesList () {: aria-label='Functions' }
#### table GetCollectiblesList ( ) {: .copyable aria-label='Functions' }
Returns a table with the amount of each collectible the player has, without counting innate items.

???- example "Example Code"
    This code prints how many sad onions the player has.

    ```lua
    local collectiblesList = player:GetCollectiblesList()

    print(collectiblesList[CollectibleType.COLLECTIBLE_SAD_ONION])
    ```

___
### GetConceptionFamiliarFlags () {: aria-label='Functions' }
#### [ConceptionFamiliarFlag](enums/ConceptionFamiliarFlag.md) GetConceptionFamiliarFlags ( ) {: .copyable aria-label='Functions' }
Returns the bitmask corresponding to which familiars have been spawned by Cambion/Immaculate Conception. The additional familiars provided by this bitmask are spawned during familiar cache evaluation, but only while the player has one of those two items.

___
### GetCostumeLayerMap () {: aria-label='Functions' }
#### table GetCostumeLayerMap ( ) {: .copyable aria-label='Functions' }
Returns table of player sprite layers data for costumes with the following fields:

|Field|Type|Comment|
|:--|:--|:--|
| costumeIndex | int | Index of active/visible costume for that layer.  `-1` if no costume is on that layer. |
| layerID | int | ID of the sprite's layer corresponding to its anm2 file. `-1` if no costume is on that layer. |
| priority | int | Costume's priority as listed in `costumes2.xml`. `-1` if no costume is on that layer. |
| isBodyLayer | boolean | `true` if the costume is a body costume. `false` if not or if no costume is on that layer. |

???- info "More Layer Map Info"

    The returned table's index order corresponds to PlayerSpriteLayer. However, due to the differences in the starting index of arrays between Lua and C++, CostumeLayerMap's index needs to be decreased by 1 and it's costumeIndex increased by 1 in order to get accurate information.

    Below is a snippet of code that displays all currently occupied costume layers.
    Prints are sectioned as such: PlayerSpriteLayer - Layer Name - Item Name/NullItemID - Anm2 filepath

    ???+ example "Example Code"
        ```lua
        local player = Isaac.GetPlayer()
        local map = Isaac.GetPlayer():GetCostumeLayerMap()
        print("-------------------------------------------------------------------")
        local costumeSpriteDescs = player:GetCostumeSpriteDescs()
        for layer, mapData in ipairs(map) do
            if mapData.costumeIndex == -1 then goto continue end
            local costumeSpriteDesc = costumeSpriteDescs[mapData.costumeIndex + 1]
            local sprite = costumeSpriteDesc:GetSprite()
            local itemConfig = costumeSpriteDesc:GetItemConfig()
            local layerName = sprite:GetLayer(mapData.layerID):GetName()
            local costumeName = itemConfig.Name ~= "" and Isaac.GetString("Items", itemConfig.Name) or "NullItemID "..itemConfig.ID
            local spritePath = sprite:GetFilename()
            print(layer - 1, "-", layerName, "-", costumeName, "-", spritePath)
            ::continue::
        end
        print("-------------------------------------------------------------------")
        ```

___
### GetCostumeSpriteDescs () {: aria-label='Functions' }
#### [CostumeSpriteDesc](CostumeSpriteDesc.md)[] GetCostumeSpriteDescs ( ) {: .copyable aria-label='Functions' }
Returns a table of [CostumeSpriteDesc](CostumeSpriteDesc.md).

___
### GetCustomCacheValue () {: aria-label='Functions' }
#### float GetCustomCacheValue ( string CustomCacheTag ) {: .copyable aria-label='Functions' }
Returns the current cached value for the specified CustomCacheTag. Will return `0` by default if the provided tag has not been evaluated.

See [items.xml](xml/items.md) for more information on custom caches.

___
### GetD8DamageModifier () {: aria-label='Functions' }
#### float GetD8DamageModifier ( ) {: .copyable aria-label='Functions' }

___
### GetD8FireDelayModifier () {: aria-label='Functions' }
#### float GetD8FireDelayModifier ( ) {: .copyable aria-label='Functions' }

___
### GetD8RangeModifier () {: aria-label='Functions' }
#### float GetD8RangeModifier ( ) {: .copyable aria-label='Functions' }

___
### GetD8SpeedModifier () {: aria-label='Functions' }
#### float GetD8SpeedModifier ( ) {: .copyable aria-label='Functions' }

___
### GetDamageModifier () {: aria-label='Functions' }
#### int GetDamageModifier ( ) {: .copyable aria-label='Functions' }
Used for Experimental Treatment and for stat boosts from Void.

Modifier is applied to the player as flat damage.

Experimental Treatment adds `-1`, `0` or `1` depending on the damage rolled. Void may randomly add `1`.

___
### GetDeadEyeCharge () {: aria-label='Functions' }
#### int GetDeadEyeCharge ( ) {: .copyable aria-label='Functions' }

___
### GetDeathAnimName () {: aria-label='Functions' }
#### string GetDeathAnimName ( ) {: .copyable aria-label='Functions' }
Returns the name of the player's death animation.

???+ info "Return info"
    This can return the following strings:

    - `Death` - The regular death animation name.
    - `LostDeath` - When playing as the Lost, under the Lost Curse, playing as Forgotten's Soul, or in Tainted Jacob's Ghost form.

___
### GetDonateLuck () {: aria-label='Functions' }
#### int GetDonateLuck ( ) {: .copyable aria-label='Functions' }

___
### GetEdenDamage () {: aria-label='Functions' }
#### float GetEdenDamage ( ) {: .copyable aria-label='Functions' }
Returns the offset of the player's damage stat for Eden's random stats.

___
### GetEdenFireDelay () {: aria-label='Functions' }
#### float GetEdenFireDelay ( ) {: .copyable aria-label='Functions' }
Returns the offset of the player's fire delay stat for Eden's random stats.

___
### GetEdenLuck () {: aria-label='Functions' }
#### float GetEdenLuck ( ) {: .copyable aria-label='Functions' }
Returns the offset of the player's luck stat for Eden's random stats.

___
### GetEdenRange () {: aria-label='Functions' }
#### float GetEdenRange ( ) {: .copyable aria-label='Functions' }
Returns the offset of the player's range stat for Eden's random stats.

___
### GetEdenShotSpeed () {: aria-label='Functions' }
#### float GetEdenShotSpeed ( ) {: .copyable aria-label='Functions' }
Returns the offset of the player's shot speed stat for Eden's random stats.

___
### GetEdenSpeed () {: aria-label='Functions' }
#### float GetEdenSpeed ( ) {: .copyable aria-label='Functions' }
Returns the offset of the player's speed stat for Eden's random stats.

___
### GetEnterPosition () {: aria-label='Functions' }
#### [Vector](Vector.md) GetEnterPosition ( ) {: .copyable aria-label='Functions' }        

___
### GetEntityConfigPlayer () {: aria-label='Functions' }
#### [EntityConfigPlayer](EntityConfigPlayer.md) GetEntityConfigPlayer ( ) {: .copyable aria-label='Functions' }

___
### GetEpiphoraCharge () {: aria-label='Functions' }
#### int GetEpiphoraCharge ( ) {: .copyable aria-label='Functions' }

___
### GetErrorTrinketEffect () {: aria-label='Functions' }
#### [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) GetErrorTrinketEffect ( ) {: .copyable aria-label='Functions' }
Returns the current trinket effect that would be mimicked by the "Error" trinket (`TrinketType.TRINKET_ERROR`), regardless of if the player has it.

Note that this effect is based entirely on the current room's [SpawnSeed](https://wofsauge.github.io/IsaacDocs/rep/RoomDescriptor.html#spawnseed), and can be also obtained from [RoomDescriptor](RoomDescriptor.md#geterrortrinketeffect). This player function is just provided as a convenience.

___
### GetEveSumptoriumCharge () {: aria-label='Functions' }
#### int GetEveSumptoriumCharge ( ) {: .copyable aria-label='Functions' }
Returns the current charge of Tainted Eve's innate Sumptorium ability.

___
### GetFireDelayModifier () {: aria-label='Functions' }
#### int GetFireDelayModifier ( ) {: .copyable aria-label='Functions' }
Used for Experimental Treatment and for stat boosts from Void.

Grants `0.5 * modifier` flat tears per second to the player.

Experimental Treatment adds `-1`, `0` or `1` depending on the fire delay rolled. Void may randomly add `1`.

___
### GetFlippedForm () {: aria-label='Functions' }
#### [EntityPlayer](EntityPlayer.md) GetFlippedForm ( ) {: .copyable aria-label='Functions' }
Returns flipped form of the current character. (only used for Tainted Lazarus)

Otherwise, returns `nil`.

___
### GetFocusEntity () {: aria-label='Functions' }
#### [Entity](Entity.md) GetFocusEntity ( ) {: .copyable aria-label='Functions' }
Returns the entity used by Active Camera to determine where the camera should focus. This can be either the [Marked](https://bindingofisaacrebirth.wiki.gg/wiki/Marked) target [EntityEffect](EntityEffect.md) or a weapon's entity. 
If none of these exist, this returns `nil`.

___
### GetFootprintColor () {: aria-label='Functions' }
#### [KColor](https://wofsauge.github.io/IsaacDocs/rep/KColor.html) GetFootprintColor ( boolean LeftFootprint ) {: .copyable aria-label='Functions' }

___
### GetForgottenSwapFormCooldown () {: aria-label='Functions' }
#### int GetForgottenSwapFormCooldown ( ) {: .copyable aria-label='Functions' }

___
### GetGlitchBabySubType () {: aria-label='Functions' }
#### int GetGlitchBabySubType ( ) {: .copyable aria-label='Functions' }

___
### GetGlyphOfBalanceDrop () {: aria-label='Functions' }
#### table GetGlyphOfBalanceDrop ( int Variant = -1, int SubType = -1 ) {: .copyable aria-label='Functions' }
Returns a table containing the variant and subtype of the possible [Glyph of Balance](https://bindingofisaacrebirth.wiki.gg/wiki/Glyph_of_Balance) drop.
___
### GetGnawedLeafTimer () {: aria-label='Functions' }
#### int GetGnawedLeafTimer ( ) {: .copyable aria-label='Functions' }

___
### GetGreedsGulletHearts () {: aria-label='Functions' }
#### int GetGreedsGulletHearts ( ) {: .copyable aria-label='Functions' }

___
### GetHallowedGroundCountdown () {: aria-label='Functions' }
#### int GetHallowedGroundCountdown ( ) {: .copyable aria-label='Functions' }
Returns the grace period countdown of retaining stats from the Hallowed Ground/Star of Bethlehem aura.

___
### GetHeadDirectionLockTime () {: aria-label='Functions' }
#### int GetHeadDirectionLockTime ( ) {: .copyable aria-label='Functions' }
How long the player's head should be forced to stay in its current direction. `-1` (or lower) indicates the direction is not currently locked.

___
### GetHeadScale () {: aria-label='Functions' }
#### [Vector](Vector.md) GetHeadScale ( ) {: .copyable aria-label='Functions' }
Gets the head scale vector, mostly used for rendering the head. This value can be reset by the game when evaluating cache, so you'll need to re-set it then.
Alternatively use the RenderHead callback

___
### GetHealthType () {: aria-label='Functions' }
#### [HealthType](enums/HealthType.md) GetHealthType ( ) {: .copyable aria-label='Functions' }

___
### GetHeldEntity () {: aria-label='Functions' }
#### [Entity](Entity.md) GetHeldEntity ( ) {: .copyable aria-label='Functions' }
Returns the Entity that the player is holding over their head, such as with throwable red bombs or [Suplex!](https://bindingofisaacrebirth.wiki.gg/wiki/Suplex!)
Returns `nil` if no entity is currently being held.

___
### GetHeldSprite () {: aria-label='Functions' }
#### [Sprite](Sprite.md) GetHeldSprite ( ) {: .copyable aria-label='Functions' }
Gets the [Sprite](Sprite.md) object used for when the player is doing an animation that involves holding a sprite over their head, such as active item usage.

___
### GetHistory () {: aria-label='Functions' }
#### [History](History.md) GetHistory ( ) {: .copyable aria-label='Functions' }

___
### GetImExcitedSpeedupCountdown () {: aria-label='Functions' }
#### int GetImExcitedSpeedupCountdown ( ) {: .copyable aria-label='Functions' }

___
### GetImmaculateConceptionState () {: aria-label='Functions' }
#### int GetImmaculateConceptionState ( ) {: .copyable aria-label='Functions' }
Returns how many hearts have been collected with the Immaculate Conception item. Resets to 0 after spawning a familiar/soul heart.

___
### GetInnateCollectibleCount () {: aria-label='Functions' }
#### int GetInnateCollectibleCount ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, string GroupKey = "" ) {: .copyable aria-label='Functions' }
Returns how many innate copies of this collectible are currently in the specified group.

___
### GetInnateCollectibleGroup () {: aria-label='Functions' }
#### table GetInnateCollectibleGroup ( string GroupKey ) {: .copyable aria-label='Functions' }
Returns a table of the innate collectibles currently in the specified group.

The returned table has [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) as the keys and current counts as the values. If no copies of the item are in the group, it will not have an entry in the table.

___
### GetInnateTrinketCount () {: aria-label='Functions' }
#### int GetInnateTrinketCount ( [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) Trinket, string GroupKey = "" ) {: .copyable aria-label='Functions' }
Returns how many innate copies of this trinket are currently in the specified group.

Note that golden trinkets are counted separately.

___
### GetInnateTrinketGroup () {: aria-label='Functions' }
#### table GetInnateTrinketGroup ( string GroupKey ) {: .copyable aria-label='Functions' }
Returns a table of the innate trinket currently in the specified group.

The returned table has [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) as the keys and current counts as the values. If no copies of the item are in the group, it will not have an entry in the table.

Note that golden trinkets are counted separately.

___
### GetInventoryHistoryIndex () {: aria-label='Functions' }
#### int GetInventoryHistoryIndex ( int Slot ) {: .copyable aria-label='Functions' }
Returns an zero-based index into History's collectibles list.

___
### GetInventoryCollectible () {: aria-label='Functions' }
#### [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) GetInventoryCollectible ( int Slot ) {: .copyable aria-label='Functions' }

___
### GetItemStateCooldown () {: aria-label='Functions' }
#### int GetItemStateCooldown ( ) {: .copyable aria-label='Functions' }

___
### GetKeepersSackBonus () {: aria-label='Functions' }
#### int GetKeepersSackBonus ( ) {: .copyable aria-label='Functions' }
Gets the number of coins spent while possessing [Keeper's Sack](https://bindingofisaacrebirth.wiki.gg/wiki/Keeper's_Sack).

___
### GetLaserColor () {: aria-label='Functions' }
#### [Color](Color.md) GetLaserColor ( ) {: .copyable aria-label='Functions' }

___
### GetLuckModifier () {: aria-label='Functions' }
#### int GetLuckModifier ( ) {: .copyable aria-label='Functions' }
Used for Experimental Treatment and for stat boosts from Void.

The modifier is added directly to the player's Luck stat.

Experimental Treatment adds `-1`, `0` or `1` depending on the luck rolled. Void may randomly add `1`.

___
### GetMaggyHealthDrainCooldown () {: aria-label='Functions' }
#### int GetMaggyHealthDrainCooldown ( ) {: .copyable aria-label='Functions' }

___
### GetMaggySwingCooldown () {: aria-label='Functions' }
#### int GetMaggySwingCooldown ( ) {: .copyable aria-label='Functions' }
Returns the amount of frames left until Tainted Magdalene's swing attack from being damaged can be used again. Returns `0` if the player is not Tainted Magdalene.

___
### GetMarkedTarget () {: aria-label='Functions' }
#### [EntityEffect](https://wofsauge.github.io/IsaacDocs/rep/EntityEffect.html) GetMarkedTarget ( ) { : .copyable aria-label='Functions' }
Returns the entity effect representing the target of the [Marked](https://bindingofisaacrebirth.wiki.gg/wiki/Marked) item. 
If the target is not displayed on the ground, this function returns `nil`.

___
### GetMawOfTheVoidCharge () {: aria-label='Functions' }
#### int GetMawOfTheVoidCharge ( ) {: .copyable aria-label='Functions' }

___
### GetMaxBladderCharge () {: aria-label='Functions' }
#### int GetMaxBladderCharge ( ) {: .copyable aria-label='Functions' }
Returns the maximum charge for when the player stops shooting and charges the Kidney Stone item.

___
### GetMaxBombs () {: aria-label='Functions' }
#### int GetMaxBombs ( ) {: .copyable aria-label='Functions' }
Returns the maximum number of bombs the player can currently hold.

___
### GetMaxCoins () {: aria-label='Functions' }
#### int GetMaxCoins ( ) {: .copyable aria-label='Functions' }
Returns the maximum number of coins the player can currently hold.

___
### GetMaxInventorySize () {: aria-label='Functions' }
#### int GetMaxInventorySize ( ) {: .copyable aria-label='Functions' }
Returns the maximum size of Tainted Isaac's inventory.

___
### GetMaxKeys () {: aria-label='Functions' }
#### int GetMaxKeys ( ) {: .copyable aria-label='Functions' }
Returns the maximum number of keys the player can currently hold.

___
### GetMaxPeeBurstCooldown () {: aria-label='Functions' }
#### int GetMaxPeeBurstCooldown ( ) {: .copyable aria-label='Functions' }
Returns the maximum attack duration of the Kidney Stone item.

___
### GetMaxPocketItems () {: aria-label='Functions' }
#### int GetMaxPocketItems ( ) {: .copyable aria-label='Functions' }

___
### GetMegaBlastDuration () {: aria-label='Functions' }
#### int GetMegaBlastDuration ( ) {: .copyable aria-label='Functions' }

___
### GetMetronomeCollectibleID () {: aria-label='Functions' }
#### [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) GetMetronomeCollectibleID ( ) {: .copyable aria-label='Functions' }

___
### GetMontezumaRevengeCharge () {: aria-label='Functions' }
#### int GetMontezumaRevengeCharge ( ) {: .copyable aria-label='Functions' }

___
### GetMovingBoxContents () {: aria-label='Functions' }
#### [EntitiesSaveStateVector](EntitiesSaveStateVector.md) GetMovingBoxContents ( ) {: .copyable aria-label='Functions' }
Returns the pickups that are stored on the player through the use of the Moving Box collectible.

___
### GetNextUrethraBlockFrame () {: aria-label='Functions' }
#### int GetNextUrethraBlockFrame ( ) {: .copyable aria-label='Functions' }
Returns the frame at which the player stops shooting and starts charging the [Kidney Stone](https://bindingofisaacrebirth.wiki.gg/wiki/Kidney_Stone) item.

___
### GetPlanCKillCountdown () {: aria-label='Functions' }
#### int GetPlanCKillCountdown ( ) {: .copyable aria-label='Functions' }

___
### GetPeeBurstCooldown () {: aria-label='Functions' }
#### int GetPeeBurstCooldown ( ) {: .copyable aria-label='Functions' }
Returns the attack duration of the [Kidney Stone](https://bindingofisaacrebirth.wiki.gg/wiki/Kidney_Stone) item.

___
### GetPotatoPeelerUses () {: aria-label='Functions' }
#### int GetPotatoPeelerUses ( ) {: .copyable aria-label='Functions' }
Used to increment [Cube of Meat](https://bindingofisaacrebirth.wiki.gg/wiki/Cube_of_Meat) familiar form.

___
### GetPlayerFormCounter () {: aria-label='Functions' }
#### int GetPlayerFormCounter ( [PlayerForm](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerForm.html) PlayerFormID ) {: .copyable aria-label='Functions' } 
Returns the amount of collectibles the player has tied to the specified transformation.

___
### GetPlayerHUD () {: aria-label='Functions' }
#### [PlayerHUD](PlayerHUD.md) GetPlayerHUD ( ) {: .copyable aria-label='Functions' }

___
### GetPlayerIndex () {: aria-label='Functions' }
#### int GetPlayerIndex ( ) {: .copyable aria-label='Functions' }

___
### GetPonyCharge () {: aria-label='Functions' }
#### int GetPonyCharge ( ) {: .copyable aria-label='Functions' }
Returns the amount of frames left until the charging effect from the A Pony or White Pony item deactivates.

___
### GetPurityState () {: aria-label='Functions' }
#### [PurityState](enums/PurityState.md) GetPurityState ( ) {: .copyable aria-label='Functions' }
Returns the state in which the [Purity](https://bindingofisaacrebirth.wiki.gg/wiki/Purity) item effect currently is. Returns `PurityState.BLUE` if the player does not have the Purity collectible.

___
### GetRedStewBonusDuration () {: aria-label='Functions' }
#### int GetRedStewBonusDuration ( ) {: .copyable aria-label='Functions' }
Returns the frames left until the damage bonus from Red Stew expires.

___
### GetRevelationCharge () {: aria-label='Functions' }
#### float GetRevelationCharge ( ) {: .copyable aria-label='Functions' }

___
### GetRockBottomDamage () {: aria-label='Functions' }
#### float GetRockBottomDamage ( ) {: .copyable aria-label='Functions' }

___
### GetRockBottomLuck () {: aria-label='Functions' }
#### float GetRockBottomLuck ( ) {: .copyable aria-label='Functions' }

___
### GetRockBottomMaxFireDelay () {: aria-label='Functions' }
#### float GetRockBottomMaxFireDelay ( ) {: .copyable aria-label='Functions' }

___
### GetRockBottomMoveSpeed () {: aria-label='Functions' }
#### float GetRockBottomMoveSpeed ( ) {: .copyable aria-label='Functions' }

___
### GetRockBottomShotSpeed () {: aria-label='Functions' }
#### float GetRockBottomShotSpeed ( ) {: .copyable aria-label='Functions' }

___
### GetRockBottomTearRange () {: aria-label='Functions' }
#### float GetRockBottomTearRange ( ) {: .copyable aria-label='Functions' }

___
### GetRUAWizardTimer () {: aria-label='Functions' }
#### int GetRUAWizardTimer ( ) {: .copyable aria-label='Functions' }

___
### GetShotSpeedModifier () {: aria-label='Functions' }
#### int GetShotSpeedModifier ( ) {: .copyable aria-label='Functions' }
Used for Experimental Treatment and for stat boosts from Void.

Adds `0.2 * modifier` to the player's ShotSpeed.

Experimental Treatment adds `-1`, `0` or `1` depending on the shot speed rolled. Void may randomly add `1`.

___
### GetSmeltedTrinkets () {: aria-label='Functions' }
#### table GetSmeltedTrinkets ( [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html)[] TrinketList = nil ) {: .copyable aria-label='Functions' }
Returns a table of smelted trinkets and their corresponding amounts. The returned table contains the following fields:

|Field|Type|Comment|
|:--|:--|:--|
| trinketAmount | int | |
| goldenTrinketAmount | int | |

The optional TrinketList param can be used as a filter to only return the provided TrinketTypes for better performance.

___
### GetSmeltedTrinketDesc () {: aria-label='Functions' }
#### table GetSmeltedTrinketDesc ( [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) ) {: .copyable aria-label='Functions' }
Returns a table of the provided smelted trinket and their corresponding amounts. The returned table contains the following fields:

|Field|Type|Comment|
|:--|:--|:--|
| trinketAmount | int | |
| goldenTrinketAmount | int | |

___
### GetSoulLocketBonus () {: aria-label='Functions' }
#### table GetSoulLocketBonus ( ) {: .copyable aria-label='Functions' }
Returns a table of fields corresponding to each stat that Soul Locket can increase and the active amount of bonuses tied to each stat.

The fields are: `FireDelay`, `Damage`, `TearRange`, `ShotSpeed`, `Luck`, `MoveSpeed`.

___
### GetSpecialGridCollision () {: aria-label='Functions' }
#### int GetSpecialGridCollision ( [Vector](Vector.md) Position = self.Position ) {: .copyable aria-label='Functions' }      

___
### GetSpeedModifier () {: aria-label='Functions' }
#### int GetSpeedModifier ( ) {: .copyable aria-label='Functions' }
Used for Experimental Treatment and for stat boosts from Void.

Adds `0.2 * modifier` to the player's MoveSpeed.

Experimental Treatment adds `-1`, `0` or `1` depending on the speed rolled. Void may randomly add `1`.

___
### GetSpoofedCollectiblesList () {: aria-label='Functions' }
#### table[] GetSpoofedCollectiblesList ( ) {: .copyable aria-label='Functions' }

|Field|Type|Comment|
|:--|:--|:--|
| CollectibleID | [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) | |
| AppendedCount | int | |
| IsBlocked | boolean | |

___
### GetStatMultiplier () {: aria-label='Functions' }
#### float GetStatMultiplier ( ) {: .copyable aria-label='Functions' }
Returns the multiplier added to stats gained from any items.

???- info "Multipliers"
    - **Tainted Bethany**: x0.75
    - **Cracked Crown**: x1.2

___
### GetSuplexAimCountdown () {: aria-label='Functions' }
#### int GetSuplexAimCountdown ( ) {: .copyable aria-label='Functions' }

___
### GetSuplexLandPosition () {: aria-label='Functions' }
#### [Vector](Vector.md) GetSuplexLandPosition ( ) {: .copyable aria-label='Functions' }

___
### GetSuplexState () {: aria-label='Functions' }
#### [SuplexState](enums/SuplexState.md) GetSuplexState ( ) {: .copyable aria-label='Functions' }

___
### GetSuplexTargetPosition () {: aria-label='Functions' }
#### [Vector](Vector.md) GetSuplexTargetPosition ( ) {: .copyable aria-label='Functions' }

___
### GetTearDisplacement () {: aria-label='Functions' }
#### int GetTearDisplacement ( ) {: .copyable aria-label='Functions' }
Returns the player's TearDisplacement value, used to check what eye the player is shooting from.

???+ info "Return info"
    - `1` Right eye
    - `-1` Left eye

___
### GetTearRangeModifier () {: aria-label='Functions' }
#### int GetTearRangeModifier ( ) {: .copyable aria-label='Functions' }
Used for Experimental Treatment and for stat boosts from Void.

Adds `2.5 * modifier` to the player's TearRange.

Experimental Treatment adds `-1`, `0` or `1` depending on the range rolled. Void may randomly add `1`.

___
### GetTearsCap () {: aria-label='Functions' }
#### int GetTearsCap ( ) {: .copyable aria-label='Functions' }
Returns the soft tears cap. Default is `5.0`. Not affected by firedelay modifiers.

___
### GetTotalActiveCharge () {: aria-label='Functions' }
#### int GetTotalActiveCharge ( [ActiveSlot](https://wofsauge.github.io/IsaacDocs/rep/enums/ActiveSlot.html) Slot ) {: .copyable aria-label='Functions' }

___
### GetUrnSouls () {: aria-label='Functions' }
#### int GetUrnSouls ( ) {: .copyable aria-label='Functions' }

___
### GetVoidedCollectiblesList () {: aria-label='Functions' }
#### [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html)[] GetVoidedCollectiblesList ( ) {: .copyable aria-label='Functions' }
Retuns a table containing the [CollectibleTypes](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) of all voided Active items.

___
### GetWeapon () {: aria-label='Functions' }
#### [Weapon](Weapon.md) GetWeapon ( int Slot ) {: .copyable aria-label='Functions' }
Returns the Weapon object in the corresponding slot, or `nil` if no Weapon can be found. Slot needs to be between `0` and `4`.

???- info "Info"
    Weapon slots and their descriptions:

    - `0` - Backup Weapon such as Notched Axe and Urn of Souls.
    - `1` - Primary Weapon.
    - `2` - Additional Weapon. Few instances of this exist in the vanilla game, but it can be populated by mods.
    - `3` - Additional Weapon.
    - `4` - Additional Weapon.

    Always check for `nil`, even for slot `1` as it can be deleted by mods via [Isaac.DestroyWeapon()](Isaac.md#destroyweapon).

___
### GetWeaponModifiers () {: aria-label='Functions' }
#### int GetWeaponModifiers ( ) {: .copyable aria-label='Functions' }
Returns a bitmask of [WeaponModifiers](enums/WeaponModifier.md).

___
### GetWildCardItem () {: aria-label='Functions' }
#### int GetWildCardItem ( ) {: .copyable aria-label='Functions' }
Returns the item that was last used by the player and would be activated again upon using Wild Card.

If the player used an active item, its `CollectibleType` is returned. If the player used a consumable, its variant is returned. If the player used ? Mark Card, returns `1`. If no active item had ever been used by the player before, turns `0`.

___
### GetWildCardItemType () {: aria-label='Functions' }
#### [PocketItemType](enums/PocketItemType.md) GetWildCardItemType ( ) {: .copyable aria-label='Functions' }
Returns the type of item that was last used by the player and would be activated again upon using Wild Card.

If the player used a consumable (including ? Mark Card), returns `ItemType.ITEM_PASSIVE`. If no active item had been used by the player before, returns `255`.

___
### GetWispCollectiblesList () {: aria-label='Functions' }
#### table GetWispCollectiblesList ( ) {: .copyable aria-label='Functions' }
Returns a table of [CollectibleTypes](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) corresponding to the item wisps the player has.

___
### HasCamoEffect () {: aria-label='Functions' }
#### boolean HasCamoEffect ( ) {: .copyable aria-label='Functions' }

___
### HasChanceRevive () {: aria-label='Functions' }
#### boolean HasChanceRevive ( ) {: .copyable aria-label='Functions' }
Returns true if a "?" would be displayed on the player's extra life count (ie, the player has Guppy's Collar, or a modded revive item with the `chancerevive` string in REPENTOGON's [customtags items.xml attribute](xml/items.md)).

___
### HasForcedCamoEffect () {: aria-label='Functions' }
#### boolean HasForcedCamoEffect ( ) {: .copyable aria-label='Functions' }

___
### HasGoldenTrinket () {: aria-label='Functions' }
#### boolean HasGoldenTrinket ( [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) Trinket ) {: .copyable aria-label='Functions' }
Returns true if you have a golden variant of the provided [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html).

___
### HasInstantDeathCurse () {: aria-label='Functions' }
#### boolean HasInstantDeathCurse ( ) {: .copyable aria-label='Functions' }
Returns true when the player is in the Lost form triggered by either the white fire in Downpour or Soul of The Lost. (or when in Tainted Jacob's ghost form when being touched by Dark Esau)

___
### HasPoisonImmunity () {: aria-label='Functions' }
#### boolean HasPoisonImmunity ( ) {: .copyable aria-label='Functions' }

???- info "Info"
    Returns `true` if the player has one of the following items / effects / transformations.

	- Bob transformation
    - Bob's Curse
    - Jupiter

___
### IncrementPlayerFormCounter () {: aria-label='Functions' }
#### void IncrementPlayerFormCounter ( [PlayerForm](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerForm.html) Form, int Count ) {: .copyable aria-label='Functions' }
Increases or decreases the counter towards one of the player's transformations. `Count` can be negative to decrement the [PlayerForm](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerForm.html).

___
### InitPostLevelInitStats () {: aria-label='Functions' }
#### void InitPostLevelInitStats ( ) {: .copyable aria-label='Functions' }
Call this after spawning characters with "special" tears (Forgotten, Lilith, Azazel etc) with InitTwin, or they won't have their proper tear type.

___
### InitTwin () {: aria-label='Functions' }
#### [EntityPlayer](EntityPlayer.md) InitTwin ( [PlayerType](https://wofsauge.github.io/IsaacDocs/rep/enums/PlayerType.html) PlayerType ) {: .copyable aria-label='Functions' }
Initializes a "twin" player that is controlled by the player's same controller, similarly to Jacob & Esau.

___
### IsCollectibleAnimFinished () {: aria-label='Functions' }
#### boolean IsCollectibleAnimFinished ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, string Animation ) {: .copyable aria-label='Functions' }
Returns true if the animation associated with the collectible is visible.

___
### IsCollectibleBlocked () {: aria-label='Functions' }
#### boolean IsCollectibleBlocked ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible ) {: .copyable aria-label='Functions' }
Returns true if the [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) was blocked. Collectibles can only be blocked by use of [BlockCollectible](EntityPlayer.md#blockcollectible).

___
### IsCollectibleCostumeVisible () {: aria-label='Functions' }
#### boolean IsCollectibleCostumeVisible ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, int PlayerSpriteLayerID ) {: .copyable aria-label='Functions' }
#### boolean IsCollectibleCostumeVisible ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, string PlayerSpriteLayerName ) {: .copyable aria-label='Functions' }
Returns `true` if the costume associated with the collectible is visible.

___
### IsEntityValidTarget () {: aria-label='Functions' }
#### boolean IsEntityValidTarget ( [Entity](Entity.md) Entity ) {: .copyable aria-label='Functions' }
Returns `false` for entities such as Dark Esau or Blood Puppy in its angered form.

___
### IsFootstepFrame () {: aria-label='Functions' }
#### boolean IsFootstepFrame ( int Foot = -1 ) {: .copyable aria-label='Functions' }       
???+ info "Info"
    - `-1` - Returns true every 12 frames.
    - `0` - Returns true every 24 frames.
    - `1` - Always false.

___
### IsHeadless () {: aria-label='Functions' }
#### boolean IsHeadless ( ) {: .copyable aria-label='Functions' }
Returns `true` is the player is headless due to collectibles such as Guillotine, The Intruder, Scissors, and Decap Attack.

___
### IsHologram () {: aria-label='Functions' }
#### boolean IsHologram ( ) {: .copyable aria-label='Functions' }
Returns `true` if the player is the non-active form of Tainted Lazarus with Birthright.

___
### IsInvisible () {: aria-label='Functions' }
#### boolean IsInvisible ( ) {: .copyable aria-label='Functions' }
Returns `true` if the player has the Faded Polaroid / Camo Undies effect active.

___
### IsItemCostumeVisible () {: aria-label='Functions' }
#### boolean IsItemCostumeVisible ( [ItemConfig_Item](ItemConfig_Item.md) Item, int PlayerSpriteLayerID ) {: .copyable aria-label='Functions' }
#### boolean IsItemCostumeVisible ( [ItemConfig_Item](ItemConfig_Item.md) Item, int PlayerSpriteLayerName ) {: .copyable aria-label='Functions' }

___
### IsLocalPlayer () {: aria-label='Functions' }
#### boolean IsLocalPlayer ( ) {: .copyable aria-label='Functions' }
For online play. Returns `true` if you're a local player, `false` otherwise.

___
### IsNullItemCostumeVisible () {: aria-label='Functions' }
#### boolean IsNullItemCostumeVisible ( int nullItem, int layerID = 0 ) {: .copyable aria-label='Functions' }
#### boolean IsNullItemCostumeVisible ( int nullItem, string layerName ) {: .copyable aria-label='Functions' }

___
### IsPostLevelInitFinished () {: aria-label='Functions' }
#### boolean IsPostLevelInitFinished ( ) {: .copyable aria-label='Functions' }

___
### IsTrinketBlocked () {: aria-label='Functions' }
#### boolean IsTrinketBlocked ( [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) Trinket ) {: .copyable aria-label='Functions' }
Returns true if the [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) was blocked. Collectibles can only be blocked by use of [BlockTrinket](EntityPlayer.md#blocktrinket).

___
### IsUrethraBlocked () {: aria-label='Functions' }
#### boolean IsUrethraBlocked ( ) {: .copyable aria-label='Functions' }
Returns true when the player can no longer shoot due to charging the [Kidney Stone](https://bindingofisaacrebirth.wiki.gg/wiki/Kidney_Stone) item.

___
### MorphToCoopGhost () {: aria-label='Functions' }
#### void MorphToCoopGhost ( ) {: .copyable aria-label='Functions' }
Turns the player into a co-op ghost.

___
### PlayCollectibleAnim () {: aria-label='Functions' }
#### void PlayCollectibleAnim ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, boolean CheckBodyLayers, string AnimationName, int Frame = -1 ) {: .copyable aria-label='Functions' }
Plays an animation tied to the provided collectible.

___
### PlayDelayedSFX () {: aria-label='Functions' }
#### void PlayDelayedSFX ( [SoundEffect](https://wofsauge.github.io/IsaacDocs/rep/enums/SoundEffect.html) ID, int SoundDelay = 0, int FrameDelay = 2, float Volume = 1.0 ) {: .copyable aria-label='Functions' }
Plays a sound effect after a delay.

___
### PlayItemNullAnimation () {: aria-label='Functions' }
#### boolean PlayItemNullAnimation ( string AnimationName ) {: .copyable aria-label='Functions' }
Returns ``true`` if animation was set successfully, ``false`` otherwise. Useful for item state/hold items.

___
### RemoveCollectibleByHistoryIndex () {: aria-label='Functions' }
#### void RemoveCollectibleByHistoryIndex ( int Index ) {: .copyable aria-label='Functions' }
Removes the collectible from the player associated with the specified history index.

___
### RemovePocketItem () {: aria-label='Functions' }
#### void RemovePocketItem ( [PillCardSlot](enums/PillCardSlot.md) Slot ) {: .copyable aria-label='Functions' }

___
### RemovePoopSpell () {: aria-label='Functions' }
#### void RemovePoopSpell ( int Position = 0 ) {: .copyable aria-label='Functions' }
Removes the poop spell from the specified queue position and shifts all spells after it forward to fill the space. A new spell is randomly picked to fill the last position. Poop spells are only used by Tainted ???.

___
### RemoveInnateCollectible () {: aria-label='Functions' }
#### int RemoveInnateCollectible ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, int Amount = 1, string GroupKey = "" ) {: .copyable aria-label='Functions' }
Removes innate collectibles from the specified group. Returns the actual number of innate items removed.

___
### RemoveInnateTrinket () {: aria-label='Functions' }
#### int RemoveInnateTrinket ( [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) Trinket, int Amount = 1, string GroupKey = "" ) {: .copyable aria-label='Functions' }
Removes innate trinkets from the specified group. Returns the actual number of innate items removed.

Note that golden trinkets must be added/removed separately.

___
### RerollAllCollectibles () {: aria-label='Functions' }
#### void RerollAllCollectibles ( [RNG](RNG.md) rng, boolean includeActiveItems ) {: .copyable aria-label='Functions' }
Rerolls all of the player's collectibles.

___
### ResetPlayer () {: aria-label='Functions' }
#### void ResetPlayer ( ) {: .copyable aria-label='Functions' }
???+ info "Info"
    This is used by the Genesis active item.

___
### ReviveCoopGhost () {: aria-label='Functions' }
#### boolean ReviveCoopGhost ( ) {: .copyable aria-label='Functions' }

___
### SalvageCollectible () {: aria-label='Functions' }
#### void SalvageCollectible ( [EntityPickup](EntityPickup.md) Pickup, [RNG](RNG.md) rng = PickupDropRNG, [ItemPoolType](https://wofsauge.github.io/IsaacDocs/rep/enums/ItemPoolType.html) Pool = ItemPoolType.POOL_NULL) {: .copyable aria-label='Functions' }
#### void SalvageCollectible ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, [Vector](Vector.md) position = playerPosition, [RNG](RNG.md) rng = PlayerDropRNG, [ItemPoolType](https://wofsauge.github.io/IsaacDocs/rep/enums/ItemPoolType.html) Pool = ItemPoolType.POOL_NULL ) {: .copyable aria-label='Functions' }
Produces a random quantity of various pickups, similar to Tainted Cain's ability.

???+ info "Info"
    The provided [EntityPickup](EntityPickup.md) will be removed by this function. Use the override to avoid this.

___
### SetActionHoldDrop () {: aria-label='Functions' }
#### void SetActionHoldDrop ( int duration ) {: .copyable aria-label='Functions' }

___
### SetActiveVarData () {: aria-label='Functions' }
#### void SetActiveVarData ( int VarData, [ActiveSlot](https://wofsauge.github.io/IsaacDocs/rep/enums/ActiveSlot.html) Slot ) {: .copyable aria-label='Functions' }

___
### SetBagOfCraftingContent () {: aria-label='Functions' }
#### void SetBagOfCraftingContent ( [BagOfCraftingPickup](enums/BagOfCraftingPickup.md)[] ContentTable ) {: .copyable aria-label='Functions' }
Sets the content of the bag to the content of the table. Table must use valid [BagOfCraftingPickup](enums/BagOfCraftingPickup.md) ids. Table can be shorter than 8, in which case the remaining indexes are set to empty.

___
### SetBagOfCraftingOutput () {: aria-label='Functions' }
#### void SetBagOfCraftingOutput ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible ) {: .copyable aria-label='Functions' }
Sets the output of the player's Bag of Crafting to the specified collectible.

___
### SetBagOfCraftingSlot () {: aria-label='Functions' }
#### void SetBagOfCraftingSlot ( int SlotID, [BagOfCraftingPickup](enums/BagOfCraftingPickup.md) PickupID ) {: .copyable aria-label='Functions' }
Sets the specified slot in the player's Bag of Crafting to the specified pickup.

If a slot is set to empty (0 - `BagOfCraftingPickup.BOC_NONE`) then all slots after it will automatically be shifted down to fill the empty space.

___
### SetBlackHeart () {: aria-label='Functions' }
#### void SetBlackHeart ( int BlackHeart ) {: .copyable aria-label='Functions' }

___
### SetBladderCharge () {: aria-label='Functions' }
#### void SetBladderCharge ( int Charge ) {: .copyable aria-label='Functions' }
Used by the [Kidney Stone](https://bindingofisaacrebirth.wiki.gg/wiki/Kidney_Stone) item.

???+ bug "Bug"
    The player's head turns pitch black when this function is used without Kidney Stone.

___
### SetBlinkLockTime () {: aria-label='Functions' }
#### void SetBlinkLockTime ( int Time ) {: .copyable aria-label='Functions' }

___
### SetBloodLustCounter () {: aria-label='Functions' }
#### void SetBloodLustCounter ( int Counter ) {: .copyable aria-label='Functions' }

___
### SetBodyScale () {: aria-label='Functions' }
#### [Vector](Vector.md) SetBodyScale ( [Vector](Vector.md) scale ) {: .copyable aria-label='Functions' }
Sets the body scale vector, mostly used for rendering the head. This value can be reset by the game when evaluating cache, so you'll need to re-set it then.
Alternatively use the RenderBody callback
___
### SetBombPlaceDelay () {: aria-label='Functions' }
#### void SetBombPlaceDelay ( int Delay ) {: .copyable aria-label='Functions' }

___
### SetCambionConceptionState () {: aria-label='Functions' }
#### void SetCambionConceptionState ( int State ) {: .copyable aria-label='Functions' }
Sets how much damage has been taken for the Cambion Conception item.

Note that the game only spawns a familiar when the player takes damage, if this counter is now at 15, 30, 60 or 90. You cannot trigger a birth directly with this function.

___
### SetCanShoot () {: aria-label='Functions' }
#### boolean SetCanShoot ( boolean CanShoot ) {: .copyable aria-label='Functions' }
Instantaneously disables (or enables) the player's ability to shoot. The base game primarily uses this for special challenges.

___
### SetCharmOfTheVampireKills () {: aria-label='Functions' }
#### void SetCharmOfTheVampireKills ( int KillAmount ) {: .copyable aria-label='Functions' }

___
### SetConceptionFamiliarFlags () {: aria-label='Functions' }
#### void SetConceptionFamiliarFlags ( [ConceptionFamiliarFlag](enums/ConceptionFamiliarFlag.md) Flags ) {: .copyable aria-label='Functions' }
Sets the bitmask corresponding to which familiars have been spawned by Cambion/Immaculate Conception. The additional familiars provided by this bitmask are spawned during familiar cache evaluation, but only while the player has one of those two items.

___
### SetControllerIndex () {: aria-label='Functions' }
#### void SetControllerIndex ( int Idx, boolean IncludePlayerOwned = false ) {: .copyable aria-label='Functions' }
Changes the player's controller index.

If `IncludePlayerOwned` is set to true, also sets the ControllerIndex for the player's subplayer/twinplayer, if any.

___
### SetD8DamageModifier () {: aria-label='Functions' }
#### void SetD8DamageModifier ( float Modifier ) {: .copyable aria-label='Functions' }

___
### SetD8FireDelayModifier () {: aria-label='Functions' }
#### void SetD8FireDelayModifier ( float Modifier ) {: .copyable aria-label='Functions' }

___
### SetD8RangeModifier () {: aria-label='Functions' }
#### void SetD8RangeModifier ( float Modifier ) {: .copyable aria-label='Functions' }

___
### SetD8SpeedModifier () {: aria-label='Functions' }
#### void SetD8SpeedModifier ( float Modifier ) {: .copyable aria-label='Functions' }

___
### SetDamageModifier () {: aria-label='Functions' }
#### void SetDamageModifier ( int Modifier ) {: .copyable aria-label='Functions' }
Used for Experimental Treatment and for stat boosts from Void.

Modifier is applied to the player as flat damage.

Experimental Treatment adds `-1`, `0` or `1` depending on the damage rolled. Void may randomly add `1`.

___
### SetDonateLuck () {: aria-label='Functions' }
#### void SetDonateLuck ( int Value ) {: .copyable aria-label='Functions' }
Does not trigger cache evaluation.

For simply incrementing this luck, consider the [DonateLuck](https://wofsauge.github.io/IsaacDocs/rep/EntityPlayer.html?h=donateluck#donateluck) function instead.

___
### SetEdenDamage () {: aria-label='Functions' }
#### void SetEdenDamage ( float Value ) {: .copyable aria-label='Functions' }
Sets the offset of the player's damage stat for Eden's random stats. Has no effect on players that aren't Eden or Tainted Eden.

___
### SetEdenFireDelay () {: aria-label='Functions' }
#### void SetEdenFireDelay ( float Value ) {: .copyable aria-label='Functions' }
Sets the offset of the player's fire delay stat for Eden's random stats. Has no effect on players that aren't Eden or Tainted Eden.

___
### SetEdenLuck () {: aria-label='Functions' }
#### void SetEdenLuck ( float Value ) {: .copyable aria-label='Functions' }
Sets the offset of the player's luck stat for Eden's random stats. Has no effect on players that aren't Eden or Tainted Eden.

___
### SetEdenRange () {: aria-label='Functions' }
#### void SetEdenRange ( float Value ) {: .copyable aria-label='Functions' }
Sets the offset of the player's range stat for Eden's random stats. Has no effect on players that aren't Eden or Tainted Eden.

___
### SetEdenShotSpeed () {: aria-label='Functions' }
#### void SetEdenShotSpeed ( float Value ) {: .copyable aria-label='Functions' }
Sets the offset of the player's shot speed stat for Eden's random stats. Has no effect on players that aren't Eden or Tainted Eden.

___
### SetEdenSpeed () {: aria-label='Functions' }
#### void SetEdenSpeed ( float Value ) {: .copyable aria-label='Functions' }
Sets the offset of the player's speed stat for Eden's random stats. Has no effect on players that aren't Eden or Tainted Eden.

___
### SetEveSumptoriumCharge () {: aria-label='Functions' }
#### void SetEveSumptoriumCharge ( int ChargeNum ) {: .copyable aria-label='Functions' }
Sets the current charge of Tainted Eve's innate Sumptorium ability.

___
### SetFireDelayModifier () {: aria-label='Functions' }
#### void SetFireDelayModifier ( int Modifier ) {: .copyable aria-label='Functions' }
Used for Experimental Treatment and for stat boosts from Void.

Grants `0.5 * modifier` flat tears per second to the player.

Experimental Treatment adds `-1`, `0` or `1` depending on the fire delay rolled. Void may randomly add `1`.

___
### SetFootprintColor () {: aria-label='Functions' }
#### void SetFootprintColor ( [KColor](https://wofsauge.github.io/IsaacDocs/rep/KColor.html) color, boolean RightFoot = false ) {: .copyable aria-label='Functions' }
Sets the player's footprint color.

___
### SetForceCamoEffect () {: aria-label='Functions' }
#### void SetForceCamoEffect ( boolean Force ) {: .copyable aria-label='Functions' }

___
### SetForgottenSwapFormCooldown () {: aria-label='Functions' }
#### void SetForgottenSwapFormCooldown ( int Cooldown ) {: .copyable aria-label='Functions' }

___
### SetGnawedLeafTimer () {: aria-label='Functions' }
#### void SetGnawedLeafTimer ( int Timer ) {: .copyable aria-label='Functions' }

___
### SetHallowedGroundCountdown () {: aria-label='Functions' }
#### void SetHallowedGroundCountdown ( int Countdown ) {: .copyable aria-label='Functions' }
Sets the grace period countdown of retaining stats from the Hallowed Ground/Star of Bethlehem aura.

___
### SetHeadDirection () {: aria-label='Functions' }
#### void SetHeadDirection ( [Direction](https://wofsauge.github.io/IsaacDocs/rep/enums/Direction.html) Direction, int Time, boolean Force = false ) {: .copyable aria-label='Functions' }
Locks the player's head animation to the specified [Direction](https://wofsauge.github.io/IsaacDocs/rep/enums/Direction.html). `Force` will override existing head direction locks, such as the one from firing Mom's Knife.

___
### SetHeadDirectionLockTime () {: aria-label='Functions' }
#### void SetHeadDirectionLockTime ( int Time ) {: .copyable aria-label='Functions' }
How long the player's head should be forced to stay in its current direction.

___
### SetHeadScale () {: aria-label='Functions' }
#### [Vector](Vector.md) SetHeadScale ( [Vector](Vector.md) scale ) {: .copyable aria-label='Functions' }
Sets the head scale vector, mostly used for rendering the head. This value can be reset by the game when evaluating cache, so you'll need to re-set it then.
Alternatively use the RenderHead callback
___
### SetImExcitedSpeedupCountdown () {: aria-label='Functions' }
#### void SetImExcitedSpeedupCountdown ( int Countdown ) {: .copyable aria-label='Functions' }

___
### SetImmaculateConceptionState () {: aria-label='Functions' }
#### void SetImmaculateConceptionState ( int State ) {: .copyable aria-label='Functions' }
Sets how many hearts have been collected for the Immaculate Conception item.

Note that the game checks to spawn a familiar only when the player picks up a heart, so you cannot trigger that directly with this function.

If you set a value that is greater than 14, the value is automatically capped at 14, meaning that the next heart picked up will spawn a familiar.

___
### SetInnateCollectibleCount () {: aria-label='Functions' }
#### int SetInnateCollectibleCount ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, int NewCount, string GroupKey = "", boolean AddCostume = true ) {: .copyable aria-label='Functions' }
Changes the current count of an innate collectible in the specified group. Triggers cache evals and callbacks appropriately if any items needed to be added or removed to reach the desired count, and returns the number of items added or removed (removals are negative). Does nothing if the count is already the desired value.

___
### SetInnateCollectibleGroup () {: aria-label='Functions' }
#### void SetInnateCollectibleGroup ( string GroupKey, table NewCounts, boolean AddCostume = true ) {: .copyable aria-label='Functions' }
Updates the contents of the specified innate collectible group to match the provided table. The table must use [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) for the keys and the desired counts as the values.

Any items currently in the group but not specified in the table are removed. Triggers cache evals and callbacks appropriately if any items need to be added or removed to reach their desired count.

___
### SetInnateTrinketCount () {: aria-label='Functions' }
#### int SetInnateTrinketCount ( [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) Trinket, int NewCount, string GroupKey = "", boolean AddCostume = true ) {: .copyable aria-label='Functions' }
Changes the current count of an innate trinket in the specified group. Automatically triggers cache evals and callbacks appropriately if any items needed to be added or removed to reach the desired count, and returns the number of items added or removed (removals are negative). Does nothing if the count is already the desired value.

Note that golden trinkets are counted separately.

___
### SetInnateTrinketGroup () {: aria-label='Functions' }
#### void SetInnateTrinketGroup ( string GroupKey, table NewCounts, boolean AddCostume = true ) {: .copyable aria-label='Functions' }
Updates the contents of the specified innate collectible group to match the provided table. The table must use [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) for the keys and the desired counts as the values.

Any items currently in the group but not specified in the table are removed. Triggers cache evals and callbacks appropriately if any items need to be added or removed to reach their desired count.

Note that golden trinkets are counted separately.

___
### SetItemState () {: aria-label='Functions' }
#### void SetItemState ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible ) {: .copyable aria-label='Functions' }
Changes the player's item state to the specified collectible. This is usually used for collectibles that the player holds above their head before activating (i.e: Bob's Rotten Head, Glass Cannon).

___
### SetItemStateCooldown () {: aria-label='Functions' }
#### void SetItemStateCooldown ( int Cooldown ) {: .copyable aria-label='Functions' }

___
### SetKeepersSackBonus () {: aria-label='Functions' }
#### void SetKeepersSackBonus ( int Bonus ) {: .copyable aria-label='Functions' }
Sets the current coin bonus for the player's [Keeper's Sack](https://bindingofisaacrebirth.wiki.gg/wiki/Keeper's_Sack) collectible.

___
### SetLaserColor () {: aria-label='Functions' }
#### void SetLaserColor ( [Color](Color.md) color ) {: .copyable aria-label='Functions' }
Sets the player's laser color.

___
### SetLuckModifier () {: aria-label='Functions' }
#### void SetLuckModifier ( int Modifier ) {: .copyable aria-label='Functions' }
Used for Experimental Treatment and for stat boosts from Void.

The modifier is added directly to the player's Luck stat.

Experimental Treatment adds `-1`, `0` or `1` depending on the luck rolled. Void may randomly add `1`.

___
### SetMaggyHealthDrainCooldown () {: aria-label='Functions' }
#### void SetMaggyHealthDrainCooldown ( int Cooldown ) {: .copyable aria-label='Functions' }

___
### SetMaggySwingCooldown () {: aria-label='Functions' }
#### void SetMaggySwingCooldown ( int Cooldown ) {: .copyable aria-label='Functions' }
Sets the cooldown of Tainted Magdalene's swing attack to the specified amount of frames.

___
### SetMawOfTheVoidCharge () {: aria-label='Functions' }
#### void SetMawOfTheVoidCharge ( int Charge ) {: .copyable aria-label='Functions' }

___
### SetMaxBladderCharge () {: aria-label='Functions' }
#### void SetMaxBladderCharge ( int Charge ) {: .copyable aria-label='Functions' }
Sets the maximum charge for when the player stops shooting and charges the Kidney Stone item.

___
### SetMegaBlastDuration () {: aria-label='Functions' }
#### void SetMegaBlastDuration ( int Duration ) {: .copyable aria-label='Functions' }
Sets the duration of the Mega Blast laser to the specified amount of frames. Setting the duration above zero will activate the effect if it wasn't already active.

???+ bug "Bug"
	If the Mega Blast laser is active and you call the function again with a lower duration, the laser will persist even after the amount of frames has passed until the player leaves the room.

___
### SetMontezumaRevengeCharge () {: aria-label='Functions' }
#### void SetMontezumaRevengeCharge ( int Charge ) {: .copyable aria-label='Functions' }

___
### SetNextUrethraBlockFrame () {: aria-label='Functions' }
#### void SetNextUrethraBlockFrame ( int Frame ) {: .copyable aria-label='Functions' }
Sets the frame at which the player stops shooting and starts charging the Kidney Stone item.

___
### SetPlanCKillCountdown () {: aria-label='Functions' }
#### void SetPlanCKillCountdown ( int Countdown ) {: .copyable aria-label='Functions' }

___
### SetPonyCharge () {: aria-label='Functions' }
#### void SetPonyCharge ( int Time ) {: .copyable aria-label='Functions' }
Sets the duration of the charge effect from the A Pony and White Pony to the specified amount of frames.

___
### SetPoopSpell () {: aria-label='Functions' }
#### void SetPoopSpell ( int Slot, [PoopSpellType](https://wofsauge.github.io/IsaacDocs/rep/enums/PoopSpellType.html) PoopSpellType ) {: .copyable aria-label='Functions' }
Sets the specified slot in the poop list to a type of poop. This is only used by Tainted ???.

___
### SetPotatoPeelerUses () {: aria-label='Functions' }
#### void SetPotatoPeelerUses ( int Amount ) {: .copyable aria-label='Functions' }

___
### SetPurityState () {: aria-label='Functions' }
#### void SetPurityState ( [PurityState](enums/PurityState.md) State ) {: .copyable aria-label='Functions' }
Set the state in which the [Purity](https://bindingofisaacrebirth.wiki.gg/wiki/Purity) item effect currently is.

___
### SetRedStewBonusDuration () {: aria-label='Functions' }
#### void SetRedStewBonusDuration ( int Duration ) {: .copyable aria-label='Functions' }
Sets the duration of the damage bonus given by the Red Stew collectible to the specified amount of frames. Setting the duration above 0 will activate the effect if it wasn't active already.

___
### SetRevelationCharge () {: aria-label='Functions' }
#### void SetRevelationCharge ( float Charge ) {: .copyable aria-label='Functions' }

___
### SetRockBottomDamage () {: aria-label='Functions' }
#### void SetRockBottomDamage ( float Damage ) {: .copyable aria-label='Functions' }

___
### SetRockBottomLuck () {: aria-label='Functions' }
#### void SetRockBottomLuck ( float Luck ) {: .copyable aria-label='Functions' }

___
### SetRockBottomMaxFireDelay () {: aria-label='Functions' }
#### void SetRockBottomMaxFireDelay ( float MaxFireDelay ) {: .copyable aria-label='Functions' }

___
### SetRockBottomMoveSpeed () {: aria-label='Functions' }
#### void SetRockBottomMoveSpeed ( float MoveSpeed ) {: .copyable aria-label='Functions' }

___
### SetRockBottomShotSpeed () {: aria-label='Functions' }
#### void SetRockBottomShotSpeed ( float ShotSpeed ) {: .copyable aria-label='Functions' }

___
### SetRockBottomTearRange () {: aria-label='Functions' }
#### void SetRockBottomTearRange ( float TearRange ) {: .copyable aria-label='Functions' }

___
### SetRUAWizardTimer () {: aria-label='Functions' }
#### void SetRUAWizardTimer ( int timer ) {: .copyable aria-label='Functions' }

___
### SetShotSpeedModifier () {: aria-label='Functions' }
#### void SetShotSpeedModifier ( int Modifier ) {: .copyable aria-label='Functions' }
Used for Experimental Treatment and for stat boosts from Void.

Adds `0.2 * modifier` to the player's ShotSpeed.

Experimental Treatment adds `-1`, `0` or `1` depending on the shot speed rolled. Void may randomly add `1`.

___
### SetSpeedModifier () {: aria-label='Functions' }
#### void SetSpeedModifier ( int Modifier ) {: .copyable aria-label='Functions' }
Used for Experimental Treatment and for stat boosts from Void.

Adds `0.2 * modifier` to the player's MoveSpeed.

Experimental Treatment adds `-1`, `0` or `1` depending on the speed rolled. Void may randomly add `1`.

___
### SetSuplexAimCountdown () {: aria-label='Functions' }
#### void SetSuplexAimCountdown ( int Countdown ) {: .copyable aria-label='Functions' }

___
### SetSuplexLandPosition () {: aria-label='Functions' }
#### void SetSuplexLandPosition ( [Vector](Vector.md) Position ) {: .copyable aria-label='Functions' }

___
### SetSuplexState () {: aria-label='Functions' }
#### void SetSuplexState ( [SuplexState](enums/SuplexState.md) State ) {: .copyable aria-label='Functions' }

___
### SetSuplexTargetPosition () {: aria-label='Functions' }
#### void SetSuplexTargetPosition ( [Vector](Vector.md) Position ) {: .copyable aria-label='Functions' }

___
### SetTearDisplacement () {: aria-label='Functions' }
#### void SetTearDisplacement ( int Displacement ) {: .copyable aria-label='Functions' }
Sets the player's TearDisplacement value, which represents which eye the player is shooting from.

Note that the game will typically alternate this value BEFORE shooting a tear.

???+ info "TearDisplacement"
    - `1` Right eye
    - `-1` Left eye

___
### SetTearPoisonDamage () {: aria-label='Functions' }
#### void SetTearPoisonDamage ( float Damage ) {: .copyable aria-label='Functions' }

___
### SetTearRangeModifier () {: aria-label='Functions' }
#### void SetTearRangeModifier ( int Modifier ) {: .copyable aria-label='Functions' }
Used for Experimental Treatment and for stat boosts from Void.

Adds `2.5 * modifier` to the player's TearRange.

Experimental Treatment adds `-1`, `0` or `1` depending on the range rolled. Void may randomly add `1`.

___
### SetUrethraBlock () {: aria-label='Functions' }
#### void SetUrethraBlock ( boolean Blocked ) {: .copyable aria-label='Functions' }
Sets whether the tear spam attack from the Kidney Stone collectible is about to activate. If the player does not have the Kidney Stone collectible, the effect is immediately activated.

???+ bug "Bug"
	Setting the `Blocked` argument to `false` seems to do nothing at all.

___
### SetWeapon () {: aria-label='Functions' }
#### void SetWeapon ( [Weapon](Weapon.md) Weapon, int WeaponSlot ) {: .copyable aria-label='Functions' }
Sets the active Weapon in the assigned `WeaponSlot`.

???- info "Info"
    Weapon slots and their descriptions:

    - `0` - Backup Weapon such as Notched Axe and Urn of Souls.
    - `1` - Primary Weapon.
    - `2` - Additional Weapon. Few instances of this exist in the vanilla game, but it can be populated by mods.
    - `3` - Additional Weapon.
    - `4` - Additional Weapon.

    Always check for `nil`, even for slot `1` as it can be deleted by mods via [Isaac.DestroyWeapon()](Isaac.md#destroyweapon).

___
### ShootBlueCandle () {: aria-label='Functions' }
#### [EntityEffect](EntityEffect.md) ShootBlueCandle ( [Vector](Vector.md) Direction ) {: .copyable aria-label='Functions' }
Makes the player shoot a blue flame from the Candle collectible.

___
### ShuffleCostumes () {: aria-label='Functions' }
#### void ShuffleCostumes ( int Seed = Random( ) ) {: .copyable aria-label='Functions' }
Randomizes the current costumes.

___
### SpawnAquariusCreep () {: aria-label='Functions' }
#### [EntityEffect](https://wofsauge.github.io/IsaacDocs/rep/EntityEffect.html) SpawnAquariusCreep ( [TearParams](https://wofsauge.github.io/IsaacDocs/rep/TearParams.html) TearParams = self.TearParams) {: .copyable aria-label='Functions' }
Spawns a creep effect that acts like the ones created by Aquarius, including inhereting the player's `TearParams`. Supports passing a custom `TearParams` instead.

???+ info "Info"
    For reference, this is how the game calculates the `TearParams` for this normally:
	
	``player->GetTearHitParams(&params, WeaponType.WEAPON_TEARS, (*player->GetTearPoisonDamage() * 0.666f) / player->_damage, -(int)(-Isaac::Random(2) != 0) & 2 - 1, nil)``

___
### SpawnClot () {: aria-label='Functions' }
#### void SpawnClot ( [Vector](Vector.md) pos, boolean AllowPlayerDeath = false ) {: .copyable aria-label='Functions' } 

Acts like a use of Sumptorium, removing health and spawning a clot with the type of health removed. If `AllowPlayerDeath` is set, a clot will spawn even if the health drained will kill the player.

___
### SpawnSaturnusTears () {: aria-label='Functions' }
#### int SpawnSaturnusTears ( ) {: .copyable aria-label='Functions' }
Spawns a ring of tears that orbit around the player akin to the Saturnus collectible.

___
### SwapForgottenForm () {: aria-label='Functions' }
#### boolean SwapForgottenForm ( boolean Force = false, boolean NoEffects = false) {: .copyable aria-label='Functions' }
If the player is The Forgotten/The Soul, the two will swap forms. Otherwise, this function does nothing.

`Force` will swap even if the subplayer doesn't have any health, or while a room/stage transition is active. `NoEffects` will disable the dust effect & fade from white when switching from The Soul to The Forgotten.

Returns `true` on success, otherwise `false`.

___
### SyncConsumableCounts () {: aria-label='Functions' }
#### void SyncConsumableCounts ( [EntityPlayer](EntityPlayer.md) Player, int CollectibleFlags ) {: .copyable aria-label='Functions' }      

___
### Teleport () {: aria-label='Functions' }
#### void Teleport ( [Vector](Vector.md) Position, boolean DoEffects = true, boolean TeleportTwinPlayers = false ) {: .copyable aria-label='Functions' }
Teleports the player to a position within the room. 

`DoEffects` controls whether the teleport animation and sound plays. `TeleportTwinPlayers` controls whether twin players (e.g. Esau, Tainted Lazarus w/ Birthright) are teleported alongside this one.

___
### TriggerDevilDealTaken () {: aria-label='Functions' }
#### void TriggerDevilDealTaken ( [EntityPickup](EntityPickup.md) Pickup, integer PaidPrice ) {: .copyable aria-label='Functions' }
Triggers all effects that react to a devil deal being taken (i.e. Redemption).

Should be triggered whenever a pickup is collected when inside a room that can generate devil deals.

___
### TriggerRoomClear () {: aria-label='Functions' }
#### void TriggerRoomClear ( ) {: .copyable aria-label='Functions' }
Triggers effects on the player as if a room was cleared (i.e. Charging actives).

___
### TryAddToBagOfCrafting () {: aria-label='Functions' }
#### boolean TryAddToBagOfCrafting ( [EntityPickup](EntityPickup.md) Pickup ) {: .copyable aria-label='Functions' }
Tries to add the specified pickup to the player's Bag of Crafting. Returns true if successful.

___
### TryDecreaseGlowingHourglassUses () {: aria-label='Functions' }
#### void TryDecreaseGlowingHourglassUses ( int Uses, boolean ForceHourglass = false ) {: .copyable aria-label='Functions' }
Attempts to decrease the uses left for the Glowing Hourglass collectible, if the player has it. `ForceHourglass` instantly removes all the charges and turns Glowing Hourglass into it's regular Hourglass form.

???+ bug "Bug"
	`Uses` are only decreased by 1 regardless of how large of a number you tell it to remove.
	
___
### TryFakeDeath () {: aria-label='Functions' }
#### boolean TryFakeDeath ( ) {: .copyable aria-label='Functions' }
Spawns a copy of the player at its current position and plays the death animation and sound.

___
### TryForgottenThrow () {: aria-label='Functions' }
#### boolean TryForgottenThrow ( [Vector](Vector.md) Direction ) {: .copyable aria-label='Functions' }
If the player is holding Tainted Forgotten, he is thrown towards the specified direction.

___
### TryPreventDeath () {: aria-label='Functions' }
#### boolean TryPreventDeath ( ) {: .copyable aria-label='Functions' }
Adds a heart container to a character if there are none left to prevent death, depending on its [HealthType](enums/HealthType.md).

Returns `true` on success, otherwise `false`.

___
### TryRemoveSmeltedTrinket () {: aria-label='Functions' }
#### void TryRemoveSmeltedTrinket ( [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) ID ) {: .copyable aria-label='Functions' }    
Tries to remove the specified smelted trinket from the player.

___
### UnblockCollectible () {: aria-label='Functions' }
#### void UnblockCollectible ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible ) {: .copyable aria-label='Functions' }
Unblocks the [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) that was blocked through [BlockCollectible](EntityPlayer.md#blockcollectible).

___
### UnblockTrinket () {: aria-label='Functions' }
#### void UnblockTrinket ( [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) Trinket ) {: .copyable aria-label='Functions' }
Unblocks the [TrinketType](https://wofsauge.github.io/IsaacDocs/rep/enums/TrinketType.html) that was blocked through [BlockTrinket](EntityPlayer.md#blocktrinket).

___
### UpdateIsaacPregnancy () {: aria-label='Functions' }
#### void UpdateIsaacPregnancy ( boolean UpdateCambion ) {: .copyable aria-label='Functions' }
Set `true` if you want to update the [Cambion Conception](https://bindingofisaacrebirth.wiki.gg/wiki/Cambion_Conception) costume, otherwise updates the [Immaculate Conception](https://bindingofisaacrebirth.wiki.gg/wiki/Immaculate_Conception) costume.

___
### VoidHasCollectible () {: aria-label='Functions' }
#### boolean VoidHasCollectible ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible ) {: .copyable aria-label='Functions' }
Returns true if the specified collectible has been consumed by the Void collectible.

___
