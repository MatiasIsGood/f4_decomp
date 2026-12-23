// src/f4staging/f4blk_141630000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141637030
namespace f4m_141637030 {
struct ValueHandle_1426e77e0;

struct HashEntry_141637030
{
    void* key;
    void* value;
    void* unk10;
    void* unk18;
    HashEntry_141637030* next;
};

struct HashTable_141637030
{
    uint32_t unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t unk0C;
    void* unk10;
    void* allocator;
    HashEntry_141637030* buckets;
};

void FUN_1416428e0(HashEntry_141637030* entry, void** value);
void FUN_141b41e60(ValueHandle_1426e77e0*);
void FUN_141b14580(void* allocator, void* buckets);

void FUN_141637030(HashTable_141637030* table)
{
    HashEntry_141637030* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->next != 0)
                {
                    FUN_1416428e0(entry, &entry->value);
                    entry->next = 0;
                    FUN_141b41e60((ValueHandle_1426e77e0*)entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(table->allocator, table->buckets);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace f4m_141637030

// @f4 0x1416370d0
namespace f4m_1416370d0 {
// Destroys BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedStateMachineData,
// BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData,
// BSTScatterTableDefaultKVStorage> >, 8> > via its destructor. // src: PC_PDB_2019 0x1416370d0

struct BSFixedString {
	const char* pData;
	~BSFixedString();
};

struct SavedStateMachineData {
	BSFixedString first;
	unsigned char pad[0x18];
	BSFixedString ActiveStateName;
};

struct ScatterEntry {
	BSFixedString Key;
	SavedStateMachineData Value;
};

struct ScatterTable {
	unsigned char pad0[4];
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	unsigned char pad1[8];
	void* pThreadScrapHeap;
	ScatterEntry* pTable;
};

void FUN_1416428f0(const BSFixedString& key, const SavedStateMachineData& value);
void FUN_141b14580(void* heap, void* memory);

void FUN_1416370d0(ScatterTable* self)
{
	ScatterEntry* pTable = self->pTable;
	if (pTable != nullptr)
	{
		unsigned int uiSize = self->uiSize;
		if (uiSize != 0)
		{
			SavedStateMachineData* pValue = &pTable->Value;
			do
			{
				--uiSize;
				if (pValue->ActiveStateName.pData != nullptr)
				{
					FUN_1416428f0(pTable->Key, *pValue);
					pValue->ActiveStateName.pData = nullptr;
					pValue->first.~BSFixedString();
					pTable->Key.~BSFixedString();
				}
				++pTable;
				pValue = reinterpret_cast<SavedStateMachineData*>(reinterpret_cast<char*>(pValue) + sizeof(ScatterEntry));
			} while (uiSize != 0);
		}
		FUN_141b14580(self->pThreadScrapHeap, self->pTable);
		self->uiSize = 0;
		self->uiFree = 0;
		self->pTable = nullptr;
		self->uiLastFree = 0;
	}
	else
	{
		self->uiSize = 0;
		self->uiFree = 0;
		self->uiLastFree = 0;
	}
}
}   // namespace f4m_1416370d0

// @f4 0x141637190
namespace f4m_141637190 {
namespace BSStringPool {
struct Entry;
}

class BSFixedString {
public:
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

namespace BShkbUtils {
struct SavedSyncClipGenData {
    uint8_t data[0x98];
};
}

struct ScrapHeap {
    void Deallocate(void* apMem);
};

struct BSTScatterTableDefaultKVStorage {};

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int uiMinSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    typename Traits::entry_type* pSentinel;
};

void FUN_141642900(BSFixedString* apKey, BShkbUtils::SavedSyncClipGenData* apValue);

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type {
protected:
    ~BSTScatterTableBase();

public:
    typename Traits::entry_type* pTable;
};

typedef BSTScatterTableTraits<
    BSFixedString,
    BShkbUtils::SavedSyncClipGenData,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage> >,
    8> SavedSyncClipGenDataTraits;

// src: PC_PDB_2019 0x141637190
template <>
BSTScatterTableBase<SavedSyncClipGenDataTraits>::~BSTScatterTableBase() {
    BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage>* pEntries = this->pTable;
    if (pEntries) {
        uint32_t uiCount = this->uiSize;
        while (uiCount) {
            --uiCount;
            if (pEntries->pNext) {
                FUN_141642900(&pEntries->key, &pEntries->value);
                pEntries->pNext = 0;
                pEntries->key.~BSFixedString();
            }
            ++pEntries;
        }
        this->pScrapHeap->Deallocate(this->pTable);
        this->uiSize = 0;
        this->uiFreeCount = 0;
        this->pTable = 0;
        this->uiFreeOffset = 0;
        return;
    }
    this->uiSize = 0;
    this->uiFreeCount = 0;
    this->uiFreeOffset = 0;
}
}   // namespace f4m_141637190

// @f4 0x141637240
namespace f4m_141637240 {
// BSTScatterTableBase destructor for the SavedTweenerModifierData map. // src: PDB 1.10.155

struct TweenerEntry;

struct ScrapHeap;

struct TweenerEntry
{
    void* Key;            // BSFixedString // src: PDB 1.10.155
    char Value[0x68];     // SavedTweenerModifierData
    TweenerEntry* pNext;  // offset 0x70
};

struct TweenerTable
{
    char gap0;                      // offset 0 // src: PDB 1.10.155
    unsigned int uiSize;            // 4
    unsigned int uiFree;            // 8
    unsigned int uiLastFree;        // 0xc
    void* pTerminator;              // 0x10
    ScrapHeap* pThreadScrapHeap;    // 0x18
    TweenerEntry* pTable;           // 0x20
};

void FUN_141642910(void* aKey, void* aValue); // NoOpFunctor
void FUN_141b14580(ScrapHeap* aHeap, void* aTable); // ScrapHeap::Deallocate
void FUN_141b41e60(void* aString); // BSFixedString destructor

void FUN_141637240(TweenerTable* thisTable)
{
    TweenerEntry* pTable = thisTable->pTable;
    if (pTable != nullptr)
    {
        for (unsigned int i = thisTable->uiSize; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                FUN_141642910(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
                FUN_141b41e60(&pTable->Key);
            }
        }
        FUN_141b14580(thisTable->pThreadScrapHeap, thisTable->pTable);
        thisTable->uiSize = 0;
        thisTable->uiFree = 0;
        thisTable->pTable = nullptr;
        thisTable->uiLastFree = 0;
    }
    else
    {
        thisTable->uiSize = 0;
        thisTable->uiFree = 0;
        thisTable->uiLastFree = 0;
    }
}
}   // namespace f4m_141637240

// @f4 0x1416372e0
namespace f4m_1416372e0 {
struct Entry
{
    const char* key;
    void* value;
    Entry* next;
};

struct EntryPool;
void FUN_141642920(Entry* entry, void** value);
void FUN_141b41e60(const char** key);
void FUN_141b14580(EntryPool* pool, Entry* entries);

struct EntryTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const Entry* chainEnd;
    EntryPool* pool;
    Entry* entries;
};

void FUN_1416372e0(EntryTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                FUN_141642920(entry, &entry->value);
                entry->next = 0;
                FUN_141b41e60(&entry->key);
            }
            ++entry;
        }
        FUN_141b14580(table->pool, table->entries);
        table->capacity = table->freeCount = 0;
        table->entries = 0;
        table->nextProbe = 0;
    }
    else
    {
        table->capacity = table->freeCount = 0;
        table->nextProbe = 0;
    }
}
}   // namespace f4m_1416372e0

// @f4 0x1416373b0
namespace f4m_1416373b0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_1416373b0(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_1416373b0

// @f4 0x1416373f0
namespace f4m_1416373f0 {
struct ValueHandle_1426e77e0;

struct ArrayBlock_1416373f0 {
    void* unk00;                    
    void* data;                     
    uint32_t capacity;              
    uint32_t unk14;                 
    uint32_t size;                  
    uint32_t unk1c;                 
};

struct Owner_1416373f0 {
    void* unk00;                    
    void* unk08;                    
    void* unk10;                    
    ArrayBlock_1416373f0 first;     
    ArrayBlock_1416373f0 second;    
};

void FUN_141b114b0(ArrayBlock_1416373f0* block);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b41e60(ValueHandle_1426e77e0*);

static inline void ClearArray_1416373f0(ArrayBlock_1416373f0* block)
{
    if (block->data)
    {
        FUN_141b114b0(block);
        block->size = 0;
    }
}

void FUN_1416373f0(Owner_1416373f0* owner)
{
    ArrayBlock_1416373f0* block = &owner->second;
    ClearArray_1416373f0(block);
    FUN_141b10fc0(&block->size);
    block = &owner->first;
    ClearArray_1416373f0(block);
    FUN_141b10fc0(&block->size);
    FUN_141b41e60((ValueHandle_1426e77e0*)owner);
}
}   // namespace f4m_1416373f0

// @f4 0x141637450
namespace f4m_141637450 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_141637450(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_141637450

// @f4 0x141637480
namespace f4m_141637480 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_141637480(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_141637480

// @f4 0x141637500
namespace f4m_141637500 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void FUN_141b41e60(Object* obj);

void FUN_141637500(Object* obj)
{
    obj->field18 = 0;
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_141637500

// @f4 0x1416375c0
namespace f4m_1416375c0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void FUN_141b41e60(Object* obj);

void FUN_1416375c0(Object* obj)
{
    obj->field18 = 0;
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_1416375c0

// @f4 0x141637600
namespace f4m_141637600 {
void FUN_141b41e60(void* object);

struct Object_141637600 {
    void* unk00;      // 00
    char member[0x20]; // 08
    void* pointer;    // 28
};

// src: reasoned; clears the +0x28 pointer, then FUN_141b41e60 on the +8 member and on the object. Name unknown.
void FUN_141637600(Object_141637600* object)
{
    object->pointer = 0;
    FUN_141b41e60(object->member);
    FUN_141b41e60(object);
}
}   // namespace f4m_141637600

// @f4 0x1416378f0
namespace f4m_1416378f0 {
// FUN_1416378f0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1416378f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1416378f0 {
    void FUN_1416378f0();

    SmallArrayAllocator_1416378f0 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_1416378f0::FUN_1416378f0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1416378f0

// @f4 0x141637940
namespace f4m_141637940 {
struct Obj_141637940
{
    char pad[0x10];
    char sub[1];            // 0x10

    void FUN_141637940();
};

void FUN_14163dca0(Obj_141637940* self, bool flag);
void FUN_141b10fc0(void* sub);

void Obj_141637940::FUN_141637940()
{
    FUN_14163dca0(this, true);
    FUN_141b10fc0(sub);
}
}   // namespace f4m_141637940

// @f4 0x141637970
namespace f4m_141637970 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_141637970(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_141637970

// @f4 0x1416379b0
namespace f4m_1416379b0 {
struct BSFixedString;
void FUN_141b41e60(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    ~BSFixedString() throw() { FUN_141b41e60(this); }

    void* data;
};

class BSScrapArrayAllocator;
void FUN_141b114b0(BSScrapArrayAllocator* allocator) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// The storage of an array kept in a scrap heap.  src: RTTI (name), reasoned layout
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

// A plain element of the arrays.
struct Element {
    uint64_t unk00;
};

// A scrap-heap array of plain elements, laid out as the engine's dynamic array.
struct ScrapElementArray : BSScrapArrayAllocator, BSTArrayBase {
    ~ScrapElementArray() throw()
    {
        if (data) {
            Element* elements = static_cast<Element*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                elements[i].~Element();
            }
            FUN_141b114b0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

struct NamedArrays {
    void FUN_1416379b0();

    BSFixedString name;
    uint64_t unk08;
    uint64_t unk10;
    ScrapElementArray first;
    ScrapElementArray second;
};

// Destroys the record: its two arrays, then its name.
void NamedArrays::FUN_1416379b0()
{
    this->~NamedArrays();
}
}   // namespace f4m_1416379b0

// @f4 0x141637a10
namespace f4m_141637a10 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_141637a10(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_141637a10

// @f4 0x141637a40
namespace f4m_141637a40 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_141637a40(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_141637a40

// @f4 0x141637a80
namespace f4m_141637a80 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141637a80(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141637a80

// @f4 0x141637ae0
namespace f4m_141637ae0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141637ae0(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141637ae0

// @f4 0x141637b40
namespace f4m_141637b40 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_141637b40();
};

void BufferStub::FUN_141637b40()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141637b40

// @f4 0x141637ba0
namespace f4m_141637ba0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

inline hkMemoryAllocator& getAllocator()
{
    return DAT_14382a4d0;
}

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unknown08();
    virtual void unknown10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0)
        {
            unsigned int newValue;
            long oldValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((unsigned short)newValue == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    union
    {
        volatile long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_refCount;
            unsigned short m_memSize;
        };
    };
};

struct Entry
{
    hkReferencedObject* object;
    unsigned long long value;
};

struct EntryArray
{
    Entry* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_141637ba0(EntryArray* array)
{
    Entry* data = array->m_data;
    for (long long i = array->m_size - 1; i >= 0; --i)
    {
        hkReferencedObject* object = data[i].object;
        if (object)
        {
            object->removeReference();
        }
        data[i].object = 0;
    }
    array->m_size = 0;
    if (array->m_capacityAndFlags >= 0)
    {
        getAllocator().bufFree(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141637ba0

// @f4 0x141637c70
namespace f4m_141637c70 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* block, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* buffer, int32_t size);
};

extern uint8_t DAT_14382a4d0[];

__forceinline hkMemoryAllocator* GetHeapAllocator() {
    return reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
}

struct Element;
void FUN_1414b01c0(Element* element);

struct Element {
    __forceinline ~Element() {
        FUN_1414b01c0(this);
    }

    uint8_t unk00[0x10];
};

struct ElementArray {
    void FUN_141637c70();

    Element* data;
    int32_t size;
    int32_t capacityAndFlags;
};

// Destroys every element and frees the storage.
void ElementArray::FUN_141637c70() {
    Element* items = data;
    for (int32_t i = size - 1; i >= 0; --i) {
        items[i].~Element();
    }
    size = 0;
    if (capacityAndFlags >= 0) {
        GetHeapAllocator()->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(Element)));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141637c70

// @f4 0x141637cf0
namespace f4m_141637cf0 {
// An object whose reference count lives in the low half of the word at +8.
struct RefCountedObject_1414d61b0_141637cf0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct Allocator_1414d61b0_141637cf0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Deallocate(void* block, uint32_t size);
};

extern Allocator_1414d61b0_141637cf0 DAT_14382a4d0;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray_1414d61b0_141637cf0 {
    RefCountedObject_1414d61b0_141637cf0** data;
    int32_t size;
    int32_t capacity;
};

void FUN_141637cf0(PointerArray_1414d61b0_141637cf0* array)
{
    RefCountedObject_1414d61b0_141637cf0** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        RefCountedObject_1414d61b0_141637cf0*& slot = items[i];
        RefCountedObject_1414d61b0_141637cf0* object = slot;
        if (object && object->unk0A != 0) {
            long* word = (long*)&object->refCount;
            long oldValue;
            long newValue;
            do {
                oldValue = *word;
                newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
            } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                object->DeleteThis();
            }
        }
        slot = 0;
    }
    array->size = 0;
    if (array->capacity >= 0) {
        Allocator_1414d61b0_141637cf0* allocator = &DAT_14382a4d0;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace f4m_141637cf0

// @f4 0x141637dc0
namespace f4m_141637dc0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141637dc0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141637dc0

// @f4 0x141637e20
namespace f4m_141637e20 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

void FUN_1414b01c0(void* element) throw();

struct hkArray_141637e20
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void FUN_141637e20();

    void** m_data;                  // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0c
};

void hkArray_141637e20::FUN_141637e20()
{
    void** data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        FUN_1414b01c0(&data[i]);
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(void*));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141637e20

// @f4 0x141637ea0
namespace f4m_141637ea0 {
// src: PC_PDB_2019 0x141637ea0
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkaBone
{
public:
	hkStringPtr m_name;
	unsigned int m_lockTranslation;
	unsigned int m_pad;
};

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
	~hkArray();
};

template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = this->m_data;
	for (int i = this->m_size - 1; i >= 0; --i)
		pData[i].~T();
	this->m_size = 0;
	if (this->m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(this->m_data, (this->m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	this->m_data = 0;
	this->m_capacityAndFlags = 0x80000000;
}

template class hkArray<hkaBone, hkContainerHeapAllocator>;
}   // namespace f4m_141637ea0
