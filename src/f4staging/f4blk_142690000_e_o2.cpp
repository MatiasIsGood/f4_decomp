// src/f4staging/f4blk_142690000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <vector>
#include <intrin.h>

// @f4 0x14269e070
namespace f4m_14269e070 {
void FUN_14269e070(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14269e070

// @f4 0x14269e080
namespace f4m_14269e080 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_14269e080(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_14269e080

// @f4 0x14269e090
namespace f4m_14269e090 {
struct Object_14269e090
{
    uint32_t* FUN_14269e090(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object_14269e090::FUN_14269e090(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_14269e090

// @f4 0x14269e0a0
namespace f4m_14269e0a0 {
struct Object_14269e0a0
{
    uint32_t* FUN_14269e0a0(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object_14269e0a0::FUN_14269e0a0(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_14269e0a0

// @f4 0x14269e0b0
namespace f4m_14269e0b0 {
struct FUN_14269e0b0_Target
{
    void* ptr00;
    void* ptr08;
    uintptr_t unk10;
};

extern "C" uintptr_t FUN_14269e0b0(FUN_14269e0b0_Target* self)
{
    void* ptr00 = self->ptr00;
    void* ptr08 = self->ptr08;

    if (ptr00 != ptr08)
    {
        return self->unk10 - reinterpret_cast<uintptr_t>(ptr00);
    }

    return 0x20;
}
}   // namespace f4m_14269e0b0

// @f4 0x14269e0d0
namespace f4m_14269e0d0 {
// Three positions in an array of uint32_t.  src: reasoned name
struct Span {
    uint32_t* first;
    uint32_t* second;
    uint32_t* third;

    int64_t FUN_14269e0d0() const;
};

// The count from first to third, or 32 when the span is empty.
int64_t Span::FUN_14269e0d0() const
{
    return first != second ? third - first : 32;
}
}   // namespace f4m_14269e0d0

// @f4 0x14269e0f0
namespace f4m_14269e0f0 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_14269e0f0(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_14269e0f0

// @f4 0x14269e100
namespace f4m_14269e100 {
struct Buf_14269e100
{
    uint32_t* data;       // 0x00
    uint32_t* inlineData; // 0x08
    char pad[8];
    int64_t index;        // 0x18
    uint32_t* FUN_14269e100();
};

uint32_t* Buf_14269e100::FUN_14269e100()
{
    if (data != inlineData)
        return data + index;
    return (uint32_t*)this + (index + 8);
}
}   // namespace f4m_14269e100

// @f4 0x14269e120
namespace f4m_14269e120 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_14269e120(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace f4m_14269e120

// @f4 0x14269e140
namespace f4m_14269e140 {
struct Object_14269e140
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_14269e140(const Object_14269e140* object)
{
    return object->value;
}
}   // namespace f4m_14269e140

// @f4 0x14269e150
namespace f4m_14269e150 {
extern "C" void FUN_14269db00(void* self, uint64_t count);
extern "C" void FUN_14261eb30(void* self, void* value);

struct Cls_14269e150 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_14269e150(Cls_14269e150* self, uint8_t* value)
{
    uint64_t rax = self->unk08;
    if (self->unk00 != rax) {
        FUN_14261eb30(self, value);
    } else {
        uint64_t count = self->unk18 + 1;
        if (count > 0x20) {
            FUN_14269db00(self, count);
            FUN_14261eb30(self, value);
        } else {
            uint8_t* dest = reinterpret_cast<uint8_t*>(self) + 0x1f + count;
            if (dest != nullptr) {
                *dest = *value;
            }
            self->unk18 += 1;
            return;
        }
    }
    self->unk18 = self->unk08 - self->unk00;
}
}   // namespace f4m_14269e150

// @f4 0x14269e1c0
namespace f4m_14269e1c0 {
struct UIntVector
{
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    void FUN_1425c2ae0(const uint32_t& value);
};

struct SmallUIntVector : UIntVector
{
    size_t count;
    uint32_t local[0x20];

    void FUN_14269dbe0(size_t capacity);
    void FUN_14269e1c0(const uint32_t& value);
};

void SmallUIntVector::FUN_14269e1c0(const uint32_t& value)
{
    if (first == last)
    {
        size_t required = count + 1;
        if (required > 0x20)
        {
            FUN_14269dbe0(required);
            FUN_1425c2ae0(value);
            count = last - first;
        }
        else
        {
            new (&local[required - 1]) uint32_t(value);
            ++count;
        }
    }
    else
    {
        FUN_1425c2ae0(value);
        count = last - first;
    }
}
}   // namespace f4m_14269e1c0

// @f4 0x14269e240
namespace f4m_14269e240 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_14269e240 {
    char data[0x4];
};
struct Vector_14269e240 {
    Element_14269e240* first;
    Element_14269e240* last;
    Element_14269e240* end;
};
void FUN_1425c2090(Vector_14269e240* vector, size_t count);

// Reserves room for count 0x4-byte elements.
inline void Reserve_14269e240(Vector_14269e240* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425c2090(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (32 when empty).
void FUN_14269e240(Vector_14269e240* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 32;
    if (count > capacity) {
        Reserve_14269e240(vector, count);
    }
}
}   // namespace f4m_14269e240

// @f4 0x14269e2a0
namespace f4m_14269e2a0 {
// src: PC_PDB_2019 0x14269e2a0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_14269e2a0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14269e2a0();
};

void FUN_142594590(void* apThis);

FixedVectorImpl2_14269e2a0::FixedVectorImpl2_14269e2a0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_142594590(this);
}
}   // namespace f4m_14269e2a0

// @f4 0x14269e2e0
namespace f4m_14269e2e0 {
// src: PC_PDB_2019 0x14269e2e0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_14269e2e0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14269e2e0();
};

void FUN_142594590(void* apThis);

FixedVectorImpl2_14269e2e0::FixedVectorImpl2_14269e2e0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_142594590(this);
}
}   // namespace f4m_14269e2e0

// @f4 0x14269e340
namespace f4m_14269e340 {
// bnet wide string constructed from text: clears, then appends the text including its terminator.
unsigned __int64 FUN_14259b740(const wchar_t* text); // string length

// Owns the text; its constructor leaves an empty string behind.
class WideStringBase_14269e340
{
public:
    struct Range
    {
        wchar_t* m_begin;
        wchar_t* m_end;
        wchar_t* m_capacity;
        Range() : m_begin(0), m_end(0), m_capacity(0) {}
        void clear() { m_end = m_begin; }
    };
    WideStringBase_14269e340() : m_length(0)
    {
        m_buffer[0] = 0;
        m_range.clear();
    }
    ~WideStringBase_14269e340();
    Range m_range;
    unsigned __int64 m_length;
    wchar_t m_buffer[16];
};

class WideString_14269e340 : public WideStringBase_14269e340
{
public:
    WideString_14269e340(const wchar_t* text);
    void FUN_14269ea90(const wchar_t* text, unsigned __int64 count); // append
};

WideString_14269e340::WideString_14269e340(const wchar_t* text)
{
    FUN_14269ea90(text, FUN_14259b740(text) + 1);
}
}   // namespace f4m_14269e340

// @f4 0x14269e3a0
namespace f4m_14269e3a0 {
// bnet wide string constructed from text: clears, then appends the text including its terminator.
unsigned __int64 FUN_14259b740(const wchar_t* text); // string length

// Owns the text; its constructor leaves an empty string behind.
class WideStringBase_14269e3a0
{
public:
    struct Range
    {
        wchar_t* m_begin;
        wchar_t* m_end;
        wchar_t* m_capacity;
        Range() : m_begin(0), m_end(0), m_capacity(0) {}
        void clear() { m_end = m_begin; }
    };
    WideStringBase_14269e3a0() : m_length(0)
    {
        m_buffer[0] = 0;
        m_range.clear();
    }
    ~WideStringBase_14269e3a0();
    Range m_range;
    unsigned __int64 m_length;
    wchar_t m_buffer[16];
};

class WideString_14269e3a0 : public WideStringBase_14269e3a0
{
public:
    WideString_14269e3a0(const wchar_t* text);
    void FUN_14269ea90(const wchar_t* text, unsigned __int64 count); // append
};

WideString_14269e3a0::WideString_14269e3a0(const wchar_t* text)
{
    FUN_14269ea90(text, FUN_14259b740(text) + 1);
}
}   // namespace f4m_14269e3a0

// @f4 0x14269e400
namespace f4m_14269e400 {
extern "C" void FUN_1425fbc10(void* self);

// The primary and secondary virtual tables of the parallel job collection.  src: RTTI (class key)
extern "C" uint8_t DAT_14306bdd8[];
extern "C" uint8_t DAT_14306be28[];

// The parallel job collection: its own state first, the second base's vtable at 0x18.  src: RTTI (class key)
struct ParallelJobCollection {
    void* vtable;         // 0x00
    char pad08[0x10];
    void* secondaryVtable;  // 0x18
};

// Initializes the base class and installs both virtual tables.  src: reasoned name
ParallelJobCollection* ParallelJobCollection_Init(ParallelJobCollection* self)
{
    FUN_1425fbc10(self);
    self->vtable = DAT_14306bdd8;
    self->secondaryVtable = DAT_14306be28;
    return self;
}
}   // namespace f4m_14269e400

// @f4 0x14269e430
namespace f4m_14269e430 {
// bnet::BaseFileDownloader constructor (named by its RTTI vtables; no PDB entry). Job, collection,
// observable and completion shapes follow the matched bnet flow constructors (submitted 0x14265b980, 0x14264e5f0) and
// the SharedMutex of tried 0x14261b160; field roles past the IDownloader base are read from the listing.
extern void *(*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void *);
extern size_t FUN_14259b740(const char *);
extern void FUN_1425ddfa0(void *);

// The heap part of the fixed string owns the buffer; the string adds the inline storage after it.
struct WStringStorage {
  wchar_t *first, *last, *limit;
  size_t length;
  WStringStorage() : first(0), last(0), limit(0), length(0) {}
  ~WStringStorage() {
    if (first)
      DAT_1465a34c0(first);
  }
};
struct FixedWString_14269ea90 {
  WStringStorage storage;
  wchar_t buffer[256];
  FixedWString_14269ea90(const char *text) {
    buffer[0] = 0;
    storage.last = storage.first;
    AssignChar_14269ea90(text, FUN_14259b740(text) + 1);
  }
  void AssignChar_14269ea90(const char *text, size_t count);
};

namespace bnet {
struct JobHandle_FUN_1425eede0;
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual void FUN_1425ecd40(JobHandle_FUN_1425eede0);
  char collectionState[0x100];
};
namespace ta {
struct NonThreadSafe;
struct ErrorPropagation;
} // namespace ta
struct Composite_FUN_1425fbc10 : Job, IJobCollection {
  Composite_FUN_1425fbc10();
  virtual ~Composite_FUN_1425fbc10();
};
template <class Threading, class Errors> class Parallel : public Composite_FUN_1425fbc10 {
public:
  virtual ~Parallel() {}
};
enum BNetError { success };
namespace _impl {
class AsyncOperation;
template <class Operation, class Error> class Observable {
public:
  Observable();
  virtual ~Observable();
  void *observer;
  void *GetObserver() const { return observer; }
  char state[0x18];
};
template <class T> class Atomic {
public:
  Atomic() { _InterlockedExchange(&value, 0); }
  void Store(T v) { _InterlockedExchange(&value, v); }
  T value;
};
class RefCount {
public:
  RefCount() { refs.Store(1); }
  virtual ~RefCount() {}
  Atomic<long> refs;
};
class SharedMutex : public RefCount {
public:
  SharedMutex() { FUN_1425ddfa0(lockState); }
  virtual ~SharedMutex() {}
  char lockState[0x28];
  static void *operator new(size_t, void *storage) { return storage; }
};
} // namespace _impl
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void UnresolvedSlot1();
  virtual void UnresolvedSlot2();
  virtual void UnresolvedSlot3();
  virtual void CloneInto(ResultHolder &) const;
};
struct ResultHolder {
  Result *result;
  void (*destroy)(void *);
  ResultHolder(const Completion &c) { c.CloneInto(*this); }
  ~ResultHolder() {
    if (destroy)
      destroy(result);
  }
  Result *operator->() const { return result; }
};
class IDownloader {
public:
  virtual ~IDownloader() {}
};
struct DownloadOptions {
  void *value;
};

class BaseFileDownloader : public Parallel<ta::NonThreadSafe, ta::ErrorPropagation>,
                           public _impl::Observable<_impl::AsyncOperation, BNetError>,
                           public IDownloader {
public:
  BaseFileDownloader(const char *url, void *storage, void *context, unsigned __int64 size,
                     const Completion &completion, const DownloadOptions &options);
  virtual ~BaseFileDownloader();
  void *m_request;
  _impl::SharedMutex *m_mutex;
  _impl::Atomic<long> m_state;
  FixedWString_14269ea90 m_url;
  void *m_storage;
  void *m_context;
  unsigned __int64 m_size;
  unsigned __int64 m_remaining;
  ResultHolder m_output;
  DownloadOptions m_options;
};

// src: RTTI bnet::BaseFileDownloader
BaseFileDownloader::BaseFileDownloader(const char *url, void *storage, void *context, unsigned __int64 size,
                                       const Completion &completion, const DownloadOptions &options)
    : m_request(0), m_mutex(new (DAT_1465a34b8(sizeof(_impl::SharedMutex))) _impl::SharedMutex), m_url(url),
      m_storage(storage), m_context(context), m_size(size), m_remaining(size), m_output(completion),
      m_options(options) {
  m_output->observer = GetObserver();
}
} // namespace bnet
}   // namespace f4m_14269e430

// @f4 0x14269e5d0
namespace f4m_14269e5d0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14269e5d0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14269e5d0

// @f4 0x14269e600
namespace f4m_14269e600 {
namespace bnet {

class Job {
};

template <typename T>
class UniquePtr {
};

template <typename T>
class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};

} // namespace bnet

struct Base_14269e600 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    ~Base_14269e600();
};

extern void FUN_1425ec3a0(Base_14269e600* self);
inline Base_14269e600::~Base_14269e600()
{
    FUN_1425ec3a0(this);
}

struct QueueElem_FUN_1425fc150 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ~QueueElem_FUN_1425fc150();
};

class Queue_14269e600 : public bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > {
public:
    uint64_t unk08;
    QueueElem_FUN_1425fc150 elems[2];
};

// Destroys the job queue member and delegates to base class destructor FUN_1425ec3a0.
class FUN_14269e600 : public Base_14269e600 {
public:
    Queue_14269e600 queue;
    ~FUN_14269e600();
};

FUN_14269e600::~FUN_14269e600()
{
}
}   // namespace f4m_14269e600

// @f4 0x14269e660
namespace f4m_14269e660 {
// bnet::BaseFileDownloader destructor (named by its RTTI vtables; no PDB entry). Layouts follow the matched
// bnet::ChunkedUploadFlow destructor (submitted/0x142616c70) and the matched bnet::BaseFileDownloader constructor
// (submitted/0x14269e430); only the members this destructor touches are named.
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
  char compositeState[0xe0 - 0x20];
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
// Queue element with an out-of-line destructor at 0x1425fc150 (destroyed through the eh vector destructor iterator).
class QueueBuffer_FUN_1425fc150 {
  char elements[0x18];

public:
  ~QueueBuffer_FUN_1425fc150();
};
class JobQueue : public IProducerConsumerQueue<UniquePtr<Job> > {
  size_t cursor;
  QueueBuffer_FUN_1425fc150 buffers[2];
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
struct OwnerLock {
  virtual ~OwnerLock();
  long refs;
  char lockState[4];
  char mutex[8];
};
extern void FUN_1425ddfd0(void *);
extern void FUN_1425ddfe0(void *);
// The wide fixed string's heap part; the inline buffer follows it.
struct WStringStorage {
  wchar_t *first, *last, *limit;
  ~WStringStorage() {
    if (first) {
      DAT_1465a34c0(first);
      first = 0;
      last = 0;
      limit = 0;
    }
  }
};
struct FixedWString {
  WStringStorage storage;
  size_t length;
  wchar_t buffer[256];
};
class QueuedComposite : public _detail::Composite {
  JobQueue queue;
};
class BaseFileDownloader : public QueuedComposite,
                           public _impl::Observable<_impl::AsyncOperation, BNetError>,
                           public IDownloader {
public:
  virtual ~BaseFileDownloader();
  void **m_request;             // +0x150
  OwnerLock *m_mutex;           // +0x158
  long m_state;                 // +0x160
  FixedWString m_url;           // +0x168
  void *m_storage;              // +0x388
  void *m_context;              // +0x390
  unsigned __int64 m_size;      // +0x398
  unsigned __int64 m_remaining; // +0x3a0
  UniquePtr<void> m_output;     // +0x3a8
  void *m_options;              // +0x3b8
};
// src: RTTI bnet::BaseFileDownloader
BaseFileDownloader::~BaseFileDownloader() {
  OwnerLock *lock = m_mutex;
  if (lock)
    FUN_1425ddfd0(lock->mutex);
  if (m_request)
    *m_request = 0;
  if (lock)
    FUN_1425ddfe0(lock->mutex);
  lock = m_mutex;
  if (_InterlockedDecrement(&lock->refs) <= 0 && lock) {
    lock->~OwnerLock();
    DAT_1465a34c0(lock);
  }
}
} // namespace bnet
}   // namespace f4m_14269e660

// @f4 0x14269e7d0
namespace f4m_14269e7d0 {
__int64 FUN_14259b740(const void* apString);
void FUN_14269ea90(void* apThis, const void* apString, __int64 aiLength);

void* FUN_14269e7d0(void* apThis, const void* apString)
{
	FUN_14269ea90(apThis, apString, FUN_14259b740(apString) + 1);
	return apThis;
}
}   // namespace f4m_14269e7d0

// @f4 0x14269e820
namespace f4m_14269e820 {
namespace bnet {
class Job;
template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}
namespace FUN_1425fc150 {
struct QueueBuffer { char storage[24]; ~QueueBuffer(); };
}
struct JobQueue : bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > {
    uintptr_t activeBuffer;
    FUN_1425fc150::QueueBuffer buffers[2];
};
namespace FUN_1425ec3a0 {
class WorkerBase {
    char threadState[0xe0];
public:
    ~WorkerBase();
};
}
void FreeDefaultAlignedAllocation(void*);
// the worker with nothing of its own to destroy
struct WorkerThread : FUN_1425ec3a0::WorkerBase {
    ~WorkerThread() {}
};

struct JobWorker : WorkerThread {
    JobQueue queue;
    JobWorker* FUN_14269e820(unsigned flags);
};
JobWorker* JobWorker::FUN_14269e820(unsigned flags) {
    this->~JobWorker();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace f4m_14269e820

// @f4 0x14269e8a0
namespace f4m_14269e8a0 {
void FUN_14269e660(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14269e8a0(void* apArg1, int apArg2)
{
    FUN_14269e660(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14269e8a0

// @f4 0x14269e8d0
namespace f4m_14269e8d0 {
extern "C" void FUN_1425ddfd0(void* self);
extern "C" void FUN_1425ddfe0(void* self);

extern "C" uint64_t FUN_14269e8d0(void* self, void* a, void* b)
{
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    void* rsi = b;
    void* rbp = a;

    if (rbx != nullptr) {
        FUN_1425ddfd0(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }

    void* unk08 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x8);
    if (unk08 != nullptr) {
        *reinterpret_cast<void**>(unk08) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x8) = nullptr;
    }

    if (rbx != nullptr) {
        FUN_1425ddfe0(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }

    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x148;
    void** vtbl = *reinterpret_cast<void***>(base);
    int eax = reinterpret_cast<int(*)(uint8_t*)>(vtbl[0x0a])(base);

    if (eax != 0) {
        void** vtbl2 = *reinterpret_cast<void***>(base);
        uint64_t constant = 0x17000000000002ULL;
        reinterpret_cast<void(*)(uint8_t*, uint64_t)>(vtbl2[4])(base, constant);
        return constant;
    }

    void** vtbl3 = *reinterpret_cast<void***>(base);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x240) = rbp;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x248) = rsi;
    return reinterpret_cast<uint64_t(*)(uint8_t*)>(vtbl3[9])(base);
}
}   // namespace f4m_14269e8d0

// @f4 0x14269e980
namespace f4m_14269e980 {
// bnet::FileDownloader, virtual function slot 1: fraction of the download still outstanding.
// src: RTTI
float FUN_14269e980(void* object)
{
    uint64_t* fields = (uint64_t*)object;
    uint64_t received = fields[0x280 / 8];   // bytes received

    if (received == ~0ull && fields[0x278 / 8] != 0)
        return 0.0f;

    uint64_t totalBytes = fields[0x278 / 8];
    if (totalBytes == 0)
        return 1.0f;

    float totalRate = (float)totalBytes;
    float receivedRate = (float)received;
    return 1.0f - totalRate / receivedRate;
}
}   // namespace f4m_14269e980

// @f4 0x14269e9f0
namespace f4m_14269e9f0 {
// Always true (a trivial override).
bool FUN_14269e9f0()
{
    return true;
}
}   // namespace f4m_14269e9f0

// @f4 0x14269ea00
namespace f4m_14269ea00 {
class Owner_14269ea00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual int Busy();  // slot 10
};
struct Part_14269ea00 {
    char pad00[8];
    void* current;  // 08
};
void FUN_1426427e0(Owner_14269ea00* owner);

// When item is the current one: clears it and, unless the owner (0x148 before this part) is busy, runs FUN_1426427e0.
void FUN_14269ea00(Part_14269ea00* part, void* item)
{
    if (item == part->current) {
        part->current = 0;
        Owner_14269ea00* owner = reinterpret_cast<Owner_14269ea00*>(reinterpret_cast<char*>(part) - 0x148);
        if (!owner->Busy()) {
            FUN_1426427e0(owner);
        }
    }
}
}   // namespace f4m_14269ea00

// @f4 0x14269ea50
namespace f4m_14269ea50 {
uint64_t FUN_14259b740(void* source);
uint64_t FUN_14269ea90(void* object, void* source, uint64_t count);

uint64_t FUN_14269ea50(void* object, void* source)
{
    uint64_t count = FUN_14259b740(source);
    return FUN_14269ea90(object, source, count + 1);
}
}   // namespace f4m_14269ea50

// @f4 0x14269ec30
namespace f4m_14269ec30 {
struct Lock_14269ec30 {
    char pad00[0x10];
    char mutex[8];  // 10
};
struct Object_14269ec30 {
    char pad00[0x150];
    void** target;          // 150
    Lock_14269ec30* lock;   // 158
};
void FUN_1425ddfd0(void* mutex);
void FUN_1425ddfe0(void* mutex);

// Clears the target pointer under the object's lock (when it has one).
void FUN_14269ec30(Object_14269ec30* object)
{
    Lock_14269ec30* lock = object->lock;
    if (lock) {
        FUN_1425ddfd0(lock->mutex);
    }
    if (object->target) {
        *object->target = 0;
    }
    if (lock) {
        FUN_1425ddfe0(lock->mutex);
    }
}
}   // namespace f4m_14269ec30

// @f4 0x14269eca0
namespace f4m_14269eca0 {
// A wide string kept in a fixed inline buffer until it outgrows it, then in a heap vector.  src: reasoned name
class DynFixedWString_14269eca0 {
public:
    enum { kInlineCapacity = 256 };

    void Resize(size_t length);

    std::vector<wchar_t> heap;
    size_t currentLength;
    wchar_t inlineBuffer[kInlineCapacity];
};

// Resizes the heap buffer (std::vector<wchar_t>::resize).
void FUN_142610b40(std::vector<wchar_t>* buffer, size_t count);

// Sets the length, moving the text to the heap once it no longer fits inline.  src: reasoned name
void DynFixedWString_14269eca0::Resize(size_t length)
{
    if (heap.capacity() > 0) {
        FUN_142610b40(&heap, length + 1);
    } else if (length > kInlineCapacity - 1) {
        FUN_142610b40(&heap, length + 1);
        memcpy(&heap[0], inlineBuffer, currentLength + 1);
    } else if (length > currentLength) {
        memset(&inlineBuffer[currentLength], 0, length - currentLength + 1);
    } else {
        inlineBuffer[length] = 0;
    }
    currentLength = length;
}
}   // namespace f4m_14269eca0

// @f4 0x14269ee10
namespace f4m_14269ee10 {
int FUN_14259b790(__int64, __int64, __int64);

static inline const uint64_t& min_id(const uint64_t& a, const uint64_t& b)
{
    return b < a ? b : a;
}

__int64 FUN_14269ee10(__int64 first, __int64 last, __int64 key)
{
    __int64 cursor;
    unsigned int r;
    __int64 nodekey2;
    __int64 keyValue2;
    __int64 result;
    __int64 node = first;
    if (first != last) {
        cursor = first + 16;
        do {
            if (*(uint64_t*)cursor == *(uint64_t*)((char*)key + 8)) {
                uint64_t keyValue = *(uint64_t*)((char*)key + 8);
                uint64_t nodekey = *(uint64_t*)cursor;
                auto t1 = *(__int64*)((char*)cursor - 8);
                r = FUN_14259b790(t1, *(__int64*)key, min_id(nodekey, keyValue));
                if ((uint64_t)r <= 0) {
                    nodekey2 = *(__int64*)cursor;
                    keyValue2 = *(__int64*)((char*)key + 8);
                    if (nodekey2 != keyValue2) {
                        r = (unsigned __int64)nodekey2 > (unsigned __int64)keyValue2 ? 1 : -1;
                    }
                    if (r == 0) {
                        result = node;
                        return result;
                    }
                }
            }
            node += 72;
            cursor += 72;
        } while (node != last);
        result = node;
        return result;
    }
    else {
    return first;
}
}
}   // namespace f4m_14269ee10

// @f4 0x14269ef30
namespace f4m_14269ef30 {
struct Tag
{
};
void FUN_14269ef80(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_14269ef30(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_14269ef80(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_14269ef30

// @f4 0x14269ef80
namespace f4m_14269ef80 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Elem16_14262f440
{
    uint64_t a;
    uint64_t b;
};

struct Alloc_14262f440 { int unk; };

Elem16_14262f440* FUN_14269ef80(Elem16_14262f440* first, Elem16_14262f440* last, Elem16_14262f440* dest, Alloc_14262f440& al)
{
    Elem16_14262f440* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            if (dest)
                *dest = *first;
        }
    }
    catch (...)
    {
        for (; start != dest; ++start)
            ;
        throw;
    }
    return dest;
}
}   // namespace f4m_14269ef80

// @f4 0x14269efc0
namespace f4m_14269efc0 {
// FUN_14269efc0: passes its four arguments on to FUN_14269ef80 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_14269efc0 {
};

void FUN_14269ef80(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_14269efc0 a_tag);

void FUN_14269efc0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_14269efc0 tag;
    FUN_14269ef80(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_14269efc0
