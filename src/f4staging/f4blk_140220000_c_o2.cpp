// src/f4staging/f4blk_140220000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include <memory>
#include <xutility>

// @f4 0x14022cbb0
namespace f4m_14022cbb0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern "C" {
    extern void FUN_141b0f450(void* allocator, void* state);
    extern void* FUN_141b0efd0(void* allocator, size_t bytes, unsigned int a3, unsigned int a4);
    extern char DAT_1438cc980;
    extern int DAT_1438cce00;
}

// src: reasoned name; allocates a block of 32-byte records from the engine global allocator.
void* AllocateRecordBlock(size_t count)
{
    void* block = nullptr;
    if (count != 0) {
        if (count <= 0x7ffffffffffffffull) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            block = FUN_141b0efd0(&DAT_1438cc980, count * 32, 0, 0);
        }
        if (block == nullptr) {
            std::_Xbad_alloc();
        }
    }
    return block;
}
}   // namespace f4m_14022cbb0

// @f4 0x14022cc20
namespace f4m_14022cc20 {
// FUN_14022cc20: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14022cc20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14022cc20(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_14022cc20* FUN_14022cc20(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14022cc20) < a_count ||
               (block = HeapAllocate_14022cc20(a_count * sizeof(Item_14022cc20))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14022cc20*>(block);
}
}   // namespace f4m_14022cc20

// @f4 0x14022cc90
namespace f4m_14022cc90 {
// FUN_14022cc90: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14022cc90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14022cc90(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_14022cc90* FUN_14022cc90(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14022cc90) < a_count ||
               (block = HeapAllocate_14022cc90(a_count * sizeof(Item_14022cc90))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14022cc90*>(block);
}
}   // namespace f4m_14022cc90

// @f4 0x14022cd00
namespace f4m_14022cd00 {
extern unsigned char DAT_1438cc980[];  // MemoryManager instance  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;         // MemoryManager init fence  // src: PDB 1.10.155

void FUN_141b0f450(void* manager, unsigned* initFence);                                       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* FUN_141b0efd0(void* manager, unsigned __int64 size, unsigned alignment, bool aligned); // MemoryManager::Allocate  // src: PDB 1.10.155

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Stored callable of a std::function over grid adjacency map nodes (24 bytes).
struct GridAdjacencyFunctionImpl {  // std::_Func_impl<...>  // src: PDB 1.10.155
    void* vtable;
    void* callable;
    void* allocator;
};

// std::_Allocate<std::_Func_impl<...>>  // src: PDB 1.10.155
// Allocates room for count stored callables from the game heap; throws bad_alloc on overflow or failure.
static void* GameAllocate(unsigned __int64 size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

GridAdjacencyFunctionImpl* FUN_14022cd00(unsigned __int64 count, GridAdjacencyFunctionImpl*)
{
    void* block = 0;
    if (count != 0) {
        if (count > (unsigned __int64)-1 / sizeof(GridAdjacencyFunctionImpl)
            || (block = GameAllocate(count * sizeof(GridAdjacencyFunctionImpl))) == 0)
            std::_Xbad_alloc();
    }
    return (GridAdjacencyFunctionImpl*)block;
}
}   // namespace f4m_14022cd00

// @f4 0x14022cd70
namespace f4m_14022cd70 {
// FUN_14022cd70: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14022cd70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14022cd70(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_14022cd70* FUN_14022cd70(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14022cd70) < a_count ||
               (block = HeapAllocate_14022cd70(a_count * sizeof(Item_14022cd70))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14022cd70*>(block);
}
}   // namespace f4m_14022cd70

// @f4 0x14022cde0
namespace f4m_14022cde0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ArrayElement
{
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

inline void* AllocateMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Allocates raw storage for count elements; throws bad_alloc when the size overflows or allocation fails.
ArrayElement* FUN_14022cde0(size_t count)
{
    ArrayElement* storage = 0;
    if (count != 0)
    {
        if (count > static_cast<size_t>(-1) / sizeof(ArrayElement)
            || !(storage = static_cast<ArrayElement*>(AllocateMemory(count * sizeof(ArrayElement)))))
        {
            std::_Xbad_alloc();
        }
    }
    return storage;
}
}   // namespace f4m_14022cde0

// @f4 0x14022ce50
namespace f4m_14022ce50 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

const size_t entrySize = 32;

inline void* AllocateEntries(size_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, count * entrySize, 0, false);
}

void* FUN_14022ce50(size_t count)
{
    void* entries = 0;
    if (count)
    {
        if (count > static_cast<size_t>(-1) / entrySize || !(entries = AllocateEntries(count)))
            std::_Xbad_alloc();
    }
    return entries;
}
}   // namespace f4m_14022ce50

// @f4 0x14022cf30
namespace f4m_14022cf30 {
// FUN_14022cf30: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14022cf30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14022cf30(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_14022cf30* FUN_14022cf30(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14022cf30) < a_count ||
               (block = HeapAllocate_14022cf30(a_count * sizeof(Item_14022cf30))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14022cf30*>(block);
}
}   // namespace f4m_14022cf30

// @f4 0x14022cfa0
namespace f4m_14022cfa0 {
// FUN_14022cfa0: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14022cfa0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14022cfa0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_14022cfa0* FUN_14022cfa0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14022cfa0) < a_count ||
               (block = HeapAllocate_14022cfa0(a_count * sizeof(Item_14022cfa0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14022cfa0*>(block);
}
}   // namespace f4m_14022cfa0
