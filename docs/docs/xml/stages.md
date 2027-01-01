---
tags:
  - File
---
# File "stages.xml"

**Resource-Folder**{: .xmlInfo .red }: Using this file in a resource folder of a mod will replace the original file.

**Content-Folder**{: .xmlInfo .green }: Using this file in a content folder will allow adding custom stages.

## Custom Stages

To add Custom Stages and/or custom StbTypes, add a `stages.xml` file to your mod's content folder.

A functional custom stage only has a couple of other prerequisites:

- A valid `.stb` rooms file for at least one mode (normal or greed).
- A corresponding entry in [bosspools.xml](bosspools.md) with the same `name`

### Example

```xml
<stages root="rooms/" greedroot="rooms/greed/" bossgfxroot="gfx/ui/boss/">
	<stage basestage="2" name="#GREEN_BASEMENT_NAME" path="test/green_basement.stb" playerspot="playerspot_01_basement_green.png" bossspot="bossspot_01_basement_green.png" music="1" backdrop="Green Basement" suffix="_greenbasement" />

	<stage basestage="15" name="Scatman's World" path="scatmans_world.stb" playerspot="playerspot_07_womb.png" bossspot="bossspot_19_void.png" music="Scatman's World" backdrop="Scatman" achievement="SCATMAN_UNLOCK" />
</stages>
```

### Stage Attributes

| Variable Name | Possible Values | Description |
|:--|:--|:--|
| basestage | int | The [StbType](../enums/StbType.md) of a vanilla stage to act as a base.<br>- Your stage will inherit the same [LevelStage](https://wofsauge.github.io/IsaacDocs/rep/enums/LevelStage.html) and [StageType](https://wofsauge.github.io/IsaacDocs/rep/enums/StageType.html) of its base stage.<br>- Your stage's icon will be added to the same slot in the stage transition screen, if entered.<br>- Vanilla or modded code that is unaware of REPENTOGON's custom stages will think your stage is the base stage.<br>- By default, your stage will be treated as an "alt" of the base stage. For example, if your base stage is Downpour, your stage may naturally appear in place of Downpour or Dross, but will NOT replace Basement or Cellar. This natural spawning can be disabled with the `hidden` attribute. |
| name | string | The name of your custom stage. This appears in-game, and is also used to refer to the stage in other XML files, and obtain your stage's ID in lua code. Using a [translation string](stringtable.md) is supported here. |
| path | string | Filename or path to the rooms `.stb` file for your stage, starting from either the `root` or `greedroot` depending on the current mode. |
| playerspot | string | `.png` filepath relative to `bossgfxroot` for the VS screen "floor" sprite for players. |
| bossspot | string | `.png` filepath relative to `bossgfxroot` for the VS screen "floor" sprite for bosses. |
| music | int or string | Music to play on the stage. Use IDs for [vanilla music](https://wofsauge.github.io/IsaacDocs/rep/enums/Music.html), or name strings for [custom music](https://wofsauge.github.io/IsaacDocs/rep/xml/music.html). |
| backdrop | int or string | Default floor backdrop. Use IDs for [vanilla backdrops](https://wofsauge.github.io/IsaacDocs/rep/enums/BackdropType.html), or name strings for [custom backdrops](backdrops.md). |
| suffix | string | Optional suffix used for enemies that support [floor-specific spritesheets](https://wofsauge.github.io/IsaacDocs/rep/xml/entities2.html#floor-specific-sprites). |
| hidden | boolean | Disables the default natural spawning behaviour. You can use the [MC_PRE_LEVEL_SELECT](../enums/ModCallbacks.md#mc_pre_level_select) callback to make the player transition to your stage manually. |
| achievement | int or string | Achievement required for the stage to spawn naturally. Use IDs for [vanilla achievements](../enums/Achievement.md), or name strings for [custom achievements](achievements.md).<br>Doesn't really do anything for `hidden` stages, since they don't spawn naturally. |
| noquests | boolean | Disables vanilla "quest" related events from appearing on your stage, such as secret exits, Knife Piece puzzles, and the Ascent door. |
| singlefloor | string | If your base stage would normally have two "floors", this attribute allows you to make your custom stage a single floor (no I or II suffix).<br>Set to "first" to act as BaseStage I, or set to "second" to act as BaseStage II. |
| sizemodifier | int | Modifier for level generation that allows making the stage bigger or smaller. This specifically affects the number of "loops" performed by level generation, rather than directly corresponding to the number of rooms.<br>Here are some vanilla examples to help illustrate the potential impact of this modifier:<br>- Base value: `min(floor((LevelStage * 10) / 3 + 5 + (seed % 2)), 20)`<br>  - Basement I: 8~9<br>  - Caves I: 15~16<br>  - Depths I and beyond: 20<br>- Curse of the Labyrinth: +4<br>- Curse of the Maze: `min(floor(basevalue * 1.8), 45)`<br>- The Void: 50~54 (note: custom stages using the Void as their BaseStage do not inherit this by default) |
| treasure | boolean | Overrides the default condition for whether treasure rooms can spawn (normally only before Womb). |
| shop | boolean | Overrides the default condition for whether shops can spawn (normally only before Womb). |
| bedroom | boolean | Overrides the default condition for whether bedrooms can spawn (normally only before Womb). |
| otherspecialrooms | boolean | Overrides the default condition for whether miscellaneous special rooms can spawn (normally only before Chest or Dark Room). |
| roomfilter | string | Comma-separated list of vanilla [RoomTypes](https://wofsauge.github.io/IsaacDocs/rep/enums/RoomType.html) to block from spawning on this stage, behaving identically to the [challenges.xml](https://wofsauge.github.io/IsaacDocs/rep/xml/challenges.html) `roomfilter`. Given that, note that some room types will not work (normal rooms, boss rooms, etc). |
| flooded | boolean | Adds water by default to all rooms, regardless of backdrop, like Downpour. |
| rain | boolean | Adds Downpour-like rain. |
| thunder | boolean | Adds Downpour-like thunder. |
| duststorm | boolean | Adds the Ashpit weather overlay. |
| nobugs | boolean | Prevents default spawning of small cosmetic insects. |
| nohorsemen | boolean | Prevents the Harbinger bosses from spawning naturally. |
| dripchance | float | Float chance (0.0~1.0) for a water droplet to spawn each frame.<br>- Downpour: 0.25<br>- Caves / Dank Depths / Womb: ~0.033<br>- Drowned Caves: ~0.167<br>- Scarred Womb: 0.125 |
| emberchance | float | Float chance (0.0~1.0) for a Burning Basement ember to spawn each frame. 0.05 is equivalent to Burning Basement. |
| mode | int | Set to "0" to make the stage normal mode only, or "1" to make it greed mode only.<br>By default, custom stages can appear in either mode **if** they have any rooms for that mode. |

### Stage icon

To define the icon for your stage that appears on the "progress" animation during stage transitions, add a `content/gfx/stageicons.anm2` to your mod, and add an animation with the same `name` as your custom stage's XML entry.

### Testing

Custom stages will appear naturally in the console's `stage` command, allowing you to warp to them easily for testing. Just start typing the name!

### Lua Tips

- You can obtain the ID of your custom stage using [Isaac.GetStageIdByName()](../Isaac.md#getstageidbyname).
- You can obtain the ID of the CURRENT stage using [Isaac.GetCurrentStageConfigId()](../Isaac.md#getcurrentstageconfigid), whether its custom or not.
- If your stage is `hidden`, you can manually cause stage transitions to lead to your stage using the [MC_PRE_LEVEL_SELECT](../enums/ModCallbacks.md#mc_pre_level_select) callback. The transition must still first be triggered by a trapdoor or from [Game():StartStageTransition()](../Game.md#startstagetransition).

### Overlay Effects (FxLayers)

You can add an [fxlayers.xml](fxlayers.md) to your mod's content folder to create overlay effects for your stage, by specifying `stage="YOUR_STAGE_NAME"` or `stages="YOUR_STAGE_NAME"` (see page for [fxlayers.xml](fxlayers.md)).

### Example Mod

We have a zero-lua example mod with two functional custom stages, including examples of some other features such as usage of [fxlayers.xml](fxlayers.md).

Get it here: https://drive.google.com/file/d/14c3ZjgzKEwWAmJcltRAkNSpPgJsdl762/view?usp=sharing
