// src/f4staging/f4blk_141d80000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"

// @f4 0x141d839e0
namespace f4m_141d839e0 {
class hknpPhysicsSystemData : public hkReferencedObject
{
};

class hknpPhysicsSystem;

struct NiCloningProcess
{
    unsigned char m_kCloneMap[48];
    unsigned char m_kProcessMap[48];
    int m_eCopyType;
    char m_cAppendChar;
    char padding[3];
    NiPoint3 Scale;
};

class bhkPhysicsSystem
{
public:
    unsigned char NiObjectBase[16];
    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    hkRefPtr<hknpPhysicsSystem> spSystemInstance;
    bool ActivateOnAdd;

    void CopyMembers(bhkPhysicsSystem* apDest, NiCloningProcess& arCloning);
};

extern "C" {
extern const float DAT_142c48d60;
void FUN_141b949a0(void* source, void* destination, NiCloningProcess* cloning);
hknpPhysicsSystemData* FUN_14005de80(hknpPhysicsSystemData* data);
hknpPhysicsSystemData* FUN_141d85e50(hknpPhysicsSystemData* destination, hknpPhysicsSystemData* source, const __m128* scale);
}

// src: PC_PDB_2019 0x141d839e0
void bhkPhysicsSystem::CopyMembers(bhkPhysicsSystem* apDest, NiCloningProcess& arCloning)
{
    FUN_141b949a0(this, apDest, &arCloning);

    float scale = arCloning.Scale.x;
    if (scale == DAT_142c48d60 || this->spSystemData.val() == nullptr)
    {
        apDest->spSystemData = this->spSystemData;
    }
    else
    {
        hknpPhysicsSystemData* newData = static_cast<hknpPhysicsSystemData*>(hkMemoryRouter::getInstance().heap().blockAlloc(120));
        if (newData != nullptr)
        {
            newData = FUN_14005de80(newData);
        }

        __m128 scaleVector = _mm_shuffle_ps(_mm_load_ss(&scale), _mm_load_ss(&scale), 0);
        newData = FUN_141d85e50(newData, this->spSystemData.val(), &scaleVector);
        apDest->spSystemData.setAndDontIncrementRefCount(newData);
    }
}
}   // namespace f4m_141d839e0
