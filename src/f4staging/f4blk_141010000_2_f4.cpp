// src/f4staging/f4blk_141010000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141012c60
namespace f4m_141012c60 {
class Actor
{
public:
    float GetTweenerTimeRemaining() const;
};

class CombatPath
{
public:
    void Pause();
    void Fail();
};

class CombatCoverEdge
{
public:
    float GetHeading() const;

    unsigned char hEdgeAndVertices[0x30];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

class CombatCoverLocation : public NiRefObject
{
public:
    CombatCoverEdge CoverEdge;     // 0x10
    unsigned char CoverEdgeSegment[0x1c];
    NiPoint3 CoverLocation;        // 0x80
    NiPoint3 AttackLocation;       // 0x8c
    NiPoint3 ThreatLocation;       // 0x98
    unsigned int hActor;           // 0xa4
    unsigned int eActorStance;           // 0xa8

    const NiPoint3& GetPosition() const
    {
        switch (eActorStance)
        {
        case 2:
        case 3:
        case 4:
        case 5:
            return AttackLocation;
        default:
            return CoverLocation;
        }
    }
};

class CombatPathingTweener : public NiRefObject
{
public:
    CombatPathingTweener(Actor* apActor, const NiPoint3& arLocation, float afHeading, float afTime, float afEndTime);
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

    unsigned char pad_0010[0x20];
};

class CombatPathController : public NiRefObject
{
public:
    unsigned long long pad_0010;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class CombatCoverUtilities
{
public:
    static void UpdateCoverLocation(Actor& arActor, CombatCoverLocation& arCoverLocation);
};

namespace CombatCoverActorUtilities
{
bool EnterCoverLocation(Actor* apActor, CombatCoverLocation* apCoverLocation);
}

class CombatEnterCoverPathController : public CombatPathController
{
public:
    bool EnterCoverLocation(Actor* apActor, CombatPath* apPath);

    NiPointer<CombatCoverLocation> spCoverLocation;     // 0x18
    NiPointer<NiRefObject> spDisableAimController;      // 0x20
    NiPointer<CombatPathingTweener> spTweener;          // 0x28
    float fEnterCoverDistance;                          // 0x30
    float fEnterCoverTweenTime;                         // 0x34
};

// src: PC_PDB_2019 0x141012c60
bool CombatEnterCoverPathController::EnterCoverLocation(Actor* apActor, CombatPath* apPath)
{
    CombatCoverUtilities::UpdateCoverLocation(*apActor, *spCoverLocation);
    if (CombatCoverActorUtilities::EnterCoverLocation(apActor, spCoverLocation))
    {
        fEnterCoverDistance = -3.402823466e+38f;
        switch (spCoverLocation->eActorStance)
        {
        case 2:
        case 3:
        case 4:
        case 5:
        {
            float fTimeRemaining = apActor->GetTweenerTimeRemaining();
            spTweener = new CombatPathingTweener(apActor, spCoverLocation->GetPosition(),
                                                 spCoverLocation->CoverEdge.GetHeading(),
                                                 fTimeRemaining, fTimeRemaining + fEnterCoverTweenTime);
            apPath->Pause();
            break;
        }
        }
    }
    else
    {
        apPath->Fail();
    }
    return fEnterCoverDistance < 0.0f;
}
}   // namespace f4m_141012c60

// @f4 0x141012e60
namespace f4m_141012e60 {
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PC_PDB_2019 0x141b11250
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray of plain items on the game heap: the destructor frees the block, then runs the base destructors.
// src: PC_PDB_2019 (class name BSTArray)
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HeapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name; destructor bound)
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    uint8_t pad08[0x8];
};

// src: PC_PDB_2019 (class name); layout src: reasoned (the destructor's code)
class CombatMantlePathController : public CombatObjectBase {
public:
    ~CombatMantlePathController();
    NiPointer<NiRefObject> unk10;  // src: reasoned (offset)
    HeapArray unk18;  // BSTArray  src: reasoned (offset)
    NiPointer<NiRefObject> unk30;  // src: reasoned (offset)
};

// Destroys the members in reverse order.  src: PC_PDB_2019 0x141012e60
CombatMantlePathController::~CombatMantlePathController()
{
}
}   // namespace f4m_141012e60
