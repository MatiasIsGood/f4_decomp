// src/f4staging/f4blk_141470000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>

// @f4 0x14147f040
namespace f4m_14147f040 {
struct RefObj_141474650 {
    volatile long refCount;
};

struct Arr_141474650 {
    RefObj_141474650** data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void FUN_14147e820(RefObj_141474650* obj, uint32_t flag);

void FUN_14147f040(Arr_141474650* arr, uint32_t index, uint32_t count) {
    uint32_t rem = arr->base.size - index - count;
    uint32_t moveCount = count;
    if (rem < count) {
        moveCount = rem;
    }
    RefObj_141474650** it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            RefObj_141474650* p = *it;
            if (p) {
                if (_InterlockedDecrement(&p->refCount) == 0) {
                    FUN_14147e820(p, 1);
                }
            }
            ++it;
            --i;
        } while (i);
    }
    arr->base.MoveItems(arr->data, index, arr->base.size - moveCount, moveCount, sizeof(RefObj_141474650*));
    arr->base.size -= count;
}
}   // namespace f4m_14147f040

// @f4 0x14147f120
namespace f4m_14147f120 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5f88;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_80a2a17f893f4b761fa7dc30420eeb9f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_80a2a17f_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5f88;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_14147f120

// @f4 0x14147f1a0
namespace f4m_14147f1a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5fc8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_a3690e0998d05cccf6e570d26a24dd84>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_a3690e09_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5fc8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_14147f1a0

// @f4 0x14147f230
namespace f4m_14147f230 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_80a2a17f...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda80a2a17fFuncImpl
{
    virtual Lambda80a2a17fFuncImpl* _Copy(void* where) = 0;
    virtual Lambda80a2a17fFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda80a2a17fFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda80a2a17fFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14147f230

// @f4 0x14147f290
namespace f4m_14147f290 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a3690e09...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa3690e09FuncImpl
{
    virtual Lambdaa3690e09FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa3690e09FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa3690e09FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaa3690e09FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14147f290

// @f4 0x14147f2f0
namespace f4m_14147f2f0 {
struct Target;
struct Source;

struct Inner {
    void FUN_14147bf20(void* context, Target* target, Source* source, float weight, uint32_t flags);
};

struct Outer {
    void FUN_14147f2f0(void* context, Target* const& target, Source* const& source, const float& weight, const uint32_t& flags);

    uint64_t unk00;
    Inner inner;
};

// Forwards to the inner object.
void Outer::FUN_14147f2f0(void* context, Target* const& target, Source* const& source, const float& weight, const uint32_t& flags) {
    inner.FUN_14147bf20(context, target, source, weight, flags);
}
}   // namespace f4m_14147f2f0

// @f4 0x14147f320
namespace f4m_14147f320 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14147c120(void*);

void FUN_14147f320(Object* apArg1)
{
    FUN_14147c120(&apArg1->m8);
}
}   // namespace f4m_14147f320

// @f4 0x14147f330
namespace f4m_14147f330 {
void* FUN_14147f330(void* value)
{
    return value;
}
}   // namespace f4m_14147f330

// @f4 0x14147f340
namespace f4m_14147f340 {
void* FUN_14147f340(void* value)
{
    return value;
}
}   // namespace f4m_14147f340

// @f4 0x14147f350
namespace f4m_14147f350 {
void* FUN_14147f350(void* value)
{
    return value;
}
}   // namespace f4m_14147f350

// @f4 0x14147f360
namespace f4m_14147f360 {
void* FUN_14147f360(void* value)
{
    return value;
}
}   // namespace f4m_14147f360

// @f4 0x14147f370
namespace f4m_14147f370 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14147f370(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14147f370

// @f4 0x14147f380
namespace f4m_14147f380 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14147f380(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14147f380

// @f4 0x14147f390
namespace f4m_14147f390 {
class NiPointer {
public:
    bool FUN_14147f390();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_14147f390()
{
    return pointer == this;
}
}   // namespace f4m_14147f390

// @f4 0x14147f3a0
namespace f4m_14147f3a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5f88;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_80a2a17f893f4b761fa7dc30420eeb9f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_80a2a17f_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5f88;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_14147f3a0

// @f4 0x14147f420
namespace f4m_14147f420 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5fc8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_a3690e0998d05cccf6e570d26a24dd84>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_a3690e09_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5fc8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_14147f420

// @f4 0x14147f4c0
namespace f4m_14147f4c0 {
// src: reasoned name

extern unsigned char DAT_143826a40[];

void* FUN_14147f4c0()
{
    return DAT_143826a40;
}
}   // namespace f4m_14147f4c0

// @f4 0x14147f4d0
namespace f4m_14147f4d0 {
// src: reasoned name

extern unsigned char DAT_143826a80[];

void* FUN_14147f4d0()
{
    return DAT_143826a80;
}
}   // namespace f4m_14147f4d0

// @f4 0x14147f4e0
namespace f4m_14147f4e0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14147f4e0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14147f4e0

// @f4 0x14147f510
namespace f4m_14147f510 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_14147f510(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_14147f510

// @f4 0x14147f560
namespace f4m_14147f560 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_14147f560(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 48;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_14147f560

// @f4 0x14147f5f0
namespace f4m_14147f5f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14147f5f0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14147f5f0

// @f4 0x14147f640
namespace f4m_14147f640 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14147f640(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14147f640

// @f4 0x14147f720
namespace f4m_14147f720 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14147f720(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14147f720

// @f4 0x14147f770
namespace f4m_14147f770 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14147f770(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14147f770

// @f4 0x14147f7c0
namespace f4m_14147f7c0 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 144 as "ObjectMod".  src: STRING "ObjectMod"
void FUN_14147f7c0(Holder* holder)
{
    holder->sink->Report(144, "ObjectMod");
}
}   // namespace f4m_14147f7c0

// @f4 0x14147f7e0
namespace f4m_14147f7e0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14147f7e0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14147f7e0

// @f4 0x14147f800
namespace f4m_14147f800 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool StoreIfPicksAgree(void **item);
};

bool HolderStub::StoreIfPicksAgree(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14147f800

// @f4 0x14147f840
namespace f4m_14147f840 {
void FUN_1412e8940(void* p);

extern void* DAT_145add3d0;
extern void* DAT_1458d3308;
extern char DAT_142db6128[];
extern char DAT_142db6140[];

struct IVirtualMachine
{
    virtual void Destroy(int) = 0;
    long refCount;
};

struct BSTSmartPointer
{
    IVirtualMachine* ptr;

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        IVirtualMachine* old = ptr;
        IVirtualMachine* neu = rhs.ptr;
        if (neu != old)
        {
            if (neu)
            {
                _InterlockedIncrement(&neu->refCount);
            }
            ptr = neu;
            if (old)
            {
                if (_InterlockedDecrement(&old->refCount) == 0)
                {
                    old->Destroy(1);
                }
            }
        }
        return *this;
    }
};

struct SleepEventHandler
{
    void* vt0;
    void* vt8;
    void* pad;
    BSTSmartPointer spVM;
    uint8_t eventManager[0x20];
};

void* FUN_14147f840(SleepEventHandler* self)
{
    void* p = (uint8_t*)self + 0x10;
    DAT_145add3d0 = p ? (void*)((uint8_t*)p - 0x10) : 0;

    self->vt0 = (void*)DAT_142db6128;
    (&self->vt8)[0] = (void*)DAT_142db6140;
    self->spVM.ptr = 0;
    FUN_1412e8940((uint8_t*)self + 0x20);
    self->spVM = *(BSTSmartPointer*)((uint8_t*)DAT_1458d3308 + 0xb0);
    return self;
}
}   // namespace f4m_14147f840

// @f4 0x14147f8e0
namespace f4m_14147f8e0 {
uint64_t FUN_1412e9f50(uint64_t, uint8_t);
uint64_t FUN_141b10fc0(uint64_t);
uint64_t FUN_141b11250(uint64_t);
class DispatchInterface14147f8e0_56 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142db6128[];
extern unsigned char DAT_142db6140[];
extern unsigned char DAT_142d3d320[];
extern unsigned char DAT_142d3d308[];
extern uint64_t DAT_145add3d0;

uint64_t FUN_14147f8e0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142db6128);
    *reinterpret_cast<uint64_t*>((arg1 + 0x28) - 0x20) = reinterpret_cast<uintptr_t>(DAT_142db6140);
    FUN_1412e9f50((arg1 + 0x28), 1);
    FUN_141b10fc0(arg1 + 0x38);
    FUN_141b11250(arg1 + 0x28);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d3d320);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d3d308);
        DAT_145add3d0 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d3d308);
    }
    const uint32_t atomicValue7 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value6 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue7 != 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d3d320);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d3d308);
        DAT_145add3d0 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d3d308);
    }
    reinterpret_cast<DispatchInterface14147f8e0_56*>(value6)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d3d320);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d3d308);
    DAT_145add3d0 = 0;
    return reinterpret_cast<uintptr_t>(DAT_142d3d308);
}
}   // namespace f4m_14147f8e0

// @f4 0x14147f970
namespace f4m_14147f970 {
void FUN_140437f60(void* object);
void FUN_140437ff0(void* part);

struct Object_14147f970 {
    void* unk00;   // 00
    char part[8];  // 08
};

// src: reasoned; FUN_140437f60 on the object, then FUN_140437ff0 on its +8 base part (null-safe). Name unknown.
void FUN_14147f970(Object_14147f970* object)
{
    FUN_140437f60(object);
    FUN_140437ff0(object ? object->part : 0);
}
}   // namespace f4m_14147f970

// @f4 0x14147f9b0
namespace f4m_14147f9b0 {
void FUN_140437f90(void* object);
void FUN_140438020(void* part);

struct Object_14147f9b0 {
    void* unk00;   // 00
    char part[8];  // 08
};

// src: reasoned; FUN_140437f90 on the object, then FUN_140438020 on its +8 base part (null-safe). Name unknown.
void FUN_14147f9b0(Object_14147f9b0* object)
{
    FUN_140437f90(object);
    FUN_140438020(object ? object->part : 0);
}
}   // namespace f4m_14147f9b0

// @f4 0x14147f9f0
namespace f4m_14147f9f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1412e8980(void*);

void FUN_14147f9f0(Object* apArg1)
{
    FUN_1412e8980(&apArg1->m20);
}
}   // namespace f4m_14147f9f0

// @f4 0x14147fa00
namespace f4m_14147fa00 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1412e8a20(void*);

void FUN_14147fa00(Object* apArg1)
{
    FUN_1412e8a20(&apArg1->m20);
}
}   // namespace f4m_14147fa00

// @f4 0x14147fa10
namespace f4m_14147fa10 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	Member20_Object k20;
};

extern char DAT_142db53d4[];
void FUN_1412e8b10(void*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

void FUN_14147fa10(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1412e8b10(&apThis->k20, auiArg1, auiArg2, auiArg3, DAT_142db53d4, apThis->u18);
}
}   // namespace f4m_14147fa10

// @f4 0x14147fa40
namespace f4m_14147fa40 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1412e8d80(void*);

void FUN_14147fa40(Object* apArg1)
{
    FUN_1412e8d80(&apArg1->m20);
}
}   // namespace f4m_14147fa40

// @f4 0x14147fa50
namespace f4m_14147fa50 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1412e8e60(void*);

void FUN_14147fa50(Object* apArg1)
{
    FUN_1412e8e60(&apArg1->m20);
}
}   // namespace f4m_14147fa50

// @f4 0x14147fc40
namespace f4m_14147fc40 {
// src: PC_PDB_2019 0x14147fc40 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c4bb83[];
extern uint8_t DAT_142d8e0e0[];
extern uint8_t DAT_142db53d4[];
extern uint8_t DAT_142db6198[];
void FUN_140a18c60(uint8_t*, uint8_t*, uint8_t*);
void FUN_1412e9030(uint8_t*, uint8_t*, uint8_t*, uint64_t, uint8_t*, uint8_t*);
void FUN_141b41ca0(uint8_t*);
void FUN_141b41e60(uint8_t*);
void FUN_14270a120(uint8_t*);
void FUN_14270a140(uint8_t*);
void FUN_14270a8f0(uint8_t*, uint8_t*, int32_t);

void FUN_14147fc40(uint8_t* self, uint8_t* a1, uint64_t a2, uint8_t* a3, uint8_t* a4)
{
    uint64_t l78[2];
    uint64_t l68[2];
    uint64_t l58[10];
    uint64_t h8;
    *(uint64_t*)((uint8_t*)l58 + 0x40) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l58 + 0x48) = 0;
    FUN_140a18c60(((uint8_t*)l58), DAT_142d8e0e0, a1);
    h8 = (uint64_t)a1;
    FUN_14270a120(((uint8_t*)l78));
    *(uint64_t*)((uint8_t*)l78) = (uint64_t)DAT_142db6198;
    *(uint64_t*)((uint8_t*)l78 + 0x8) = (uint64_t)(uint8_t*)&h8;
    FUN_141b41ca0(((uint8_t*)l68));
    FUN_14270a8f0((uint8_t*)a4, ((uint8_t*)l78), 0);
    FUN_141b41e60(((uint8_t*)l68));
    FUN_14270a140(((uint8_t*)l78));
    FUN_1412e9030((self + 0x20), (uint8_t*)((*(uint64_t*)((uint8_t*)l58 + 0x40) != (uint64_t)0) ? *(uint64_t*)((uint8_t*)l58 + 0x40) : (uint64_t)DAT_142c4bb83), DAT_142db53d4, a2, (uint8_t*)a3, (uint8_t*)a4);
}
}   // namespace f4m_14147fc40

// @f4 0x14147ff60
namespace f4m_14147ff60 {
// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct LocalString_14147ff60
{
    char buffer[0x400];         // 0x000
    char* text;                 // 0x400
    uint32_t length;            // 0x408

    LocalString_14147ff60() : text(0), length(0) {}
    const char* c_str() const { return text ? text : ""; }
};

void FUN_140550b00(LocalString_14147ff60* string, const char* format, ...);

// Builds "<prefix>Wait Events:" (src: STRING "%sWait Events:") into the fixed string.
void FUN_14147ff60(const char** prefix, BSFixedString* result)
{
    LocalString_14147ff60 text;
    FUN_140550b00(&text, "%sWait Events:", *prefix);
    *result = text.c_str();
}
}   // namespace f4m_14147ff60

// @f4 0x14147ffd0
namespace f4m_14147ffd0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14147ffd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14147ffd0
