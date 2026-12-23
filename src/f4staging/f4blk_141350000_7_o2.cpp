// src/f4staging/f4blk_141350000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x141357090
namespace f4m_141357090 {
// FUN_141357090: assigns one counted pointer to another: the new object gains a reference first; when the old one loses
// its last reference it is deleted (its destructor destroys its member at +8 with FUN_14134f750; the memory goes back
// to the heap). The pointer and the object are private stand-ins (the count at +0); MemoryManager::Deallocate is bound
// by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct ObjectMember
{
    uint8_t unknown000[0x8];
};

void FUN_14134f750(ObjectMember* member);   // the member's destructor

struct CountedObject
{
    ~CountedObject() { FUN_14134f750(&member); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0x4];
    ObjectMember member;
};

class CountedPointer
{
public:
    CountedPointer& FUN_141357090(const CountedPointer& other);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::FUN_141357090(const CountedPointer& other)
{
    CountedObject* ptr = other._ptr;
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_141357090

// @f4 0x1413571c0
namespace f4m_1413571c0 {
// src: PC_PDB_2019 0x1413571c0
// Game/Script/EventHandlers/BGSGameScriptSoundCallbackMgr.cpp

namespace BSStorageDefs
{
    // src: PC_PDB_2019
    enum ErrorCode
    {
        kSuccess = 0
    };

    enum SeekMode
    {
    };
}

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSStorage, reduced to the stream buffer used by the inline writers)
class BSStorage
{
public:
    struct StreamBuffer
    {
        char* pStart;      // 00
        char* pEnd;        // 08
        char* pCurrent;    // 10
    };

    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(size_t auiOffset, BSStorageDefs::SeekMode aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(size_t auiBytes, char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(size_t auiBytes, const char* apBuffer);

    template <class T>
    __forceinline bool SaveData(T aData)
    {
        if (bUseStreamBuffer && pStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
                return false;
            StreamBuffer* pBuffer = pStreamBuffer;
            *(T*)pBuffer->pCurrent = aData;
            pBuffer->pCurrent += sizeof(T);
            return true;
        }
        return Write(sizeof(T), (const char*)&aData) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiBytes);

public:
    uint32_t uiRefCount;            // 08
    StreamBuffer* pStreamBuffer;    // 10
    bool bUseStreamBuffer;          // 18
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace GameScript
{
    struct SuspendedScript;

    bool SaveSuspendedScriptArray(BSStorage& arStorage, const BSTArray<SuspendedScript, BSTArrayHeapAllocator>& arArray);

    namespace SoundMgrInternal
    {
        // src: PC_PDB_2019
        class WaitingOnSoundScripts
        {
        public:
            uint32_t uiRefCount;                                        // 00
            BSTArray<SuspendedScript, BSTArrayHeapAllocator> Scripts;   // 08
        };
    }
}

// src: PC_PDB_2019
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};
struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript
{
    namespace SoundMgrInternal
    {
        // src: PC_PDB_2019
        class SaveSoundCallbacksFunctor
        {
        public:
            BSContainer::ForEachResult operator()(unsigned int auiSoundID, const BSTSmartPointer<WaitingOnSoundScripts, BSTSmartPointerIntrusiveRefCount>& akWaiting);

            bool bSuccess;          // 00
            BSStorage& rkStorage;   // 08
        };

        BSContainer::ForEachResult SaveSoundCallbacksFunctor::operator()(unsigned int auiSoundID, const BSTSmartPointer<WaitingOnSoundScripts, BSTSmartPointerIntrusiveRefCount>& akWaiting)
        {
            bSuccess = bSuccess && rkStorage.SaveData(auiSoundID);
            bSuccess = bSuccess && akWaiting && SaveSuspendedScriptArray(rkStorage, akWaiting->Scripts);
            return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
        }
    }
}
}   // namespace f4m_1413571c0

// @f4 0x141357280
namespace f4m_141357280 {
class MemoryManager;

struct SharedValueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct SharedValueArrayControl {
    volatile long referenceCount;
    SharedValueArray array;
};

struct SharedValueArrayOwner {
    void* unknown00;
    SharedValueArrayControl* control;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_14134f750(SharedValueArray* array);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from releasing the shared array before optionally freeing its owner.
SharedValueArrayOwner* DestroySharedValueArrayOwner(SharedValueArrayOwner* owner, uint32_t flags)
{
    SharedValueArrayControl* control = owner->control;
    owner->value = nullptr;
    if (control && _InterlockedDecrement(&control->referenceCount) == 0) {
        FUN_14134f750(&control->array);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, control, false);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_141357280

// @f4 0x141357330
namespace f4m_141357330 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d91220[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145add0c8;
void* FUN_1413568d0(void*, void (*)(), unsigned char);
void FUN_141357820();
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_141357330(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d91220;
    FUN_1413568d0(&apArg1->m20, FUN_141357820, 1);
    DAT_145add0c8 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141357330

// @f4 0x1413573b0
namespace f4m_1413573b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14134f750(void*, int);

void* FUN_1413573b0(void* apArg1, int apArg2)
{
    FUN_14134f750((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413573b0

// @f4 0x141357420
namespace f4m_141357420 {
// FUN_141357420: appends a (key, counted reference) entry to the array.

struct EntryObject
{
    virtual void DeleteThis(unsigned int a_flags) throw();

    long refCount;
};

struct EntryObjectPtr
{
    explicit EntryObjectPtr(EntryObject* a_object) throw() : ptr(a_object)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    EntryObjectPtr(const EntryObjectPtr& a_other) throw() : ptr(a_other.ptr)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~EntryObjectPtr() throw()
    {
        EntryObject* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }

    EntryObject* ptr;
};

struct KeyedEntry
{
    KeyedEntry(unsigned int a_key, const EntryObjectPtr& a_object) throw() : key(a_key), object(a_object) {}

    unsigned int key;
    EntryObjectPtr object;
};

struct KeyedEntryArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct KeyedEntryList
{
    void FUN_141357420(unsigned int a_key, EntryObject* a_object);

    void* unk00;
    KeyedEntryArray entries;
};

void KeyedEntryList::FUN_141357420(unsigned int a_key, EntryObject* a_object)
{
    if (a_object) {
        _InterlockedIncrement(&a_object->refCount);
    }
    {
        KeyedEntryArray* list = &entries;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
        uint32_t index = list->base.AddUninitialized(functor, list->allocator.capacity, sizeof(KeyedEntry));
        KeyedEntry* entry = static_cast<KeyedEntry*>(list->allocator.data) + index;
        if (entry) {
            entry->key = a_key;
            entry->object.ptr = a_object;
            if (a_object) {
                _InterlockedIncrement(&a_object->refCount);
            }
        }
    }
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->DeleteThis(1);
    }
}
}   // namespace f4m_141357420

// @f4 0x1413574b0
namespace f4m_1413574b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1413574b0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1413574b0

// @f4 0x1413575a0
namespace f4m_1413575a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1413575a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1413575a0

// @f4 0x141357630
namespace f4m_141357630 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141357630(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141357630(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141357630

// @f4 0x141357690
namespace f4m_141357690 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern void FUN_141357090(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool FUN_141357690(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        FUN_141357090(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_141357690

// @f4 0x141357730
namespace f4m_141357730 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141357730

// @f4 0x141357820
namespace f4m_141357820 {
// Does nothing (an empty override or callback).
void FUN_141357820()
{
}
}   // namespace f4m_141357820

// @f4 0x141357830
namespace f4m_141357830 {
extern void* DAT_145add0c8;

void* FUN_141357830()
{
    return DAT_145add0c8;
}
}   // namespace f4m_141357830

// @f4 0x141357840
namespace f4m_141357840 {
extern void* DAT_145add0c8;

void* FUN_141357840()
{
    return DAT_145add0c8;
}
}   // namespace f4m_141357840

// @f4 0x141357850
namespace f4m_141357850 {
extern char DAT_145add0c8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141357850() const;
};

const void* BGSProcedureRangeExecState::FUN_141357850() const
{
    return &DAT_145add0c8;
}
}   // namespace f4m_141357850

// @f4 0x141357860
namespace f4m_141357860 {
void* FUN_141357860(void* value)
{
    return value;
}
}   // namespace f4m_141357860

// @f4 0x141357870
namespace f4m_141357870 {
void* FUN_141357870(void* value)
{
    return value;
}
}   // namespace f4m_141357870

// @f4 0x141357880
namespace f4m_141357880 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141357880(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141357880

// @f4 0x141357890
namespace f4m_141357890 {
struct Record_141357890
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_141357890(const Record_141357890* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_141357890

// @f4 0x1413578a0
namespace f4m_1413578a0 {
unsigned char FUN_1413578a0(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_1413578a0

// @f4 0x1413578b0
namespace f4m_1413578b0 {
extern char DAT_143810e68;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1413578b0() const;
};

const void* BGSProcedureRangeExecState::FUN_1413578b0() const
{
    return &DAT_143810e68;
}
}   // namespace f4m_1413578b0

// @f4 0x1413578c0
namespace f4m_1413578c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413578c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413578c0

// @f4 0x1413578d0
namespace f4m_1413578d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413578d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413578d0

// @f4 0x1413578e0
namespace f4m_1413578e0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_1413578e0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_1413578e0* next;
};

struct Table_FUN_1413578e0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1413578e0* entries;
};

void FUN_141357b10(Table_FUN_1413578e0* table, Entry_FUN_1413578e0* entries, unsigned int hash, Entry_FUN_1413578e0* source);

void FUN_1413578e0(Table_FUN_1413578e0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1413578e0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1413578e0* entries = (Entry_FUN_1413578e0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1413578e0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1413578e0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_141357b10(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1413578e0

// @f4 0x1413579f0
namespace f4m_1413579f0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_14134f750(void* member);

class SharedData_1413579f0
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    volatile long refCount;     // 0x00
    char pad04[4];
    char member08[0x10];        // 0x08
};

void FUN_1413579f0(SharedData_1413579f0* data)
{
    if (data && _InterlockedDecrement(&data->refCount) == 0)
    {
        FUN_14134f750(data->member08);
        delete data;
    }
}
}   // namespace f4m_1413579f0

// @f4 0x141357a40
namespace f4m_141357a40 {
struct UnkMap_141357a40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141357a40
{
    uint64_t unk00;
    UnkMap_141357a40 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_1413566c0(UnkMap_141357a40* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_141357a40(UnkOwner_141357a40* a_this, const uint32_t* a_key)
{
    UnkMap_141357a40* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_1413566c0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141357a40

// @f4 0x141357a90
namespace f4m_141357a90 {
uintptr_t FUN_1413566c0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141357a90(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1413566c0(self, a, b, c, scratch);
}
}   // namespace f4m_141357a90

// @f4 0x141357ab0
namespace f4m_141357ab0 {
struct UnkMap_141357ab0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_1413566c0(UnkMap_141357ab0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_141357ab0(UnkMap_141357ab0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_1413566c0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141357ab0

// @f4 0x141357b10
namespace f4m_141357b10 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141357730(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141357b10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141357730(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141357b10

// @f4 0x141357c60
namespace f4m_141357c60 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141357c60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1413569e0(HashMap_141357c60* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1413578e0(HashMap_141357c60* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141357c60(HashMap_141357c60* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1413569e0(map, map->entries, hash, key, value, &existed))
    {
        FUN_1413578e0(map);
    }
}
}   // namespace f4m_141357c60
