extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#define _append FUN_141dd3dd0
#include "hkPlanarPrelude.h"

namespace hknpCharacterProxy
{
struct ObjectInteraction
{
	int m_bodyId;
	hkVector4f m_impulse;
	hkVector4f m_impulsePosition;
};
}

// src: PC_PDB_2019 0x141dd3dd0
void (hkArrayBase<hknpCharacterProxy::ObjectInteraction>::*g_target)(hkMemoryAllocator&, hknpCharacterProxy::ObjectInteraction const*, int) = &hkArrayBase<hknpCharacterProxy::ObjectInteraction>::FUN_141dd3dd0;
