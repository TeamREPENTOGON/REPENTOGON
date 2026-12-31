#include "IsaacRepentance.h"
#include "HookSystem.h"
#include "LuaCore.h"
#include "Log.h"
#include "../REPENTOGONOptions.h"
#include "EntityPlus.h"
#include <filesystem>
#include <algorithm>

#undef max

// The GameOver class stores an EntityConfig_Entity reference for the modded entity that the player dies to,
// in order to access the mod's death portraits. However, it does not clear this reference when the
// player then dies to a vanilla entity, and still renders it, causing overlapping sprites.
// Fix this by clearing the EntityConfig_Entity pointer before the death screen is initialized.
HOOK_METHOD(GameOver, Show, () -> void) {
	this->modEntityConfig = nullptr;
	super();
}

// GetNullFrame will print an error to the console if AnimationData is null, but will continue on trying to use it anyway, sometimes crashing.
// The game actually does check for null AnimationData and return nullptr if so, but only in the ANM2 class's wrappers for these functions.
// Since we needed to use the AnimationState functions directly for access to the NullFrames of overlay animations, these hooks prevent the
// functions from running if AnimationData is null, preventing possible crashes.
HOOK_METHOD(AnimationState, GetNullFrame, (const char* nullLayerName) -> NullFrame*) {
	if (this->_animData == nullptr) return nullptr;
	return super(nullLayerName);
}
HOOK_METHOD(AnimationState, GetNullFrameByID, (int nullLayerID) -> NullFrame*) {
	if (this->_animData == nullptr) return nullptr;
	return super(nullLayerID);
}

// If AddToFollowers is called on the familiar currently at the front of the chain, it will try to add the familiar to the chain again,
// as if it were not already a part of it. If the game decides to place the familiar second-from-the-front, it will Parent to itself.
// This causes the chain to stop moving, and can also lead to infinite loops when the game tries to iterate over the chain.
// The game does have a check to try to prevent this, but it checks if the familiar already has a Parent that is either a familiar
// or the player. The problem is that the familiar at the front of the chain does not parent to the player, its parent is always null.
// This hook adds a safety check to skip the call if the familiar is already at the front of the chain.
HOOK_METHOD(Entity_Familiar, AddToFollowers, () -> void) {
	// Skip call if this familiar is a follower with a null Parent & a Child that is a follower familiar.
	// This sufficiently indicates that the familiar is at the front of the chain already.
	if (this->_isFollower && this->GetParent() == nullptr && this->GetChild() != nullptr && this->GetChild()->_type == ENTITY_FAMILIAR && ((Entity_Familiar*)(this->GetChild()))->_isFollower) {
		// Mimic the message the game would usually print to the log in this case.
		KAGE::_LogMessage(0, "[warn] Tried to add familiar %d to followers again!\n", this->_variant);
		return;
	}
	super();
}
// Hook a similar safety check into AddToDelayed, though this one was much less likely to trigger a bug (but still possible).
HOOK_METHOD(Entity_Familiar, AddToDelayed, () -> void) {
	// Skip call if this a "delayed" familiar with a null Parent & a Child that is a "delayed" familiar.
	// This sufficiently indicates that the familiar is at the front of the chain already.
	if (this->_isDelayed && this->GetParent() == nullptr && this->GetChild() != nullptr && this->GetChild()->_type == ENTITY_FAMILIAR && ((Entity_Familiar*)(this->GetChild()))->_isDelayed) {
		// Mimic the message the game would usually print to the log in this case.
		KAGE::_LogMessage(0, "[warn] Tried to add familiar %d to delayed again!\n", this->_variant);
		return;
	}
	super();
};

// Fix mods folder redir for fonts
HOOK_METHOD(Font, Load, (char const* path, bool unusedIsLoading) -> void) {
	std::string newPath = path;
	std::string lower = newPath;
	std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
	if (lower._Starts_with("mods/") || lower._Starts_with("mods\\"))
	{
		char buffer[65535];
		DWORD len = GetModuleFileNameA(NULL, buffer, 65535);
		std::filesystem::path newerPath = std::filesystem::path(std::string(buffer, len));
		newPath = newerPath.parent_path().parent_path().string() + "/" + newPath;
		return super(newPath.c_str(), unusedIsLoading);
	}
	super(path, unusedIsLoading);
}

//Fix nasty behaviour when calling getgrident with a negative value
HOOK_METHOD(Room, GetGridEntity, (unsigned int idx) -> GridEntity*) {
	if (idx < 0) {
		return 0;
	}
	return super(idx);
}


// Do nothing for invalid PillColor values.
HOOK_METHOD(ItemPool, IdentifyPill, (uint32_t pillColor) -> void) {
	if ((pillColor & PILL_COLOR_MASK) < NUM_PILLS) {
		super(pillColor);
	}
}
HOOK_METHOD(ItemPool, IsPillIdentified, (uint32_t pillColor) -> bool) {
	if ((pillColor & PILL_COLOR_MASK) < NUM_PILLS) {
		return super(pillColor);
	}
	return false;
}

// Fixes rendering bugs caused by starting a new render operation before presenting the previous one.
HOOK_STATIC(Rendering, PushCurrentRenderTarget, () -> void, __stdcall)
{
	KAGE_Graphics_ImageManager& imageManager = g_KAGE_Graphics_ImageManager;
	if (!(imageManager._frameImages.empty() && imageManager._transparentBatches.empty()))
	{
		g_KAGE_Graphics_Manager.Present();
	}

	super();
}

// Set patched out deselectable buttons on the online and daily menus to render at 0.5 alpha.
HOOK_METHOD(Menu_Online, Render, () -> void) {
	int layers[4] = {1, 2, 3, 14};
	for (int layer : layers) {
		this->_anm2.GetLayer(layer)->_color._tint[3] = 0.5;
	}

	KColor fontColor(0.21f, 0.18f, 0.18f, 1.f);
	FontSettings settings; 
	settings._align = 1; 

	Vector pos = Vector(g_MenuManager->_ViewPosition.x - g_MenuManager->_viewPositionSet[19].x + 330, g_MenuManager->_ViewPosition.y - g_MenuManager->_viewPositionSet[19].y + 220);

	super();
	g_Manager->_font1_TeamMeatEx10.DrawString("Change the Launch Mode\n to Vanilla, in the launcher options\n to play Online.", pos, Vector(1, 1), &fontColor, &settings);
};

// This one is easier, since the ANM2 already has a frame with the right alpha set.
HOOK_METHOD(Menu_DailyChallenge, Render, () -> void) {
	this->_DailyRunSprite.SetLayerFrame(3, 2);
	super();
}

//prevents joining lobbies
HOOK_METHOD(Menu_Game, UnknownJoinLobby, (int unk1, int unk2, int unk3) -> void) {

}

//Prints log message about redirected configs
//Priority is to avoid getting **cked by the REPENTOGONFileMap
HOOK_METHOD_PRIORITY(ModManager, TryRedirectPath, -1, (std_string* result, std_string* filePath) -> void) {
	super(result, filePath);

	auto suffixRes = [](std::string s) {
		if (s.rfind(".xml") != std::string::npos)
			return true;
		else
			return false;
	};

	if (!result->empty() && result->compare(*filePath) != 0 && suffixRes(*result)) {
		KAGE::_LogMessage(0, "[warn] Redirected .xml config %s\n", result->c_str());
	}
}

//prevents playing online modes
HOOK_METHOD(ModManager, ListMods, () -> void) {
	super();
	_modBanStatus = 3;
}

// Fixes game crashing when spawning an entity with a seed of 0.
// Since Game::Spawn is inlined in some places, and vanilla spawns can still end up with a seed of 0,
// we enforce a valid seed in the callback function, as all spawns ultimately pass through it.
HOOK_STATIC(LuaEngine, Callback_PreEntitySpawn, (int* type, int* variant, Vector* position, Vector* velocity, Entity* spawner, int* subType, uint32_t* seed) -> void, __stdcall)
{
	*seed = std::max(*seed, 1U); // avoid mods getting a seed of 0
	super(type, variant, position, velocity, spawner, subType, seed);
	*seed = std::max(*seed, 1U); // in case some mod changed the seed.
}

// While rare, crawlspaces in the mineshaft can cause softlocks if the mineshaft room involves keys.
// Versions of Rep+ after v1.9.7.12 don't allow them to spawn.
HOOK_METHOD(GridEntity_Rock, TrySpawnLadder, () -> bool) {
	if (g_Game->_room->HasCurseMist()) {
		return false;
	}
	return super();
}
HOOK_METHOD(Room, SpawnGridEntity, (int gridIndex, unsigned int type, unsigned int variant, unsigned int seed, int vardata) -> bool) {
	if (type == GRID_STAIRS && g_Game->_room->HasCurseMist()) {
		return false;
	}
	return super(gridIndex, type, variant, seed, vardata);
}
HOOK_METHOD(Room, SpawnGridEntityDesc, (int gridIndex, GridEntityDesc* desc) -> bool) {
	if (desc && desc->_type == GRID_STAIRS && g_Game->_room->HasCurseMist()) {
		return false;
	}
	return super(gridIndex, desc);
}

// Fixes a bug in Rep+ v1.9.7.12 where Bethany in the Bloody Mary and Baptism by Fire challenges has their innate Book Of Virtues.
// I think this happened because this function was newly created in Rep+ due to some refactoring.
HOOK_METHOD(Entity_Player, HasInnateCollectible, (int collectibleType, int unused) -> bool) {
	if (this->GetPlayerType() == PLAYER_BETHANY && collectibleType == COLLECTIBLE_BOOK_OF_VIRTUES) {
		const unsigned int challenge = g_Game->GetChallenge();
		if (challenge == CHALLENGE_BLOODY_MARY || challenge == CHALLENGE_BAPTISM_BY_FIRE) {
			return false;
		}
	}
	return super(collectibleType, unused);
}

// Fixes a vanilla bug (fixed in 1.9.7.13) where Book of Virtues could be used while an active item was queued,
// resulting in infinite free wisps by swapping two actives.
HOOK_METHOD(Entity_Player, CanUseCollectible, (CollectibleType collectible, int slot) -> bool) {
	if (collectible == COLLECTIBLE_BOOK_OF_VIRTUES) {
		ItemConfig_Item* queued = this->_queuedItem._item;
		if (queued && queued->type == 3) { // ITEM_ACTIVE
			return false;
		}
	}
	return super(collectible, slot);
}

static std::vector<Entity_Familiar*> FindOwnedFamiliars(Entity_Player* player, unsigned int variant) {
	std::vector<Entity_Familiar*> familiars;
	EntityList_EL* updateEL = g_Game->GetCurrentRoom()->GetEntityList()->GetUpdateEL();
	for (unsigned int i = 0; i < updateEL->_size; ++i) {
		Entity* entity = updateEL->_data[i];
		if (entity->_type != ENTITY_FAMILIAR || entity->_variant != variant || (entity->_flags & FLAG_NO_QUERY)) {
			continue;
		}
		Entity_Familiar* familiar = entity->ToFamiliar();
		if (familiar && familiar->_player == player) {
			familiars.push_back(familiar);
		}
	}
	return familiars;
}

// Fixes a vanilla bug (fixed in 1.9.7.13) where Bumbo's evolution was reset after the Mom chase.
// 1.9.7.12 wasn't saving Bumbo's state at all!
static std::vector<Entity_Familiar*> FindOwnedBumbos(Entity_Player* player) {
	return FindOwnedFamiliars(player, 88);
}

static void SaveBumboProgress(Entity_Player* player, EntityPlayerPlus* playerPlus) {
	playerPlus->curseMistSavedBumbos.clear();
	for (Entity_Familiar* bumbo : FindOwnedBumbos(player)) {
		EntityPlayerPlus::BumboProgress progress;
		progress.coins = bumbo->_coins;
		progress.hearts = bumbo->_hearts;
		progress.keys = bumbo->_keys;
		progress.state = bumbo->_state;
		progress.roomClearCount = bumbo->_roomClearCount;
		progress.health = bumbo->_health;
		progress.dropRNG = bumbo->_dropRNG;
		playerPlus->curseMistSavedBumbos.push_back(progress);
	}
}

static void RestoreBumboProgress(Entity_Player* player, EntityPlayerPlus* playerPlus) {
	if (playerPlus->curseMistSavedBumbos.empty()) {
		return;
	}
	const std::vector<Entity_Familiar*> bumbos = FindOwnedBumbos(player);
	const size_t count = std::min(bumbos.size(), playerPlus->curseMistSavedBumbos.size());
	for (size_t i = 0; i < count; ++i) {
		const EntityPlayerPlus::BumboProgress& progress = playerPlus->curseMistSavedBumbos[i];
		Entity_Familiar* bumbo = bumbos[i];
		bumbo->_coins = progress.coins;
		bumbo->_hearts = progress.hearts;
		bumbo->_keys = progress.keys;
		bumbo->_state = progress.state;
		bumbo->_roomClearCount = progress.roomClearCount;
		bumbo->_health = progress.health;
		bumbo->_dropRNG = progress.dropRNG;
		bumbo->_flags |= FLAG_APPEAR;
	}
	playerPlus->curseMistSavedBumbos.clear();
}

// Fixes a vanilla bug (fixed in 1.9.7.13) where Abyss locusts weren't removed during the Mom chase, causing potential softlocks.
static void StashAbyssLocusts(Entity_Player* player, EntityPlayerPlus* playerPlus) {
	playerPlus->curseMistSavedLocusts.clear();
	for (Entity_Familiar* locust : FindOwnedFamiliars(player, 231)) {
		EntityPlayerPlus::LocustProgress progress;
		progress.subtype = locust->_subtype;
		progress.configIndex = locust->_coins;
		progress.hunger = static_cast<AbyssLocustData*>(locust->_extraData)->_hunger;
		playerPlus->curseMistSavedLocusts.push_back(progress);
		locust->Remove();
	}
}

static void RespawnAbyssLocusts(Entity_Player* player, EntityPlayerPlus* playerPlus) {
	for (const EntityPlayerPlus::LocustProgress& progress : playerPlus->curseMistSavedLocusts) {
		Entity* entity = g_Game->Spawn(ENTITY_FAMILIAR, 231, *player->GetPosition(), Vector(0, 0), player, progress.subtype, Isaac::genrand_int32(), 0);
		Entity_Familiar* locust = entity ? entity->ToFamiliar() : nullptr;
		if (!locust) {
			continue;
		}
		locust->_item = g_Manager->GetItemConfig()->GetCollectible(progress.subtype);
		locust->SetLocustConfigIndex(progress.configIndex);
		static_cast<AbyssLocustData*>(locust->_extraData)->_hunger = progress.hunger;
		locust->UpdateLocustAppearance();
		locust->_flags |= FLAG_APPEAR;
	}
	playerPlus->curseMistSavedLocusts.clear();
}

// Fixes vanilla bugs (fixed in 1.9.7.21) where Strawman lost all of his items, and a dying Found Soul came back alive, after the Mom chase.
static bool IsHiddenByCurseMist(Entity_Player* player) {
	if (!player->_hasCurseMistEffect || !player->GetParent()) {
		return false;
	}
	return player->_temporaryeffects.HasCollectibleEffect(COLLECTIBLE_STRAW_MAN) || (player->_variant == 1 && player->_babySkin == 59);  // BabySubType.BABY_FOUND_SOUL
}

static void HideCurseMistPlayer(Entity_Player* player) {
	player->_visible = false;
	player->_flags |= FLAG_NO_TARGET;
	player->_entityCollisionClass = 0;  // ENTCOLL_NONE
	player->_entityGridCollisionClass = 0;  // GRIDCOLL_NONE
	player->_controlsCooldown = std::max(player->_controlsCooldown, 2);
	Entity* owner = player->GetParent();
	player->_pos = owner->_pos;
	player->_velocity = owner->_velocity;
}

static void RevealCurseMistPlayer(Entity_Player* player) {
	player->_visible = true;
	player->_flags &= ~(unsigned long long)FLAG_NO_TARGET;
	player->_entityCollisionClass = 4;  // ENTCOLL_ALL
	player->_entityGridCollisionClass = player->_canFly ? 3 : 5;  // GRIDCOLL_WALLS : GRIDCOLL_GROUND
}

HOOK_METHOD(Entity_Player, Update, () -> void) {
	super();
	if (IsHiddenByCurseMist(this)) {
		HideCurseMistPlayer(this);
	}
}

HOOK_METHOD(Room, PreRender, () -> void) {
	for (Entity_Player* player : g_Game->_playerManager._playerList) {
		if (player && IsHiddenByCurseMist(player)) {
			player->_visible = false;
		}
	}
	super();
}

HOOK_METHOD_PRIORITY(Entity_Player, TakeDamage, -9999, (float damage, unsigned long long damageFlags, EntityRef* source, int damageCountdown) -> bool) {
	if (IsHiddenByCurseMist(this)) {
		return false;
	}
	return super(damage, damageFlags, source, damageCountdown);
}

HOOK_METHOD(Entity_Player, HasInvisibility, () -> bool) {
	return IsHiddenByCurseMist(this) || super();
}

HOOK_METHOD(Entity_NPC, GetPlayerTarget, () -> Entity*) {
	Entity* target = this->_target.GetReference();
	if (target && target->_type == ENTITY_PLAYER && IsHiddenByCurseMist((Entity_Player*)target)) {
		this->_target.SetReference(nullptr);
	}
	return super();
}

// Fixes a vanilla bug (fixed in 1.9.7.13) where Keeper lost his Birthright effect after the Mom chase.
HOOK_METHOD(Entity_Player, AddCurseMistEffect, () -> void) {
	const bool wasActive = this->_hasCurseMistEffect;
	const int redHearts = this->_redHearts;
	if (!wasActive && this->_valid) {
		if (EntityPlayerPlus* playerPlus = GetEntityPlayerPlus(this)) {
			SaveBumboProgress(this, playerPlus);
			StashAbyssLocusts(this, playerPlus);
		}
	}
	super();
	if (!wasActive && this->_hasCurseMistEffect && this->GetPlayerType() == PLAYER_KEEPER) {
		if (EntityPlayerPlus* playerPlus = GetEntityPlayerPlus(this)) {
			playerPlus->curseMistSavedRedHearts = redHearts;
		}
		this->AddMaxHearts(0, false);
	}
}
HOOK_METHOD(Entity_Player, RemoveCurseMistEffect, () -> void) {
	const bool wasActive = this->_hasCurseMistEffect;
	const bool wasHidden = IsHiddenByCurseMist(this);
	if (wasActive) {
		this->_trinketsID[0] = this->_trinketsIDBackup[0];
		this->_trinketsID[1] = this->_trinketsIDBackup[1];
	}
	super();
	if (wasHidden && !this->_hasCurseMistEffect) {
		RevealCurseMistPlayer(this);
	}
	if (wasActive && !this->_hasCurseMistEffect) {
		if (EntityPlayerPlus* playerPlus = GetEntityPlayerPlus(this)) {
			RestoreBumboProgress(this, playerPlus);
			RespawnAbyssLocusts(this, playerPlus);
		}
	}
	if (wasActive && !this->_hasCurseMistEffect && this->GetPlayerType() == PLAYER_KEEPER) {
		this->AddMaxHearts(this->GetHealthLimit(false) - this->_maxHearts, false);
		EntityPlayerPlus* playerPlus = GetEntityPlayerPlus(this);
		if (playerPlus && playerPlus->curseMistSavedRedHearts) {
			this->_redHearts = *playerPlus->curseMistSavedRedHearts;
			playerPlus->curseMistSavedRedHearts = std::nullopt;
		}
	}
}

// Fixes a vanilla bug (fixed in 1.9.7.13) where exiting and continuing a run kept Wavy Cap's tears up but dropped its distortion.
// The game wasn't actually recomputing the dizziness on a run restart.
HOOK_METHOD(Game, RestoreState, (GameState* state, bool startGame) -> void) {
	super(state, startGame);
	for (Entity_Player* player : this->_playerManager._playerList) {
		player->UpdateWavyCapDizziness();
	}
}

// Fixes a vanilla bug (fixed in 1.9.7.13) where exiting and continuing a run removed the I'm Excited effect.
// It isn't saved in 1.9.7.12, but there's some unused memory we can squeeze it in.
HOOK_METHOD(Entity_Player, StoreGameState, (GameStatePlayer* saveState, bool saveTemporaryFamiliars) -> void) {
	super(saveState, saveTemporaryFamiliars);
	saveState->_imExcitedSpeedupCountdown = this->_imExcitedSpeedupCountdown;
}

HOOK_METHOD(Entity_Player, RestoreGameState, (GameStatePlayer* saveState) -> void) {
	const bool restores = this->_replacedPlayer == nullptr;
	super(saveState);
	if (restores) {
		this->_imExcitedSpeedupCountdown = (uint32_t)std::max(saveState->_imExcitedSpeedupCountdown, 0);
	}
}

// Fixes a vanilla bug (fixed in 1.9.7.19) where Tainted Isaac could not cycle items after Void/Abyss use until another passive was collected.
// With a full inventory, picking up an item drops slot 0 and leaves -1 there for the queued item to fill. Void/Abyss destroy the queued item
// instead, so the -1 stays at the front and the cycle (which counts slots up to the first -1) sees an empty inventory.
// 1.9.7.19 instead moves the empty slot to the end when the queued item is destroyed.
HOOK_METHOD(Entity_Player, DestroyQueueItem, () -> void) {
	super();
	if (this->_playerType != PLAYER_ISAAC_B || this->_inventoryHistoryIdx[0] >= 0) {
		return;
	}
	const int size = this->GetMaxInventorySize();
	for (int i = 0; i < size - 1; ++i) {
		std::swap(this->_inventoryHistoryIdx[i], this->_inventoryHistoryIdx[i + 1]);
	}
	g_Game->GetHUD()->InvalidateItemHistory(false, false);
}

// Fixes a vanilla bug (fixed in 1.9.7.13) where cycling items (Tainted Isaac etc) didn't have a pickup buffer when spawned.
// This results in a potentially undesired item being picked up immediately due to the lack of a buffer, like normal items have.
// Normally this is set to 20 frames, but an item cycle resets that (hence the bug), so we'll just restore that ourselves.
HOOK_METHOD(Entity_Pickup, UpdateCollectibleCycle, () -> void) {
	const int wait = this->_wait;
	super();
	this->_wait = wait;
}

// Fixes a vanilla bug (fixed in 1.9.7.21) where the white fireplace could be extinguished after using Pause.
// Before, the fire just discarded damage in Update, which doesn't fire when Pause is active.
HOOK_METHOD(Entity_NPC, TakeDamage, (float damage, unsigned long long damageFlags, EntityRef* source, int damageCountdown) -> bool) {
	if (this->_type == ENTITY_FIREPLACE && this->_variant == 4) {
		return false;
	}
	return super(damage, damageFlags, source, damageCountdown);
}

// Fixes a vanilla bug (fixed in 1.9.7.21) where Ultra Greed's slot machine sounds kept looping if he was removed mid-spin.
HOOK_METHOD(Entity_NPC, ClearReferences, () -> void) {
	if (this->_type == ENTITY_ULTRA_GREED) {
		g_Manager->_sfxManager.Stop(440); // SOUND_ULTRA_GREED_SPINNING
		g_Manager->_sfxManager.Stop(436); // SOUND_ULTRA_GREED_SLOT_SPIN_LOOP
		g_Manager->_sfxManager.Stop(439); // SOUND_ULTRA_GREED_SLOT_WIN_LOOP
	}
	super();
}

// Fixes a vanilla bug (fixed in 1.9.7.21) where Mom's Knife + Tiny Planet kept its enlarged hitbox after changing rooms mid-throw.
static void ResetThrownKnifeSize(Entity_Knife* knife) {
	if (knife->_isFlying) {
		const EntityConfig_Entity* config = knife->_entityConfig;
		knife->SetSize(config->collisionRadius, config->collisionRadiusMulti, -1);
	}
}

HOOK_METHOD(Entity_Knife, Reset, () -> void) {
	ResetThrownKnifeSize(this);
	super();
}

HOOK_METHOD(Weapon_Knife, TriggerNewRoom, () -> void) {
	for (EntityPtr& ptr : this->_knives) {
		if (Entity* knife = ptr.GetReference()) {
			ResetThrownKnifeSize((Entity_Knife*)knife);
		}
	}
	super();
}

// Fixes a vanilla bug (fixed in 1.9.7.21) where Mama Mega explosions could happen in the Mother's Shadow sequence.
HOOK_METHOD(Room, MamaMegaExplosion, (Vector* position, Entity_Player* player) -> void) {
	if (g_Game->GetDimension() == DIMENSION_MINESHAFT && g_Game->GetLevel()->HasAbandonedMineshaft()) {
		return;
	}
	super(position, player);
}

// Fixes a vanilla bug (fixed in 1.9.7.21) where the Tooth and Nail costume was drawn underneath character costumes, such as Azazel's.
HOOK_METHOD(ItemConfig, LoadCostumes, (char* xmlpath, ModEntry* modentry) -> void) {
	super(xmlpath, modentry);
	ItemConfig_Item* statue = this->GetNullItem(59); // NullItemID.ID_TOOTH_AND_NAIL
	if (modentry == nullptr && statue && statue->costume.priority == 51) {
		statue->costume.priority = 100;
	}
}

// Fixes a vanilla bug (fixed in 1.9.7.21) where Wyrm Baby's sprite failed to load.
HOOK_METHOD(EntityConfig, LoadBabies, (char* xmlpath) -> void) {
	super(xmlpath);
	EntityConfig_Baby* wyrm = this->GetBaby(549);
	if (wyrm && wyrm->gfx == "gfx/Characters/Player2/549_Baby_Wyrm.png") {
		wyrm->gfx = "gfx/Characters/Player2/549_baby_gunwyrm.png";
	}
}

// The game will attempt to update a mod's metadata.xml if it is missing a name/directory/version, or if it is missing entirely.
// However, for workshop mods, because WriteMetadata uses the "_directory" value, which at this point in time has not been appended
// with the workshop ID, the game will create a new folder for "modname" instead of "modname_123456" and write the metadata there,
// creating an "empty" duplicate of the mod containing nothing but this "fixed" metadata.xml. In practice this only happens if a mod
// is uploaded without a version, which is rare but can happen! Shoutout to "Minecraft Explosions"! (And Sacrilege, initially!!)
//
// Anyway there is no reason for this function to ever create a new folder. The practical purpose for this function is probably to
// auto-generate a default metadata xml for local mods that are lacking one, or to populate a version for devs who've neglected to
// add one to their XML (though ig some people are working around this anyway lmao).
//
// So, skip any call to this function that would write to a folder that doesn't already exist, since it is not going to do anything useful.
// Actually fixing the attempted write would not be worth the effort or potential bugs.
HOOK_METHOD(ModEntry, WriteMetadata, () -> void) {
	std::filesystem::path basePath(&g_ModdingDataPath);
	if (!std::filesystem::exists(basePath / this->_directory)) {
		return;
	}
	super();
}

// Allow anything that would register as an "Unknown Device" to get blocked from being registered as a controller.
HOOK_METHOD(InputDeviceBase, Initialize, (void* unk) -> bool) {
	if (repentogonOptions.blockUnknownDevices && this->_deviceName && std::string(this->_deviceName) == "Unknown Device") {
		return false;
	}
	return super(unk);
}

// SubType 1 knives crash during Update if the HomingLaser stuff isn't initialized (like if a mod spawns one).
// This initializes it to a basic straight line solely to prevent crashes.
// If something calls InitHomingPath again later on this gets cleanly overwritten.
HOOK_STATIC(LuaEngine, PostKnifeInit, (Entity_Knife* knife) -> void, __stdcall) {
	if (knife->_subtype == 1) {
		// Source needs to be non-null
		Entity* source = knife;
		if (Entity* parent = knife->GetParent()) {
			source = parent;
		}
		knife->InitHomingPath(knife->_velocity, source, knife->_pathOffset);
	}
	super(knife);
}

// Fix gold rocks not being considered crushable
HOOK_METHOD(GridEntity, IsEasyCrushableOrWalkable, () -> bool) {
	// gridpath > 0 check matches function logic
	if (this->_gridIndex < 448 && g_Game->_room->_gridPaths[this->_gridIndex] > 0 && this->_desc._type == GRID_ROCK_GOLD) {
		return true;
	}
	return super();
}

// Fix spiked rocks not being considered crushable
HOOK_METHOD(GridEntity, IsDangerousCrushableOrWalkable, () -> bool) {
	// gridpath > 999 check matches function logic
	if (this->_gridIndex < 448 && g_Game->_room->_gridPaths[this->_gridIndex] > 999 && this->_desc._type == GRID_ROCK_SPIKED) {
		return true;
	}
	return super();
}

/// Fixes the game returning the wrong entity config on a hash collision.
/// This usually occurs when spawning an entity whose subtype represents entity state, rather than
/// identity.
///
/// This is a reimplementation of GetEntity (it only does a hash lookup with fallbacks:
/// (id, variant, subtype) -> (id, variant, 0) -> (id, 0, 0)) but we add a "key" verification
/// step before returning the found config.
///
/// Low hook priority is used, as it's a reimplementation.
HOOK_METHOD_PRIORITY(EntityConfig, GetEntity, 9999, (int id, int variant, int subtype) -> EntityConfig_Entity*)
{
    auto find_id = [](EntityConfig* config, uint32_t id, uint32_t variant, uint32_t subtype) -> EntityConfig_Entity*
    {
        uint32_t hash = (id << 0xc | variant) << 8 | subtype;
        auto it = config->_entities.find(hash);
        if (it == config->_entities.end())
        {
            return nullptr;
        }

        EntityConfig_Entity* entity = &it->second.entity;
        if (entity->id != id || entity->variant != variant || entity->subtype != subtype)
        {
            return nullptr;
        }

        return entity;
    };

    if (auto* e = find_id(this, id, variant, subtype)) return e;
    if (subtype != 0)
        if (auto* e = find_id(this, id, variant, 0)) return e;
    if (variant != 0)
        if (auto* e = find_id(this, id, 0, 0)) return e;
    return nullptr;
}

// mark the room set as loaded early on, that way we avoid infinite recursion
// when adding rooms to a room set, while it's being loaded.
HOOK_METHOD_PRIORITY(ModManager, UpdateRooms, -9999, (int id, int mode) -> void)
{
    if (0 <= id && id < NUM_STB) // isVanilla
    {
        auto& roomSet = g_Game->GetRoomConfig()->_stages[id]._rooms[mode];
        roomSet._loaded = true;
    }

    super(id, mode);
}

// _queuedCutscene is not initialized as part of this constructor.
// If REPENTOGON's "Skip Intro Cutscene" option is enabled, this can leak uninitialized memory to a
// `_cutscenes[_queuedCutscene]` access in Manager::Update, which may rarely cause an access violation.
HOOK_METHOD(Manager, constructor, () -> void) {
	super();
	this->_cutsceneManager._queuedCutscene = 0;
}
