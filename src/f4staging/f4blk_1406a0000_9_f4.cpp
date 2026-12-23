// src/f4staging/f4blk_1406a0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x1406a9970
namespace f4m_1406a9970 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern const float DAT_14371b438;

enum MEM_CONTEXT { kPackageLocationMemory = 0x70 };

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    unsigned int previous;
};

class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formState[0x18];
};

template <class T> class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

extern "C" bool FUN_14000ac90(const ObjectRefHandle* handle, NiPointer<TESObjectREFR>& result);

inline NiPointer<TESObjectREFR> GetSmartPointer(ObjectRefHandle handle)
{
    NiPointer<TESObjectREFR> reference;
    FUN_14000ac90(&handle, reference);
    return reference;
}

class IAIWorldLocation {};
class AIWorldLocationContext;

class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>& reference, float radius);
};

class BGSPackageDataRefOLD {
public:
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& context) const;

private:
    unsigned char packageData[0x18 - sizeof(void*)];
    ObjectRefHandle target;
};

// src: PC_PDB_2019 0x1406a9970
const IAIWorldLocation* BGSPackageDataRefOLD::AllocateLocation(AIWorldLocationContext&) const
{
    AutoMemContext context(kPackageLocationMemory, false, __FILE__, __LINE__);
    const NiPointer<TESObjectREFR> reference = GetSmartPointer(target);
    const IAIWorldLocation* location = nullptr;
    if (reference.get())
        location = BGSAIWorldLocationRefRadius::Allocate(reference, DAT_14371b438);
    return location;
}
}   // namespace f4m_1406a9970

// @f4 0x1406a9ac0
namespace f4m_1406a9ac0 {
struct HandleRefObject_140009110
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct Reference_140009110
{
    char pad00[0x20];
    HandleRefObject_140009110 handleRefObject;   // 0x20
};

struct SmartPtr_14000ac90
{
    SmartPtr_14000ac90() throw() : ptr(0) {}
    ~SmartPtr_14000ac90() throw()
    {
        Reference_140009110* p = ptr;
        if (p)
        {
            HandleRefObject_140009110* o = &p->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
    Reference_140009110* ptr;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);

class Pkg_1406a9ac0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool FUN_1406a9ac0(void* unused, Reference_140009110* target);   // slot 7

    uint32_t pad08, pad0c, pad10, pad14;
    uint32_t handle;                    // 0x18
};

bool Pkg_1406a9ac0::FUN_1406a9ac0(void* unused, Reference_140009110* target)
{
    SmartPtr_14000ac90 sp;
    uint32_t h = handle;
    ResolveHandle_14000ac90(&h, sp);
    return sp.ptr == target;
}
}   // namespace f4m_1406a9ac0

// @f4 0x1406a9d90
namespace f4m_1406a9d90 {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Package location kinds; the names are not known.  src: PC_PDB_2019 PACK_LOC_TYPE
enum PACK_LOC_TYPE {
};

// src: PC_PDB_2019 PACK_INTERRUPT_TARGET
enum PACK_INTERRUPT_TARGET {
};

// src: PC_PDB_2019 PACK_INTERRUPT_LOCATION
enum PACK_INTERRUPT_LOCATION {
};

// Something the AI can be sent to.  src: PC_PDB_2019 IAIWorldLocationHandle
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

// Where a package runs.  src: PC_PDB_2019 PackageLocation
class PackageLocation : public IAIWorldLocationHandle {
public:
    // src: f4decomp_symbols.json (PackageLocation::GetLocType)
    PACK_LOC_TYPE GetLocType() const;
    // src: f4decomp_symbols.json (PackageLocation::SetLocType)
    void SetLocType(PACK_LOC_TYPE aeType);
    // src: f4decomp_symbols.json (PackageLocation::SetLocReference)
    void SetLocReference(TESObjectREFR* apRef);
    // The interrupt location of a location of kind 0xa, else -1.  src: PC_PDB_2019 0x1407267d0 (PackageLocation::GetPackageTargetUID)
    int FUN_1407267d0() const;

    char eLocType;
    unsigned int iRad;
    unsigned int uiRefCollectionIndex;
    TESForm* pObject;
};

// One piece of a package's data.  src: PC_PDB_2019 IPackageData
class IPackageData {
public:
    virtual ~IPackageData();
    virtual void RemapInterruptData(PACK_INTERRUPT_TARGET aeTarget, PACK_INTERRUPT_LOCATION aeLocationData,
                                    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};

// Package data that names a place.  src: PC_PDB_2019 IPackageDataAIWorldLocationHandle
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {
};

// src: PC_PDB_2019 BGSNamedPackageData
template <class T>
class BGSNamedPackageData : public T {
public:
    unsigned __int64 NameAndFlags;
};

// src: PC_PDB_2019 kPackageDataLocationTypeName
extern const char kPackageDataLocationTypeName[];

// Package data that owns a pointer to its value.  src: PC_PDB_2019 BGSPackageDataPointerTemplate
template <class T, class Data_t, const char* TypeName>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<T> {
public:
    Data_t* Pointer;
};

// A location in a package.  src: PC_PDB_2019 BGSPackageDataLocation
class BGSPackageDataLocation : public BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName> {
public:
    virtual void RemapInterruptData(PACK_INTERRUPT_TARGET, PACK_INTERRUPT_LOCATION aeLocationData, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};

// When the location is the interrupt location being remapped, points it at the reference instead.
// src: PC_PDB_2019 0x1406a9d90
void BGSPackageDataLocation::RemapInterruptData(PACK_INTERRUPT_TARGET, PACK_INTERRUPT_LOCATION aeLocationData, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref) {
        // Kind 0xa is an interrupt location; kind 0 is near a reference.
        if (Pointer->GetLocType() == 0xa && Pointer->FUN_1407267d0() == aeLocationData) {
            Pointer->SetLocType(static_cast<PACK_LOC_TYPE>(0));
            Pointer->SetLocReference(spref);
        }
    }
}
}   // namespace f4m_1406a9d90
