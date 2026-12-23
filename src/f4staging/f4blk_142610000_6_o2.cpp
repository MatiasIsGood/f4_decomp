// src/f4staging/f4blk_142610000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x142616010
namespace f4m_142616010 {
extern const char DAT_142615710[];
void FUN_142615fe0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142616010(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142615fe0(self, input, DAT_142615710, key, 0);
    return self;
}
}   // namespace f4m_142616010

// @f4 0x142616040
namespace f4m_142616040 {
namespace bnet {

class BaseTarget_142616040 {};
class DerivedSource_142616040 : public BaseTarget_142616040 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142616040> FUN_142616040(
    bnet::UniquePtr<bnet::DerivedSource_142616040>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142616040*))
{
    bnet::UniquePtr<bnet::DerivedSource_142616040> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142616040>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142616040>(static_cast<bnet::BaseTarget_142616040*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142616040

// @f4 0x142616070
namespace f4m_142616070 {
extern const char DAT_1425fbb30[];
void FUN_142616040(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142616070(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142616040(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_142616070

// @f4 0x1426165c0
namespace f4m_1426165c0 {
extern void* DAT_1430515e8[];
extern void* DAT_143051638[];
void FUN_1425f92f0(void* apThis);

void** FUN_1426165c0(void** apThis)
{
	FUN_1425f92f0(apThis);
	apThis[0] = DAT_1430515e8;
	apThis[3] = DAT_143051638;
	return apThis;
}
}   // namespace f4m_1426165c0

// @f4 0x142616b30
namespace f4m_142616b30 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_142616b30(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_142616b30

// @f4 0x142616b40
namespace f4m_142616b40 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_142616b40(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_142616b40

// @f4 0x142616b50
namespace f4m_142616b50 {
// src: reasoned name 0x142616b50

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

class JobQueueHolder_142616b50 : public JobWorker {
public:
    JobQueueImpl m_queue;

    ~JobQueueHolder_142616b50();
};

JobQueueHolder_142616b50::~JobQueueHolder_142616b50()
{
}
}   // namespace f4m_142616b50

// @f4 0x142616bb0
namespace f4m_142616bb0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142616bb0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142616bb0

// @f4 0x142616bf0
namespace f4m_142616bf0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142616bf0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142616bf0

// @f4 0x142616c30
namespace f4m_142616c30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142616c30(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142616c30

// @f4 0x142616c70
namespace f4m_142616c70 {
// Layouts follow the matched bnet::DownloadFlow destructor (submitted/0x14261b9e0) and the ChunkedUploadFlow members
// read by tried/0x1426177a0; only the members this destructor touches are named.
extern void (*DAT_1465a34c0)(void *);
namespace bnet {
class Job {
public:
  virtual ~Job();
  long long jobId;
  void *parent;
};
class IJobCollection {
public:
  virtual ~IJobCollection();
};
namespace _detail {
class Composite : public Job, public IJobCollection {
public:
  char compositeState[0xe8 - 0x20];
  virtual ~Composite();
};
} // namespace _detail
template <class T> class UniquePtr {
public:
  T *ptr;
  void (*release)(T *);
  ~UniquePtr() {
    if (release)
      release(ptr);
    ptr = 0;
  }
};
template <class T> class IProducerConsumerQueue {
public:
  virtual ~IProducerConsumerQueue() {}
};
class QueueBuffer_FUN_1425afd50 {
  char elements[0x40];

public:
  ~QueueBuffer_FUN_1425afd50();
};
class JobQueue : public IProducerConsumerQueue<UniquePtr<Job> > {
  size_t cursor;
  QueueBuffer_FUN_1425afd50 buffers[2];
};
enum BNetError { success };
namespace _impl {
class AsyncOperation {
public:
  virtual ~AsyncOperation() {}
  char operationState[0x18];
  long long operationId;
};
template <class T, class E> class Observable : public T {
public:
  void notify() { FUN_1425fc630(); }
  void FUN_1425fc630();
  virtual ~Observable() { notify(); }
};
template <class Subject> class Observer {
public:
  void Release();
};
} // namespace _impl
class IUgcUploader {
public:
  virtual ~IUgcUploader() {}
};
struct RefControl {
  virtual void Dispose() = 0;
  virtual void Release() = 0;
  long owners, weakOwners;
};
struct WeakSession {
  void *session;
  RefControl *control;
  ~WeakSession() {
    RefControl *owner = control;
    if (owner && !_InterlockedDecrement(&owner->weakOwners))
      owner->Release();
  }
};
class ByteBuffer {
  unsigned char *first, *last, *limit;

public:
  ~ByteBuffer() {
    if (first) {
      DAT_1465a34c0(first);
      first = 0;
      last = 0;
      limit = 0;
    }
  }
};
// an optional value: trivially destructible storage, then the engaged flag the destructor clears
struct OptionalState {
  char storage[0x1c];
  bool engaged;
  ~OptionalState() {
    if (engaged)
      engaged = false;
  }
};
class UploadHandle : public _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > {
public:
  ~UploadHandle() { Release(); }
  char handleState[0x20];
};
struct OwnerLock {
  virtual ~OwnerLock();
  long refs;
  char lockState[4];
  char mutex[8];
};
extern void FUN_1425ddfd0(void *);
extern void FUN_1425ddfe0(void *);
class QueuedComposite : public _detail::Composite {
  JobQueue queue;
};
class ChunkedUploadFlow : public QueuedComposite,
                          public _impl::Observable<_impl::AsyncOperation, BNetError>,
                          public IUgcUploader {
public:
  char destination[8];        // +0x1a8
  WeakSession session;        // +0x1b0
  ByteBuffer contentType;     // +0x1c0
  OptionalState contentState; // +0x1d8
  ByteBuffer chunk;           // +0x1f8
  char chunkState[0x2a0 - 0x210];
  UploadHandle uploadHandle;  // +0x2a0
  char hash[0x340 - 0x2c0];
  UniquePtr<void> job;        // +0x340
  void **link;                // +0x350
  OwnerLock *owner;           // +0x358
  bool cancelled;             // +0x360
  long long requestId;        // +0x368
  virtual ~ChunkedUploadFlow();
};
// src: RTTI bnet::ChunkedUploadFlow
ChunkedUploadFlow::~ChunkedUploadFlow() {
  operationId = requestId;
  notify();
  OwnerLock *lock = owner;
  if (lock)
    FUN_1425ddfd0(lock->mutex);
  if (link) {
    *link = 0;
    link = 0;
  }
  if (lock)
    FUN_1425ddfe0(lock->mutex);
  lock = owner;
  if (_InterlockedDecrement(&lock->refs) <= 0 && lock) {
    lock->~OwnerLock();
    DAT_1465a34c0(lock);
  }
}
} // namespace bnet
}   // namespace f4m_142616c70

// @f4 0x142616e60
namespace f4m_142616e60 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430515c8[];
}

void FUN_142616e60(void* self)
{
    *(void**)self = DAT_1430515c8;
}
}   // namespace f4m_142616e60

// @f4 0x142616e70
namespace f4m_142616e70 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[4];
    long refCount;
};

struct Holder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void FUN_142616e70(Holder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
}
}   // namespace f4m_142616e70

// @f4 0x142616e90
namespace f4m_142616e90 {
struct CallbackOwnedPointer142616e90 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142616e90* MoveCallbackOwnedPointer_142616e90(CallbackOwnedPointer142616e90* destination, CallbackOwnedPointer142616e90* source)
{
    const CallbackOwnedPointer142616e90::Release sourceRelease = source->release;
    const CallbackOwnedPointer142616e90::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142616e90::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142616e90

// @f4 0x142616f10
namespace f4m_142616f10 {
extern const void* const DAT_143038348[];
void FUN_140003110(void* storage);

// src: RTTI BnetCallbackUnsignedInt64BnetHttpResponseInfo; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackUnsignedInt64BnetHttpResponseInfo(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_142616f10

// @f4 0x142616f40
namespace f4m_142616f40 {
extern const void* const DAT_143038348[];
void FUN_140003110(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetChunkedUploadFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetChunkedUploadFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_142616f40

// @f4 0x142616f70
namespace f4m_142616f70 {
extern const void* const DAT_143038348[];
void FUN_140003110(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackUnsignedInt64BnetHttpResponseInfoBnetChunkedUploadFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackUnsignedInt64BnetHttpResponseInfoBnetChunkedUploadFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_142616f70

// @f4 0x142616fa0
namespace f4m_142616fa0 {
extern void FUN_1425ec3a0(void*);
extern void FUN_1425afd50(void*);
extern void FUN_1429372a8(void*,unsigned __int64,int,void(*)(void*));
extern void FreeDefaultAlignedAllocation(void*);
namespace bnet {
class Job; template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; };
}
struct __declspec(novtable) CompositeStorage {  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; unsigned __int64 fielde0; virtual ~CompositeStorage(){FUN_1425ec3a0(this);} };
struct QueueEntry { unsigned __int64 field00,field08,field10,field18,field20,field28,field30,field38; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){FUN_1429372a8(entries,sizeof(QueueEntry),2,FUN_1425afd50);} };
struct Record { CompositeStorage composite; Queue queue; };
void* FUN_142616fa0(Record* object,unsigned int flags) {
 object->~Record(); if(flags&1) FreeDefaultAlignedAllocation(object); return object;
}
}   // namespace f4m_142616fa0
