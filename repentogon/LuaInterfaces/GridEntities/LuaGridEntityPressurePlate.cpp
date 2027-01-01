#include "IsaacRepentance.h"
#include "../../Patches/GridEntityPlus.h"

MOD_EXPORT void L_GridEntityPressurePlate_Render(GridEntity_PressurePlate* plate, Vector* offset) {
	plate->Render(*offset);
}

MOD_EXPORT void L_GridEntityPressurePlate_Reward(GridEntity_PressurePlate* plate) {
	plate->Reward();
}

MOD_EXPORT void L_GridEntityPressurePlate_SetTimerPlate(GridEntity_PressurePlate* plate, ANM2* sprite) {
	ANM2* timerPlate = (ANM2*)((char*)plate + 0x154);
	if (timerPlate == sprite)
		return;
	timerPlate->destructor();
	timerPlate->construct_from_copy(sprite);
}

MOD_EXPORT void L_GridEntityPressurePlate_Update(GridEntity_PressurePlate* plate) {
	plate->Update();
}

// I have no idea how the vanilla API handled this.
// _nextGreedAnimation is a const char* because the game is assigning raw constexpr c strings to it, since theres only a handful of different values.
// To set a lua string to it, some manner of memory management would be required. ...Right?
// Either way... here I use a std::string to own the value for me. The GridEntityPlus will outlive the GridEntity.
MOD_EXPORT void L_GridEntityPressurePlate_SetNextGreedAnimation(GridEntity_PressurePlate* plate, const char* value) {
	if (GridEntityPlus* ex = GetGridEntityPlus(plate)) {
		ex->PressurePlate_NextGreedAnimation_CustomValueStorage = value;
		plate->_nextGreedAnimation = ex->PressurePlate_NextGreedAnimation_CustomValueStorage.c_str();
	}
}
