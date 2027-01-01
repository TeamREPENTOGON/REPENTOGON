---
tags:
  - File
---
# File "bosspools.xml"

**Resource-Folder**{: .xmlInfo .red}: Using this file in a resource folder of a mod will replace the original file.

**Content-Folder**{: .xmlInfo .green }: Using this file in a content folder will allow adding new boss pools, or add custom bosses to vanilla pools.

To add a boss pool for a [customs stage](stages.md), or add a [custom boss](bossportraits.md) to a vanilla boss pool, add a `bosspools.xml` file to your mod's content folder.

### Example

```xml
<bosspools>
	<pool name="#GREEN_BASEMENT_NAME">
		<boss id="10" weight="1" />		<!-- Pestilence -->
		<boss id="87" weight="1" />		<!-- Rotgut -->
		<boss id="Green Monstro" weight="1" />	<!-- Custom Boss-->
	</pool>
	<pool name="Scatman’s World">
		<boss id="30" weight="1" />		<!-- The Bloat -->
	</pool>
	<pool name="basement">
		<boss id="30" weight="1" />  <!-- Adds The Bloat to the vanilla basement -->
	</pool>
</bosspools>
```

### Attributes

| Variable-Name | Possible Values | Description |
|:--|:--|:--|
|id|int or string|The [BossType](../enums/BossType.md) of a vanilla boss, or the `name` of a [custom boss](bossportraits.md).|
|weight|float|Affects the likelihood of encountering the boss. The standard weight value is "1".|

Each `pool` must include a `name` attribute, which is either the `name` of a [customs stage](stages.md), or the `name` of a vanilla boss pool (see below).

| Vanilla Boss Pools |
|:--|
|"basement"|
|"cellar"|
|"burning basement"|
|"caves"|
|"catacombs"|
|"flooded caves"|
|"depths"|
|"necropolis"|
|"dank depths"|
|"womb"|
|"utero"|
|"scarred womb"|
|"downpour"|
|"dross"|
|"mines"|
|"ashpit"|
|"mausoleum"|
|"gehenna"|
|"corpse"|

???+ note "More Info"
    For more information about this xml, check the original docs entry [here](https://wofsauge.github.io/IsaacDocs/rep/xml/bosspools.html).
