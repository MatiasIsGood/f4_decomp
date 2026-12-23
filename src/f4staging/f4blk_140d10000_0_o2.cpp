// src/f4staging/f4blk_140d10000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x140d10000
namespace f4m_140d10000 {
struct UnkObject_140d10000;

// Returns the object it was given (identity accessor).
UnkObject_140d10000* FUN_140d10000(UnkObject_140d10000* self)
{
    return self;
}
}   // namespace f4m_140d10000

// @f4 0x140d10010
namespace f4m_140d10010 {
struct UnkObject_140d10000;

// Returns the object it was given (identity accessor).
UnkObject_140d10000* FUN_140d10010(UnkObject_140d10000* self)
{
    return self;
}
}   // namespace f4m_140d10010

// @f4 0x140d10020
namespace f4m_140d10020 {
struct UnkObject_140d10000;

// Returns the object it was given (identity accessor).
UnkObject_140d10000* FUN_140d10020(UnkObject_140d10000* self)
{
    return self;
}
}   // namespace f4m_140d10020

// @f4 0x140d10030
namespace f4m_140d10030 {
struct UnkObject_140d10000;

// Returns the object it was given (identity accessor).
UnkObject_140d10000* FUN_140d10030(UnkObject_140d10000* self)
{
    return self;
}
}   // namespace f4m_140d10030

// @f4 0x140d10040
namespace f4m_140d10040 {
extern char DAT_14378a30c;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140d10040() const;
};

const void* BGSProcedureRangeExecState::FUN_140d10040() const
{
    return &DAT_14378a30c;
}
}   // namespace f4m_140d10040

// @f4 0x140d10050
namespace f4m_140d10050 {
extern char DAT_14378a310;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140d10050() const;
};

const void* BGSProcedureRangeExecState::FUN_140d10050() const
{
    return &DAT_14378a310;
}
}   // namespace f4m_140d10050

// @f4 0x140d10060
namespace f4m_140d10060 {
extern char DAT_14378a314;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140d10060() const;
};

const void* BGSProcedureRangeExecState::FUN_140d10060() const
{
    return &DAT_14378a314;
}
}   // namespace f4m_140d10060

// @f4 0x140d10070
namespace f4m_140d10070 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void* FUN_140d10070(UnkObject* self) {
    return &self->unk0C;
}
}   // namespace f4m_140d10070

// @f4 0x140d10080
namespace f4m_140d10080 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void* FUN_140d10080(UnkObject* self) {
    return &self->unk0C;
}
}   // namespace f4m_140d10080

// @f4 0x140d10090
namespace f4m_140d10090 {
struct UnkObject_140d10000;

// Returns the object it was given (identity accessor).
UnkObject_140d10000* FUN_140d10090(UnkObject_140d10000* self)
{
    return self;
}
}   // namespace f4m_140d10090

// @f4 0x140d100a0
namespace f4m_140d100a0 {
struct UnkObject_140d10000;

// Returns the object it was given (identity accessor).
UnkObject_140d10000* FUN_140d100a0(UnkObject_140d10000* self)
{
    return self;
}
}   // namespace f4m_140d100a0

// @f4 0x140d100b0
namespace f4m_140d100b0 {
extern "C" void FUN_141b7da30(void* self);
extern "C" void FUN_141b6f390(void* self);
extern "C" void FUN_140d10390(void* self, void* arg);
extern "C" void* DAT_1458d32e8;

extern "C" void FUN_140d100b0(void* self)
{
    void* obj = self;
    FUN_141b7da30(obj);
    void* arg = nullptr;
    void* p = (obj != nullptr) ? reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(obj) + 8) : nullptr;
    FUN_141b6f390(p);
    if (obj != nullptr) {
        arg = reinterpret_cast<uint8_t*>(obj) + 0x10;
    }
    FUN_140d10390(DAT_1458d32e8, arg);
}
}   // namespace f4m_140d100b0

// @f4 0x140d10100
namespace f4m_140d10100 {
enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};

template <class T> class BSTEventSource;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        ID(const char* apPath);
        bool operator==(const ID& aOther) const
        {
            return uiFile == aOther.uiFile && uiExt == aOther.uiExt && uiDir == aOther.uiDir;
        }

        unsigned int uiDir;
    };

    class Location;
    struct NameFoundEvent;
    struct ArchiveRegisteredEvent;

    const char* SkipPrefix(const char* apPath, const char* apPrefix);
    void GetLocationRoot(Location*& arpLocation, bool abCreate);
}

struct TESDataHandlerPostBuildFileListEvent;

// Empty singleton base (static-buffer policy), declared only for the layout.
template <class T>
struct BSTSingletonSDM
{
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key   key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key                                       key_type;
    typedef Value                                     value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy                                hash_policy_type;
    typedef Allocator                                 allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type   key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const value_type&) {}
    };

    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& aKey,
                               const value_type& aValue)
    {
        apEntry->key = aKey;
        apEntry->value = aValue;
        apEntry->pNext = apNext;
    }

    entry_type* GetNewEntry(entry_type* apTable)
    {
        entry_type* pNewEntry = 0;
        if (uiFree)
        {
            do
            {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                entry_type* pEntry = &apTable[uiLastFree];
                if (!pEntry->pNext)
                    pNewEntry = pEntry;
            } while (!pNewEntry);
            --uiFree;
        }
        return pNewEntry;
    }

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, const value_type& aValue,
               PreviousValueFunctor& arPreviousValueHandler)
    {
        if (apTable)
        {
            entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, pTerminator, aKey, aValue);
                --uiFree;
                return true;
            }

            entry_type* pIter = pEntry;
            do
            {
                if (pIter->key == aKey)
                {
                    arPreviousValueHandler(pIter->value);
                    pIter->value = aValue;
                    return true;
                }
                pIter = pIter->pNext;
            } while (pIter != pTerminator);

            entry_type* pNewEntry = GetNewEntry(apTable);
            if (pNewEntry)
            {
                entry_type* pHome = &apTable[(*this)(pEntry->key) & (uiSize - 1)];
                if (pEntry == pHome)
                {
                    ConstructEntry(pNewEntry, pEntry->pNext, aKey, aValue);
                    pEntry->pNext = pNewEntry;
                }
                else
                {
                    entry_type* pPrev = pHome;
                    while (pPrev->pNext != pEntry)
                        pPrev = pPrev->pNext;
                    memcpy_s(pNewEntry, sizeof(entry_type), pEntry, sizeof(entry_type));
                    pPrev->pNext = pNewEntry;
                    ConstructEntry(pEntry, pTerminator, aKey, aValue);
                }
                return true;
            }
        }
        return false;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type*  pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    __forceinline bool SetAtImpl(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        const unsigned int uiHash = (*this)(aKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kPrevious;
        while (!this->SetAt(pTable, uiHash, aKey, aValue, kPrevious))
            Rehash();
        return true;
    }

    typename Traits::entry_type* pTable;

private:
    void Rehash();
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key   key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    __forceinline bool SetAt(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        return this->SetAtImpl(aKey, aValue);
    }
};

namespace AppResourceCaching
{
    namespace Internal
    {
        template <class Key>
        struct HPol
        {
            unsigned int operator()(const Key& aKey) const { return aKey; }
        };

        template <>
        struct HPol<BSResource::ID>
        {
            unsigned int operator()(const BSResource::ID& aKey) const { return aKey.uiFile; }
        };
    }

    // Scatter table of a key type with the AppResourceCaching hash policy (type name is a guess).
    template <class Key, class Value>
    struct ScatterTable
        : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
              Internal::HPol<Key>,
              BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
    {
    };

    template <class Key, class Value>
    class HashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, ScatterTable<Key, Value> > >
    {
    };

    namespace
    {
        // Bases from the Manager vtable symbols (one vtable per event sink) and its RTTI.
        class Manager : public BSTSingletonSDM<Manager>,
                        public BSTEventSink<BSResource::NameFoundEvent>,
                        public BSTEventSink<BSResource::ArchiveRegisteredEvent>,
                        public BSTEventSink<TESDataHandlerPostBuildFileListEvent>
        {
        public:
            void RegisterName(const char* apNameText);

        private:
            void AddESMOp(const char* apName, BSResource::Location& arLocation, unsigned int auiIndex);
            void AddOp(const char* apName, BSResource::Location& arLocation, unsigned int auiIndex);

        public:
            uint64_t uiUnknown18;   // meaning unknown
            HashMap<unsigned int, unsigned int> kDirMap;      // name is a guess
            HashMap<BSResource::ID, unsigned int> kFileMap;   // name is a guess
            HashMap<BSResource::ID, BSResource::ID> kFileSet; // name is a guess
            uint64_t uiUnknownB0;   // meaning unknown
            uint64_t uiUnknownB8;   // meaning unknown
            uint64_t uiUnknownC0;   // meaning unknown
            uint64_t uiUnknownC8;   // meaning unknown
            uint64_t uiUnknownD0;   // meaning unknown
            uint64_t uiUnknownD8;   // meaning unknown
            uint64_t uiUnknownE0;   // meaning unknown
            uint64_t uiUnknownE8;   // meaning unknown
            uint64_t uiUnknownF0;   // meaning unknown
            uint64_t uiUnknownF8;   // meaning unknown
            uint64_t uiUnknown100;  // meaning unknown
            uint64_t uiUnknown108;  // meaning unknown
            void* pTask;            // BSTSmartPointer<BSResource::CacheDrive::Task>
            unsigned int uiUnknown118;  // meaning unknown
            unsigned int uiLastDir;     // name is a guess
            unsigned int uiLastValue;   // name is a guess
            unsigned int uiNextIndex;   // name is a guess
            unsigned int uiUnknown128;  // meaning unknown
            bool bLastDirFound;         // name is a guess
            bool bEnabled;              // name is a guess
        };
    }
}

extern BSResource::ID DAT_145a738a0;   // FullDir
extern BSResource::ID DAT_145a738b0;
extern BSResource::ID DAT_145a738c0;

namespace AppResourceCaching
{
    namespace
    {
        // src: PC_PDB_2019 0x140d10100
        void Manager::RegisterName(const char* apNameText)
        {
            if (bEnabled && apNameText && *apNameText)
            {
                BSResource::ID id(BSResource::SkipPrefix(apNameText, "data\\"));
                if (id.uiFile == DAT_145a738a0.uiFile)
                {
                    // the key goes in as a value copy of the directory hash
                    kDirMap.SetAt(+id.uiDir, uiNextIndex);
                }
                else if (id.uiExt == DAT_145a738b0.uiExt)
                {
                    kFileMap.SetAt(id, uiNextIndex);
                }
                else
                {
                    BSResource::Location* ploc = 0;
                    BSResource::GetLocationRoot(ploc, false);
                    if (id.uiExt == DAT_145a738c0.uiExt)
                        AddESMOp(apNameText, *ploc, uiNextIndex);
                    else
                        AddOp(apNameText, *ploc, uiNextIndex);
                }
                ++uiNextIndex;
            }
        }
    }
}
}   // namespace f4m_140d10100

// @f4 0x140d10390
namespace f4m_140d10390 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140d10390(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d10390

// @f4 0x140d10540
namespace f4m_140d10540 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

struct Entry_FUN_140d10540
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140d10540* next;
};

struct Table_FUN_140d10540
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140d10540* entries;
};

void FUN_140d10920(Table_FUN_140d10540* table, Entry_FUN_140d10540* entries, unsigned int hash, Entry_FUN_140d10540* source);

void FUN_140d10540(Table_FUN_140d10540* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140d10540* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140d10540* entries = (Entry_FUN_140d10540*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140d10540), 0, false);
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
        Entry_FUN_140d10540* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                FUN_140d10920(table, table->entries, e->key, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140d10540

// @f4 0x140d10640
namespace f4m_140d10640 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

struct Entry_FUN_140d10640
{
    unsigned int key;
    unsigned int pad04;
    void* value[1];
    Entry_FUN_140d10640* next;
};

struct Table_FUN_140d10640
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140d10640* entries;
};

void FUN_140d10aa0(Table_FUN_140d10640* table, Entry_FUN_140d10640* entries, unsigned int hash, Entry_FUN_140d10640* source);

void FUN_140d10640(Table_FUN_140d10640* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140d10640* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140d10640* entries = (Entry_FUN_140d10640*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140d10640), 0, false);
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
        Entry_FUN_140d10640* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                FUN_140d10aa0(table, table->entries, e->key, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140d10640

// @f4 0x140d10740
namespace f4m_140d10740 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10740(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_FUN_140d10740
{
    unsigned int key[3];
    unsigned int padkey[1];
    Entry_FUN_140d10740* next;
};

struct Table_FUN_140d10740
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140d10740* entries;
};

void FUN_140d10bf0(Table_FUN_140d10740* table, Entry_FUN_140d10740* entries, unsigned int hash, Entry_FUN_140d10740* source);

void FUN_140d10740(Table_FUN_140d10740* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140d10740* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140d10740* entries = (Entry_FUN_140d10740*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140d10740), 0, false);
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
        Entry_FUN_140d10740* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10740(&hash, e->key, sizeof(e->key), 0);
                FUN_140d10bf0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140d10740

// @f4 0x140d10920
namespace f4m_140d10920 {
struct ScatterEntry_140d10920 {
    uint32_t key;
    uint8_t val[4];
    ScatterEntry_140d10920* next;
};

struct ScatterTable_140d10920;



struct ScatterTable_140d10920 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140d10920* sentinel;

    __forceinline ScatterEntry_140d10920* GetNewEntry(ScatterEntry_140d10920* entries) {
        ScatterEntry_140d10920* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry_140d10920* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry_140d10920* entries, uint32_t hash, ScatterEntry_140d10920* srcEntry);
};

// src: PC_PDB_2019 0x140d10920
bool ScatterTable_140d10920::SetAt(ScatterEntry_140d10920* entries, uint32_t hash, ScatterEntry_140d10920* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_140d10920* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_140d10920), srcEntry, sizeof(ScatterEntry_140d10920));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140d10920* freeEntry = GetNewEntry(entries);
            uint32_t existingHash = entry->key;
            ScatterEntry_140d10920* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_140d10920), srcEntry, sizeof(ScatterEntry_140d10920));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_140d10920), entry, sizeof(ScatterEntry_140d10920));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_140d10920), srcEntry, sizeof(ScatterEntry_140d10920));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140d10920

// @f4 0x140d10aa0
namespace f4m_140d10aa0 {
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
};

extern HashEntry* FUN_140d0f750(HashTable* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool FUN_140d10aa0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* freeEntry = FUN_140d0f750(table);
            HashEntry* home = &entries[size_t(bucket->key) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140d10aa0

// @f4 0x140d10bf0
namespace f4m_140d10bf0 {
struct ScatterEntry_140d10bf0 {
    uint8_t payload[0x10];
    ScatterEntry_140d10bf0* next;
};

struct ScatterTable_140d10bf0;
extern ScatterEntry_140d10bf0* FUN_140d0f7b0(ScatterTable_140d10bf0* table, ScatterEntry_140d10bf0* entries);
extern void FUN_141b10740(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable_140d10bf0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140d10bf0* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_140d10bf0* entries, uint32_t hash, const ScatterEntry_140d10bf0* entry);
};

bool ScatterTable_140d10bf0::InsertEntry(ScatterEntry_140d10bf0* entries, uint32_t hash, const ScatterEntry_140d10bf0* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_140d10bf0* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_140d10bf0), entry, sizeof(ScatterEntry_140d10bf0));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_140d10bf0* freeSlot = FUN_140d0f7b0(this, entries);
            uint32_t existingHash;
            FUN_141b10740(&existingHash, bucket, 0xc, 0);
            ScatterEntry_140d10bf0* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_140d10bf0), entry, sizeof(ScatterEntry_140d10bf0));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_140d10bf0), bucket, sizeof(ScatterEntry_140d10bf0));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_140d10bf0), entry, sizeof(ScatterEntry_140d10bf0));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140d10bf0

// @f4 0x140d10d50
namespace f4m_140d10d50 {
uint64_t FUN_140d0d310(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);
void FUN_140d10540(uint64_t);

void FUN_140d10d50(int64_t argument1,uint32_t *argument2,uint64_t argument3)

{
  uint32_t value1;
  char value2;
  uint8_t auStackX_8 [8];
  
  value1 = *argument2;
  value2 = (char)(FUN_140d0d310((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x20)),(uint32_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(auStackX_8)));
  while (value2 == '\0') {
    FUN_140d10540((uint64_t)(argument1));
    value2 = (char)(FUN_140d0d310((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x20)),(uint32_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(auStackX_8)));
  }
  return;
}
}   // namespace f4m_140d10d50

// @f4 0x140d10de0
namespace f4m_140d10de0 {
uint64_t FUN_140d0d470(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);
void FUN_140d10640(uint64_t);

void FUN_140d10de0(int64_t argument1,uint32_t *argument2,uint64_t argument3)

{
  uint32_t value1;
  char value2;
  uint8_t auStackX_8 [8];
  
  value1 = *argument2;
  value2 = (char)(FUN_140d0d470((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x20)),(uint32_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(auStackX_8)));
  while (value2 == '\0') {
    FUN_140d10640((uint64_t)(argument1));
    value2 = (char)(FUN_140d0d470((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x20)),(uint32_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(auStackX_8)));
  }
  return;
}
}   // namespace f4m_140d10de0

// @f4 0x140d10e70
namespace f4m_140d10e70 {
// Object layout as used here: a pointer at +0x20 is passed on to the helper.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void FUN_141b10740(uint32_t* result, void* key, uint32_t size, void* extra);
extern void FUN_140d10740(Owner* owner);
extern bool FUN_140d0d630(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// Retries the keyed lookup until it succeeds, resetting the owner between attempts.
bool FUN_140d10e70(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    FUN_141b10740(&checksum, key, 12, 0);
    uint32_t value = checksum;
    uint8_t result;
    bool done = FUN_140d0d630(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        FUN_140d10740(owner);
        done = FUN_140d0d630(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace f4m_140d10e70

// @f4 0x140d10f70
namespace f4m_140d10f70 {
extern "C" void FUN_141b7da50(void* self);
extern "C" void FUN_141b6f3f0(void* self);
extern "C" void FUN_140d10fc0(void* self, void* arg);
extern "C" void* DAT_1458d32e8;

extern "C" void FUN_140d10f70(void* self)
{
    void* obj = self;
    FUN_141b7da50(obj);
    void* arg = nullptr;
    void* p = (obj != nullptr) ? reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(obj) + 8) : nullptr;
    FUN_141b6f3f0(p);
    if (obj != nullptr) {
        arg = reinterpret_cast<uint8_t*>(obj) + 0x10;
    }
    FUN_140d10fc0(DAT_1458d32e8, arg);
}
}   // namespace f4m_140d10f70

// @f4 0x140d10fc0
namespace f4m_140d10fc0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_14012bed0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140d10fc0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140d10fc0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_14012bed0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d10fc0
