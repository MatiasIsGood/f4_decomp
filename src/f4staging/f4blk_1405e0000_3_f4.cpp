// src/f4staging/f4blk_1405e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1405e3650
namespace f4m_1405e3650 {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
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
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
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

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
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

class BGSKeyword;

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// The captures of the lambda: the found flag by reference and the form ID to look for.
struct Unknown1405e3650Lambda {
    // Sets the flag when the handle's reference has the form ID; stops once it is set.
    BSContainer::ForEachResult FUN_1405e3650(uint32_t, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;

    bool& rbFound;
    uint32_t uiFormID;
};

// src: PC_PDB_2019 0x1405e3650 (a lambda's operator())
BSContainer::ForEachResult Unknown1405e3650Lambda::FUN_1405e3650(uint32_t, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref && spref->iFormID == uiFormID) {
        rbFound = true;
    }
    return rbFound ? BSContainer::FOR_EACH_STOP : BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace f4m_1405e3650

// @f4 0x1405e3780
#pragma push_macro("MemoryManager_1405e3780")
namespace f4m_1405e3780 {
// addr: 0x1405e3780
// src: public symbol PC_PDB_2019 0x1405e3780 (anonymous namespace AddConditionCache)

#define MemoryManager_1405e3780 MemoryManager
class MemoryManager_1405e3780
{
    friend void FUN_1405e3780(void* apConditions, const void* arLoadedRefArray, const void* arUnloadedRefArray);
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool fromEnd);
};

extern MemoryManager_1405e3780 DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b10fd0(void* allocator);
void FUN_141b10d00(void* base);
void FUN_140384520(const void* source, void* destination);
void FUN_1405e6930(const void* source, void* destination);

struct ConditionCacheArray_1405e3780
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
extern ConditionCacheArray_1405e3780 DAT_1459db068;

struct RefArray_1405e3780
{
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    RefArray_1405e3780();
};

inline RefArray_1405e3780::RefArray_1405e3780()
{
    FUN_141b10fd0(&alloc);
    FUN_141b10d00(&base);
}

struct ConditionCache_1405e3780
{
    void* pConditions;
    RefArray_1405e3780 loaded;
    RefArray_1405e3780 unloaded;
};

void FUN_1405e3780(void* apConditions, const void* arLoadedRefArray, const void* arUnloadedRefArray)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_1405e3780::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);

    void* mem = DAT_1438cc980.Allocate(0x38, 0, false);
    ConditionCache_1405e3780* cache = mem ? new (mem) ConditionCache_1405e3780 : 0;

    cache->pConditions = apConditions;
    FUN_140384520(arLoadedRefArray, &cache->loaded);
    FUN_1405e6930(arUnloadedRefArray, &cache->unloaded);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_1459db068.allocator);
    uint32_t index = DAT_1459db068.base.AddUninitialized(functor, DAT_1459db068.allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1))
    {
        void** slot = static_cast<void**>(DAT_1459db068.allocator.data) + index;
        if (slot)
            *slot = cache;
    }
}
}   // namespace f4m_1405e3780
#pragma pop_macro("MemoryManager_1405e3780")

// @f4 0x1405e3cd0
namespace f4m_1405e3cd0 {
// A form; its id is at +0x14 and its 59th virtual function returns its name.
class TESForm {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Slot09() throw();
    virtual void Slot10() throw();
    virtual void Slot11() throw();
    virtual void Slot12() throw();
    virtual void Slot13() throw();
    virtual void Slot14() throw();
    virtual void Slot15() throw();
    virtual void Slot16() throw();
    virtual void Slot17() throw();
    virtual void Slot18() throw();
    virtual void Slot19() throw();
    virtual void Slot20() throw();
    virtual void Slot21() throw();
    virtual void Slot22() throw();
    virtual void Slot23() throw();
    virtual void Slot24() throw();
    virtual void Slot25() throw();
    virtual void Slot26() throw();
    virtual void Slot27() throw();
    virtual void Slot28() throw();
    virtual void Slot29() throw();
    virtual void Slot30() throw();
    virtual void Slot31() throw();
    virtual void Slot32() throw();
    virtual void Slot33() throw();
    virtual void Slot34() throw();
    virtual void Slot35() throw();
    virtual void Slot36() throw();
    virtual void Slot37() throw();
    virtual void Slot38() throw();
    virtual void Slot39() throw();
    virtual void Slot40() throw();
    virtual void Slot41() throw();
    virtual void Slot42() throw();
    virtual void Slot43() throw();
    virtual void Slot44() throw();
    virtual void Slot45() throw();
    virtual void Slot46() throw();
    virtual void Slot47() throw();
    virtual void Slot48() throw();
    virtual void Slot49() throw();
    virtual void Slot50() throw();
    virtual void Slot51() throw();
    virtual void Slot52() throw();
    virtual void Slot53() throw();
    virtual void Slot54() throw();
    virtual void Slot55() throw();
    virtual void Slot56() throw();
    virtual void Slot57() throw();
    virtual const char* GetName() throw();

    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint64_t unk18;
};

// The counted part of an object that handles can refer to; the low ten bits of the count are the holders.
class BSHandleRefObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void DecRef() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// src: RTTI
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A handle to a reference.
struct ObjectRefHandle {
    uint32_t value;
};

bool FUN_14000ab60(const ObjectRefHandle* handle, TESObjectREFR** reference) throw();

// The reference a handle stands for, with one count taken on it; null when it is gone.
inline TESObjectREFR* Resolve(const ObjectRefHandle& handle) throw()
{
    TESObjectREFR* reference = 0;
    FUN_14000ab60(&handle, &reference);
    return reference;
}

// Keeps the count taken on a resolved reference and gives it back at the end.
struct ResolvedReference {
    ResolvedReference(TESObjectREFR* reference) throw() : reference(reference) {}
    ~ResolvedReference() throw()
    {
        if (reference) {
            reference->DecRef();
        }
    }

    TESObjectREFR* reference;
};

struct BSFixedString;
const char* FUN_141b41fe0(const BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    const char* c_str() const throw() { return FUN_141b41fe0(this); }

    void* data;
};

// A named collection of references.
struct ReferenceCollection {
    uint64_t unk00;
    BSFixedString name;
};

struct ConsoleLog;
void FUN_141262e90(ConsoleLog* log, const char* format, ...);
extern ConsoleLog* DAT_1458e0ae0;

// Prints the members of a collection, one per call, counting them.
struct PrintCollectionFunctor {
    uint32_t FUN_1405e3cd0(const ObjectRefHandle& handle);

    ReferenceCollection** collection;
    uint32_t* index;
};

// Prints one member: its name and form id, or NONE when the handle no longer refers to anything.
uint32_t PrintCollectionFunctor::FUN_1405e3cd0(const ObjectRefHandle& handle)
{
    ResolvedReference resolved(Resolve(handle));
    TESObjectREFR* reference = resolved.reference;
    if (reference) {
        uint32_t formID = reference->formID;
        const char* collectionName = (*collection)->name.c_str();
        ConsoleLog* log = DAT_1458e0ae0;
        FUN_141262e90(log, "REF COLL '%s' %u -> '%s' (%08X)", collectionName, *index, reference->GetName(), formID);
    } else {
        FUN_141262e90(DAT_1458e0ae0, "REF COLL '%s' %u -> NONE", (*collection)->name.c_str(), *index);
    }
    ++*index;
    return 1;
}
}   // namespace f4m_1405e3cd0

// @f4 0x1405e3f70
namespace f4m_1405e3f70 {
class HandleManager;
class ExtraDataList;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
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

// src: RTTI (BGSLocation: a TESForm; its members are not needed here)
class BGSLocation : public TESForm
{
};

// src: RTTI (BGSLocationRefType: a TESForm; its members are not needed here)
class BGSLocationRefType : public TESForm
{
};

// src: PC_PDB_2019 (ExtraDataList; only the functions used here)
class ExtraDataList
{
public:
    BGSLocation* GetLocation() const;          // src: PC_PDB_2019 0x140090360
    BGSLocation* GetEditorLocation() const;    // src: PC_PDB_2019 0x140090470
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSLocationRefType* GetFirstLocationRefType() const;   // src: PC_PDB_2019 0x140480c70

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
    // src: PC_PDB_2019 (TESObjectREFR tail: parent cell, rotation, position, base object, loaded data,
    // inventory, extra data; 0x110 bytes)
    void* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    TESForm* data_objectReference;          // e0
    uint64_t unke8;                         // e8
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    ExtraDataList* spExtraList;             // 100
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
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

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BGSSaveGameBuffer; only the members used here)
// src: reasoned layout (the buffer at 08, its size at 10, the write position at 14)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();   // 00

    // src: PC_PDB_2019 0x140d09aa0
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    // src: PC_PDB_2019 0x140d09eb0
    void SaveDataEndian(const void* apData, unsigned int auiCount, unsigned int auiSize, unsigned int auiFlags);

    // src: PC_PDB_2019 (BGSSaveGameBuffer::SaveData, one overload per value type; 0x140043f00 is the byte one)
    // Saves auiCount values: a single value is copied straight to the write position, growing the buffer first
    // when it is full; several values go through SaveDataEndian.
    template <class T>
    void SaveData(const T* apData, unsigned int auiCount, unsigned int auiFlags)
    {
        if (auiCount == 1)
        {
            T value = *apData;
            uint32_t uiNewPosition = iBufferPosition + sizeof(T);
            if (uiNewPosition > iBufferSize)
                ExpandBuffer(uiNewPosition);
            *reinterpret_cast<T*>(pBuffer + iBufferPosition) = value;
            iBufferPosition = uiNewPosition;
        }
        else
        {
            SaveDataEndian(apData, auiCount, sizeof(T), auiFlags);
        }
    }

protected:
    // src: PC_PDB_2019 0x140d0a110
    void ExpandBuffer(unsigned int auiSize);

public:
    uint8_t* pBuffer;               // 08
    uint32_t iBufferSize;           // 10
    uint32_t iBufferPosition;       // 14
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

// src: PC_PDB_2019 (<lambda_aef0cb9124e0518d5e0daec59236e7f7>, a TESQuest.cpp lambda)
// src: reasoned layout (the save buffer and the count of saved entries, both captured by reference)
struct lambda_aef0cb9124e0518d5e0daec59236e7f7
{
    BSContainer::ForEachResult operator()(uint32_t auiID, BSPointerHandle<TESObjectREFR>& ahRef) const;

    BGSSaveGameBuffer& rSaveGameBuffer;   // 00
    uint32_t& ruiCount;                   // 08
};

// src: PC_PDB_2019 0x1405e3f70
// Saves one entry: its ID, whether the location data of its reference follows, the reference and, if so,
// the reference's base object, its locations and its first location reference type.
BSContainer::ForEachResult lambda_aef0cb9124e0518d5e0daec59236e7f7::operator()(uint32_t auiID,
    BSPointerHandle<TESObjectREFR>& ahRef) const
{
    // Look the reference up by its handle.
    // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; an owning
    // holder handed straight to GetSmartPointer re-reads the pointer from the stack after every call.
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahRef));
    // The location data is saved for a reference with form flag 0x4000.
    bool btemp = spref ? ((spref->iFormFlags >> 14) & 1) != 0 : false;
    rSaveGameBuffer.SaveData(&auiID, 1, 0);
    rSaveGameBuffer.SaveData(&btemp, 1, 0);
    rSaveGameBuffer.SaveFormID(spref, 0);
    if (spref && btemp)
    {
        rSaveGameBuffer.SaveFormID(spref->data_objectReference, 0);
        rSaveGameBuffer.SaveFormID(spref->spExtraList->GetLocation(), 0);
        rSaveGameBuffer.SaveFormID(spref->spExtraList->GetEditorLocation(), 0);
        rSaveGameBuffer.SaveFormID(spref->GetFirstLocationRefType(), 0);
    }
    ++ruiCount;
    return BSContainer::kContinue;
}
}   // namespace f4m_1405e3f70
