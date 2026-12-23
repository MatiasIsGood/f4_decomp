// src/f4staging/f4blk_140230000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14023c8e0
namespace f4m_14023c8e0 {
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

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04; // the null reference handle

namespace SplineUtils
{
bool GetClosestConnectionType(TESObjectREFR* apRef, const NiPoint3& arPoint, unsigned int auiMask, unsigned int& aruiType,
                              bool& arbBlocked);
}

struct PickRefUpdateEvent
{
    PickRefUpdateEvent(const BSPointerHandle<TESObjectREFR>& ahRef, bool abFlag0, bool abFlag1, bool abFlag2)
        : hRef(ahRef), bFlag0(abFlag0), bFlag1(abFlag1), bFlag2(abFlag2)
    {
    }

    BSPointerHandle<TESObjectREFR> hRef;
    bool bFlag0;
    bool bFlag1;
    bool bFlag2;
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

namespace Workshop
{
template <class Event>
BSTEventSource<Event>& QSource();
}

extern unsigned int DAT_1458df5f4;                   // the connection types looked for
extern unsigned int DAT_1458df5fc;                   // the connection type found last
extern BSPointerHandle<TESObjectREFR> DAT_1458dfdb4; // the reference picked last

namespace Workshop
{
// Remembers the power generator the player points at while placing a wire.
struct FindCurrentPowerGenerator
{
    void operator()(BSPointerHandle<TESObjectREFR> ahRef, const NiPoint3& arContactPoint);
};
}

// src: PC_PDB_2019 0x14023c8e0
void Workshop::FindCurrentPowerGenerator::operator()(BSPointerHandle<TESObjectREFR> ahRef, const NiPoint3& arContactPoint)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    unsigned int linkType = 0;
    bool hasLinks = false;
    if (SplineUtils::GetClosestConnectionType(spref, arContactPoint, DAT_1458df5f4, linkType, hasLinks))
    {
        unsigned int uiOldType = DAT_1458df5fc;
        DAT_1458df5fc = linkType;
        if (linkType != uiOldType)
        {
            PickRefUpdateEvent kEvent(DAT_1438cce04, false, false, true);
            QSource<PickRefUpdateEvent>().Notify(kEvent);
        }
        DAT_1458dfdb4 = ahRef;
    }
    else if (!hasLinks)
    {
        DAT_1458dfdb4 = ahRef;
    }
}
}   // namespace f4m_14023c8e0

// @f4 0x14023cb70
namespace f4m_14023cb70 {
// addr: 0x14023cb70
// src: RTTI (BSHandleRefObject); PC_PDB_2019 0x14023cb70 (Workshop::IsLocationValidPrimitiveVisitor call operator)

struct BSHandleRefObject_14023cb70 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct NiPoint3_14023cb70 {
    float x, y, z;
};

struct TESObjectREFR_14023cb70 {
    char pad00[0x10];
    uint32_t formFlags;
    char pad14[0x20 - 0x14];
    BSHandleRefObject_14023cb70 handleRef;
    char pad30[0x100 - 0x30];
    void* extraList;
};

template <class T>
struct NiPointer_14023cb70 {
    T* m_pObject;

    ~NiPointer_14023cb70() throw() {
        if (m_pObject) {
            BSHandleRefObject_14023cb70* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct IsLocationValidPrimitiveVisitor_14023cb70 {
    NiPoint3_14023cb70 kLocation;
    uint32_t uiPrimitiveCount;
    bool bValid;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool FUN_14000ab60(uint32_t& handle, TESObjectREFR_14023cb70*& out);
// ExtraDataList::GetPrimitive
void* FUN_140093a10(void* list);
// TESObjectREFR::IsLocationInsidePrimitive
bool FUN_140408de0(TESObjectREFR_14023cb70* ref, const NiPoint3_14023cb70& loc);

int FUN_14023cb70(IsLocationValidPrimitiveVisitor_14023cb70* self, uint32_t& ahPrimitiveRef) {
    TESObjectREFR_14023cb70* raw = 0;
    FUN_14000ab60(ahPrimitiveRef, raw);
    NiPointer_14023cb70<TESObjectREFR_14023cb70> spprimitiveRef;
    spprimitiveRef.m_pObject = raw;
    if (spprimitiveRef.m_pObject && FUN_140093a10(spprimitiveRef.m_pObject->extraList)) {
        ++self->uiPrimitiveCount;
        if (!((uint8_t)(spprimitiveRef.m_pObject->formFlags >> 11) & 1)) {
            self->bValid = FUN_140408de0(spprimitiveRef.m_pObject, self->kLocation);
        }
    }
    return self->bValid ? 0 : 1;
}
}   // namespace f4m_14023cb70
