---
tags:
  - Class
---
# Class "EntityPickup"

## Class Diagram
--8<-- "docs/snippets/EntityClassDiagram_NewFunkyMode.md"
## Functions

### AddCollectibleCycle () {: aria-label='Functions' }
#### boolean AddCollectibleCycle ( int id ) {: .copyable aria-label='Functions' }

___
### CanJeraDuplicate () {: aria-label='Functions' }
#### boolean CanJeraDuplicate ( ) {: .copyable aria-label='Functions' }
Returns true if the Jera rune can be used to duplicate this pickup. Note that a pickup MUST be considered "rerollable" (ie `CanReroll`) in order to be eligible for Jera duplication.

Custom pickups can be blacklisted from Jera duplication using the `nojera` customtag in [entities2.xml](xml/entities.md).

___
### CanReroll () {: aria-label='Functions' }
#### boolean CanReroll ( ) {: .copyable aria-label='Functions' }
Returns true if this pickup can be "rerolled". Note that this also covers other actions such as Moving Box, Jera, Void, Ace Cards, etc.

Custom pickups can be blacklisted from Jera duplication using the `norerollpickup` customtag in [entities2.xml](xml/entities.md).

You can also dynamically alter the result of this function using [SetCanRerollOverride](EntityPickup.md#setcanrerolloverride).

___
### ClearCanRerollOverride () {: aria-label='Functions' }
#### void ClearCanRerollOverride ( ) {: .copyable aria-label='Functions' }
Removes any override set by [SetCanRerollOverride](EntityPickup.md#setcanrerolloverride).

___
### GetAlternatePedestal () {: aria-label='Functions' }
#### int GetAlternatePedestal ( ) {: .copyable aria-label='Functions' }

___
### GetCanRerollOverride () {: aria-label='Functions' }
#### boolean GetCanRerollOverride ( ) {: .copyable aria-label='Functions' }
See [SetCanRerollOverride](EntityPickup.md#setcanrerolloverride).

Returns `nil` if no override is set.

___
### GetCollectibleCycle () {: aria-label='Functions' }
#### [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html)[] GetCollectibleCycle ( ) {: .copyable aria-label='Functions' }
Returns a table of all [CollectibleTypes](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) being used inside its collectible cycle (i.e. Glitched Crown).

___
### GetDropDelay () {: aria-label='Functions' }
#### int GetDropDelay ( ) {: .copyable aria-label='Functions' }

___
### GetFlipCollectible () {: aria-label='Functions' }
#### [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) GetFlipCollectible ( ) {: .copyable aria-label='Functions' }
Returns [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) if Flip save state exists, `nil` otherwise.

___
### GetLootList () {: aria-label='Functions' }
#### [LootList](LootList.md) GetLootList ( boolean shouldAdvance = false ) {: .copyable aria-label='Functions' }
Returns a **read-only** version of the pickup's [LootList](LootList.md). Loot inside pickups can be seen through use of the Guppy's Eye collectible.

`shouldAdvance` determines if the loot RNG should advance or not.
___
### GetMegaChestLeftCollectible () {: aria-label='Functions' }
#### [EntityPickup](EntityPickup.md) GetMegaChestLeftCollectible ( ) {: .copyable aria-label='Functions' }
If called on an EntityPickup for the right-side of an open Mega Chest, returns the left-side collectible. Otherwise returns `nil`.

___
### GetMegaChestOtherCollectible () {: aria-label='Functions' }
#### [EntityPickup](EntityPickup.md), boolean GetMegaChestRightCollectible ( ) {: .copyable aria-label='Functions' }
If called on an EntityPickup belonging to an open Mega Chest, returns the other collectible and a boolean indicating if this collectible is on the right-side. Otherwise, returns `nil`.

___
### GetMegaChestRightCollectible () {: aria-label='Functions' }
#### [EntityPickup](EntityPickup.md) GetMegaChestRightCollectible ( ) {: .copyable aria-label='Functions' }
If called on an EntityPickup for the left-side of an open Mega Chest, returns the right-side collectible. Otherwise returns `nil`.

___
### GetPickupGhost () {: aria-label='Functions' }
#### [EntityEffect](EntityEffect.md) GetPickupGhost ( ) {: .copyable aria-label='Functions' }
Returns the `EffectVariant.PICKUP_GHOST` EntityEffect visible through Guppy's Eye. If not visible, returns `nil`.

___
### GetPriceSprite () {: aria-label='Functions' }
#### [Sprite](Sprite.md) GetPriceSprite ( ) {: .copyable aria-label='Functions' }

___
### GetRandomPickupVelocity () {: aria-label='Functions' }
#### [Vector](Vector.md) GetRandomPickupVelocity ( [Vector](Vector.md) Position, [RNG](RNG.md) RNG = nil, int VelocityType = 0 ) {: .copyable aria-label='Functions' }
`VelocityType` 0 will shoot pickups in a random direction around the wanted position.
`VelocityType` 1 will shoot pickups in a cone pointing down, mostly used for Beggar payouts.
`VelocityType` also seems to affect pickups in Challenge Rooms, causing them to have a weaker velocity.

???+ warning "Warning"
    This is a static function and must be called via `EntityPickup.GetRandomPickupVelocity(Position, RNG, VelocityType)`.

___
### GetVarData () {: aria-label='Functions' }
#### int GetVarData ( ) {: .copyable aria-label='Functions' }

___
### HasFlipData () {: aria-label='Functions' }
#### boolean HasFlipData ( ) {: .copyable aria-label='Functions' }
Returns `true` if pickup is collectible and has Flip save state.

___
### InitFlipState () {: aria-label='Functions' }
#### void InitFlipState ( [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) = CollectibleType.COLLECTIBLE_NULL, boolean SetupCollectibleGraphics = true ) {: .copyable aria-label='Functions' }
Initiates the flip state for the pickup with the provided [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html).

___
### IsBlind () {: aria-label='Functions' }
#### boolean IsBlind ( ) {: .copyable aria-label='Functions' }
Returns `true` if the pickup is a collectible pedestal and is hidden. Always returns `false` for non-collectible EntityPickups.

???+ warning "Warning"
    This value does not account for curse of the blind, it only reflects the blind state of pickups that are normally blind without curses involved. Ex: alt path's extra item.
___
### MakeShopItem () {: aria-label='Functions' }
#### void MakeShopItem ( int ShopItemID ) {: .copyable aria-label='Functions' }

___
### ReloadGraphics () {: aria-label='Functions' }
#### void ReloadGraphics ( boolean IgnoreBlind ) {: .copyable aria-label='Functions' }

___
### RemoveCollectibleCycle () {: aria-label='Functions' }
#### void RemoveCollectibleCycle ( ) {: .copyable aria-label='Functions' }

___
### SetAlternatePedestal () {: aria-label='Functions' }
#### void SetAlternatePedestal ( int PedestalType ) {: .copyable aria-label='Functions' }
Sets the graphics of the item pedestal. Does nothing for non-collectible EntityPickups.

___
### SetCanRerollOverride () {: aria-label='Functions' }
#### void SetCanRerollOverride ( boolean CanReroll ) {: .copyable aria-label='Functions' }
Overrides all other conditions for whether or not a pickup can be rerolled (see [CanReroll](EntityPickup.md#canreroll)). Primarily useful to dynamically make a specific pickup unable to be rerolled.

The override can be dismissed using [ClearCanRerollOverride](EntityPickup.md#clearcanrerolloverride).

Note that this attribute is persistent and will be remembered even if you leave the room and come back.

___
### SetDropDelay () {: aria-label='Functions' }
#### void SetDropDelay ( int Delay ) {: .copyable aria-label='Functions' }

___
### SetForceBlind () {: aria-label='Functions' }
#### void SetForceBlind ( boolean SetBlind ) {: .copyable aria-label='Functions' }
Hides pedestal items similar to Curse of the Blind. Does nothing for non-collectible EntityPickups.

___
### SetNewOptionsPickupIndex () {: aria-label='Functions' }
#### int SetNewOptionsPickupIndex ( ) {: .copyable aria-label='Functions' }
Returns the new pickup index.
___
### SetupCollectibleGraphics () {: aria-label='Functions' }
[ ](#){: .static .tooltip .badge }
#### static void SetupCollectibleGraphics ( [Sprite](Sprite.md) Sprite, integer Layer, [CollectibleType](https://wofsauge.github.io/IsaacDocs/rep/enums/CollectibleType.html) Collectible, boolean Blind = false, integer Seed = Random(), boolean LoadGraphics = false  ) {: .copyable aria-label='Functions' }
Static method. Used to replace layer's spritesheet of the sprite object with collectible sprite. Seed is used for April Fools challenge to choose random collectible.

___
### SetVarData () {: aria-label='Functions' }
#### void SetVarData ( int VarData ) {: .copyable aria-label='Functions' }

___
### ShouldIgnoreModifiers () {: aria-label='Functions' }
[ ](#){: .static .tooltip .badge }
#### static boolean ShouldIgnoreModifiers ( ) {: .copyable aria-label='Functions' }
Returns whether or not global modifiers (ex. Glitched Crown) should be ignored.
Only returns a meaningful value when spawning or morphing a pickup.

___
### TriggerShopPurchase () {: aria-label='Functions' }
#### void TriggerShopPurchase ( [EntityPlayer](EntityPlayer.md) Player, integer PaidPrice ) {: .copyable aria-label='Functions' }
Makes the player pay the specified price and triggers all effects that react to a Shop Item being purchased.

A `PaidPrice` == 0, will make the function get the price from the pickup directly. If you don't want the player to pay, use `PickupPrice.PRICE_FREE`

___
### TriggerTheresOptionsPickup () {: aria-label='Functions' }
#### void TriggerTheresOptionsPickup ( ) {: .copyable aria-label='Functions' }
Removes pickups with the same option group (OptionsPickupIndex) as the target pickup.

___
### TryFlip () {: aria-label='Functions' }
#### boolean TryFlip ( ) {: .copyable aria-label='Functions' }
Will try to flip the collectible, such as when using the Flip item on a collectible pedestal with a second, holographic collectible present behind the first one. Returns `true` if successful, `false` otherwise or if used on non-collectible EntityPickups.

___
### TryInitOptionCycle () {: aria-label='Functions' }
#### boolean TryInitOptionCycle ( int NumCycle ) {: .copyable aria-label='Functions' }
Causes the collectible pedestal to start cycling through the specified amount of collectibles, including its own collectible type.

___
### TryRemoveCollectible () {: aria-label='Functions' }
#### boolean TryRemoveCollectible ( ) {: .copyable aria-label='Functions' }
Attempts to remove the collectible from an item pedestal.

Returns `true` if a collectible was successfully removed from the pedestal. Returns `false` if the pedestal was already empty, or if called on a non-collectible EntityPickup.

___
### UpdatePickupGhosts () {: aria-label='Functions' }
#### void UpdatePickupGhosts ( ) {: .copyable aria-label='Functions' }
Updates the `EffectVariant.PICKUP_GHOST` EntityEffect in accordance to the pickup's current [LootList](LootList.md)

___
