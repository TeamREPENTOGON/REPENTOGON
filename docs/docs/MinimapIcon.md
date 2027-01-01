---
tags:
  - Class
---
# Class "MinimapIcon"

## Functions

### GetAnimation () {: aria-label='Functions' }
#### string GetAnimation ( ) {: .copyable aria-label='Functions' }

___
### GetFrame () {: aria-label='Functions' }
#### int GetFrame ( ) {: .copyable aria-label='Functions' }

___
### GetGroup () {: aria-label='Functions' }
#### [string](enums/MinimapIconGroup.md) GetGroup ( ) {: .copyable aria-label='Functions' }

___
### GetPriority () {: aria-label='Functions' }
#### [MinimapIconPriority](enums/MinimapIconPriority.md) GetPriority ( ) {: .copyable aria-label='Functions' }

___
### GetSprite () {: aria-label='Functions' }
#### [Sprite](Sprite.md) GetSprite ( ) {: .copyable aria-label='Functions' }
Each mod that adds custom icons has its own single shared [Sprite](Sprite.md) used for all of its icons. Please be mindful if you modify this sprite.

If this icon is a vanilla icon, it will instead return the same sprite as [Minimap.GetIconsSprite()](Minimap.md#geticonssprite).

___
