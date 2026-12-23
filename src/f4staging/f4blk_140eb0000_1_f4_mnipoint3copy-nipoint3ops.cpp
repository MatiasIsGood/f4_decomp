// src/f4staging/f4blk_140eb0000_1_f4_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x140eb13e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140eb13e0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiAVObject: its world translation at 0xa0)
class NiAVObject : public NiRefObject
{
public:
    char cData10[0xa0 - 0x10];
    NiPoint3 kWorldTranslate;   // 0xa0
};

// src: PC_PDB_2019 (NiLight, BSLight)
class NiLight : public NiAVObject
{
};

class BSLight : public NiRefObject
{
};

// src: PC_PDB_2019 (REFR_LIGHT: the reference's light, its renderer light and a fade; field names assumed)
struct REFR_LIGHT
{
    NiPointer<NiLight> spLight;     // 0x00
    NiPointer<BSLight> spBSLight;   // 0x08
    float fFade;                    // 0x10
};

// src: PC_PDB_2019 (ActorMagicCaster)
class ActorMagicCaster
{
public:
    void AdjustLight(const NiPoint3& arAdjustPos);
};

class AIProcess;

void FUN_140ed0dd0(AIProcess* apProcess, const NiPoint3** appOffset);   // AIProcess::ForEachMuzzleFlash (a lambda holding the offset)

// The first-person light holder at 0xc28 of the player: its light at 0xb8 (names assumed).
struct FirstPersonLightData
{
    char cData00[0xb8];
    NiLight* pLight;   // 0xb8
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    bool GetSpellEffectLight(REFR_LIGHT& arLight) const;
};

// src: PC_PDB_2019 (PlayerCharacter: its magic casters at 0x3c8, its process at 0x300, its first-person light at 0xc28)
class PlayerCharacter : public TESObjectREFR
{
public:
    void AdjustFirstPersonLight(const NiPoint3& arAdjustPos);

    char cData00[0x300];
    AIProcess* pCurrentProcess;               // 0x300
    char cData308[0x3c8 - 0x308];
    ActorMagicCaster* MagicCasters[4];        // 0x3c8
    char cData3e8[0xc28 - 0x3e8];
    FirstPersonLightData* pFirstPersonLight;  // 0xc28
};

// Moves the player's first-person lights (its own, its magic casters', its spell effect's and its process's) back by
// the offset.
// src: PC_PDB_2019 0x140eb13e0
void PlayerCharacter::AdjustFirstPersonLight(const NiPoint3& arAdjustPos)
{
    if (pFirstPersonLight && pFirstPersonLight->pLight)
        pFirstPersonLight->pLight->kWorldTranslate = pFirstPersonLight->pLight->kWorldTranslate - arAdjustPos;
    auto casterVisitor = [arAdjustPos](ActorMagicCaster* apCaster) { apCaster->AdjustLight(arAdjustPos); };
    for (int i = 0; i < 4; ++i)
    {
        if (MagicCasters[i])
            casterVisitor(MagicCasters[i]);
    }
    REFR_LIGHT lightData;
    if (GetSpellEffectLight(lightData) && lightData.spLight)
        lightData.spLight->kWorldTranslate = lightData.spLight->kWorldTranslate - arAdjustPos;
    if (pCurrentProcess)
    {
        const NiPoint3* pOffset = &arAdjustPos;
        FUN_140ed0dd0(pCurrentProcess, &pOffset);
    }
}
}   // namespace f4m_140eb13e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
