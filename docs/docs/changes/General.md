# General changes to the game or game engine

In addition to the API changes listed in the docs, REPENTOGON makes the following general behavior changes to the game:

## LuaJIT

The API has been completely rewritten from scratch, using LuaJIT.

- LuaJIT is an implementation of Lua 5.1 (with some 5.2 and 5.3 features) that runs Lua *significantly* faster, by compiling Lua to machine code. The end result is that on many machines, several large mods can be used simultaneously while still hitting 60 FPS.
- The game's Lua garbage collection has been significantly overhauled, eliminating many problems with stuttering while mods are active, especially when entering a new room.

## Game Window

The Game window now displays the current build version and commit hash of REPENTOGON in its name.

## Vanilla Feature Toggles

Features introduced in Repentance+ can be individually disabled. These are grouped in the ImGui window by the version of Repentance+ that added them. Disabling everything effectively results in a version of Repentance v1.7.9b with Repentance+'s bug fixes.

## Vanilla Bugfixes

REPENTOGON uses Repentance+ version 1.9.7.12 as its backend. All known bugfixes made to the game since, from version 1.9.7.13 to 1.9.7.22, have been backported (including some bugfixes *for* those bugfixes that the base game doesn't have).

- Gameplay changes are *not* backported. We recommend using the Sands of Time mod if you want the newer changes.