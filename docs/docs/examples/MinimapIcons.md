# Minimap Icons

Custom minimap icons can be added using content folder anm2s, and utilized in XMLs or via lua code.

A couple examples are included in [this example mod for custom stages](https://drive.google.com/file/d/14c3ZjgzKEwWAmJcltRAkNSpPgJsdl762/view?usp=sharing).

## Entity/Room Minimap Icons

### Content Anm2

Add a `content/gfx/minimap_icons.anm2` file to your mod. Each animation can contain multiple icons, similarly to how the vanilla `minimap_icons.anm2` is structured. You will assign icons using the animation name & frame number corresponding to your desired icon.

These icons can be used for both entities and for rooms.

### Groups and Priority

REPENTOGON uses a group & priority system for entity icons, inherited from the pre-existing [MinimapAPI](https://github.com/TazTxUK/MinimapAPI) mod, since it was the most intuitive way to translate the way vanilla’s icons are handled.

The exact group names and priority values are also lifted directly from MinimapAPI to aid in compatibility/porting.

- [MinimapIconGroup](../enums/MinimapIconGroup.md)
    - Essentially a "bucket" for related minimap icons. Only one icon per group will show up on the minimap for a given room.
    - For example, in vanilla, only one coin and one heart can appear as minimap icons for a given room.
- [MinimapIconPriority](../enums/MinimapIconPriority.md)
    - Only the entity with the highest priority within a group will be displayed on the minimap for a given room.
    - Icons are rendered in order of their corresponding priority on the minimap. Since only 4 icons can be displayed at most, only the icons with the highest priorities will appear.

### entities2.xml

You can assign an icon to an entity in [entities2.xml](../xml/entities.md).

```xml
<entities anm2root="gfx/" version="5">
	<entity id="5" variant="20" subtype="555" name="Test Penny" anm2path="test_penny.anm2" coinvalue="3" baseHP="0" stageHP="0" boss="0" champion="0" collisionDamage="0" collisionMass="3" collisionRadius="12" friction="1" numGridCollisionPoints="24" shadowSize="14"
		minimapiconanim="rgon" minimapiconframe="0"
		minimapicongroup="coins" minimapiconpriority="5055" />
</entities>
```

| entities2.xml Attribute | Type | Description |
|:--|:--|:--|
| minimapiconanim | string | The animation name in your `content/gfx/minimap_icons.anm2` for this entity's icon. Animations from the vanilla `minimap_icons.anm2` may also be used. |
| minimapiconframe | int | The specific frame of the `minimapiconanim` with the desired icon. |
| minimapicongroup | string | Only the highest priority entity in a given group will appear on the minimap. See the [MinimapIconGroup](../enums/MinimapIconGroup.md) enum for the groups used for vanilla icons. |
| minimapiconpriority | int | Only the highest priority entity in a given group will appear on the minimap. See the [MinimapIconPriority](../enums/MinimapIconPriority.md) enum for the priorities used for vanilla icons. |

### Lua APIs

Functions for getting or changing minimap icons dynamically are available in the following classes:
- [EntityConfig](../EntityConfig.md)
- [Entity](../Entity.md)
- [EntitySaveState](../EntitySaveState.md)
- [RoomConfig](../RoomConfig.md)
- [RoomDescriptor](../RoomDescriptor.md)

## Curse & Map Item Icons (Below Minimap - Compass, Treasure Map, etc)

### Content Anm2

Add a `content/gfx/mapitemicons.anm2` file to your mod, with up to two animations:
- `icons` for Item Icons
- `curses` for Curse Icons

#### Item Icons

Item icons for below the minimap (like those for Compass, Treasure Map, etc) must be added to a `icons` animation in your `content/gfx/mapitemicons.anm2`.

These icons can be tied to items/effects in [items.xml](../xml/items.md), or manually controlled via lua.

XML example: `mapicon="0" mapiconpriority="1500"`

| items.xml Attribute | Type | Description |
|:--|:--|:--|
| mapicon | int | Frame number in your `content/gfx/mapitemicons.anm2`'s `icons` animation to show below the minimap if the item is owned by any player. |
| effectmapicon | int | Frame number of the icon to show if the [TemporaryEffect](https://wofsauge.github.io/IsaacDocs/rep/TemporaryEffects.html) of the item is applied to any player. |
| mapiconpriority | int | Priority to use for the icon. Affects the order. See the [MapItemIconPriority](../enums/MapItemIconPriority.md) enum. Note that negative values will render to the left of curse icons. |

In lua code, icons can be manually enabled using functions on the [Minimap](../Minimap.md) class.

???+ warning "Warning"
    The game will only render the 7 highest priority item/curse icons. There is currently no way to increase this limit built into REPENTOGON.

#### Curse Icons

Curse icons must all be added to a `curses` animation in your `content/gfx/mapitemicons.anm2`. These icons should be in the same order that your mod's curses are defined in [curses.xml](https://wofsauge.github.io/IsaacDocs/rep/xml/curses.html).
