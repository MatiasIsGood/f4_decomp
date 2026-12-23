// src/f4staging/f4blk_141470000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14147a000
namespace f4m_14147a000 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5cc8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1591a3a9b6a71b0468163ee32c1d0231>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_1591a3a9_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5cc8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14147a000

// @f4 0x14147a090
namespace f4m_14147a090 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_1591a3a9...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda1591a3a9FuncImpl
{
    virtual Lambda1591a3a9FuncImpl* _Copy(void* where) = 0;
    virtual Lambda1591a3a9FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda1591a3a9FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda1591a3a9FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14147a090

// @f4 0x14147a0f0
namespace f4m_14147a0f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414751b0(void*);

void FUN_14147a0f0(Object* apArg1)
{
    FUN_1414751b0(&apArg1->m8);
}
}   // namespace f4m_14147a0f0

// @f4 0x14147a100
namespace f4m_14147a100 {
void* FUN_14147a100(void* value)
{
    return value;
}
}   // namespace f4m_14147a100

// @f4 0x14147a110
namespace f4m_14147a110 {
void* FUN_14147a110(void* value)
{
    return value;
}
}   // namespace f4m_14147a110

// @f4 0x14147a120
namespace f4m_14147a120 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14147a120(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14147a120

// @f4 0x14147a130
namespace f4m_14147a130 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5cc8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1591a3a9b6a71b0468163ee32c1d0231>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_1591a3a9_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5cc8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14147a130

// @f4 0x14147a1c0
namespace f4m_14147a1c0 {
// src: reasoned name

extern unsigned char DAT_143826570[];

void* FUN_14147a1c0()
{
    return DAT_143826570;
}
}   // namespace f4m_14147a1c0

// @f4 0x14147a1d0
namespace f4m_14147a1d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_14147a1d0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_14147a1d0

// @f4 0x14147a260
namespace f4m_14147a260 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14147a260(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14147a260

// @f4 0x14147a360
namespace f4m_14147a360 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_14147a360(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14147a360

// @f4 0x14147a390
namespace f4m_14147a390 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_14147a390(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14147a390

// @f4 0x14147a3c0
namespace f4m_14147a3c0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator {
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase {
    BSTArrayBase_FUN_141b10d00() throw();
};

// The handler's lock, created unlocked.
struct HandlerLock_14147a3c0 : BSSpinLock {
    HandlerLock_14147a3c0() throw() { owningThread = 0; lockCount = 0; }
};

struct EventArray : BSTArrayHeapAllocator_FUN_141b10fd0, BSTArrayBase_FUN_141b10d00 {};

class RefObject {
public:
    virtual ~RefObject() throw();
    long references;
};

struct EventSource {
    char prefix[0xb0];
    RefObject* object;
};
extern EventSource* DAT_1458d3308;

// Intrusive smart pointer to a RefObject.
struct RefObjectPtr_14147a3c0 {
    RefObjectPtr_14147a3c0() throw() : object(0) {}

    RefObjectPtr_14147a3c0& operator=(RefObject* other)
    {
        RefObject* previous = object;
        if (other != previous) {
            if (other)
                _InterlockedIncrement(&other->references);
            object = other;
            if (previous && _InterlockedDecrement(&previous->references) == 0)
                delete previous;
        }
        return *this;
    }

    RefObject* object;
};

namespace GameScript {

class DistanceEventHandler; // src: RTTI

class __declspec(novtable) EventSink {
public:
    virtual ~EventSink() throw();
};

template<class T>
struct SingletonRegistration {
    SingletonRegistration(T*& target) throw() { target = static_cast<T*>(this); }
    char unused;
};

extern DistanceEventHandler* DAT_1459da220;

class DistanceEventHandler : public EventSink, public SingletonRegistration<DistanceEventHandler> {
public:
    DistanceEventHandler() throw();
    virtual ~DistanceEventHandler() throw();

private:
    RefObjectPtr_14147a3c0 source;
    HandlerLock_14147a3c0 lock;
    EventArray events;
};

DistanceEventHandler::DistanceEventHandler() throw()
    : SingletonRegistration<DistanceEventHandler>(DAT_1459da220)
{
    source = DAT_1458d3308->object;
}

}
}   // namespace f4m_14147a3c0

// @f4 0x14147a470
namespace f4m_14147a470 {
extern "C" void* DAT_142db5d08;
extern "C" void FUN_14147e0b0(void* self);
extern "C" void* DAT_1459da220;

struct RefCounted_14147a470 {
    void* vtable;
    volatile long refCount;
};

struct DistanceEventHandler_14147a470 {
    void* vtable;
    uint64_t unk08;
    RefCounted_14147a470* ptr10;
    uint8_t unk18[8];
};

extern "C" void FUN_14147a470(DistanceEventHandler_14147a470* self)
{
    self->vtable = &DAT_142db5d08;
    FUN_14147e0b0(reinterpret_cast<uint8_t*>(self) + 0x20);
    RefCounted_14147a470* p = self->ptr10;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = static_cast<void**>(p->vtable);
            typedef void (*Fn)(RefCounted_14147a470*, int);
            Fn fn = reinterpret_cast<Fn>(vt[0]);
            fn(p, 1);
        }
    }
    DAT_1459da220 = nullptr;
}
}   // namespace f4m_14147a470

// @f4 0x14147a590
namespace f4m_14147a590 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_14147a590
{
    explicit ScopedMemoryContext_14147a590(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14147a590() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSAutoLock_14147a590
{
    explicit BSAutoLock_14147a590(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_14147a590() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Counted_14147a590
{
    volatile long refCount;     // 0x00
};

void FUN_14147e820(Counted_14147a590* object, uint32_t flags) throw();

struct Table_14147a590
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10

    void Clear() throw()
    {
        Counted_14147a590** items = (Counted_14147a590**)allocator.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count != 0)
            {
                for (uint64_t i = count; i != 0; --i)
                {
                    Counted_14147a590* item = *items;
                    if (item && _InterlockedDecrement(&item->refCount) == 0)
                        FUN_14147e820(item, 1);
                    ++items;
                }
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

class Handler_14147a590
{
public:
    void FUN_14147a590();

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    Table_14147a590 table;          // 0x20
};

void Handler_14147a590::FUN_14147a590()
{
    ScopedMemoryContext_14147a590 memoryContext(0x12);
    BSAutoLock_14147a590 guard(&lock);
    table.Clear();
}
}   // namespace f4m_14147a590

// @f4 0x14147a9f0
namespace f4m_14147a9f0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_14147a9f0
{
    explicit ScopedMemoryContext_14147a9f0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14147a9f0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_14147a9f0
{
    explicit BSAutoLock_14147a9f0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_14147a9f0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class Object_14147a9f0
{
public:
    void FUN_14147a9f0(void* a, void* b, void* c, float d) throw();
    void FUN_14147b260(void* a, void* b, void* c, bool e, float d) throw();

    char pad00[0x18];
    BSSpinLock lock;                // 0x18
};

void Object_14147a9f0::FUN_14147a9f0(void* a, void* b, void* c, float d) throw()
{
    ScopedMemoryContext_14147a9f0 memoryContext(0x12);
    BSAutoLock_14147a9f0 guard(&lock);
    FUN_14147b260(a, b, c, false, d);
}
}   // namespace f4m_14147a9f0

// @f4 0x14147ab90
namespace f4m_14147ab90 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_14147ab90
{
    explicit ScopedMemoryContext_14147ab90(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14147ab90() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// Holds the spin lock for its scope.
struct BSAutoLock_14147ab90
{
    explicit BSAutoLock_14147ab90(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_14147ab90() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Context_14147ab90
{
    void* event;
    void** arg1;
    void** arg2;
};

struct Table_14147ab90
{
    void FUN_14147d1e0(Context_14147ab90* context, bool flag) throw();
};

// neutral stand-in name (no RTTI name known)
class Handler_14147ab90
{
public:
    void FUN_14147ab90(void* event, void* arg1, void* arg2);

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    Table_14147ab90 table;          // 0x20
};

void Handler_14147ab90::FUN_14147ab90(void* event, void* arg1, void* arg2)
{
    ScopedMemoryContext_14147ab90 memoryContext(0x12);
    BSAutoLock_14147ab90 guard(&lock);
    Context_14147ab90 context = { event, &arg1, &arg2 };
    table.FUN_14147d1e0(&context, true);
}
}   // namespace f4m_14147ab90

// @f4 0x14147ac50
namespace f4m_14147ac50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_14147ac50
{
    explicit ScopedMemoryContext_14147ac50(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14147ac50() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_14147ac50
{
    explicit BSAutoLock_14147ac50(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_14147ac50() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Context_14147ac50
{
    void* event;
};

struct Table_14147ac50
{
    void FUN_14147d440(Context_14147ac50* context, bool flag) throw();
};

// neutral stand-in name (no RTTI name known)
class Handler_14147ac50
{
public:
    void FUN_14147ac50(void* event);

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    Table_14147ac50 table;          // 0x20
};

void Handler_14147ac50::FUN_14147ac50(void* event)
{
    ScopedMemoryContext_14147ac50 memoryContext(0x12);
    BSAutoLock_14147ac50 guard(&lock);
    Context_14147ac50 context = { event };
    table.FUN_14147d440(&context, true);
}
}   // namespace f4m_14147ac50

// @f4 0x14147acf0
namespace f4m_14147acf0 {
struct Inner_14147acf0
{
    virtual void v0();
    virtual bool Query(uint32_t code, void* arg);   // 0x08
    virtual void a0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* GetTarget();                      // 0x30
};

struct Mid_14147acf0
{
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37();
    virtual void m38();
    virtual void m39();
    virtual void m40();
    virtual void m41();
    virtual void m42();
    virtual void m43();
    virtual void m44();
    virtual void m45();
    virtual void m46();
    virtual void m47();
    virtual void m48();
    virtual void m49();
    virtual void m50();
    virtual Inner_14147acf0* GetInner();            // 0x198
};

struct Holder_14147acf0
{
    char pad00[0x10];
    Mid_14147acf0* mid;                             // 0x10

    bool FUN_14147acf0(void* target);
};

bool Holder_14147acf0::FUN_14147acf0(void* target)
{
    Inner_14147acf0* inner = mid->GetInner();
    bool different = target != inner->GetTarget();
    if (different)
        different = inner->Query(0x40, target) || inner->Query(0xa1, target);
    return different;
}
}   // namespace f4m_14147acf0
