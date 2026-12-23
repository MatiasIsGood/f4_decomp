// src/f4staging/f4blk_141410000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x14141b070
namespace f4m_14141b070 {
// GameScript::(anonymous namespace)::WriteStackWrapper: two flags, then the wrapped stack writer.  src: RTTI
struct WriteStackWrapperData {
    void* data[4];
};
struct WriteStackWrapper_14141b070 {
    const void* const* vtable;
    bool first;
    bool second;
    WriteStackWrapperData writer;
};

// vtable of GameScript::(anonymous namespace)::WriteStackWrapper (src: RTTI)
extern const void* const DAT_142da6e28[];
// constructor of the wrapped writer
void FUN_14141aa10(WriteStackWrapperData* writer, void* stack);

// src: RTTI (??_7WriteStackWrapper@?A0x98048b72@GameScript@@6B@): one of its per-unit constructor copies
WriteStackWrapper_14141b070* ConstructWriteStackWrapper_14141b070(WriteStackWrapper_14141b070* wrapper, void* stack, bool first, bool second)
{
    wrapper->first = true;
    wrapper->second = false;
    wrapper->vtable = DAT_142da6e28;
    FUN_14141aa10(&wrapper->writer, stack);
    wrapper->first = first;
    wrapper->second = second;
    return wrapper;
}
}   // namespace f4m_14141b070

// @f4 0x14141b180
namespace f4m_14141b180 {
// GameScript::(anonymous namespace)::WriteStackWrapper: two flags, then the wrapped stack writer.  src: RTTI
struct WriteStackWrapperData {
    void* data[4];
};
struct WriteStackWrapper_14141b180 {
    const void* const* vtable;
    bool first;
    bool second;
    WriteStackWrapperData writer;
};

// vtable of GameScript::(anonymous namespace)::WriteStackWrapper (src: RTTI)
extern const void* const DAT_142da6e28[];
// constructor of the wrapped writer
void FUN_14141aaa0(WriteStackWrapperData* writer, void* stack);

// src: RTTI (??_7WriteStackWrapper@?A0x98048b72@GameScript@@6B@): one of its per-unit constructor copies
WriteStackWrapper_14141b180* ConstructWriteStackWrapper_14141b180(WriteStackWrapper_14141b180* wrapper, void* stack, bool first, bool second)
{
    wrapper->first = true;
    wrapper->second = false;
    wrapper->vtable = DAT_142da6e28;
    FUN_14141aaa0(&wrapper->writer, stack);
    wrapper->first = first;
    wrapper->second = second;
    return wrapper;
}
}   // namespace f4m_14141b180

// @f4 0x14141b290
namespace f4m_14141b290 {
// GameScript::(anonymous namespace)::WriteStackWrapper: two flags, then the wrapped stack writer.  src: RTTI
struct WriteStackWrapperData {
    void* data[4];
};
struct WriteStackWrapper_14141b290 {
    const void* const* vtable;
    bool first;
    bool second;
    WriteStackWrapperData writer;
};

// vtable of GameScript::(anonymous namespace)::WriteStackWrapper (src: RTTI)
extern const void* const DAT_142da6e28[];
// constructor of the wrapped writer
void FUN_14141ab30(WriteStackWrapperData* writer, void* stack);

// src: RTTI (??_7WriteStackWrapper@?A0x98048b72@GameScript@@6B@): one of its per-unit constructor copies
WriteStackWrapper_14141b290* ConstructWriteStackWrapper_14141b290(WriteStackWrapper_14141b290* wrapper, void* stack, bool first, bool second)
{
    wrapper->first = true;
    wrapper->second = false;
    wrapper->vtable = DAT_142da6e28;
    FUN_14141ab30(&wrapper->writer, stack);
    wrapper->first = first;
    wrapper->second = second;
    return wrapper;
}
}   // namespace f4m_14141b290

// @f4 0x14141b3a0
namespace f4m_14141b3a0 {
// GameScript::(anonymous namespace)::WriteStackWrapper: two flags, then the wrapped stack writer.  src: RTTI
struct WriteStackWrapperData {
    void* data[4];
};
struct WriteStackWrapper_14141b3a0 {
    const void* const* vtable;
    bool first;
    bool second;
    WriteStackWrapperData writer;
};

// vtable of GameScript::(anonymous namespace)::WriteStackWrapper (src: RTTI)
extern const void* const DAT_142da6e28[];
// constructor of the wrapped writer
void FUN_14141abc0(WriteStackWrapperData* writer, void* stack);

// src: RTTI (??_7WriteStackWrapper@?A0x98048b72@GameScript@@6B@): one of its per-unit constructor copies
WriteStackWrapper_14141b3a0* ConstructWriteStackWrapper_14141b3a0(WriteStackWrapper_14141b3a0* wrapper, void* stack, bool first, bool second)
{
    wrapper->first = true;
    wrapper->second = false;
    wrapper->vtable = DAT_142da6e28;
    FUN_14141abc0(&wrapper->writer, stack);
    wrapper->first = first;
    wrapper->second = second;
    return wrapper;
}
}   // namespace f4m_14141b3a0

// @f4 0x14141b4b0
namespace f4m_14141b4b0 {
// GameScript::(anonymous namespace)::WriteStackWrapper: two flags, then the wrapped stack writer.  src: RTTI
struct WriteStackWrapperData {
    void* data[4];
};
struct WriteStackWrapper_14141b4b0 {
    const void* const* vtable;
    bool first;
    bool second;
    WriteStackWrapperData writer;
};

// vtable of GameScript::(anonymous namespace)::WriteStackWrapper (src: RTTI)
extern const void* const DAT_142da6e28[];
// constructor of the wrapped writer
void FUN_14141ac50(WriteStackWrapperData* writer, void* stack);

// src: RTTI (??_7WriteStackWrapper@?A0x98048b72@GameScript@@6B@): one of its per-unit constructor copies
WriteStackWrapper_14141b4b0* ConstructWriteStackWrapper_14141b4b0(WriteStackWrapper_14141b4b0* wrapper, void* stack, bool first, bool second)
{
    wrapper->first = true;
    wrapper->second = false;
    wrapper->vtable = DAT_142da6e28;
    FUN_14141ac50(&wrapper->writer, stack);
    wrapper->first = first;
    wrapper->second = second;
    return wrapper;
}
}   // namespace f4m_14141b4b0

// @f4 0x14141b500
namespace f4m_14141b500 {
extern "C" {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void FUN_141b0f450(void* a, void* b);
extern void* FUN_141b0e470(void* a);
extern void* FUN_141b13f70(void* a, uint32_t b, uint32_t c);
extern char DAT_142db0ee8;
}

struct ExtraDataList;

// The heap-allocated callable stored inside a std::function.
struct CallbackImpl {
    void* vtable;
    void* first;
    void* second;
    void* allocator;
};

struct CallbackOwner {
    uint64_t reserved[3];
    CallbackImpl* callback;
};

struct LambdaCapture {
    void* first;
    void* second;
};

// Installs an ExtraDataList callback into its owner. // src: RTTI (lambda std::function impl vtable)
extern "C" CallbackOwner* InstallExtraDataListCallback(CallbackOwner* self, void* arg2, void* arg3,
                                        const LambdaCapture* capture)
{
    uint32_t f = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* allocator = FUN_141b0e470(&DAT_1438cc980);
    CallbackImpl* impl = (CallbackImpl*)FUN_141b13f70(allocator, sizeof(CallbackImpl),
                                                      sizeof(CallbackImpl) - 3 * sizeof(void*));
    if (impl) {
        impl->vtable = &DAT_142db0ee8;
        impl->first = capture->first;
        impl->second = capture->second;
        self->callback = (CallbackImpl*)&f; self->callback = impl;
    } else {
        self->callback = (CallbackImpl*)&f; self->callback = 0;
    }
    return self;
}
}   // namespace f4m_14141b500

// @f4 0x14141b5a0
namespace f4m_14141b5a0 {
void FUN_141b41d70(void*);
void* FUN_14141b5a0(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_14141b5a0

// @f4 0x14141b5d0
namespace f4m_14141b5d0 {
// Vtable data of the stack-write functor wrapper.
extern const unsigned char DAT_142da6e28[];

// Copies the callable into the thread-scrap function's storage.
extern "C" void FUN_14141c3c0(void* pFunctorStorage, const void* pFunctor);

namespace BGSInventoryItem
{
    // src: PDB 1.10.155
    struct StackDataWriteFunctor
    {
        void* __vftable;
        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };
}

// src: PDB 1.10.155 (msvc::function<void (ExtraDataList &)>)
struct BSTThreadScrapFunction
{
    void* pCallable;
    void* pImpl;
};

// src: PDB 1.10.155
struct GameScript__WriteStackWrapper : BGSInventoryItem::StackDataWriteFunctor
{
    BSTThreadScrapFunction ScrapFunctor;

    GameScript__WriteStackWrapper* FUN_14141b5d0(const void* aFunctor, bool abSplitStack, bool abTransferEquipped);
};

// GameScript::`anonymous namespace'::WriteStackWrapper::WriteStackWrapper<<lambda_c02cdffee8e177b1ec51843ca9a2d93c> >
// src: PDB 1.10.155
GameScript__WriteStackWrapper* GameScript__WriteStackWrapper::FUN_14141b5d0(
    const void* aFunctor, bool abSplitStack, bool abTransferEquipped)
{
    bShouldSplitStacks = true;
    bTransferEquippedToSplitStack = false;
    __vftable = (void*)DAT_142da6e28;
    FUN_14141c3c0(&ScrapFunctor, aFunctor);
    bShouldSplitStacks = abSplitStack;
    bTransferEquippedToSplitStack = abTransferEquipped;
    return this;
}
}   // namespace f4m_14141b5d0

// @f4 0x14141b710
namespace f4m_14141b710 {
struct Handle14141b710 {
    union {
        void* value;
        uint32_t id;
    };
    Handle14141b710() : value(0) {}
};

struct HandlePair14141b710 {
    Handle14141b710 first;
    void* second;
    HandlePair14141b710(void* source, void* context);
};

void FUN_14141ff50(HandlePair14141b710* pair, void* source, void* context);

// src: reasoned name (zero-initialises the pair, then fills it from the source)
HandlePair14141b710::HandlePair14141b710(void* source, void* context) {
    first.id = 0;
    second = 0;
    FUN_14141ff50(this, source, context);
}
}   // namespace f4m_14141b710

// @f4 0x14141ba60
namespace f4m_14141ba60 {
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void** data;
    uint32_t capacity;
};

struct FUN_14141ba60_Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer to the scrap-allocated array; returns the new index.
uint32_t FUN_14141ba60(FUN_14141ba60_Array* array, void* value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** slot = array->allocator.data + index;
        if (slot) {
            *slot = value;
        }
    }
    return index;
}
}   // namespace f4m_14141ba60

// @f4 0x14141bac0
namespace f4m_14141bac0 {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t FUN_14141bac0(ScrapArray<void*>* array, void* item)
{
    return array->push_back(item);
}
}   // namespace f4m_14141bac0

// @f4 0x14141bb20
namespace f4m_14141bb20 {
extern "C" uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);
extern "C" uint8_t DAT_142c4a948[];

struct SharedVal
{
    uint32_t value;
};

class FormValueArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

uint32_t FUN_14141bb20(FormValueArray* array, void* form, SharedVal value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t result = array->AddUninitialized(functor, array->capacity, 0x10);
    if (result != 0xFFFFFFFF)
    {
        void* dst = (uint8_t*)array->data + (((uint64_t)result) << 4);
        uint32_t field = value.value;
        if (dst != 0)
        {
            *(void**)dst = form;
            *(uint32_t*)((uint8_t*)dst + 8) = field;
        }
    }
    return result;
}
}   // namespace f4m_14141bb20

// @f4 0x14141bb90
namespace f4m_14141bb90 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t FUN_14141bb90(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_14141bb90
