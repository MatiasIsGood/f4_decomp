// src/f4staging/f4blk_140ca0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x140ca6040
namespace f4m_140ca6040 {
class TESActorBase;
class TESClass;
extern TESClass* FUN_140d888a0(Actor* self);
extern TESActorBase* FUN_140d702a0(const Actor* self);
extern void FUN_140d8edd0(Actor* self);

class BGSDamageType : public TESForm {
public:
    struct Data {
        ActorValueInfo* pResistance;
        MagicItem* pSpell;
    } kData;
    ActorValueInfo* GetResistance() const { return kData.pResistance; }
};

class TESDataHandler {
public:
    struct FormArray : BSTArrayHeapAllocator, BSTArrayBase {
        bool empty() const { return size == 0; }
        TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
        TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
    };
    enum { kDamageType = 12 };
    char eventSources[0x60];
    void* pObjectList;
    FormArray pFormArrayA[159];
};
extern TESDataHandler* DAT_1458cf080;

class BSTObjectArenaScrapAllocBase {
    void* pScrapHeap;
public:
    BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template<class A, class B> struct BSTTuple {
    A first;
    B second;
};
template<class T, class Alloc, unsigned N> class BSTObjectArena : private Alloc {
public:
    struct Page { T entries[N]; Page* next; };
    Page* head;
    Page** next;
    Page* tail;
    Page* freePages;
    T* endPos;
    T* beginPos;
    unsigned size;
    BSTObjectArena() : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0), size(0) {}
    ~BSTObjectArena();
};
typedef BSTTuple<ActorValueInfo const&, float> SavedValue;
typedef BSTObjectArena<SavedValue, BSTObjectArenaScrapAlloc, 32> SavedValues;

struct CollectDamageType {
    TESRace*& race;
    TESClass*& actorClass;
    TESActorBase*& actorBase;
    SavedValues& saved;
    Actor& actor;
};
extern int FUN_140ca7450(CollectDamageType*, BGSDamageType*);

struct ResistanceEntry {
    const BGSDamageType* type;
    int value;
    ResistanceEntry* next;
};

struct ResistanceIterator {
    ResistanceEntry* current;
    ResistanceEntry* limit;
    ResistanceIterator() : current(0), limit(0) {}
    ResistanceIterator(const ResistanceIterator& other) : current(other.current), limit(other.limit) {}
    bool occupiedOrEnd() const { return !(current < limit && !current->next); }
    void skipEmpty() { while (!occupiedOrEnd()) ++current; }
    void advance() { do { ++current; } while (current < limit && !current->next); }
};
struct ResistanceTable {
    unsigned flags;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    ResistanceEntry* sentinel;
    void* heap;
    ResistanceEntry* entries;
    __forceinline ResistanceEntry* end() const { return entries ? entries + capacity : 0; }
    ResistanceIterator begin() const {
        ResistanceIterator it;
        if (entries) {
            it.current = entries;
            it.limit = entries + capacity;
            it.skipEmpty();
        }
        return ResistanceIterator(it);
    }
};
extern void FUN_140ca98a0(ResistanceTable*);
namespace {
class ResistanceCollection {
public:
    ResistanceCollection(Actor const*);
    ~ResistanceCollection() { FUN_140ca98a0(&resistances); }
    const Actor* actor;
    ResistanceTable resistances;
};
}

namespace ActorUtils {
// src: PC_PDB_2019 0x140ca6040
void CalculateDamageTypeResistances(Actor& arActor) {
    SavedValues saveValuesA;
    TESRace* pactorRace = arActor.pRace;
    TESClass* pactorClass = FUN_140d888a0(&arActor);
    TESActorBase* pactorBase = FUN_140d702a0(&arActor);
    CollectDamageType collect = { pactorRace, pactorClass, pactorBase, saveValuesA, arActor };
    const TESDataHandler::FormArray& types = DAT_1458cf080->pFormArrayA[TESDataHandler::kDamageType];
    for (auto p = types.begin(), end = types.end(); p != end; ++p) {
        if (*p && !FUN_140ca7450(&collect, static_cast<BGSDamageType*>(*p)))
            break;
    }
    ResistanceCollection collection(&arActor);
    ResistanceTable& table = collection.resistances;
    auto visit = [&](const BGSDamageType* type, int value) {
        ActorValueInfo* resistance = type ? type->GetResistance() : 0;
        if (resistance && value)
            arActor.SetBaseActorValue(*resistance, static_cast<float>(value));
    };
    ResistanceIterator it = table.begin();
    while (it.current != table.end()) {
        const BGSDamageType* type = 0;
        int value = 0;
        if (it.current) {
            type = it.current->type;
            value = it.current->value;
        }
        visit(type, value);
        it.advance();
    }
    FUN_140d8edd0(&arActor);
    SavedValues::Page* page = saveValuesA.head;
    SavedValue* saved = saveValuesA.beginPos;
    SavedValue* pageEnd = page->entries + 32;
    for (unsigned remaining = saveValuesA.size; remaining; ) {
        --remaining;
        arActor.ModBaseActorValue(saved->first, saved->second);
        if (++saved >= pageEnd) {
            page = page->next;
            if (page) {
                saved = page->entries;
                pageEnd = saved + 32;
            }
        }
    }
}
}
}   // namespace f4m_140ca6040

// @f4 0x140ca6250
namespace f4m_140ca6250 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;
class Actor;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    bool FUN_1401a6c20(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESBoundObject* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: data at 0x58, rwLock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    char cData[0x8];
    mutable BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (Actor: pInventoryList at 0xf8)
class Actor
{
public:
    void* pVTable;
    char cData[0xf0];
    BGSInventoryList* pInventoryList;
};

// The lambda of ModifyEquippedItemActorValueProperties: applies the actor value properties of an equipped item.
class ModifyEquippedItemLambda
{
public:
    BSContainer::ForEachResult FUN_140ca7670(const BGSInventoryItem& arItem) const;

    Actor& rActor;
};

namespace ActorUtils
{
    void ModifyEquippedItemActorValueProperties(Actor& arActor);
}

// Applies the actor value properties of every equipped item of the actor.
// src: PC_PDB_2019 0x140ca6250
void ActorUtils::ModifyEquippedItemActorValueProperties(Actor& arActor)
{
    const ModifyEquippedItemLambda kLambda = { arActor };
    const BGSInventoryList* pList = arActor.pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if ((*it).FUN_1401a6c20(0) && kLambda.FUN_140ca7670(*it) != BSContainer::Continue)
                break;
        }
    }
}
}   // namespace f4m_140ca6250

// @f4 0x140ca6be0
namespace f4m_140ca6be0 {
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle { public: uint32_t m_uiHandleValue; };


template <class T, class U>
class BSPointerHandle { public: BSPointerHandle() {} BSPointerHandle(const BSPointerHandle& o) : m_Handle(o.m_Handle) {} U m_Handle; };

class TESObjectREFR;
class HandleManager;

struct HandleRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

class TESObjectREFR
{
public:
    char pad000[0x1a];
    uint8_t formType;                       // 0x1a
    char pad01b[5];
    HandleRefObject handleRef;              // 0x20
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

class Actor : public TESObjectREFR {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    BSScrapArray() { heap = 0; data = 0; capacity = 0; FUN_141b10d00(&base); }
    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }

    BSTArrayBase base;
};

class BGSSynchronizedAnimationManager
{
public:
    bool FindSceneCharacters(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h,
        BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >& out) const;
};

extern BGSSynchronizedAnimationManager* DAT_1459d7608;     // pinstanceS

namespace ActorUtils { Actor* GetSynchronizedAnimationPartner(Actor& arActor); }

// src: PC_PDB_2019 0x140ca6be0
Actor* ActorUtils::GetSynchronizedAnimationPartner(Actor& arActor)
{
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;
    Actor* result = 0;
    Handle hactor = arActor.GetHandle();
    BSScrapArray<Handle> sceneCharacterArray;
    if (DAT_1459d7608->FindSceneCharacters(hactor, sceneCharacterArray))
    {
        for (uint32_t i = 0; i < sceneCharacterArray.base.size && !result; ++i)
        {
            if (sceneCharacterArray[i].m_Handle.m_uiHandleValue != hactor.m_Handle.m_uiHandleValue)
            {
                NiPointer<TESObjectREFR> spref;
                spref.m_pObject = 0;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(sceneCharacterArray[i], spref);
                result = 0;
                if (spref.m_pObject)
                {
                    if (spref.m_pObject->formType == 0x41)
                        result = (Actor*)spref.m_pObject;
                    HandleRefObject* ref = &spref.m_pObject->handleRef;
                    if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
                        ref->DeleteThis();
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ca6be0

// @f4 0x140ca6ce0
namespace f4m_140ca6ce0 {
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

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> FUN_140e753a0() const; // AIProcess::GetOccupiedFurniture
};

class Actor : public TESObjectREFR
{
public:
    // The actor state flags (offset 0x134) and pCurrentProcess (offset 0x300) are not in the shared headers yet.
    unsigned int QActorStateFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x134); }
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};

class TESFurniture
{
public:
    static bool CanUseForCombat(const TESObjectREFR& arFurniture);
};

namespace ActorUtils
{
    bool InCanUseForCombatFurniture(const Actor& arActor);
}

// src: PC_PDB_2019 0x140ca6ce0
bool ActorUtils::InCanUseForCombatFurniture(const Actor& arActor)
{
    bool bResult = false;
    AIProcess* pProcess = (arActor.QActorStateFlags() & 0xC0000) ? arActor.QCurrentProcess() : 0;
    if (pProcess)
    {
        BSPointerHandle<TESObjectREFR> hcurFur = pProcess->FUN_140e753a0();
        NiPointer<TESObjectREFR> spfurptr;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hcurFur, spfurptr);
        bResult = spfurptr && TESFurniture::CanUseForCombat(*spfurptr);
    }
    return bResult;
}
}   // namespace f4m_140ca6ce0

// @f4 0x140ca6e10
namespace f4m_140ca6e10 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the count first)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();

    unsigned int uiRefCount;   // 0x08
};

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
            delete pOld;
    }

    T* pObject;
};

class NiAVObject;
class Actor;

// src: PC_PDB_2019 (TESObjectREFR: its form type at 0x1a, its BSHandleRefObject at 0x20; virtual functions up to Get3D)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual bool SnapToFurniture(TESObjectREFR& arFurniture, unsigned int auiMarker);   // slot 205 (+0x668)
    virtual bool SnapToInteraction();                                                   // slot 206 (+0x670)

    bool IsFurniture() const;
    bool HasFreeMarker(bool abIgnoreReserved);
    unsigned int GetFirstFreeMarkerIndex(const Actor* apActor, bool abIgnoreReserved);
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData08[0x12];
    unsigned char cFormType;             // 0x1a
    char cFormData1B[0x05];
    BSHandleRefObject kHandleRefObject;  // 0x20
};

enum
{
    FORM_TYPE_ACHR = 0x41,
};

class AIProcess;

// src: PC_PDB_2019 (Actor: pCurrentProcess at 0x300, the interaction flags at 0x43c)
class Actor : public TESObjectREFR
{
public:
    void CreateAndAssignInteraction(Actor& arTarget, BSTSmartPointer<RefrInteraction>& arspInteraction);
    // Whether the actor can be snapped into an interaction (flag 1 of the flags at 0x43c).
    bool GetAllowInteraction() const { return (uiFlags43C >> 1) & 1; }

    char cActorData030[0x2d0];
    AIProcess* pCurrentProcess;   // 0x300
    char cActorData308[0x134];
    unsigned int uiFlags43C;      // 0x43c
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> FUN_140e753a0() const;   // GetOccupiedFurniture
};

__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

// The reference a handle names, kept alive while the pointer is held.
inline NiPointer<TESObjectREFR> GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRefr;
    FUN_14000ac90(arHandle, spRefr);
    return spRefr;
}

namespace ActorUtils
{
    bool SnapIntoInteraction(Actor& arActor, TESObjectREFR& arTarget);
}

// Puts the actor straight into the target: an interaction with an actor, or a free marker of furniture.
// src: PC_PDB_2019 0x140ca6e10
bool ActorUtils::SnapIntoInteraction(Actor& arActor, TESObjectREFR& arTarget)
{
    bool bSnapped = false;
    AIProcess* pProcess = arActor.pCurrentProcess;
    if (pProcess)
    {
        NiPointer<TESObjectREFR> spOccupied(GetSmartPointer(pProcess->FUN_140e753a0()));
        if (spOccupied && spOccupied == &arTarget)
            bSnapped = true;
        else if (arActor.Get3D() && arTarget.Get3D())
        {
            Actor* pTargetActor = arTarget.cFormType == FORM_TYPE_ACHR ? static_cast<Actor*>(&arTarget) : 0;
            if (pTargetActor && pTargetActor->GetAllowInteraction())
            {
                BSTSmartPointer<RefrInteraction> spInteraction;
                arActor.CreateAndAssignInteraction(*pTargetActor, spInteraction);
                bSnapped = arActor.SnapToInteraction();
            }
            else if (arTarget.IsFurniture() && arTarget.HasFreeMarker(true))
                bSnapped = arActor.SnapToFurniture(arTarget, arTarget.GetFirstFreeMarkerIndex(&arActor, true));
        }
    }
    return bSnapped;
}
}   // namespace f4m_140ca6e10
