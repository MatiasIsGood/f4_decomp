// src/f4staging/f4blk_140480000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140481850
namespace f4m_140481850 {
class TESFileArray;
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    explicit NiPointer(T* ownedPointer) : pointer(ownedPointer) {}
    ~NiPointer()
    {
        if (pointer) {
            pointer->DecRefCount();
        }
    }
    T* get() const { return pointer; }

private:
    T* pointer;
};

class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
// The handle resolver writes one owned reference into its one-pointer result.
extern "C" bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& result);

inline TESObjectREFR* ResolveChild(ObjectRefHandle& handle)
{
    TESObjectREFR* result = nullptr;
    FUN_14000ab60(handle, result);
    return result;
}

struct REF_ACTIVATE_DATA {
    ObjectRefHandle reference;
    float delay;
};

class ExtraDataList {
public:
    BSSimpleList<REF_ACTIVATE_DATA*>* GetActivateRefChildren();
    float GetActivateDelay(TESObjectREFR* parent);
};

class TESObjectCELL {
public:
    void AddActivatingRef(ObjectRefHandle reference);
};

class TESBoundObject;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void InitChildActivates(TESObjectREFR* activator);
    bool ActivateRef(TESObjectREFR* activator, TESBoundObject* object, int count, bool fromScript, bool, bool);
    ObjectRefHandle GetHandle();
    static bool IsAshPile(const TESForm& form);

private:
    char referenceComponents[0x88];
    TESObjectCELL* parentCell;
    char referenceData[0x40];
    ExtraDataList* extraDataList;
};

// src: PC_PDB_2019 0x140481850
void TESObjectREFR::InitChildActivates(TESObjectREFR* activator)
{
    bool hasDelayedChildren = false;
    BSSimpleList<REF_ACTIVATE_DATA*>* child = extraDataList->GetActivateRefChildren();
    if (!child) {
        return;
    }
    do {
        auto* nextLink = &child->m_pkNext;
        if (!*nextLink && !child->m_item) {
            break;
        }

        REF_ACTIVATE_DATA* data = child->m_item;
        NiPointer<TESObjectREFR> reference(ResolveChild(data->reference));
        if (TESObjectREFR* target = reference.get()) {
            const float delay = target->extraDataList->GetActivateDelay(this);
            data->delay = delay;
            if (!(delay > 0.0f)) {
                target->ActivateRef(IsAshPile(*this) ? activator : this, nullptr, 1, false, false, false);
            } else {
                hasDelayedChildren = true;
            }
        }
        child = *nextLink;
    } while (child);

    if (hasDelayedChildren) {
        if (TESObjectCELL* cell = parentCell) {
            cell->AddActivatingRef(GetHandle());
        }
    }
}
}   // namespace f4m_140481850

// @f4 0x140481b40
namespace f4m_140481b40 {
class TESObject;
class TESObjectREFR;
class HandleManager;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 0x08
};

// The low 10 bits of the count are the references; the rest belong to the handle.
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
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

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    enum {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle() : m_uiHandle(0) {}

    unsigned int m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { this->m_uiHandle = arOther.m_uiHandle; }
};

struct NiPoint3A {
    float x;                        // 0x00
    float y;                        // 0x04
    float z;                        // 0x08
    float w;                        // 0x0C
};

struct OBJ_REFR {
    NiPoint3A Angle;                // 0x00
    NiPoint3A Location;             // 0x10
    TESObject* pObjectReference;    // 0x20
    unsigned int uiUnknown28;       // meaning unknown
};

// The interface bases of a reference; none of them is used here, they only place the fields below.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent_Event;
struct ActorValueChangedEvent;
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

struct BSTSinkArray {
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

template <class Event>
class BSTEventSource {
public:
    BSSpinLock lock;                    // 0x00
    BSTSinkArray sinks;                 // 0x08
    BSTSinkArray pendingRegisters;      // 0x20
    BSTSinkArray pendingUnregisters;    // 0x38
    bool bNotifying;                    // 0x50
};

class TESObjectCELL;
class TESObjectREFR;

class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR> GetEnableStateParent() const;
    void SetEnableStateParent(BSPointerHandle<TESObjectREFR> ahParent);
    void RemoveEnableStateChild(BSPointerHandle<TESObjectREFR> ahChild);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent_Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueChangedEvent> {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    void SetEnableStateParent(BSPointerHandle<TESObjectREFR> ahParent, bool abRemoveFromOldParent);

    TESObjectCELL* pParentCell;     // 0xB8
    OBJ_REFR data;                  // 0xC0
    void* pLoadedData;              // 0xF0
    void* pInventoryList;           // 0xF8
    ExtraDataList* spExtraList;     // 0x100
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry {
    unsigned int iBits;             // 0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;     // 0x08
};

extern HandleEntry DAT_1438cd030[];   // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Inline in the engine header; the game keeps one out-of-line copy of each form.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.m_uiHandle;
        if (iHandle) {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || ((unsigned int)aspObject->m_uiRefCount >> 11) != uiIndex) {
                ahHandle.m_uiHandle = 0;
                aspObject = 0;
            }
        } else {
            aspObject = 0;
        }
        return aspObject != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.m_uiHandle;
        if (iHandle) {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || ((unsigned int)aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        } else {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// src: PC_PDB_2019 0x140481b40
void TESObjectREFR::SetEnableStateParent(BSPointerHandle<TESObjectREFR> ahParent, bool abRemoveFromOldParent)
{
    const BSPointerHandle<TESObjectREFR> hCurParent = spExtraList->GetEnableStateParent();
    NiPointer<TESObjectREFR> spcurParent;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCurParent, spcurParent);
    if (spcurParent && abRemoveFromOldParent) {
        ExtraDataList* pOldList = spcurParent->spExtraList;
        pOldList->RemoveEnableStateChild(GetHandle());
    }

    NiPointer<TESObjectREFR> spparent;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahParent, spparent);
    spExtraList->SetEnableStateParent(ahParent);
}
}   // namespace f4m_140481b40
