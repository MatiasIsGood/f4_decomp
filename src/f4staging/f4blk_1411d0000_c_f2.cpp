// src/f4staging/f4blk_1411d0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411dcdf0
namespace f4m_1411dcdf0 {
extern float DAT_143748460;

class CombatPath;

class CombatPathRequestLanding
{
public:
    void* vft;
    uint32_t hLandingRef;
    float fHeading;
    uint32_t eLandingType;
    float fSearchRadius;
};

class CombatObject
{
public:
    void* vft;
    uint64_t unk08;
};

class CombatPath : public CombatObject
{
public:
    uint32_t hActor;
};

__forceinline void SetupRequestImpl(CombatPathRequestLanding* initial, CombatPath* apPath,
                                    CombatPathRequestLanding* request)
{
    void* adapter = initial->vft;
    float heading = initial->fHeading;
    *(uint8_t*)((uint8_t*)adapter + 0x83) &= 0xF7;
    *(uint8_t*)((uint8_t*)adapter + 0x83) |= 4;
    *(uint32_t*)((uint8_t*)adapter + 0x54) = 0;
    *(float*)((uint8_t*)adapter + 0x48) = heading;

    CombatPath* path = *(CombatPath**)((uint8_t*)request->vft + 0x168);
    if (path)
        _InterlockedIncrement((long*)((uint8_t*)path + 8));

    *(uint32_t*)((uint8_t*)path + 0x140) = apPath->hActor;
    *(uint32_t*)((uint8_t*)path + 0x170) = request->eLandingType;
    uint32_t radiusBits = *(uint32_t*)&request->fSearchRadius;
    float defaultRadius = DAT_143748460;
    *(uint32_t*)((uint8_t*)path + 0x174) = radiusBits;
    *(float*)((uint8_t*)path + 0x178) = defaultRadius;
    bool useHeading = request->fSearchRadius != 0.0f;
    *(bool*)((uint8_t*)path + 0x17e) = useHeading;
    uint32_t handle = request->hLandingRef;
    *(uint32_t*)((uint8_t*)path + 0x160) = handle;
    *(uint32_t*)((uint8_t*)_AddressOfReturnAddress() + 8) = handle;
    *(uint16_t*)((uint8_t*)request->vft + 0xba) |= 1;

    if (_InterlockedDecrement((long*)((uint8_t*)path + 8)) == 0)
    {
        typedef void (__stdcall* DF)(CombatPath*, unsigned int);
        DF fn = *(DF*)*(void**)path;
        fn(path, 1);
    }
}

// src: PC_PDB_2019 0x1411dcdf0  CombatPathRequestLanding::SetupRequest(CombatPath* apPath)
void FUN_1411dcdf0(CombatPathRequestLanding* initial, CombatPath* apPath)
{
    SetupRequestImpl(initial, apPath, initial);
}
}   // namespace f4m_1411dcdf0
