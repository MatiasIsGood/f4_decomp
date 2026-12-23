// src/f4staging/f4blk_141c40000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x141c48540
namespace f4m_141c48540 {
struct NiObject; // forward

// BSAnimNote::IsEqual // src: PDB 1.10.155
bool FUN_141c47d90(void* pThis, NiObject* apObject);

// BSGrabIKNote : BSAnimNote -> NiObject -> NiRefObject
// PDB class layout: eArm at +0x18, fGain at +0x1C, eState at +0x20
// src: PDB 1.10.155
struct BSGrabIKNote
{
    char pad_0x0[0x18];   // BSAnimNote base
    int32_t eArm;         // GRABIK_ARM
    float fGain;
    int32_t eState;       // GRABIK_STATE
};

// BSGrabIKNote::IsEqual // src: PDB 1.10.155
bool FUN_141c48540(BSGrabIKNote* pThis, NiObject* apObject)
{
    BSGrabIKNote* pOther = reinterpret_cast<BSGrabIKNote*>(apObject);
    return FUN_141c47d90(pThis, apObject)
        && pThis->eArm == pOther->eArm
        && pThis->fGain == pOther->fGain
        && pThis->eState == pOther->eState;
}
}   // namespace f4m_141c48540

// @f4 0x141c48d10
namespace f4m_141c48d10 {
// src: PC_PDB_2019 0x141c48d10

class NiObject;

class NiObject : public NiRefObject
{
public:
    virtual bool IsEqual(NiObject* apObject);
};

// An animation note: its type and the time it fires at.
class BSAnimNote : public NiObject
{
public:
    virtual bool IsEqual(NiObject* apObject);

    int m_eType;    // +0x10
    float m_fTime;  // +0x14
};

// A note that drives the look-IK: the gain the head weights the target with and the state it is in.
class BSLookIKNote : public BSAnimNote
{
public:
    enum LOOKIK_STATE
    {
        LOOKIK_STATE_NONE = 0
    };

    virtual bool IsEqual(NiObject* apObject);

    float fGain;          // +0x18
    LOOKIK_STATE eState;  // +0x1C
};

// Two look-IK notes are equal when the note data, the gain and the state all match.
bool BSLookIKNote::IsEqual(NiObject* apObject)
{
    BSLookIKNote* pNote = static_cast<BSLookIKNote*>(apObject);
    return BSAnimNote::IsEqual(apObject) && fGain == pNote->fGain && eState == pNote->eState;
}
}   // namespace f4m_141c48d10
