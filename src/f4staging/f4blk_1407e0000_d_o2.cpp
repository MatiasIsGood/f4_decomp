// src/f4staging/f4blk_1407e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "Setting.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1407ed250
namespace f4m_1407ed250 {
// A 40-byte record.
struct Record {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct RecordArray {
    Record* records;
};

// FUN_1407ed250: returns the address of the record at an index.  src: reasoned name (placeholder kept)
Record* FUN_1407ed250(RecordArray* array, uint32_t index)
{
    return &array->records[index];
}
}   // namespace f4m_1407ed250

// @f4 0x1407ed270
namespace f4m_1407ed270 {
// src: PC_PDB_2019 0x1407ed270
// Shared/Events/BGSStoryEventManager.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

protected:
    entry_type* FindImpl(const key_type& kKey) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T>
struct BSTSingletonImplicit
{
};

struct BGSRegisteredStoryEvent;
class BGSStoryEvent;

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    unsigned int GetEventIndex(unsigned int auiUniqueID) const;

    BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator> RegisteredEventArray;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RegisteredEventIDMap;
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> EventArray;
    BSSpinLock EventArrayLock;
};

unsigned int BGSStoryEventManager::GetEventIndex(unsigned int auiUniqueID) const
{
    unsigned int uiIndex;
    if (RegisteredEventIDMap.GetValue(auiUniqueID, uiIndex))
        return uiIndex;
    return 0xFFFFFFFF;
}
}   // namespace f4m_1407ed270

// @f4 0x1407ed300
namespace f4m_1407ed300 {
struct Elem {
    uint32_t pad;
    uint32_t key;
    uint32_t rest[4];
};
struct ElemArray {
    Elem *data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};
struct Slot {
    uint64_t pad;
    ElemArray *array;
    uint64_t rest[3];
};
struct Table {
    Slot *slots;
    int FUN_1407ed300(uint32_t index, uint32_t key);
};
int Table::FUN_1407ed300(uint32_t index, uint32_t key) {
    int result = -1;
    ElemArray *arr = slots[index].array;
    for (uint32_t i = 0; i < arr->size; ++i) {
        if (result != -1)
            break;
        if (arr->data[i].key == key)
            result = i;
    }
    return result;
}
}   // namespace f4m_1407ed300

// @f4 0x1407ed350
namespace f4m_1407ed350 {
struct FUN_1407ed350_Entry
{
    uint64_t unk00;
    void*    object; // 0x08
    uint8_t  unk10[0x18];
};

// Reasoned: the object of entry i (40-byte entries at 0x00).
struct FUN_1407ed350_Array
{
    void* FUN_1407ed350(uint32_t index) const;
    FUN_1407ed350_Entry* data;
};

void* FUN_1407ed350_Array::FUN_1407ed350(uint32_t index) const
{
    return data[index].object;
}
}   // namespace f4m_1407ed350

// @f4 0x1407ed570
namespace f4m_1407ed570 {
extern const char DAT_142c5aa80[];

struct Parts_1407ed370
{
    char text[6][260];
};

void FUN_1407ed370(void* arg0, Parts_1407ed370* parts, void* arg2);

void FUN_1407ed570(void* arg0, char* buffer, uint32_t size, void* arg3)
{
    Parts_1407ed370 parts;
    buffer[0] = 0;
    FUN_1407ed370(arg0, &parts, arg3);
    for (uint32_t i = 0; i < 6; ++i)
    {
        if (parts.text[i][0])
        {
            if (i)
                strcat_s(buffer, size, DAT_142c5aa80);
            strcat_s(buffer, size, parts.text[i]);
        }
    }
}
}   // namespace f4m_1407ed570

// @f4 0x1407ed610
namespace f4m_1407ed610 {
// src: PC_PDB_2019 0x1407ed610

class BGSStoryEvent {
public:
    uint8_t pad[0x38];
};

class BGSStoryTeller {
public:
    void AddStoryEvent(const BGSStoryEvent& aEvent);
};

extern BGSStoryTeller* DAT_1458d0778;

template <class T>
class BSTSingletonImplicit {
};

class BGSRegisteredStoryEvent;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t idx) {
        return static_cast<T*>(data)[idx];
    }
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

typedef struct MemCtxGuard {
    uint32_t prev;
    MemCtxGuard(uint32_t ctx) throw() : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemCtxGuard() throw() {
        DAT_146a8c9c0 = prev;
    }
} MemCtxGuard;

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
public:
    void ProcessEvents() throw();

    BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator> RegisteredEventArray;
    uint8_t RegisteredEventIDMap[0x30];
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> EventArray;
    BSSpinLock EventArrayLock;
};

void BGSStoryEventManager::ProcessEvents() throw() {
    MemCtxGuard guard(108);
    if (EventArray.size != 0) {
        EventArrayLock.Lock();
        for (uint32_t i = 0; i < EventArray.size; ++i) {
            DAT_1458d0778->AddStoryEvent(EventArray[i]);
        }
        EventArray.Clear();
        EventArrayLock.Unlock();
    }
}
}   // namespace f4m_1407ed610

// @f4 0x1407ed6e0
namespace f4m_1407ed6e0 {
struct Stream_1407ed6e0
{
    char pad00[8];
    char* data;                 // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14

    void FUN_140d0a110(uint32_t newSize) throw();   // grow

    void Write32(const uint32_t& v)
    {
        uint32_t newSize = size + 4;
        if (newSize > capacity)
            FUN_140d0a110(newSize);
        *(uint32_t*)(data + size) = v;
        size = newSize;
    }
};

extern uint32_t DAT_145a57f18;

void FUN_140d09c70(Stream_1407ed6e0* stream, uint32_t count) throw();

struct Elem_1407ed6e0
{
    char pad[0x38];
};

void FUN_1407ec760(Elem_1407ed6e0* elem, Stream_1407ed6e0* stream) throw();

struct Array_1407ed6e0
{
    Elem_1407ed6e0* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10
};

class Owner_1407ed6e0
{
public:
    void FUN_1407ed6e0(Stream_1407ed6e0* stream);

    char pad00[0x48];
    Array_1407ed6e0 items;      // 0x48
};

void Owner_1407ed6e0::FUN_1407ed6e0(Stream_1407ed6e0* stream)
{
    uint32_t tag = DAT_145a57f18;
    stream->Write32(tag);
    Array_1407ed6e0* arr = &items;
    uint32_t n = arr ? items.size : 0;
    FUN_140d09c70(stream, n);
    size_t offset = 0;
    for (uint32_t i = 0; i < n; ++i, offset += sizeof(Elem_1407ed6e0))
        FUN_1407ec760((Elem_1407ed6e0*)((char*)arr->data + offset), stream);
}
}   // namespace f4m_1407ed6e0

// @f4 0x1407ed790
namespace f4m_1407ed790 {
extern char DAT_145a57f18[];

struct StoryEventEntry {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
};

class BGSStoryEventArray {
public:
    bool SetSize(uint32_t size);

    StoryEventEntry* data;
    uint32_t capacity;
    uint32_t size;
};

struct StoryEventOwner {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    BGSStoryEventArray events;
};

void FUN_140d06e20(void* stream, const char* tag, uint32_t a, uint32_t b);
uint32_t FUN_140d06dc0(void* stream);
void FUN_1407ec940(StoryEventEntry* entry, void* stream);

// FUN_1407ed790: reads the event count and then each event entry from the stream.
void FUN_1407ed790(StoryEventOwner* self, void* stream)
{
    FUN_140d06e20(stream, DAT_145a57f18, 4, 4);
    uint32_t count = FUN_140d06dc0(stream);
    self->events.SetSize(count);
    if (count) {
        size_t n = count;
        size_t offset = 0;
        do {
            FUN_1407ec940((StoryEventEntry*)((uint8_t*)self->events.data + offset), stream);
            offset += sizeof(StoryEventEntry);
            --n;
        } while (n);
    }
}
}   // namespace f4m_1407ed790

// @f4 0x1407ed820
namespace f4m_1407ed820 {
extern uint32_t DAT_145a57f18;

// Reasoned: clears the global count, and this object's count (0x58) when it has a target (0x48).
struct FUN_1407ed820_Object
{
    void FUN_1407ed820();

    uint8_t  unk00[0x48];
    void*    target; // 0x48
    uint8_t  unk50[8];
    uint32_t count;  // 0x58
};

void FUN_1407ed820_Object::FUN_1407ed820()
{
    DAT_145a57f18 = 0;
    if (target)
        count = 0;
}
}   // namespace f4m_1407ed820

// @f4 0x1407ed840
namespace f4m_1407ed840 {
extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread

struct Record
{
    uint8_t data[0x38];
};

struct RecordArray
{
    Record* records;
    uint32_t count;
    uint32_t capacity;
};

struct RecordTable
{
    uint8_t unk00[0x48];
    RecordArray array;
    uint8_t unk58[8];
    BSSpinLock lock;

    uint32_t FUN_1407ed840(uint32_t key, void* extra);
};

void FUN_1400244d0(BSSpinLock* lock, int32_t spinCount);
uint32_t FUN_1407edb30(RecordArray* array, uint32_t key, void* extra);
uint32_t FUN_1407ec740(Record* record);

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

inline void ReleaseLock(BSSpinLock* lock)
{
    uint32_t count = lock->lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        lock->owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Finds or creates the record for the key under the table lock and returns its value.
uint32_t RecordTable::FUN_1407ed840(uint32_t key, void* extra)
{
    AllocationContextScope scope;
    scope.Enter(0x6c);
    FUN_1400244d0(&lock, 0);
    uint32_t index = FUN_1407edb30(&array, key, extra);
    uint32_t result = FUN_1407ec740(&array.records[index]);
    ReleaseLock(&lock);
    scope.Leave();
    return result;
}
}   // namespace f4m_1407ed840

// @f4 0x1407ed900
namespace f4m_1407ed900 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407ed900(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ed900

// @f4 0x1407ed980
namespace f4m_1407ed980 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407ed980(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ed980

// @f4 0x1407eda10
namespace f4m_1407eda10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407eda10(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407eda10

// @f4 0x1407eda60
namespace f4m_1407eda60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407eda60(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407eda60

// @f4 0x1407edae0
namespace f4m_1407edae0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407edae0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407edae0

// @f4 0x1407edb00
namespace f4m_1407edb00 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407edb00(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407edb00

// @f4 0x1407edbc0
namespace f4m_1407edbc0 {
// A record in the table walked below.
struct TableEntry {
    uint32_t id;
    uint32_t slot;
    void* links[6];
};

// The table header: its first field points at the records.
struct TableHeader {
    TableEntry* entries;
};

void FUN_1407ec560(TableEntry* entry, uint32_t a4, void* a5);

// Visits a run of table records, skipping an absent table position.
void FUN_1407edbc0(TableHeader* table, uint32_t first, uint32_t count, uint32_t a4, void* a5) {
    TableEntry* entry = table->entries + first;
    for (uint32_t i = 0; i < count; ++i, ++entry) {
        if (entry)
            FUN_1407ec560(entry, a4, a5);
    }
}
}   // namespace f4m_1407edbc0

// @f4 0x1407edc40
namespace f4m_1407edc40 {
uint64_t FUN_140044040(uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_142c4bb83[];

uint64_t FUN_1407edc40(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_140044040(arg1, (value3 != 0) ? value3 : reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    return arg1;
}
}   // namespace f4m_1407edc40

// @f4 0x1407edc80
namespace f4m_1407edc80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1407edc80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1407edc80

// @f4 0x1407edca0
namespace f4m_1407edca0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1407edca0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1407edca0

// @f4 0x1407edcd0
namespace f4m_1407edcd0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The empty string.  src: reasoned (.rdata)
extern const char DAT_142c4bb83[];

// A string that owns its characters.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSStringT {
public:
    BSStringT() : data(0), length(0), capacity(0) {}
    BSStringT(const BSStringT& other) : data(0), length(0), capacity(0) { FUN_140044040(other.c_str(), 0); }
    BSStringT& operator=(const BSStringT& other)
    {
        FUN_140044040(other.c_str(), 0);
        return *this;
    }

    const char* c_str() const { return data ? data : DAT_142c4bb83; }

    // BSStringT<char,-1,DynamicMemoryManagementPol>::Set  // src: modding community (Buffout 4 PDB)
    void FUN_140044040(const char* text, uint64_t length);

    char* data;
    uint16_t length;
    uint16_t capacity;
};

// A story event type that scripts registered.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSRegisteredStoryEvent {
public:
    BGSRegisteredStoryEvent(BGSRegisteredStoryEvent& other);

    uint32_t eventID;
    void* keyword;
    BSStringT name;
    bool enabled;
};

// src: modding community (Buffout 4 PDB)
BGSRegisteredStoryEvent::BGSRegisteredStoryEvent(BGSRegisteredStoryEvent& other) : eventID(other.eventID), keyword(other.keyword), name(other.name), enabled(other.enabled)
{
}
}   // namespace f4m_1407edcd0

// @f4 0x1407edd30
namespace f4m_1407edd30 {
void FUN_1407ee020(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_1407edd30(void* apArg1)
{
    FUN_1407ee020(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_1407edd30

// @f4 0x1407edd60
namespace f4m_1407edd60 {
struct BGSStoryEvent;  // BGSStoryEvent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1407edd60();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSStoryEventArray::FUN_1407edd60()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1407edd60

// @f4 0x1407eddb0
namespace f4m_1407eddb0 {
struct Object
{
    uint8_t unknown000[0x10];
    void* allocation;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* counter);

void FUN_1407eddb0(Object* object)
{
    void* allocation = object->allocation;
    if (allocation != NULL)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(allocation, false);
        object->allocation = NULL;
    }
}
}   // namespace f4m_1407eddb0

// @f4 0x1407ede50
namespace f4m_1407ede50 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

Object* FUN_1407ede50(Object* apArg1, int apArg2)
{
    void* value3 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value2 = apArg1->m10;
        if (DAT_1438cce00 != 2)
        {
            void* value = apArg1->m10;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value2 = value;
        }
        FUN_141b0f2e0(DAT_1438cc980, value2, 0);
        apArg1->m10 = 0;
        value3 = value2;
    }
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
}   // namespace f4m_1407ede50

// @f4 0x1407edfa0
namespace f4m_1407edfa0 {
struct BGSRegisteredStoryEvent;  // BGSRegisteredStoryEvent

// BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>
struct BGSRegisteredStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSRegisteredStoryEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BGSRegisteredStoryEvent) */);
}
}   // namespace f4m_1407edfa0

// @f4 0x1407edfe0
namespace f4m_1407edfe0 {
struct BGSStoryEvent;  // BGSStoryEvent

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSStoryEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(BGSStoryEvent) */);
}
}   // namespace f4m_1407edfe0
