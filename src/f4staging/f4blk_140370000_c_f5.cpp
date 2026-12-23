// src/f4staging/f4blk_140370000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>

// @f4 0x14037c5c0
namespace f4m_14037c5c0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { this->m_handle = arOther.m_handle; }
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    // src: reasoned name (all three coordinates equal)
    bool operator==(const NiPoint3& arOther) const
    {
        return x == arOther.x && y == arOther.y && z == arOther.z;
    }
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    void* parentCell;                       // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope;
// it is only made from a pointer that was found, so it drops the reference without a null test)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: reasoned name (FLT_MAX, the radius that means no limit)
extern const float DAT_142c48d68;

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::RunEnumRefsFunc)
    // src: reasoned name (the members: two optional spheres a reference must lie in, then the callback)
    struct RunEnumRefsFunc
    {
        const NiPoint3* pCenter;                            // 00
        float fRadius;                                      // 08
        const NiPoint3* pSecondCenter;                      // 10
        float fSecondRadius;                                // 18
        bool (*pCallback)(TESObjectREFR* apRef, void* apData);  // 20
        void* pCallbackData;                                // 28

        BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> ahRef);
    };
}

// src: reasoned name (squared distance between two points)
inline float GetSquaredDistance(const NiPoint3& arA, const NiPoint3& arB)
{
    float fX = arA.x - arB.x;
    float fY = arA.y - arB.y;
    float fZ = arA.z - arB.z;
    return fX * fX + fY * fY + fZ * fZ;
}

// src: PC_PDB_2019 0x14037c5c0
// Runs the callback on a loaded reference that lies inside both spheres; a callback that answers yes stops the walk.
BSContainer::ForEachResult RunEnumRefsFunc::operator()(unsigned int, BSPointerHandle<TESObjectREFR> ahRef)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    NiPointer<TESObjectREFR> spfound;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spfound);
    if (spfound) {
        BSScopedHandleRef<TESObjectREFR> spref(spfound);
        if (fRadius == DAT_142c48d68 || GetSquaredDistance(spref->location, *pCenter) < fRadius * fRadius) {
            if (fSecondRadius == DAT_142c48d68
                || (fRadius == fSecondRadius && *pCenter == *pSecondCenter)
                || GetSquaredDistance(spref->location, *pSecondCenter) < fSecondRadius * fSecondRadius) {
                if (!pCallback || pCallback(spref, pCallbackData))
                    eResult = BSContainer::kStop;
            }
        }
    }
    return eResult;
}
}   // namespace f4m_14037c5c0

// @f4 0x14037c720
namespace f4m_14037c720 {
class HandleManager;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }
    float SqrLength() const { return x * x + y * y + z * z; }
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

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
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
};
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle(const BSUntypedPointerHandle&);
    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

namespace
{
// Member names inferred from the distance filter and callback arguments.
class RunEnumRefsSimplifiedFunc
{
public:
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> ahRef);
    const NiPoint3* pCenter;
    float fRadius;
    bool (*pCallback)(TESObjectREFR*, void*);
    void* pCallbackData;
};

// src: PC_PDB_2019 0x14037c720
BSContainer::ForEachResult RunEnumRefsSimplifiedFunc::operator()(unsigned int, BSPointerHandle<TESObjectREFR> ahRef)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref)
    {
        const NiPoint3& location = spref->data.Location;
        if (fRadius == FLT_MAX ||
            (location - *pCenter).SqrLength() < fRadius * fRadius)
        {
            if (!pCallback || pCallback(spref, pCallbackData))
                result = BSContainer::kStop;
        }
    }
    return result;
}
}
}   // namespace f4m_14037c720
