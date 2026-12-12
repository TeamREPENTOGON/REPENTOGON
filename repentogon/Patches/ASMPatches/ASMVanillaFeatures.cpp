#include "IsaacRepentance.h"
#include "ASMDefinition.h"
#include "ASMPatcher.hpp"
#include "../ASMPatches.h"
#include "../../REPENTOGONOptions.h"

#include "ASMVanillaFeatures.h"
#include "../VanillaFeatures.h"

// These ASM patches allow for reverting Repentance+ changes to 1.7.9b behavior.
static bool __fastcall asm_cod_worm_should_dig_out(Entity_NPC* npc)
{
	if (repentogonOptions.vfCodWormHiding) {
		return npc->_stateFrame <= 0;
	}

	return Isaac::genrand_int32() % 20 == 0 && npc->_stateFrame <= 0;
}

// 1.9.7.11 removes Cod Worm's 1 in 20 roll once the hide timer had run out, so they pop out faster.
static void vf_cod_worm_hiding()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityNPC_ai_cod_worm_IdleDigOutCheck);
	ZHL::Log("[REPENTOGON] Patching Entity_NPC::ai_cod_worm dig-out check at %p\n", addr);

	// cmp dword ptr [edi + 0x410], 0 ; jle digOut
	char* digOut = addr + 0x9 + *(int8_t*)(addr + 0x8);

	ASMPatch patch;
	patch.AddBytes("\x8B\xCF") // mov ecx, edi // npc
		.AddInternalCall(asm_cod_worm_should_dig_out)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, addr + 0x9) // mov eax, dword ptr [edi + 0x168]
		.AddRelativeJump(digOut); // mov dword ptr [edi + 0xb64], 6
	sASMPatcher.PatchAt(addr, &patch);
}

static bool __stdcall asm_kineti_can_grab(bool onScreen)
{
	return onScreen || !repentogonOptions.vfKinetiOnScreen;
}

// 1.9.7.11 makes it so Kinetis can only grab rocks if they are on screen.
static void vf_kineti_on_screen()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityNPC_ai_polty_KinetiOnScreenCheck);
	ZHL::Log("[REPENTOGON] Patching Entity_NPC::ai_polty Kineti on-screen check at %p\n", addr);

	// test al, al ; jz skip
	char* skip = addr + 0x8 + *(int32_t*)(addr + 0x4);

	ASMPatch patch;
	patch.AddBytes("\x50") // push eax // IsPosVisible result
		.AddInternalCall(asm_kineti_can_grab)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, skip)
		.AddRelativeJump(addr + 0x8); // push 0 ; push "TeleStart"
	sASMPatcher.PatchAt(addr, &patch);
}

static bool __stdcall asm_blood_cultist_can_attack(bool onScreen)
{
	return onScreen || !repentogonOptions.vfBloodCultistOnScreen;
}

// 1.9.7.11 makes it so Blood Cultists can only use their blood attack if they are on screen.
static void vf_blood_cultist_on_screen()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityNPC_ai_cultist_BloodCultistOnScreenCheck);
	ZHL::Log("[REPENTOGON] Patching Entity_NPC::ai_cultist Blood Cultist on-screen check at %p\n", addr);

	// test al, al ; mov eax, dword ptr [ebp - 0xec] ; jz skipAttack
	ASMPatch patch;
	patch.AddBytes("\x50") // push eax // IsPosVisible result
		.AddInternalCall(asm_blood_cultist_can_attack)
		.AddBytes("\x84\xC0") // test al, al
		.AddBytes(ByteBuffer().AddAny(addr + 0x2, 0x6)) // mov eax, dword ptr [ebp - 0xec] // player target
		.AddRelativeJump(addr + 0x8); // jz skipAttack
	sASMPatcher.PatchAt(addr, &patch);
}

static void __stdcall asm_mega_fatty_red_puke(Entity_NPC* npc, Vector* pos, ProjectileParams* params)
{
	pos->x = npc->_pos.x;
	pos->y = npc->_pos.y;

	if (repentogonOptions.vfMegaFattyRedPukeHeight) {
		pos->y -= 8.0f;
		return;
	}

	params->HeightModifier = -50.0f;
	params->FallingSpeedModifier = -2.0f;
}

// 1.9.7.11 lowers red champion Mega Fatty's puke (height -50 -> -40, falling speed -2 -> 1.5, fired from 8 units higher up).
static void vf_mega_fatty_red_puke_height()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityNPC_ai_mega_fatty_RedChampionPukePosition);
	ZHL::Log("[REPENTOGON] Patching Entity_NPC::ai_mega_fatty red champion puke at %p\n", addr);

	ASMPatch patch;
	patch.AddBytes("\xFF\x74\x24\x0C") // push dword ptr [esp + 0xc] // params
		.AddBytes("\x50") // push eax // pos
		.AddBytes("\x57") // push edi // npc
		.AddInternalCall(asm_mega_fatty_red_puke)
		.AddBytes("\x8B\xCF") // mov ecx, edi
		.AddRelativeJump(addr + 0x30); // call Entity_NPC::FireProjectiles
	sASMPatcher.PatchAt(addr, &patch);
}

static bool __stdcall asm_amnesia_horse_pill_unidentifies()
{
	return repentogonOptions.vfAmnesiaHorsePillUnidentify;
}

// 1.9.7.11 makes the Amnesia horse pill unidentify every pill (unless the player has PHD, False PHD, Virgo or Lucky Foot).
static void vf_amnesia_horse_pill_unidentify()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_UsePill_AmnesiaHorsePillCheck);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::UsePill Amnesia horse pill check at %p\n", addr);

	// cmp byte ptr [ebp - 0x144], 0 ; jz skipUnidentify
	char* skip = addr + 0xD + *(int32_t*)(addr + 0x9);

	ASMPatch patch;
	patch.AddBytes(ByteBuffer().AddAny(addr, 0x7)) // cmp byte ptr [ebp - 0x144], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, skip)
		.AddInternalCall(asm_amnesia_horse_pill_unidentifies)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, skip)
		.AddRelativeJump(addr + 0xD); // push 0 ; push COLLECTIBLE_FALSE_PHD
	sASMPatcher.PatchAt(addr, &patch);
}

static bool __stdcall asm_sharp_plug_bleeding_hearts_half_charge()
{
	return repentogonOptions.vfSharpPlugBleedingHearts;
}

// 1.9.7.11 makes Sharp Plug only give a charge for every other soul heart / bleeding red heart Tainted Magdalene loses.
static void vf_sharp_plug_bleeding_hearts()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_control_active_item_SharpPlugTaintedMagdaleneCheck);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::control_active_item Sharp Plug Tainted Magdalene check at %p\n", addr);

	// cmp dword ptr [edi + 0x13bc], PLAYER_MAGDALENE_B ; jnz addCharge
	char* addCharge = addr + 0x9 + *(int8_t*)(addr + 0x8);

	ASMPatch patch;
	patch.AddInternalCall(asm_sharp_plug_bleeding_hearts_half_charge)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, addCharge)
		.AddBytes(ByteBuffer().AddAny(addr, 0x7)) // cmp dword ptr [edi + 0x13bc], PLAYER_MAGDALENE_B
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, addCharge)
		.AddRelativeJump(addr + 0x9); // mov eax, dword ptr [ebp - 0x80]
	sASMPatcher.PatchAt(addr, &patch);
}

static int __stdcall asm_wheel_of_fortune_machine(RNG* rng)
{
	if (repentogonOptions.vfWheelOfFortuneCraneGame) {
		return 0;
	}

	return rng->RandomInt(3) == 0 ? 3 : 1; // fortune telling machine : slot machine
}

// 1.9.7.11 changes the Wheel of Fortune machine roll from 1/3 fortune telling machine to 1% crane game (if unlocked), 25% fortune telling machine.
static void vf_wheel_of_fortune_crane_game()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_UseCard_WheelOfFortuneMachineRoll);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::UseCard Wheel of Fortune machine roll at %p\n", addr);

	// mov edx, 100 ; mov dword ptr [ebp - 0x2bc], 1 ; xor ecx, ecx ; call RandomInt ; ... cmp eax, 0x19 ; jg spawn
	char* spawn = addr + 0x46 + *(int8_t*)(addr + 0x45);

	ASMPatch patch;
	patch.AddBytes("\x56") // push esi // rng
		.AddInternalCall(asm_wheel_of_fortune_machine)
		.AddBytes("\x85\xC0") // test eax, eax
		.AddBytes(ByteBuffer().AddAny(addr, 0xF)) // mov edx, 100 ; mov dword ptr [ebp - 0x2bc], 1
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, addr + 0xF) // xor ecx, ecx ; call RandomInt
		.AddBytes("\x89\x85").AddBytes(ByteBuffer().AddAny(addr + 0x7, 0x4)) // mov dword ptr [ebp - 0x2bc], eax // variant
		.AddRelativeJump(spawn); // mov ecx, esi ; call RNG::Next
	sASMPatcher.PatchAt(addr, &patch);
}

static int __stdcall asm_punching_bag_collision_class()
{
	return repentogonOptions.vfPunchingBagBlockShots ? 4 : 3; // ENTCOLL_ALL : ENTCOLL_ENEMIES
}

// 1.9.7.11 undoes a Repentance change that prevented Punching Bag from blocking enemy shots.
static void vf_punching_bag_block_shots()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_ai_punchingbag_EntityCollisionClass);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::ai_punchingbag entity collision class at %p\n", addr);

	ASMPatch patch;
	patch.AddBytes(ByteBuffer().AddAny(addr + 0xA, 0x8)) // movss dword ptr [edi + 0x36c], xmm0
		.AddInternalCall(asm_punching_bag_collision_class)
		.AddBytes("\x89\x87").AddBytes(ByteBuffer().AddAny(addr + 0x2, 0x4)) // mov dword ptr [edi + 0x188], eax
		.AddBytes("\x80\x7D\xB8").AddZeroes(1) // cmp byte ptr [ebp - 0x48], 0
		.AddRelativeJump(addr + 0x12); // jnz skipFree
	sASMPatcher.PatchAt(addr, &patch);
}

enum AngelKeyPieceCheck : int {
	ANGEL_KEY_PIECE_REPPLUS_CHECK = 0,
	ANGEL_KEY_PIECE_AWARD = 1,
	ANGEL_KEY_PIECE_NO_AWARD = 2,
};

static int __stdcall asm_angel_key_piece_check(Entity* boss)
{
	if (repentogonOptions.vfMeatCleaverAngelKeyPiece) {
		return ANGEL_KEY_PIECE_REPPLUS_CHECK;
	}

	return boss->GetSpawnerEntity() ? ANGEL_KEY_PIECE_NO_AWARD : ANGEL_KEY_PIECE_AWARD;
}

static bool __stdcall asm_angel_key_piece_scan_floor()
{
	return repentogonOptions.vfMeatCleaverAngelKeyPiece;
}

// 1.9.7.11 makes it so using Meat Cleaver on an Angel will now award only one Key Piece.
static void vf_meat_cleaver_angel_key_piece()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::Room_TriggerBossDeath_AngelKeyPieceSameTypeCheck);
	ZHL::Log("[REPENTOGON] Patching Room::TriggerBossDeath angel key piece check at %p\n", addr);

	char* award = addr + 0xE + *(int8_t*)(addr + 0xD);
	char* noAward = addr + 0x27 + *(int32_t*)(addr + 0x23);

	ASMPatch patch;
	patch.AddBytes("\x52") // push edx // room
		.AddBytes("\x56") // push esi // boss
		.AddInternalCall(asm_angel_key_piece_check)
		.AddBytes("\x5A") // pop edx
		.AddBytes("\x83\xF8\x01") // cmp eax, ANGEL_KEY_PIECE_AWARD
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JE, award)
		.AddBytes("\x83\xF8\x02") // cmp eax, ANGEL_KEY_PIECE_NO_AWARD
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JE, noAward)
		.AddBytes(ByteBuffer().AddAny(addr, 0x8)) // mov ecx, dword ptr [edx + 0x7300] ; xor edi, edi
		.AddRelativeJump(addr + 0x8); // mov eax, dword ptr [ecx]
	sASMPatcher.PatchAt(addr, &patch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::Room_TriggerBossDeath_AngelKeyPieceFloorScan);
	ZHL::Log("[REPENTOGON] Patching Room::TriggerBossDeath angel key piece floor scan at %p\n", addr);

	char* noPickups = addr + 0xA + *(int8_t*)(addr + 0x9);

	ASMPatch floorPatch;
	floorPatch.AddBytes("\x50\x51\x52") // push eax ; push ecx ; push edx
		.AddInternalCall(asm_angel_key_piece_scan_floor)
		.AddBytes("\x84\xC0") // test al, al
		.AddBytes("\x5A\x59\x58") // pop edx ; pop ecx ; pop eax
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, noPickups)
		.AddBytes(ByteBuffer().AddAny(addr, 0x6)) // mov edi, dword ptr [eax + 0x1264]
		.AddRelativeJump(addr + 0x6); // test edi, edi
	sASMPatcher.PatchAt(addr, &floorPatch);
}

struct DeliriousBoss {
	unsigned int type;
	unsigned int variant;
	unsigned int count;
};

// 1.7.9b Delirious boss pool
static const DeliriousBoss deliriousBosses[] = {
	{ 20, 0, 1 }, { 19, 0, 3 }, { 28, 0, 3 }, { 36, 0, 1 }, { 43, 0, 1 }, { 62, 1, 1 }, { 63, 0, 1 }, { 64, 0, 1 },
	{ 65, 0, 1 }, { 66, 0, 1 }, { 67, 0, 1 }, { 68, 0, 1 }, { 69, 0, 1 }, { 74, 0, 1 }, { 79, 0, 1 }, { 71, 0, 1 },
	{ 43, 1, 1 }, { 79, 1, 1 }, { 28, 1, 3 }, { 82, 0, 1 }, { 81, 0, 1 }, { 19, 1, 3 }, { 28, 2, 3 }, { 99, 0, 1 },
	{ 67, 1, 1 }, { 68, 1, 1 }, { 69, 1, 1 }, { 79, 2, 1 }, { 71, 1, 1 }, { 100, 0, 1 }, { 97, 0, 1 }, { 100, 1, 1 },
	{ 62, 0, 1 }, { 65, 1, 1 }, { 101, 0, 1 }, { 101, 1, 1 }, { 260, 0, 1 }, { 261, 0, 1 }, { 262, 0, 1 }, { 263, 0, 1 },
	{ 264, 0, 1 }, { 265, 0, 1 }, { 266, 0, 1 }, { 267, 0, 1 }, { 268, 0, 1 }, { 269, 0, 1 }, { 270, 0, 1 }, { 274, 0, 1 },
	{ 237, 1, 1 }, { 401, 0, 1 }, { 402, 0, 1 }, { 403, 0, 1 }, { 404, 0, 1 }, { 405, 0, 1 }, { 407, 0, 1 }, { 261, 1, 1 },
	{ 237, 2, 1 }, { 62, 2, 1 }, { 409, 0, 1 }, { 410, 0, 1 }, { 411, 0, 1 },
};

static const int deliriousWisps[] = { 0x1000e, 0x1000f, 0x10010, 0x10011 };

static void ReplaceDeliriumGraphics(Entity* entity)
{
	Entity_NPC::DeliriumReplaceGraphics(&entity->_sprite, entity->_type, entity->_variant, true);
}

static Entity_NPC* ToNPC(Entity* entity)
{
	return entity ? entity->ToNPC() : nullptr;
}

// Reimplementation of Delirious 1.7.9b. Boss health doesn't decay and they aren't persistent
static bool __stdcall asm_delirious_use(Entity_Player* player, bool addWisp)
{
	if (repentogonOptions.vfDeliriousBossRework) {
		return false;
	}

	RNG* rng = player->GetCollectibleRNG(COLLECTIBLE_DELIRIOUS);
	const DeliriousBoss& boss = deliriousBosses[rng->RandomInt(sizeof(deliriousBosses) / sizeof(deliriousBosses[0]))];

	std::vector<Entity*> spawned;
	for (unsigned int i = 0; i < boss.count; ++i) {
		const unsigned int seed = rng->Next();
		Vector buffer;
		Vector* position = g_Game->_room->FindFreePickupSpawnPosition(&buffer, player->GetPosition(), 40.0f, false, false, false);
		Entity* entity = g_Game->Spawn(boss.type, boss.variant, *position, Vector(0.0f, 0.0f), player, 0, seed, 0);

		EntityRef ref(player);
		entity->AddCharmed(ref, -1, false, false);
		((Entity_NPC*)entity)->SetCanShutDoors(false);
		Entity_NPC::DeliriumReplaceGraphics(&entity->_sprite, boss.type, boss.variant, true);
		spawned.push_back(entity);
	}

	for (Entity* entity : spawned) {
		entity->Update();
		entity->AddEntityFlags((unsigned int)FLAG_DONT_COUNT_BOSS_HP, 0);

		Entity* first = entity;
		while (first->GetParent()) {
			first = first->GetParent();
		}

		Entity_NPC* segment = ToNPC(first);
		Entity_NPC* previous = nullptr;
		while (segment) {
			if ((Entity*)segment == entity) {
				segment = ToNPC(segment->GetChild());
				if (segment == previous) {
					break;
				}
				continue;
			}

			ReplaceDeliriumGraphics(segment);
			previous = segment;
			segment = ToNPC(segment->GetChild());
		}
	}

	if (g_Game->_hallucinationTimer <= 0) {
		g_Game->ShowHallucination(25, 63);
	}

	if (player->HasCollectible(COLLECTIBLE_BOOK_OF_VIRTUES, false) && addWisp) {
		player->AddWisp((CollectibleType)deliriousWisps[rng->RandomInt(4)], player->GetPosition(), false, false);
	}

	return true;
}

// 1.9.7.4 made Delirious bosses persistent, replaced on reuse, with a new pool. 1.9.7.11 gave them fixed health, a 1 damage per hit cap and health decay.
static void vf_delirious_boss_rework()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_UseActiveItem_DeliriousUse);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::UseActiveItem Delirious at %p\n", addr);

	char* caseEnd = addr + 0x34 + *(int32_t*)(addr + 0x30);

	ASMPatch patch;
	patch.AddBytes(ByteBuffer().AddAny(addr + 0x19, 0x6)) // push dword ptr [ebp - 0x5f4] // Book of Virtues wisp flag
		.AddBytes("\x56") // push esi // player
		.AddInternalCall(asm_delirious_use)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, caseEnd)
		.AddBytes(ByteBuffer().AddAny(addr, 0xB)) // push 0x1fe ; lea ecx, [esi + 0x1760]
		.AddRelativeJump(addr + 0xB); // call GetCollectibleRNG
	sASMPatcher.PatchAt(addr, &patch);
}

static bool __stdcall asm_mars_dash_rework()
{
	return repentogonOptions.vfMarsDashRework;
}

// Reimplementation of the 1.7.9b Mars.
static bool __stdcall asm_mars_dash_start(Entity_Player* player)
{
	if (repentogonOptions.vfMarsDashRework) {
		return false;
	}

	static const Vector directions[] = { Vector(-1.0f, 0.0f), Vector(1.0f, 0.0f), Vector(0.0f, -1.0f), Vector(0.0f, 1.0f) };
	Vector direction = directions[player->_marsMoveDirection];
	if (Room::IsMirrorWorld()) {
		direction.x = -direction.x;
	}

	player->_temporaryeffects.AddCollectibleEffect(COLLECTIBLE_MARS, false, 1);
	player->_marsCooldown = 90;
	player->_velocity.x += direction.x * 4.0f * player->_speedMultiplier;
	player->_velocity.y += direction.y * 4.0f * player->_speedMultiplier;
	player->_hitList.clear();
	Manager::PlaySound(119, 1.0f, 2, false, 1.0f);
	player->RemoveCostume(g_Manager->GetItemConfig()->GetNullItem(58));

	return true;
}

// 1.9.7.11 reworked Mars. It no longer passes through enemies, and every impact spawns a ring of fire.
// It also grants 30 i-frames.
static void vf_mars_dash_rework()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_control_movement_MarsDashStart);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::control_movement Mars dash start at %p\n", addr);

	char* noDash = addr + *(int8_t*)(addr - 0x1);

	ASMPatch startPatch;
	startPatch.AddBytes("\x57") // push edi // player
		.AddInternalCall(asm_mars_dash_start)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, noDash)
		.AddBytes(ByteBuffer().AddAny(addr, 0x9)) // push 1 ; push 0 ; push COLLECTIBLE_MARS
		.AddRelativeJump(addr + 0x9); // lea ecx, [edi + 0x1500]
	sASMPatcher.PatchAt(addr, &startPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_update_effects_MarsDeferredDashStart);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::update_effects Mars deferred dash start at %p\n", addr);

	char* dashFrame = addr + 0x12 + *(int32_t*)(addr + 0xE);

	ASMPatch deferredPatch;
	deferredPatch.AddInternalCall(asm_mars_dash_rework)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, dashFrame)
		.AddBytes(ByteBuffer().AddAny(addr, 0xC)) // mov eax, [edi + 0x1e74] ; cmp eax, [edi + 0x1e70]
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, dashFrame)
		.AddRelativeJump(addr + 0x12); // mov eax, [edi + 0x1e78]
	sASMPatcher.PatchAt(addr, &deferredPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_update_effects_MarsDashEnd);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::update_effects Mars dash end at %p\n", addr);

	char* clearDirection = addr + 0x8 + *(int8_t*)(addr + 0x7);
	char* cooldownTick = clearDirection + 0xA; // after mov dword ptr [edi + 0x1e78], -1

	ASMPatch endPatch;
	endPatch.AddInternalCall(asm_mars_dash_rework)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, cooldownTick)
		.AddBytes("\x80\xBF").AddBytes(ByteBuffer().AddAny(addr + 0x2, 0x4)).AddZeroes(1) // cmp byte ptr [edi + 0x1e7c], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, clearDirection)
		.AddRelativeJump(addr + 0x8); // push 0x10
	sASMPatcher.PatchAt(addr, &endPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_update_effects_MarsWallImpact);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::update_effects Mars wall impact at %p\n", addr);

	ASMPatch wallPatch;
	wallPatch.AddInternalCall(asm_mars_dash_rework)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, addr + 0x11) // push -1 ; push COLLECTIBLE_PONY
		.AddBytes(ByteBuffer().AddAny(addr, 0xC)) // mov ecx, edi ; mov dword ptr [edi + 0x1e78], -1
		.AddRelativeJump(addr + 0xC); // call MarsImpact
	sASMPatcher.PatchAt(addr, &wallPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_update_effects_MarsDashBlink);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::update_effects Mars dash blink at %p\n", addr);

	char* addBlink = addr + 0x8 + *(int8_t*)(addr + 0x7);

	ASMPatch blinkPatch;
	blinkPatch.AddInternalCall(asm_mars_dash_rework)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, addBlink)
		.AddBytes(ByteBuffer().AddAny(addr, 0x6)) // cmp esi, COLLECTIBLE_MARS
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, addBlink)
		.AddRelativeJump(addr + 0x8); // cmp byte ptr [edi + 0x1e7c], 0
	sASMPatcher.PatchAt(addr, &blinkPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_handle_collision_MarsEnemyImpact);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::handle_collision Mars enemy impact at %p\n", addr);

	char* noEnemyImpact = addr + 0x18 + *(int32_t*)(addr + 0x14);

	ASMPatch enemyPatch;
	enemyPatch.AddInternalCall(asm_mars_dash_rework)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, noEnemyImpact)
		.AddBytes(ByteBuffer().AddAny(addr, 0xB)) // push COLLECTIBLE_MARS ; lea ecx, [esi + 0x1500]
		.AddRelativeJump(addr + 0xB); // call HasCollectibleEffect
	sASMPatcher.PatchAt(addr, &enemyPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_Update_MarsMegaSatanImpact);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::Update Mars Mega Satan barrier impact at %p\n", addr);

	char* noBarrierImpact = addr + 0x18 + *(int8_t*)(addr + 0x17);

	ASMPatch barrierPatch;
	barrierPatch.AddBytes(ByteBuffer().AddAny(addr + 0x7, 0xA)) // mov dword ptr [edi + 0x340], 320.0
		.AddInternalCall(asm_mars_dash_rework)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, noBarrierImpact)
		.AddBytes(ByteBuffer().AddAny(addr, 0x7)) // push COLLECTIBLE_MARS ; mov ecx, esi
		.AddRelativeJump(addr + 0x11); // call HasCollectibleEffect
	sASMPatcher.PatchAt(addr, &barrierPatch);
}

static void __stdcall asm_jar_of_wisps_initial_var_data(int* varData)
{
	const int minimum = repentogonOptions.vfJarOfWispsRework ? 2 : 1;
	if (*varData < minimum) {
		*varData = minimum;
	}
}

static ItemConfig_Item* __stdcall asm_jar_of_wisps_wisp_item(Entity_Player* player)
{
	if (repentogonOptions.vfJarOfWispsRework) {
		return nullptr;
	}

	ItemConfig* config = g_Manager->GetItemConfig();
	RNG* rng = player->GetCollectibleRNG(COLLECTIBLE_JAR_OF_WISPS);
	const int id = rng->RandomInt(config->GetCollectibles()->size() - 1) + 1;

	ItemConfig_Item* item = config->GetCollectible(id);
	if (!item || !ItemConfig::IsValidCollectible(id) || item->type != 3) { // ITEM_ACTIVE
		item = config->GetCollectible(COLLECTIBLE_BOOK_OF_VIRTUES);
	}

	return item;
}

// 1.9.7.11 makes the first Jar of Wisps use grant two wisps,
// and rolls a special wisp 67% of the time.
static void vf_jar_of_wisps_rework()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_AddCollectible_JarOfWispsInitialVarData);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::AddCollectible Jar of Wisps initial varData at %p\n", addr);

	char* caseEnd = addr + 0xE + *(int32_t*)(addr + 0xA);

	ASMPatch varDataPatch;
	varDataPatch.Push(ASMPatch::Registers::EAX)
		.Push(ASMPatch::Registers::ECX)
		.Push(ASMPatch::Registers::EDX)
		.AddBytes("\x8D\x8C\x30").AddBytes(ByteBuffer().AddAny(addr + 0x3, 0x4)) // lea ecx, [eax + esi + 0x1590] // varData
		.Push(ASMPatch::Registers::ECX) // varData
		.AddInternalCall(asm_jar_of_wisps_initial_var_data)
		.Pop(ASMPatch::Registers::EDX)
		.Pop(ASMPatch::Registers::ECX)
		.Pop(ASMPatch::Registers::EAX)
		.AddRelativeJump(caseEnd);
	sASMPatcher.PatchAt(addr, &varDataPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_UseActiveItem_JarOfWispsWispItem);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::UseActiveItem Jar of Wisps wisp item at %p\n", addr);

	ASMPatch wispPatch;
	wispPatch.Push(ASMPatch::Registers::EAX) // player + 0x1760
		.Push(ASMPatch::Registers::ESI) // player
		.AddInternalCall(asm_jar_of_wisps_wisp_item)
		.AddBytes("\x85\xC0") // test eax, eax
		.Pop(ASMPatch::Registers::ECX) // player + 0x1760
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, addr + 0xAA)
		.AddBytes("\x8B\xC1") // mov eax, ecx
		.AddBytes(ByteBuffer().AddAny(addr, 0x7)) // push COLLECTIBLE_JAR_OF_WISPS ; mov ecx, eax
		.AddRelativeJump(addr + 0x7); // call GetCollectibleRNG
	sASMPatcher.PatchAt(addr, &wispPatch);
}

static bool __stdcall asm_glitched_crown_pause_cycle()
{
	return repentogonOptions.vfGlitchedCrownPauseCycle;
}

// 1.9.7.11 keeps Glitched Crown items cycling while the game is paused.
static void vf_glitched_crown_pause_cycle()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::PauseScreen_Update_GlitchedCrownCycle);
	ZHL::Log("[REPENTOGON] Patching PauseScreen::Update Glitched Crown cycle at %p\n", addr);

	// push 1 ; lea ecx, [edx + 0x1baa8] ; push ecx ; push COLLECTIBLE_GLITCHED_CROWN ; call FirstCollectibleOwner ; test eax, eax ; jz skip
	char* skip = addr + 0x17 + *(int8_t*)(addr + 0x16);

	ASMPatch patch;
	patch.Push(ASMPatch::Registers::EDX) // game
		.AddInternalCall(asm_glitched_crown_pause_cycle)
		.Pop(ASMPatch::Registers::EDX)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, skip)
		.AddBytes(ByteBuffer().AddAny(addr, 0x8)) // push 1 ; lea ecx, [edx + 0x1baa8] // player manager
		.AddRelativeJump(addr + 0x8); // push ecx
	sASMPatcher.PatchAt(addr, &patch);
}

static bool __stdcall asm_abyss_rework()
{
	return VanillaAbyssRework();
}

static bool __stdcall asm_abyss_locust_hit(Entity_Familiar* familiar, Entity* collider)
{
	return VanillaAbyssLocustHit(familiar, collider);
}

static bool __stdcall asm_abyss_use(Entity_Player* player)
{
	return VanillaAbyssUse(player);
}

// 1.9.7.4 reworked Abyss. Many more items have unique locusts, and they're sized by quality.
static void vf_abyss_rework()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_HandleCollision_AbyssLocustHit);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::HandleCollision Abyss locust hit at %p\n", addr);

	// cmp dword ptr [edi + 0x2c], 0xe7 ; jnz notLocust
	char* notLocust = addr + 0xD + *(int32_t*)(addr + 0x9);

	ASMPatch hitPatch;
	hitPatch.AddBytes(ByteBuffer().AddAny(addr, 0x7)) // cmp dword ptr [edi + 0x2c], FAMILIAR_ABYSS_LOCUST
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, notLocust)
		.Push(ASMPatch::Registers::ESI) // collider
		.Push(ASMPatch::Registers::EDI) // familiar
		.AddInternalCall(asm_abyss_locust_hit)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, notLocust)
		.AddRelativeJump(addr + 0xD); // cmp dword ptr [edi + 0xd88], -1
	sASMPatcher.PatchAt(addr, &hitPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_HandleCollision_AbyssLocustSkatole);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::HandleCollision Abyss locust Skatole check at %p\n", addr);

	// cmp eax, 0xe7 ; jz noCollision
	char* noCollision = addr + 0xB + *(int32_t*)(addr + 0x7);

	ASMPatch skatolePatch;
	skatolePatch.AddBytes(ByteBuffer().AddAny(addr, 0x5)) // cmp eax, FAMILIAR_ABYSS_LOCUST
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, addr + 0xB)
		.Push(ASMPatch::Registers::ECX)
		.Push(ASMPatch::Registers::EDX)
		.AddInternalCall(asm_abyss_rework)
		.Pop(ASMPatch::Registers::EDX)
		.Pop(ASMPatch::Registers::ECX)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, noCollision)
		.AddRelativeJump(addr + 0xB); // mov eax, [ebp - 0xb4]
	sASMPatcher.PatchAt(addr, &skatolePatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_HandleCollision_AbyssLocustProjectile);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::HandleCollision Abyss locust projectile block at %p\n", addr);

	// cmp dword ptr [edi + 0x2c], 0xe7 ; jnz killProjectile
	char* killProjectile = addr + 0xD + *(int32_t*)(addr + 0x9);

	ASMPatch projectilePatch;
	projectilePatch.AddBytes(ByteBuffer().AddAny(addr, 0x7)) // cmp dword ptr [edi + 0x2c], FAMILIAR_ABYSS_LOCUST
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, killProjectile)
		.Push(ASMPatch::Registers::ECX)
		.Push(ASMPatch::Registers::EDX)
		.AddInternalCall(asm_abyss_rework)
		.Pop(ASMPatch::Registers::EDX)
		.Pop(ASMPatch::Registers::ECX)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, killProjectile)
		.AddRelativeJump(addr + 0xD); // push TEAR_SHIELDED
	sASMPatcher.PatchAt(addr, &projectilePatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_Init_AbyssLocustHungry);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::Init Abyss locust hungry sheet at %p\n", addr);

	char* notHungry = addr + 0xD + *(int32_t*)(addr + 0x9);

	ASMPatch hungryPatch;
	hungryPatch.Push(ASMPatch::Registers::ECX)
		.Push(ASMPatch::Registers::EDX)
		.Push(ASMPatch::Registers::EAX) // locust config
		.AddInternalCall(asm_abyss_rework)
		.AddBytes("\x84\xC0") // test al, al
		.Pop(ASMPatch::Registers::EAX)
		.Pop(ASMPatch::Registers::EDX)
		.Pop(ASMPatch::Registers::ECX)
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, notHungry)
		.AddBytes(ByteBuffer().AddAny(addr, 0x7)) // test dword ptr [eax + 0x18], 0x40000
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, notHungry)
		.AddRelativeJump(addr + 0xD); // mov eax, [g_Manager]
	sASMPatcher.PatchAt(addr, &hungryPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_Update_AbyssLocustQualityScale);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::Update Abyss locust quality scale at %p\n", addr);

	// cmp eax, 0xe7 ; jnz setScale // xmm1 = xmm2 = 1.0 here
	char* setScale = addr + 0x7 + *(int8_t*)(addr + 0x6);

	ASMPatch scalePatch;
	scalePatch.AddBytes(ByteBuffer().AddAny(addr, 0x5)) // cmp eax, FAMILIAR_ABYSS_LOCUST
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, setScale)
		.AddBytes("\x83\xEC\x08") // sub esp, 8
		.AddBytes("\xF3\x0F\x11\x0C\x24") // movss [esp], xmm1
		.AddBytes("\xF3\x0F\x11\x54\x24\x04") // movss [esp + 4], xmm2
		.AddInternalCall(asm_abyss_rework)
		.AddBytes("\xF3\x0F\x10\x0C\x24") // movss xmm1, [esp]
		.AddBytes("\xF3\x0F\x10\x54\x24\x04") // movss xmm2, [esp + 4]
		.AddBytes("\x8D\x64\x24\x08") // lea esp, [esp + 8]
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, setScale)
		.AddRelativeJump(addr + 0x7); // push 0
	sASMPatcher.PatchAt(addr, &scalePatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPickup_HandleCollision_AbyssLocustHunger);
	ZHL::Log("[REPENTOGON] Patching Entity_Pickup::HandleCollision Abyss locust hunger at %p\n", addr);

	// cmp dword ptr [ecx + 0x2c], 0xe7 ; jnz noFamiliarPickup
	char* noFamiliarPickup = addr + 0xD + *(int32_t*)(addr + 0x9);

	ASMPatch hungerPatch;
	hungerPatch.AddBytes(ByteBuffer().AddAny(addr, 0x7)) // cmp dword ptr [ecx + 0x2c], FAMILIAR_ABYSS_LOCUST
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, noFamiliarPickup)
		.Push(ASMPatch::Registers::ECX)
		.Push(ASMPatch::Registers::EDX)
		.AddInternalCall(asm_abyss_rework)
		.Pop(ASMPatch::Registers::EDX)
		.Pop(ASMPatch::Registers::ECX)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, noFamiliarPickup)
		.AddRelativeJump(addr + 0xD); // call
	sASMPatcher.PatchAt(addr, &hungerPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_GetMultiplier_AbyssLocustHiveMind);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::GetMultiplier Abyss locust Hive Mind at %p\n", addr);

	// cmp edi, 0xe7 ; jz boosted
	char* boosted = addr + 0x8 + *(int8_t*)(addr + 0x7);

	ASMPatch hiveMindPatch;
	hiveMindPatch.AddBytes(ByteBuffer().AddAny(addr, 0x6)) // cmp edi, FAMILIAR_ABYSS_LOCUST
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, addr + 0x8)
		.Push(ASMPatch::Registers::ECX)
		.Push(ASMPatch::Registers::EDX)
		.AddInternalCall(asm_abyss_rework)
		.Pop(ASMPatch::Registers::EDX)
		.Pop(ASMPatch::Registers::ECX)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, boosted)
		.AddRelativeJump(addr + 0x8); // movss xmm0, 1.0
	sASMPatcher.PatchAt(addr, &hiveMindPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_UseActiveItem_AbyssUse);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::UseActiveItem Abyss use at %p\n", addr);

	// mov edi, [ebp - 0x5c4] ; cmp dword ptr [edi + 0x2c], 0 ; jnz notMainPlayer
	char* notMainPlayer = addr + 0x10 + *(int32_t*)(addr + 0xC);
	char* caseEnd = notMainPlayer - 0x6; // mov esi, [ebp - 0x5d8]
	if (*(uint16_t*)caseEnd != 0xB58B) {
		ZHL::Log("[REPENTOGON] Unexpected Abyss case end at %p, skipping the Abyss use patch\n", caseEnd);
		return;
	}

	ASMPatch usePatch;
	usePatch.AddBytes(ByteBuffer().AddAny(addr, 0x6)) // mov edi, [ebp - 0x5c4] // player
		.Push(ASMPatch::Registers::EDI) // player
		.AddInternalCall(asm_abyss_use)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, caseEnd)
		.AddBytes(ByteBuffer().AddAny(addr + 0x6, 0x4)) // cmp dword ptr [edi + 0x2c], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, notMainPlayer)
		.AddRelativeJump(addr + 0x10); // mov ecx, [edi + 0x17b4]
	sASMPatcher.PatchAt(addr, &usePatch);
}

// Reimplementation of the 1.7.9b Mega Bean.
static bool __stdcall asm_mega_bean_use(Entity_Player* player, unsigned int seed)
{
	if (repentogonOptions.vfMegaBeanRework) {
		return false;
	}

	Entity* entity = g_Game->Spawn(ENTITY_EFFECT, 72, player->_pos, Vector(0.0f, 0.0f), player, 0, seed, 0); // EFFECT_SHOCKWAVE_DIRECTIONAL
	if (Entity_Effect* effect = entity ? entity->ToEffect() : nullptr) {
		effect->SetParent(player);

		const Vector& velocity = player->_velocity;
		float rotation;
		if (velocity.x * velocity.x + velocity.y * velocity.y > 0.01f) {
			rotation = atan2f(velocity.y, velocity.x) * (180.0f / 3.14159265f);
		}
		else {
			rotation = (float)player->_headDirection * 90.0f + 180.0f;
			if (fabsf(rotation) > 360.0f) {
				rotation = fmodf(rotation, 360.0f);
			}
			if (rotation > 180.0f) {
				rotation -= 360.0f;
			}
			else if (rotation < -180.0f) {
				rotation += 360.0f;
			}
		}
		effect->_rotation = rotation;
	}

	EntityList_EL* entities = g_Game->_room->GetEntityList()->GetUpdateEL();
	for (unsigned int i = 0; i < entities->_size; ++i) {
		Entity* target = entities->_data[i];
		if (target->IsVulnerableEnemy(nullptr)) {
			EntityRef ref(player);
			target->AddFreeze(ref, -50, false);
		}
	}

	return true;
}

static void vf_mega_bean_rework()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_UseActiveItem_MegaBeanSweep);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::UseActiveItem Mega Bean at %p\n", addr);

	char* virtuesCheck = addr + 0x43; // push 0 ; push 0x248 ; HasCollectible(Book of Virtues)

	ASMPatch patch;
	patch.Push(ASMPatch::Registers::EAX) // seed, restored for the Rep+ path
		.Push(ASMPatch::Registers::EAX) // seed
		.Push(ASMPatch::Registers::EDI) // player
		.AddInternalCall(asm_mega_bean_use)
		.AddBytes("\x84\xC0") // test al, al
		.Pop(ASMPatch::Registers::EAX)
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, virtuesCheck)
		.AddBytes(ByteBuffer().AddAny(addr, 0x6)) // mov ecx, [g_Game]
		.AddRelativeJump(addr + 0x6);
	sASMPatcher.PatchAt(addr, &patch);
}

// ASM patch out the double tap for Lil Portal if the rework is off.
static void vf_lil_portal_rework()
{
	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfLilPortalRework;
	optionAddress.AddAny(&option, sizeof(option));

	char* checkAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_control_shooting_LilPortalDoubleTapCheck);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::control_shooting Lil Portal double tap check at %p\n", checkAddr);

	char* noDoubleTapItem = checkAddr + 0x16 + *(int32_t*)(checkAddr + 0x12); // je rel32 after test al, al

	ASMPatch checkPatch;
	checkPatch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JE, noDoubleTapItem)
		.AddBytes(ByteBuffer().AddAny(checkAddr, 0x7)) // push 0 ; push 0x2a9
		.AddRelativeJump(checkAddr + 0x7);
	sASMPatcher.PatchAt(checkAddr, &checkPatch);

	char* indexAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_control_shooting_DoubleTapLaunchIndex);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::control_shooting double tap launch index at %p\n", indexAddr);

	ByteBuffer storeIndex = ByteBuffer().AddAny(indexAddr, 0x6); // mov [ebp - x], eax

	ASMPatch indexPatch;
	indexPatch.AddBytes(storeIndex)
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNE, indexAddr + 0x6)
		.AddBytes("\xB8\x01").AddZeroes(3) // mov eax, 1
		.AddBytes(storeIndex)
		.AddRelativeJump(indexAddr + 0x6);
	sASMPatcher.PatchAt(indexAddr, &indexPatch);
}

static void __stdcall asm_star_of_bethlehem_player_in_aura(Entity_Player* player)
{
	if (!repentogonOptions.vfStarOfBethlehemHallowedGroundBoost) {
		++player->_starOfBethlehemAuraCount;
	}
}

// 1.9.7.11 makes Star of Bethlehem's aura only give the Hallowed Ground boost (Repentance also granted a 1.5x damage multiplier).
static void vf_star_of_bethlehem_hallowed_ground_boost()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_ai_star_of_bethlehem_PlayerInAura);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::ai_star_of_bethlehem player aura at %p\n", addr);

	ASMPatch patch;
	patch.Push(ASMPatch::Registers::ECX) // player
		.Push(ASMPatch::Registers::ECX)
		.AddInternalCall(asm_star_of_bethlehem_player_in_aura)
		.Pop(ASMPatch::Registers::ECX)
		.AddBytes(ByteBuffer().AddAny(addr, 0xb)) // mov esi, dword ptr [ecx + 0x1d7c] ; mov edx, 4
		.AddRelativeJump(addr + 0xb); // lea eax, [esi + 2]
	sASMPatcher.PatchAt(addr, &patch);
}

static bool __stdcall asm_wisp_is_temporary(int subtype)
{
	if (subtype == COLLECTIBLE_BEAN || subtype == COLLECTIBLE_KIDNEY_BEAN) {
		return repentogonOptions.vfBeanWispsExpire;
	}

	return true;
}

// 1.9.7.11 makes wisps from The Bean and Kidney Bean temporary, so they are removed when leaving the room.
static void vf_bean_wisps_expire()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_wisp_init_SetTemporary);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::wisp_init temporary wisp flag at %p\n", addr);

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch patch;
	patch.PreserveRegisters(savedRegisters)
		.Push(ASMPatch::Registers::ESI) // subtype
		.AddInternalCall(asm_wisp_is_temporary)
		.AddBytes("\x84\xC0") // test al, al
		.RestoreRegisters(savedRegisters)
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, addr + 0x7) // cmp esi, 0x2c8
		.AddBytes(ByteBuffer().AddAny(addr, 0x7)) // mov byte ptr [edi + 0xd76], 1
		.AddRelativeJump(addr + 0x7);
	sASMPatcher.PatchAt(addr, &patch);
}

static bool __stdcall asm_enemy_spawn_indicators_enabled()
{
	return repentogonOptions.vfEnemySpawnIndicators;
}

static void vf_enemy_spawn_indicators()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::Room_SpawnGreedModeWave_EnemyIndicatorField);
	ZHL::Log("[REPENTOGON] Patching Room::SpawnGreedModeWave spawn indicator field at %p\n", addr);

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch patch;
	patch.PreserveRegisters(savedRegisters)
		.AddInternalCall(asm_enemy_spawn_indicators_enabled)
		.AddBytes("\x84\xC0") // test al, al
		.RestoreRegisters(savedRegisters)
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, addr + 0xa) // mov edx, [ebp-0x4c]
		.AddBytes(ByteBuffer().AddAny(addr, 0xa)) // mov dword ptr [ecx + 0x354], 0x3e9
		.AddRelativeJump(addr + 0xa);
	sASMPatcher.PatchAt(addr, &patch);

	struct WaveSoundSite { const char* definition; const char* name; bool skipFartCheck; };
	const WaveSoundSite waveSoundSites[] = {
		{ &AsmDefinitions::Ambush_SpawnWave_EnemySpawnSound, "Ambush::SpawnWave", false },
		{ &AsmDefinitions::Ambush_SpawnBossrushWave_EnemySpawnSound, "Ambush::SpawnBossrushWave", false },
		{ &AsmDefinitions::Room_SpawnGreedModeWave_EnemySpawnSound, "Room::SpawnGreedModeWave", true },
		{ &AsmDefinitions::EntityNPC_Gideon_SpawnNextWave_EnemySpawnSound, "Entity_NPC_Gideon::SpawnNextWave", false },
	};
	for (const WaveSoundSite& site : waveSoundSites) {
		char* soundAddr = (char*)sASMDefinitionHolder->GetDefinition(site.definition);
		ZHL::Log("[REPENTOGON] Patching %s spawn sound at %p\n", site.name, soundAddr);

		char oldSound[] = { '\xC7', '\x45', soundAddr[2], '\x09', '\x01', '\x00', '\x00' }; // mov dword ptr [ebp + x], 265
		ASMPatch::SavedRegisters soundRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
		ASMPatch soundPatch;
		soundPatch.AddBytes(ByteBuffer().AddAny(soundAddr, 0x7)) // mov dword ptr [ebp + x], 0x367
			.PreserveRegisters(soundRegisters)
			.AddInternalCall(asm_enemy_spawn_indicators_enabled)
			.AddBytes("\x84\xC0") // test al, al
			.RestoreRegisters(soundRegisters)
			.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, soundAddr + 0x7) // call Manager::ProcessFartSoundsSeed
			.AddBytes(ByteBuffer().AddAny(oldSound, sizeof(oldSound)))
			.AddRelativeJump(soundAddr + (site.skipFartCheck ? 0xc : 0x7));
		sASMPatcher.PatchAt(soundAddr, &soundPatch);
	}
}

static bool __stdcall asm_slot_player_has_golden_pickup(Entity_Player* player, bool bomb)
{
	if (!repentogonOptions.vfGoldenKeyBombBeggarPayment) {
		return false;
	}

	return bomb ? player->_hasGoldenBomb : player->_hasGoldenKey;
}

// 1.9.7.11 lets a Golden Key pay the Key Master and a Golden Bomb pay the Bomb Bum, using it up for a guaranteed item.
// In 1.7.9b both only took regular keys/bombs and always rolled their prize, so when off the golden checks read false.
static void vf_golden_key_bomb_beggar_payment()
{
	struct GoldenCheckSite { const char* definition; const char* name; bool bomb; };
	const GoldenCheckSite sites[] = {
		{ &AsmDefinitions::EntitySlot_HandleCollision_KeyMasterGoldenKeyPay, "Key Master payment", false },
		{ &AsmDefinitions::EntitySlot_HandleCollision_BombBumGoldenBombPay, "Bomb Bum payment", true },
		{ &AsmDefinitions::EntitySlot_HandleCollision_KeyMasterGoldenKeyPrize, "Key Master prize", false },
		{ &AsmDefinitions::EntitySlot_HandleCollision_BombBumGoldenBombPrize, "Bomb Bum prize", true },
	};
	for (const GoldenCheckSite& site : sites) {
		char* addr = (char*)sASMDefinitionHolder->GetDefinition(site.definition);
		ZHL::Log("[REPENTOGON] Patching Entity_Slot::HandleCollision %s golden check at %p\n", site.name, addr);

		// cmp byte ptr [ebx + 0x1360/0x1361], 0 ; jcc target (near 0F 8x rel32 or short 7x rel8)
		ASMPatcher::CondJumps cond;
		char* target;
		char* resume;
		if ((unsigned char)addr[0x7] == 0x0F) {
			cond = (unsigned char)addr[0x8] == 0x85 ? ASMPatcher::CondJumps::JNZ : ASMPatcher::CondJumps::JZ;
			resume = addr + 0xd;
			target = resume + *(int32_t*)(addr + 0x9);
		}
		else {
			cond = (unsigned char)addr[0x7] == 0x75 ? ASMPatcher::CondJumps::JNZ : ASMPatcher::CondJumps::JZ;
			resume = addr + 0x9;
			target = resume + *(int8_t*)(addr + 0x8);
		}

		ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
		ASMPatch patch;
		patch.PreserveRegisters(savedRegisters)
			.Push((int32_t)site.bomb)
			.Push(ASMPatch::Registers::EBX) // player
			.AddInternalCall(asm_slot_player_has_golden_pickup)
			.AddBytes("\x84\xC0") // test al, al
			.RestoreRegisters(savedRegisters)
			.AddConditionalRelativeJump(cond, target)
			.AddRelativeJump(resume);
		sASMPatcher.PatchAt(addr, &patch);
	}
}

static int __stdcall asm_ludovico_shot_speed_count(int count)
{
	return repentogonOptions.vfLudovicoShotSpeed ? count : 0;
}

// 1.9.7.11 adds 0.2 shot speed per copy of The Ludovico Technique.
static void vf_ludovico_shot_speed()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_EvaluateItems_LudovicoShotSpeed);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::EvaluateItems Ludovico shot speed at %p\n", addr);

	ASMPatch patch;
	patch.Push(ASMPatch::Registers::ECX)
		.Push(ASMPatch::Registers::EDX)
		.Push(ASMPatch::Registers::EAX) // Ludovico count
		.AddInternalCall(asm_ludovico_shot_speed_count)
		.Pop(ASMPatch::Registers::EDX)
		.Pop(ASMPatch::Registers::ECX)
		.AddBytes(ByteBuffer().AddAny(addr, 0x7)) // movd xmm3, eax ; cvtdq2ps xmm3, xmm3
		.AddRelativeJump(addr + 0x7); // movss xmm2, dword ptr [0.2]
	sASMPatcher.PatchAt(addr, &patch);
}

static bool __stdcall asm_clicker_removal_roll()
{
	return repentogonOptions.vfClickerStartingItems;
}

// 1.9.7.11 gives Clicker a 50% chance to skip removing the most recent item.
static void vf_clicker_removal_roll()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_UseActiveItem_ClickerRemovalRoll);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::UseActiveItem Clicker removal roll at %p\n", addr);

	// push 2 ; push COLLECTIBLE_CLICKER ; lea ecx, [edi + 0x1760] ; call GetCollectibleRNG ; mov ecx, eax ;
	// call RandomInt ; test eax, eax ; jnz skipRemoval ; add esi, -1 // removal
	char* removal = addr + 0x21;

	ASMPatch patch;
	patch.Push(ASMPatch::Registers::ECX)
		.Push(ASMPatch::Registers::EDX)
		.AddInternalCall(asm_clicker_removal_roll)
		.Pop(ASMPatch::Registers::EDX)
		.Pop(ASMPatch::Registers::ECX)
		.AddBytes("\x84\xC0") // test al, al
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, removal)
		.AddBytes(ByteBuffer().AddAny(addr, 0xD)) // push 2 ; push COLLECTIBLE_CLICKER ; lea ecx, [edi + 0x1760]
		.AddRelativeJump(addr + 0xD); // call GetCollectibleRNG
	sASMPatcher.PatchAt(addr, &patch);
}

static void __stdcall asm_lazarus_revive_anemic(Entity_Player* player)
{
	if (!repentogonOptions.vfClickerStartingItems && player->_collectibleCounts[COLLECTIBLE_ANEMIC] <= 0) {
		player->AddCollectible(COLLECTIBLE_ANEMIC, 0, true, 0, 0, 0);
	}
}

// 1.7.9b gave Lazarus a real Anemic right after reviving as Lazarus Risen.
static void vf_lazarus_revive_anemic()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_ReviveFromCollectible_LazarusAnemic);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::ReviveFromCollectible Lazarus Anemic at %p\n", addr);

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch patch;
	patch.PreserveRegisters(savedRegisters)
		.Push(ASMPatch::Registers::EBX) // player
		.AddInternalCall(asm_lazarus_revive_anemic)
		.RestoreRegisters(savedRegisters)
		.AddBytes(ByteBuffer().AddAny(addr, 0x6)) // mov ecx, dword ptr [eax + 0x2a24c]
		.AddRelativeJump(addr + 0x6);
	sASMPatcher.PatchAt(addr, &patch);
}

// 1.9.7.9 adds the shop to Card Reading's candidate destinations.
static void vf_card_reading_shop_portal()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::Room_Init_CardReadingShopPortal);
	ZHL::Log("[REPENTOGON] Patching Room::Init Card Reading shop portal at %p\n", addr);

	char* skip = addr + 0xE + *(int8_t*)(addr + 0xD);

	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfCardReadingShopPortal;
	optionAddress.AddAny(&option, sizeof(option));

	ASMPatch patch;
	patch.AddBytes(ByteBuffer().AddAny(addr, 0xA)) // mov dword ptr [ebp - x], 2
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1)
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, addr + 0xA) // test al, 0x4
		.AddRelativeJump(skip);
	sASMPatcher.PatchAt(addr, &patch);
}

static void __stdcall asm_restock_machine_explosion_timer(Entity_Slot* slot)
{
	slot->_triggerTimer = 0;
	if (!repentogonOptions.vfRestockMachineSingleRestock && slot->_dropRNG.RandomInt(3) != 0) {
		slot->_triggerTimer = slot->_dropRNG.RandomInt(7) + 7;
	}
}

// 1.9.7.9 stops a blown-up Shop Restock Machine from arming its second restock timer.
static void vf_restock_machine_single_restock()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntitySlot_TakeDamage_RestockMachineExplosionTimer);
	ZHL::Log("[REPENTOGON] Patching Entity_Slot::TakeDamage Shop Restock Machine explosion timer at %p\n", addr);

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch patch;
	patch.PreserveRegisters(savedRegisters)
		.Push(ASMPatch::Registers::EBX) // slot
		.AddInternalCall(asm_restock_machine_explosion_timer)
		.RestoreRegisters(savedRegisters)
		.AddRelativeJump(addr + 0xA); // call genrand_int32
	sASMPatcher.PatchAt(addr, &patch);
}

// 1.9.7.9 lowers the number of times Eden's Blessing can stack items from 10 to 2.
static void vf_edens_blessing_item_cap()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_InitPostLevelInitStats_EdensBlessingItemCap);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::InitPostLevelInitStats Eden's Blessing item cap at %p\n", addr);

	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfEdensBlessingItemCap;
	optionAddress.AddAny(&option, sizeof(option));

	ASMPatch patch;
	patch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddBytes("\x75\x05") // jnz +5
		.AddBytes("\xB9\x0A").AddZeroes(3) // mov ecx, 10
		.AddBytes(ByteBuffer().AddAny(addr, 0x5)) // cmp eax, ecx; cmova eax, ecx
		.AddRelativeJump(addr + 0x5);
	sASMPatcher.PatchAt(addr, &patch);
}

static void __stdcall asm_berkano_use(Entity_Player* player)
{
	VanillaBerkanoUse(player);
}

// 1.9.7.9 makes Berkano spawn three random Abyss locusts for the room (snore)
static void vf_berkano_abyss_locusts()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_UseCard_BerkanoLocusts);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::UseCard Berkano locusts at %p\n", addr);

	char* caseEnd = addr + 0x3A; // push esi; push 4; push 0x1a (shared card tail, esi = 0)

	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfBerkanoAbyssLocusts;
	optionAddress.AddAny(&option, sizeof(option));

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch patch;
	patch.AddBytes(ByteBuffer().AddAny(addr, 0x5)) // mov esi, 3
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, addr + 0x5) // call genrand_int32
		.PreserveRegisters(savedRegisters)
		.Push(ASMPatch::Registers::EDI) // player
		.AddInternalCall(asm_berkano_use)
		.RestoreRegisters(savedRegisters)
		.AddBytes("\x31\xF6") // xor esi, esi
		.AddRelativeJump(caseEnd);
	sASMPatcher.PatchAt(addr, &patch);
}

// 1.9.7.7 opens a Void portal after Mother provided she has been killed at least once.
static void vf_mother_void_portal()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::Room_SpawnClearAward_MotherVoidPortal);
	ZHL::Log("[REPENTOGON] Patching Room::SpawnClearAward Mother Void portal at %p\n", addr);

	char* skip = addr + 0x12 + *(int32_t*)(addr + 0xE);

	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfMotherVoidPortal;
	optionAddress.AddAny(&option, sizeof(option));

	ASMPatch patch;
	patch.AddBytes(ByteBuffer().AddAny(addr, 0x5)) // mov eax, [g_Manager]
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, addr + 0x5) // cmp dword ptr [eax + x], 1 (Mother kills)
		.AddRelativeJump(skip);
	sASMPatcher.PatchAt(addr, &patch);
}

static void __stdcall asm_tammys_head_pickup_animation(Entity_Player* player)
{
	player->AnimateCollectible(COLLECTIBLE_TAMMYS_HEAD, "Pickup", "PlayerPickupSparkle");
}

// 1.9.7.4 removes the item pickup animation Tammy's Head plays after firing.
static void vf_tammys_head_quick_use()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_UseActiveItem_TammysHeadAnimation);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::UseActiveItem Tammy's Head animation at %p\n", addr);

	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfTammysHeadQuickUse;
	optionAddress.AddAny(&option, sizeof(option));

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch patch;
	patch.AddBytes(ByteBuffer().AddAny(addr, 0x6)) // mov esi, [ebp - x] (item)
		.AddBytes("\x83\xFE\x26") // cmp esi, COLLECTIBLE_TAMMYS_HEAD
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNE, addr + 0x6)
		.AddBytes(ByteBuffer().AddAny(addr + 0x3A, 0x7)) // cmp byte ptr [ebp - x], 0 
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JE, addr + 0x6)
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, addr + 0x6)
		.PreserveRegisters(savedRegisters)
		.Push(ASMPatch::Registers::EAX) // player
		.AddInternalCall(asm_tammys_head_pickup_animation)
		.RestoreRegisters(savedRegisters)
		.AddRelativeJump(addr + 0x6); // lea ecx, [ebp - x]
	sASMPatcher.PatchAt(addr, &patch);
}

// 1.9.7.4 makes Lemon Mishap's puddle bigger and stops it from drying up while Isaac stays in the room.
static void vf_lemon_mishap_puddle()
{
	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfLemonMishapPuddle;
	optionAddress.AddAny(&option, sizeof(option));

	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityEffect_Init_LemonMishapScale);
	ZHL::Log("[REPENTOGON] Patching Entity_Effect::Init Lemon Mishap scale at %p\n", addr);

	ASMPatch scalePatch;
	scalePatch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, addr + 0xA) // jmp (case end)
		.AddBytes(ByteBuffer().AddAny(addr, 0xA)) // mov dword ptr [esi + x], 1.3f
		.AddRelativeJump(addr + 0xA);
	sASMPatcher.PatchAt(addr, &scalePatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityEffect_Update_LemonMishapPersist);
	ZHL::Log("[REPENTOGON] Patching Entity_Effect::Update Lemon Mishap persistence at %p\n", addr);

	char* shrink = addr + 0x6 + *(int8_t*)(addr + 0x5);

	ASMPatch persistPatch;
	persistPatch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, shrink)
		.AddBytes(ByteBuffer().AddAny(addr, 0x4)) // cmp dword ptr [eax + x], 0x20
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, shrink)
		.AddRelativeJump(addr + 0x6); // spawner player check
	sASMPatcher.PatchAt(addr, &persistPatch);
}

static constexpr unsigned int FAMILIAR_MILK = 100;

static void __stdcall asm_milk_player_hit(Entity_Familiar* familiar)
{
	if (!repentogonOptions.vfMilkRework && familiar->_variant == FAMILIAR_MILK && familiar->_subtype == 0) {
		familiar->_sprite.Play("Drop", false);
		familiar->_subtype = 1;
	}
}

static void __stdcall asm_milk_new_room(Entity_Familiar* familiar)
{
	if (!repentogonOptions.vfMilkRework && familiar->_variant == FAMILIAR_MILK) {
		familiar->_subtype = 0;
		familiar->_visible = true;
		familiar->_shadowSize = familiar->_entityConfig->shadowSize;
		familiar->_sprite.Play("Idle", false);
	}
}

// 1.9.7.4 turns Milk! into a shot blocker that breaks after 10 hits and grants a Tears Up for the floor.
static void vf_milk_rework()
{
	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfMilkRework;
	optionAddress.AddAny(&option, sizeof(option));

	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_TriggerPlayerTakeDamage_MilkSpill);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar player damage handler Milk! spill at %p\n", addr);

	ASMPatch::SavedRegisters hitRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch hitPatch;
	hitPatch.PreserveRegisters(hitRegisters)
		.Push(ASMPatch::Registers::EBX) // familiar
		.AddInternalCall(asm_milk_player_hit)
		.RestoreRegisters(hitRegisters)
		.AddBytes(ByteBuffer().AddAny(addr, 0xC)) // mov eax, [ebx + x]; mov ecx, [ebp + x]; mov [ebp - x], ecx; cmp eax, 0x32
		.AddRelativeJump(addr + 0xC);
	sASMPatcher.PatchAt(addr, &hitPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_TriggerNewRoom_MilkRefill);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar new room Milk! refill at %p\n", addr);

	ASMPatch::SavedRegisters roomRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch roomPatch;
	roomPatch.PreserveRegisters(roomRegisters)
		.Push(ASMPatch::Registers::ESI) // familiar
		.AddInternalCall(asm_milk_new_room)
		.RestoreRegisters(roomRegisters)
		.AddBytes(ByteBuffer().AddAny(addr, 0x8)) // mov eax, [esi + x]; cmp eax, 900
		.AddRelativeJump(addr + 0x8);
	sASMPatcher.PatchAt(addr, &roomPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_Update_MilkHitCount);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::Update Milk! hit count at %p\n", addr);

	char* drop = addr + 0xB + *(int8_t*)(addr + 0xA);

	ASMPatch updatePatch;
	updatePatch.AddBytes(ByteBuffer().AddAny(addr, 0x3)) // mov eax, [edi + x] (subtype)
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddBytes("\x75\x05") // jnz +5
		.AddBytes("\x83\xF8\x01") // cmp eax, 1
		.AddBytes("\xEB\x06") // jmp +6
		.AddBytes(ByteBuffer().AddAny(addr + 0x3, 0x6)) // cmp eax, [edi + x] (max hits)
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JAE, drop)
		.AddRelativeJump(addr + 0xB); // FollowParent
	sASMPatcher.PatchAt(addr, &updatePatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_IsFollowing_MilkHitCount);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::IsFollowing Milk! hit count at %p\n", addr);

	char* following = addr + 0xB + *(int8_t*)(addr + 0xA);

	ASMPatch followingPatch;
	followingPatch.AddBytes(ByteBuffer().AddAny(addr, 0x3)) // mov eax, [ecx + x] (subtype)
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddBytes("\x75\x05") // jnz +5
		.AddBytes("\x83\xF8\x01") // cmp eax, 1
		.AddBytes("\xEB\x06") // jmp +6
		.AddBytes(ByteBuffer().AddAny(addr + 0x3, 0x6)) // cmp eax, [ecx + x] (max hits)
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNE, following)
		.AddRelativeJump(addr + 0xB); // xor al, al; ret
	sASMPatcher.PatchAt(addr, &followingPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_FollowParent_MilkDistance);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::FollowParent Milk! distance at %p\n", addr);

	ASMPatch distancePatch;
	distancePatch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, addr + 0xD)
		.AddBytes(ByteBuffer().AddAny(addr, 0xD)) // movss xmm0, 10.0; movss [ebp - x], xmm0
		.AddRelativeJump(addr + 0xD);
	sASMPatcher.PatchAt(addr, &distancePatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_TakeDamage_MilkHit);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::TakeDamage Milk! hits at %p\n", addr);

	char* takeDamageEnd = addr + 0x6 + *(int8_t*)(addr + 0x5);

	ASMPatch takeDamagePatch;
	takeDamagePatch.AddBytes(ByteBuffer().AddAny(addr, 0x4)) // cmp dword ptr [edi + x], 100
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNE, takeDamageEnd)
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, takeDamageEnd)
		.AddRelativeJump(addr + 0x6);
	sASMPatcher.PatchAt(addr, &takeDamagePatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityNPC_MotherBall_UpdateAI_MilkDamage);
	ZHL::Log("[REPENTOGON] Patching Entity_NPC_MotherBall::UpdateAI Milk! damage at %p\n", addr);

	char* noDamage = addr + 0x9 + *(int32_t*)(addr + 0x5);

	ASMPatch motherBallPatch;
	motherBallPatch.AddBytes(ByteBuffer().AddAny(addr, 0x3)) // cmp eax, 100
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNE, noDamage)
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, noDamage)
		.AddRelativeJump(addr + 0x9);
	sASMPatcher.PatchAt(addr, &motherBallPatch);
}

// 1.9.7.4 lowers Flip's max charge from 6 to 4 for Tainted Lazarus.
static void vf_tainted_lazarus_flip_charge()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_GetActiveMaxCharge_TaintedLazarusFlip);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::GetActiveMaxCharge Tainted Lazarus Flip charge at %p\n", addr);

	char* notFlip = addr + 0x8 + *(int8_t*)(addr + 0x7);

	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfTaintedLazarusFlipCharge;
	optionAddress.AddAny(&option, sizeof(option));

	ASMPatch patch;
	patch.AddBytes(ByteBuffer().AddAny(addr, 0x6)) // cmp esi, 711
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNE, notFlip)
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, notFlip)
		.AddRelativeJump(addr + 0x8);
	sASMPatcher.PatchAt(addr, &patch);
}

static void __stdcall asm_slot_machine_prize_roll(Entity_Slot* slot)
{
	int prize = slot->_prizeType;
	if (prize >= 9) {
		if (slot->_dropRNG.RandomInt(10) != 0) {
			++prize;
		}
		if (prize >= 10) {
			++prize;
		}
	}
	slot->_prizeType = prize;
}

// 1.9.7.4 adds Portable Slot as a Slot Machine prize (and makes A Dollar more likely)
static void vf_portable_slot_slot_machine_reward()
{
	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntitySlot_Update_PortableSlotPrizeRoll);
	ZHL::Log("[REPENTOGON] Patching Entity_Slot::Update Portable Slot prize roll at %p\n", addr);

	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfPortableSlotSlotMachineReward;
	optionAddress.AddAny(&option, sizeof(option));

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch patch;
	patch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddBytes("\x74\x0E") // jz +14
		.AddBytes(ByteBuffer().AddAny(addr, 0x3)) // cmp eax, 9
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNE, addr + 0x1D)
		.AddRelativeJump(addr + 0x5)
		.PreserveRegisters(savedRegisters)
		.Push(ASMPatch::Registers::EDI) // slot
		.AddInternalCall(asm_slot_machine_prize_roll)
		.RestoreRegisters(savedRegisters)
		.AddRelativeJump(addr + 0x61); // cmp dword ptr [edi + 0x414], 7
	sASMPatcher.PatchAt(addr, &patch);
}

// 1.9.7.4 makes Epiphora's tears up smooth, calling EvaluateItems every frame for 180 frames (yuck)
static void vf_epiphora_smooth_tears()
{
	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfEpiphoraSmoothTears;
	optionAddress.AddAny(&option, sizeof(option));

	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_ControlFire_EpiphoraIncrement);
	ZHL::Log("[REPENTOGON] Patching Epiphora charge increment at %p\n", addr);

	char* increment = addr + 0xD; // or [edi + 0x1568], 2; inc eax; mov [edi + 0x1890], eax; EvaluateItems
	char* atCap = increment + *(int8_t*)(addr + 0xC);
	char* noEvaluate = addr + 0x22; // movss xmm6, dword ptr [ebp - 0x15c]

	ASMPatch incrementPatch;
	incrementPatch.AddBytes(ByteBuffer().AddAny(addr, 0x6)) // mov eax, dword ptr [edi + 0x1890]
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddBytes("\x74\x10") // jz +16
		.AddBytes(ByteBuffer().AddAny(addr + 0x6, 0x5)) // cmp eax, 180
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JGE, atCap)
		.AddRelativeJump(increment)
		.AddBytes("\x3D\x0E\x01").AddZeroes(2) // cmp eax, 270
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JGE, atCap)
		.Push(ASMPatch::Registers::EAX)
		.AddBytes("\x40") // inc eax
		.AddBytes("\x99") // cdq
		.AddBytes("\xB9\x5A").AddZeroes(3) // mov ecx, 90
		.AddBytes("\xF7\xF9") // idiv ecx
		.AddBytes("\x85\xD2") // test edx, edx
		.Pop(ASMPatch::Registers::EAX)
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, increment)
		.AddBytes("\x40") // inc eax
		.AddBytes(ByteBuffer().AddAny(addr + 0x17, 0x6)) // mov dword ptr [edi + 0x1890], eax
		.AddRelativeJump(noEvaluate);
	sASMPatcher.PatchAt(addr, &incrementPatch);

	addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_EvaluateItems_EpiphoraMultiplier);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::EvaluateItems Epiphora multiplier at %p\n", addr);

	ASMPatch multiplierPatch;
	multiplierPatch.AddBytes(ByteBuffer().AddAny(addr, 0x6)) // mov ecx, dword ptr [eax + 0x1890]
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, addr + 0x6)
		.Push(ASMPatch::Registers::EAX)
		.Push(ASMPatch::Registers::EDX)
		.AddBytes("\x8B\xC1") // mov eax, ecx
		.AddBytes("\x99") // cdq
		.AddBytes("\xB9\x5A").AddZeroes(3) // mov ecx, 90
		.AddBytes("\xF7\xF9") // idiv ecx
		.AddBytes("\x6B\xC8\x3C") // imul ecx, eax, 60
		.Pop(ASMPatch::Registers::EDX)
		.Pop(ASMPatch::Registers::EAX)
		.AddRelativeJump(addr + 0x6); // test ecx, ecx
	sASMPatcher.PatchAt(addr, &multiplierPatch);
}

// 1.9.7.4 reworked God's Flesh. It shrinks twice as often, nullifies several death effects, and lets spawned children enemies inherit the shrink effect instantly.
static void vf_gods_flesh_rework()
{
	struct ShrinkSite {
		const char* definition;
		const char* name;
	};

	const ShrinkSite flagCalls[] = {
		{ &AsmDefinitions::EntityNPC_Update_ShrinkFlashCheck, "Entity_NPC::Update shrink flash" },
		{ &AsmDefinitions::EntityNPC_ai_boomfly_ShrinkDeathCheck4, "Boom Fly death 4" },
		{ &AsmDefinitions::EntityNPC_ai_boomfly_ShrinkDeathCheck5, "Boom Fly death 5" },
		{ &AsmDefinitions::EntityNPC_ai_boomfly_ShrinkDeathCheck6, "Boom Fly death 6" },
		{ &AsmDefinitions::EntityNPC_ai_sucker_ShrinkDeathCheck1, "Sucker death 1" },
		{ &AsmDefinitions::EntityNPC_ai_sucker_ShrinkDeathCheck2, "Sucker death 2" },
		{ &AsmDefinitions::EntityNPC_ai_sucker_ShrinkDeathCheck3, "Sucker death 3" },
		{ &AsmDefinitions::EntityNPC_ai_sucker_ShrinkDeathCheck4, "Sucker death 4" },
		{ &AsmDefinitions::EntityNPC_ai_sucker_ShrinkDeathCheck5, "Sucker death 5" },
		{ &AsmDefinitions::EntityNPC_ai_sucker_ShrinkDeathCheck6, "Sucker death 6" },
		{ &AsmDefinitions::EntityNPC_deathspawn_champion_ShrinkBlackCheck, "black champion death" },
		{ &AsmDefinitions::EntityNPC_deathspawn_champion_ShrinkLightBlueCheck, "light blue champion death" },
		{ &AsmDefinitions::EntityNPC_deathspawn_champion_ShrinkFlyCheck, "fly champion death" },
		{ &AsmDefinitions::EntityNPC_deathspawn_champion_ShrinkRainbowExplosionCheck, "rainbow champion death explosion" },
		{ &AsmDefinitions::EntityNPC_deathspawn_champion_ShrinkRainbowShotsCheck, "rainbow champion death shots" },
		{ &AsmDefinitions::EntityNPC_ai_hopper_ShrinkDeathCheck, "Hopper death" },
		{ &AsmDefinitions::EntityNPC_ai_maggot_leech_ShrinkDeathCheck3, "Maggot/Leech death 3" },
		{ &AsmDefinitions::EntityNPC_ai_bony_skinny_ShrinkDeathCheck, "Black Bony death" },
		{ &AsmDefinitions::EntityNPC_ai_fistuloid_ShrinkDeathCheck, "Fistuloid death" },
		{ &AsmDefinitions::EntityNPC_ai_mulligan_ShrinkDeathCheck, "Mulligan death" },
	};

	struct InlineShrinkSite {
		const char* definition;
		const char* name;
		ASMPatch::Registers reg = ASMPatch::Registers::EAX;
	};

	const InlineShrinkSite inlineChecks[] = {
		{ &AsmDefinitions::EntityNPC_ai_boomfly_ShrinkDeathCheck1, "Boom Fly death 1" },
		{ &AsmDefinitions::EntityNPC_ai_boomfly_ShrinkDeathCheck2, "Boom Fly death 2" },
		{ &AsmDefinitions::EntityNPC_ai_boomfly_ShrinkDeathCheck3, "Boom Fly death 3" },
		{ &AsmDefinitions::EntityNPC_ai_maggot_leech_ShrinkDeathCheck1, "Maggot/Leech death 1" },
		{ &AsmDefinitions::EntityNPC_ai_maggot_leech_ShrinkDeathCheck2, "Maggot/Leech death 2" },
		{ &AsmDefinitions::EntityNPC_ai_deaths_head_ShrinkDeathCheck, "Death's Head death" },
		{ &AsmDefinitions::EntityNPC_ai_bouncer_ShrinkDeathCheck, "Bouncer death" },
		{ &AsmDefinitions::EntityNPC_ai_brain_ShrinkDeathCheck, "Poison Mind death" },
		{ &AsmDefinitions::EntityNPC_ai_pustule_ShrinkDeathCheck, "Pustule death" },
		{ &AsmDefinitions::EntityNPC_ai_chub_ShrinkDeathCheck, "Chub death" },
		{ &AsmDefinitions::EntityNPC_ai_horny_boys_ShrinkDeathCheck, "Horny Boys death" },
		{ &AsmDefinitions::EntityNPC_ai_fred_ShrinkDeathCheck, "Fred death" },
		{ &AsmDefinitions::EntityNPC_ai_bubbles_ShrinkDeathCheck, "Bubbles death", ASMPatch::Registers::ECX },
		{ &AsmDefinitions::EntityNPC_ai_gas_dwarf_ShrinkDeathCheck, "Gas Dwarf death" },
		{ &AsmDefinitions::EntityNPC_ai_black_maw_ShrinkDeathCheck, "Black Maw death" },
		{ &AsmDefinitions::EntityNPC_ai_maw_ShrinkDeathCheck, "Maw death" },
		{ &AsmDefinitions::EntityNPC_ai_mr_mine_ShrinkDeathCheck, "Mr. Mine death" },
	};

	const ShrinkSite instantShrinks[] = {
		{ &AsmDefinitions::Game_Spawn_InstantShrink, "Game::Spawn" },
		{ &AsmDefinitions::InlinedSpawn_InstantShrink1, "inlined spawn 1" },
		{ &AsmDefinitions::InlinedSpawn_InstantShrink2, "inlined spawn 2" },
		{ &AsmDefinitions::InlinedSpawn_InstantShrink3, "inlined spawn 3" },
		{ &AsmDefinitions::InlinedSpawn_InstantShrink4, "inlined spawn 4" },
		{ &AsmDefinitions::InlinedSpawn_InstantShrink5, "inlined spawn 5" },
	};

	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfGodsFleshRework;
	optionAddress.AddAny(&option, sizeof(option));

	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_GetTearHitParams_GodsFleshChance);
	ZHL::Log("[REPENTOGON] Patching God's Flesh shrink chance at %p\n", addr);

	ASMPatch chancePatch;
	chancePatch.AddBytes(ByteBuffer().AddAny(addr, 0x5)) // mov ecx, 5
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, addr + 0x5) // div ecx
		.AddBytes("\xB9\x0A").AddZeroes(3) // mov ecx, 10
		.AddRelativeJump(addr + 0x5);
	sASMPatcher.PatchAt(addr, &chancePatch);

	for (const ShrinkSite& site : flagCalls) {
		addr = (char*)sASMDefinitionHolder->GetDefinition(site.definition);
		ZHL::Log("[REPENTOGON] Patching %s shrink check at %p\n", site.name, addr);

		void* hasEntityFlags = addr + 0x5 + *(int32_t*)(addr + 0x1);

		ASMPatch patch;
		patch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
			.AddBytes("\x75\x0A") // jnz +10
			.AddBytes("\x83\xC4\x08") // add esp, 8
			.AddBytes("\x31\xC0") // xor eax, eax
			.AddRelativeJump(addr + 0x5)
			.AddInternalCall(hasEntityFlags) // call Entity::HasEntityFlags
			.AddRelativeJump(addr + 0x5);
		sASMPatcher.PatchAt(addr, &patch);
	}

	for (const InlineShrinkSite& site : inlineChecks) {
		addr = (char*)sASMDefinitionHolder->GetDefinition(site.definition);
		ZHL::Log("[REPENTOGON] Patching %s shrink check at %p\n", site.name, addr);

		const unsigned int andLength = site.reg == ASMPatch::Registers::EAX ? 0x5 : 0x6;

		ASMPatch patch;
		patch.AddBytes(ByteBuffer().AddAny(addr, andLength)) // and reg, 0x1000000
			.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
			.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, addr + andLength)
			.MoveImmediate(site.reg, 0, true) // mov reg, 0 (the next "or" sets the flags)
			.AddRelativeJump(addr + andLength);
		sASMPatcher.PatchAt(addr, &patch);
	}

	for (const ShrinkSite& site : instantShrinks) {
		addr = (char*)sASMDefinitionHolder->GetDefinition(site.definition);
		ZHL::Log("[REPENTOGON] Patching %s instant shrink at %p\n", site.name, addr);

		char* skip = addr + 0x9 + *(int8_t*)(addr + 0x8);

		ASMPatch patch;
		patch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
			.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, skip)
			.AddBytes(ByteBuffer().AddAny(addr, 0x7)) // cmp dword ptr [entity + 0x23c], 0
			.AddRelativeJump(addr + 0x7); // jle skip
		sASMPatcher.PatchAt(addr, &patch);
	}
}

// 1.9.7.4 makes Hushy fire 8 radial shots every 30 frames while it is held in place.
static void vf_hushy_radial_shots()
{
	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfHushyRadialShots;
	optionAddress.AddAny(&option, sizeof(option));

	char* stopAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_Update_HushyStopFireCooldown);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::Update Hushy stop fire cooldown at %p\n", stopAddr);

	char* stopDone = stopAddr + 0xF + *(int32_t*)(stopAddr + 0xB);

	ASMPatch stopPatch;
	stopPatch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, stopDone)
		.AddBytes(ByteBuffer().AddAny(stopAddr, 0xA)) // mov dword ptr [edi + _fireCooldown], 30
		.AddRelativeJump(stopDone);
	sASMPatcher.PatchAt(stopAddr, &stopPatch);

	char* burstAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityFamiliar_Update_HushyRadialShots);
	ZHL::Log("[REPENTOGON] Patching Entity_Familiar::Update Hushy radial shots at %p\n", burstAddr);

	char* burstDone = burstAddr + 0x17 + *(int32_t*)(burstAddr + 0x13);

	ASMPatch burstPatch;
	burstPatch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, burstDone)
		.AddBytes(ByteBuffer().AddAny(burstAddr, 0x6)) // mov ecx, dword ptr [edi + _fireCooldown]
		.AddRelativeJump(burstAddr + 0x6);
	sASMPatcher.PatchAt(burstAddr, &burstPatch);
}

// 1.9.7.4 makes It Hurts' tears spawn red creep.
static void vf_it_hurts_blood_creep()
{
	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfItHurtsBloodCreep;
	optionAddress.AddAny(&option, sizeof(option));

	char* paramsAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_GetTearHitParams_ItHurtsBloodCreep);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::GetTearHitParams It Hurts blood creep at %p\n", paramsAddr);

	char* paramsSkip = paramsAddr + 0x9 + *(int8_t*)(paramsAddr + 0x8);

	ASMPatch paramsPatch;
	paramsPatch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, paramsSkip)
		.AddBytes(ByteBuffer().AddAny(paramsAddr, 0x7)) // cmp byte ptr [esi + effects._disabled], 0
		.AddRelativeJump(paramsAddr + 0x7);
	sASMPatcher.PatchAt(paramsAddr, &paramsPatch);

	char* ringAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_TakeDamage_ItHurtsRingCreep);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::TakeDamage It Hurts ring creep at %p\n", ringAddr);

	ASMPatch ringPatch;
	ringPatch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, ringAddr + 0x2C) // skip the tear flag update
		.AddBytes(ByteBuffer().AddAny(ringAddr, 0x5)) // push creep tear flag mask
		.AddRelativeJump(ringAddr + 0x5);
	sASMPatcher.PatchAt(ringAddr, &ringPatch);
}

// 1.9.7.4 makes Evil Charm protect against cobweb slowdown. We need an ASM patch for an inlined check in GridEntityWeb::Update.
static void vf_evil_charm_hazard_immunity()
{
	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfEvilCharmHazardImmunity;
	optionAddress.AddAny(&option, sizeof(option));

	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::GridEntityWeb_Update_EvilCharmCobweb);
	ZHL::Log("[REPENTOGON] Patching GridEntity_Web::Update Evil Charm cobweb check at %p\n", addr);

	char* skipAddr = addr + 0x26 + *(int8_t*)(addr + 0x25);

	ASMPatch patch;
	patch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, skipAddr)
		.AddBytes(ByteBuffer().AddAny(addr, 0x7)) // push 0; push COLLECTIBLE_EVIL_CHARM
		.AddRelativeJump(addr + 0x7);
	sASMPatcher.PatchAt(addr, &patch);
}

// 1.9.7.4 makes Linger Bean's fart cloud deploy after 4 seconds of continuous fire (instead of 7 seconds).
// The cloud starts small and potent, and will grow and deal reduced damage over the course of 10 seconds.
static void vf_linger_bean_cloud_rework()
{
	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfLingerBeanCloudRework;
	optionAddress.AddAny(&option, sizeof(option));

	char* fireAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_UpdateEffects_LingerBeanFireTime);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::update_effects Linger Bean fire time at %p\n", fireAddr);

	ASMPatch firePatch;
	firePatch.AddBytes(ByteBuffer().AddAny(fireAddr, 0x5)) // mov esi, 240
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, fireAddr + 0x5)
		.AddBytes("\xBE\xC2\x01").AddZeroes(2) // mov esi, 450
		.AddRelativeJump(fireAddr + 0x5);
	sASMPatcher.PatchAt(fireAddr, &firePatch);

	char* growthAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityEffect_Update_LingerBeanCloudGrowth);
	ZHL::Log("[REPENTOGON] Patching Entity_Effect::Update Linger Bean cloud growth at %p\n", growthAddr);

	char* damageMultiplierStore = growthAddr + 0x83; // movss dword ptr [ebp - damageMultiplier], xmm0
	char* damageAddr = growthAddr + 0xD8;

	ASMPatch growthPatch;
	growthPatch.AddBytes(ByteBuffer().AddAny(growthAddr, 0x8)) // movss xmm0, dword ptr [0.58f]
		.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, growthAddr + 0x8)
		.AddBytes("\xC7\x85").AddBytes(ByteBuffer().AddAny(damageMultiplierStore + 0x4, 0x4)).AddZeroes(2).AddBytes("\x80\x3F") // mov dword ptr [ebp - damageMultiplier], 1.0f
		.AddRelativeJump(damageAddr);
	sASMPatcher.PatchAt(growthAddr, &growthPatch);

	char* durationAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityEffect_Update_LingerBeanCloudDuration);
	ZHL::Log("[REPENTOGON] Patching Entity_Effect::Update Linger Bean cloud duration at %p\n", durationAddr);

	ASMPatch durationPatch;
	durationPatch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddBytes("\x74\x0F") // jz +15
		.AddBytes(ByteBuffer().AddAny(durationAddr, 0xA)) // cmp dword ptr [eax + _state], 300
		.AddRelativeJump(durationAddr + 0xA)
		.AddBytes(ByteBuffer().AddAny(durationAddr, 0x6)).AddBytes("\xC3\x01").AddZeroes(2) // cmp dword ptr [eax + _state], 451
		.AddRelativeJump(durationAddr + 0xA);
	sASMPatcher.PatchAt(durationAddr, &durationPatch);
}

// 1.9.7.4 makes Dead Bird stay active between rooms while the player has half a heart or less (1 heart for Eve).
static void vf_dead_bird_room_persistence()
{
	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfDeadBirdRoomPersistence;
	optionAddress.AddAny(&option, sizeof(option));

	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::TemporaryEffects_ClearEffects_DeadBirdRoomPersistence);
	ZHL::Log("[REPENTOGON] Patching TemporaryEffects::ClearEffects Dead Bird room persistence at %p\n", addr);

	char* removeEffect = addr + 0x6 + *(int8_t*)(addr + 0x5);

	ASMPatch patch;
	patch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, removeEffect)
		.AddBytes(ByteBuffer().AddAny(addr, 0x4)) // cmp dword ptr [esi + id], COLLECTIBLE_DEAD_BIRD
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, removeEffect)
		.AddRelativeJump(addr + 0x6);
	sASMPatcher.PatchAt(addr, &patch);
}

// 1.9.7.4 makes Dataminer reroll every non-quest item pedestal in the room into a glitched item.
static void vf_dataminer_glitched_reroll()
{
	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfDataminerGlitchedReroll;
	optionAddress.AddAny(&option, sizeof(option));

	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_UseActiveItem_DataminerGlitchedReroll);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::UseActiveItem Dataminer glitched reroll at %p\n", addr);

	char* dataminerTail = addr + 0x152;
	ASMPatch patch;
	patch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, dataminerTail)
		.AddBytes(ByteBuffer().AddAny(addr, 0x6)) // mov ecx, dword ptr [g_Game]
		.AddRelativeJump(addr + 0x6);
	sASMPatcher.PatchAt(addr, &patch);
}

// 1.9.7.4 makes The Mark and The Pact count as evil items.
static void vf_mark_pact_evil_items()
{
	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfMarkPactEvilItems;
	optionAddress.AddAny(&option, sizeof(option));

	char* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::EntityPlayer_EvaluateItems_MarkPactEvilItems);
	ZHL::Log("[REPENTOGON] Patching Entity_Player::EvaluateItems The Mark/The Pact evil items at %p\n", addr);

	char* afterMarkPact = addr + 0x1A;
	ASMPatch patch;
	patch.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1) // cmp byte ptr [option], 0
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, afterMarkPact)
		.AddBytes(ByteBuffer().AddAny(addr, 0x6)) // push 0; push 0x50; mov ecx, edi
		.AddRelativeJump(addr + 0x6);
	sASMPatcher.PatchAt(addr, &patch);
}

// KILL THE 1.9.7.11 AND 1.9.7.12 SOUNDS WITH FIRE (but keep them available for mods)
static void vf_new_sound_effects()
{
	struct SoundSite {
		const char* definition;
		const char* name;
		unsigned int copyLength;
		int resumeOffset;
		unsigned char stackFixup;
		unsigned int keepLength; 
		unsigned char vanillaSound;
	};
	const SoundSite sites[] = {
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_AbyssSound, "Abyss", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_CrookedPennySound, "Crooked Penny", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_DataminerSound, "Dataminer", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_FlipSound, "Flip", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_MomsBottleOfPillsSound, "Mom's Bottle of Pills", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_GlowingHourglassActivateSound, "Glowing Hourglass activate", 0x5, 0x18, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_BoxOfFriendsSound, "Box of Friends", 0x5, 0, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_BrownNuggetSound, "Brown Nugget", 0x5, 0, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_ConverterSound, "Converter", 0x5, 0, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_GlowingHourglassFizzleSound, "Glowing Hourglass fizzle", 0x5, 0, 0x10, 0 },
		{ &AsmDefinitions::EntityEffect_Init_MegaBeanSound, "Mega Bean", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityEffect_Update_DoctorsRemoteWarningSound, "Doctor's Remote warning", 0x5, 0x18, 0x10, 0 },
		{ &AsmDefinitions::EntityEffect_Update_GlitterBombSound, "Glitter Bombs explosion", 0x5, 0x18, 0x10, 0 },
		{ &AsmDefinitions::EntityEffect_Update_BoomerangLoopSound, "Boomerang loop", 0x5, 0x18, 0x10, 0 },
		{ &AsmDefinitions::EntityEffect_Update_BoomerangCatchSound, "Boomerang catch", 0x5, 0x18, 0x10, 0 },
		{ &AsmDefinitions::EntityEffect_Update_BoomerangHitSound1, "Boomerang hit 1", 0x5, 0x18, 0x10, 0 },
		{ &AsmDefinitions::EntityEffect_Update_BoomerangHitSound2, "Boomerang hit 2", 0x5, 0x18, 0x10, 0 },
		{ &AsmDefinitions::EntityEffect_Update_BoomerangHitSound3, "Boomerang hit 3", 0x5, 0x18, 0x10, 0 },
		{ &AsmDefinitions::EntityEffect_Update_PortalLoopSound, "Card Reading portal loop", 0x5, 0x18, 0x10, 0 },
		{ &AsmDefinitions::EntityEffect_Update_PortalEnterSound, "Card Reading portal enter", 0x5, 0x18, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_GnawedLeafSound, "Gnawed Leaf", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UpdateEffects_LingerBeanSound, "Linger Bean", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_IBSGurgleSound, "IBS gurgle", 0x5, 0x11, 0x10, 0x7 },
		{ &AsmDefinitions::EntityPlayer_BoomerangThrowSound, "Boomerang throw", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityTear_EraserHitSound, "Eraser hit", 0x5, 0xA, 0x14, 0, 237 },
		{ &AsmDefinitions::EntityEffect_Init_BoomerangLoopSound, "Boomerang loop start", 0xA, 0x3E, 0, 0 },
		{ &AsmDefinitions::EntityFamiliar_ai_chubby_BigChubbyAttackSound, "Big Chubby attack", 0x7, 0x38, 0, 0 },
		{ &AsmDefinitions::EntityFamiliar_ai_chubby_LittleChubbyAttackSound, "Little Chubby attack", 0x7, 0x38, 0, 0 },
		{ &AsmDefinitions::EntityFamiliar_Init_BumboSound, "Bumbo level 1", 0xA, 0x3E, 0, 0 },
		{ &AsmDefinitions::EntityFamiliar_ai_bumbo_LevelUpSound2, "Bumbo level 2", 0x7, 0x38, 0, 0 },
		{ &AsmDefinitions::EntityFamiliar_ai_bumbo_LevelUpSound3, "Bumbo level 3", 0x7, 0x38, 0, 0 },
		{ &AsmDefinitions::EntityFamiliar_ai_bumbo_LevelUpSound4, "Bumbo level 4", 0xA, 0x3B, 0, 0 },
		{ &AsmDefinitions::EntityFamiliar_ai_cube_baby_KickSound, "Cube Baby kick", 0x8, 0x3C, 0, 0 },
		{ &AsmDefinitions::EntityFamiliar_CubeBabyKickSound, "Cube Baby kick 2", 0x7, 0x38, 0, 0 },
		{ &AsmDefinitions::EntityFamiliar_ai_bumfriend_DarkBumPayoutSound, "Dark Bum payout", 0x7, 0x38, 0, 0 },
		{ &AsmDefinitions::EntityFamiliar_LilHaunt_ChaseSound, "Lil Haunt chase", 0x8, 0x3A, 0, 0 },
		{ &AsmDefinitions::EntityTear_Init_LittleHornSound, "Little Horn tear", 0x8, 0x3A, 0, 0 },
		{ &AsmDefinitions::EntityProjectile_HandleCollision_InfamyDeflectSound, "Infamy deflect", 0x8, 0x3A, 0, 0 },
		{ &AsmDefinitions::EntityPlayer_ThrowHeldEntity_IBSPoopThrowSound, "IBS poop throw", 0x8, 0x3A, 0, 0 },
		{ &AsmDefinitions::EntityPlayer_CrackedOrbSound, "Cracked Orb", 0x7, 0x38, 0, 0 },
		{ &AsmDefinitions::EntityPlayer_GlitterBombFuseSound, "Glitter Bombs fuse", 0x8, 0x3A, 0, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_D6Sound, "D6", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_MomsBoxSound, "Mom's Box", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_MovingBoxPackSound, "Moving Box pack", 0x5, 0x10, 0x10, 0x6 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_MovingBoxUnpackSound, "Moving Box unpack", 0x5, 0, 0x10, 0, 249 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_PandorasBoxSound, "Pandora's Box", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_PauseSound, "Pause", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_PlanCSound, "Plan C", 0x5, 0x14, 0x10, 0xA },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_PortableSlotCoinSound, "Portable Slot coin", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_PortableSlotPrizeSound1, "Portable Slot prize 1", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_PortableSlotPrizeSound2, "Portable Slot prize 2", 0x5, 0x18, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_PortableSlotPrizeSound3, "Portable Slot prize 3", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_PortableSlotPrizeSound4, "Portable Slot prize 4", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_PortableSlotPrizeSound5, "Portable Slot prize 5", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_PortableSlotPrizeSound6, "Portable Slot prize 6", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_RKeySound, "R Key", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_SmelterSound, "Smelter", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_TelekinesisSound, "Telekinesis", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_UseActiveItem_UndefinedSound, "Undefined", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_ControlActiveItem_SharpPlugSound, "Sharp Plug", 0x5, 0xD, 0x10, 0x3 },
		{ &AsmDefinitions::EntityPlayer_ButterDropUsedItemSound, "Butter drop used item", 0x5, 0xD, 0x10, 0x3 },
		{ &AsmDefinitions::EntityPlayer_TakeDamage_ButterDropItemSound, "Butter drop item on damage", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityPlayer_DropTrinket_ButterSound, "Butter drop", 0x8, 0x3E, 0, 0 },
		{ &AsmDefinitions::EntityPlayer_DropTrinket_TickBurnSound, "The Tick burn", 0x8, 0x3E, 0, 0 },
		{ &AsmDefinitions::EntityPickup_PlayDropSound_ButterSound, "Butter land", 0x7, 0, 0, 0, 249 },
		{ &AsmDefinitions::EntityTear_Update_RubberCementSound, "Rubber Cement bounce", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityFamiliar_SlippedRibDeflectSound, "Slipped Rib deflect", 0x5, 0xD, 0x10, 0x3 },
		{ &AsmDefinitions::WeaponMonstrosLung_Fire_ChargeSound, "Monstro's Lung charge", 0x8, 0x3A, 0, 0 },
		{ &AsmDefinitions::WeaponMonstrosLung_Fire_BarfSound, "Monstro's Lung barf", 0x8, 0x3A, 0, 0 },
		{ &AsmDefinitions::EntityBomb_Update_SafetyScissorsSound, "Safety Scissors", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityNPC_SafetyScissorsSound, "Safety Scissors (NPC)", 0x8, 0x3A, 0, 0 },
		{ &AsmDefinitions::EntityNPC_PrideZapSound, "Pride zap", 0x8, 0, 0, 0, 13 },
		{ &AsmDefinitions::EntityNPC_BigHorn_AppearSound, "Big Horn appear", 0x5, 0xA, 0x14, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_HideSound, "Big Horn hide", 0xA, 0x3E, 0, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_BigHoleCloseSound, "Big Horn big hole close", 0xA, 0x3E, 0, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_BigHoleCrackSound, "Big Horn big hole crack", 0xA, 0x3E, 0, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_BigHoleOpenSound, "Big Horn big hole open", 0xA, 0x3E, 0, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_BigHoleShakeSound, "Big Horn big hole shake", 0xA, 0xCBF, 0, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_PrepSpitSound, "Big Horn prep spit", 0xA, 0x3E, 0, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_SpitSound, "Big Horn spit", 0x5, 0, 0x14, 0, 15 },
		{ &AsmDefinitions::EntityNPC_BigHorn_HurtReactSound, "Big Horn hurt react", 0xA, 0x3E, 0, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_DizzyShakeSound, "Big Horn dizzy shake", 0xA, 0, 0, 0, 14 },
		{ &AsmDefinitions::EntityNPC_BigHorn_DeathSound, "Big Horn death", 0xA, 0x3E, 0, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_HandAppearSound1, "Big Horn hand appear 1", 0xA, 0x3E, 0, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_HandAppearSound2, "Big Horn hand appear 2", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_HandAppearSound3, "Big Horn hand appear 3", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_HandHideSound, "Big Horn hand hide", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_SmallHoleCloseSound1, "Big Horn small hole close 1", 0xA, 0x3E, 0, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_SmallHoleCloseSound2, "Big Horn small hole close 2", 0x5, 0x14, 0x10, 0xA },
		{ &AsmDefinitions::EntityNPC_BigHorn_SmallHoleCloseSound3, "Big Horn small hole close 3", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_SmallHoleCloseSound4, "Big Horn small hole close 4", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_SmallHoleCloseSound5, "Big Horn small hole close 5", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_SmallHoleCrackSound, "Big Horn small hole crack", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_SmallHoleOpenSound, "Big Horn small hole open", 0x5, 0xA, 0x10, 0 },
		{ &AsmDefinitions::EntityNPC_BigHorn_SmallHoleShakeSound, "Big Horn small hole shake", 0x5, 0xA, 0x10, 0 },
	};

	ByteBuffer optionAddress;
	bool* option = &repentogonOptions.vfNewSoundEffects;
	optionAddress.AddAny(&option, sizeof(option));

	for (const SoundSite& site : sites) {
		char* addr = (char*)sASMDefinitionHolder->GetDefinition(site.definition);
		ZHL::Log("[REPENTOGON] Patching %s sound at %p\n", site.name, addr);

		char* resume = addr + site.resumeOffset;
		if (site.resumeOffset == 0 && !site.vanillaSound) {
			char* jump = addr + site.copyLength;
			char* tail = (uint8_t)jump[0] == 0xEB ? jump + 2 + *(int8_t*)(jump + 1) : jump + 5 + *(int32_t*)(jump + 1);
			resume = tail + 0x13;
		}

		ASMPatch patch;
		patch.AddBytes(ByteBuffer().AddAny(addr, site.copyLength))
			.AddBytes("\x80\x3D").AddBytes(optionAddress).AddZeroes(1)
			.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, addr + site.copyLength);
		if (site.vanillaSound) {
			if ((uint8_t)addr[0] == 0x68) {
				patch.AddBytes("\xC7\x04\x24"); // push imm32 -> mov dword ptr [esp], imm32
			} else {
				patch.AddBytes(ByteBuffer().AddAny(addr, site.copyLength - 4)); // mov dword ptr [reg + x], imm32
			}
			patch.AddBytes(ByteBuffer().AddAny((char*)&site.vanillaSound, 1)).AddZeroes(3)
				.AddRelativeJump(addr + site.copyLength);
			sASMPatcher.PatchAt(addr, &patch);
			continue;
		}
		if (site.stackFixup) {
			patch.AddBytes("\x83\xC4").AddBytes(ByteBuffer().AddAny((char*)&site.stackFixup, 1));
		}
		if (site.keepLength) {
			patch.AddBytes(ByteBuffer().AddAny(addr + site.copyLength, site.keepLength));
		}
		patch.AddRelativeJump(resume);
		sASMPatcher.PatchAt(addr, &patch);
	}
}

void ASMVanillaFeatures()
{
	// 1.9.7.11
	vf_cod_worm_hiding();
	vf_kineti_on_screen();
	vf_blood_cultist_on_screen();
	vf_mega_fatty_red_puke_height();
	vf_amnesia_horse_pill_unidentify();
	vf_sharp_plug_bleeding_hearts();
	vf_wheel_of_fortune_crane_game();
	vf_punching_bag_block_shots();
	vf_meat_cleaver_angel_key_piece();
	vf_delirious_boss_rework();
	vf_mars_dash_rework();
	vf_jar_of_wisps_rework();
	vf_glitched_crown_pause_cycle();
	vf_star_of_bethlehem_hallowed_ground_boost();
	vf_bean_wisps_expire();
	vf_enemy_spawn_indicators();
	vf_golden_key_bomb_beggar_payment();
	vf_ludovico_shot_speed();
	vf_clicker_removal_roll();
	vf_lazarus_revive_anemic();
	vf_new_sound_effects();

	// 1.9.7.9
	vf_mega_bean_rework();
	vf_card_reading_shop_portal();
	vf_restock_machine_single_restock();
	vf_edens_blessing_item_cap();
	vf_berkano_abyss_locusts();

	// 1.9.7.7
	vf_mother_void_portal();

	// 1.9.7.4
	vf_abyss_rework();
	vf_lil_portal_rework();
	vf_tammys_head_quick_use();
	vf_lemon_mishap_puddle();
	vf_milk_rework();
	vf_tainted_lazarus_flip_charge();
	vf_portable_slot_slot_machine_reward();
	vf_epiphora_smooth_tears();
	vf_gods_flesh_rework();
	vf_hushy_radial_shots();
	vf_it_hurts_blood_creep();
	vf_evil_charm_hazard_immunity();
	vf_linger_bean_cloud_rework();
	vf_dead_bird_room_persistence();
	vf_dataminer_glitched_reroll();
	vf_mark_pact_evil_items();
}
