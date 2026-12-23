// src/f4staging/f4blk_140400000_e_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <math.h>
#include <string.h>

// @f4 0x14040e9e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14040e9e0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class TESFile
{
  public:
    bool NextChunk();
};
class TESBoundObject : public TESForm
{
};
extern unsigned FUN_1401312a0(TESFile*);
// The chunk selector compares the full 32-bit chunk ID.
extern int FUN_1401316e0(TESFile*);
extern bool FUN_1401317f0(TESFile*, void*, unsigned);
extern TESForm* FUN_140152c90(unsigned);
struct ReferenceTransform
{
    NiPoint3 position;
    NiPoint3 rotation;
};
struct DISTANT_3D_REF_DATA
{
    TESBoundObject* pBaseObj;
    NiPoint3 PosNorm;
    float fScaleColor;
    NiPoint3 Rotation;
};
static inline float PackNormal(float component)
{
    float value = (component + 1.0f) * 0.5f;
    return value < 0.97f ? value : 0.97f;
}
// TESObjectREFR::GetDistant3DDataFromFile is static. Its two arguments arrive without an object pointer.
// src: PC_PDB_2019 0x14040e9e0
bool GetDistant3DDataFromFile(TESFile* apFile, DISTANT_3D_REF_DATA* apData)
{
    if (!apData || !apFile || FUN_1401312a0(apFile) != 64)
        return false;

    float fscale = 1.0f;
    NiPoint3 landnormal(0.0f, 0.0f, 0.97f);
    memset(apData, 0, sizeof(*apData));
    ReferenceTransform refposrot;
    memset(static_cast<void*>(&refposrot), 0, sizeof(refposrot));

    while (int chunk = FUN_1401316e0(apFile))
    {
        if (chunk == 'ATAD')
        {
            FUN_1401317f0(apFile, &refposrot, sizeof(refposrot));
            break;
        }
        switch (chunk)
        {
        case 'EMAN': {
            unsigned irefID = 0;
            FUN_1401317f0(apFile, &irefID, sizeof(irefID));
            apData->pBaseObj = static_cast<TESBoundObject*>(FUN_140152c90(irefID));
            break;
        }
        case 'DOLX':
            FUN_1401317f0(apFile, &landnormal, sizeof(landnormal));
            break;
        case 'LCSX':
            FUN_1401317f0(apFile, &fscale, sizeof(fscale));
            break;
        }
        if (!apFile->NextChunk())
            break;
    }

    if (apData->pBaseObj)
    {
        landnormal.x = PackNormal(landnormal.x);
        landnormal.y = PackNormal(landnormal.y);
        landnormal.z = PackNormal(landnormal.z);
        apData->PosNorm = NiPoint3(static_cast<float>(static_cast<int>(refposrot.position.x)),
                                   static_cast<float>(static_cast<int>(refposrot.position.y)),
                                   static_cast<float>(static_cast<int>(refposrot.position.z))) +
                          landnormal;
        apData->fScaleColor = floorf(fscale * 100.0f) + 0.97f;
        apData->Rotation = refposrot.rotation;
        return true;
    }
    return false;
}
}   // namespace f4m_14040e9e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
