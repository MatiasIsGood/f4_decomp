// src/f4staging/f4blk_141330000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141336040
namespace f4m_141336040 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_5016f41b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda5016f41bFuncImpl
{
    virtual Lambda5016f41bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda5016f41bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda5016f41bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda5016f41bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141336040

// @f4 0x1413360a0
namespace f4m_1413360a0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ec6ecb62...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaec6ecb62FuncImpl
{
    virtual Lambdaec6ecb62FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaec6ecb62FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaec6ecb62FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaec6ecb62FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413360a0

// @f4 0x141336100
namespace f4m_141336100 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141332720(void*);

void FUN_141336100(Object* apArg1)
{
    FUN_141332720(&apArg1->m8);
}
}   // namespace f4m_141336100

// @f4 0x141336110
namespace f4m_141336110 {
void FUN_1413325e0(void*, void*, uint8_t, void*, void*);

void FUN_141336110(void* apObj, void* apArg2, uint8_t* apFlag, void** apValue, void** apOut)
{
    FUN_1413325e0((uint8_t*)apObj + 8, apArg2, *apFlag, *apValue, *apOut);
}
}   // namespace f4m_141336110

// @f4 0x141336130
namespace f4m_141336130 {
void* FUN_141336130(void* value)
{
    return value;
}
}   // namespace f4m_141336130

// @f4 0x141336140
namespace f4m_141336140 {
void* FUN_141336140(void* value)
{
    return value;
}
}   // namespace f4m_141336140

// @f4 0x141336150
namespace f4m_141336150 {
void* FUN_141336150(void* value)
{
    return value;
}
}   // namespace f4m_141336150

// @f4 0x141336160
namespace f4m_141336160 {
void* FUN_141336160(void* value)
{
    return value;
}
}   // namespace f4m_141336160

// @f4 0x141336170
namespace f4m_141336170 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141336170(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141336170

// @f4 0x141336180
namespace f4m_141336180 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141336180(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141336180

// @f4 0x141336190
namespace f4m_141336190 {
class NiPointer {
public:
    bool FUN_141336190();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_141336190()
{
    return pointer == this;
}
}   // namespace f4m_141336190

// @f4 0x1413361a0
namespace f4m_1413361a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90848;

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

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_5016f41b4f1d50c8770fe9bb9903028b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_5016f41b_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90848;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_1413361a0

// @f4 0x141336230
namespace f4m_141336230 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90808;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_ec6ecb62_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90808;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141336230

// @f4 0x1413362c0
namespace f4m_1413362c0 {
// src: reasoned name

extern unsigned char DAT_14380f270[];

void* FUN_1413362c0()
{
    return DAT_14380f270;
}
}   // namespace f4m_1413362c0

// @f4 0x1413362d0
namespace f4m_1413362d0 {
// src: reasoned name

extern unsigned char DAT_14380f230[];

void* FUN_1413362d0()
{
    return DAT_14380f230;
}
}   // namespace f4m_1413362d0

// @f4 0x1413362e0
namespace f4m_1413362e0 {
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
void FUN_1413362e0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1413362e0

// @f4 0x141336310
namespace f4m_141336310 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_141336310(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_141336310

// @f4 0x141336360
namespace f4m_141336360 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_141336360(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_141336360

// @f4 0x1413363f0
namespace f4m_1413363f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_1413363f0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_1413363f0

// @f4 0x141336440
namespace f4m_141336440 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141336440(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141336440

// @f4 0x141336580
namespace f4m_141336580 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141336580(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141336580

// @f4 0x1413365d0
namespace f4m_1413365d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413365d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413365d0

// @f4 0x141336620
namespace f4m_141336620 {
extern "C" void* DAT_145adcf00;
extern "C" void* DAT_1458d3308;
extern "C" char DAT_14380faf8[];
extern "C" void FUN_141b10d00(void*);
extern "C" void FUN_141b10fd0(void*);

class MenuOpenCloseEvent {};
class LooksMenuEvent {};
class TutorialEvent {};

template <class T>
struct __declspec(novtable) BSTEventSink {
    virtual void ReceiveEvent(T const*) = 0;
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class U>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() { DAT_145adcf00 = static_cast<T*>(this); }
};

struct EventLock : BSSpinLock {
    EventLock() { owningThread = 0; lockCount = 0; }
};

struct EventMap {
    char pad0[0xc];
    unsigned int first;
    unsigned int firstPad;
    unsigned int second;
    void* sentinel;
    char pad1[8];
    void* tail;

    EventMap() : first(0), firstPad(0), second(0), sentinel(DAT_14380faf8), tail(0) {}
};

struct ListenerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListenerArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

struct RefBase {
    void** vtable;
    volatile long refCount;
};

struct VMPtr {
    RefBase* value;
    VMPtr() : value(0) {}
};

struct VMHolder {
    char pad[0xb0];
    RefBase* pVM;
};

namespace GameScript {
class MenuEventHandler
    : public BSTEventSink<MenuOpenCloseEvent>
    , public BSTEventSink<LooksMenuEvent>
    , public BSTEventSink<TutorialEvent>
    , public BSTSingletonSDM<MenuEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    VMPtr pVM;
    EventLock MenuOpenCloseLock;
    EventMap MenuOpenCloseEvents;
    EventLock LooksMenuEventLock;
    ListenerArray LooksMenuEventListeners;
    EventLock TutorialEventLock;
    EventMap TutorialEventListeners;

    MenuEventHandler();
};

MenuEventHandler::MenuEventHandler() {
    RefBase* next = reinterpret_cast<VMHolder*>(DAT_1458d3308)->pVM;
    RefBase* current = pVM.value;
    if (next != current) {
        if (next) {
            _InterlockedIncrement(&next->refCount);
        }
        pVM.value = next;
        if (current) {
            if (_InterlockedDecrement(&current->refCount) == 0)
                reinterpret_cast<void (*)(RefBase*, unsigned int)>(current->vtable[0])(current, 1);
        }
    }
}
}

// src: PC_PDB_2019 0x141336620
}   // namespace f4m_141336620

// @f4 0x141336740
namespace f4m_141336740 {
// Forward declarations for callees
void FUN_14133ba10(void* a1, void* a2, char a3);
void FUN_1412e9f50(void* a1, char a2);
void FUN_141b10fc0(void* a1);
void FUN_141b11250(void* a1);

// Data symbols (vtables) - arrays so the name decays to the address
extern const void* DAT_142cb9d28[];
extern const void* DAT_142d90998[];
extern const void* DAT_142d909b0[];
extern const void* DAT_142d909c8[];
extern const void* DAT_142d909e0[];
extern const void* DAT_142d909f8[];
extern unsigned __int64 DAT_145adcf00;

// The NoOpFunctor static struct
extern void* DAT_14133e3c0[];

struct BSIntrusiveRefCounted {
    void** vtable;
    volatile long refCount;
};

// MenuEventHandler destructor // src: PDB 1.10.155
void __fastcall FUN_141336740(void* thisptr)
{
    // Set vtable for MenuOpenCloseEvent subobject
    *(const void**)thisptr = DAT_142d909c8;

    // Set vtables for LooksMenuEvent and TutorialEvent subobjects
    *(const void**)((char*)thisptr + 8) = DAT_142d909e0;
    *(const void**)((char*)thisptr + 0x10) = DAT_142d909f8;

    // Kill TutorialEventListeners scatter table at offset 0x90
    FUN_14133ba10((char*)thisptr + 0x90, DAT_14133e3c0, 1);

    // Clear LooksMenuEventListeners BSTArray at offset 0x68
    FUN_1412e9f50((char*)thisptr + 0x68, 1);

    // Destroy BSTArrayBase at offset 0x78
    FUN_141b10fc0((char*)thisptr + 0x78);

    // Destroy BSTArrayHeapAllocator at offset 0x68
    FUN_141b11250((char*)thisptr + 0x68);

    // Kill MenuOpenCloseEvents scatter table at offset 0x38
    FUN_14133ba10((char*)thisptr + 0x38, DAT_14133e3c0, 1);

    // Release pVM reference at offset 0x20
    BSIntrusiveRefCounted* pVM = *(BSIntrusiveRefCounted**)((char*)thisptr + 0x20);
    if (pVM != nullptr) {
        if (_InterlockedDecrement(&pVM->refCount) == 0) {
            ((void(__fastcall*)(BSIntrusiveRefCounted*, int))pVM->vtable[0])(pVM, 1);
        }
    }

    // Restore remaining vtables
    *(const void**)((char*)thisptr + 0x10) = DAT_142d909b0;
    *(const void**)((char*)thisptr + 8) = DAT_142d90998;
    *(const void**)thisptr = DAT_142cb9d28;

    // Clear singleton pointer
    DAT_145adcf00 = 0;
}
}   // namespace f4m_141336740

// @f4 0x141336810
namespace f4m_141336810 {
struct FUN_141336810_Base {
    char unknown0[8];
};

struct FUN_141336810_Object {
    char unknown0[8];
    FUN_141336810_Base sinkA;
    FUN_141336810_Base sinkB;

    void FUN_141336810();
};

struct FUN_141336810_Manager {
    char unknown0[0x18];
    char registry[0x108];
    char listeners[8];
};

struct FUN_141336810_Other {
    char unknown0[8];
    char listeners[8];
};

void FUN_1405d12a0(void* registry, FUN_141336810_Object* object);
void FUN_14133e6c0(void* listeners, FUN_141336810_Base* sink);
void FUN_14133e510(void* listeners, FUN_141336810_Base* sink);

extern FUN_141336810_Manager* DAT_1458d0898;
extern FUN_141336810_Other* DAT_145a675a0;

// Removes the object from the manager's registry and from both listener lists.
void FUN_141336810_Object::FUN_141336810()
{
    FUN_141336810_Base* sink = 0;
    if (DAT_1458d0898) {
        FUN_1405d12a0(DAT_1458d0898->registry, this);
        FUN_14133e6c0(DAT_1458d0898->listeners, this ? &sinkB : 0);
    }
    if (DAT_145a675a0) {
        if (this) {
            sink = &sinkA;
        }
        FUN_14133e510(DAT_145a675a0->listeners, sink);
    }
}
}   // namespace f4m_141336810

// @f4 0x141336890
namespace f4m_141336890 {
extern void* DAT_1458d0898;
extern void* DAT_145a675a0;
extern "C" void FUN_1405d3ad0(void*, void*);
extern "C" void FUN_14133f1f0(void*, void*);
extern "C" void FUN_14133f050(void*, void*);
void FUN_141336890(const void* self) {

    if (DAT_1458d0898) {
        FUN_1405d3ad0((char*)DAT_1458d0898 + 0x18, (void*)self);
        void* sink = self ? (void*)((const char*)self + 0x10) : 0;
        FUN_14133f1f0((char*)DAT_1458d0898 + 0x120, sink);
    }
    if (DAT_145a675a0) {
        void* sink = self ? (void*)((const char*)self + 8) : 0;
        FUN_14133f050((char*)DAT_145a675a0 + 8, sink);
    }
}
}   // namespace f4m_141336890

// @f4 0x141336f50
namespace f4m_141336f50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141336f50
{
    explicit ScopedMemoryContext_141336f50(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141336f50() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSAutoLock_141336f50
{
    explicit BSAutoLock_141336f50(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_141336f50() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Context_141336f50
{
    void* source;
};

struct Table_141336f50
{
    void FUN_14133a400(void* arg, Context_141336f50* context) throw();
};

struct Dispatcher_141336f50
{
    char pad00[0x28];
    BSSpinLock lock;                  // 0x28
    Table_141336f50 table;            // 0x30

    void FUN_141336f50(void** source, void* arg);
};

void Dispatcher_141336f50::FUN_141336f50(void** source, void* arg)
{
    if (*source)
    {
        ScopedMemoryContext_141336f50 memoryContext(0x12);
        BSAutoLock_141336f50 guard(&lock);
        Context_141336f50 context = { source };
        table.FUN_14133a400(arg, &context);
    }
}
}   // namespace f4m_141336f50
