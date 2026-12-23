// src/f4staging/f4blk_142830000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xutility>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <vector>

// @f4 0x142836060
namespace f4m_142836060 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_142836060(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142836060

// @f4 0x1428360f0
namespace f4m_1428360f0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428360f0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428360f0

// @f4 0x142836110
namespace f4m_142836110 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142836110(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142836110

// @f4 0x1428364b0
namespace f4m_1428364b0 {
// src: PC_PDB_2019 0x1428364b0
// std::function<void (const BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>&)> built
// from a lambda of BSShader/DebrisInstanceGroup.cpp: the VS2012 <functional> constructor allocates the
// _Func_impl<_Callable_obj<lambda>, std::allocator<...>> with the game's operator new, constructs it from the
// lambda and stores it as the function's implementation.

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    static char DAT_1438cc980;            // the singleton's storage (cbuffer)
    static unsigned int DAT_1438cce00;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// std::allocator::allocate with the game's operator new inlined
template <class T>
struct GameAllocator
{
    T* allocate(size_t count)
    {
        void* ptr = 0;
        if (count != 0
            && (((size_t)(-1) / sizeof(T) < count)
                || (ptr = MemoryManager::GetSingleton().Allocate(count * sizeof(T), 0, false)) == 0))
            std::_Xbad_alloc();
        return (T*)ptr;
    }
};

// the _Func_impl vtable
extern const void* const DAT_143097888[];

// the lambda's captures
struct DebrisDataLambda0f372fe2
{
    void* capture00;
    void* capture08;
};

struct DebrisDataLambda0f372fe2FuncImpl
{
    DebrisDataLambda0f372fe2FuncImpl(const DebrisDataLambda0f372fe2& func) : vftable(DAT_143097888), callee(func) {}

    const void* const* vftable;
    DebrisDataLambda0f372fe2 callee;
    char allocator;   // the empty std::allocator
};

// std::function<void (const BSTArray<NVFlex::DebrisData, ...>&)>
struct DebrisDataArrayFunction
{
    DebrisDataArrayFunction(DebrisDataLambda0f372fe2&& func);

    void* space[3];                            // small-object storage
    DebrisDataLambda0f372fe2FuncImpl* impl;    // 18
};

DebrisDataArrayFunction::DebrisDataArrayFunction(DebrisDataLambda0f372fe2&& func)
{
    GameAllocator<DebrisDataLambda0f372fe2FuncImpl> al;
    DebrisDataLambda0f372fe2FuncImpl* ptr = al.allocate(1);
    impl = ::new (ptr) DebrisDataLambda0f372fe2FuncImpl(func);
}
}   // namespace f4m_1428364b0

// @f4 0x1428365c0
namespace f4m_1428365c0 {
class MemoryManager;
int64_t FUN_1428365c0(int64_t a1,uint64_t *a2);
class MemoryManager {
    friend int64_t FUN_1428365c0(int64_t a1,uint64_t *a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1430977c8;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

int64_t FUN_1428365c0(int64_t a1,uint64_t *a2)
{
    uint64_t *v1;

    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v1 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x20, 0, false))));
    if (v1 == (uint64_t *)0x0) {

        std::_Xbad_alloc();
    }
    *v1 = (uint64_t)(&DAT_1430977c8);
    v1[1] = *a2;
    v1[2] = a2[1];
    *(uint64_t **)(a1 + 0x18) = v1;
    return a1;
}
}   // namespace f4m_1428365c0

// @f4 0x142836680
namespace f4m_142836680 {
// Globals and helpers referenced by this function, named by their addresses.
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143097748;   // vftable of the stored std::function implementation

extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* a, unsigned long long b, unsigned long long c, unsigned long long d);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

void* FUN_142836680(void* thisPtr, void* arg2) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* raw = FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, 0);
    if (!raw)
        std::_Xbad_alloc();

    void** obj = (void**)raw;
    obj[0] = (void*)&DAT_143097748;
    obj[1] = ((void**)arg2)[0];
    obj[2] = ((void**)arg2)[1];
    obj[3] = ((void**)arg2)[2];
    ((void**)thisPtr)[3] = raw;
    return thisPtr;
}
}   // namespace f4m_142836680

// @f4 0x1428367a0
namespace f4m_1428367a0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_143097788[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct RenderPassCapture
{
    void* shaderProperty;
    void* renderContext;
    void* renderPasses;
};

struct RenderPassCallable
{
    const void* const* vtable;
    RenderPassCapture capture;
    void* allocatorState;
};

struct RenderPassFunction
{
    uint64_t inlineStorage[3];
    RenderPassCallable* callable;

    RenderPassFunction* FUN_1428367a0(const RenderPassCapture& capture);
};

RenderPassFunction* RenderPassFunction::FUN_1428367a0(const RenderPassCapture& capture)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    RenderPassCallable* implementation = static_cast<RenderPassCallable*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(RenderPassCallable), 0, false));
    if (!implementation)
        std::_Xbad_alloc();

    implementation->vtable = DAT_143097788;
    implementation->capture = capture;
    callable = implementation;
    return this;
}
}   // namespace f4m_1428367a0

// @f4 0x142836900
namespace f4m_142836900 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_142836900(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_142836900

// @f4 0x142836970
namespace f4m_142836970 {
namespace NVFlex {
struct DebrisData {
    unsigned char storage[144];
};
}

template<unsigned Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    public:
        void* data;
        unsigned capacity;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x142836970
void BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const NVFlex::DebrisData&>(
    unsigned aiStartIndex, unsigned aiCount, const NVFlex::DebrisData& aP0)
{
    NVFlex::DebrisData* next = static_cast<NVFlex::DebrisData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NVFlex::DebrisData(aP0);
}
}   // namespace f4m_142836970

// @f4 0x142836a80
namespace f4m_142836a80 {
struct Item;

// BSTArray<Item*> on the game heap.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Item** items() const { return static_cast<Item**>(data); }

    int32_t FUN_142836a80(Item* const& item, uint32_t start) const;
};

// Returns the index of the first occurrence of item at or after start, or -1.
int32_t ItemArray::FUN_142836a80(Item* const& item, uint32_t start) const
{
    int32_t found = -1;
    for (uint32_t i = start; i < size && found == -1; ++i)
    {
        if (items()[i] == item)
            found = i;
    }
    return found;
}
}   // namespace f4m_142836a80

// @f4 0x142836ad0
namespace f4m_142836ad0 {
struct Entry;
struct EntryArray
{
    Entry** entries;
    size_t capacity;
    uint32_t size;
};

int32_t FUN_142836ad0(const EntryArray* array, Entry* const& entry)
{
    int32_t result = -1;
    uint32_t index = 0;
    if (array->size)
    {
        size_t byteOffset = 0;
        do
        {
            if (result != -1)
                break;
            Entry* const* current = reinterpret_cast<Entry* const*>(
                reinterpret_cast<const uint8_t*>(array->entries) + byteOffset);
            if (*current == entry)
                result = index;
            ++index;
            byteOffset += sizeof(*current);
        } while (index < array->size);
    }
    return result;
}
}   // namespace f4m_142836ad0

// @f4 0x142836b20
namespace f4m_142836b20 {
// FUN_142836b20: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142836b20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142836b20(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142836b20* FUN_142836b20(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142836b20) < a_count ||
               (block = HeapAllocate_142836b20(a_count * sizeof(Item_142836b20))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142836b20*>(block);
}
}   // namespace f4m_142836b20

// @f4 0x142836b90
namespace f4m_142836b90 {
// FUN_142836b90: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142836b90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142836b90(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142836b90* FUN_142836b90(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142836b90) < a_count ||
               (block = HeapAllocate_142836b90(a_count * sizeof(Item_142836b90))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142836b90*>(block);
}
}   // namespace f4m_142836b90

// @f4 0x142836c00
namespace f4m_142836c00 {
// FUN_142836c00: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142836c00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142836c00(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142836c00* FUN_142836c00(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142836c00) < a_count ||
               (block = HeapAllocate_142836c00(a_count * sizeof(Item_142836c00))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142836c00*>(block);
}
}   // namespace f4m_142836c00

// @f4 0x142836c70
namespace f4m_142836c70 {
// FUN_142836c70: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142836c70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142836c70(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142836c70* FUN_142836c70(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142836c70) < a_count ||
               (block = HeapAllocate_142836c70(a_count * sizeof(Item_142836c70))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142836c70*>(block);
}
}   // namespace f4m_142836c70

// @f4 0x142836ce0
namespace f4m_142836ce0 {
// FUN_142836ce0: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142836ce0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142836ce0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142836ce0* FUN_142836ce0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142836ce0) < a_count ||
               (block = HeapAllocate_142836ce0(a_count * sizeof(Item_142836ce0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142836ce0*>(block);
}
}   // namespace f4m_142836ce0

// @f4 0x142836d50
namespace f4m_142836d50 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ArrayStorage
{
    void* first;
    void* end;
    void* limit;
};

inline ArrayStorage* AllocateStorage(size_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<ArrayStorage*>(FUN_141b0efd0(&DAT_1438cc980, count * sizeof(ArrayStorage), 0, false));
}

ArrayStorage* FUN_142836d50(size_t count)
{
    ArrayStorage* storage = 0;
    if (count != 0)
    {
        if (count > size_t(-1) / sizeof(ArrayStorage) || !(storage = AllocateStorage(count)))
            std::_Xbad_alloc();
    }
    return storage;
}
}   // namespace f4m_142836d50

// @f4 0x142836dc0
namespace f4m_142836dc0 {
// FUN_142836dc0: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142836dc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142836dc0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142836dc0* FUN_142836dc0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142836dc0) < a_count ||
               (block = HeapAllocate_142836dc0(a_count * sizeof(Item_142836dc0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142836dc0*>(block);
}
}   // namespace f4m_142836dc0

// @f4 0x142836e30
namespace f4m_142836e30 {
// FUN_142836e30: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142836e30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142836e30(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142836e30* FUN_142836e30(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142836e30) < a_count ||
               (block = HeapAllocate_142836e30(a_count * sizeof(Item_142836e30))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142836e30*>(block);
}
}   // namespace f4m_142836e30

// @f4 0x142836fa0
namespace f4m_142836fa0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143097888;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void FUN_142836fa0(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143097888;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_142836fa0
