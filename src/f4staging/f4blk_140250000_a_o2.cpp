// src/f4staging/f4blk_140250000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>
#include <new>
#include <utility>

// @f4 0x14025a0f0
namespace f4m_14025a0f0 {
class NiAVObject {
public:
    void* unk00;
};

void FUN_14026ae90(NiAVObject* object);
void FUN_141b10fc0(void* arg);

void FUN_14025a0f0(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        FUN_14026ae90(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    FUN_141b10fc0((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14025a0f0

// @f4 0x14025a120
namespace f4m_14025a120 {
class NiAVObject {
public:
    void* unk00;
};

void FUN_14026ae90(NiAVObject* object);
void FUN_141b10fc0(void* arg);

void FUN_14025a120(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        FUN_14026ae90(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    FUN_141b10fc0((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14025a120

// @f4 0x14025a150
namespace f4m_14025a150 {
struct NVFlex_CollisionObjectInfo;  // NVFlex::CollisionObjectInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>
struct NVFlex_CollisionObjectInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14025a150();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_CollisionObjectInfoArray::FUN_14025a150()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14025a150

// @f4 0x14025a190
namespace f4m_14025a190 {
class NiAVObject {
public:
    void* unk00;
};

void FUN_14026ae90(NiAVObject* object);
void FUN_141b10fc0(void* arg);

void FUN_14025a190(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        FUN_14026ae90(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    FUN_141b10fc0((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14025a190

// @f4 0x14025a1c0
namespace f4m_14025a1c0 {
class NiAVObject {
public:
    void* unk00;
};

void FUN_14026ae90(NiAVObject* object);
void FUN_141b10fc0(void* arg);

void FUN_14025a1c0(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        FUN_14026ae90(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    FUN_141b10fc0((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14025a1c0

// @f4 0x14025a1f0
namespace f4m_14025a1f0 {
class NiAVObject {
public:
    void* unk00;
};

void FUN_14026ae90(NiAVObject* object);
void FUN_141b10fc0(void* arg);

void FUN_14025a1f0(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        FUN_14026ae90(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    FUN_141b10fc0((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14025a1f0

// @f4 0x14025a220
namespace f4m_14025a220 {
class NiAVObject {
public:
    void* unk00;
};

void FUN_14026ae90(NiAVObject* object);
void FUN_141b10fc0(void* arg);

void FUN_14025a220(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        FUN_14026ae90(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    FUN_141b10fc0((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14025a220

// @f4 0x14025a320
namespace f4m_14025a320 {
extern "C" {
void FUN_14025bc80(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_14025a320(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                FUN_14025bc80(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_14025a320

// @f4 0x14025a3e0
namespace f4m_14025a3e0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14025bc90(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14025a3e0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14025bc90(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14025a3e0

// @f4 0x14025a4a0
namespace f4m_14025a4a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_14025bca0(void* key, void* val);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_14025a4a0(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                FUN_14025bca0(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_14025a4a0

// @f4 0x14025a770
namespace f4m_14025a770 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void FUN_14025a770(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &DAT_14382a4d0;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14025a770

// @f4 0x14025a7e0
namespace f4m_14025a7e0 {
// FUN_14025a7e0: releases a temporary buffer allocated from the Havok
// per-thread stack allocator, then releases the heap block of a two-byte
// element array.  src: reasoned name (Havok allocator idioms).

extern unsigned long DAT_145b02960;  // hkThreadMemory thread-local index

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkThreadMemory;

void FUN_141507190(hkThreadMemory* memory, void* p, int numBytes);

struct hkThreadMemory
{
    void* m_allocator;    // 0x00
    void* m_allocator2;   // 0x08
    int m_stackSize;      // 0x10
    char* m_stack;        // 0x18
    void* m_unknown;      // 0x20
    char* m_stackBase;    // 0x28

    void deallocate(void* p, int numBytes)
    {
        int aligned = (numBytes + 0xf) & ~0xf;
        if (numBytes <= m_stackSize
            && (char*)p + aligned == m_stack
            && m_stackBase != p)
        {
            m_stack = (char*)p;
        }
        else
        {
            FUN_141507190(this, p, aligned);
        }
    }
};

struct hkMemoryAllocator
{
    virtual void blockAlloc();             // 0x00
    virtual void blockFree();              // 0x08
    virtual void bufAlloc();               // 0x10
    virtual void bufFree();                // 0x18
    virtual void freeBlock(void* p, int numBytes);  // 0x20
};

extern hkMemoryAllocator DAT_14382a4d0;  // hkContainerHeapAllocator::Allocator

struct hkArrayBase
{
    uint16_t* m_data;            // 0x00
    int m_size;                  // 0x08
    int m_capacityAndFlags;      // 0x0c

    void deallocate()
    {
        hkMemoryAllocator* allocator = &DAT_14382a4d0;
        if (!(m_capacityAndFlags & 0x80000000))
        {
            allocator->freeBlock(m_data, (m_capacityAndFlags & 0x3fffffff) * 2);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    void clearAndDeallocate()
    {
        m_size = 0;
        deallocate();
    }
};

struct hkTempArray
{
    hkArrayBase m_array;      // 0x00
    void* m_temp;             // 0x10
    int m_tempCount;          // 0x18
};

void FUN_14025a7e0(hkTempArray* self)
{
    void* temp = self->m_temp;

    if (temp == self->m_array.m_data)
    {
        self->m_array.m_size = 0;
    }

    int count = self->m_tempCount;
    int numBytes = (count * 2 + 0x7f) & ~0x7f;
    hkThreadMemory* memory = (hkThreadMemory*)TlsGetValue(DAT_145b02960);
    memory->deallocate(temp, numBytes);

    self->m_array.clearAndDeallocate();
}
}   // namespace f4m_14025a7e0

// @f4 0x14025aa20
namespace f4m_14025aa20 {
typedef std::pair<const uint64_t, void*> MapEntry;

struct MapNode
{
    MapNode* left;
    MapNode* parent;
    MapNode* right;
    uint8_t color;
    bool sentinel;
    MapEntry entry;
};

struct MapIterator
{
    MapNode* node;

    explicit MapIterator(MapNode* current) : node(current) {}

    const uint64_t& Key() const { return node->entry.first; }
    void*& Value() const { return node->entry.second; }
};

struct OrderedMap
{
    MapNode* header;
    size_t size;

    MapIterator LowerBound(const uint64_t& key) const;
};

MapNode* FUN_14025cd80(OrderedMap* map);
void FUN_140258e20(OrderedMap* map, MapNode** inserted, MapIterator hint, const MapEntry& entry, MapNode* node);

inline MapIterator OrderedMap::LowerBound(const uint64_t& key) const
{
    MapNode* candidate = header;
    for (MapNode* current = header->parent; !current->sentinel; )
    {
        if (current->entry.first < key)
        {
            current = current->right;
        }
        else
        {
            candidate = current;
            current = current->left;
        }
    }
    return MapIterator(candidate);
}

void*& FUN_14025aa20(OrderedMap* map, const uint64_t& key)
{
    MapIterator hint = map->LowerBound(key);
    if (hint.node != map->header && !(key < hint.Key()))
    {
        return hint.Value();
    }

    uint64_t newKey = key;
    MapNode* node = FUN_14025cd80(map);
    node->color = 0;
    node->sentinel = false;
    new (&node->entry) MapEntry(newKey, static_cast<void*>(0));

    MapNode* inserted;
    FUN_140258e20(map, &inserted, hint, node->entry, node);
    return inserted->entry.second;
}
}   // namespace f4m_14025aa20

// @f4 0x14025ae20
namespace f4m_14025ae20 {
void FUN_14025aea0(void* apThis);

void* FUN_14025ae20(void* apThis)
{
	FUN_14025aea0(apThis);
	return apThis;
}
}   // namespace f4m_14025ae20

// @f4 0x14025ae40
namespace f4m_14025ae40 {
void FUN_14025af20(void* apThis);

void* FUN_14025ae40(void* apThis)
{
	FUN_14025af20(apThis);
	return apThis;
}
}   // namespace f4m_14025ae40

// @f4 0x14025ae60
namespace f4m_14025ae60 {
void FUN_14025aea0(void* apThis);

void* FUN_14025ae60(void* apThis)
{
	FUN_14025aea0(apThis);
	return apThis;
}
}   // namespace f4m_14025ae60

// @f4 0x14025ae80
namespace f4m_14025ae80 {
void FUN_14025af20(void* apThis);

void* FUN_14025ae80(void* apThis)
{
	FUN_14025af20(apThis);
	return apThis;
}
}   // namespace f4m_14025ae80

// @f4 0x14025af20
namespace f4m_14025af20 {
// A red-black tree node of a std::map (VS2012 layout).
struct TreeNode_14025af20 {
    TreeNode_14025af20* left;
    TreeNode_14025af20* parent;
    TreeNode_14025af20* right;
    char color;
    char isNil;
};

struct TreeIterator_14025af20 {
    TreeNode_14025af20* ptr;

    TreeIterator_14025af20& operator--();
};

// src: reasoned name (std::_Tree iterator operator--: steps to the in-order predecessor)
TreeIterator_14025af20& TreeIterator_14025af20::operator--()
{
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        TreeNode_14025af20* node = ptr->left;
        while (!node->right->isNil)
            node = node->right;
        ptr = node;
    } else {
        TreeNode_14025af20* node;
        while (!(node = ptr->parent)->isNil && ptr == node->left)
            ptr = node;
        if (!ptr->isNil)
            ptr = node;
    }
    return *this;
}
}   // namespace f4m_14025af20

// @f4 0x14025afa0
namespace f4m_14025afa0 {
// Comparator: true when the first 64-bit key is below the second (unsigned). The first argument is not read.
bool FUN_14025afa0(void* a_unused, const unsigned __int64& a_left, const unsigned __int64& a_right)
{
	return a_left < a_right;
}
}   // namespace f4m_14025afa0

// @f4 0x14025afb0
namespace f4m_14025afb0 {
// Always true (a trivial override).
bool FUN_14025afb0()
{
    return true;
}
}   // namespace f4m_14025afb0

// @f4 0x14025afc0
namespace f4m_14025afc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* FUN_14025afc0(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_14025afc0
