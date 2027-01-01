---
tags:
  - File
---
# File "bossportraits.xml"

**Resource-Folder**{: .xmlInfo .red}: Using this file in a resource folder of a mod will replace the original file.

**Content-Folder**{: .xmlInfo .green }: Using this file in a content folder will allow adding custom bosses.

## Custom Bosses

To add custom bosses to your mod, add a `bossportraits.xml` file to your mod's content folder.

### Example

```xml
<bosses root="gfx/ui/boss/" stb="example/boss_rooms.stb">
	<boss id="1" name="Green Monstro" nameimage="BossName_20.0_Monstro.png" portrait="Portrait_20.0_Monstro_Green.png" pivotX="96" pivotY="132" />
</bosses>
```
### boss Attributes

| Variable-Name | Possible Values | Description |
|:--|:--|:--|
|id|int|Local ID for your boss for use in XMLs and your bosses `stb`. The subtype of the boss' rooms in the `stb` must match this value.|
|name|string|Name for your boss. Used to obtain your boss' ID in lua code via [Isaac.GetBossIdByName()](../Isaac.md#getbossidbyname), and to tie your boss entry to entities2.xml|
|nameimage|string|Filepath for the boss’s VS screen name png, relative to the `root`.|
|portrait|string|Filepath for the boss’s VS screen portrait png, relative to the `root`.|
|pivotX, pivotY|int|Defines a center point for the `portrait` for the VS screen animation. Typically around where they touch the ground visually.<br>0/0 is the top left corner of the png.|
|achievement|int or string|Achievement required for the boss to spawn naturally. Use IDs for [vanilla achievements](../enums/Achievement.md), or name strings for [custom achievements](achievements.md).|

???+ note "More Info"
    For more information about this xml, check the original docs entry [here](https://wofsauge.github.io/IsaacDocs/rep/xml/bosspools.html).

### Rooms

The top level `bosses` node must include an `stb` attribute containing the path to the file containing the rooms for your custom bosses (the path is assumed to start from `content/rooms/`). This path should be uniquely named for your mod, since matching files from all mods will be loaded.

Each `boss` entry in your XML must include an `id`. The rooms for the boss in your `stb` must use that exact ID as a subtype. These are dynamically remapped to the boss's in-game ID when loaded.

### entities2.xml

The `name` of your boss must be used as the `bossID` attribute of related entities in [entities2.xml](entities.md). You must also set `boss="1"`.

The boss' VS screen intro will not display properly without these attributes applied to at least one entity in the room.

### Boss Pools

To allow your custom boss to spawn naturally as the boss of a floor, use [bosspools.xml](bosspools.md) to add it to the pool for a vanilla (or custom) stage.
