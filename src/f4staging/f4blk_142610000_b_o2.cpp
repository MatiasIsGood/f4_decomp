// src/f4staging/f4blk_142610000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <utility>
#include <atomic>
#include <intrin.h>
#include <new>

// @f4 0x14261b0e0
namespace f4m_14261b0e0 {
namespace bnet {
namespace _impl {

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

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
    friend class bnet::_impl::FixedString<N, A, B, Alloc>;

    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    void Append(const C* ptr, size_t len);
    const C* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<C, Alloc> m_data;   // 0x00
    size_t m_length;                // 0x18
    C m_buffer[N];                  // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString() {}
    FixedString(const FixedString& that)
    {
        this->Append(that.c_str(), that.length());
    }
};

}

}


// Stand-in for bnet::_impl::_detail::FixedString<char,32,1,1,StdAllocator<char> > (0x40 bytes):
// FUN_14261ae50 is its out-of-line move ctor (swaps the heap vector or appends the inline buffer,
// then empties the source); the symbol map has the same move ctor for N = 64/1024, not for 32.
class FixedStringBase32_FUN_14261ae50
{
public:
    FixedStringBase32_FUN_14261ae50(FixedStringBase32_FUN_14261ae50&& that);
    ~FixedStringBase32_FUN_14261ae50();
    char data[0x40];
};

// bnet::_impl::FixedString<32,...>: derives from the _detail base (as in PC_PDB_2019 0x1425dc310)
// and forwards its move ctor inline.
class FixedString32_14261b0e0 : public FixedStringBase32_FUN_14261ae50
{
public:
    FixedString32_14261b0e0(FixedString32_14261b0e0&& that)
        : FixedStringBase32_FUN_14261ae50(std::move(that))
    {
    }
};

struct Record_14261b0e0
{
    Record_14261b0e0(Record_14261b0e0&& other);

    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > name;  // 0x00
    FixedString32_14261b0e0 a;                                                  // 0x30
    FixedString32_14261b0e0 b;                                                  // 0x70
};

Record_14261b0e0::Record_14261b0e0(Record_14261b0e0&& other)
    : name(other.name), a(std::move(other.a)), b(std::move(other.b))
{
}
}   // namespace f4m_14261b0e0

// @f4 0x14261b570
namespace f4m_14261b570 {
extern "C" {
    extern void* DAT_143052170;
    extern void* DAT_143038348;
}

struct CallbackBase_14261b570 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_14261b570() {
        vftable = &DAT_143038348;
    }
};

struct Callback_14261b570 : public CallbackBase_14261b570 {
    ~Callback_14261b570();
};

// src: PDB 1.10.155
Callback_14261b570::~Callback_14261b570() {
    vftable = &DAT_143052170;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14261b570

// @f4 0x14261b5c0
namespace f4m_14261b5c0 {
extern "C" {
    extern void* DAT_1430521e0;
    extern void* DAT_143038348;
}

struct CallbackBase_14261b5c0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_14261b5c0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_14261b5c0 : public CallbackBase_14261b5c0 {
    ~Callback_14261b5c0();
};

// src: PDB 1.10.155
Callback_14261b5c0::~Callback_14261b5c0() {
    vftable = &DAT_1430521e0;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14261b5c0

// @f4 0x14261b610
namespace f4m_14261b610 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_14261b610(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14261b610

// @f4 0x14261b620
namespace f4m_14261b620 {
extern "C" {
    extern void* DAT_143052170;
    extern void* DAT_143038348;
}

struct CallbackBase_14261b620 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_14261b620() {
        vftable = &DAT_143038348;
    }
};

struct Callback_14261b620 : public CallbackBase_14261b620 {
    ~Callback_14261b620();
};

// src: PDB 1.10.155
Callback_14261b620::~Callback_14261b620() {
    vftable = &DAT_143052170;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14261b620

// @f4 0x14261b670
namespace f4m_14261b670 {
extern "C" {
    extern void* DAT_1430521e0;
    extern void* DAT_143038348;
}

struct CallbackBase_14261b670 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_14261b670() {
        vftable = &DAT_143038348;
    }
};

struct Callback_14261b670 : public CallbackBase_14261b670 {
    ~Callback_14261b670();
};

// src: PDB 1.10.155
Callback_14261b670::~Callback_14261b670() {
    vftable = &DAT_1430521e0;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14261b670

// @f4 0x14261b6c0
namespace f4m_14261b6c0 {
extern "C" {
    extern void* DAT_14303b4d8;
    extern void* DAT_143038348;
}

struct CallbackBase_14261b6c0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_14261b6c0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_14261b6c0 : public CallbackBase_14261b6c0 {
    ~Callback_14261b6c0();
};

// src: PDB 1.10.155
Callback_14261b6c0::~Callback_14261b6c0() {
    vftable = &DAT_14303b4d8;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14261b6c0

// @f4 0x14261b710
namespace f4m_14261b710 {
struct OwnedBlock
{
    void* data;       
    void* end;        
    void* unk10;      
    void* capacity;   
};

extern void (*DAT_1465a34c0)(void*);

void FUN_14261b710(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_14261b710

// @f4 0x14261b760
namespace f4m_14261b760 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_14261b760(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_14261b760

// @f4 0x14261b7b0
namespace f4m_14261b7b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261b7b0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261b7b0

// @f4 0x14261b7f0
namespace f4m_14261b7f0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261b7f0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261b7f0

// @f4 0x14261b830
namespace f4m_14261b830 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261b830(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261b830

// @f4 0x14261b870
namespace f4m_14261b870 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261b870(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261b870

// @f4 0x14261b8b0
namespace f4m_14261b8b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261b8b0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261b8b0

// @f4 0x14261b8f0
namespace f4m_14261b8f0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261b8f0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261b8f0

// @f4 0x14261b930
namespace f4m_14261b930 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261b930(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261b930

// @f4 0x14261b970
namespace f4m_14261b970 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14261b970(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261b970

// @f4 0x14261b9b0
namespace f4m_14261b9b0 {
extern void (*DAT_1465a34c0)(void* buffer);

struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void FUN_14261b9b0();
};

void Buffer::FUN_14261b9b0()
{
    if (begin)
    {
        DAT_1465a34c0(begin);
        begin = 0;
        end = 0;
        capacityEnd = 0;
    }
}
}   // namespace f4m_14261b9b0

// @f4 0x14261b9e0
namespace f4m_14261b9e0 {
extern void (*DAT_1465a34c0)(void *);
struct BufferHolder {
  char buffers[0x40];
};
extern void ReleaseBlocks(BufferHolder *);
namespace bnet {
class Job {
public:
  virtual ~Job();
  std::atomic<long long> jobId;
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
class JobQueue : public IProducerConsumerQueue<UniquePtr<Job>> {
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
} // namespace _impl
class IDownloader {
public:
  virtual ~IDownloader() {}
};
struct RefControl {
  virtual void Dispose() = 0;
  virtual void Release() = 0;
  long owners, weakOwners;
};
struct WeakConnection {
  void *connection;
  RefControl *control;
  ~WeakConnection() {
    RefControl *owner = control;
    if (owner && !_InterlockedDecrement(&owner->weakOwners))
      owner->Release();
  }
};
struct DownloadContext_FUN_1425e29f0 {
  char state[0xd8];
  ~DownloadContext_FUN_1425e29f0();
};
struct DownloadBuffer {
  char storage[0x100400];
  bool inUse;
};
struct ScopedBuffer : BufferHolder {
  ~ScopedBuffer() { ReleaseBlocks(this); }
};
struct OwnerLock {
  virtual ~OwnerLock();
  long refs;
  char lockState[4];
  char mutex[8];
};
extern void FUN_1425ddfd0(void *);
extern void FUN_1425ddfe0(void *);
class TransferBuffer {
  unsigned char *first, *last, *limit;

public:
  void clear() {
    if (first - last)
      last = first;
  }
  ~TransferBuffer() {
    if (first) {
      DAT_1465a34c0(first);
      first = 0;
      last = 0;
      limit = 0;
    }
  }
};
class QueuedComposite : public _detail::Composite {
  JobQueue queue;
};
class DownloadFlow : public QueuedComposite,
                     public _impl::Observable<_impl::AsyncOperation, BNetError>,
                     public IDownloader {
public:
  char downloaderState[8];
  DownloadBuffer *buffer;
  bool ownsBuffer;
  char streamState[15];
  WeakConnection connection;
  DownloadContext_FUN_1425e29f0 context;
  UniquePtr<void> request;
  char requestState[8];
  UniquePtr<void> stream;
  char streamInfo[8];
  UniquePtr<void> response;
  char fileState[0x14b0 - 0x2f0];
  UniquePtr<void> file;
  ScopedBuffer blocks;
  void **activeDownload;
  TransferBuffer pending;
  size_t offset;
  char transferStorage[0x101930 - 0x1528];
  OwnerLock *owner;
  virtual ~DownloadFlow();
};
// src: RTTI bnet::DownloadFlow
DownloadFlow::~DownloadFlow() {
  operationId = jobId.load();
  notify();
  OwnerLock *lock = owner;
  if (lock)
    FUN_1425ddfd0(lock->mutex);
  if (activeDownload)
    *activeDownload = 0;
  if (lock)
    FUN_1425ddfe0(lock->mutex);
  lock = owner;
  if (_InterlockedDecrement(&lock->refs) <= 0 && lock) {
    lock->~OwnerLock();
    DAT_1465a34c0(lock);
  }
  if (ownsBuffer)
    buffer->inUse = false;
  pending.clear();
  offset = 0;
}
} // namespace bnet
}   // namespace f4m_14261b9e0

// @f4 0x14261bc30
namespace f4m_14261bc30 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430520b8[];
}

void FUN_14261bc30(void* self)
{
    *(void**)self = DAT_1430520b8;
}
}   // namespace f4m_14261bc30

// @f4 0x14261bc40
namespace f4m_14261bc40 {
extern "C" void FUN_14261bda0(void* self);

struct Cls_14261bc40 {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20[1];
};

extern "C" Cls_14261bc40* FUN_14261bc40(Cls_14261bc40* self, Cls_14261bc40* other)
{
    void* rax = self->unk00;
    if (rax != self->unk08) {
        self->unk08 = rax;
    }
    self->unk18 = 0;
    FUN_14261bda0(self);
    if (other->unk00 == other->unk08 && other->unk18 > 0) {
        uint64_t i = 0;
        do {
            uint8_t* dest = self->unk20 + i;
            if (dest != nullptr) {
                *dest = other->unk20[i];
            }
            ++i;
        } while (i < other->unk18);
    }
    self->unk18 = other->unk18;
    return self;
}
}   // namespace f4m_14261bc40

// @f4 0x14261bcc0
namespace f4m_14261bcc0 {
struct CallbackOwnedPointer14261bcc0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer14261bcc0* MoveCallbackOwnedPointer_14261bcc0(CallbackOwnedPointer14261bcc0* destination, CallbackOwnedPointer14261bcc0* source)
{
    const CallbackOwnedPointer14261bcc0::Release sourceRelease = source->release;
    const CallbackOwnedPointer14261bcc0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer14261bcc0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_14261bcc0

// @f4 0x14261bd30
namespace f4m_14261bd30 {
struct CallbackOwnedPointer14261bd30 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer14261bd30* MoveCallbackOwnedPointer_14261bd30(CallbackOwnedPointer14261bd30* destination, CallbackOwnedPointer14261bd30* source)
{
    const CallbackOwnedPointer14261bd30::Release sourceRelease = source->release;
    const CallbackOwnedPointer14261bd30::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer14261bd30::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_14261bd30

// @f4 0x14261bda0
namespace f4m_14261bda0 {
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
inline unsigned char* bnet::_impl::StdAllocator<unsigned char>::allocate(size_t count)
{
    return (unsigned char*)DAT_1465a34b8(count);
}
template <>
inline void bnet::_impl::StdAllocator<unsigned char>::deallocate(unsigned char* ptr, size_t)
{
    DAT_1465a34c0(ptr);
}

typedef std::vector<unsigned char, bnet::_impl::StdAllocator<unsigned char> > BytesVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<unsigned char> > BytesAlloc;

unsigned char* FUN_14261a280(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                             unsigned char* val, std::_Nonscalar_ptr_iterator_tag tag);

inline unsigned char* _Uninit_move(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                                   unsigned char* val, std::_Scalar_ptr_iterator_tag)
{
    return FUN_14261a280(first, last, dest, al, val, std::_Nonscalar_ptr_iterator_tag());
}

unsigned char* FUN_14261a010(unsigned char* first, unsigned char* last, unsigned char* dest);
unsigned char* FUN_14261a1e0(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                             std::_Scalar_ptr_iterator_tag tag);

inline unsigned char* _Uninit_copy(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                                   std::_Scalar_ptr_iterator_tag tag)
{
    return FUN_14261a1e0(first, last, dest, al, tag);
}

struct BytesVectorAssign : BytesVec
{
    bool FUN_14261e5f0(size_t count);
    BytesVectorAssign& FUN_14261bda0(const BytesVectorAssign& _Right);
};

BytesVectorAssign& BytesVectorAssign::FUN_14261bda0(const BytesVectorAssign& _Right)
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
            unsigned char* _Ptr = _Right._Myfirst + size();
            FUN_14261a010(_Right._Myfirst, _Ptr, this->_Myfirst);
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
            if (FUN_14261e5f0(_Right.size()))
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
}   // namespace f4m_14261bda0

// @f4 0x14261bf60
namespace f4m_14261bf60 {
void FUN_142594df0(void* apThis);

void* FUN_14261bf60(void* apThis)
{
	FUN_142594df0(apThis);
	return apThis;
}
}   // namespace f4m_14261bf60

// @f4 0x14261bfb0
namespace f4m_14261bfb0 {
// src: PDB 1.10.155 ??_G?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAAPEAXI@Z

void FreeDefaultAlignedAllocation(void* memory);

namespace bnet {

class CdpFileInfoResult;
class HttpResponseInfo;

// Holds one object and the release function that frees it.
template <class T>
class UniquePtr {
public:
    T* m_ptr;
    void (*m_release)(T*);

    ~UniquePtr() {
        if (m_release)
            m_release(m_ptr);
        m_ptr = 0;
    }
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}

    static void operator delete(void* memory) { FreeDefaultAlignedAllocation(memory); }
};

template <class Result, class Response>
class Callback : public BaseCallback {
public:
    uint64_t m_unknown08;
    uint64_t m_unknown10;
    UniquePtr<CdpFileInfoResult> m_result;

    virtual ~Callback() {}
};

}  // namespace bnet

template class bnet::Callback<bnet::UniquePtr<bnet::CdpFileInfoResult>, bnet::HttpResponseInfo>;
}   // namespace f4m_14261bfb0
