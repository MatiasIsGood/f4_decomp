// src/f4staging/f4blk_140dd0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140ddb040
namespace f4m_140ddb040 {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBhkCharacterMoveFinishEventPtrArray& array, BSTEventSinkBhkCharacterMoveFinishEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBhkCharacterMoveFinishEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddb040

// @f4 0x140ddb0a0
namespace f4m_140ddb0a0 {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTEventSink<bhkCharacterStateChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkBhkCharacterStateChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkBhkCharacterStateChangeEvent* a, const BSTEventSinkBhkCharacterStateChangeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBhkCharacterStateChangeEventPtrArray& array, BSTEventSinkBhkCharacterStateChangeEvent*& key, BSTEventSinkBhkCharacterStateChangeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBhkCharacterStateChangeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddb0a0

// @f4 0x140ddb100
namespace f4m_140ddb100 {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBhkCharacterStateChangeEventPtrArray& array, BSTEventSinkBhkCharacterStateChangeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBhkCharacterStateChangeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddb100

// @f4 0x140ddb160
namespace f4m_140ddb160 {
// Returns whether the owner's pointer array holds the given pointer.

struct PointerArray
{
	uint32_t IndexOf(void* const& a_item) const
	{
		uint32_t found = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && found == 0xFFFFFFFF; ++i) {
			if (static_cast<void**>(allocator.data)[i] == a_item)
				found = i;
		}
		return found;
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

struct PointerArrayOwner
{
	bool FUN_140ddb160(void* const& a_item);

	uint64_t unk00;        // 00
	PointerArray items;    // 08
};

bool PointerArrayOwner::FUN_140ddb160(void* const& a_item)
{
	return items.IndexOf(a_item) != 0xFFFFFFFF;
}
}   // namespace f4m_140ddb160

// @f4 0x140ddb1c0
namespace f4m_140ddb1c0 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_140ddb1c0 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool FUN_140ddb1c0(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_140ddb1c0::FUN_140ddb1c0(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140ddb1c0

// @f4 0x140ddb220
namespace f4m_140ddb220 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_140ddb220 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool FUN_140ddb220(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_140ddb220::FUN_140ddb220(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140ddb220

// @f4 0x140ddb280
namespace f4m_140ddb280 {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESPackage*, TESPackage*>: tells whether two items are the same.
struct TESPackageEqualFunctor {
    bool operator()(const TESPackage* a, const TESPackage* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(TESPackagePtrArray& array, TESPackage*& key, TESPackageEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESPackage**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddb280

// @f4 0x140ddb2e0
namespace f4m_140ddb2e0 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_140ddb2e0 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool FUN_140ddb2e0(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_140ddb2e0::FUN_140ddb2e0(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140ddb2e0

// @f4 0x140ddb340
namespace f4m_140ddb340 {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(TESPackagePtrArray& array, TESPackage*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESPackage**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddb340

// @f4 0x140ddb3a0
namespace f4m_140ddb3a0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140ddb3a0 {
    void* items[32];
    PointerBlock140ddb3a0* next;
};

struct SegmentIterator140ddb3a0 {
    void** current;
    PointerBlock140ddb3a0* block;

    SegmentIterator140ddb3a0(void** position, PointerBlock140ddb3a0* owner) : current(position), block(owner) {}
    SegmentIterator140ddb3a0(const SegmentIterator140ddb3a0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140ddb3a0 {
    void* unk00;
    PointerBlock140ddb3a0* readBlock;
    void* unk10;
    PointerBlock140ddb3a0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140ddb3a0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140ddb3a0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140ddb3a0(Normalize(writeCursor), 0)
                                         : SegmentIterator140ddb3a0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedPointerArray_Contains_140ddb3a0(SegmentedPointerArray140ddb3a0* array, void* const* value)
{
    SegmentIterator140ddb3a0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140ddb3a0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return false;
}
}   // namespace f4m_140ddb3a0

// @f4 0x140ddb480
namespace f4m_140ddb480 {
// Segmented dword array: blocks of 32 dwords, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct DwordBlock140ddb480 {
    uint32_t items[32];
    DwordBlock140ddb480* next;
};

struct SegmentIterator140ddb480 {
    uint32_t* current;
    DwordBlock140ddb480* block;

    SegmentIterator140ddb480(uint32_t* position, DwordBlock140ddb480* owner) : current(position), block(owner) {}
    SegmentIterator140ddb480(const SegmentIterator140ddb480& other) : current(other.current), block(other.block) {}
};

struct SegmentedDwordArray140ddb480 {
    void* unk00;
    DwordBlock140ddb480* readBlock;
    void* unk10;
    DwordBlock140ddb480* lastBlock;
    void* unk20;
    uint32_t* writeCursor;
    uint32_t* readCursor;

    inline uint32_t* Normalize(uint32_t* position) const
    {
        DwordBlock140ddb480* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (uint32_t*)block->next;
        }
        return position;
    }

    inline SegmentIterator140ddb480 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140ddb480(Normalize(writeCursor), 0)
                                         : SegmentIterator140ddb480(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedDwordArray_Contains_140ddb480(SegmentedDwordArray140ddb480* array, const uint32_t* value)
{
    SegmentIterator140ddb480 it = array->Begin();
    uint32_t* end = array->Normalize(array->writeCursor);
    uint32_t* current = it.current;
    DwordBlock140ddb480* block = it.block;
    while (current != end) {
        if (*current == *value)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (uint32_t*)block;
        }
    }
    return false;
}
}   // namespace f4m_140ddb480

// @f4 0x140ddb910
namespace f4m_140ddb910 {
struct MapEntry {
    void* key;       
    void* value;     
    MapEntry* next;  
};

struct HashMapWithCallbacks {
    uint8_t unk0000[0x198];  
    MapEntry* buckets;       
};

struct ExtendedMap {
    uint32_t unk00;     
    uint32_t count;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint8_t unk18[0x180];  
    MapEntry* buckets;     
};

typedef void (*EntryCallback)(MapEntry* entry, void** value);

void FUN_140ddb910(ExtendedMap* map, EntryCallback callback, bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_140ddb910

// @f4 0x140ddb9e0
namespace f4m_140ddb9e0 {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Descriptor
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* DAT_145a66370;
extern Descriptor* DAT_1458cec18;
extern unsigned char DAT_145a66650[];

Singleton* FUN_140ac34e0(void* source, void* descriptor);
void* FUN_140dee680(void* object, void* context);

void* FUN_140ddb9e0(void* context)
{
    Singleton* singleton = DAT_145a66370;
    if (singleton == NULL)
    {
        singleton = FUN_140ac34e0(DAT_145a66650, &DAT_1458cec18->unknown010);
        DAT_145a66370 = singleton;
    }
    return FUN_140dee680(&singleton->unknown010, context);
}
}   // namespace f4m_140ddb9e0
