// src/f4staging/f4blk_140840000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140844f90
namespace f4m_140844f90 {
struct __declspec(align(16)) NiPoint3A {
    __m128 v;
};

struct __declspec(align(16)) NiMatrix3 {
    NiPoint3A entry[3];
};

struct __declspec(align(16)) NiNode {
    void** m_vtable;
    long m_uiRefCount;
    uint8_t m_pad0[0x74];
    NiPoint3A m_rot;
};

struct NiPointerNode {
    NiNode* m_pObject;
    NiPointerNode() : m_pObject(0) {}
    ~NiPointerNode() {
        NiNode* p = m_pObject;
        if (p != 0) {
            long count = _InterlockedDecrement(&p->m_uiRefCount);
            if (count == 0) {
                typedef void (__stdcall *DeleteThisFn)(NiNode*);
                ((DeleteThisFn*)p->m_vtable)[1](p);
            }
        }
    }
};

extern void* DAT_1458ceb28;
extern void* DAT_145aa4388;

struct PlayerCharacter141244a60;

extern "C" bool FUN_14082e7c0(void* camera, NiPointerNode& root);
extern "C" float FUN_140d98240(PlayerCharacter141244a60* player);
extern "C" void FUN_141b92840(NiMatrix3* mat, float x, float y, float z);

void FUN_140844f90(NiPoint3A& arAimVec)
{
    NiPointerNode spcamRoot;
    FUN_14082e7c0(DAT_1458ceb28, spcamRoot);
    if (spcamRoot.m_pObject != 0) {
        arAimVec.v = spcamRoot.m_pObject->m_rot.v;
    } else {
        PlayerCharacter141244a60* player = (PlayerCharacter141244a60*)DAT_145aa4388;
        NiMatrix3 aimRot;
        FUN_141b92840(&aimRot,
                      ((float (__stdcall*)(void*))(*(void***)player)[0xc7])(player),
                      FUN_140d98240(player),
                      0.0f);
        arAimVec.v = aimRot.entry[1].v;
    }
}
}   // namespace f4m_140844f90
