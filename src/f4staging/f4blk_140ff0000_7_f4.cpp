// src/f4staging/f4blk_140ff0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>

// @f4 0x140ff7740
namespace f4m_140ff7740 {
// src: PC_PDB_2019 0x140ff7740
// Game/AI/Combat/CombatAimController.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void FUN_141b10fd0(BSTArrayHeapAllocator* pAllocator);
void FUN_141b10d00(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
};

extern unsigned int DAT_145c08e70;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&DAT_145c08e70)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    unsigned int uiHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

class AITimeStamp
{
public:
    AITimeStamp() : fTime(-FLT_MAX) {}

    float fTime;
};

class NiPoint2
{
public:
    float x;
    float y;
};

class TESObjectREFR;

class CombatObject : public NiRefObject
{
public:
    virtual ~CombatObject();
};

class CombatProjectileDebugData : public CombatObject
{
public:
    struct ProjectileData;

    CombatProjectileDebugData();
    virtual ~CombatProjectileDebugData();

    BSTArray<ProjectileData*, BSTArrayHeapAllocator> ProjectileArray;
    NiPoint3 AttackerLocation;
    NiPoint3 AnticipatedAttackerLocation;
    NiPoint3 AnticipatedFireLocation;
    NiPoint3 ActualAttackerLocation;
    NiPoint3 ActualFireLocation;
    NiPoint3 TargetLocation;
    NiPoint3 AnticipatedTargetLocation;
    NiPoint3 ActualTargetLocation;
    NiPoint3 AimLocation;
    NiPoint3 ImpactLocation;
    NiPoint3 AttackerRotation;
    NiPoint3 AnticipatedAttackerRotation;
    NiPoint3 ActualAttackerRotation;
    NiPoint2 AttackerAimAngles;
    NiPoint2 AnticipatedAttackerAimAngles;
    NiPoint2 ActualAttackerAimAngles;
    float fAnticipatedFireTime;
    float fAnticipatedImpactTime;
    float fActualFireTime;
    float fActualImpactTime;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    AITimeStamp fTimeStamp;
};

CombatProjectileDebugData::CombatProjectileDebugData()
{
}
}   // namespace f4m_140ff7740
