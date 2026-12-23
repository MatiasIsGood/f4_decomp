// src/f4staging/f4blk_140250000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xutility>
#include "MemoryManager.h"
#include <vector>
#include "BSSpinLock.h"
#include <stdexcept>
#include <string.h>

// @f4 0x14025d030
namespace f4m_14025d030 {
extern unsigned char DAT_142c66ef8[];

uint64_t FUN_14025d030(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!((0x7fffffffffffffeULL - value1) >= arg2)) {
        std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c66ef8)));
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value1 + arg2;
    return value1 + arg2;
}
}   // namespace f4m_14025d030

// @f4 0x14025d170
namespace f4m_14025d170 {
struct Node_14025d170 {
    Node_14025d170* left;
    Node_14025d170* parent;
    Node_14025d170* right;
    uint8_t unk18;
    uint8_t color;
};

struct Tree_14025d170 {
    Node_14025d170* root;
};

extern "C" void FUN_14025d170(Tree_14025d170* self, Node_14025d170* node)
{
    Node_14025d170* successor = node->right;
    node->right = successor->left;
    Node_14025d170* child = successor->left;
    if (child->color == 0) {
        child->parent = node;
    }
    successor->parent = node->parent;
    Node_14025d170* root = self->root;
    if (node == root->parent) {
        root->parent = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    Node_14025d170* parent = node->parent;
    if (node == parent->left) {
        parent->left = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    parent->right = successor;
    successor->left = node;
    node->parent = successor;
}
}   // namespace f4m_14025d170

// @f4 0x14025d1d0
namespace f4m_14025d1d0 {
struct Node_14025d170 {
    Node_14025d170* left;
    Node_14025d170* parent;
    Node_14025d170* right;
    uint8_t unk18;
    uint8_t color;
};

struct Tree_14025d170 {
    Node_14025d170* root;
};

extern "C" void FUN_14025d1d0(Tree_14025d170* self, Node_14025d170* node)
{
    Node_14025d170* successor = node->right;
    node->right = successor->left;
    Node_14025d170* child = successor->left;
    if (child->color == 0) {
        child->parent = node;
    }
    successor->parent = node->parent;
    Node_14025d170* root = self->root;
    if (node == root->parent) {
        root->parent = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    Node_14025d170* parent = node->parent;
    if (node == parent->left) {
        parent->left = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    parent->right = successor;
    successor->left = node;
    node->parent = successor;
}
}   // namespace f4m_14025d1d0

// @f4 0x14025d230
namespace f4m_14025d230 {
unsigned __int64* FUN_14025d230(const void* context, unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_14025d230

// @f4 0x14025d240
namespace f4m_14025d240 {
struct Node
{
    uint8_t unknown000[0x10];
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

Node* FUN_14025d240(Node* object)
{
    Node* result = object;
    Node* node = object->unknown010;
    if (node->unknown019 == 0)
    {
        do
        {
            result = node;
            node = node->unknown010;
        } while (node->unknown019 == 0);
    }
    return result;
}
}   // namespace f4m_14025d240

// @f4 0x14025d270
namespace f4m_14025d270 {
struct Node
{
    uint8_t unknown000[0x10];
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

Node* FUN_14025d270(Node* object)
{
    Node* result = object;
    Node* node = object->unknown010;
    if (node->unknown019 == 0)
    {
        do
        {
            result = node;
            node = node->unknown010;
        } while (node->unknown019 == 0);
    }
    return result;
}
}   // namespace f4m_14025d270

// @f4 0x14025d2a0
namespace f4m_14025d2a0 {
struct Node
{
    Node* unknown000;
    uint8_t unknown008[0x11];
    uint8_t unknown019;
};

Node* FUN_14025d2a0(Node* object)
{
    while (object->unknown000->unknown019 == 0)
        object = object->unknown000;
    return object;
}
}   // namespace f4m_14025d2a0

// @f4 0x14025d2c0
namespace f4m_14025d2c0 {
// A node of the engine's ordered tree container. The head node is embedded in the
// owning container and doubles as the "end" marker: its isNil byte is set.
struct TreeNode {
    TreeNode* left;    // 0x00
    TreeNode* parent;  // 0x08
    TreeNode* right;   // 0x10
    uint8_t unused;    // 0x18
    bool isNil;        // 0x19
};

struct TreeContainer {
    TreeNode* root;  // 0x00
};

// Returns the leftmost (smallest) element of the tree, or the head node when the
// tree is empty.  src: reasoned name (leftmost lookup of an ordered tree)
TreeNode* FUN_14025d2c0(TreeContainer* self) {
    TreeNode* result = (TreeNode*)self;
    TreeNode* node = self->root;
    if (!node->isNil) {
        do {
            result = node;
            node = node->left;
        } while (!node->isNil);
    }
    return result;
}
}   // namespace f4m_14025d2c0

// @f4 0x14025d2e0
namespace f4m_14025d2e0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14025d2e0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14025d2e0(Owner_14025d2e0* p) { return p->value; }
}   // namespace f4m_14025d2e0

// @f4 0x14025d2f0
namespace f4m_14025d2f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14025d2f0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14025d2f0(Owner_14025d2f0* p) { return p->value; }
}   // namespace f4m_14025d2f0

// @f4 0x14025d300
namespace f4m_14025d300 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14025d300 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14025d300(Owner_14025d300* p) { return p->value; }
}   // namespace f4m_14025d300

// @f4 0x14025d310
namespace f4m_14025d310 {
char* FUN_14025d310(char* block)
{
    return block + 16;
}
}   // namespace f4m_14025d310

// @f4 0x14025d320
namespace f4m_14025d320 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_14025d320(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_14025d320

// @f4 0x14025d330
namespace f4m_14025d330 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_14025d330(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_14025d330

// @f4 0x14025d340
namespace f4m_14025d340 {
// Returns the object itself.
void* FUN_14025d340(void* self) { return self; }
}   // namespace f4m_14025d340

// @f4 0x14025d350
namespace f4m_14025d350 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14025d350(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14025d350

// @f4 0x14025d360
namespace f4m_14025d360 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14025d360(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14025d360

// @f4 0x14025d370
namespace f4m_14025d370 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14025d370(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14025d370

// @f4 0x14025d380
namespace f4m_14025d380 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_14025d380(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14025d380

// @f4 0x14025d390
namespace f4m_14025d390 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_14025d390(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14025d390

// @f4 0x14025d3a0
namespace f4m_14025d3a0 {
struct Target_14025d3a0
{
    uint8_t unk00[0x10];
    uint8_t member; // 0x10
};

struct Object_14025d3a0
{
    uint8_t* FUN_14025d3a0() const;

    Target_14025d3a0* target; // 0x00
};

// The address of the target's member at 0x10.
uint8_t* Object_14025d3a0::FUN_14025d3a0() const
{
    return &target->member;
}
}   // namespace f4m_14025d3a0

// @f4 0x14025d3b0
namespace f4m_14025d3b0 {
struct Target_14025d3b0
{
    uint8_t unk00[0x10];
    uint8_t member; // 0x10
};

struct Object_14025d3b0
{
    uint8_t* FUN_14025d3b0() const;

    Target_14025d3b0* target; // 0x00
};

// The address of the target's member at 0x10.
uint8_t* Object_14025d3b0::FUN_14025d3b0() const
{
    return &target->member;
}
}   // namespace f4m_14025d3b0

// @f4 0x14025d3c0
namespace f4m_14025d3c0 {
struct Target_14025d3c0
{
    uint8_t unk00[0x8];
    uint8_t member; // 0x08
};

struct Object_14025d3c0
{
    uint8_t* FUN_14025d3c0() const;

    Target_14025d3c0* target; // 0x00
};

// The address of the target's member at 0x8.
uint8_t* Object_14025d3c0::FUN_14025d3c0() const
{
    return &target->member;
}
}   // namespace f4m_14025d3c0

// @f4 0x14025d3d0
namespace f4m_14025d3d0 {
struct Target_14025d3d0
{
    uint8_t unk00[0x8];
    uint8_t member; // 0x08
};

struct Object_14025d3d0
{
    uint8_t* FUN_14025d3d0() const;

    Target_14025d3d0* target; // 0x00
};

// The address of the target's member at 0x8.
uint8_t* Object_14025d3d0::FUN_14025d3d0() const
{
    return &target->member;
}
}   // namespace f4m_14025d3d0

// @f4 0x14025d3e0
namespace f4m_14025d3e0 {
struct Node
{
    Node* unknown000;
    Node* unknown008;
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

struct List
{
    Node* unknown000;
};

void FUN_14025d3e0(List* list, Node* entry)
{
    Node* node = entry->unknown000;
    entry->unknown000 = node->unknown010;
    if (node->unknown010->unknown019 == 0)
        node->unknown010->unknown008 = entry;
    node->unknown008 = entry->unknown008;
    Node* head = list->unknown000;
    if (entry == head->unknown008)
    {
        head->unknown008 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    if (entry == entry->unknown008->unknown010)
    {
        entry->unknown008->unknown010 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    entry->unknown008->unknown000 = node;
    node->unknown010 = entry;
    entry->unknown008 = node;
}
}   // namespace f4m_14025d3e0

// @f4 0x14025d440
namespace f4m_14025d440 {
struct Node
{
    Node* unknown000;
    Node* unknown008;
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

struct List
{
    Node* unknown000;
};

void FUN_14025d440(List* list, Node* entry)
{
    Node* node = entry->unknown000;
    entry->unknown000 = node->unknown010;
    if (node->unknown010->unknown019 == 0)
        node->unknown010->unknown008 = entry;
    node->unknown008 = entry->unknown008;
    Node* head = list->unknown000;
    if (entry == head->unknown008)
    {
        head->unknown008 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    if (entry == entry->unknown008->unknown010)
    {
        entry->unknown008->unknown010 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    entry->unknown008->unknown000 = node;
    node->unknown010 = entry;
    entry->unknown008 = node;
}
}   // namespace f4m_14025d440

// @f4 0x14025d4a0
namespace f4m_14025d4a0 {
void* FUN_14025d4a0(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_14025d4a0

// @f4 0x14025d4b0
namespace f4m_14025d4b0 {
typedef unsigned short Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, unsigned);
};
struct Array
{
    Element* data;
    int count;
    unsigned capacity;
    void FUN_14025d4b0(Allocator* allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_14025d4b0(Allocator* allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator->ReturnMemory(data, (capacity & 0x3fffffff) * 2);
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_14025d4b0

// @f4 0x14025d510
namespace f4m_14025d510 {
extern "C" void FUN_1414d7140(void* self, void* param_rdx, void* param_r8, uint32_t param_r9, uint32_t param_stack);

struct FUN_14025d510_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" FUN_14025d510_Struct* FUN_14025d510(FUN_14025d510_Struct* self, FUN_14025d510_Struct* out, void* param_r8, uint32_t param_r9)
{
    uint32_t capacity = self->unk0c & 0x3fffffff;
    if ((int32_t)capacity < (int32_t)param_r9)
    {
        uint32_t doubled = capacity + capacity;
        if ((int32_t)param_r9 < (int32_t)doubled)
        {
            param_r9 = doubled;
        }
        FUN_1414d7140(out, param_r8, self, param_r9, 2);
        return out;
    }
    *(uint32_t*)out = 0;
    return out;
}
}   // namespace f4m_14025d510

// @f4 0x14025d560
namespace f4m_14025d560 {
// FUN_14025d560: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14025d560 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14025d560(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_14025d560 {
    Item_14025d560* FUN_14025d560(size_t a_count);
};

Item_14025d560* Allocator_14025d560::FUN_14025d560(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14025d560) < a_count ||
               (block = HeapAllocate_14025d560(a_count * sizeof(Item_14025d560))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14025d560*>(block);
}
}   // namespace f4m_14025d560

// @f4 0x14025d5d0
namespace f4m_14025d5d0 {
// src: reasoned name; allocates a run of 48-byte blocks from the engine global pool.

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern "C" {
    void FUN_141b0f450(void* allocator, BSSpinLock* state);
    void* FUN_141b0efd0(void* allocator, size_t bytes, unsigned int a3, unsigned int a4);
    extern BSSpinLock DAT_1438cce00;
    extern char DAT_1438cc980;
}

void* FUN_14025d5d0(void* owner, size_t count) {
    (void)owner;
    void* block = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / 48) {
            if (DAT_1438cce00.owningThread != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            block = FUN_141b0efd0(&DAT_1438cc980, count * 48, 0, 0);
        }
        if (block == nullptr) {
            std::_Xbad_alloc();
        }
    }
    return block;
}
}   // namespace f4m_14025d5d0

// @f4 0x14025d640
namespace f4m_14025d640 {
struct MemoryManager;
struct RecordAllocator;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

const size_t recordSize = 56;

inline void* AllocateRecords(size_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, count * recordSize, 0, false);
}

void* FUN_14025d640(RecordAllocator* allocator, size_t count)
{
    void* records = 0;
    if (count)
    {
        if (count > static_cast<size_t>(-1) / recordSize || !(records = AllocateRecords(count)))
            std::_Xbad_alloc();
    }
    return records;
}
}   // namespace f4m_14025d640

// @f4 0x14025d6b0
namespace f4m_14025d6b0 {
// FUN_14025d6b0: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14025d6b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14025d6b0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_14025d6b0 {
    Item_14025d6b0* FUN_14025d6b0(size_t a_count);
};

Item_14025d6b0* Allocator_14025d6b0::FUN_14025d6b0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14025d6b0) < a_count ||
               (block = HeapAllocate_14025d6b0(a_count * sizeof(Item_14025d6b0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14025d6b0*>(block);
}
}   // namespace f4m_14025d6b0

// @f4 0x14025d720
namespace f4m_14025d720 {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

void* FUN_141b0efd0(void* pool, size_t size, size_t alignment, int flags);
void FUN_141b0f450(void* pool, void* flag);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Allocates storage for the given number of 48-byte elements; throws std::bad_alloc when too large or out of memory.
void* FUN_14025d720(void* unused, size_t count)
{
    void* result = 0;
    if (count) {
        if (count <= 0x555555555555555) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            result = FUN_141b0efd0(&DAT_1438cc980, count * 48, 0, 0);
        }
        if (!result) {
            std::_Xbad_alloc();
        }
    }
    return result;
}
}   // namespace f4m_14025d720

// @f4 0x14025d790
namespace f4m_14025d790 {
// FUN_14025d790: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14025d790 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14025d790(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_14025d790 {
    Item_14025d790* FUN_14025d790(size_t a_count);
};

Item_14025d790* Allocator_14025d790::FUN_14025d790(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14025d790) < a_count ||
               (block = HeapAllocate_14025d790(a_count * sizeof(Item_14025d790))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14025d790*>(block);
}
}   // namespace f4m_14025d790

// @f4 0x14025d870
namespace f4m_14025d870 {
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

void FUN_14025d870(hkArrayBase* array)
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
}   // namespace f4m_14025d870

// @f4 0x14025d8d0
namespace f4m_14025d8d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14025d8d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025d8d0

// @f4 0x14025d910
namespace f4m_14025d910 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14025d910(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025d910

// @f4 0x14025d950
namespace f4m_14025d950 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14025d950(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025d950

// @f4 0x14025d990
namespace f4m_14025d990 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14025d990(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025d990

// @f4 0x14025d9d0
namespace f4m_14025d9d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14025d9d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025d9d0

// @f4 0x14025da10
namespace f4m_14025da10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14025da10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025da10

// @f4 0x14025dad0
namespace f4m_14025dad0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListIterator
{
    ListNode* node;

    ListIterator(ListNode* where) : node(where) {}
    ListIterator& operator++()
    {
        node = node->next;
        return *this;
    }
    ListIterator operator++(int)
    {
        ListIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct NodeList
{
    ListNode* head;
    size_t size;

    ListIterator FUN_14025dad0(ListIterator where);
};

// Unlinks and frees the node at where, returning the node after it.
ListIterator NodeList::FUN_14025dad0(ListIterator where)
{
    ListNode* node = (where++).node;
    if (node != head)
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(node, false);
        --size;
    }
    return where;
}
}   // namespace f4m_14025dad0

// @f4 0x14025db80
namespace f4m_14025db80 {
struct Element_14025db80
{
    char pad00[0x60];
    uint8_t flag;               // 0x60
    char pad61[0x80 - 0x61];
};

struct Int16Array_14025db80
{
    int16_t* data;              // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c
};

struct Owner_14025db80
{
    char pad00[0x60];
    Element_14025db80* elements;    // 0x60
    int count;                      // 0x68

    void FUN_14025db80(Int16Array_14025db80* out);
};

extern char DAT_14382a4d0;
void FUN_1414d7140(void* result, void* info, Int16Array_14025db80* self, int newCapacity, int mode);

void Owner_14025db80::FUN_14025db80(Int16Array_14025db80* out)
{
    int n = count;
    int capacity = out->capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int grown = capacity * 2;
        int wanted = n;
        if (n < grown)
            wanted = grown;
        char result[8];
        FUN_1414d7140(result, &DAT_14382a4d0, out, wanted, 2);
    }
    for (int i = 0; i < n; ++i)
    {
        if (elements[(int16_t)i].flag == 0)
            out->data[out->size++] = (int16_t)i;
    }
}
}   // namespace f4m_14025db80

// @f4 0x14025ddb0
namespace f4m_14025ddb0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14025ddb0 {
    Node_14025ddb0* next;
    Node_14025ddb0* prev;
};

struct List_14025ddb0 {
    Node_14025ddb0* head;
    uint64_t count;
};

extern "C" void FUN_14025ddb0(List_14025ddb0* self)
{
    Node_14025ddb0* sentinel = self->head;
    Node_14025ddb0* node = sentinel->prev;
    if (node != sentinel) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
        --self->count;
    }
}
}   // namespace f4m_14025ddb0

// @f4 0x14025de40
namespace f4m_14025de40 {
// A list element: two pointer-sized values copied as a unit into each new node.
struct ListValue {
    void* first;
    void* second;
};

// One node of a doubly linked list. The links come first; the element follows at offset 0x10.
struct ListNode {
    ListNode* next;
    ListNode* prev;
    ListValue value;
};

// The list object: head sentinel and element count.
struct ListHead {
    ListNode* head;
    uint64_t size;
};

// Allocates and links a bare node; the element itself is filled in by the caller.
ListNode* FUN_14025cd00(void* owner, ListNode* next, ListNode* prev);

// src: reasoned name - the body is an inlined push_back of a std::list whose nodes hold a two-word element.
void ListPushBack(ListHead* self, const ListValue* value)
{
    ListNode* head = self->head;
    ListNode* prev = head->prev;
    ListNode* node = FUN_14025cd00(self, head, prev);

    ListValue* slot = &node->value;
    if (slot) {
        slot->first = value->first;
        slot->second = value->second;
    }

    const uint64_t maxSize = 0x07FFFFFFFFFFFFFFULL;
    uint64_t count = self->size;
    if (maxSize - count - 1 < 1)
        std::_Xlength_error("list<T> too long");
    self->size = count + 1;

    head->prev = node;
    node->prev->next = node;
}
}   // namespace f4m_14025de40

// @f4 0x14025ded0
namespace f4m_14025ded0 {
struct Container_14025ded0 {
    char pad00[0xc];
    uint32_t capacityAndFlags;   // 0x0c
};

extern char DAT_14382a4d0;
void FUN_1414d7140(uint32_t* result, void* info, Container_14025ded0* self, int newCapacity, int mode);

uint32_t* FUN_14025ded0(Container_14025ded0* self, uint32_t* result, int wanted)
{
    int capacity = self->capacityAndFlags & 0x3fffffff;
    if (capacity < wanted)
    {
        int grown = capacity * 2;
        if (wanted < grown)
            wanted = grown;
        FUN_1414d7140(result, &DAT_14382a4d0, self, wanted, 2);
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace f4m_14025ded0

// @f4 0x14025dfc0
namespace f4m_14025dfc0 {
int FUN_14025dfc0(const char* name)
{
    if (strcmp(name, "DT_STONE") == 0)
        return 11;
    if (strcmp(name, "DT_STONE_BRICK") == 0)
        return 12;
    if (strcmp(name, "DT_STONE_CONCRETE") == 0)
        return 13;
    if (strcmp(name, "DT_DIRT") == 0)
        return 3;
    if (strcmp(name, "DT_EGG") == 0)
        return 4;
    if (strcmp(name, "DT_GLASS") == 0)
        return 5;
    if (strcmp(name, "DT_GLASS_CERAMIC") == 0)
        return 6;
    if (strcmp(name, "DT_PLASTIC") == 0)
        return 10;
    if (strcmp(name, "DT_WOOD") == 0)
        return 15;
    if (strcmp(name, "DT_METAL") == 0)
        return 8;
    if (strcmp(name, "DT_BONE") == 0)
        return 0;
    if (strcmp(name, "DT_TIRE") == 0)
        return 14;
    if (strcmp(name, "DT_PAPER") == 0)
        return 9;
    if (strcmp(name, "DT_CLOTH") == 0)
        return 1;
    if (strcmp(name, "DT_DEATHCLAW") == 0)
        return 17;
    if (strcmp(name, "DT_GOO") == 0)
        return 7;
    if (strcmp(name, "DT_CREATURE") == 0)
        return 2;
    if (strcmp(name, "DT_EXTRA_A") == 0)
        return 18;
    if (strcmp(name, "DT_EXTRA_B") == 0)
        return 19;
    if (strcmp(name, "DT_EXTRA_C") == 0)
        return 20;
    if (strcmp(name, "DT_EXTRA_D") == 0)
        return 21;
    if (strcmp(name, "DT_EXTRA_E") == 0)
        return 22;
    if (strcmp(name, "DT_EXTRA_F") == 0)
        return 23;
    if (strcmp(name, "DT_EXPLOSION") == 0)
        return 16;
    return 25;
}
}   // namespace f4m_14025dfc0
