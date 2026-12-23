// src/f4staging/f4blk_141080000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x141086350
namespace f4m_141086350 {
extern uint8_t * DAT_1458d3478;
extern uint8_t * DAT_145a5cd58;
extern uint8_t DAT_143789d2c;
struct PathingSmartPointerMaps;
extern __declspec(thread) PathingSmartPointerMaps *DAT_146a8c8d8;
extern __declspec(thread) int64_t DAT_146a8c8e8;
void FUN_1408c1650(uint8_t *, uint8_t *);
void FUN_140cf7e00(uint8_t *);
uint32_t FUN_140d09c10(uint8_t *);
void FUN_140d09c70(uint8_t *, uint32_t);
void FUN_140d09d80(uint8_t *, uint32_t, uint32_t);
void FUN_140d0a110(uint8_t *, uint32_t);
void FUN_140de3450(uint8_t *);
void FUN_140e8f060(uint8_t *, uint8_t *);
void FUN_140e8f180(uint8_t *, uint8_t *);
void FUN_141001670(uint8_t *, uint8_t *);
void FUN_14102ef20(uint8_t *, uint8_t *);
class BGSSaveGameBuffer;
uint8_t FUN_141087e30(int64_t, BGSSaveGameBuffer * * *);
void FUN_1410a93f0(uint8_t *, uint8_t *);
uint64_t FUN_141b10d00(uint8_t *);
void FUN_141b10fc0(uint8_t *);
void FUN_141b114b0(uint8_t *);
void FUN_14249c4f0(uint8_t *);

struct RefObj {
    virtual void Delete(uint32_t);
    long refCount;
};

struct ArrayBase {
    uint32_t uiSize;
    ArrayBase() { FUN_141b10d00((uint8_t *)this); }
    ~ArrayBase() { FUN_141b10fc0((uint8_t *)this); }
};

struct ScrapAlloc {
    void *pHeap;
    uint8_t *pData;
    uint32_t uiCapacity;
    ScrapAlloc() : pHeap(0), pData(0), uiCapacity(0) {}
};

struct Tuple1 { void *key; RefObj *val; };
struct PathingSolution { long refCount; };
__forceinline void DeleteSolution(PathingSolution *o)
{
    FUN_14249c4f0((uint8_t *)o);
    MemoryManager::Instance().Deallocate(o, false);
}
struct Tuple2 { void *key; PathingSolution *val; };

struct Array1 {
    ScrapAlloc alloc;
    ArrayBase base;
    ~Array1() {
        if (alloc.pData) {
            uint32_t n = base.uiSize;
            {
                Tuple1 *p = (Tuple1 *)alloc.pData;
                for (uint32_t i = 0; i < n; ++i) {
                    RefObj *o = p[i].val;
                    if (o && _InterlockedDecrement(&o->refCount) == 0) {
                        o->Delete(1);
                    }
                }
            }
            FUN_141b114b0((uint8_t *)&alloc);
            base.uiSize = 0;
        }
    }
};

struct Array2 {
    ScrapAlloc alloc;
    ArrayBase base;
    __forceinline ~Array2() {
        if (alloc.pData) {
            uint32_t n = base.uiSize;
            {
                Tuple2 *p = (Tuple2 *)alloc.pData;
                for (uint32_t i = 0; i < n; ++i) {
                    PathingSolution *o = p[i].val;
                    if (o && _InterlockedDecrement(&o->refCount) == 0) {
                        DeleteSolution(o);
                    }
                }
            }
            FUN_141b114b0((uint8_t *)&alloc);
            base.uiSize = 0;
        }
    }
};

struct Array3 {
    ScrapAlloc alloc;
    uint32_t uiSize;
    Array3() { FUN_141b10d00((uint8_t *)&uiSize); }
    ~Array3() { FUN_140de3450((uint8_t *)this); }
};

struct PathingSmartPointerMaps {
    Array1 a1;
    Array2 a2;
    Array3 a3;
    PathingSmartPointerMaps() { DAT_146a8c8d8 = this; }
    __forceinline ~PathingSmartPointerMaps() { DAT_146a8c8d8 = 0; }
};

struct ScatterTable {
    uint32_t pad0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void *pSentinel;
    uint64_t pad18;
    void *pEntries;
    ScatterTable() : uiSize(0), uiFree(0), uiLastFree(0), pSentinel(&DAT_143789d2c), pEntries(0) {}
    ~ScatterTable() { FUN_140cf7e00((uint8_t *)this); }
};

struct CombatObjectSaveManager {
    uint64_t pad0;
    ScatterTable table;
    CombatObjectSaveManager() { DAT_146a8c8e8 = (int64_t)this; }
    ~CombatObjectSaveManager() { DAT_146a8c8e8 = 0; }
};

static inline void SaveU32(uint8_t *buf, const uint32_t &v)
{
    uint32_t np = *(uint32_t *)(buf + 0x14) + 4;
    if (np > *(uint32_t *)(buf + 0x10)) {
        FUN_140d0a110(buf, np);
    }
    *(uint32_t *)(*(uint8_t **)(buf + 8) + *(uint32_t *)(buf + 0x14)) = v;
    *(uint32_t *)(buf + 0x14) = np;
}

static inline void SaveP(uint8_t *buf, const void *p, uint32_t n)
{
    uint32_t np = *(uint32_t *)(buf + 0x14) + n;
    if (np > *(uint32_t *)(buf + 0x10)) {
        FUN_140d0a110(buf, np);
    }
    if (n == 4) {
        *(uint32_t *)(*(uint8_t **)(buf + 8) + *(uint32_t *)(buf + 0x14)) = *(const uint32_t *)p;
    } else {
        memcpy(*(uint8_t **)(buf + 8) + *(uint32_t *)(buf + 0x14), p, n);
    }
    *(uint32_t *)(buf + 0x14) = np;
}


class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

    void ExpandBuffer(uint32_t size);

    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};
// src: reasoned layout (CombatGroup: the two dwords CombatManager::SaveGame writes before CombatGroup::SaveGame)
class CombatGroup
{
public:
    unsigned int uiGroupType;   // 00
    unsigned int uiGroupID;     // 04
};

// src: PC_PDB_2019 (NiTPrimitiveArray<CombatGroup*>)
struct CombatGroupArray
{
    void* pVtbl;                    // 00
    CombatGroup** m_pBase;          // 08
    unsigned short m_usMaxSize;     // 10
    unsigned short m_usSize;        // 12
    unsigned short m_usESize;       // 14
    unsigned short m_usGrowBy;      // 16
};

// src: PC_PDB_2019 (BSTHashMap<ActorHandle,__int64>: 8-byte header, then the scatter table)
struct LocalActorTargetingMap
{
    uint64_t uiHeader;              // 00
    uint32_t uiPad08;               // 08
    uint32_t uiCapacity;            // 0c
    uint32_t uiFree;                // 10
};

// src: PC_PDB_2019 (CombatManager, 0x60 bytes)
class CombatManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint64_t uiSingletonPad;                            // 00
    CombatGroupArray CombatGroups;                      // 08
    LocalActorTargetingMap* pLocalActorTargetingMap;    // 20
    uint8_t* pCombatBlackboard;                         // 28
    uint64_t CombatGroupLock;                           // 30
    uint64_t LocalActorLock;                            // 38
    uint32_t fCombatMusicStartedTimeStamp;              // 40
    uint32_t CombatMusicStopTimer[2];                   // 44
    uint32_t CombatMusicUpdateTimer[2];                 // 4c
    unsigned int uiCombatantCount;                      // 54
    unsigned int uiNextGroupID;                         // 58
};

// src: PC_PDB_2019 0x141086350
void CombatManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    PathingSmartPointerMaps pathingSmartPointerMaps;
    CombatObjectSaveManager combatObjectSaveManager;

    uint32_t uiGroupID = uiNextGroupID;
    SaveU32((uint8_t *)apSaveGameBuffer, uiGroupID);
    uint32_t igroupNum = 0;
    uint32_t start = FUN_140d09c10((uint8_t *)apSaveGameBuffer);
    for (uint32_t i = 0; i < CombatGroups.m_usSize; i++) {
        CombatGroup *group = CombatGroups.m_pBase[i];
        if (group) {
            uint32_t igroupID = group->uiGroupID;
            apSaveGameBuffer->Write(igroupID);
            uint32_t v = group->uiGroupType;
            apSaveGameBuffer->Write(v);
            FUN_14102ef20((uint8_t *)group, (uint8_t *)apSaveGameBuffer);
            igroupNum++;
        }
    }
    FUN_140d09d80((uint8_t *)apSaveGameBuffer, igroupNum, start);
    FUN_1410a93f0(DAT_1458d3478, (uint8_t *)apSaveGameBuffer);
    FUN_1408c1650(DAT_145a5cd58, (uint8_t *)apSaveGameBuffer);
    FUN_140d09d80((uint8_t *)apSaveGameBuffer, 0, FUN_140d09c10((uint8_t *)apSaveGameBuffer));
    LocalActorTargetingMap *map = pLocalActorTargetingMap;
    FUN_140d09c70((uint8_t *)apSaveGameBuffer, map->uiCapacity - map->uiFree);
    {
        BGSSaveGameBuffer **cap = &apSaveGameBuffer;
        FUN_141087e30((int64_t)&pLocalActorTargetingMap->uiPad08, &cap);
    }
    FUN_141001670(pCombatBlackboard, (uint8_t *)apSaveGameBuffer);
    FUN_140e8f180((uint8_t *)&fCombatMusicStartedTimeStamp, (uint8_t *)apSaveGameBuffer);
    FUN_140e8f060((uint8_t *)CombatMusicStopTimer, (uint8_t *)apSaveGameBuffer);
    FUN_140e8f060((uint8_t *)CombatMusicUpdateTimer, (uint8_t *)apSaveGameBuffer);
}
}   // namespace f4m_141086350

// @f4 0x141086c80
namespace f4m_141086c80 {
class BGSLoadGameBuffer {
    void* vtable;
    uint8_t data[32];
};

class Actor;
class CombatGroup;

template <class T>
class NiPointer;

class BSPointerHandle {
public:
    uint32_t handle;
};

bool FUN_140023740(BSPointerHandle& handle, NiPointer<Actor>& actor);
void FUN_14102fc80(CombatGroup* group, BGSLoadGameBuffer* buffer);

class NiRefObject {
public:
    virtual void Unk_01();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRefCount() {
        const long before = _InterlockedExchangeAdd(&refCount, -1L);
        const uint32_t after = static_cast<uint32_t>(before - 1);
        if ((after & 0x3ffu) == 0) {
            DeleteThis();
        }
    }
};

class Actor {
    uint8_t beforeRefObject[0x20];
public:
    NiRefObject refObject;
    void DecRefCount() { refObject.DecRefCount(); }
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    ~NiPointer() {
        raw = ptr;
        if (raw) {
            raw->DecRefCount();
        }
    }
    T* ptr;
    T* raw;
};

struct CombatGroupMember {
    BSPointerHandle handle;
    uint8_t rest[20];
};

class CombatGroup {
    uint8_t beforeMembers[0x20];
public:
    CombatGroupMember* members;
    uint8_t gap[8];
    uint32_t memberCount;
};

class CombatManager {
    uint8_t beforeGroups[0x10];
public:
    CombatGroup** groupData;
    uint8_t gap[2];
    uint16_t groupCount;
    uint8_t afterCount[0x38];
    uint32_t uiCombatantCount;

    // src: PC_PDB_2019 0x141086c80
    void FinishLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141086c80
void CombatManager::FinishLoadGame(BGSLoadGameBuffer* apLoadGameBuffer) {
    uiCombatantCount = 0;

    for (uint32_t i = 0; i < groupCount; ++i) {
        CombatGroup* group = groupData[i];
        if (group) {
            FUN_14102fc80(group, apLoadGameBuffer);
            uiCombatantCount += group->memberCount;
        }
    }

    for (uint32_t j = 0; j < groupCount; ++j) {
        CombatGroup* group = groupData[j];
        if (!group) {
            continue;
        }
        for (uint32_t k = 0; k < group->memberCount; ++k) {
            BSPointerHandle handle;
            handle.handle = group->members[k].handle.handle;
            FUN_140023740(handle, NiPointer<Actor>());
        }
    }
}
}   // namespace f4m_141086c80

// @f4 0x141086e90
namespace f4m_141086e90 {
class BSReadWriteLock {
public:
    unsigned __int64 state;
    void LockForRead();
    void UnlockRead();
};

template<class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class CombatGroup {
public:
    unsigned int uiGroupID;
};

template<class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();
    T* pData;
    unsigned short usMaxSize;
    unsigned short usSize;
    unsigned short usESize;
    unsigned short usGrowBy;
};

class CombatBlackboard;
class CombatManager {
public:
    unsigned __int64 singletonState;
    NiTPrimitiveArray<CombatGroup*> CombatGroups;
    void* pLocalActorTargetingMap;
    CombatBlackboard* pCombatBlackboard;
    BSReadWriteLock CombatGroupLock;
    CombatGroup* GetCombatGroup(unsigned int auiGroupID);
};

// src: PC_PDB_2019 0x141086e90
CombatGroup* CombatManager::GetCombatGroup(unsigned int auiGroupID) {
    BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> guard(CombatGroupLock);
    for (unsigned int index = 0; index < CombatGroups.usSize; ++index) {
        CombatGroup* group = CombatGroups.pData[index];
        if (group && group->uiGroupID == auiGroupID) {
            return group;
        }
    }
    return 0;
}
}   // namespace f4m_141086e90

// @f4 0x141086ff0
namespace f4m_141086ff0 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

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
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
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
private:
    T* m_pObject;
};

template<class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };

template <class T>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

class TESBoundObject;
class ExtraDataList;
struct BSTSmartPointerIntrusiveRefCount;
struct __declspec(align(16)) NiPoint3A : public NiPoint3 {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* pPtr; };
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pUnknown20; // meaning unknown
};

class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};
class IPostAnimationChannelUpdateFunctor { public: virtual ~IPostAnimationChannelUpdateFunctor(); };
class MagicTarget
{
public:
    virtual ~MagicTarget();
    void* pUnknown08; // meaning unknown
    unsigned char ucUnknown10; // meaning unknown
};
class ActorState
{
public:
    virtual ~ActorState();
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiUnknown0C; // meaning unknown
};
template <class T, class Owner> class NiTFlags { public: T Flags; };

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class CombatGroup;
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();
    virtual void UnknownVirtual600();
    virtual void UnknownVirtual608();
    virtual void UnknownVirtual610();
    virtual void UnknownVirtual618();
    virtual void UnknownVirtual620();
    virtual void UnknownVirtual628();
    virtual void UnknownVirtual630();
    virtual void UnknownVirtual638();
    virtual void UnknownVirtual640();
    virtual void UnknownVirtual648();
    virtual void UnknownVirtual650();
    virtual void UnknownVirtual658();
    virtual void UnknownVirtual660();
    virtual void UnknownVirtual668();
    virtual void UnknownVirtual670();
    virtual void UnknownVirtual678();
    virtual void UnknownVirtual680();
    virtual void UnknownVirtual688();
    virtual void UnknownVirtual690();
    virtual void UnknownVirtual698();
    virtual void UnknownVirtual6A0();
    virtual void UnknownVirtual6A8();
    virtual void UnknownVirtual6B0();
    virtual void UnknownVirtual6B8();
    virtual void UnknownVirtual6C0();
    virtual void UnknownVirtual6C8();
    virtual void UnknownVirtual6D0();
    virtual void UnknownVirtual6D8();
    virtual void UnknownVirtual6E0();
    virtual void UnknownVirtual6E8();
    virtual void UnknownVirtual6F0();
    virtual void UnknownVirtual6F8();
    virtual void UnknownVirtual700();
    virtual void UnknownVirtual708();
    virtual void UnknownVirtual710();
    virtual void UnknownVirtual718();
    virtual void UnknownVirtual720();
    virtual void UnknownVirtual728();
    virtual void UnknownVirtual730();
    virtual void UnknownVirtual738();
    virtual void UnknownVirtual740();
    virtual void UnknownVirtual748();
    virtual void UnknownVirtual750();
    virtual void UnknownVirtual758();
    virtual void UnknownVirtual760();
    virtual void UnknownVirtual768();
    virtual void UnknownVirtual770();
    virtual void UnknownVirtual778();
    virtual void UnknownVirtual780();
    virtual void UnknownVirtual788();
    virtual CombatGroup* GetCombatGroup();
    virtual void SetCombatGroup(CombatGroup* apGroup);
    NiTFlags<unsigned int, Actor> m_uFlags;
};
class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

class CombatMember
{
public:
    BSPointerHandle<Actor> hActor;
    float fUnknown04; // meaning unknown
    float fUnknown08; // meaning unknown
    uint32_t uiUnknown0C; // meaning unknown
    NiPointer<NiRefObject> spUnknown10; // meaning unknown
};

class CombatTarget;
class CombatGroup
{
public:
    void RemoveMember(Actor*);
    bool AddMember(Actor*);
    bool AddTarget(Actor*);
    void CopyTargets(CombatGroup*);

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    BSTArray<CombatMember> MemberArray;
};

class CombatManager
{
public:
    CombatGroup* CreateCombatGroup();
    CombatGroup* SplitPlayerCombatGroup(Actor* apMember);
};

extern Actor* DAT_145aa4388;

// src: PC_PDB_2019 0x141086ff0
CombatGroup* CombatManager::SplitPlayerCombatGroup(Actor* apMember)
{
    CombatGroup* pGroup = DAT_145aa4388->GetCombatGroup();
    pGroup->RemoveMember(apMember);
    if (pGroup->MemberArray.size > 1)
    {
        CombatGroup* pOldGroup = pGroup;
        pOldGroup->RemoveMember(DAT_145aa4388);
        pGroup = CreateCombatGroup();
        pGroup->AddMember(DAT_145aa4388);
        DAT_145aa4388->SetCombatGroup(pGroup);
        pGroup->CopyTargets(pOldGroup);
        for (unsigned int i = 0; i < pOldGroup->MemberArray.size; ++i)
        {
            CombatHandlePtr<Actor> spmember(pOldGroup->MemberArray[i].hActor);
            if (spmember && (static_cast<unsigned char>(spmember->m_uFlags.Flags >> 26) & 1) && pGroup->AddMember(spmember))
            {
                pOldGroup->RemoveMember(spmember);
                spmember->SetCombatGroup(pGroup);
                --i;
            }
        }
    }
    pGroup->AddTarget(apMember);
    CombatGroup* pResult = CreateCombatGroup();
    pResult->AddMember(apMember);
    return pResult;
}
}   // namespace f4m_141086ff0
