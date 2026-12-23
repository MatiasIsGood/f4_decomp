// src/f4staging/f4blk_140490000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14049b6c0
namespace f4m_14049b6c0 {
namespace BSContainer
{
    // Tells a for-each walk whether to go on.  src: PC_PDB_2019 (enum name); values: reasoned name
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// Base of the engine's intrusively counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// A counted object that can be reached through a handle; the low 10 bits of the count are references.
// src: PC_PDB_2019 (class name)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }

    void DecRefCount()
    {
        long newRefCount = _InterlockedDecrement(&refCount);
        if ((newRefCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

// Base of every game object.  src: PC_PDB_2019 (class name)
class TESForm
{
public:
    virtual ~TESForm();

    // src: reasoned name
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    // src: reasoned name
    bool IsDisabled() const { return (formFlags >> 11) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t unk18;
};

class TESBoundObject;

// A placed object in the world.  src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESBoundObject* baseObject;
};

// A counted reference.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer(T* other) : object(other)
    {
        if (object) {
            object->IncRefCount();
        }
    }

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    operator T*() const { return object; }
    T* operator->() const { return object; }

    T* object;
};

// Base object of the reference is the first dragon marker default object.  src: reasoned description
bool FUN_1403f73a0(TESObjectREFR* ref);
// Base object of the reference is the second dragon marker default object.  src: reasoned description
bool FUN_1403f73d0(TESObjectREFR* ref);

// Picks the closest dragon landing zone.  src: PC_PDB_2019 (class name)
class FindClosestLandingZoneFunctor
{
public:
    // src: PC_PDB_2019
    bool operator()(TESObjectREFR* ref);
};

// Calls the functor for each enabled, not deleted dragon marker in an array of references.
// src: PC_PDB_2019 (class name)
template <class Functor>
class CallFunctorForEachDragonMarkerInRefPtrArray
{
public:
    BSContainer::ForEachResult operator()(unsigned int key, const BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>* refs);

    Functor* functor;
};

// src: PC_PDB_2019 0x14049b6c0
template <class Functor>
BSContainer::ForEachResult CallFunctorForEachDragonMarkerInRefPtrArray<Functor>::operator()(unsigned int key, const BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>* refs)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (refs) {
        uint32_t count = refs->size;
        for (uint32_t i = 0; i < count; ++i) {
            TESObjectREFR* refr = (*refs)[i];
            if (refr) {
                NiPointer<TESObjectREFR> ref(refr);
                if (!ref->IsDisabled() && !ref->IsDeleted() && (FUN_1403f73a0(ref) || FUN_1403f73d0(ref))) {
                    if (!(*functor)(ref)) {
                        result = BSContainer::kStop;
                        break;
                    }
                }
            }
        }
    }
    return result;
}

template class CallFunctorForEachDragonMarkerInRefPtrArray<FindClosestLandingZoneFunctor>;
}   // namespace f4m_14049b6c0

// @f4 0x14049bc10
namespace f4m_14049bc10 {
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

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

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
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

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& kPt) const { return NiPoint3(x - kPt.x, y - kPt.y, z - kPt.z); }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiNode;
class NiAVObject : public NiRefObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class BGSPrimitive
{
public:
    virtual ~BGSPrimitive();
    virtual void UnknownVirtual08();   // pure in BGSPrimitive
    virtual void SetRadii(const NiPoint3& arRadii);
    virtual bool IsInside(const NiPoint3& arPoint) const;

    uint32_t uiUnknown08;      // meaning unknown
    NiPoint3 kRadii;           // name is a guess (set by SetRadii)
    NiAVObject* pNode;         // name is a guess
};

class ExtraDataList
{
public:
    BGSPrimitive* GetPrimitive() const;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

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
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 name guess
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
    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    LOADED_REF_DATA* pLoadedData;     // +F0
    BGSInventoryList* pInventoryList; // +F8
    BSTSmartPointer<ExtraDataList> spExtraList; // +100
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
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace {
struct FlightAvoidAreaCheckFunctor
{
    const NiPoint3& point;
    float radius;
    float& maxHeight;
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& arRef) const;
};

// src: PC_PDB_2019 0x14049bc10
BSContainer::ForEachResult FlightAvoidAreaCheckFunctor::operator()(const BSPointerHandle<TESObjectREFR>& arRef) const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arRef, spref);
    if (spref)
    {
        BGSPrimitive* pPrimitive = spref->spExtraList.pPtr->GetPrimitive();
        if (pPrimitive && pPrimitive->pNode)
        {
            float height = pPrimitive->pNode->m_kWorld.m_Translate.z + pPrimitive->kRadii.z;
            if (height > maxHeight)
            {
                const NiPoint3 offset = point - pPrimitive->pNode->m_kWorld.m_Translate;
                NiPoint3 top(offset.x, offset.y, offset.z + radius);
                NiPoint3 bottom(offset.x, offset.y, offset.z - radius);
                if (pPrimitive->IsInside(top) == true || pPrimitive->IsInside(bottom) == true)
                    maxHeight = height;
            }
        }
    }
    return BSContainer::kContinue;
}
}
}   // namespace f4m_14049bc10
