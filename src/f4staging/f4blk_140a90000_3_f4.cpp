// src/f4staging/f4blk_140a90000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140a93040
namespace f4m_140a93040 {
class QuickContainerStateRequiresUpdate;

namespace BSTGlobalEvent
{
	template <class Event>
	class EventSource
	{
	public:
		EventSource(void* manager);

		char pad[0x10];
		char sinks[0x20];
	};
}

extern BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>* DAT_145a65b10;
extern BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate> DAT_145a65bc0;
extern char* DAT_1458cec18;

struct UpdateEvent_140a93040
{
	bool a;
	bool b;
};

void FUN_140aa34e0(void* sinks, UpdateEvent_140a93040* ev);

struct Container_140a93040
{
	char pad[0x270];
	int minCount;
	int count;
};

void FUN_140a93040(Container_140a93040* self)
{
	if (self->count > 0) {
		int c = self->count - 1;
		self->count = c;
		if (c < self->minCount)
			self->minCount = c;
		UpdateEvent_140a93040 ev;
		ev.a = true;
		ev.b = true;
		BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>* src = DAT_145a65b10;
		if (!src) {
			src = new (&DAT_145a65bc0) BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>(DAT_1458cec18 + 0x10);
			DAT_145a65b10 = src;
		}
		FUN_140aa34e0(src->pad + 0x10, &ev);
	}
}
}   // namespace f4m_140a93040

// @f4 0x140a930b0
namespace f4m_140a930b0 {
class QuickContainerStateRequiresUpdate;

namespace BSTGlobalEvent
{
	template <class Event>
	class EventSource
	{
	public:
		EventSource(void* manager);

		char pad[0x10];
		char sinks[0x20];
	};
}

extern BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>* DAT_145a65b10;
extern BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate> DAT_145a65bc0;
extern char* DAT_1458cec18;

struct UpdateEvent_140a930b0
{
	bool a;
	bool b;
};

void FUN_140aa34e0(void* sinks, UpdateEvent_140a930b0* ev);

struct Container_140a930b0
{
	char pad[0x270];
	int first;          // 0x270
	int selected;       // 0x274
	int count;          // 0x278
};

void FUN_140a930b0(Container_140a930b0* self)
{
	int last = self->count - 1;
	if (self->selected < last) {
		int selected = self->selected + 1;
		self->selected = selected;
		int visible = (self->first + 4 >= last) + 4;
		if (self->count < visible)
			visible = self->count;
		int top = selected - visible + 1;
		if (self->first < top)
			self->first = top;
		UpdateEvent_140a930b0 ev;
		ev.a = true;
		ev.b = true;
		BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>* src = DAT_145a65b10;
		if (!src) {
			src = new (&DAT_145a65bc0) BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>(DAT_1458cec18 + 0x10);
			DAT_145a65b10 = src;
		}
		FUN_140aa34e0(src->pad + 0x10, &ev);
	}
}
}   // namespace f4m_140a930b0

// @f4 0x140a93220
namespace f4m_140a93220 {
// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return iHandle == other.iHandle; }
    unsigned int iHandle;
};
// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};
class TESObjectREFR;

// The state of the HUD's quick container view.  src: PC_PDB_2019 (struct name); layout src: reasoned (the container
// at +38, 0x68 bytes)
struct QuickContainerStateEvent {
    uint8_t pad00[0x38];
    BSPointerHandle<TESObjectREFR> containerRef;   // +38
    uint32_t pad3C;
    void* pad40[5];
};
// A value that may be unset.  src: PC_PDB_2019 (class name); layout src: reasoned (the value, then the flag)
template <class T>
struct BSTOptional {
    T value;
    bool hasValue;
};
// An event source that keeps its last value.  src: PC_PDB_2019 (class name); layout src: reasoned (the optional
// value at +58, its lock at +C8)
template <class T>
class BSTValueEventSource {
public:
    // Whether a value is set, under the lock.  src: reasoned
    bool HasValue() const
    {
        BSAutoLock<BSSpinLock> locker(dataLock);
        return optionalValue.hasValue;
    }
    uint8_t pad00[0x58];
    BSTOptional<T> optionalValue;    // +58
    mutable BSSpinLock dataLock;     // +C8
};

// The data of the quick container view in the HUD.  src: PC_PDB_2019 (class name and field names)
class HUDQuickContainerDataModel {
private:
    // src: PC_PDB_2019 (bound name)
    bool GetContainerMenuSuppressed(BSPointerHandle<TESObjectREFR> ahContainerRef) const;

public:
    virtual ~HUDQuickContainerDataModel();
    uint8_t pad08[0x38];
    BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;   // +40
};

// Tells whether the container menu is held back for a container: while the quick container view shows it.
// src: PC_PDB_2019 0x140a93220
bool HUDQuickContainerDataModel::GetContainerMenuSuppressed(BSPointerHandle<TESObjectREFR> ahContainerRef) const
{
    BSAutoLock<BSSpinLock> locker(QuickContainerState.dataLock);
    return QuickContainerState.HasValue() &&
           QuickContainerState.optionalValue.value.containerRef == ahContainerRef;
}
}   // namespace f4m_140a93220

// @f4 0x140a93640
namespace f4m_140a93640 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESObjectREFR;

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetAshPileRef();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static bool IsAshPile(const TESForm& arForm);

    // spExtraList (offset 0x100) is not in the shared headers yet.
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
};

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04; // the null reference handle

// Where the reference comes from: its handle and (offset 0x38, not in the shared headers yet) whether it has one.
struct RefSource
{
    BSPointerHandle<TESObjectREFR> hRef;

    bool QHasRef() const { return *(reinterpret_cast<const char*>(this) + 0x38) != 0; }
};

// The source's handle, looked up the first time it is asked for.
struct LazyRefHandle
{
    BSPointerHandle<TESObjectREFR> Get()
    {
        if (!bResolved)
        {
            hRef = pSource->QHasRef() ? pSource->hRef : DAT_1438cce04;
            bResolved = true;
        }
        return hRef;
    }

    BSPointerHandle<TESObjectREFR> hRef;
    bool bResolved;
    const RefSource* pSource;
};

// A lambda in HUDQuickContainerDataModel.cpp capturing the lazy handle by reference: the container the quick-container
// menu shows, or the ash pile a disintegrated container left behind.
struct QuickContainerRefLambda
{
    BSPointerHandle<TESObjectREFR> operator()() const;

    LazyRefHandle& rkRef;
};

// src: PC_PDB_2019 0x140a93640
BSPointerHandle<TESObjectREFR> QuickContainerRefLambda::operator()() const
{
    BSPointerHandle<TESObjectREFR> hContainer = rkRef.Get();
    NiPointer<TESObjectREFR> spcontainer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hContainer, spcontainer);
    if (!spcontainer)
        hContainer = DAT_1438cce04;
    else if (TESObjectREFR::IsAshPile(*spcontainer) && spcontainer->QExtraList()->GetAshPileRef().kHandle.uiHandle)
        hContainer = spcontainer->QExtraList()->GetAshPileRef();
    return hContainer;
}
}   // namespace f4m_140a93640
