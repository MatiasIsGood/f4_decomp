// src/f4staging/f4blk_141030000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x141037010
namespace f4m_141037010 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_141037010(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_141037010

// @f4 0x1410370d0
namespace f4m_1410370d0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* FUN_14108b190(void* apThis);

void FUN_1410370d0(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = FUN_14108b190(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace f4m_1410370d0

// @f4 0x141037120
namespace f4m_141037120 {
class TESFile;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t DAT_1438cce04;

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);
}

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
};

// src: symbol map (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    uint32_t m_uiRefCount;      // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}
    explicit BSPointerHandle(T* apPointer);

    BSPointerHandle& operator=(const BSPointerHandle& other) { m_handle = other.m_handle; return *this; }
    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }

    Handle m_handle;
};

class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);

    // A handle to the object, or the invalid handle when it cannot have one.  src: reasoned name
    static BSPointerHandle<T> GetHandle(T* apPointer)
    {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

template <class T, class Handle>
inline BSPointerHandle<T, Handle>::BSPointerHandle(T* apPointer)
{
    if (!apPointer || apPointer->IsHandleValid()) {
        BSPointerHandle<T, Handle> handle = BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(apPointer);
        m_handle = handle.m_handle;
    } else {
        m_handle.m_handle = DAT_1438cce04;
    }
}

typedef BSPointerHandle<Actor> ActorHandle;

// src: symbol map (BSTScatterTableDefaultHashPolicy)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<ActorHandle, ActorHandle, BSTSetKeyValuePolicy>)
struct ActorHandleSetEntry
{
    ActorHandle key;                // 00
    ActorHandleSetEntry* next;      // 08
};

// src: symbol map (BSTScatterTableBase of the BSTSet; layout from the code)
struct ActorHandleSetTable
{
    void FUN_14103c0a0();           // Rehash (grows the table)

    static uint32_t CalcHash(const ActorHandle& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey.m_handle.m_handle, 0);
        return hash;
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    ActorHandleSetEntry* GetFreeEntry(ActorHandleSetEntry* apEntries)
    {
        ActorHandleSetEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                ActorHandleSetEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            m_freeCount = freeCount - 1;
        }
        return free;
    }

    // BSTScatterTable insert, inlined.  src: reasoned name
    __forceinline void Insert(ActorHandle aKey)
    {
        const uint32_t hash = CalcHash(aKey);
        for (;;) {
            ActorHandleSetEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                ActorHandleSetEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    ActorHandleSetEntry* sentinel = m_sentinel;
                    entry->key = aKey;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                ActorHandleSetEntry* iter = entry;
                do {
                    if (iter->key == aKey)
                        return;
                    iter = iter->next;
                } while (iter != m_sentinel);
                ActorHandleSetEntry* free = GetFreeEntry(entries);
                if (free) {
                    ActorHandleSetEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        ActorHandleSetEntry* next = entry->next;
                        free->key = aKey;
                        free->next = next;
                        entry->next = free;
                    } else {
                        ActorHandleSetEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(ActorHandleSetEntry), entry, sizeof(ActorHandleSetEntry));
                        prev->next = free;
                        ActorHandleSetEntry* sentinel = m_sentinel;
                        entry->key = aKey;
                        entry->next = sentinel;
                    }
                    return;
                }
            }
            FUN_14103c0a0();
        }
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;            // 04
    uint32_t m_freeCount;           // 08
    uint32_t m_freeIndex;           // 0c
    ActorHandleSetEntry* m_sentinel; // 10
    uint8_t pad18[0x20 - 0x18];
    ActorHandleSetEntry* m_entries; // 20
};

// src: symbol map (BSTSet<ActorHandle, BSTScatterTableDefaultHashPolicy>)
template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    uint8_t pad00[0x08];
    ActorHandleSetTable m_table;    // 08
};

namespace CombatBlackboardUtilities
{
    template <class T>
    void LoadObject(BGSLoadGameBuffer* apBuffer, T& arObject);

    // src: PC_PDB_2019 0x141037120
    template <>
    void LoadObject(BGSLoadGameBuffer* apBuffer, BSTSet<ActorHandle, BSTScatterTableDefaultHashPolicy>& arObject)
    {
        const uint32_t uiCount = apBuffer->LoadVariableSizedValue();
        for (uint32_t i = 0; i < uiCount; ++i) {
            uint32_t uiFormID = 0;
            apBuffer->LoadFormID(uiFormID);
            ActorHandle handle = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(dynamic_cast<Actor*>(TESForm::GetFormByNumericID(uiFormID)));
            arObject.m_table.Insert(handle);
        }
    }
}
}   // namespace f4m_141037120

// @f4 0x141037340
namespace f4m_141037340 {
// src: reasoned layout from this function: the second argument (the target at +8)
struct PointerTargetOwner {
    uint8_t unk00[8];
    uint8_t target[8];   // 08
};

void FUN_141036540(void* target, void* argument);   // handles the target

// src: the function's name is not known. Passes owner + 8 and the address of a pointer to the first argument to
// FUN_141036540, then returns true.
bool FUN_141037340(void* value, PointerTargetOwner* owner)
{
    void* copy = value;
    void* pointer = &copy;
    FUN_141036540(owner->target, &pointer);
    return true;
}
}   // namespace f4m_141037340

// @f4 0x141037770
namespace f4m_141037770 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct NiPointerActor;

extern "C" {
void __declspec(noalias) FUN_140023740(unsigned int* handle, NiPointerActor* outActor);
void FUN_141037390(void* controller, const void* event);
}

struct Actor;
struct CombatSuppressiveFireRequest;    // src: PDB 1.10.155

struct CombatMember {           // src: PDB 1.10.155
    unsigned int handle;
    char pad[20];
};

struct MemberArray {            // src: PDB 1.10.155 (BSTArray shape)
    CombatMember* pBuffer;
    unsigned __int64 allocator;
    unsigned int size;
};

struct HandleRefObject {        // src: PDB 1.10.155
    virtual void DestroyUnused();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Actor {                  // src: PDB 1.10.155
    char pad0[0x20];
    HandleRefObject refObject;
    char pad1[0x2F8];
    void* pCombatController;
};

struct NiPointerActor {         // src: PDB 1.10.155
    Actor* m_pObject;
};

struct CombatHandlePtr {        // src: PDB 1.10.155
    NiPointerActor spObject;
    Actor* pObject;
};

struct CombatGroup {            // src: PDB 1.10.155
    char pad0[0x20];
    MemberArray MemberArray;

    template <class T> void NotifyMembers_141037770(const T& arEvent, Actor* apIgnoreMember) const;
};

template <class T>
void CombatGroup::NotifyMembers_141037770(const T& arEvent, Actor* apIgnoreMember) const  // src: PC_PDB_2019 0x141037770
{
    for (unsigned int i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr spmember;
        spmember.spObject.m_pObject = nullptr;
        unsigned int handle = MemberArray.pBuffer[i].handle;
        FUN_140023740(&handle, &spmember.spObject);
        Actor* m_pObject = spmember.spObject.m_pObject;
        spmember.pObject = m_pObject;
        if (m_pObject != nullptr)
        {
            void* pCombatController = m_pObject->pCombatController;
            if (pCombatController != nullptr && m_pObject != apIgnoreMember)
                FUN_141037390(pCombatController, &arEvent);
            HandleRefObject* ref = &m_pObject->refObject;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}

// Instantiate the specialization the game uses.
template void CombatGroup::NotifyMembers_141037770<CombatSuppressiveFireRequest>(const CombatSuppressiveFireRequest& arEvent, Actor* apIgnoreMember) const;
}   // namespace f4m_141037770

// @f4 0x141037830
namespace f4m_141037830 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct NiPointerActor;

extern "C" {
void __declspec(noalias) FUN_140023740(unsigned int* handle, NiPointerActor* outActor);
void FUN_141037580(void* controller, const void* event);
}

struct Actor;
struct CombatSuppressiveFireRequest;    // src: PDB 1.10.155

struct CombatMember {           // src: PDB 1.10.155
    unsigned int handle;
    char pad[20];
};

struct MemberArray {            // src: PDB 1.10.155 (BSTArray shape)
    CombatMember* pBuffer;
    unsigned __int64 allocator;
    unsigned int size;
};

struct HandleRefObject {        // src: PDB 1.10.155
    virtual void DestroyUnused();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Actor {                  // src: PDB 1.10.155
    char pad0[0x20];
    HandleRefObject refObject;
    char pad1[0x2F8];
    void* pCombatController;
};

struct NiPointerActor {         // src: PDB 1.10.155
    Actor* m_pObject;
};

struct CombatHandlePtr {        // src: PDB 1.10.155
    NiPointerActor spObject;
    Actor* pObject;
};

struct CombatGroup {            // src: PDB 1.10.155
    char pad0[0x20];
    MemberArray MemberArray;

    template <class T> void NotifyMembers_141037830(const T& arEvent, Actor* apIgnoreMember) const;
};

template <class T>
void CombatGroup::NotifyMembers_141037830(const T& arEvent, Actor* apIgnoreMember) const  // src: PC_PDB_2019 0x141037830
{
    for (unsigned int i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr spmember;
        spmember.spObject.m_pObject = nullptr;
        unsigned int handle = MemberArray.pBuffer[i].handle;
        FUN_140023740(&handle, &spmember.spObject);
        Actor* m_pObject = spmember.spObject.m_pObject;
        spmember.pObject = m_pObject;
        if (m_pObject != nullptr)
        {
            void* pCombatController = m_pObject->pCombatController;
            if (pCombatController != nullptr && m_pObject != apIgnoreMember)
                FUN_141037580(pCombatController, &arEvent);
            HandleRefObject* ref = &m_pObject->refObject;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}

// Instantiate the specialization the game uses.
template void CombatGroup::NotifyMembers_141037830<CombatSuppressiveFireRequest>(const CombatSuppressiveFireRequest& arEvent, Actor* apIgnoreMember) const;
}   // namespace f4m_141037830

// @f4 0x1410378f0
namespace f4m_1410378f0 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_1410334c0(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_141033610(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_1410378f0(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_1410334c0(list, context, 0, last);
            if (pivot != 0)
                FUN_141033610(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_141033610(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1410378f0

// @f4 0x1410379e0
namespace f4m_1410379e0 {
struct Source;

void FUN_140d09c70(Source* source, uint32_t diff);
void FUN_141036440(uint32_t* field, Source**** sourceChain);

struct Object
{
    uint8_t unknown000[8];
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
};

void FUN_1410379e0(Source* source, Object* object)
{
    FUN_140d09c70(source, object ? object->unknown00c - object->unknown010 : 0);

    Source** sourceRef = &source;
    Source*** chain = &sourceRef;
    FUN_141036440(&object->unknown008, &chain);
}
}   // namespace f4m_1410379e0

// @f4 0x141037a30
namespace f4m_141037a30 {
struct HandleKey {
    uint32_t raw;
    HandleKey() : raw(0) {}
    HandleKey(const HandleKey& o) : raw(o.raw) {}
};

struct ScatterEntry {
    HandleKey key;
    ScatterEntry* next;
    ScatterEntry(const HandleKey& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* FUN_14103b9e0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const HandleKey* key);
};

// src: PC_PDB_2019 0x141037a30
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const HandleKey* key) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.raw == key->raw) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = FUN_14103b9e0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key.raw, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141037a30

// @f4 0x141037b60
namespace f4m_141037b60 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141037a30(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14103c0a0(Object* object);

// Retries an operation until it succeeds.
void FUN_141037b60(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141037a30(object, object->field_20, value, id, arg, extra))
        FUN_14103c0a0(object);
}
}   // namespace f4m_141037b60

// @f4 0x141037bf0
namespace f4m_141037bf0 {
class SortedArray;
struct ArrayEntry;

extern int32_t FUN_141035180(const SortedArray* entries, const ArrayEntry& entry);
extern void FUN_14103bb60(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t FUN_141037bf0(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FUN_141035180(entries, entry);
    if (index != -1)
        FUN_14103bb60(entries, index, entry);
    return index;
}
}   // namespace f4m_141037bf0

// @f4 0x141037c60
namespace f4m_141037c60 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5bcd8;
extern char DAT_142d5bd18;
extern unsigned int DAT_145ad7720;
extern unsigned int DAT_145ad7724;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141037c60(Registrant* object)
{
    if ((DAT_145ad7724 & 1) == 0) {
        DAT_145ad7724 |= 1;
        DAT_145ad7720 = FUN_14108a550("CombatCluster");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7720;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5bcd8;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5bd18;
    return object;
}
}   // namespace f4m_141037c60

// @f4 0x141037d50
namespace f4m_141037d50 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCluster;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatCluster, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141037d50

// @f4 0x141037da0
namespace f4m_141037da0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCluster;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141037da0

// @f4 0x141037df0
namespace f4m_141037df0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<float>: a BSTArray<float, BSScrapArrayAllocator>.
class FloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    FloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
FloatScrapArray* FloatScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(float));
    return this;
}
}   // namespace f4m_141037df0

// @f4 0x141037e60
namespace f4m_141037e60 {
struct InitializedOwner141037e60 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141037e60* FUN_141037e60(InitializedOwner141037e60* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141037e60

// @f4 0x141037e90
namespace f4m_141037e90 {
struct InitializedOwner141037e90 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141037e90* FUN_141037e90(InitializedOwner141037e90* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141037e90

// @f4 0x141037ec0
namespace f4m_141037ec0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<ClusterMember>: a BSTArray<ClusterMember, BSScrapArrayAllocator>.
class ClusterMemberScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    ClusterMemberScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ClusterMemberScrapArray* ClusterMemberScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 32  /* sizeof(ClusterMember) */);
    return this;
}
}   // namespace f4m_141037ec0

// @f4 0x141037f30
namespace f4m_141037f30 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<CombatStrengthActorData>: a BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>.
class CombatStrengthActorDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    CombatStrengthActorDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
CombatStrengthActorDataScrapArray* CombatStrengthActorDataScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 24  /* sizeof(CombatStrengthActorData) */);
    return this;
}
}   // namespace f4m_141037f30

// @f4 0x141037fa0
namespace f4m_141037fa0 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// The engine's array of four-byte elements whose storage comes from a scrap heap.  src: reasoned name
class ScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t count, uint32_t itemSize);

ScrapArray* FUN_141037fa0(ScrapArray* array, uint32_t count)
{
    array->scrapHeap = 0;
    array->items = 0;
    array->capacity = 0;
    FUN_141b10d00(&array->base);
    ScrapArrayAllocatorFunctor allocator(array);
    FUN_141b10d50(&array->base, allocator, count, sizeof(uint32_t));
    return array;
}
}   // namespace f4m_141037fa0
