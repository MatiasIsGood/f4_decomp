// src/f4staging/f4blk_1416e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1416ec560
namespace f4m_1416ec560 {
void FUN_1416ec580(void* apThis);

void* FUN_1416ec560(void* apThis)
{
	FUN_1416ec580(apThis);
	return apThis;
}
}   // namespace f4m_1416ec560

// @f4 0x1416ec580
namespace f4m_1416ec580 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSTArray.  src: RTTI (BSScrapArrayAllocator)
class Unknown1416ec580ScrapAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1416ec580Functor {
    const void* const* vtable;
    Unknown1416ec580ScrapAllocator* allocator;
};

void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown1416ec580Functor& functor, uint32_t count, uint32_t itemSize);

// A requested animation speed.  src: PC_PDB_2019 (AnimationSpeedInformationTypes::RequestedSpeed)
struct Unknown1416ec580RequestedSpeed {
    uint32_t value;
};

// A BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>.
struct Unknown1416ec580Tuple {
    Unknown1416ec580Tuple(const Unknown1416ec580Tuple& other) : first(other.first), second(other.second) {}

    float first;
    Unknown1416ec580RequestedSpeed second;
};

// A position in an array.
class Unknown1416ec580Iterator {
public:
    explicit Unknown1416ec580Iterator(Unknown1416ec580Tuple* item) : item(item) {}
    Unknown1416ec580Tuple& operator*() const { return *item; }
    Unknown1416ec580Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1416ec580Iterator& other) const { return item != other.item; }

    Unknown1416ec580Tuple* item;
};

// A BSTArray of speeds on the heap allocator.
class Unknown1416ec580Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1416ec580Iterator begin() const
    {
        Unknown1416ec580Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown1416ec580Tuple*>(data);
        }
        return Unknown1416ec580Iterator(first);
    }
    Unknown1416ec580Iterator end() const
    {
        Unknown1416ec580Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1416ec580Tuple*>(data) + size;
        }
        return Unknown1416ec580Iterator(last);
    }
};

// A BSTArray of speeds on the scrap allocator.
class Unknown1416ec580ScrapArray : public Unknown1416ec580ScrapAllocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 0x1416ec580 (BSTArray<BSTTuple<float, RequestedSpeed>, BSScrapArrayAllocator> copy from a heap array)
    Unknown1416ec580ScrapArray(const Unknown1416ec580Array& copy);

    void Reserve(uint32_t count)
    {
        Unknown1416ec580Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, count, sizeof(Unknown1416ec580Tuple));
    }
};

// Builds the array as a copy of a heap array.
Unknown1416ec580ScrapArray::Unknown1416ec580ScrapArray(const Unknown1416ec580Array& copy)
{
    scrapHeap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    Reserve(copy.size);
    for (auto& item : copy) {
        Unknown1416ec580Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1416ec580Tuple));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1416ec580Tuple*>(data) + index) Unknown1416ec580Tuple(item);
        }
    }
}
}   // namespace f4m_1416ec580

// @f4 0x1416ec670
namespace f4m_1416ec670 {
struct ObjectHandle
{
    void* object;
};

struct ObjectEntry
{
    ObjectHandle handle;
    uint32_t key;
    bool removed;
    bool active;
};

struct EntryPool
{
    void* allocator;
    void* allocationContext;
    void** tailLink;
    void* currentBlock;
    void* freeBlocks;
    ObjectEntry* nextEntry;
    void* firstBlock;
    uint32_t entryCount;
};

ObjectEntry* FUN_140e6dba0(EntryPool* pool);
ObjectHandle* FUN_141b41d70(ObjectHandle* target, const ObjectHandle* source);

uint32_t FUN_1416ec670(EntryPool* pool, const ObjectHandle& handle, uint32_t key)
{
    ObjectEntry* entry = FUN_140e6dba0(pool);
    if (entry)
    {
        FUN_141b41d70(&entry->handle, &handle);
        entry->key = key;
        entry->removed = false;
        entry->active = true;
    }
    return pool->entryCount - 1;
}
}   // namespace f4m_1416ec670

// @f4 0x1416ec830
namespace f4m_1416ec830 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_1416ec720(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_1416ec830(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_1416ec720(sorter, data, low, high);
            if (pivot != 0)
                FUN_1416ec830(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_1416ec830

// @f4 0x1416ec8c0
namespace f4m_1416ec8c0 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
    float speed;
};
}

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1416ec8c0
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_1416ec8c0

// @f4 0x1416ec9c0
namespace f4m_1416ec9c0 {
// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->pData)[auiIndex]; }
};

template <class T1, class T2>
struct BSTTuple {
    T1 First;
    T2 Second;
};

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
    uint32_t uiValue;
};
} // namespace AnimationSpeedInformationTypes

namespace TupleUtils {
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<T1, T2>& arLeft, const BSTTuple<T1, T2>& arRight) const {
        return arRight.First > arLeft.First;
    }
};
} // namespace TupleUtils

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue,
                                         const Functor& arFunctor) {
    int iFound = -1;
    int iLow = 0;
    if (arArray.GetSize()) {
        int iHigh = static_cast<int>(arArray.GetSize()) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            if (!arFunctor(arArray[iMid], arValue)) {
                if (arFunctor(arValue, arArray[iMid])) {
                    iHigh = iMid - 1;
                } else {
                    iFound = iMid;
                }
            } else {
                iLow = iMid + 1;
            }
        }
    }
    if (iFound == -1) {
        iFound = iLow;
    }
    return iFound;
}

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> SpeedTuple;

// src: PC_PDB_2019 0x1416ec9c0
template unsigned int
FindFirstGreaterEqualSorted<SpeedTuple, TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>,
                            BSScrapArrayAllocator, SpeedTuple>(
    const BSTArray<SpeedTuple, BSScrapArrayAllocator>& arArray, const SpeedTuple& arValue,
    const TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>& arFunctor);
}   // namespace f4m_1416ec9c0

// @f4 0x1416eca40
namespace f4m_1416eca40 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1416eca40
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed { float speed; };
}
typedef AnimationSpeedInformationTypes::RequestedSpeed RequestedSpeed;
typedef BSTTuple<float, RequestedSpeed> FloatTuple;

template unsigned int FindFirstGreaterEqualSorted<FloatTuple, TupleUtils::FirstObjectSortingFunctor<float, RequestedSpeed>, BSScrapArrayAllocator, FloatTuple>(
    const BSTArray<FloatTuple, BSScrapArrayAllocator>&, const FloatTuple&, const TupleUtils::FirstObjectSortingFunctor<float, RequestedSpeed>&, bool&);
}   // namespace f4m_1416eca40

// @f4 0x1416ecae0
namespace f4m_1416ecae0 {
struct Element_1416ecae0 {
    void* key;          
    uint32_t id;        
    uint8_t flagC;      
    uint8_t flagD;      
    uint16_t unk0e;     
};

struct Chunk_1416ecae0 {
    Element_1416ecae0 elements[16];   
    Chunk_1416ecae0* next;            
};

struct Info_1416ecae0 {
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
    uint64_t unk28;     
    uint64_t unk30;     
    uint64_t unk38;     
    uint64_t unk40;     
    void* targetKey;    
    uint32_t targetId;  
};

struct State_1416ecae0 {
    uint8_t* flag;           
    Info_1416ecae0* info;    
};

struct Context_1416ecae0 {
    uint64_t unk00;              
    Chunk_1416ecae0* chunks;     
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    Element_1416ecae0* current;  
    uint32_t remaining;          
};

int FUN_1416ecae0(Context_1416ecae0* context, State_1416ecae0* state)
{
    Chunk_1416ecae0* chunk = context->chunks;
    uint32_t remaining = context->remaining;
    Element_1416ecae0* element = context->current;
    Element_1416ecae0* end = &chunk->elements[16];
    int result = 1;

    if (remaining != 0) {
        do {
            --remaining;
            if (result != 1)
                break;

            Info_1416ecae0* info = state->info;
            int value;
            if (element->key == info->targetKey
                && element->flagD != 0
                && element->flagC == 0
                && element->id == info->targetId) {
                value = result;
            } else {
                value = 0;
            }
            *state->flag = (uint8_t)value;
            result = (*state->flag == 0);

            ++element;
            if (element >= end) {
                chunk = chunk->next;
                if (chunk != 0) {
                    element = chunk->elements;
                    end = &chunk->elements[16];
                }
            }
        } while (remaining != 0);
    }

    return result;
}
}   // namespace f4m_1416ecae0

// @f4 0x1416ecb80
namespace f4m_1416ecb80 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_1416ecb80(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1416ecb80(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1416ecb80

// @f4 0x1416ecbf0
namespace f4m_1416ecbf0 {
// FUN_1416ecbf0: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); the counted object
// and its pointer are private stand-ins (BSTSmartPointer-style: the last release deletes the object).

class RefCounted
{
public:
    virtual ~RefCounted();

    long refCount;
};

template <class T>
class CountedPointer
{
public:
    CountedPointer& operator=(T* ptr)
    {
        T* old = _ptr;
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

    CountedPointer& operator=(const CountedPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        CountedPointer<RefCounted> value;
        Entry* next;
    };

    bool FUN_1416ecbf0(Entry* table, uint32_t hash, const uint64_t& key, CountedPointer<RefCounted>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::FUN_1416ecbf0(Entry* table, uint32_t hash, const uint64_t& key,
                                 CountedPointer<RefCounted>& value) const
{
    Entry* result = 0;
    if (table)
    {
        Entry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1416ecbf0

// @f4 0x1416ecc90
namespace f4m_1416ecc90 {
// FUN_1416ecc90: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table: hands each entry in use (its key and value) to the callback, marks it free and destroys its key; when asked,
// also lets go of the entry block. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class ScatterTable
{
public:
    struct Pair
    {
        BSFixedString key;
        void* value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void FUN_1416ecc90(EntryCallback callback, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x308];
    Entry* entries;
};

void ScatterTable::FUN_1416ecc90(EntryCallback callback, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                callback(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        if (release)
        {
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_1416ecc90

// @f4 0x1416ecd30
namespace f4m_1416ecd30 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;  // 00
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// An intrusively reference-counted object with a virtual destructor.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    volatile long refCount;  // 08
};

// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr_1416ecd30
{
    RefCountedObject* object;

    ~RefCountedPtr_1416ecd30()
    {
        RefCountedObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }
};

// One slot of a hash table keyed by string.
struct HashEntry
{
    BSFixedString key;    // 00
    RefCountedPtr_1416ecd30 value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr_1416ecd30* value);

// String-keyed hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void FUN_1416ecd30(HashTable* table, HashEntryVisitor visitor, bool release)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                visitor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        if (release) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace f4m_1416ecd30

// @f4 0x1416ece20
namespace f4m_1416ece20 {
class Stream_1416ece20
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual int64_t Read(void* buffer, uint64_t size);     // +0x28

    void FUN_1416ece20(void* out);

    int64_t position;                                      // 0x08
};

struct ScrapBuffer_1416ece20
{
    void* data;
};

void FUN_141b0ed40(ScrapBuffer_1416ece20* self) throw();

void FUN_141b0ecc0(ScrapBuffer_1416ece20* self, uint32_t size, uint32_t alignment) throw();

void FUN_1400395c0(void* out, const char* text) throw();
extern const char DAT_142c4bb83[];

void Stream_1416ece20::FUN_1416ece20(void* out)
{
    uint8_t length = 0;
    position += Read(&length, 1);
    if (!length)
    {
        FUN_1400395c0(out, DAT_142c4bb83);
        return;
    }
    ScrapBuffer_1416ece20 buffer;
    FUN_141b0ecc0(&buffer, length, 8);
    char* data = (char*)buffer.data;
    uint32_t n = length;
    position += Read(data, n);
    FUN_1400395c0(out, data);
    FUN_141b0ed40(&buffer);
}
}   // namespace f4m_1416ece20

// @f4 0x1416ecf80
namespace f4m_1416ecf80 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_1416ecf80(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_1416ecf80

// @f4 0x1416ecfa0
namespace f4m_1416ecfa0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_1416ecfa0(Stream* apThis, const void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_1416ecfa0

// @f4 0x1416ecfc0
namespace f4m_1416ecfc0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_1416ecfc0(Stream* apThis, const void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_1416ecfc0

// @f4 0x1416ecfe0
namespace f4m_1416ecfe0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_1416ecfe0(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_1416ecfe0
