/* This is saved as UTF-8 with BOM(code page 65001) */
#ifndef I
#define I(ITEM, TRANSLATE)
#endif

#ifndef V
#define V(TYPE, VAR, VALUE)
#endif

/*
 * note: Remove items inside "en_us.inl" may cause compile error, and you
 * need also remove all of them in other language files.
 */

// V(float, UNIFONT_DEFAULT_SIZE, 13)

//=========== Main Menu Bar ==========
// I(BAR_TOOLS, ICON_FA_SCREWDRIVER_WRENCH " Tools") // non-utf8 version is no problem here for en_us
I(BAR_TOOLS, ICON_U8_FA_SCREWDRIVER_WRENCH u8" Tools")
I(BAR_DEBUG_CONSOLE, ICON_U8_FA_TERMINAL u8" Debug Console")
I(BAR_LOG_VIEWER, ICON_U8_FA_NEWSPAPER u8" Log Viewer")
I(BAR_GAME_OPTIONS, ICON_U8_FA_GEARS u8" Game Options")
I(BAR_PERFORMANCE, ICON_U8_FA_GAUGE_HIGH u8" Performance")
I(BAR_STYLE_EDITOR, ICON_U8_FA_PENCIL u8" Style Editor")

I(DEAR_IMGUI_STYLE_EDITOR_WIN_NAME, u8"Dear ImGui Style Editor")

//=========== Console Mega =============

I(CONSOLE_WINDOW_NAME, u8"Console")

I(CONSOLE_CANT_BE_USED_IF_NOT_IN_GAME, u8"[ERROR] %s can't be used if not in-game!")
I(CONSOLE_HELP_OUTSIDE_GAME_HINT, u8"(Only commands enabled to show outside of the game will appear right now.)\n")
I(CONSOLE_NO_MACRO_HINT, u8"No macro with that name.\n")

I(CONSOLE_CMD_HINT, u8"Type your command here (\"help\" for help)")

I(CONSOLE_DEBUG_HINT_1, u8"Entity Positions")
I(CONSOLE_DEBUG_HINT_2, u8"Grid")
I(CONSOLE_DEBUG_HINT_3, u8"Infinite HP")
I(CONSOLE_DEBUG_HINT_4, u8"High Damage")
I(CONSOLE_DEBUG_HINT_5, u8"Show Room Info")
I(CONSOLE_DEBUG_HINT_6, u8"Show Hitspheres")
I(CONSOLE_DEBUG_HINT_7, u8"Show Damage Values")
I(CONSOLE_DEBUG_HINT_8, u8"Infinite Item Charges")
I(CONSOLE_DEBUG_HINT_9, u8"High Luck")
I(CONSOLE_DEBUG_HINT_10, u8"Quick Kill")
I(CONSOLE_DEBUG_HINT_11, u8"Grid Info")
I(CONSOLE_DEBUG_HINT_12, u8"Player Item Info")
I(CONSOLE_DEBUG_HINT_13, u8"Show Grid Collision Points")
I(CONSOLE_DEBUG_HINT_14, u8"Show Lua Memory Usage")

I(CONSOLE_COMBO_HINT_0, u8"Treasure")
I(CONSOLE_COMBO_HINT_1, u8"Shop")
I(CONSOLE_COMBO_HINT_2, u8"Boss")
I(CONSOLE_COMBO_HINT_3, u8"Devil")
I(CONSOLE_COMBO_HINT_4, u8"Angel")
I(CONSOLE_COMBO_HINT_5, u8"Secret")
I(CONSOLE_COMBO_HINT_6, u8"Library")
I(CONSOLE_COMBO_HINT_7, u8"Challenge")
I(CONSOLE_COMBO_HINT_8, u8"Golden Chest")
I(CONSOLE_COMBO_HINT_9, u8"Red Chest")
I(CONSOLE_COMBO_HINT_10, u8"Beggar")
I(CONSOLE_COMBO_HINT_11, u8"Demon Beggar")
I(CONSOLE_COMBO_HINT_12, u8"Curse")
I(CONSOLE_COMBO_HINT_13, u8"Key Master")
I(CONSOLE_COMBO_HINT_14, u8"Boss Rush")
I(CONSOLE_COMBO_HINT_15, u8"Dungeon")

//=========== Console Mega Commands ==========
I(CONSOLE_ACHIEVEMENT_DESC, u8"Unlocks achievements")
I(CONSOLE_ACHIEVEMENT_HELP, u8"Unlocks achievements")

I(CONSOLE_ADD_PLAYER_DESC, u8"Spawns a new player")
I(CONSOLE_ADD_PLAYER_HELP, u8"Spawns a new player entity. On default, it spawns Isaac with controller ID 0.\nPlayer ID -1 lets you take control of a random enemy in the room.\nExample:\n(addplayer 7 1) Spawns Azazel and can be controlled with the second input device (controller 1 in most cases)")

I(CONSOLE_CHALLENGE_DESC, u8"Start a challenge run")
I(CONSOLE_CHALLENGE_HELP, u8"Stops the current run and starts a new run on a random seed with the given challenge ID.\nExample:\n(challenge 20) will start a new Purist challenge run.\n")

I(CONSOLE_CLEAN_BESTIARY, u8"Clear unneeded bestiary data to reduce save file size")
I(CONSOLE_CLEAN_BESTIARY_HELP, u8"Clears bestiary data (encounters, kills etc) from the current save file for any enemy that cannot appear in the bestiary, or does not currently exist (ie, an enemy from a mod that is not currently enabled). Only useful if your save file is nearing the breaking point of 64KB (difficult, but possible).")
I(CONSOLE_CLEAN_BESTIARY_NO_SAVE_LOADED, u8"Cannot clean bestiary data - no save file loaded.\n")
I(CONSOLE_CLEAN_BESTIARY_PROMPT, u8"This will erase the bestiary data (encounters, kills etc) for any enemies that cannot appear in the bestiary, or do not currently exist in your game (such as enemies from mods you do not currently have enabled).\n\nDoing this is only reccomended if your save file is nearing the limit of 64KB (current size: %s).\n\nWould you like to proceed?")
I(CONSOLE_CLEAN_BESTIARY_RESULT, u8"Bestiary cleanup completed. %d/%d enemies removed.\n")

I(CONSOLE_CLEAR_DESC, u8"Clear the debug console")
I(CONSOLE_CLEAR_HELP, u8"Clears all text currently displayed in the debug console. Only the line \"Repentance Console\" will remain.")

I(CONSOLE_CLEARCACHE_DESC, u8"Clear the sprite cache")
I(CONSOLE_CLEARCACHE_HELP, u8"Clears the game's sprite cache. This can be useful for trying to deal with memory issues.\nThis also has the side effect of reloading modded sprites without needing a full game restart.")

I(CONSOLE_CLEARSEEDS_DESC, u8"Clear easter egg seeds in the current run")
I(CONSOLE_CLEARSEEDS_HELP, u8"Clears any \"special\" seed effects in the current run.\nExample:\nThe seed effect GFVE LLLL is applied in a run. Running clearseeds will remove this effect.")

I(CONSOLE_COMBO_DESC, u8"Give items from a specified pool")
I(CONSOLE_COMBO_HELP, u8"Gives a specified number of items from a specified item pool.\nExample:\n(combo 4.6) will give six random items from the Angel item pool.\nNo, I don't know why they made a bespoke ID system for this one (1) command.")

I(CONSOLE_COPY_DESC, u8"Copy previous commands to clipboard")
I(CONSOLE_COPY_HELP, u8"Copies a specified amount of previous console commands to the system clipboard.\nExample:\n(copy 3) will copy the previous three commands.")

I(CONSOLE_COSTUMETEST_DESC, u8"Give the player random costumes")
I(CONSOLE_COSTUMETEST_HELP, u8"Gives the player a specified amount of random costumes.\nExample:\n(costumetest 34) will give the player 34 random costumes.")

I(CONSOLE_CURSE_DESC, u8"Add curses to the current run")
I(CONSOLE_CURSE_HELP, u8"Permanently (until overridden) adds curses to the run. This command uses a bitmask- the curse with an ID of 1 is 1, 2 is 2, 3 is 4, 4 is 8, and so on. In this manner, desired curse ID's are tallied up and multiple can be enabled simultaneously.\nExample:\n(curse 96) will enable Curse of the Blind and Curse of the Maze simultaneously.")

I(CONSOLE_CUTSCENE_DESC, u8"Play a cutscene")
I(CONSOLE_CUTSCENE_HELP, u8"Immediately plays the specified cutscenne.\nExample:\n(cutscene 1) will immediately play the game's intro.")

I(CONSOLE_DEBUG_DESC, u8"Enable a debug flag")
I(CONSOLE_DEBUG_HELP, u8"Enables the specified debug flag.\nExample:\n(debug 3) will grant the player infinite HP.")

I(CONSOLE_DELIRIOUS_DESC, u8"Force Delirious to be a certain boss")
I(CONSOLE_DELIRIOUS_HELP, u8"Overrides the next boss the Delirious item will become.\nExample:\n(delirious 3) will force Delirious to be a Chub.")

I(CONSOLE_EGGS_DESC, u8"Unlock all easter egg seeds")
I(CONSOLE_EGGS_HELP, u8"PERMANENTLY unlocks all easter eggs in this save file.")

I(CONSOLE_FORCEROOM_DESC, u8"Force a room to be used in level generator")
I(CONSOLE_FORCEROOM_HELP, u8"Allows to set any room as \"forced room\". Said room gets weight of 1000, making it more likely to appear on floor with reseed command.")

I(CONSOLE_FULLRESTART_DESC, u8"Closes and reopens the game")
I(CONSOLE_FULLRESTART_HELP, u8"Closes and reopens the game")

I(CONSOLE_GIVEITEM_DESC, u8"Give the character items, trinkets, cards, and pills")
I(CONSOLE_GIVEITEM_HELP, u8"Gives the main player items, trinkets, cards and pills. These can either be by name or by prefix. Prefixes are (c) for items, (t) for trinkets, (T) for golden trinkets, (p) for pills, (P) for horse pills, and (k) for cards. Most pocket items count as cards.\nThis command also has shorthand which is just (g).\nExamples:\n(giveitem c1) will give the player The Sad Onion.\n(giveitem t1) will give the player Gulp!\n(giveitem p1) will give the player a Bad Trip pill.\n(giveitem k1) will give the player 0 - The Fool.")

I(CONSOLE_GIVEITEM2_DESC, u8"Give player 2 items, trinkets, cards, and pills")
I(CONSOLE_GIVEITEM2_HELP, u8"Gives the second player items, trinkets, cards and pills. These can either be by name or by prefix. Prefixes are (c) for items, (t) for trinkets, (T) for golden trinkets, (p) for pills, (P) for horse pills, and (k) for cards. Most pocket items count as cards.\nThis command also has shorthand which is just (g).\nExamples:\n(giveitem2 c1) will give the player The Sad Onion.\n(giveitem2 t1) will give the player Gulp!\n(giveitem2 p1) will give the player a Bad Trip pill.\n(giveitem2 k1) will give the player 0 - The Fool.")

I(CONSOLE_GIVEEFFECT_DESC, u8"Give the character a TemporaryEffect")
I(CONSOLE_GIVEEFFECT_HELP, u8"Gives the main player TemporaryEffects, by ID or name. Grants the effect of Null Items by default, or prefix the ID with (c) for Collectible effects or (t) for Trinket effects.\nThis command also has shorthand which is just (ge).\nExamples:\n(giveeffect 74) will give the player Luna's tears up Null Item.\n(giveeffect c34) will give the player Book of Belial's damage up effect.")

I(CONSOLE_REMOVEEFFECT_DESC, u8"Removes a TemporaryEffect from the character")
I(CONSOLE_REMOVEEFFECT_HELP, u8"Removes TemporaryEffects from the main player, by ID or name. Removes Null Items by default, or prefix the ID with (c) for Collectible effects or (t) for Trinket effects.\nThis command also has shorthand which is just (re).")

I(CONSOLE_GOTO_DESC, u8"Teleport to a new room")
I(CONSOLE_GOTO_HELP, u8"Teleports the character to a new room. Use (d) for a standard room, (s) for a special room, or three numbers to teleport to an existing room on the floor.\nExample:\n(goto s.boss.1010) will go to a Monstro fight.")

I(CONSOLE_GRIDSPAWN_DESC, u8"Spawn a grid entity")
I(CONSOLE_GRIDSPAWN_HELP, u8"Spawns a new grid entity of the given ID at a random place in the room.")

I(CONSOLE_HELP_DESC, u8"Get info about commands")
I(CONSOLE_HELP_HELP, u8"Retrieve further info about a command and its syntax.")

I(CONSOLE_LISTCOLLECTIBLES_DESC, u8"List current items")
I(CONSOLE_LISTCOLLECTIBLES_HELP, u8"Lists the items the player currently has.")

I(CONSOLE_LOCKACHIEVEMENT_DESC, u8"Locks achievements")
I(CONSOLE_LOCKACHIEVEMENT_HELP, u8"Locks achievements")

I(CONSOLE_LUA_DESC, u8"Run Lua code")
I(CONSOLE_LUA_HELP, u8"Runs the given Lua code immediately. Anything which would work in a standard file will work here.\nThis command also has shorthand which is just (l).")

I(CONSOLE_LUAMEM_DESC, u8"Display lua memory usage")
I(CONSOLE_LUAMEM_HELP, u8"Displays the currently used RAM of LUA.")

I(CONSOLE_LUAMOD_DESC, u8"Reload a Lua mod")
I(CONSOLE_LUAMOD_HELP, u8"Reloads Lua code for the given mod folder.\nExample:\n(luamod testmod) will reload Lua code for the mod in the folder \"testmod\".")

I(CONSOLE_LUARESET_DESC, u8"[EXPERIMENTAL] Reset the Lua context")
I(CONSOLE_LUARESET_HELP, u8"Destroys the current Lua context and recreates it from scratch. This is mostly a backend command meant to help sync up networked play.\nThis has Unforeseen Consequences if done in-game, please only do this on the menu unless you know what you're doing. Please?")

I(CONSOLE_LUARUN_DESC, u8"Run a Lua file")
I(CONSOLE_LUARUN_HELP, u8"Runs a given Lua file immediately.\nExample:\n(luarun mods/test/test.lua) would run \"test.lua\" inside the \"test\" mod folder.")

I(CONSOLE_MACRO_DESC, u8"Trigger a set of commands")
I(CONSOLE_MACRO_HELP, u8"Run a set of commands in a specified order. These are effectively shortcuts. Refer to autocomplete for a list of macro commands.")

I(CONSOLE_METRO_DESC, u8"Force Metronome to be a certain item")
I(CONSOLE_METRO_HELP, u8"Overrides the next item Metronome will become.\nExample:\n(metro c1) will force Metronome to become The Sad Onion.")

I(CONSOLE_NETDELAY_DESC, u8"Change network delay")
I(CONSOLE_NETDELAY_HELP, u8"Changes network delay to a specified value. Can be useful if you see stutters during online gameplay.")

I(CONSOLE_NETSTART_DESC, u8"Initialize online coop")
I(CONSOLE_NETSTART_HELP, u8"Connects player(s) with specified Steam ID to your game (online multiplayer). Allows up to 4 players.\nExample:\nnetstart <steam_user_id1> <steam_user_id2>")

I(CONSOLE_PLAYSFX_DESC, u8"Play a sound effect")
I(CONSOLE_PLAYSFX_HELP, u8"Plays a sound effect immediately.\nExample:\n(playsfx 187) will play an incorrect buzzer.")

I(CONSOLE_PROF_DESC, u8"[BROKEN] Start profiling")
I(CONSOLE_PROF_HELP, u8"Supposed to log information to a CSV. Blame Nicalis!")

I(CONSOLE_PROFSTOP_DESC, u8"[BROKEN] Stop profiling")
I(CONSOLE_PROFSTOP_HELP, u8"Supposed to stop profiling but profiling is broken because we can't have nice things.")

I(CONSOLE_REMOVE_DESC, u8"Remove an item")
I(CONSOLE_REMOVE_HELP, u8"Removes an item from the player immediately. Accepts the same syntax as give, look at that command's help for more info.")

I(CONSOLE_REMOVE2_DESC, u8"Remove an item")
I(CONSOLE_REMOVE2_HELP, u8"Removes an item from the second player immediately. Accepts the same syntax as give, look at that command's help for more info.")

I(CONSOLE_RELOADFX_DESC, u8"Reload floor overlays")
I(CONSOLE_RELOADFX_HELP, u8"Reloads the current floor's effects.")

I(CONSOLE_RELOADSHADERS_DESC, u8"Reload in-game shaders")
I(CONSOLE_RELOADSHADERS_HELP, u8"Reloads any currently loaded shaders.")

I(CONSOLE_RELOADWISPS_DESC, u8"Reload wisps")
I(CONSOLE_RELOADWISPS_HELP, u8"Reloads wisps spawned by Book of Virtues and locusts spawned by Abyss.")

I(CONSOLE_REPEAT_DESC, u8"Repeat prior commands")
I(CONSOLE_REPEAT_HELP, u8"Repeats the previously entered command X amount of times.\nExample:\n(giveitem 1) is used to give the player The Sad Onion. (repeat 5) is then used to give the player The Sad Onion five more times.")

I(CONSOLE_RESEED_DESC, u8"Reseed the current floor")
I(CONSOLE_RESEED_HELP, u8"Reseeds the current floor, generating a brand new layout for it.")

I(CONSOLE_RESTART_DESC, u8"Restart on a new run")
I(CONSOLE_RESTART_HELP, u8"Restarts the game on a new run. Accepts an optional argument which is the character ID.\nExample:\n(restart 3) starts a new run as Judas.")

I(CONSOLE_RESTOCK_DESC, u8"Restocks all shops")
I(CONSOLE_RESTOCK_HELP, u8"Restocks all shops.")

I(CONSOLE_REWIND_DESC, u8"Reset game to last room state")
I(CONSOLE_REWIND_HELP, u8"Makes the game forget about the changes in current room and teleports Isaac back to previous room. Can be used to fix desynchronization issues if you use this command in a room where it happened. (Glowing Hourglass-like effect)")

I(CONSOLE_SEED_DESC, u8"Start a new run with the given seed")
I(CONSOLE_SEED_HELP, u8"Starts a new run with the given seed.\nExample:\n(seed N1CA L1SY) will start a new run with the seed N1CA L1SY.")

I(CONSOLE_SPAWN_DESC, u8"Spawn an entity")
I(CONSOLE_SPAWN_HELP, u8"Spawns a new entity. Syntax is (type).(variant).(subtype).(champion).\nExample:\n(spawn 5.40.1) will spawn a bomb.")

I(CONSOLE_STAGE_DESC, u8"Go to a stage")
I(CONSOLE_STAGE_HELP, u8"Immediately goes to the specified stage. Accepts (a-d) as modifiers, with (a) corresponding to WOTL alts, (b) corresponding to Afterbirth alts, (c) corresponding to Antibirth alts, and (d) corresponding to Repentance alts.\nExample:\n(stage 4d) will take the player to Ashpit II.")

I(CONSOLE_TIME_DESC, u8"Print game time")
I(CONSOLE_TIME_HELP, u8"Prints the total amount of time passed on the run.")

I(CONSOLE_TESTBOSSPOOL_DESC, u8"Print list of bosses for current floor")
I(CONSOLE_TESTBOSSPOOL_HELP, u8"Prints a list of boss names and percentage chance (100%=10000) for current floor.")

I(CONSOLE_FORCEIMPORT_DESC, u8"[EXPERIMENTAL] Forces an import of a save slot file from a previous DLC.")
I(CONSOLE_FORCEIMPORT_HELP, u8"Takes a save slot ID as an argument.")

I(CONSOLE_STAGE_BLUE_WOMB, u8"??? / Blue Womb")
I(CONSOLE_STAGE_HOME_DAY, u8"Home (day)")
I(CONSOLE_STAGE_HOME_NIGHT, u8"Home (night)")

I(CONSOLE_GRID_DECORATION_A, u8"Decoration A")
I(CONSOLE_GRID_DECORATION_B, u8"Decoration B")
I(CONSOLE_GRID_DECORATION_C, u8"Decoration C")
I(CONSOLE_GRID_ROCK, u8"Rock")
I(CONSOLE_GRID_ROCK_CONNECTING, u8"Rock (connecting)")
I(CONSOLE_GRID_BOMB_ROCK, u8"Bomb Rock")
I(CONSOLE_GRID_ALT_ROCK, u8"Alt Rock")
I(CONSOLE_GRID_TINTED_ROCK, u8"Tinted Rock")
I(CONSOLE_GRID_MARKED_SKULL, u8"Marked Skull")
I(CONSOLE_GRID_EVENT_ROCK, u8"Event Rock")
I(CONSOLE_GRID_SPIKED_ROCK, u8"Spiked Rock")
I(CONSOLE_GRID_FOOLS_GOLD_ROCK, u8"Fool's Gold Rock")
I(CONSOLE_GRID_TNT, u8"TNT")
I(CONSOLE_GRID_FIRE_PLACE, u8"Fire Place")
I(CONSOLE_GRID_RED_FIRE_PLACE, u8"Red Fire Place")
I(CONSOLE_GRID_RED_POOP, u8"Red Poop")
I(CONSOLE_GRID_RAINBOW_POOP, u8"Rainbow Poop")
I(CONSOLE_GRID_CORNY_POOP, u8"Corny Poop")
I(CONSOLE_GRID_GOLDEN_POOP, u8"Golden Poop")
I(CONSOLE_GRID_BLACK_POOP, u8"Black Poop")
I(CONSOLE_GRID_WHITE_POOP, u8"White Poop")
I(CONSOLE_GRID_GIANT_POOP, u8"Giant Poop")
I(CONSOLE_GRID_POOP, u8"Poop")
I(CONSOLE_GRID_CHARMING_POOP, u8"Charming Poop")
I(CONSOLE_GRID_BLOCK, u8"Block")
I(CONSOLE_GRID_PILLAR, u8"Pillar")
I(CONSOLE_GRID_SPIKES, u8"Spikes")
I(CONSOLE_GRID_SANGUINE_BOND_SPIKES, u8"Sanguine Bond Spikes")
I(CONSOLE_GRID_RETRACTABLE_SPIKES, u8"Retractable Spikes")
I(CONSOLE_GRID_RETRACTABLE_SPIKES_DOWN_1_5, u8"Retractable Spikes (down 1/5)")
I(CONSOLE_GRID_RETRACTABLE_SPIKES_DOWN_2_5, u8"Retractable Spikes (down 2/5)")
I(CONSOLE_GRID_RETRACTABLE_SPIKES_DOWN_3_5, u8"Retractable Spikes (down 3/5)")
I(CONSOLE_GRID_RETRACTABLE_SPIKES_DOWN_4_5, u8"Retractable Spikes (down 4/5)")
I(CONSOLE_GRID_RETRACTABLE_SPIKES_DOWN_5_5, u8"Retractable Spikes (down 5/5)")
I(CONSOLE_GRID_RETRACTABLE_SPIKES_UP_1_5, u8"Retractable Spikes (up 1/5)")
I(CONSOLE_GRID_RETRACTABLE_SPIKES_UP_2_5, u8"Retractable Spikes (up 2/5)")
I(CONSOLE_GRID_RETRACTABLE_SPIKES_UP_3_5, u8"Retractable Spikes (up 3/5)")
I(CONSOLE_GRID_RETRACTABLE_SPIKES_UP_4_5, u8"Retractable Spikes (up 4/5)")
I(CONSOLE_GRID_RETRACTABLE_SPIKES_UP_5_5, u8"Retractable Spikes (up 5/5)")
I(CONSOLE_GRID_COBWEB, u8"Cobweb")
I(CONSOLE_GRID_INVISIBLE_BLOCK, u8"Invisible Block")
I(CONSOLE_GRID_PIT, u8"Pit")
I(CONSOLE_GRID_FISSURE_SPAWNER, u8"Fissure Spawner")
I(CONSOLE_GRID_EVENT_RAIL, u8"Event Rail")
I(CONSOLE_GRID_EVENT_PIT, u8"Event Pit")
I(CONSOLE_GRID_KEY_BLOCK, u8"Key Block")
I(CONSOLE_GRID_PRESSURE_PLATE, u8"Pressure Plate")
I(CONSOLE_GRID_REWARD_PLATE, u8"Reward Plate")
I(CONSOLE_GRID_GREED_PLATE, u8"Greed Plate")
I(CONSOLE_GRID_RAIL_PLATE, u8"Rail Plate")
I(CONSOLE_GRID_KILL_PLATE, u8"Kill Plate")
I(CONSOLE_GRID_EVENT_PLATE_GROUP_0, u8"Event Plate (group 0)")
I(CONSOLE_GRID_EVENT_PLATE_GROUP_1, u8"Event Plate (group 1)")
I(CONSOLE_GRID_EVENT_PLATE_GROUP_2, u8"Event Plate (group 2)")
I(CONSOLE_GRID_EVENT_PLATE_GROUP_3, u8"Event Plate (group 3)")
I(CONSOLE_GRID_DEVIL_STATUE, u8"Devil Statue")
I(CONSOLE_GRID_ANGEL_STATUE, u8"Angel Statue")
I(CONSOLE_GRID_RAIL_HORIZONTAL, u8"Rail (horizontal)")
I(CONSOLE_GRID_RAIL_VERTICAL, u8"Rail (vertical)")
I(CONSOLE_GRID_RAIL_DOWN_TO_RIGHT, u8"Rail (down-to-right)")
I(CONSOLE_GRID_RAIL_DOWN_TO_LEFT, u8"Rail (down-to-left)")
I(CONSOLE_GRID_RAIL_UP_TO_RIGHT, u8"Rail (up-to-right)")
I(CONSOLE_GRID_RAIL_UP_TO_LEFT, u8"Rail (up-to-left)")
I(CONSOLE_GRID_RAIL_CROSSROAD, u8"Rail (crossroad)")
I(CONSOLE_GRID_RAIL_END_LEFT, u8"Rail (end-left)")
I(CONSOLE_GRID_RAIL_END_RIGHT, u8"Rail (end-right)")
I(CONSOLE_GRID_RAIL_END_UP, u8"Rail (end-up)")
I(CONSOLE_GRID_RAIL_END_DOWN, u8"Rail (end-down)")
I(CONSOLE_GRID_RAIL_CART_LEFT, u8"Rail (cart-left)")
I(CONSOLE_GRID_RAIL_CART_UP, u8"Rail (cart-up)")
I(CONSOLE_GRID_RAIL_CART_RIGHT, u8"Rail (cart-right)")
I(CONSOLE_GRID_RAIL_CART_DOWN, u8"Rail (cart-down)")
I(CONSOLE_GRID_MINESHAFT_RAIL_HORIZONTAL_1, u8"Mineshaft Rail (horizontal 1)")
I(CONSOLE_GRID_MINESHAFT_RAIL_VERTICAL_1, u8"Mineshaft Rail (vertical 1)")
I(CONSOLE_GRID_MINESHAFT_RAIL_DOWN_TO_RIGHT_1, u8"Mineshaft Rail (down-to-right 1)")
I(CONSOLE_GRID_MINESHAFT_RAIL_DOWN_TO_LEFT_1, u8"Mineshaft Rail (down-to-left 1)")
I(CONSOLE_GRID_MINESHAFT_RAIL_UP_TO_RIGHT_1, u8"Mineshaft Rail (up-to-right 1)")
I(CONSOLE_GRID_MINESHAFT_RAIL_UP_TO_LEFT_1, u8"Mineshaft Rail (up-to-left 1)")
I(CONSOLE_GRID_MINESHAFT_RAIL_HORIZONTAL_2, u8"Mineshaft Rail (horizontal 2)")
I(CONSOLE_GRID_MINESHAFT_RAIL_VERTICAL_2, u8"Mineshaft Rail (vertical 2)")
I(CONSOLE_GRID_MINESHAFT_RAIL_DOWN_TO_RIGHT_2, u8"Mineshaft Rail (down-to-right 2)")
I(CONSOLE_GRID_MINESHAFT_RAIL_DOWN_TO_LEFT_2, u8"Mineshaft Rail (down-to-left 2)")
I(CONSOLE_GRID_MINESHAFT_RAIL_UP_TO_RIGHT_2, u8"Mineshaft Rail (up-to-right 2)")
I(CONSOLE_GRID_MINESHAFT_RAIL_UP_TO_LEFT_2, u8"Mineshaft Rail (up-to-left 2)")
I(CONSOLE_GRID_MINESHAFT_RAIL_HORIZONTAL_3, u8"Mineshaft Rail (horizontal 3)")
I(CONSOLE_GRID_MINESHAFT_RAIL_VERTICAL_3, u8"Mineshaft Rail (vertical 3)")
I(CONSOLE_GRID_RAIL_PIT_HORIZONTAL, u8"Rail Pit (horizontal)")
I(CONSOLE_GRID_RAIL_PIT_VERTICAL, u8"Rail Pit (vertical)")
I(CONSOLE_GRID_RAIL_PIT_DOWN_TO_RIGHT, u8"Rail Pit (down-to-right)")
I(CONSOLE_GRID_RAIL_PIT_DOWN_TO_LEFT, u8"Rail Pit (down-to-left)")
I(CONSOLE_GRID_RAIL_PIT_UP_TO_RIGHT, u8"Rail Pit (up-to-right)")
I(CONSOLE_GRID_RAIL_PIT_UP_TO_LEFT, u8"Rail Pit (up-to-left)")
I(CONSOLE_GRID_RAIL_PIT_CROSSROAD, u8"Rail Pit (crossroad)")
I(CONSOLE_GRID_RAIL_PIT_CART_LEFT, u8"Rail Pit (cart-left)")
I(CONSOLE_GRID_RAIL_PIT_CART_UP, u8"Rail Pit (cart-up)")
I(CONSOLE_GRID_RAIL_PIT_CART_RIGHT, u8"Rail Pit (cart-right)")
I(CONSOLE_GRID_RAIL_PIT_CART_DOWN, u8"Rail Pit (cart-down)")
I(CONSOLE_GRID_TELEPORTER_SQUARE, u8"Teleporter (square)")
I(CONSOLE_GRID_TELEPORTER_MOON, u8"Teleporter (moon)")
I(CONSOLE_GRID_TELEPORTER_RHOMBUS, u8"Teleporter (rhombus)")
I(CONSOLE_GRID_TELEPORTER_M, u8"Teleporter (M)")
I(CONSOLE_GRID_TELEPORTER_PENTAGRAM, u8"Teleporter (pentagram)")
I(CONSOLE_GRID_TELEPORTER_CROSS, u8"Teleporter (cross)")
I(CONSOLE_GRID_TELEPORTER_TRIANGLE, u8"Teleporter (triangle)")
I(CONSOLE_GRID_TRAP_DOOR, u8"Trap Door")
I(CONSOLE_GRID_VOID_PORTAL, u8"Void Portal")
I(CONSOLE_GRID_CRAWLSPACE, u8"Crawlspace")
I(CONSOLE_GRID_CRAWLSPACE_GIDEON_DUNGEON, u8"Crawlspace (Gideon dungeon)")
I(CONSOLE_GRID_CRAWLSPACE_SECRET_SHOP, u8"Crawlspace (secret shop)")
I(CONSOLE_GRID_CRAWLSPACE_STARTING_ROOM, u8"Crawlspace (starting room)")
I(CONSOLE_GRID_GRAVITY, u8"Gravity")

//=========== Game Options =============

I(OPT_RESET_BTN_HINT, u8"Reset to default value")

I(OPT_OPTIONS, u8"Options")
I(OPT_SFX_VOLUME, u8"SFX Volume")
I(OPT_MUSIC_VOLUME, u8"Music Volume")
I(OPT_MAP_OPACITY, u8"Map Opacity")
I(OPT_FILTER, u8"Filter")
I(OPT_FILTER_MARK, u8"Applies a shader that makes the game look no longer pixelated. Can cause issues with text rendering on screen!")
I(OPT_POP_UPS, u8"Pop-Ups")
I(OPT_ANNOUNCER_VOICE_MODE, u8"Announcer Voice Mode")
I(OPT_JACOB_ESAU_CONTROLS_MODE, u8"Jacob & Esau Controls")
I(OPT_ASCENT_VOICEOVER, u8"Ascent Voiceover")

I(OPT_HUD_HUDS, u8"HUDs")
I(OPT_HUD_HUD_OFFSET, u8"HUD Offset")
I(OPT_HUD_FOUND_HUD, u8"Found HUD")
I(OPT_HUD_FOUND_HUD_MARKER, u8"Displays the stats of the player on the left side of the screen.")
I(OPT_HUD_CHARGE_BARS, u8"Chargebars")
I(OPT_HUD_BOSS_HEALTH_BAR_ON_BOTTOM, u8"Boss Healthbar on bottom")
I(OPT_HUD_EXTRA_HUD, u8"Extra Hud")
I(OPT_HUD_EXTRA_HUD_MARKER, u8"Displays collected items of the player on the right side of the screen.")

I(OPT_HUD_IMGUI_UI_OPTION, u8"REPENTOGON ImGui UI Options")
I(OPT_HUD_IMGUI_ENABLE_MULTIVIEW, u8"Enable Multi Viewport")
I(OPT_HUD_IMGUI_ENABLE_MULTIVIEW_MARK, u8"Enable this will allow console/mods window move outside game window.")
I(OPT_HUD_IMGUI_ENABLE_DOCKING, u8"Enable Docking")
I(OPT_HUD_FONT_SIZE, u8"Font Size")
I(OPT_HUD_FONT_SELECT, u8"Font Select")
I(OPT_HUD_FONT_RENDER_STYLE, u8"Font Render Style")
I(OPT_HUD_FONT_RENDER_STYLE_PIXELATED, u8"Pixelated")
I(OPT_HUD_FONT_RENDER_STYLE_SMOOTH, u8"Smooth")

I(OPT_CONSOLE, u8"Console")
I(OPT_CONSOLE_ENABLE_DEBUG_CONSOLE, u8"Enable Debug Console")
I(OPT_CONSOLE_FADED_CONSOLE_DISPLAY, "Faded Console Display")
I(OPT_CONSOLE_SAVE_COMMAND_HISTORY, u8"Save Command History")
I(OPT_CONSOLE_CONSOLE_FONT, u8"Console Font")
I(OPT_CONSOLE_ENABLE_UNICODE_FONT, u8"Enable unicode font")
I(OPT_CONSOLE_ENABLE_UNICODE_FONT_MARK, u8"For improved non-latin language support. Will somewhat increase memory usage.")
I(OPT_CONSOLE_UNIFONT_RENDER_MODE, u8"Unifont Render Mode")
I(OPT_CONSOLE_UNIFONT_RENDER_MODE_MARK, u8"Change font size to make the font display more perfect. Restart needed.")

I(OPT_VIS, u8"Visuals")
I(OPT_VIS_GAMMA, u8"Gamma")
I(OPT_VIS_EXPOSURE, u8"Exposure")
I(OPT_VIS_BRIGHTNESS, u8"Brightness")
I(OPT_VIS_CONTRAST, u8"Contrast")
I(OPT_VIS_MAX_SCALE, u8"Max Scale")
I(OPT_VIS_MAX_RENDER_SCALE, u8"Max Render Scale")
I(OPT_VIS_ACTIVE_CAMERA, u8"Active Camera")
I(OPT_VIS_VSYNC, u8"VSync")
I(OPT_VIS_BORDERLESS_FULLSCREEN, u8"Borderless Fullscreen")
I(OPT_VIS_EFFECTS, u8"Effects")
I(OPT_VIS_EFFECTS_MARK, u8"These settings represent the values that are read by the game from the config.ini file, they are not saved anywhere and are not supposed to be changed by the player!")
I(OPT_VIS_ANIM_INTERP, u8"Interpolated Frames")
I(OPT_VIS_ANIM_INTERP_MARK, u8"This option controls whether the \"intermediate\" frames are enabled. (The game's logic runs at 30 ticks per second as opposed to the 60FPS target framerate, interpolation is what allows it to appear \"smooth\".)")
I(OPT_VIS_COLOR_CORRECTION, u8"Color Correction")
I(OPT_VIS_COLOR_MODIFIER, u8"Color Modifier")
I(OPT_VIS_LIGHTING, u8"Lighting")
I(OPT_VIS_SHOCKWAVES, u8"Shockwaves")
I(OPT_VIS_CAUSTICS, u8"Caustics")
I(OPT_VIS_PIXELATION, u8"Pixelation")
I(OPT_VIS_PIXELATION_MARK, u8"e.g. Retro vision pill")
I(OPT_VIS_BLOOM, u8"Bloom")
I(OPT_VIS_ENABLE_WATER_SURFACE_RENDERING, u8"Enable Water Surface rendering")
I(OPT_VIS_ENABLE_WATER_SURFACE_RENDERING_MARK, u8"Needs to be set when changing Water Surface setting")
I(OPT_VIS_WATER_SURFACE, u8"Water Surface")

I(OPT_ACC, u8"Accessibility")
I(OPT_ACC_AIM_LOCK, u8"Aim Lock")
I(OPT_ACC_RUMBLE, u8"Rumble")
I(OPT_ACC_MOUSE_CONTROL, u8"Mouse Control")
I(OPT_ACC_BULLET_VISIBILITY, u8"Bullet Visibility")
I(OPT_ACC_TOUCH_MODE, u8"Touch Mode")

I(OPT_MISC, u8"Misc")
I(OPT_MISC_ENABLE_MODS, u8"Enable Mods")
I(OPT_MISC_ENABLE_CTRL_HOTPLUG, "Enable Control Hotplug")
I(OPT_MISC_USE_STEAM_CLOUD, u8"Use Steam Cloud")
I(OPT_MISC_PAUSE_ON_FOCUS_LOST, u8"Pause on focus lost")

I(OPT_REPENTOGON, u8"REPENTOGON")
I(OPT_REPENTOGON_SYNC_OPTIONS, u8"Sync Vanilla Game Options")
I(OPT_REPENTOGON_SYNC_OPTIONS_MARK, u8"Use the same values for game options shared by Vanilla and REPENTOGON. Disable this to allow options to be set differently for REPENTOGON.")
I(OPT_REPENTOGON_SYNC_MODS_ENABLED, u8"Sync 'Mods Enabled' Option")
I(OPT_REPENTOGON_SYNC_MODS_ENABLED_MARK, u8"Disable this to allow mods to be disabled in Vanilla but enabled in REPENTOGON, while still syncing all other options.")
I(OPT_REPENTOGON_BETTER_VOID_GEN, u8"Better Void Generation")
I(OPT_REPENTOGON_BETTER_VOID_GEN_MARK, u8"The Void now pulls rooms from all unlocked floors, including alt path.")
I(OPT_REPENTOGON_HUSH_LASER_FIX, u8"Hush Laser Speed Fix")
I(OPT_REPENTOGON_HUSH_LASER_FIX_MARK, u8"Fixes a vanilla bug with Hush that causes lasers to move faster than intended.")
I(OPT_REPENTOGON_STAT_HUD_PLANETARIUM, u8"Planetarium Chance in Stat HUD")
I(OPT_REPENTOGON_STAT_HUD_PLANETARIUM_MARK, u8"Adds Planetarium chance generation on the stat HUD. Doesn't have any effect if Planetariums aren't unlocked.")
I(OPT_REPENTOGON_SKIP_INTRO, u8"Skip Intro Cutscene")
I(OPT_REPENTOGON_SKIP_INTRO_MARK, u8"Prevents the intro cutscene from playing altogether, no more \"Isaac and his mother\".")
I(OPT_REPENTOGON_INTERPOLV2, u8"60FPS Interpolation")
I(OPT_REPENTOGON_INTERPOLV2_MARK, u8"Interpolates animation frames during render, resulting in utterly, egregiously smooth animations. I am sorry for unleashing this to the world.")
I(OPT_REPENTOGON_FAST_LASERS, u8"Fast Lasers (less accuracy)")
I(OPT_REPENTOGON_FAST_LASERS_MARK, u8"Improves the game's performance by sacrificing laser precision, may slightly alter the hit area (this option reduces the number of lasers' sampling points).")
I(OPT_REPENTOGON_QUICKER_ROOM_CLEAR, u8"Quicker Room Clear")
I(OPT_REPENTOGON_QUICKER_ROOM_CLEAR_MARK, u8"Rooms will open their doors and spawn rewards quicker. Bosses still require their death animation to play out.")
I(OPT_REPENTOGON_PREVENT_MOD_UPDATES, u8"Prevent mod updates")
I(OPT_REPENTOGON_PREVENT_MOD_UPDATES_MARK, u8"The game will skip syncing workshop mods. Useful for preventing changes to the mod folder during mod development.")
I(OPT_REPENTOGON_MARSDOUBLETAP, u8"Mars Double Tap Window")
I(OPT_REPENTOGON_MARSDOUBLETAP_MARK, u8"Sets the window of time to double-tap a movement input to dash with Mars.")
I(OPT_REPENTOGON_CONSOLE_AUTOFILL_LIMIT, u8"Command Autofill Limit")
I(OPT_REPENTOGON_CONSOLE_AUTOFILL_LIMIT_MARK, u8"Sets the limit of how many items are displayed in the Debug Console when typing a command. Increasing this to a large number can cause performance to degrade while typing in the console.")

I(OPT_REPENTOGON_FILE_MAP, u8"Enable modded file map generation")
I(OPT_REPENTOGON_FILE_MAP_MARK, u8"Preemptively checks all modded files for faster game start and less stutters. Disable and report to us if you have issues with modded assets loading.")

I(OPT_REPENTOGON_ECO_MODE, u8"Throttle the game while minimized")
I(OPT_REPENTOGON_ECO_MODE_MARK, u8"This will stop the game from rendering and will apply a power usage optimization to the game while it's minimized. May affect mods that rely on render happening on every frame.")

I(OPT_REPENTOGON_DEBUG_FIND_IN_RADIUS, u8"Extra debug render for FindInRadius")
I(OPT_REPENTOGON_DEBUG_FIND_IN_RADIUS_MARK, u8"While the DebugFlag.HITSPHERES flag is enabled, debug spheres will be rendered for FindInRadius/QueryRadius calls.")

I(OPT_REPENTOGON_DISABLE_EXIT_PROMPT, u8"Disable exit prompt")
I(OPT_REPENTOGON_DISABLE_EXIT_PROMPT_MARK, u8"Disables the exit prompt when you try to quit the game, restoring original behavior.")

I(OPT_REPENTOGON_BLOCK_UNKNOWN_DEVICES, u8"Block \"Unknown Device\" Controllers (Requires Reconnect/Restart)")
I(OPT_REPENTOGON_BLOCK_UNKNOWN_DEVICES_MARK, u8"Prevents controllers from being used by the game if they cannot be properly identified. Can help prevent issues where a controller or other device creates one or more ghost \"Unknown Devices\" that cause controls to get messed up.")
I(OPT_REPENTOGON_GREED_WAVE_TIMER_PARITY, u8"Greed Mode Wave Timer Parity")
I(OPT_REPENTOGON_GREED_WAVE_TIMER_PARITY_MARK, u8"While enemy spawn indicators are enabled, the Greed Mode wave timer pauses until the indicators have spawned their enemies, so waves last as long as they did in Repentance.")

I(OPT_VANILLA_FEATURES, u8"Vanilla Features")
I(OPT_VANILLA_FEATURES_INFO, u8"Gameplay changes made in Repentance+. Untick a change to restore its Repentance behavior.")
I(OPT_VANILLA_FEATURES_VERSION, u8"Added in v%s")
I(OPT_VANILLA_FEATURES_ENABLE_ALL, u8"Enable all")
I(OPT_VANILLA_FEATURES_DISABLE_ALL, u8"Disable all")

#ifndef VF
#define VF(NAME, VERSION, TRANSLATE, MARK) I(VF_##NAME, TRANSLATE) I(VF_##NAME##_MARK, MARK)
#define VF_DEFAULT_DEFINED
#endif

VF(AbyssRework, "1.9.7.4", u8"Abyss locusts use the Repentance+ rework", u8"Most items give their Abyss locusts a unique effect and look, and locusts are sized by the item's quality. In Repentance, only a handful of items gave their locusts an effect or a different look, and every locust was the same size.")
VF(MegaBeanRework, "1.9.7.4", u8"Mega Bean uses the Repentance+ rework", u8"Mega Bean's fart sweeps the entire room, and it needs 6 charges. In Repentance, it petrified every enemy in the room and sent a wave of rocks in the direction you were facing, and it needed 3 charges.")
VF(LilPortalRework, "1.9.7.4", u8"Lil Portal uses the Repentance+ rework", u8"Lil Portal launches with a double tap and needs more pickups on later floors. Once the room is clear, it opens one portal per floor to a special variant of Isaac's bedroom. In Repentance, it launched whenever you fired, always needed 4 pickups, and every time it filled up it opened a portal to a random unvisited room.")
VF(TammysHeadQuickUse, "1.9.7.4", u8"Tammy's Head has a shorter use animation", u8"Tammy's Head is no longer held over Isaac's head, so he can fire normal tears again immediately. In Repentance, Isaac held Tammy's Head above his head for a little bit before he could shoot again.")
VF(LemonMishapPuddle, "1.9.7.4", u8"Lemon Mishap's puddle is bigger and lasts until you leave the room", u8"Lemon Mishap's puddle is slightly bigger and stays at full size until Isaac leaves the room. In Repentance, it was smaller and dried up after about 10 seconds.")
VF(MilkRework, "1.9.7.4", u8"Milk! uses the Repentance+ rework", u8"Milk! follows closely behind Isaac and blocks enemy shots. After 10 hits it breaks, giving a tears up for the rest of the floor. In Repentance, it spilled the first time Isaac took damage, giving a Tears up for the rest of the room, and was refilled in the next room.")
VF(TaintedLazarusFlipCharge, "1.9.7.4", u8"Flip has a 4 room charge for Tainted Lazarus", u8"Flip needs 4 rooms to recharge when held by Tainted Lazarus. Other characters still need 6. In Repentance, it always needed 6 rooms.")
VF(PortableSlotSlotMachineReward, "1.9.7.4", u8"Portable Slot is a Slot Machine reward instead of a Shop item", u8"Portable Slot no longer appears in the Shop. Instead, Slot Machines can pay it out, and they pay out A Dollar more often. In Repentance, Portable Slot was found in the Shop, and Slot Machines never paid it out.")
VF(VoidCharge, "1.9.7.4", u8"Void has a 4 room charge", u8"Void needs 4 rooms to recharge. In Repentance, it needed 6.")
VF(EpiphoraSmoothTears, "1.9.7.4", u8"Epiphora's Tears up builds up smoothly", u8"Epiphora's Tears up keeps growing while Isaac fires in the same direction, reaching its maximum after 6 seconds. In Repentance, it went up in 3 steps, one every 3 seconds, and took 9 seconds to reach the same maximum.")
VF(GodsFleshRework, "1.9.7.4", u8"God's Flesh uses the Repentance+ rework", u8"God's Flesh shrinks enemies twice as often, and shrunken enemies flash white shortly before growing back. Enemies killed while shrunken don't explode, fire shots or summon other enemies, and enemies summoned by a shrunken enemy appear already shrunken. In Repentance, the chance was half as high, shrunken enemies gave no warning before growing back, and they kept all their death effects.")
VF(HushyRadialShots, "1.9.7.4", u8"Hushy fires shots while held in place", u8"While held in place, Hushy fires a ring of 8 shots every second. In Repentance, it never fired shots.")
VF(ItHurtsBloodCreep, "1.9.7.4", u8"It Hurts makes tears leave blood creep", u8"For the rest of the room after It Hurts triggers, Isaac fires blood tears that leave small pools of red creep where they land. In Repentance, his tears were unchanged.")
VF(EvilCharmHazardImmunity, "1.9.7.4", u8"Evil Charm protects against fires, cobwebs, mushrooms and creep", u8"Evil Charm also protects Isaac from fireplaces, enemy fires and fire shots, from slowdown from cobwebs and from the poison of destroyed mushrooms. He can also stand in enemy creep for 1 second before it hurts him. In Repentance, it protected against none of these.")
VF(LingerBeanCloudRework, "1.9.7.4", u8"Linger Bean's cloud uses the Repentance+ rework", u8"Linger Bean's cloud appears after 4 seconds of continuous fire. It starts small and potent, and will grow and deal reduced damage over the course of 10 seconds. In Repentance, it appeared after 7.5 seconds, lasted 15 seconds, and kept the same size and Isaac's damage the whole time.")
VF(JupiterHeal, "1.9.7.4", u8"Jupiter heals 2 red hearts", u8"Picking up Jupiter heals 2 red hearts. In Repentance, it healed half a heart.")
VF(ButterBeanRecharge, "1.9.7.4", u8"Butter Bean recharges in 2 seconds", u8"Butter Bean recharges in 2 seconds. In Repentance, it took 3 seconds.")
VF(TheBeanRecharge, "1.9.7.4", u8"The Bean recharges in 4 seconds", u8"The Bean recharges in 4 seconds. In Repentance, it needed 1 room to recharge.")
VF(KidneyBeanRecharge, "1.9.7.4", u8"Kidney Bean recharges in 4 seconds", u8"Kidney Bean recharges in 4 seconds. In Repentance, it needed 1 room to recharge.")
VF(DeadBirdRoomPersistence, "1.9.7.4", u8"Dead Bird stays active between rooms at low HP", u8"Dead Bird stays active between rooms while Isaac is down to half a heart of any type (1 heart for Eve). In Repentance, it always went away when Isaac left the room.")
VF(DataminerGlitchedReroll, "1.9.7.4", u8"Dataminer rerolls items into glitched items", u8"Using Dataminer also rerolls every item pedestal in the room (except quest items) into a glitched item. In Repentance, it only scrambled Isaac's stats.")
VF(MarkPactEvilItems, "1.9.7.4", u8"The Mark and The Pact are evil items", u8"The Mark and The Pact count as evil items for Black Feather's damage bonus. In Repentance, they did not count.")
VF(ItemQualityChanges, "1.9.7.4", u8"Repentance+ item quality changes", u8"154 items have a different quality or Bag of Crafting quality. Quality affects Sacred Orb and Tainted Lost's item pool, among other things. In Repentance, these items had their original values.")
VF(ItemTagChanges, "1.9.7.4", u8"Repentance+ item tag changes", u8"49 items and 7 trinkets have different tags. Tags decide what an item counts for, such as transformations, Tainted Lost's item pool, Lost's Birthright, Monster Manual, Lemegeton, Greed Mode and challenges. In Repentance, these items had their original tags.")
VF(DeliriousBossRework, "1.9.7.4", u8"Delirious uses the Repentance+ rework", u8"Delirious bosses follow you between rooms, and summoning a new one replaces the previous one. They come from a slightly different boss pool, have fixed health, take 1 damage per hit (5 from explosions), ignore spikes, fires and red poop, and slowly wither to 1 health. In Repentance, they stayed in the room they were summoned in, any number of them could be active, and they had their normal health and damage.")
VF(MotherVoidPortal, "1.9.7.7", u8"Mother always spawns a Void portal", u8"Mother always spawns a Void portal, provided she has been defeated at least once. In Repentance, no Void portal appeared after Mother.")
VF(CardReadingShopPortal, "1.9.7.9", u8"Card Reading can open a portal to the Shop", u8"Card Reading's portals can also lead to the floor's Shop. In Repentance, they only led to the Treasure Room, the Boss Room or the Secret Room.")
VF(RestockMachineSingleRestock, "1.9.7.9", u8"Blown-up Shop Restock Machines restock the shop only once", u8"Blowing up a Shop Restock Machine restocks the shop once. In Repentance, it had a 2 in 3 chance to restock the shop a second time a few frames later.")
VF(EdensBlessingItemCap, "1.9.7.9", u8"Eden's Blessing's items only stack twice", u8"Only two Eden's Blessings grant items for the next run. In Repentance, it could stack up to 10 times.")
VF(BerkanoAbyssLocusts, "1.9.7.9", u8"Berkano gives Abyss locusts", u8"Berkano gives 3 Abyss locusts for the rest of the room. In Repentance, it summoned 3 blue flies and 3 blue spiders.")
VF(CodWormHiding, "1.9.7.11", u8"Cod Worms don't stay hidden for long periods", u8"Cod Worms surface as soon as their hide timer ends. In Repentance, they had a 1 in 20 chance every frame to surface after the timer ended.")
VF(KinetiOnScreen, "1.9.7.11", u8"Kineti only grab rocks while on screen", u8"Kineti only use their rock-grabbing attack while they are on screen. In Repentance, they could grab and throw rocks from off screen.")
VF(BloodCultistOnScreen, "1.9.7.11", u8"Blood Cultists only fire their blood attack while on screen", u8"Blood Cultists only use their blood attack while they are on screen. In Repentance, they could fire it from off screen.")
VF(MegaFattyRedPukeHeight, "1.9.7.11", u8"Red champion Mega Fatty's puke attack flies lower", u8"Red champion Mega Fatty's puke shots are fired lower so they don't always fly over Isaac's head. In Repentance, they were fired higher and arced upwards.")
VF(SirenCharmHeartIncubus, "1.9.7.11", u8"The Siren can't charm Isaac's Heart or Lilith's Incubus", u8"The Siren no longer charms Isaac's Heart, or Incubus while it belongs to Lilith. In Repentance, she could charm both.")
VF(AmnesiaHorsePillUnidentify, "1.9.7.11", u8"Amnesia horse pill unidentifies pills", u8"The Amnesia horse pill also unidentifies all previously identified pills. In Repentance, it only applied Curse of the Lost.")
VF(SharpPlugBleedingHearts, "1.9.7.11", u8"Sharp Plug gives half charge for Tainted Magdalene's bleeding hearts", u8"When Tainted Magdalene uses Sharp Plug, soul hearts and bleeding red hearts only give half the charge of a regular heart container. In Repentance, they gave full charge.")
VF(WheelOfFortuneCraneGame, "1.9.7.11", u8"Wheel of Fortune can spawn a Crane Game", u8"Wheel of Fortune has a 1% chance to spawn a Crane Game (once unlocked), and a slightly lower chance to spawn a Fortune Telling Machine. In Repentance, it spawned a Fortune Telling Machine 1/3 of the time and a Slot Machine otherwise.")
VF(PunchingBagBlockShots, "1.9.7.11", u8"Punching Bag blocks shots", u8"Punching Bag blocks enemy shots. In Repentance, shots passed through it.")
VF(TaintedLostPoolNoHourglassShadows, "1.9.7.11", u8"Glowing Hourglass and Book of Shadows are removed from Tainted Lost's pool", u8"Tainted Lost can't find Glowing Hourglass or Book of Shadows. In Repentance, both could appear for Tainted Lost.")
VF(MeatCleaverAngelKeyPiece, "1.9.7.11", u8"Meat Cleaver on an Angel awards only one Key Piece", u8"Splitting Uriel or Gabriel with Meat Cleaver only awards a Key Piece once, and angels don't award a Key Piece that is already lying in the room. In Repentance, each half dropped its own Key Piece.")
VF(MarsDashRework, "1.9.7.11", u8"Mars' dash ends in a ring of fire", u8"Mars' dash stops when it hits an enemy, a wall or Mega Satan's barrier. The impact creates a ring of fire that burns enemies, pushes nearby enemies away, reflects shots, and every dash ends with a second of invincibility. In Repentance, the dash passed through enemies, only bounced off walls, and gave no invincibility once it ended.")
VF(JarOfWispsRework, "1.9.7.11", u8"Jar of Wisps gives two wisps on its first use and mostly special wisps", u8"Jar of Wisps' first use grants two wisps, and each wisp has a 67% chance to be a special wisp. In Repentance, the first use granted one wisp, and a special wisp was much more rare.")
VF(GlitchedCrownPauseCycle, "1.9.7.11", u8"Pausing doesn't stop Glitched Crown's item cycle", u8"While the game is paused, Glitched Crown items keep cycling, faster than normal. In Repentance, pausing froze the cycle.")
VF(StarOfBethlehemHallowedGroundBoost, "1.9.7.11", u8"Star of Bethlehem nerf", u8"Star of Bethlehem's aura gives the same boost as Hallowed Ground's aura. In Repentance, it also multiplied damage by 1.5.")
VF(BeanWispsExpire, "1.9.7.11", u8"The Bean and Kidney Bean wisps expire when changing rooms", u8"Wisps spawned by The Bean and Kidney Bean disappear when you leave the room. In Repentance, they stayed until destroyed.")
VF(EnemySpawnIndicators, "1.9.7.11", u8"Enemy spawn indicators", u8"Enemies in Boss Rush, Challenge Rooms, Great Gideon's waves and Greed Mode appear after a spawn indicator marks their position. In Repentance, they appeared instantly.")
VF(GoldenKeyBombBeggarPayment, "1.9.7.11", u8"Golden Keys and Golden Bombs pay the Key Master and Bomb Bum", u8"A Golden Key can be given to the Key Master and a Golden Bomb to the Bomb Bum, using it up for a guaranteed item. In Repentance, they only took regular keys and bombs.")
VF(BossThematicDrops, "1.9.7.11", u8"Bosses can drop a thematic item", u8"Most bosses have a 1% chance to drop a themed item or trinket. A themed item is offered as a choice next to the boss item, while a themed trinket can be taken along with it. In Repentance, bosses only dropped their normal item.")
VF(LudovicoShotSpeed, "1.9.7.11", u8"The Ludovico Technique grants +0.2 shot speed", u8"The Ludovico Technique increases shot speed by 0.2. In Repentance, it didn't change shot speed.")
VF(GreedShopD20Rarity, "1.9.7.11", u8"The D20 is rarer in the Greed Mode shop", u8"The D20 is 10 times less likely to appear in the Greed Mode shop. In Repentance, it was as common as most other shop items.")
VF(ProtectedStartingItems, "1.9.7.11", u8"Starting items are protected from rerolls", u8"Rerolling all your items or using The Stars? never removes a character's starting passives. In Repentance, they could be rerolled or taken like any other item.")
VF(ClickerStartingItems, "1.9.7.11", u8"Clicker swaps characters' starting passives", u8"Changing characters with Clicker gives the new character's starting passive items, which are lost when changing again, and it only removes your most recent item half of the time. In Repentance, starting passives were normal items that you kept when changing characters, and Clicker always removed your most recent item.")
VF(NewSoundEffects, "1.9.7.11/12", u8"1.9.7.11 and 1.9.7.12 sound effects", u8"1.9.7.11 and 1.9.7.12 added various new sounds for different items, familiars and enemies.")

#ifdef VF_DEFAULT_DEFINED
#undef VF
#undef VF_DEFAULT_DEFINED
#endif

I(OPT_SAVE_MANAGEMENT, u8"Save Management")
I(OPT_SAVE_MANAGEMENT_DISABLED_REASON, u8"Some options/utilities are disabled since a save file is currently opened.")
I(OPT_SAVE_MANAGEMENT_ENABLE_SAVE_SYNCING, u8"Automatically sync progress between vanilla and REPENTOGON")
I(OPT_SAVE_MANAGEMENT_ENABLE_SAVE_SYNCING_MARK, u8"While enabled, all achievements/progress earned while playing on REPENTOGON will be reflected in vanilla as well, and vice versa.")
I(OPT_SAVE_MANAGEMENT_SYNC, u8"Sync REPENTOGON with Vanilla saves")
I(OPT_SAVE_MANAGEMENT_SYNC_MARK, u8"Performs a synchronization between your REPENTOGON saves and your vanilla Repentance+ saves so that they are up to date with each other.")
I(OPT_SAVE_MANAGEMENT_SYNC_PROMPT, u8"This will synchronize the achievements & progress of your REPENTOGON and vanilla Repentance+ save files.\n\nWould you like to continue?")
I(OPT_SAVE_MANAGEMENT_IMPORT_EXPORT, u8"Import/Export Achievements & Progress")
I(OPT_SAVE_MANAGEMENT_SAVE_SLOT, u8"Slot")
I(OPT_SAVE_MANAGEMENT_ALL_SLOTS, u8"ALL")
I(OPT_SAVE_MANAGEMENT_IMPORT_FROM_REPENTANCE, u8"Import from Repentance")
I(OPT_SAVE_MANAGEMENT_IMPORT_FROM_REPENTANCE_MARK, u8"Import any missing achievements/progress from Repentance to Repentance+.")
I(OPT_SAVE_MANAGEMENT_IMPORT_FROM_REPENTANCE_PROMPT, u8"This will import any missing achievements/progress you've earned in your base Repentance save file into your REPENTOGON/Repentance+ save file.\n\nWould you like to continue?")
I(OPT_SAVE_MANAGEMENT_EXPORT_TO_REPENTANCE, u8"Export to Repentance")
I(OPT_SAVE_MANAGEMENT_EXPORT_TO_REPENTANCE_MARK, u8"Unlocks any achievements you have earned on Repentance+ on your Repentance save file.")
I(OPT_SAVE_MANAGEMENT_EXPORT_TO_REPENTANCE_PROMPT, u8"This will export any new achievements/progress you've earned in your REPENTOGON/Repentance+ save file back to your base Repentance save file.\n\nWould you like to continue?")
I(OPT_SAVE_MANAGEMENT_SUCCESS, u8"Success!")
I(OPT_SAVE_MANAGEMENT_FAILED, u8"Failed. See 'repentogon.log' for details.")
I(OPT_SAVE_MANAGEMENT_SUCCESS_NOT_FOUND, u8"Success, but some files not found.")
I(OPT_SAVE_MANAGEMENT_NOT_FOUND, u8"Save file not found.")

I(OPT_EXTRA_HUD_MODES_OFF, u8"Off")
I(OPT_EXTRA_HUD_MODES_NORMAL, u8"Normal")
I(OPT_EXTRA_HUD_MODES_MINI, u8"Mini")

I(OPT_ANNOUNCER_MODES_RANDOM, u8"Random")
I(OPT_ANNOUNCER_MODES_OFF, u8"Off")
I(OPT_ANNOUNCER_MODES_ALWAYS_ON, u8"Always on")

I(OPT_POPUP_MODES_OFF, u8"Off")
I(OPT_POPUP_MODES_BIG, u8"BIG")
I(OPT_POPUP_MODES_SMALL, u8"Small")

I(OPT_CONSOLE_FOND_MODES_DEFAULT, u8"Default")
I(OPT_CONSOLE_FOND_MODES_SMALL, u8"Small")
I(OPT_CONSOLE_FOND_MODES_TINY, u8"Tiny")

I(OPT_OFF_ON_MODES_OFF, u8"Off")
I(OPT_OFF_ON_MODES_ON, u8"On")

I(OPT_JACOB_ESAU_CONTROLS_MODES_CLASSIC, u8"Classic")
I(OPT_JACOB_ESAU_CONTROLS_MODES_BETTER, u8"Better")

I(OPT_UNIFONT_RENDER_MODE_NORMAL, u8"Normal: 13px, only non-latin chars")
I(OPT_UNIFONT_RENDER_MODE_LARGE, u8"LargePerfect: 16px")
I(OPT_UNIFONT_RENDER_MODE_MEDIUM, u8"Medium: 14px")
I(OPT_UNIFONT_RENDER_MODE_TINY, u8"TinyPerfect: 16px and 0.5 scale")
I(OPT_UNIFONT_RENDER_MODE_TINY_LOW, u8"TinyLow: 8px")

//============== Help Menu ===============

// Egg Game
I(HELP_EGG_PRESENT, u8"A present!")
I(HELP_EGG_DELI_COOKIE, u8"A delicious cookie. You take a bite.")
I(HELP_EGG_GREAT_COOKIE, u8"The cookie tastes great!")
I(HELP_EGG_EATEN_COOKIE, u8"You have eaten the cookie.")

I(HELP_EGG_ANOTHER_GIFT, u8"There is another gift...")
I(HELP_EGG_WEIRED, u8"You took another present! It smells weird...")
I(HELP_EGG_PIECE_OF_SHIT, u8"An ordinary piece of shit...\nDoesn't taste very nutricious...")

I(HELP_EGG_TOILET, u8"You flushed the turd down the toilet!")
I(HELP_EGG_PRESENT_BEHIND_TOILET, u8"You look behind the toilet and find a fancy looking present.")
I(HELP_EGG_ANCIENT_EGG, u8"An ancient looking egg. Feels kinda warm...")
I(HELP_EGG_DRAGON_FROM_EGG, u8"A dragon hatched from the egg!")
I(HELP_EGG_HUNGRY_DRAGON, u8"Your dragon looks hungry and neglected.")
I(HELP_EGG_FEED_DRAGON, u8"You try to feed the dragon...")
I(HELP_EGG_LEMON, u8"You gave the dragon a lemon.\nIt looks at you confused...")
I(HELP_EGG_CARROT, u8"You feed the dragon a carrot.\nIt doesn't seem to like that...")
I(HELP_EGG_BACON, u8"You feed the dragon some bacon.\nIt eats it with delight!")
I(HELP_EGG_ATTENTION, u8"Your dragon wants attention!")
I(HELP_EGG_PET_AND_LOVE, u8"You pet the dragon a lot and give him lots of love.")
I(HELP_EGG_DRAGON_HAPPY, u8"Your dragon looks happy!")

I(HELP_EGG_RIDEABLE, u8"You begin to wonder if the dragon is rideable.")
I(HELP_EGG_TAKE_OFF, u8"You and your dragon take off to the sky!")
I(HELP_EGG_INSEPARABLE, u8"You feel as if you and your dragon companion are inseparable.")
I(HELP_EGG_REACH_THE_HEAVEN, u8"You keep ascending!\nYou have reached the heavens.")
I(HELP_EGG_GOD_SMITES_DRAGON, u8"Unfortunately, God cares not for your antics.\nHe smites your dragon on the spot, as you descend into the unknown depths below.")
I(HELP_EGG_YOU_SURVIVE, u8"You survive the fall, but your dragon dies on impact..")

I(HELP_EGG_REVENGE, u8"You will have your revenge.\nBut how?")
I(HELP_EGG_REBUILD, u8"We can rebuild him.")
I(HELP_EGG_STRONGER, u8"We can make him stronger.")
I(HELP_EGG_REBORN_AS_GUN, u8"Your dragon has been reborn as a gun!")

I(HELP_EGG_RIDEABLE_AGAIN, u8"You begin to wonder if your legally distinct gun dragon is rideable.")
I(HELP_EGG_TAKE_OFF_AGAIN, u8"You and your blatant reference take off to the sky!")
I(HELP_EGG_INSEPARABLE_AGAIN, u8"You feel as if you and your reference to the reference game are inseparable.")
I(HELP_EGG_ASCENDING_1, u8"You keep ascending!")
I(HELP_EGG_ASCENDING_2, u8"You keep ascending!")
I(HELP_EGG_ASCENDING_3, u8"You keep ascending!")
I(HELP_EGG_ASCENDING, u8"You keep ascending...")

I(HELP_EGG_SINS_CRAWLING, u8"You feel your sins crawling on your back.")
I(HELP_EGG_NO_HEAVEN, u8"Fool that you are, for there is no heaven.")
I(HELP_EGG_NO_DRAGON, u8"There is no dragon.")
I(HELP_EGG_NOTHING, u8"There is nothing.")

I(HELP_EGG_HOWDY, u8"Howdy! It's me, FLOWEY! FLOWEY the FLOWER!")
I(HELP_EGG_I_OWE_YOU, u8"I owe you a HUGE thanks! You really did a number on that old fool!\nWithout you, I NEVER could have gotten past him!")
I(HELP_EGG_WITH_YOUR_HELP, u8"But now, with YOUR help...")
I(HELP_EGG_HE_DEAD, u8"He's DEAD.")
I(HELP_EGG_GOT_HUMAN_SOUL, u8"And I'VE got the human SOULS!")
I(HELP_EGG_SOUL_INSIDE_ME_AGAIN, u8"Boy! I've been empty for so long...\nIt feels great to have a SOUL inside me again.")
I(HELP_EGG_FELL_WRIGGLING, u8"Mmmm, I can feel them wriggling...")
I(HELP_EGG_FEELING_LEFT_OUT, u8"Awww, you're feeling left out, aren't you?")
I(HELP_EGG_NEED_ONE_MORE_SOUL, u8"Well, that's just perfect. After all, I only have six souls.\nI still need one more...")
I(HELP_EGG_BEFORE_BECOME_GOD, u8"Before I become GOD.")
I(HELP_EGG_POWER, u8"And then, with my newfound powers...")
I(HELP_EGG_MONSTER, u8"Monsters...")
I(HELP_EGG_HUMAN, u8"Humans...")
I(HELP_EGG_EVERYONE, u8"Everyone...")
I(HELP_EGG_SHOW_MEANING, u8"I'll show them all the REAL meaning of this world!")
I(HELP_EGG_STILL_GUN, u8"There may be no dragon, but there still is a gun.\nYou pull out your gun and shoot Flowey, killing him instantly.")
I(HELP_EGG_POWER_OF_REPENTOGON, u8"The day is saved! That's the power of REPENTOGON.")

// Controls

I(HELP_CTRL_PS_DPAD, u8"D-PAD")
I(HELP_CTRL_PS_DPAD_DESC, u8"Move, Tweak values (when input active)")
I(HELP_CTRL_PS_TOUCH, u8"Touch Panel")
I(HELP_CTRL_PS_TOUCH_DESC, u8"Mouse")
I(HELP_CTRL_PS_LSTICK, u8"L Stick")
I(HELP_CTRL_PS_LSTICK_DESC, u8"Scroll")
I(HELP_CTRL_PS_SQUARE, u8"Square")
I(HELP_CTRL_PS_SQUARE_DESC, u8"Tap: Toggle Menu\nHold+L1/R1: Change Window focus\nHold+D-Pad: Resize Window\nHold+L-Stick: Move Window")
I(HELP_CTRL_PS_TRIANGLE, u8"Triangle")
I(HELP_CTRL_PS_TRIANGLE_DESC, u8"Edit Text / on-screen keyboard")
I(HELP_CTRL_PS_CIRCLE, u8"Circle")
I(HELP_CTRL_PS_CIRCLE_DESC, u8"Cancel / Close / Exit")
I(HELP_CTRL_PS_CROSS, u8"Cross")
I(HELP_CTRL_PS_CROSS_DESC, u8"Activate / Open / Toggle\nTweak value with D-Pad\n(+L1/R1 to tweak slower/faster)")

I(HELP_CTRL_XB_DPAD, u8"D-PAD")
I(HELP_CTRL_XB_DPAD_DESC, u8"Move, Tweak values (when input active)")
I(HELP_CTRL_XB_STICK, u8"L Stick")
I(HELP_CTRL_XB_STICK_DESC, u8"Scroll")
I(HELP_CTRL_XB_X, u8"X")
I(HELP_CTRL_XB_X_DESC, u8"Tap: Toggle Menu\nHold+L1/R1: Change Window focus\nHold+D-Pad: Resize Window\nHold+L-Stick: Move Window")
I(HELP_CTRL_XB_Y, u8"Y")
I(HELP_CTRL_XB_Y_DESC, u8"Edit Text / on-screen keyboard")
I(HELP_CTRL_XB_B, u8"B")
I(HELP_CTRL_XB_B_DESC, u8"Cancel / Close / Exit")
I(HELP_CTRL_XB_A, u8"A")
I(HELP_CTRL_XB_A_DESC, u8"Activate / Open / Toggle\nTweak value with D-Pad\n(+L1/R1 to tweak slower/faster)")

I(HELP_CTRL_SWITCH_DPAD, u8"D-PAD")
I(HELP_CTRL_SWITCH_DPAD_DESC, u8"Move, Tweak values (when input active)")
I(HELP_CTRL_SWITCH_LSTICK, u8"L Stick")
I(HELP_CTRL_SWITCH_LSTICK_DESC, u8"Scroll")
I(HELP_CTRL_SWITCH_Y, u8"Y")
I(HELP_CTRL_SWITCH_Y_DESC, u8"Tap: Toggle Menu\nHold+L1/R1: Change Window focus\nHold+D-Pad: Resize Window\nHold+L-Stick: Move Window")
I(HELP_CTRL_SWITCH_X, u8"X")
I(HELP_CTRL_SWITCH_X_DESC, u8"Edit Text / on-screen keyboard")
I(HELP_CTRL_SWITCH_B, u8"B")
I(HELP_CTRL_SWITCH_B_DESC, u8"Cancel / Close / Exit")
I(HELP_CTRL_SWITCH_A, u8"A")
I(HELP_CTRL_SWITCH_A_DESC, u8"Activate / Open / Toggle\nTweak value with D-Pad\n(+L1/R1 to tweak slower/faster)")

// Help Menu
I(HELP_MENU, ICON_U8_FA_CIRCLE_QUESTION u8" Help")
I(HELP_MENU_CTRLS, ICON_U8_FA_GAMEPAD u8" Controls")
I(HELP_MENU_CTRL_MOUSE, u8"Mouse")
I(HELP_MENU_CTRL_MOUSE_HINT, u8"Scale Text: Mousewheel + CTRL and hover over the text/window you want to scale")

I(HELP_MENU_CTRL_KEYBOARD, u8"Keyboard")
I(HELP_MENU_CTRL_CONTROLLER, u8"Controller")

I(HELP_MENU_CTRL_PLAYSTATION, u8"Playstation")
I(HELP_MENU_CTRL_PLAYSTATION_TEXT, u8"Controls for DualShock4 controllers")

I(HELP_MENU_CTRL_XBOX, u8"XBox")
I(HELP_MENU_CTRL_XBOX_TEXT, u8"Controls for XBox controllers")

I(HELP_MENU_CTRL_SWITCH, u8"Switch")
I(HELP_MENU_CTRL_SWITCH_TEXT, u8"Controls for Joy-Con controllers")

I(HELP_MENU_DOC, ICON_U8_FA_BOOK u8" Documentation")
I(HELP_MENU_DOC_TEXT, u8"The documentation can be found here: ")

I(HELP_MENU_TRANSLATE, ICON_U8_FA_GLOBE u8" Translate Information")

// ============ ImGui ===============

I(IMGUI_WIN_CTX_MENU_PIN_WINDOW, u8"Pin Window")
I(IMGUI_WIN_CTX_MENU_PIN_WINDOW_DESC, u8"Pinning a window will keep it visible even after closing Dev Tools.")

I(IMGUI_CHANGE_KEY_BTN_NAME, u8"Change")
I(IMGUI_CHANGE_KEY_BTN_PRESS_KEY_CTRL, u8"Press a button on your controller.")
I(IMGUI_CHANGE_KEY_BTN_PRESS_KEY_KEYBOARD, u8"Press a key on your keyboard.")
I(IMGUI_CHANGE_KEY_BTN_PRESS_ESC, u8"Press ESC to cancel input")

// ============= Log Viewer ==============

I(LOGV_WIN_NAME, u8"Log Viewer")
I(LOGV_FILTER, u8"Filter")
I(LOGV_PIN_WINDOW, u8"Pin Window")
I(LOGV_PIN_WINDOW_HINT, u8"Pinning a window will keep it visible even after closing Dev Tools.")
I(LOGV_AUTOSCROLL, u8"Autoscroll")
I(LOGV_SHOW_CATEGORIES, u8"Show categories:")

// ============ Performance Window ==========

I(PERF_WIN_NAME, u8"Performance")
I(PERF_TIMEFRAME_NAME, u8"Timeframe")
I(PERF_TIMEFRAME_FORMAT, u8"%.1f Seconds")
I(PERF_LUA_MEM_USE, u8"Lua Mem Usage")

// =========== Translate Report ============

I(TRANS_LANG_JAPANESE, u8"Japanese")
I(TRANS_LANG_KOREAN, u8"Korean")
I(TRANS_LANG_CHINESE_SIMPLE, u8"Chinese(Simple)")
I(TRANS_LANG_RUSSIAN, u8"Russian")
I(TRANS_LANG_GERMAN, u8"German")
I(TRANS_LANG_SPANISH, u8"Spanish")
I(TRANS_LANG_FRENCH, u8"French")

I(TRANS_REPORT_WIN_NAME, u8"Translate Report")
I(TRANS_LANGUAGE_HINT, u8"Translate info for language: %s")
I(TRANS_UNTRANS_ITEMS, u8"Untranslated items:")
I(TRANS_COUNT_HINT, u8"total count: %d translated: %d")

// =========== Errors/Warnings ============

I(ERROR_SAVE_SYNC_FAILED, u8"REPENTOGON save file synchronization failed.\n\nYour progress will not be lost. However, progress while playing on REPENTOGON may temporarily not be reflected when playing in vanilla, and vice versa.\n")
I(FATAL_SAVE_FILE_WRONG_ACHIEVEMENTS, u8"Fatal error: Attempt to load a save file with the wrong number of achievements! Terminating to prevent corruption!\n")
I(FATAL_SAVE_FILE_WRONG_NAME, u8"Fatal error: Attempt to load an unexpected save file! Terminating to prevent possible corruption!\n")
I(ERROR_OPTIONS_FILE_READONLY, u8"The following file is set as \"Read Only\"! This may cause issues with syncing your options between Vanilla and REPENTOGON. Check the Properties of the following file/directory to fix:\n")
