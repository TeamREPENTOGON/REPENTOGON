#include "IsaacRepentance.h"
#include "HookSystem.h"
#include <glad/glad.h>

// The vanilla mirror shader declares an "Amount" vertex attribute that the game never supplies.
// Apple's OpenGL driver assigns it to location 0, and nothing is drawn when attribute 0 isn't
// enabled, which leaves the mirror dimension black on macOS. Relinking with "Position", which is
// always supplied, bound to location 0 fixes this. The game looks up attribute locations by name
// when drawing.
static void BindPositionToAttributeZero(KAGE_Graphics_Shader* shader) {
	// Looked up here because glad may not be loaded yet when the game's shaders are.
	const auto bindAttribLocation = (PFNGLBINDATTRIBLOCATIONPROC)wglGetProcAddress("glBindAttribLocation");
	const auto linkProgram = (PFNGLLINKPROGRAMPROC)wglGetProcAddress("glLinkProgram");
	if (!bindAttribLocation || !linkProgram) {
		return;
	}
	bindAttribLocation(shader->_glProgram, 0, "Position");
	linkProgram(shader->_glProgram);
	KAGE::_LogMessage(0, "[REPENTOGON] Relinked the mirror shader with Position at attribute 0\n");
}

HOOK_STATIC(KAGE_Graphics_Manager_GL, LoadShader, (KAGE_Graphics_Shader* shader, const KAGE_Graphics_VertexAttributeDescriptor* descriptor, const char* shaderPath) -> void, __cdecl) {
	const char* targetShader = "shaders/coloroffset_gold";
	if (strcmp(shaderPath, targetShader) == 0) {
	    shaderPath = "shaders/coloroffset_gold_mesafix";
    }
	super(shader, descriptor, shaderPath);

	if (strcmp(shaderPath, "shaders/mirror") == 0 && shader->_initialized) {
		BindPositionToAttributeZero(shader);
	}
}
