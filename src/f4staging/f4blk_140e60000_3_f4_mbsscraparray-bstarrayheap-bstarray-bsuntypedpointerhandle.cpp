// src/f4staging/f4blk_140e60000_3_f4_mbsscraparray-bstarrayheap-bstarray-bsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x140e63820
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140e63820 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140e63820 (function name, parameters and local)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names, bases, virtual
// slots and layouts of the stand-in types; untouched ranges are gaps named by their offset)

class HandleManager;
class Actor;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class BSAnimationGraphManager;

// src: PDB 1.10.155 (enumeration)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the conversion,
// operator->, operator* and getPtr, Acquire and Release with their parameters)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject)
    {
        Acquire(apObject);
    }
    ~NiPointer()
    {
        Release(m_pObject);
    }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject& operator*() const { return *m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class template BSPointerHandle: base, the copy constructor and the constructor from the
// untyped handle)
template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : THandle(arOther) {}
    BSPointerHandle(const THandle& arOther) : THandle(arOther) {}
    bool IsBitwiseNull() const { return this->iBits == 0; }
    unsigned int QIndex() const { return this->iBits & 0x1fffff; }
    unsigned int QAge() const { return this->iBits & 0x3e00000; }
};

// BSUntypedPointerHandle<21, 5>::hNull (src: PDB 1.10.155), the null handle: a class-template static the
// shared map does not name, read through its placeholder
class TESObjectREFR;
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

struct HandleEntry
{
    bool IsInUse() const { return pObject != 0; }

    unsigned int unknown000 : 21;
    unsigned int uiAge : 5;    // 0x0 bits 21..25
    unsigned int bValid : 1;   // bit 26
    unsigned int unknown027 : 5;
    unsigned int unknown004;    // 0x4
    BSHandleRefObject* pObject; // 0x8
};
extern HandleEntry DAT_1438cd030[]; // the handle entries

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& aSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            T* pObject = rEntry.IsInUse() ? static_cast<T*>(rEntry.pObject) : 0;
            aSmartPointerOut = pObject;
            if (!rEntry.bValid || (rEntry.uiAge << 21) != uiAge || aSmartPointerOut->QHandleEntryIndex() != uiIndex)
                aSmartPointerOut = 0;
        }
        else
        {
            aSmartPointerOut = 0;
        }
        return aSmartPointerOut.getPtr() != 0;
    }
};

// src: PDB 1.10.155 (class template BSTEventSource: the size, 0x58)
template <class TEvent>
class BSTEventSource
{
public:
    unsigned char unknown000[0x58];
};

// src: PDB 1.10.155 (bases, the members and the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
    LOADED_REF_DATA* pLoadedData; // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;    // 0x108
    unsigned char eModelState;    // 0x10a
    bool bPredestroyed;           // 0x10b
    unsigned char unknown10c[0x4];
};

// src: PDB 1.10.155 (the size, 0x18)
class MagicTarget
{
public:
    unsigned char unknown000[0x18];
};

// src: PDB 1.10.155 (members; the size, 0x10)
class ActorState
{
public:
    unsigned char unknown000[0x8];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// src: PDB 1.10.155 (class NiTFlags: member and GetBit)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(unsigned int aMask) const { return (Flags & aMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (bases, the members at their offsets; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    unsigned char unknown138[0x2d0 - 0x138];
    NiTFlags<unsigned int, Actor> m_uFlags; // 0x2d0
    unsigned char unknown2d4[0x2c]; // 0x2d4..0x300
    class AIProcess* pCurrentProcess; // 0x300
    unsigned char unknown308[0x188]; // 0x308..0x490
};

// src: PDB 1.10.155 (the size, 0xe0)
class BSAnimationGraphManager
{
public:
    unsigned char unknown000[0xe0];
};

// src: PDB 1.10.155 (member and operator== with its parameter)
struct SubgraphHandle
{
    bool operator==(const SubgraphHandle& arHandle) const { return ulHandle == arHandle.ulHandle; }

    unsigned __int64 ulHandle;
};

// src: PDB 1.10.155 (member and operator== with its parameter)
struct SubgraphIdentifier
{
    bool operator==(const SubgraphIdentifier& arIdentifier) const { return ulIdentifier == arIdentifier.ulIdentifier; }

    unsigned __int64 ulIdentifier;
};

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (base, the destructor, operator[] and its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const;
};

// src: PDB 1.10.155 (base, the default constructor)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (members at their offsets; the size, 0x4c0)
struct MiddleHighProcessData
{
    unsigned char unknown000[0x2b8];
    BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator> SubGraphHandleA; // 0x2b8
    BSTSmallArray<SubgraphIdentifier, 2> CurrentDefaultSubGraphID; // 0x2d0
    unsigned char unknown2f0[0x20]; // 0x2f0..0x310
    BSTSmallArray<SubgraphIdentifier, 2> CurrentWeaponSubGraphID; // 0x310
    unsigned char unknown330[0x3a8 - 0x330]; // 0x330..0x3a8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOccupiedFurniture; // 0x3a8
    unsigned char unknown3ac[0x408 - 0x3ac]; // 0x3ac..0x408
    NiPoint3 LookAtLocation; // 0x408
    unsigned char unknown414[0x4aa - 0x414]; // 0x414..0x4aa
    bool bLookAt; // 0x4aa
    unsigned char unknown4ab[0x4c0 - 0x4ab]; // 0x4ab..0x4c0
};

// src: PDB 1.10.155 (class, nested enumeration Role with its enumerators)
class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role
    {
        SGR_MT = 0,
        SGR_WEAPON = 1,
        SGR_FURNITURE = 2,
        SGR_IDLE = 3,
        SGR_PIPBOY = 4,
        SGR_COUNT = 5
    };
};

// src: PDB 1.10.155 (member at its offset; the size, 0x370)
class BGSSaveLoadGame
{
public:
    unsigned char unknown000[0x360];
    unsigned int iGlobalFlags; // 0x360
    unsigned char unknown364[0x370 - 0x364];
};

extern BGSSaveLoadGame* DAT_145a73360;

namespace BGSAnimationSystemUtils
{
    // src: PDB 1.10.155 (RequestAnimationSubGraph and its parameters)
    bool RequestAnimationSubGraph(const Actor& arActorC, const BSAnimationGraphManager& arAnimationGraphManager,
                                  const BGSAnimationSubGraphDataSingleton::Role& areRole, const IKeywordFormBase& arTarget,
                                  const IO_TASK_PRIORITY& arePriorityC, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleA);
}

namespace
{
    // src: PC_PDB_2019 0x140e636c0, 0x140e63520 (RequestDefaultSubGraph, RequestWeaponSubGraph)
    // src: PDB 1.10.155 (their parameters)
    bool RequestDefaultSubGraph(const Actor& arActorC, const BSAnimationGraphManager& arAnimationGraphManagerC,
                                const IO_TASK_PRIORITY& arePriorityC, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandle,
                                BSTSmallArray<SubgraphIdentifier, 2>& arSubGraphID);
    bool RequestWeaponSubGraph(const Actor& arActorC, const BSAnimationGraphManager& arAnimationGraphManagerC,
                               const IO_TASK_PRIORITY& arePriorityC, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandle,
                               BSTSmallArray<SubgraphIdentifier, 2>& arSubGraphID);

    // src: PC_PDB_2019 0x140e63820
    bool LoadInitialSubgraphsHelper(const Actor& arActorC, const BSAnimationGraphManager& arAnimationGraphManagerC,
                                    const IO_TASK_PRIORITY& arePriorityC, MiddleHighProcessData& arMiddleHigh)
    {
        const bool bDefaultSubGraphRequested = RequestDefaultSubGraph(arActorC, arAnimationGraphManagerC, arePriorityC,
                                                                      arMiddleHigh.SubGraphHandleA[0], arMiddleHigh.CurrentDefaultSubGraphID); // Q14: whether the default subgraph was requested, kept for the bytes (the PDB lists no such local); with the two const results folded into one bitwise expression it is 323 B against 351 B
        const bool bWeaponSubGraphRequested = RequestWeaponSubGraph(arActorC, arAnimationGraphManagerC, arePriorityC,
                                                                    arMiddleHigh.SubGraphHandleA[2], arMiddleHigh.CurrentWeaponSubGraphID); // Q14: whether the weapon subgraph was requested, kept for the bytes (the PDB lists no such local); folded together with the default one it is 323 B against 351 B
        bool bSubgraphsRequested = bWeaponSubGraphRequested || bDefaultSubGraphRequested; // Q14: whether either subgraph was requested, kept for the bytes (the PDB lists no such local); with the flag removed and the return written directly it is 352 B against 351 B

        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& rhOccupiedFurniture =
            ((arActorC.eModelState != 1 || (DAT_145a73360 && (((DAT_145a73360->iGlobalFlags >> 1) & 1) ? true : false))) && arActorC.nInteractingState != 0)
                ? arMiddleHigh.hOccupiedFurniture
                : DAT_1438cce04;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOccupiedFurniture = rhOccupiedFurniture; // Q14: copy of the chosen furniture handle, kept for the bytes (the PDB lists no such local); without the reference and copy, the wrapper construction is 333 B and the direct lookup call 332 B, neither matches
        NiPointer<TESObjectREFR> spoccupiedFurniture;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hOccupiedFurniture, spoccupiedFurniture);

        if ((spoccupiedFurniture && BGSAnimationSystemUtils::RequestAnimationSubGraph(arActorC, arAnimationGraphManagerC,
                                                                                      BGSAnimationSubGraphDataSingleton::SGR_FURNITURE, *spoccupiedFurniture,
                                                                                      arePriorityC, arMiddleHigh.SubGraphHandleA[5])) || bSubgraphsRequested)
            bSubgraphsRequested = true;

        return bSubgraphsRequested;
    }
}
}   // namespace f4m_140e63820
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
