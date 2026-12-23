// src/f4staging/f4blk_1425f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <winsock2.h>
#include <new>
#include <memory>
#include <vector>
#include <string.h>

// @f4 0x1425f2010
namespace f4m_1425f2010 {
struct FUN_1425f2010_Object;
void FUN_1425ddfe0(FUN_1425f2010_Object* object); // releases a reference

// Reasoned: a smart pointer's release (destructor).
struct FUN_1425f2010_Ptr
{
    FUN_1425f2010_Object* object;
    void FUN_1425f2010();
};

void FUN_1425f2010_Ptr::FUN_1425f2010()
{
    if (object)
        FUN_1425ddfe0(object);
}
}   // namespace f4m_1425f2010

// @f4 0x1425f2020
namespace f4m_1425f2020 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425f2020(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425f2020

// @f4 0x1425f2060
namespace f4m_1425f2060 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425f2060(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425f2060

// @f4 0x1425f20a0
namespace f4m_1425f20a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425f20a0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425f20a0

// @f4 0x1425f2130
namespace f4m_1425f2130 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void FUN_1425f2130(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace f4m_1425f2130

// @f4 0x1425f2170
namespace f4m_1425f2170 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void FUN_1425f2170(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace f4m_1425f2170

// @f4 0x1425f21c0
namespace f4m_1425f21c0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425f21c0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f21c0

// @f4 0x1425f21f0
namespace f4m_1425f21f0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425f21f0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f21f0

// @f4 0x1425f2220
namespace f4m_1425f2220 {
struct RefCounted {
  virtual void Unknown00();
  virtual void Unknown08();
};

struct Holder {
  void *unk00;
  RefCounted *object;
};

void FUN_1425f2220(Holder *holder) {
  RefCounted *object = holder->object;
  if (object) {
    long *count =
        reinterpret_cast<long *>(reinterpret_cast<char *>(object) + 0xc);
    if (_InterlockedDecrement(count) == 0) {
      object->Unknown08();
    }
  }
}
}   // namespace f4m_1425f2220

// @f4 0x1425f2240
namespace f4m_1425f2240 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void FUN_142643740(void* object);

namespace bnet
{

class IHeap
{
public:
    virtual ~IHeap() {}
};

}

struct Member
{
    ~Member()
    {
        FUN_142643740(this);
    }
};

struct Object
{
    bnet::IHeap unknown000;
    Member unknown008;
};

void FUN_1425f2240(Object* object)
{
    object->~Object();
}
}   // namespace f4m_1425f2240

// @f4 0x1425f2270
namespace f4m_1425f2270 {
void FUN_1425f24f0();
void FUN_1429372a8(void*, int, int, void (*)());

void FUN_1425f2270(void* apArg1)
{
    FUN_1429372a8(apArg1, 0xa68, 0x14, FUN_1425f24f0);
}
}   // namespace f4m_1425f2270

// @f4 0x1425f2290
namespace f4m_1425f2290 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304caf8[];
}

void FUN_1425f2290(void* self)
{
    *(void**)self = DAT_14304caf8;
}
}   // namespace f4m_1425f2290

// @f4 0x1425f22a0
namespace f4m_1425f22a0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304cb18[];
}

void FUN_1425f22a0(void* self)
{
    *(void**)self = DAT_14304cb18;
}
}   // namespace f4m_1425f22a0

// @f4 0x1425f22b0
namespace f4m_1425f22b0 {
// FUN_1425f22b0: destructor of bnet::Network.
// src: RTTI ??_R0?AVNetwork@bnet@@@8 0x1438b66b0 (vtables bound in the symbol map)

extern void (*DAT_1465a34c0)(void*);

void FUN_1425f4c10(void* pObj);
void FUN_1425ddfc0(void* pCriticalSection);
void FUN_1425f24f0(void* pItem);
void FUN_1425afd50(void* pItem);
void FUN_1425f2650(void* pItem);
void FUN_1425f1bc0(void* pObj);
void FUN_1429372a8(void* pArray, size_t uiSize, int iCount, void (*pDtor)(void*));

struct Holder_1425f1c60
{
    uint8_t data[0xa0];
    ~Holder_1425f1c60();
};

struct HolderOwner : Holder_1425f1c60
{
    ~HolderOwner() { FUN_1425f4c10(this); }
};

struct CriticalSectionBox
{
    CRITICAL_SECTION cs;
    ~CriticalSectionBox() { FUN_1425ddfc0(this); }
};

struct RefCountedObject
{
    virtual void Unk0();
    virtual void DeleteThis();
    uint32_t uiUnk08;
    long lRefCount;

    long DecRefCount()
    {
        long lNew = _InterlockedDecrement(&lRefCount);
        if (lNew == 0)
            DeleteThis();
        return lNew;
    }
};

struct RefPtr
{
    void* pObject;
    RefCountedObject* p;
    ~RefPtr()
    {
        if (p)
            p->DecRefCount();
    }
};

struct CallbackSlot
{
    void* pArg;
    void (*pFunc)(void*);
    ~CallbackSlot()
    {
        if (pFunc)
            pFunc(pArg);
        pArg = 0;
    }
};

struct PtrVector
{
    void* pBegin;
    void* pEnd;
    void* pCap;
    uint64_t uiUnk30;
    ~PtrVector()
    {
        if (pBegin != pEnd)
            pEnd = pBegin;
        uiUnk30 = 0;
        if (pBegin) {
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
};

struct WsaGuard
{
    uint8_t bInitialized;
    ~WsaGuard()
    {
        if (bInitialized) {
            WSACleanup();
            bInitialized = 0;
        }
    }
};

struct Flag448
{
    uint64_t uiValue;
    uint8_t bFlag;
    ~Flag448()
    {
        if (bFlag)
            bFlag = 0;
    }
};

namespace bnet
{
    namespace _impl
    {
        template <class T> struct OneToManyObserver
        {
            virtual ~OneToManyObserver();
            uint8_t data[0x178];
        };
    }
    class ConfigurationEntry;
    class Job;
    class BaseCallback;
    template <class T> class UniquePtr { };

    struct IHeap { virtual void unk0(); ~IHeap() {} };
    struct FreeLessHeap : IHeap { virtual ~FreeLessHeap(); uint8_t data[0x20]; };

    struct HeapOwner : IHeap
    {
        FreeLessHeap m_heap;
    };

    template <class T> struct IDispenser { virtual void unk0(); ~IDispenser() {} };
    struct IHttpConnectionProvider { virtual void unk0(); ~IHttpConnectionProvider() {} };
    struct IJobCollection { virtual void unk0(); ~IJobCollection() {} };

    template <class T> struct IProducerConsumerQueue
    {
        virtual void unk0();
        uint64_t uiUnk08;
        ~IProducerConsumerQueue() {}
    };

    struct JobSlots
    {
        uint8_t data[0x80];
        ~JobSlots() { FUN_1429372a8(data, 0x40, 2, FUN_1425afd50); }
    };

    struct CallbackSlots
    {
        uint8_t data[0x80];
        ~CallbackSlots() { FUN_1429372a8(data, 0x40, 2, FUN_1425f2650); }
    };

    struct JobQueue : IProducerConsumerQueue<UniquePtr<Job> >
    {
        JobSlots m_slots;
        uint64_t uiUnk90;
    };

    struct CallbackQueue : IProducerConsumerQueue<UniquePtr<BaseCallback> >
    {
        CallbackSlots m_slots;
    };

    struct ItemArray
    {
        uint8_t data[0xd020];
        ~ItemArray() { FUN_1429372a8(data, 0xa68, 20, FUN_1425f24f0); }
    };

    struct UnkD558
    {
        uint8_t data[0xd058];
        ~UnkD558() { FUN_1425f1bc0(this); }
    };

    // The observer of the configuration.
    struct ConfigurationObserver
    {
        _impl::OneToManyObserver<ConfigurationEntry> m_base;
        ~ConfigurationObserver() {}
    };

    struct Network : IDispenser<Job>, IHttpConnectionProvider, IJobCollection
    {
        ~Network();
        PtrVector m_vec;                          // 0x18
        uint8_t unk38[0x348];                     // 0x38
        CriticalSectionBox m_cs380;               // 0x380
        WsaGuard m_wsa;                           // 0x3a8
        uint8_t pad3a9[7];
        CallbackQueue m_callbackQueue;            // 0x3b0
        Flag448 m_flag448;                        // 0x448
        JobQueue m_jobQueue;                      // 0x450
        CriticalSectionBox m_cs4e8;               // 0x4e8
        ItemArray m_items;                        // 0x510
        uint8_t unkD530[0x28];
        UnkD558 m_unkD558;                        // 0xd558
        CallbackSlot m_callback;                  // 0x1a5b0
        uint8_t unk1a5c0[0x10];
        HolderOwner m_holder;                     // 0x1a5d0
        HeapOwner m_heap;                         // 0x1a670
        ConfigurationObserver m_observer; // 0x1a6a0
        RefPtr m_ref;                             // 0x1a828
        uint8_t unk1a830[0xf0];
        CriticalSectionBox m_cs1a920;             // 0x1a920
    };
    Network::~Network() { FUN_1425f4c10(&m_holder); }
}
}   // namespace f4m_1425f22b0

// @f4 0x1425f24b0
namespace f4m_1425f24b0 {
void FUN_1425f24f0();
void FUN_1429372a8(void*, int, int, void (*)());

void FUN_1425f24b0(void* apArg1)
{
    FUN_1429372a8(apArg1, 0xa68, 0x14, FUN_1425f24f0);
}
}   // namespace f4m_1425f24b0

// @f4 0x1425f24d0
namespace f4m_1425f24d0 {
extern "C" __declspec(dllimport) int __stdcall WSACleanup();

// Keeps Winsock started for the lifetime of the network object.
struct WinsockSession {
    bool started;  // 00

    void FUN_1425f24d0();
};

// Shuts Winsock down again if it was started.
void WinsockSession::FUN_1425f24d0()
{
    if (started) {
        WSACleanup();
        started = false;
    }
}
}   // namespace f4m_1425f24d0

// @f4 0x1425f24f0
namespace f4m_1425f24f0 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_1425f24f0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x108];
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint8_t unk138[0x110];
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
};

extern "C" void FUN_1425f24f0(FUN_1425f24f0_Struct* self)
{
    uint64_t* p248 = &self->unk248;
    if (*p248 != 0) {
        DAT_1465a34c0(reinterpret_cast<void*>(*p248));
        self->unk248 = 0;
        self->unk250 = 0;
        self->unk258 = 0;
    }
    uint64_t* p120 = &self->unk120;
    if (*p120 != 0) {
        DAT_1465a34c0(reinterpret_cast<void*>(*p120));
        self->unk120 = 0;
        self->unk128 = 0;
        self->unk130 = 0;
    }
    uint64_t* p00 = &self->unk00;
    if (*p00 != 0) {
        DAT_1465a34c0(reinterpret_cast<void*>(*p00));
        self->unk00 = 0;
        self->unk08 = 0;
        self->unk10 = 0;
    }
}
}   // namespace f4m_1425f24f0

// @f4 0x1425f2580
namespace f4m_1425f2580 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1425f25c0(void*);

void FUN_1425f2580(Object* apArg1)
{
    FUN_1425f25c0(&apArg1->m10);
}
}   // namespace f4m_1425f2580

// @f4 0x1425f2590
namespace f4m_1425f2590 {
extern void FUN_1425f4c10(void*);

struct Holder_1425f1c60 {
    ~Holder_1425f1c60();
};

struct FUN_1425f2590 : Holder_1425f1c60 {
    ~FUN_1425f2590();
};

FUN_1425f2590::~FUN_1425f2590()
{
    FUN_1425f4c10(this);
}
}   // namespace f4m_1425f2590

// @f4 0x1425f25c0
namespace f4m_1425f25c0 {
// FUN_1425f25c0 is the compiler's destructor for the small-value pair that FUN_1425f1980 builds on
// its stack (FUN_1425f1a20 constructs it, this frees it).  src: reasoned name (caller/copy constructors)
//
// Each member is a small vector: begin/end/capacityEnd pointers for a heap block, a 64-bit element
// count, and an inline buffer that is used while begin == end.  The destructor drops the heap block
// through the engine's global block free.  src: reasoned name (the copy routines' inline/heap test)
extern void (*DAT_1465a34c0)(void*);

struct Vec8 {
    void* begin;
    void* end;
    void* cap;
    uint64_t count;
    uint64_t items[4];

    ~Vec8() {
        if (begin != end)
            end = begin;
        count = 0;
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct Vec4 {
    void* begin;
    void* end;
    void* cap;
    uint64_t count;
    uint32_t items[8];

    ~Vec4() {
        if (begin != end)
            end = begin;
        count = 0;
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct SmallVecPair {
    Vec8 a;
    Vec4 b;
    ~SmallVecPair();
};

SmallVecPair::~SmallVecPair()
{
}
}   // namespace f4m_1425f25c0

// @f4 0x1425f2640
namespace f4m_1425f2640 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304caa8[];
}

void FUN_1425f2640(void* self)
{
    *(void**)self = DAT_14304caa8;
}
}   // namespace f4m_1425f2640

// @f4 0x1425f2650
namespace f4m_1425f2650 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void FUN_1425f6e00(Object* obj);
void FUN_1425ddfc0(Object* obj);

void FUN_1425f2650(Object* obj)
{
    FUN_1425f6e00(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    FUN_1425ddfc0(obj);
}
}   // namespace f4m_1425f2650

// @f4 0x1425f2680
namespace f4m_1425f2680 {
// src: reasoned name unknown; kept as the placeholder.
// Assignment of a small-buffer array of 32-bit values: the heap part is copied by FUN_1425f28a0, and when the source
// keeps its values inline those are copied element by element.

struct SmallArray1425f2680
{
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;
    size_t count;
    uint32_t local[1];

    void FUN_1425f28a0(const SmallArray1425f2680& other);
    SmallArray1425f2680& FUN_1425f2680(const SmallArray1425f2680& other);
};

SmallArray1425f2680& SmallArray1425f2680::FUN_1425f2680(const SmallArray1425f2680& other)
{
    if (first != last)
        last = first;
    count = 0;
    FUN_1425f28a0(other);
    if (other.first == other.last)
    {
        for (size_t i = 0; i < other.count; ++i)
            new (&local[i]) uint32_t(other.local[i]);
    }
    count = other.count;
    return *this;
}
}   // namespace f4m_1425f2680

// @f4 0x1425f2700
namespace f4m_1425f2700 {
// Element block that lives inside the owning object.
struct InlineArray {
    void* data;           // 0x00
    void* storage;        // 0x08
    uint32_t capacity;    // 0x10
    uint32_t unused;      // 0x14
    uint64_t count;       // 0x18
    uint64_t items[1];    // 0x20
};

void FUN_1425f29d0(InlineArray* self, const InlineArray* src);

InlineArray* FUN_1425f2700(InlineArray* self, const InlineArray* src)
{
    if (self->data != self->storage)
        self->storage = self->data;
    self->count = 0;
    FUN_1425f29d0(self, src);
    if (src->data == src->storage) {
        for (uint64_t i = 0; i < src->count; ++i)
            new (&self->items[i]) uint64_t(src->items[i]);
    }
    self->count = src->count;
    return self;
}
}   // namespace f4m_1425f2700

// @f4 0x1425f2780
namespace f4m_1425f2780 {
struct CallbackOwnedPointer1425f2780 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425f2780* MoveCallbackOwnedPointer_1425f2780(CallbackOwnedPointer1425f2780* destination, CallbackOwnedPointer1425f2780* source)
{
    const CallbackOwnedPointer1425f2780::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425f2780::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425f2780::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425f2780

// @f4 0x1425f2800
namespace f4m_1425f2800 {
struct Foo { int x; };

typedef std::shared_ptr<Foo> FooPtr;

FooPtr& FUN_1425f2800(FooPtr& left, FooPtr&& right)
{
    left = std::move(right);
    return left;
}
}   // namespace f4m_1425f2800

// @f4 0x1425f28a0
namespace f4m_1425f28a0 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

extern void* (*DAT_1465a34b8)(unsigned long long a_size);
extern void (*DAT_1465a34c0)(void* a_ptr);

template <>
inline void bnet::_impl::StdAllocator<int>::deallocate(int* ptr, size_t)
{
    DAT_1465a34c0(ptr);
}

typedef std::vector<int, bnet::_impl::StdAllocator<int> > IntVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<int> > IntAlloc;

int* FUN_1425eee10(int* first, int* last, int* dest);
int* FUN_1425ef930(int* first, int* last, int* dest, IntAlloc& al,
                             std::_Scalar_ptr_iterator_tag tag);

inline int* _Uninit_copy(int* first, int* last, int* dest, IntAlloc& al,
                                   std::_Scalar_ptr_iterator_tag tag)
{
    return FUN_1425ef930(first, last, dest, al, tag);
}

struct IntVectorAssign : IntVec
{
    bool FUN_1425f5fe0(size_t count);
    IntVectorAssign& FUN_1425f28a0(const IntVectorAssign& _Right);
};

IntVectorAssign& IntVectorAssign::FUN_1425f28a0(const IntVectorAssign& _Right)
{
    if (this != &_Right)
    {
        if (_Right.empty())
        {
            clear();
        }
        else if (_Right.size() <= size())
        {
            std::_Copy_impl(_Right._Myfirst, _Right._Mylast, this->_Myfirst, std::_Ptr_cat(_Right._Myfirst, this->_Myfirst));
            this->_Mylast = this->_Myfirst + _Right.size();
        }
        else if (_Right.size() <= capacity())
        {
            int* _Ptr = _Right._Myfirst + size();
            FUN_1425eee10(_Right._Myfirst, _Ptr, this->_Myfirst);
            _Alty _Alval(this->_Getal());
            this->_Mylast = _Uninit_copy(_Ptr, _Right._Mylast, this->_Mylast, _Alval, std::_Scalar_ptr_iterator_tag());
        }
        else
        {
            if (this->_Myfirst != 0)
            {
                _Alty _Alval(this->_Getal());
                _Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
            }
            if (FUN_1425f5fe0(_Right.size()))
            {
                _Alty _Alval(this->_Getal());
                try
                {
                    this->_Mylast = _Uninit_copy(_Right._Myfirst, _Right._Mylast, this->_Myfirst, _Alval, std::_Scalar_ptr_iterator_tag());
                }
                catch (...)
                {
                    _Tidy();
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace f4m_1425f28a0

// @f4 0x1425f29d0
namespace f4m_1425f29d0 {
extern "C" {
    extern void (*DAT_1465a34c0)(void*);
}

typedef struct BnetPtrTag {} BnetPtrTag;
typedef struct BnetPtrAlloc {} BnetPtrAlloc;
struct BnetPtrVector;

extern "C" void** FUN_1425eee90(void**, void**, void**) throw(...);
extern "C" void** FUN_1425ef990(void**, void**, void**, const BnetPtrAlloc&, BnetPtrTag) throw(...);
extern "C" bool FUN_1425f6050(BnetPtrVector*, size_t) throw(...);
extern "C" void FUN_1425f6eb0(BnetPtrVector*) throw();

inline void** copy_impl(void** _First, void** _Last, void** _Dest) {
    ptrdiff_t _Count = _Last - _First;
    memmove(_Dest, _First, _Count * sizeof(void*));
    return _Dest + _Count;
}

typedef struct BnetPtrVector {
    void** _Myfirst;
    void** _Mylast;
    void** _Myend;

    BnetPtrAlloc _Getal() const {
        return BnetPtrAlloc();
    }

    size_t size() const {
        return (size_t)(_Mylast - _Myfirst);
    }

    size_t capacity() const {
        return (size_t)(_Myend - _Myfirst);
    }

    bool empty() const {
        return _Myfirst == _Mylast;
    }

    void clear() {
        _Mylast = _Myfirst;
    }
} BnetPtrVector;

// src: reasoned (std::vector<void*, bnet::_impl::StdAllocator<void*>>::operator= via "vector<T> too long" in FUN_1425f6050 and DAT_1465a34c0)
BnetPtrVector& FUN_1425f29d0(BnetPtrVector* self, const BnetPtrVector& _Right) {
    if (self != &_Right) {
        if (_Right.empty()) {
            self->clear();
        } else {
            size_t rsize = _Right.size();
            if (rsize <= self->size()) {
                copy_impl(_Right._Myfirst, _Right._Mylast, self->_Myfirst);
                self->_Mylast = self->_Myfirst + _Right.size();
            } else if (rsize <= self->capacity()) {
                void** _Ptr = _Right._Myfirst + self->size();
                FUN_1425eee90(_Right._Myfirst, _Ptr, self->_Myfirst);
                self->_Mylast = FUN_1425ef990(_Ptr, _Right._Mylast, self->_Mylast, self->_Getal(), BnetPtrTag());
            } else {
                if (self->_Myfirst != 0) {
                    DAT_1465a34c0(self->_Myfirst);
                }
                if (FUN_1425f6050(self, _Right.size())) {
                    try {
                        self->_Mylast = FUN_1425ef990(_Right._Myfirst, _Right._Mylast, self->_Myfirst, self->_Getal(), BnetPtrTag());
                    } catch (...) {
                        FUN_1425f6eb0(self);
                        throw;
                    }
                }
            }
        }
    }
    return *self;
}
}   // namespace f4m_1425f29d0
