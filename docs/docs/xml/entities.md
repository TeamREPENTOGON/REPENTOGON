---
tags:
  - File
---
# File "entities2.xml"

**Resource-Folder**{: .xmlInfo .red }: Using this file in a resource folder of a mod will replace the original file.

**Content-Folder**{: .xmlInfo .green }: Using this file in a content folder will add new entities.

| Variable-Name | Possible Values | Description |
|:--|:--|:--|
| coinvalue | int | How much this coin pickup is worth when using GetCoinValue (either by the game or a lua call). |
| customtags | string | Space-separated list of strings. See "CustomTags" section below. |
| nosplit | boolean | Allows preventing this NPC from being split by Meat Cleaver. |
| bagofcrafting | string | Pickups only. Space-separated list of ingredients to add to Bag of Crafting when collected, up to 8. Example: `bagofcrafting="penny bomb key"` Accepted values: [none, redheart, soulheart, blackheart, eternalheart, goldheart, boneheart, rottenheart, penny, nickel, dime, luckypenny, key, goldkey, chargedkey, bomb, goldbomb, gigabomb, minibattery, battery, megabattery, card, pill, rune, diceshard, crackedkey, goldpenny, goldpill, goldbattery, poop] |
| meleecollide | boolean | Pickups only. Whether or not to trigger a collision with the player when hit with a Bone Club / Spirit Sword / etc. |
| boomerang | boolean | Pickups only. Whether to allow this pickup to be "grabbed" by Boomerang and Jawbone. |
| isactiveenemy | boolean | Whether this EntityNPC is treated as an "Active Enemy". |
| minimapiconanim | string | The animation name in your `content/gfx/minimap_icons.anm2` for this entity's [minimap icon](../examples/MinimapIcons.md). Animations from the vanilla `minimap_icons.anm2` may also be used. |
| minimapiconframe | int | The specific frame of the `minimapiconanim` with the desired icon. |
| minimapicongroup | string | Only the highest priority entity in a given group will appear on the minimap. See [the documentation for minimap icons](../examples/MinimapIcons.md) and the [MinimapIconGroup](../enums/MinimapIconGroup.md) enum. |
| minimapiconpriority | int | Only the highest priority entity in a given group will appear on the minimap. See [the documentation for minimap icons](../examples/MinimapIcons.md) and the [MinimapIconPriority](../enums/MinimapIconPriority.md) enum. |

## CustomTags

Repentogon adds a new `customtags` attribute that can contain a space-separated list of strings that can then be checked in-game. Mods can freely add arbitrary string tags to this attribute in the XML and check if they were added to an entity in-game. This makes it easier for mods to add common entity behaviour/traits similar to the existing [EntityTag](https://repentogon.com/enums/EntityTag.html)s without needing to individually list each entity in lua code, and mods can also use `customtags` from other mods in their own XMLs for easier mod compatability.

Capitalization does not matter and is ignored entirely when adding or checking for `customtags`.

Example XML:
```
customtags="yourcustomtag familiarignorebffs familiarblockprojectiles"
```

`customtags` can be checked in-game using the [EntityConfig](https://repentogon.com/EntityConfig.html):

Example Code:
```
local entConfig = EntityConfig.GetEntity(entType, entVar, entSub)

-- Returns true if the entity has the tag string specified.
-- Capitalization does not matter.
if entConfig:HasCustomTag("yourcustomtag") then
  -- ...
end

-- Returns a table containing all customtags specified for this entity.
-- Tags are provided in all lowercase.
local customTags = entConfig:GetCustomTags()
```

Repentogon itself adds some tags that can be used to apply certain behaviours to custom familiars with no required lua code at all:

| customtag | Effects |
|:--|:--|
| familiarignorebffs | The BFFS item will no longer affect this familiar. |
| familiarcantakedamage | Familiars with baseHP above 0 will be able to take damage and die, such as from enemy contact, lasers or explosions. Note that they will only take damage from projectiles if they also have the "familiarblockprojectiles" tag. |
| familiarblockprojectiles | The familiar automatically destroys enemy projectiles on contact. |
| nocharm | Makes the familiar not be charmed by Siren. |
| noerase | Prevents the entity from being erased by the Eraser effect, even if its Type+Variant has already been erased. |
| norerollpickup | Pickups only. Prevents rerolls, Jera, Void, Ace cards, Moving Box, etc. |
| nojera | Pickups only. Prevents duplication via Jera. Note that this tag is unnecessary if norerollpickup is also used. |

???+ note "More Info"
    For more information about this xml, check the original docs entry [here](https://wofsauge.github.io/IsaacDocs/rep/xml/entities2.html). 
