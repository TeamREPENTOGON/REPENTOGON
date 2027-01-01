---
tags:
  - File
---
# File "backdrops.xml"

**Resource-Folder**{: .xmlInfo .red}: Using this file in a resource folder of a mod will replace the original file.

**Content-Folder**{: .xmlInfo .green }: Using this file in a content folder will allow adding new overlay effects for backdrops and stages.

???+ note "Stub"
    It would be nice to have more information here on how to utilize fxlayers. In the meantime, refer to the vanilla game's `fxlayers.xml` file for examples, or our [custom stage example mod](https://drive.google.com/file/d/14c3ZjgzKEwWAmJcltRAkNSpPgJsdl762/view?usp=sharing).

### fxLayers

#### New fx Attributes

| Variable-Name | Possible Values | Description |
|:--|:--|:--|
|stage|string|Name of the [custom stage](stages.md) to apply the effect to.|
|backdrop|string|Name of the [backdrop](backdrops.md) to apply the effect to.|

### fxRays

#### New rayGroup Attributes

| Variable-Name | Possible Values | Description |
|:--|:--|:--|
|stages|strings|Comma-separated list of the [custom stages](stages.md) to apply the effect to.|
|backdrop|string|Name of the [backdrop](backdrops.md) to apply the effect to.|

### fxParams

#### New params Attributes

| Variable-Name | Possible Values | Description |
|:--|:--|:--|
|stage|string|Name of the [custom stage](stages.md) to apply the effect to.|
|backdrop|string|Name of the [backdrop](backdrops.md) to apply the effect to.|

???+ note "More Info"
    For more information about this xml, check the original docs entry [here](https://wofsauge.github.io/IsaacDocs/rep/xml/fxlayers.html).
