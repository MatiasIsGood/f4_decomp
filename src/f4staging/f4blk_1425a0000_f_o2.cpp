// src/f4staging/f4blk_1425a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x1425af060
namespace f4m_1425af060 {
struct ResumeFlowCallback;
class ResumeFlow {
public:
    ResumeFlow(void* session, const uint64_t& id, const ResumeFlowCallback& callback);
};
extern void* (*DAT_1465a34b8)(size_t);

// src: reasoned from the ResumeFlow constructor and allocator
ResumeFlow* CreateResumeFlow(void* session, const uint64_t& id, const ResumeFlowCallback& callback) {
    void* storage = DAT_1465a34b8(0x170);
    return new (storage) ResumeFlow(session, id, callback);
}
}   // namespace f4m_1425af060

// @f4 0x1425af0d0
namespace f4m_1425af0d0 {
// Bethesda.net client: allocates a bnet::SuspendFlow job (constructor bound by its decorated name) with the
// bnet allocation hook. Real name unknown.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook

struct Arg3;

namespace bnet
{
    class SuspendFlow
    {
    public:
        SuspendFlow(void* apOwner, void** appResult, Arg3* apArg);

        char unk00[0x170];
    };
}

bnet::SuspendFlow* FUN_1425af0d0(void* apOwner, void** appResult, Arg3* apArg)
{
    return new (DAT_1465a34b8(sizeof(bnet::SuspendFlow))) bnet::SuspendFlow(apOwner, appResult, apArg);
}
}   // namespace f4m_1425af0d0

// @f4 0x1425af140
namespace f4m_1425af140 {
void FUN_1425af140(void* self) {
    if (self != nullptr) {
        void* func_ptr = *(void**)((uint8_t*)self + 0x8);
        if (func_ptr != nullptr) {
            void* first_arg = *(void**)self;
            ((void (*)(void*))func_ptr)(first_arg);
        }
        *(void**)self = nullptr;
    }
}
}   // namespace f4m_1425af140

// @f4 0x1425af180
namespace f4m_1425af180 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace {

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace

UniquePtr<void> FUN_1425af180(UniquePtr<void>&& ptr, void (*newDeleter)(void*)) {
    return UniquePtr<void>(UniquePtr<void>(ptr.Release(), newDeleter));
}
}   // namespace f4m_1425af180

// @f4 0x1425af1b0
namespace f4m_1425af1b0 {
extern const char DAT_1425aee50[];
void FUN_1425af180(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425af1b0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425af180(self, input, DAT_1425aee50, key, 0);
    return self;
}
}   // namespace f4m_1425af1b0

// @f4 0x1425af1e0
namespace f4m_1425af1e0 {
struct Element_1425af1e0 {
    void* ptr;
    void (*fn)(void*);
};

extern "C" void FUN_1425af1e0(Element_1425af1e0* begin, Element_1425af1e0* end)
{
    if (begin == end) {
        return;
    }
    Element_1425af1e0* it = begin;
    do {
        if (it != nullptr) {
            void (*fn)(void*) = it->fn;
            if (fn != nullptr) {
                fn(it->ptr);
            }
            it->ptr = nullptr;
        }
        ++it;
    } while (it != end);
}
}   // namespace f4m_1425af1e0

// @f4 0x1425af230
namespace f4m_1425af230 {
struct Element_1425af1e0 {
    void* ptr;
    void (*fn)(void*);
};

extern "C" void FUN_1425af230(Element_1425af1e0* begin, Element_1425af1e0* end)
{
    if (begin == end) {
        return;
    }
    Element_1425af1e0* it = begin;
    do {
        if (it != nullptr) {
            void (*fn)(void*) = it->fn;
            if (fn != nullptr) {
                fn(it->ptr);
            }
            it->ptr = nullptr;
        }
        ++it;
    } while (it != end);
}
}   // namespace f4m_1425af230

// @f4 0x1425af2a0
namespace f4m_1425af2a0 {
// A pointer together with the function that releases it.
struct OwnedPointer
{
    void* pointer;
    void (*release)(void* pointer);
};

// Releases the held pointer, if a release function is set, and clears it.
void FUN_1425af2a0(void* unused1, void* unused2, OwnedPointer* owned)
{
    if (owned)
    {
        if (owned->release)
            owned->release(owned->pointer);
        owned->pointer = NULL;
    }
}
}   // namespace f4m_1425af2a0

// @f4 0x1425af2f0
namespace f4m_1425af2f0 {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void FUN_1425af2f0(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace f4m_1425af2f0

// @f4 0x1425af320
namespace f4m_1425af320 {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void FUN_1425af320(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace f4m_1425af320

// @f4 0x1425af5e0
namespace f4m_1425af5e0 {

struct CallbackOwnedPointer {
    CallbackOwnedPointer() : pointer(0), release(0) {}
    ~CallbackOwnedPointer()
    {
        if (release)
            release(pointer);
    }

    // takes the other pointer and lets go of the old one through it
    void Take(CallbackOwnedPointer&& r)
    {
        void (*f)(void*) = release;
        release = r.release;
        r.release = f;
        void* p = pointer;
        pointer = r.pointer;
        r.pointer = p;
        if (r.release)
            r.release(r.pointer);
        r.pointer = 0;
    }

    void* pointer;
    void (*release)(void*);
};

struct Owner {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual CallbackOwnedPointer take() = 0;
};

struct Holder {
    __forceinline Holder(Owner* src)
    {
        if (src) {
            owned.Take(src->take());
            static_cast<int64_t*>(owned.pointer)[1] = -2;
        }
    }

    CallbackOwnedPointer owned;
};

Holder* FUN_1425af5e0(Holder* dst, Owner* src)
{
    dst->Holder::Holder(src);
    return dst;
}

}   // namespace f4m_1425af5e0

// @f4 0x1425af690
namespace f4m_1425af690 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// src: reasoned name 0x1425af850

namespace bnet {
class Job;

template <typename T>
class UniquePtr {
};

template <typename T>
class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}

struct _FUN_1425afd50 {
    uint8_t pad[0x40];
    ~_FUN_1425afd50();
};

class JobQueueImpl : public bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> {
public:
    uint64_t pad_08;
    _FUN_1425afd50 m_buffers[2];
};

class _FUN_1425ec3a0 {
public:
    uint8_t pad[0xe8];
    ~_FUN_1425ec3a0();
};

// the worker with nothing of its own to destroy
class JobWorker : public _FUN_1425ec3a0 {
public:
    ~JobWorker() {}
};

class JobQueueHolder_1425af690 : public JobWorker {
public:
    JobQueueImpl m_queue;

    ~JobQueueHolder_1425af690();
};

JobQueueHolder_1425af690::~JobQueueHolder_1425af690()
{
}
}   // namespace f4m_1425af690

// @f4 0x1425af6f0
namespace f4m_1425af6f0 {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*DAT_1465a34c0)(void*);

// Releases the owned block and clears the three pointers.
void FUN_1425af6f0(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_1425af6f0

// @f4 0x1425af720
namespace f4m_1425af720 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425af720(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425af720

// @f4 0x1425af750
namespace f4m_1425af750 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425af750(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425af750

// @f4 0x1425af780
namespace f4m_1425af780 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425af780(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425af780

// @f4 0x1425af7b0
namespace f4m_1425af7b0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425af7b0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425af7b0

// @f4 0x1425af7e0
namespace f4m_1425af7e0 {
extern void (*DAT_1465a34c0)(void* buffer);

struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;
};

void FUN_1425af7e0(Buffer* buffer)
{
    if (buffer->begin)
    {
        DAT_1465a34c0(buffer->begin);
        buffer->begin = 0;
        buffer->end = 0;
        buffer->capacityEnd = 0;
    }
}
}   // namespace f4m_1425af7e0

// @f4 0x1425af810
namespace f4m_1425af810 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143043068[];
}

void FUN_1425af810(void* self)
{
    *(void**)self = DAT_143043068;
}
}   // namespace f4m_1425af810

// @f4 0x1425af820
namespace f4m_1425af820 {
struct ArrayBuffer
{
    void* data;
    uint64_t size;
    uint64_t capacity;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_1425af820(ArrayBuffer* buffer)
{
    if (buffer->data != NULL)
    {
        DAT_1465a34c0(buffer->data);
        buffer->data = NULL;
        buffer->size = 0;
        buffer->capacity = 0;
    }
}
}   // namespace f4m_1425af820

// @f4 0x1425af850
namespace f4m_1425af850 {
// src: reasoned name 0x1425af850

namespace bnet {
class Job;

template <typename T>
class UniquePtr {
};

template <typename T>
class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}

struct _FUN_1425afd50 {
    uint8_t pad[0x40];
    ~_FUN_1425afd50();
};

class JobQueueImpl : public bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> {
public:
    uint64_t pad_08;
    _FUN_1425afd50 m_buffers[2];
};

class _FUN_1425ec3a0 {
public:
    uint8_t pad[0xe8];
    ~_FUN_1425ec3a0();
};

// the worker with nothing of its own to destroy
class JobWorker : public _FUN_1425ec3a0 {
public:
    ~JobWorker() {}
};

class JobQueueHolder_1425af850 : public JobWorker {
public:
    JobQueueImpl m_queue;

    ~JobQueueHolder_1425af850();
};

JobQueueHolder_1425af850::~JobQueueHolder_1425af850()
{
}
}   // namespace f4m_1425af850

// @f4 0x1425af8b0
namespace f4m_1425af8b0 {
extern char DAT_143043068[];
extern void FUN_1425afd50(void* element);
extern void FUN_1429372a8(void* array, unsigned __int64 elementSize, int count, void (*destroy)(void*));
struct QueueElement_1425af8b0 { unsigned __int64 fields[8]; };
struct QueueBase_1425af8b0 { void* vtable; unsigned __int64 field08; ~QueueBase_1425af8b0() { vtable = DAT_143043068; } };
class FUN_1425af8b0 : public QueueBase_1425af8b0 { public: QueueElement_1425af8b0 elements[2]; ~FUN_1425af8b0(); };
FUN_1425af8b0::~FUN_1425af8b0() {
 FUN_1429372a8(elements, sizeof(QueueElement_1425af8b0), 2, FUN_1425afd50);
}
}   // namespace f4m_1425af8b0

// @f4 0x1425af8f0
namespace f4m_1425af8f0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425af8f0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425af8f0

// @f4 0x1425af930
namespace f4m_1425af930 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425af930(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425af930

// @f4 0x1425af980
namespace f4m_1425af980 {
void FUN_1425ec3a0();

void FUN_1425af980(void)
{
    FUN_1425ec3a0();
    return;
}
}   // namespace f4m_1425af980

// @f4 0x1425af990
namespace f4m_1425af990 {
void FUN_1425b0d40();

void FUN_1425af990(void)
{
    FUN_1425b0d40();
    return;
}
}   // namespace f4m_1425af990

// @f4 0x1425af9a0
namespace f4m_1425af9a0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425af9a0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425af9a0

// @f4 0x1425af9d0
namespace f4m_1425af9d0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425af9d0(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425af9d0

// @f4 0x1425af9e0
namespace f4m_1425af9e0 {
extern "C" void* DAT_1465a34c0;
extern "C" void FUN_1425e6db0(void* self);

extern "C" void FUN_1425af9e0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x20);
    if (ptr != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(ptr);
        *reinterpret_cast<void**>(p + 0x20) = nullptr;
        *reinterpret_cast<void**>(p + 0x28) = nullptr;
        *reinterpret_cast<void**>(p + 0x30) = nullptr;
    }
    FUN_1425e6db0(self);
}
}   // namespace f4m_1425af9e0

// @f4 0x1425afa20
namespace f4m_1425afa20 {
extern "C" {
extern const unsigned char DAT_143043068[];
typedef void (*ReleaseFn)(void*);
extern ReleaseFn DAT_1465a34c0;
void FUN_1425ec3a0(void*);
}

namespace FUN_1425afd50_Slot {
struct Slot {
    unsigned char data[0x40];
    ~Slot();
};
}

struct CompositeBase {
    unsigned char pad[0xe8];
    ~CompositeBase() { FUN_1425ec3a0(this); }
};

struct QueueVft {
    const unsigned char* vftable;
    ~QueueVft() { vftable = DAT_143043068; }
};

struct QueueBody : QueueVft {
    unsigned __int64 unk08;
    FUN_1425afd50_Slot::Slot jobs[2];
    ~QueueBody() {}
};

struct UserQueueT : CompositeBase {
    QueueBody queue;
    ~UserQueueT() {}
};

struct SmartRef {
    void* ptr;
    void* unk08;
    void* unk10;
    ~SmartRef()
    {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            unk08 = 0;
            unk10 = 0;
        }
    }
};

namespace FUN_1425e6db0_Base {
struct HasherBase {
    ~HasherBase();
};
}

struct HasherT : FUN_1425e6db0_Base::HasherBase {
    unsigned char unk00[0x20];
    SmartRef ptr;
    unsigned char unk38[0x1400];
};

namespace FUN_1425ed7e0_Thread {
struct ThreadT {
    unsigned char unk00[0x660];
    ~ThreadT();
};
}

namespace FUN_1425f22b0_Network {
struct NetworkT {
    ~NetworkT();
};
}

namespace bnet {
struct InternalBNet : FUN_1425f22b0_Network::NetworkT {
    unsigned char unk00000[0x1a950];
    UserQueueT queueA;
    FUN_1425ed7e0_Thread::ThreadT thread;
    SmartRef handleA;
    unsigned char gapA[0x10];
    SmartRef handleB;
    unsigned char gapB[0x50];
    HasherT hasher;
    UserQueueT queueB;
    unsigned char gapC[0x8];
    SmartRef handleC;
    unsigned char gapD[0x50];
    SmartRef handleD;
    ~InternalBNet();
};
}

// src: PDB 1.10.155
bnet::InternalBNet::~InternalBNet()
{
}
}   // namespace f4m_1425afa20

// @f4 0x1425afbb0
namespace f4m_1425afbb0 {
// src: reasoned name 0x1425afbb0

namespace bnet {
class Job;

template <typename T>
class UniquePtr {
};

template <typename T>
class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}

struct _FUN_1425afd50 {
    uint8_t pad[0x40];
    ~_FUN_1425afd50();
};

class JobQueueImpl : public bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> {
public:
    uint64_t pad_08;
    _FUN_1425afd50 m_buffers[2];
};

class _FUN_1425ec3a0 {
public:
    uint8_t pad[0xe8];
    ~_FUN_1425ec3a0();
};

// the worker with nothing of its own to destroy
class JobWorker : public _FUN_1425ec3a0 {
public:
    ~JobWorker() {}
};

class JobQueueHolder_1425afbb0 : public JobWorker {
public:
    JobQueueImpl m_queue;

    ~JobQueueHolder_1425afbb0();
};

JobQueueHolder_1425afbb0::~JobQueueHolder_1425afbb0()
{
}
}   // namespace f4m_1425afbb0

// @f4 0x1425afc10
namespace f4m_1425afc10 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425afc10(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425afc10

// @f4 0x1425afc50
namespace f4m_1425afc50 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425afc50(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425afc50

// @f4 0x1425afc90
namespace f4m_1425afc90 {
// src: reasoned name 0x1425afc90

namespace bnet {
class Job;

template <typename T>
class UniquePtr {
};

template <typename T>
class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}

struct _FUN_1425afd50 {
    uint8_t pad[0x40];
    ~_FUN_1425afd50();
};

class JobQueueImpl : public bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> {
public:
    uint64_t pad_08;
    _FUN_1425afd50 m_buffers[2];
};

class _FUN_1425ec3a0 {
public:
    uint8_t pad[0xe8];
    ~_FUN_1425ec3a0();
};

// the worker with nothing of its own to destroy
class JobWorker : public _FUN_1425ec3a0 {
public:
    ~JobWorker() {}
};

class JobQueueHolder_1425afc90 : public JobWorker {
public:
    JobQueueImpl m_queue;

    ~JobQueueHolder_1425afc90();
};

JobQueueHolder_1425afc90::~JobQueueHolder_1425afc90()
{
}
}   // namespace f4m_1425afc90

// @f4 0x1425afcf0
namespace f4m_1425afcf0 {
extern "C" void FUN_1425ec3a0(void*);
extern "C" const unsigned char DAT_143043068[];

namespace FUN_1425afd50 {
struct JobSlot {
    unsigned char data[0x40];
    ~JobSlot();
};
}

struct Base {
    unsigned char pad[0xe8];
    ~Base() { FUN_1425ec3a0(this); }
};

struct VftBase {
    const unsigned char* vftable;
    ~VftBase() { vftable = DAT_143043068; }
};

struct JobQueue : VftBase {
    unsigned __int64 unk08;
    FUN_1425afd50::JobSlot jobs[2];
    ~JobQueue() {}
};

struct UserQueue : Base {
    JobQueue queue;
    ~UserQueue() {}
};

// src: PDB 1.10.155 bnet::UserQueue::~UserQueue
void FUN_1425afcf0(UserQueue* self)
{
    self->~UserQueue();
}
}   // namespace f4m_1425afcf0

// @f4 0x1425afd50
namespace f4m_1425afd50 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void FUN_1425b0d40(Object* obj);
void FUN_1425ddfc0(Object* obj);

void FUN_1425afd50(Object* obj)
{
    FUN_1425b0d40(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    FUN_1425ddfc0(obj);
}
}   // namespace f4m_1425afd50

// @f4 0x1425afd70
namespace f4m_1425afd70 {
struct CallbackOwnedPointer1425afd70 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425afd70* MoveCallbackOwnedPointer_1425afd70(CallbackOwnedPointer1425afd70* destination, CallbackOwnedPointer1425afd70* source)
{
    const CallbackOwnedPointer1425afd70::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425afd70::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425afd70::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425afd70

// @f4 0x1425afde0
namespace f4m_1425afde0 {
struct CallbackOwnedPointer1425afde0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425afde0* MoveCallbackOwnedPointer_1425afde0(CallbackOwnedPointer1425afde0* destination, CallbackOwnedPointer1425afde0* source)
{
    const CallbackOwnedPointer1425afde0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425afde0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425afde0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425afde0

// @f4 0x1425afe90
namespace f4m_1425afe90 {
void FreeDefaultAlignedAllocation(void* memory);

class Callback_1425afe90
{
public:
    void* FUN_1425afe90(uint32_t flags);

    void* context;                  // 0x00
    void (*destroy)(void*);         // 0x08
};

void* Callback_1425afe90::FUN_1425afe90(uint32_t flags)
{
    if (destroy)
        destroy(context);
    context = 0;
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace f4m_1425afe90

// @f4 0x1425afed0
namespace f4m_1425afed0 {
extern const void* const DAT_143038348[];
void FUN_140003110(void* storage);

// src: RTTI bnetEmptyTerminationCB; REASONED destroys the object and conditionally releases its storage.
void* DeletebnetEmptyTerminationCB(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_1425afed0

// @f4 0x1425aff00
namespace f4m_1425aff00 {
void FUN_1425afa20(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425aff00(void* apArg1, int apArg2)
{
    FUN_1425afa20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425aff00

// @f4 0x1425aff30
namespace f4m_1425aff30 {
namespace bnet {
class EmptyTerminationCB;

void FUN_1425aff30(EmptyTerminationCB*)
{
}
}
}   // namespace f4m_1425aff30

// @f4 0x1425aff40
namespace f4m_1425aff40 {
uint64_t FUN_1425fb4b0(uint64_t);
uint64_t FUN_1425fbac0();
uint64_t FUN_1425fbb20();
uint64_t FUN_1425eafb0();
uint64_t FUN_1425a7ee0(uint64_t);
uint64_t FUN_1425afa20(uint64_t);
extern uint64_t (*DAT_1465a34c0)(uint64_t);
class DispatchInterface1425aff40_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
typedef uint64_t (*HelperCallback1425aff40_3d)(uint64_t);

extern uint64_t DAT_1466a3978;
extern unsigned char DAT_1465a34b8[];
extern uint8_t DAT_1465a34b0;
extern uint8_t DAT_1465a31e8;

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
};

uint64_t FUN_1425aff40(ObservedLayout1* typed1)
{
    const uint64_t value61 = typed1->field0;
    if (!(value61 == 0)) {
        *reinterpret_cast<uint64_t*>(value61 + 0x8) = 0xfffffffffffffffeULL;
        const uint64_t value251 = typed1->field0;
        *reinterpret_cast<uint8_t*>(value251 + 0x10) = 1;
        *reinterpret_cast<uint64_t*>(value251 + 0x18) = 0;
        const uint64_t value401 = typed1->field0;
        const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value401);
        reinterpret_cast<DispatchInterface1425aff40_2e*>(value401)->Invoke();
        const uint64_t value491 = typed1->field8;
        if (!(value491 == 0)) {
            const uint64_t value581 = typed1->field0;
            reinterpret_cast<HelperCallback1425aff40_3d>(value491)(value581);
        }
        typed1->field0 = 0;
    }
    const uint64_t value701 = DAT_1466a3978;
    FUN_1425fb4b0(value701);
    const uint64_t value821 = DAT_1466a3978;
    if (!(value821 == 0)) {
        FUN_1425afa20(value821);
        DAT_1465a34c0(value821);
    }
    DAT_1466a3978 = 0;
    FUN_1425fbac0();
    FUN_1425fbb20();
    FUN_1425eafb0();
    const uint64_t callResult1441 = FUN_1425a7ee0(reinterpret_cast<uintptr_t>(DAT_1465a34b8));
    DAT_1465a34b0 = 0;
    DAT_1465a31e8 = 0;
    return callResult1441;
}
}   // namespace f4m_1425aff40

// @f4 0x1425afff0
namespace f4m_1425afff0 {
class EmptyTerminationCB_1425afff0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142579190
{
public:
    ~FUN_142579190();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class EmptyTerminationCB_1425afff0Ptr
{
public:
    ~EmptyTerminationCB_1425afff0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    EmptyTerminationCB_1425afff0* m_ptr;
    void (*m_deleter)(EmptyTerminationCB_1425afff0*);
};

EmptyTerminationCB_1425afff0Ptr FUN_1425aebe0(const EmptyTerminationCB_1425afff0& source);
FUN_142579190 FUN_1425af1b0(EmptyTerminationCB_1425afff0Ptr&& source);

// bnet::EmptyTerminationCB, the instance whose Clone is at 0x1425afff0.
class EmptyTerminationCB_1425afff0
{
public:
    virtual FUN_142579190 Clone() const;
};

// src: PDB 1.10.155 0x1425afff0
FUN_142579190 EmptyTerminationCB_1425afff0::Clone() const
{
    return FUN_1425af1b0(FUN_1425aebe0(*this));
}
}   // namespace f4m_1425afff0
