// src/f4staging/f4blk_141010000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x141012140
namespace f4m_141012140 {
extern SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangeMult;
extern SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangePenalty;
extern SettingT<GameSettingCollection> fCombatCoverGoalHeuristicCoverRankMult;

class CombatCoverEdgeLocation
{
public:
    unsigned short usCoverEdgeIndex;
    unsigned short usCoverEdgeSegmentIndex;
    float fCoverOffset;
};

class CombatNavmeshSearchNode
{
public:
    uint64_t BaseLocationData[4];
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    char Flags;
};

template <class Node, class Link>
struct AStarNode
{
    float fCost;
    float fHeuristic;
};

class CombatCoverSearch
{
public:
    uint64_t SearchStateData[23];
    BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator> CoverEdgeLocationArray;

    unsigned int CalculateCoverRank(const CombatCoverEdgeLocation& arLocation) const;
};

class CombatNavmeshSearch
{
public:
    uint64_t NavmeshSearchData[35];
    AStarNode<CombatNavmeshSearchNode, void>* pLastSearchedNode;
};

class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    NiPointer<CombatCoverSearch> spCoverSearch;

    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
};

// src: PC_PDB_2019 0x141012140
float CombatPathingGoalPolicyFindCover::GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const
{
    float fResult = 0.0f;
    switch (arNode.ucGoalIndex + 1)
    {
    case 1:
        fResult = pSearch->pLastSearchedNode->fHeuristic;
        break;
    case 2:
    {
        fResult = GetHeuristic(arNode);
        if (fResult > 0.0f)
        {
            fResult = fResult * fCombatCoverGoalHeuristicOutsideRangeMult.uValue.f +
                fCombatCoverGoalHeuristicOutsideRangePenalty.uValue.f;
        }
        const CombatCoverEdgeLocation* pLocations =
            static_cast<const CombatCoverEdgeLocation*>(spCoverSearch->CoverEdgeLocationArray.data);
        unsigned int uiRank = spCoverSearch->CalculateCoverRank(*(pLocations + arNode.usUserData));
        fResult += static_cast<float>(6 - uiRank) * fCombatCoverGoalHeuristicCoverRankMult.uValue.f;
        break;
    }
    }
    return fResult;
}
}   // namespace f4m_141012140

// @f4 0x1410122a0
namespace f4m_1410122a0 {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void FUN_14108bbf0(unsigned __int64, void*);
void FUN_1410122a0(Obj* self, unsigned __int64 a) { FUN_14108bbf0(a, self->m_v); }
}   // namespace f4m_1410122a0

// @f4 0x1410122c0
namespace f4m_1410122c0 {
struct RefCountedObject
{
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct RefHolder_1410122c0
{
    uint64_t unk00;
    RefCountedObject* object;
};

RefCountedObject* FUN_14108b190(void* source);

void FUN_1410122c0(RefHolder_1410122c0* holder, void* source)
{
    RefCountedObject* incoming = FUN_14108b190(source);
    RefCountedObject* previous = holder->object;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }
}
}   // namespace f4m_1410122c0

// @f4 0x141012350
namespace f4m_141012350 {
extern long DAT_145c08e70;
extern float DAT_1437207e0, DAT_143720840, DAT_143720858, DAT_143720870;

// src: RTTI
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) throw() : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    T* m_pObject;
};

class CombatObject : public NiRefObject {};
class CombatCoverLocation : public CombatObject {};
class CombatAimController : public NiRefObject {};
class CombatPathingTweener : public NiRefObject {};
class CombatPathController : public NiRefObject {
public:
    CombatPathController() {}
    virtual ~CombatPathController();
    NiPointer<NiRefObject> spUnk10;
};
// src: RTTI
class CombatEnterCoverPathController : public CombatPathController {
public:
    CombatEnterCoverPathController(CombatCoverLocation* apCoverLocation, float afEnterCoverDistance, float afEnterCoverTweenTime, float afCoverSprintDistanceMin, float afCoverSprintDistanceMax);
    virtual ~CombatEnterCoverPathController();

    NiPointer<CombatCoverLocation> spCoverLocation;     // 0x18
    NiPointer<CombatAimController> spDisableAimController;  // 0x20
    NiPointer<CombatPathingTweener> spTweener;          // 0x28
    float fEnterCoverDistance;      // 0x30
    float fEnterCoverTweenTime;     // 0x34
    float fCoverSprintDistanceMin;  // 0x38
    float fCoverSprintDistanceMax;  // 0x3c
};

// src: PC_PDB_2019 0x141012350
CombatEnterCoverPathController::CombatEnterCoverPathController(CombatCoverLocation* apCoverLocation, float afEnterCoverDistance, float afEnterCoverTweenTime, float afCoverSprintDistanceMin, float afCoverSprintDistanceMax)
    : spCoverLocation(apCoverLocation),
      fEnterCoverDistance(afEnterCoverDistance >= 0.0f ? afEnterCoverDistance : DAT_1437207e0),
      fEnterCoverTweenTime(afEnterCoverTweenTime >= 0.0f ? afEnterCoverTweenTime : DAT_143720840),
      fCoverSprintDistanceMin(afCoverSprintDistanceMin >= 0.0f ? afCoverSprintDistanceMin : DAT_143720858),
      fCoverSprintDistanceMax(afCoverSprintDistanceMax >= 0.0f ? afCoverSprintDistanceMax : DAT_143720870)
{
}
}   // namespace f4m_141012350

// @f4 0x141012400
namespace f4m_141012400 {
template <int A, int B> class BSUntypedPointerHandle { public: unsigned int h; };
template <class T, class U> class BSPointerHandle { public: unsigned int h; };
class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class NiPoint3 { public: float x, y, z; NiPoint3() {} NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    char pad[0x20];
    BSHandleRefObject RefObj;
    char pad2[0xd0 - 0x30];
    NiPoint3 Location;   // 0xd0
};
class Actor : public TESObjectREFR {};

template <class T> class NiPointer
{
public:
    T* p;
    char spare[8];
    NiPointer() : p(0) {}
    void Release() { if (p) p->RefObj.DecRefCount(); }
};

extern "C" void FUN_140023740(ActorHandle& h, NiPointer<Actor>& out);

class CombatCoverLocation
{
public:
    char pad[0x80];
    NiPoint3 Primary;     // 0x80
    NiPoint3 Secondary;   // 0x8c
    char pad2[0xa8 - 0x98];
    int eType;            // 0xa8
    __forceinline const NiPoint3& GetLocation() const
    {
        switch (eType) {
        case 2: case 3: case 4: case 5: return Secondary;
        default: return Primary;
        }
    }
};

class CombatPathController
{
public:
    char pad[0x13a];
    bool bFailed;   // 0x13a
};

class CombatPath
{
public:
    virtual void v0();
    char padBase[8];
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual CombatPathController* GetPathController();   // slot 17
    ActorHandle hActor;   // 0x10
};

extern "C" float FUN_1410b6b10(const TESObjectREFR* apRef, const NiPoint3& arPoint);
extern "C" float FUN_1411dac00(Actor* apActor, int aeSpeed);
extern "C" bool FUN_1410b4950(TESObjectREFR* apRef, const NiPoint3& arStart, NiPoint3& arEnd, float afSpeed, float afTolerance);
class CombatEnterCoverPathController;
extern "C" bool FUN_141012c60(CombatEnterCoverPathController* apSelf, Actor* apActor, CombatPath* apPath);
extern const float DAT_142c4b1f0;

class CombatEnterCoverPathController
{
public:
    virtual void v0();
    char pad[0x10];
    CombatCoverLocation* spCoverLocation;   // 0x18
    char pad1[0x10];
    float fEnterCoverDistance;              // 0x30
    virtual void Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141012400
void CombatEnterCoverPathController::Start(CombatPath* apPath)
{
    NiPointer<Actor> spactor;
    ActorHandle hActor = apPath->hActor;
    FUN_140023740(hActor, spactor);
    Actor* pActor = spactor.p;
    if (pActor) {
        NiPoint3 coverLocation(spCoverLocation->GetLocation());
        bool bEntered = false;
        switch (spCoverLocation->eType) {
        case 2: case 3: case 4: case 5: {
            float fDistanceSq = FUN_1410b6b10(pActor, spCoverLocation->GetLocation());
            if (!(fDistanceSq >= fEnterCoverDistance * fEnterCoverDistance)) {
                if (FUN_1410b4950(pActor, pActor->Location, coverLocation, FUN_1411dac00(pActor, 5), DAT_142c4b1f0)) {
                    FUN_141012c60(this, pActor, apPath);
                    bEntered = true;
                }
            }
            break;
        }
        default: break;
        }
        if (!bEntered)
            apPath->GetPathController()->bFailed = true;
        pActor->RefObj.DecRefCount();
    }
}

static_assert(sizeof(CombatCoverLocation) == 0xac, "size");
}   // namespace f4m_141012400

// @f4 0x141012880
namespace f4m_141012880 {
typedef uint64_t code_t(...);

uint64_t FUN_140023740(uint64_t, uint64_t);
void FUN_141011a90(int64_t, int64_t);
bool FUN_141012c60(int64_t a1,uint64_t a2,uint64_t a3);

void FUN_141012880(int64_t a1,int64_t a2)
{
  uint32_t *pu2;
  int i3;
  int64_t l4;
  char c5;
  uint32_t h10 [2];
  uint64_t s18 [2];
  int64_t path = a2;

  h10[0] = *(uint32_t *)(a2 + 0x10);
  s18[0] = 0;
  FUN_140023740((uint64_t)(h10),(uint64_t)(s18));
  l4 = s18[0];
  if (0 != s18[0]) {
    if ((*(float *)(a1 + 0x30) < 0.0 && *(float *)(a1 + 0x30) != 0.0) || (c5 = FUN_141012c60(a1,s18[0],path), c5 != '\0')) {
      FUN_141011a90(l4,*(uint64_t *)(a1 + 0x18));
      pu2 = (uint32_t *)(*(int64_t *)(0x18 + a1) + 0xac);
      *pu2 = *pu2 | 0x2000;
    }
    int64_t *sub90 = (int64_t *)(l4 + 0x20);
    i3 = _InterlockedExchangeAdd((long *)(sub90 + 1), -1);
    if ((i3 - 1U & 0x3ff) == 0) {
      (**(code_t **)(*sub90 + 8))(sub90);
    }
    return;
  }
  return;
}
}   // namespace f4m_141012880

// @f4 0x1410129d0
namespace f4m_1410129d0 {
struct RefObject
{
    void* vtable;
    long refCount;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    RefObject* unk20;
};

extern "C" void FUN_140313390_Destructor(void* self);

extern "C" void FUN_1410129d0(RefObject* rcx, RefObject* rdx)
{
    RefObject* self = rcx;
    RefObject* other = rdx;

    RefObject* current_ptr = self->unk20;

    if (current_ptr == other)
    {
        return;
    }

    if (other != nullptr)
    {
        _InterlockedIncrement(&other->refCount);
    }

    self->unk20 = other;

    if (current_ptr != nullptr)
    {
        if (_InterlockedDecrement(&current_ptr->refCount) == 0)
        {
            void** vtable_ptr = (void**)current_ptr->vtable;
            void (*destructor)(void*) = (void (*)(void*))vtable_ptr[1];
            destructor(current_ptr);
        }
    }
}
}   // namespace f4m_1410129d0

// @f4 0x141012a10
namespace f4m_141012a10 {
// The byte buffer the record is written into.  src: reasoned name
struct WriteBuffer
{
    char pad0[8];
    char* m_pData;             // +0x08
    unsigned int m_uiCapacity; // +0x10
    unsigned int m_uiPos;      // +0x14
};

// Grows the buffer to hold the requested position.  src: reasoned name
void FUN_140d0a110(WriteBuffer* aBuffer, unsigned int aPosition);

// Writes one pointer through the buffer.  src: reasoned name
void FUN_14108bbf0(WriteBuffer* aBuffer, const void* aValue);

// Writes the record's shared preamble.  src: reasoned name
void FUN_1411de7e0(void* aRecord, WriteBuffer* aBuffer);

// Appends one float.  src: reasoned name
static __forceinline void AppendFloat(WriteBuffer* aBuffer, float aValue)
{
    unsigned int position = aBuffer->m_uiPos + 4;
    if (position > aBuffer->m_uiCapacity)
        FUN_140d0a110(aBuffer, position);
    *(float*)(aBuffer->m_pData + aBuffer->m_uiPos) = aValue;
    aBuffer->m_uiPos = position;
}

// The record that is serialised: three pointers and four floats.
// src: reasoned name
struct SerialisedRecord
{
    char pad0[0x18];
    const void* m_pField18;  // +0x18
    const void* m_pField20;  // +0x20
    const void* m_pField28;  // +0x28
    float m_fField30;        // +0x30
    float m_fField34;        // +0x34
    float m_fField38;        // +0x38
    float m_fField3C;        // +0x3C
};

// Serialises the record into the buffer.  src: reasoned name
void FUN_141012a10(SerialisedRecord* aRecord, WriteBuffer* aBuffer)
{
    FUN_1411de7e0(aRecord, aBuffer);
    FUN_14108bbf0(aBuffer, aRecord->m_pField18);
    FUN_14108bbf0(aBuffer, aRecord->m_pField20);
    FUN_14108bbf0(aBuffer, aRecord->m_pField28);
    AppendFloat(aBuffer, aRecord->m_fField30);
    AppendFloat(aBuffer, aRecord->m_fField34);
    AppendFloat(aBuffer, aRecord->m_fField38);
    AppendFloat(aBuffer, aRecord->m_fField3C);
}
}   // namespace f4m_141012a10

// @f4 0x141012b10
namespace f4m_141012b10 {
// addr: 0x141012b10
// src: reasoned from PC_PDB_2019 0x141012b10 (CombatEnterCoverPathController::LoadGame)

class NiRefObject_141012b10 {
public:
    virtual void Reserved() = 0;
    virtual void DeleteThis() = 0;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&uiRefCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

    volatile long uiRefCount;
};

template <class T>
class NiPointer_141012b10 {
public:
    NiPointer_141012b10& operator=(T* object) {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BGSLoadGameBuffer_141012b10 {
public:
    // LoadDataEndian
    void FUN_140d06e20(void* pData, unsigned int uiSize, unsigned int uiCount);
};

class CombatObject_141012b10 : public NiRefObject_141012b10 {
public:
    // CombatObjectT::Load
    static CombatObject_141012b10* FUN_14108b190(BGSLoadGameBuffer_141012b10* apLoadGameBuffer);
};
class CombatCoverLocation_141012b10 : public CombatObject_141012b10 {};
class CombatAimController_141012b10 : public CombatObject_141012b10 {};
class CombatPathingTweener_141012b10 : public CombatObject_141012b10 {};

class CombatPathController_141012b10 {
public:
    // CombatPathController::LoadGame
    void FUN_1411de820(BGSLoadGameBuffer_141012b10* apLoadGameBuffer);
    virtual void Reserved();
    char reserved[16];
};

class CombatEnterCoverPathController_141012b10 : public CombatPathController_141012b10 {
public:
    void FUN_141012b10(BGSLoadGameBuffer_141012b10* apLoadGameBuffer);

    NiPointer_141012b10<CombatCoverLocation_141012b10> spCoverLocation;
    NiPointer_141012b10<CombatAimController_141012b10> spDisableAimController;
    NiPointer_141012b10<CombatPathingTweener_141012b10> spTweener;
    float fEnterCoverDistance;
    float fEnterCoverTweenTime;
    float fCoverSprintDistanceMin;
    float fCoverSprintDistanceMax;
};

void CombatEnterCoverPathController_141012b10::FUN_141012b10(BGSLoadGameBuffer_141012b10* apLoadGameBuffer)
{
    FUN_1411de820(apLoadGameBuffer);

    spCoverLocation = static_cast<CombatCoverLocation_141012b10*>(CombatObject_141012b10::FUN_14108b190(apLoadGameBuffer));
    spDisableAimController = static_cast<CombatAimController_141012b10*>(CombatObject_141012b10::FUN_14108b190(apLoadGameBuffer));
    spTweener = static_cast<CombatPathingTweener_141012b10*>(CombatObject_141012b10::FUN_14108b190(apLoadGameBuffer));

    apLoadGameBuffer->FUN_140d06e20(&fEnterCoverDistance, 4, 4);
    apLoadGameBuffer->FUN_140d06e20(&fEnterCoverTweenTime, 4, 4);
    apLoadGameBuffer->FUN_140d06e20(&fCoverSprintDistanceMin, 4, 4);
    apLoadGameBuffer->FUN_140d06e20(&fCoverSprintDistanceMax, 4, 4);
}
}   // namespace f4m_141012b10

// @f4 0x141012c20
namespace f4m_141012c20 {
extern uint32_t DAT_145ad74e4, DAT_145ad74e0;
extern const char DAT_142d5a550[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatEnterCoverPathController; caches the registered type ID.
uint32_t FUN_141012c20() {
    if (!(DAT_145ad74e4 & 1)) {
        DAT_145ad74e4 |= 1;
        return DAT_145ad74e0 = FUN_14108a550(DAT_142d5a550);
    }
    return DAT_145ad74e0;
}
}   // namespace f4m_141012c20

// @f4 0x141012de0
namespace f4m_141012de0 {
extern long DAT_145c08e70;

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0)
    {
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    long m_uiRefCount;
};

class CombatObject : public NiRefObject
{
public:
    virtual ~CombatObject();
};

class CombatCoverLocation : public CombatObject
{
public:
    virtual ~CombatCoverLocation();
};

class CombatPathController : public NiRefObject
{
public:
    CombatPathController() : pController(0) {}
    virtual ~CombatPathController();

    void* pController;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct bhkCollisionQueryResultHandle
{
    void* pHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* m_pObject;
};

class CombatMantlePathController : public CombatPathController
{
public:
    CombatMantlePathController(CombatCoverLocation* apCoverLocation);
    virtual ~CombatMantlePathController();

    BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator> CollisionQueryArray;
    NiPointer<CombatCoverLocation> spCoverLocation;
};

// src: PC_PDB_2019 0x141012de0
CombatMantlePathController::CombatMantlePathController(CombatCoverLocation* apCoverLocation)
    : spCoverLocation(apCoverLocation)
{
}
}   // namespace f4m_141012de0
