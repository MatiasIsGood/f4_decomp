// src/f4staging/f4blk_1425e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <cstring>

// @f4 0x1425e9030
namespace f4m_1425e9030 {
// src: PDB 1.10.155
namespace bnet {

class IDynamicVariableDeleter {};

class ConfigurationEntry {
public:
    const void* vtable_;  // offset 0
    char _pad[0x78];      // offset 8..0x7f
    void FUN_1425e8d60(void);
};

class ConfigurationEntryFloat : public ConfigurationEntry {
    char* mName;              // offset 0x80
    IDynamicVariableDeleter* mDeleter;  // offset 0x88
    float mValue;             // offset 0x90
public:
    ConfigurationEntryFloat(char* name, float value, IDynamicVariableDeleter* deleter);
};

} // namespace bnet

extern const void* DAT_14304b818;

void __fastcall FUN_1425e8d60(void* thisPtr);

bnet::ConfigurationEntryFloat::ConfigurationEntryFloat(
    char* name,
    float value,
    bnet::IDynamicVariableDeleter* deleter
) {
    ConfigurationEntry::FUN_1425e8d60();
    mName = name;
    mDeleter = deleter;
    mValue = value;
    vtable_ = &DAT_14304b818;
}
}   // namespace f4m_1425e9030

// @f4 0x1425e9090
namespace f4m_1425e9090 {
namespace bnet {

// The common part of a bnet configuration entry (its observer list and the shared mutex at +0x78).
struct ConfigurationEntry {
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* mutex;
};

// Integer entry: the common part, then the name, the value's storage and its default.
struct ConfigurationEntryInteger : ConfigurationEntry {
    void* unk80;
    void* unk88;
    int32_t unk90;

    ConfigurationEntryInteger* FUN_1425e9090(void* name, int32_t defaultValue, void* storage);
};

}  // namespace bnet

void FUN_1425e8d60(void* entry);
extern const void* DAT_14304b7b8[];

// Builds the common part, then sets the integer entry's vtable and fields.
bnet::ConfigurationEntryInteger* bnet::ConfigurationEntryInteger::FUN_1425e9090(void* name, int32_t defaultValue, void* storage)
{
    FUN_1425e8d60(this);
    vtable = DAT_14304b7b8;
    unk88 = storage;
    unk80 = name;
    unk90 = defaultValue;
    return this;
}
}   // namespace f4m_1425e9090

// @f4 0x1425e90f0
namespace f4m_1425e90f0 {
namespace bnet {

class ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntryBase_FUN_1425e8d60() throw();
    virtual ~ConfigurationEntryBase_FUN_1425e8d60();

    char pad08[0x78];
};

class ConfigurationEntryLong : public ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntryLong(uint64_t a, uint64_t b, uint64_t c) throw();
    virtual ~ConfigurationEntryLong();

    uint64_t a;     // 0x80
    uint64_t c;     // 0x88
    uint64_t b;     // 0x90
};

ConfigurationEntryLong::ConfigurationEntryLong(uint64_t a, uint64_t b, uint64_t c) throw()
{
    this->c = c;
    this->a = a;
    this->b = b;
}

}
}   // namespace f4m_1425e90f0

// @f4 0x1425e9150
namespace f4m_1425e9150 {
// Bethesda.net growable string: an inline buffer that spills into a heap vector (layout as in Append 0x1425e9dc0).
struct DynFixedString_1425e9dc0
{
    DynFixedString_1425e9dc0(const char* str)
        : m_length(0)
    {
        m_local[0] = 0;
        m_heap.clear();
        FUN_1425e9d50(str);
    }

    void Append(const char* str, size_t count);
    void FUN_1425e9d50(const char* str);    // appends a NUL-terminated string (logs a null one)

    std::vector<char> m_heap;   // 00
    size_t m_length;            // 18
    char m_local[1];            // 20
};

// Seeds the observer list of a configuration entry (unbound base constructor).
void FUN_1425e8d60(void* entry);

namespace bnet
{
// src: RTTI (bnet::IDynamicVariableDeleter)
class IDynamicVariableDeleter;

// src: RTTI (bnet::ConfigurationEntry, derived from bnet::_impl::OneToManyObservable<ConfigurationEntry>);
// the observable base is set up by FUN_1425e8d60.
class __declspec(novtable) ConfigurationEntry
{
public:
    ConfigurationEntry(char* name, IDynamicVariableDeleter* deleter)
    {
        FUN_1425e8d60(this);
        m_name = name;
        m_deleter = deleter;
    }
    virtual ~ConfigurationEntry();

    // OneToManyObservable<ConfigurationEntry> state (FUN_1425e8d60 sets 08-20 and 78)
    void* m_observersFirst;                 // 08
    void* m_observersLast;                  // 10
    void* m_observersEnd;                   // 18
    void* m_observerCount;                  // 20
    void* m_observerSlots[10];              // 28
    void* m_mutex;                          // 78 shared mutex (bnet::_impl::SharedMutex)
    char* m_name;                           // 80
    IDynamicVariableDeleter* m_deleter;     // 88
};

// src: RTTI (bnet::ConfigurationEntryString)
class ConfigurationEntryString : public ConfigurationEntry
{
public:
    ConfigurationEntryString(char* name, const char* value, IDynamicVariableDeleter* deleter);
    virtual ~ConfigurationEntryString();

    DynFixedString_1425e9dc0 m_value;   // 90
};

// src: RTTI (class name), signature after its sibling ConfigurationEntryFloat(char*, float, IDynamicVariableDeleter*)
ConfigurationEntryString::ConfigurationEntryString(char* name, const char* value, IDynamicVariableDeleter* deleter)
    : ConfigurationEntry(name, deleter), m_value(value)
{
}
}
}   // namespace f4m_1425e9150

// @f4 0x1425e9220
namespace f4m_1425e9220 {
void FUN_1425ddfa0(void*);

namespace bnet { namespace _impl {

class RefCount {
public:
    RefCount() { count = 1; }
    virtual ~RefCount();
    std::atomic<int32_t> count;
};

class SharedMutex : public RefCount {
public:
    SharedMutex();
    virtual ~SharedMutex();
    char m_state[0x10];
};

} }

bnet::_impl::SharedMutex::SharedMutex()
{
    FUN_1425ddfa0(m_state);
}
}   // namespace f4m_1425e9220

// @f4 0x1425e9270
namespace f4m_1425e9270 {
struct Object
{
	void** pVtable;
	void** pVtable8;
};
extern void* DAT_14304b718[];
extern void* DAT_14304b740[];

void FUN_1425e9270(Object* apThis)
{
	apThis->pVtable8 = DAT_14304b718;
	apThis->pVtable = DAT_14304b740;
}
}   // namespace f4m_1425e9270

// @f4 0x1425e9290
namespace f4m_1425e9290 {
struct Object
{
	void** pVtable;
	void** pVtable8;
};
extern void* DAT_14304b718[];
extern void* DAT_14304b740[];

void FUN_1425e9290(Object* apThis)
{
	apThis->pVtable8 = DAT_14304b718;
	apThis->pVtable = DAT_14304b740;
}
}   // namespace f4m_1425e9290

// @f4 0x1425e92b0
namespace f4m_1425e92b0 {
struct Object
{
	void** pVtable;
	void** pVtable8;
};
extern void* DAT_14304b718[];
extern void* DAT_14304b740[];

void FUN_1425e92b0(Object* apThis)
{
	apThis->pVtable8 = DAT_14304b718;
	apThis->pVtable = DAT_14304b740;
}
}   // namespace f4m_1425e92b0

// @f4 0x1425e92d0
namespace f4m_1425e92d0 {
extern "C" {
    extern void* DAT_14304b718;
    extern void* DAT_14304b740;
}

struct TargetStruct {
    void* field_0x00;
    void* field_0x08;
};

void FUN_1425e92d0(TargetStruct* self) {
    void* pool_vtable = (void*)&DAT_14304b718;
    void* deleter_vtable = (void*)&DAT_14304b740;

    self->field_0x08 = pool_vtable;
    self->field_0x00 = deleter_vtable;
}
}   // namespace f4m_1425e92d0

// @f4 0x1425e92f0
namespace f4m_1425e92f0 {
extern "C" {
    extern void* DAT_14304b718;
    extern void* DAT_14304b740;
}

struct TargetStruct {
    void* field_0x00;
    void* field_0x08;
};

void FUN_1425e92f0(TargetStruct* self) {
    void* pool_vtable = (void*)&DAT_14304b718;
    void* deleter_vtable = (void*)&DAT_14304b740;

    self->field_0x08 = pool_vtable;
    self->field_0x00 = deleter_vtable;
}
}   // namespace f4m_1425e92f0

// @f4 0x1425e9310
namespace f4m_1425e9310 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304b718[];
}

void FUN_1425e9310(void* self)
{
    *(void**)self = DAT_14304b718;
}
}   // namespace f4m_1425e9310

// @f4 0x1425e9320
namespace f4m_1425e9320 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304b718[];
}

void FUN_1425e9320(void* self)
{
    *(void**)self = DAT_14304b718;
}
}   // namespace f4m_1425e9320

// @f4 0x1425e9330
namespace f4m_1425e9330 {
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
void FUN_1425e9330(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_1425e9330

// @f4 0x1425e9360
namespace f4m_1425e9360 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425e9360(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425e9360

// @f4 0x1425e9390
namespace f4m_1425e9390 {
extern void (*DAT_1465a34c0)(void* allocation);

struct ByteBuffer
{
    char* begin;
    char* end;
    char* capacityEnd;
    size_t readOffset;
};

void FUN_1425e9390(ByteBuffer* buffer)
{
    char* allocation = buffer->begin;
    if (allocation != buffer->end)
        buffer->end = allocation;

    buffer->readOffset = 0;
    if (allocation)
    {
        DAT_1465a34c0(allocation);
        buffer->begin = 0;
        buffer->end = 0;
        buffer->capacityEnd = 0;
    }
}
}   // namespace f4m_1425e9390

// @f4 0x1425e93e0
namespace f4m_1425e93e0 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_1425e93e0(ArrayBuffer* buffer)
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
}   // namespace f4m_1425e93e0

// @f4 0x1425e9430
namespace f4m_1425e9430 {
void FUN_1425ddfd0(void* criticalSection);
void FUN_1425ddfe0(void* criticalSection);
extern void (*DAT_1465a34c0)(void*);

namespace bnet {

class ConfigurationEntry;

namespace _impl {

template <typename T>
void DeleteObject(T* ptr) {
    if (ptr) {
        ptr->~T();
        DAT_1465a34c0(ptr);
    }
}

struct RefCountedMutex {
    virtual ~RefCountedMutex() {}

    volatile long refCount;
    uint32_t pad0C;
    uint8_t criticalSection[40];

    void Lock() {
        FUN_1425ddfd0(criticalSection);
    }

    void Unlock() {
        FUN_1425ddfe0(criticalSection);
    }

    void Release() {
        if (_InterlockedDecrement(&refCount) <= 0) {
            DeleteObject(this);
        }
    }
};

struct MutexPtr {
    RefCountedMutex* ptr;

    void Release() {
        ptr->Release();
    }
};

struct ScopedMutexLock {
    RefCountedMutex* mutex;

    explicit ScopedMutexLock(RefCountedMutex* m) : mutex(m) {
        if (mutex) {
            mutex->Lock();
        }
    }

    ~ScopedMutexLock() {
        if (mutex) {
            mutex->Unlock();
        }
    }
};

struct ObserverEntry {
    void* vtable;
    void* observable;
    RefCountedMutex* mutex;
};

template <typename T, size_t InlineCapacity>
struct SmallVector {
    T* heapBegin;
    T* heapEnd;
    T* heapCapacity;
    size_t count;
    T inlineStorage[InlineCapacity];

    T* Begin() {
        return (heapBegin != heapEnd) ? heapBegin : inlineStorage;
    }

    T* End() {
        return (heapBegin != heapEnd) ? (heapBegin + count) : (inlineStorage + count);
    }

    ~SmallVector() {
        if (heapBegin != heapEnd) {
            heapEnd = heapBegin;
        }
        count = 0;
        if (heapBegin) {
            DAT_1465a34c0(heapBegin);
            heapBegin = 0;
            heapEnd = 0;
            heapCapacity = 0;
        }
    }
};

// src: RTTI (??_7?$OneToManyObservable@VConfigurationEntry@bnet@@@_impl@bnet@@6B@)
template <typename T>
class OneToManyObservable {
public:
    virtual ~OneToManyObservable();

    SmallVector<ObserverEntry*, 10> observers;
    MutexPtr mutex;
};

template <>
OneToManyObservable<ConfigurationEntry>::~OneToManyObservable() {
    {
        ScopedMutexLock lock(mutex.ptr);
        ObserverEntry** it = observers.Begin();
        ObserverEntry** end = observers.End();
        for (; it != end; ++it) {
            ObserverEntry* observer = *it;
            ScopedMutexLock observerLock(observer->mutex);
            observer->observable = 0;
        }
    }
    mutex.Release();
}

}  // namespace _impl
}  // namespace bnet
}   // namespace f4m_1425e9430

// @f4 0x1425e9560
namespace f4m_1425e9560 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425e9560(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425e9560

// @f4 0x1425e9590
namespace f4m_1425e9590 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425e9590(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425e9590

// @f4 0x1425e95c0
namespace f4m_1425e95c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x140];
    void* m168; // +0x168
    void* m170; // +0x170
    uint8_t pad178[0x1f58];
    void* m20d0; // +0x20d0
    void* m20d8; // +0x20d8
    uint8_t pad20e0[0x1f58];
    void* m4038; // +0x4038
    void* m4040; // +0x4040
    uint8_t pad4048[0x1f58];
    void* m5fa0; // +0x5fa0
    void* m5fa8; // +0x5fa8
    uint8_t pad5fb0[0x1f58];
    void* m7f08; // +0x7f08
    void* m7f10; // +0x7f10
};

extern unsigned char DAT_14304b718[];
extern unsigned char DAT_14304b740[];
extern void (*DAT_1465a34c0)(void*);

void FUN_1425e95c0(Object* apArg1)
{
    apArg1->m7f10 = DAT_14304b718;
    apArg1->m7f08 = DAT_14304b740;
    (&apArg1->m5fa8)[0] = DAT_14304b718;
    apArg1->m5fa0 = DAT_14304b740;
    (&apArg1->m4040)[0] = DAT_14304b718;
    apArg1->m4038 = DAT_14304b740;
    (&apArg1->m20d8)[0] = DAT_14304b718;
    apArg1->m20d0 = DAT_14304b740;
    (&apArg1->m170)[0] = DAT_14304b718;
    (&apArg1->m168)[0] = DAT_14304b740;
    if (apArg1->m8 != apArg1->m10)
    {
        apArg1->m10 = apArg1->m8;
    }
    void* value = apArg1->m8;
    apArg1->m20 = 0;
    if (value != 0)
    {
        DAT_1465a34c0(value);
        apArg1->m8 = 0;
        apArg1->m10 = 0;
        apArg1->m18 = 0;
    }
}
}   // namespace f4m_1425e95c0

// @f4 0x1425e9660
namespace f4m_1425e9660 {
struct DispatchObject1425e9660 { const void* dispatch; };
extern const char DAT_14304b6b8[];
void FUN_1425e9430(DispatchObject1425e9660* self);

void FUN_1425e9660(DispatchObject1425e9660* self)
{
    self->dispatch = DAT_14304b6b8;
    FUN_1425e9430(self);
}
}   // namespace f4m_1425e9660

// @f4 0x1425e9670
namespace f4m_1425e9670 {
struct DispatchObject1425e9670 { const void* dispatch; };
extern const char DAT_14304b6b8[];
void FUN_1425e9430(DispatchObject1425e9670* self);

void FUN_1425e9670(DispatchObject1425e9670* self)
{
    self->dispatch = DAT_14304b6b8;
    FUN_1425e9430(self);
}
}   // namespace f4m_1425e9670

// @f4 0x1425e9680
namespace f4m_1425e9680 {
struct DispatchObject1425e9680 { const void* dispatch; };
extern const char DAT_14304b6b8[];
void FUN_1425e9430(DispatchObject1425e9680* self);

void FUN_1425e9680(DispatchObject1425e9680* self)
{
    self->dispatch = DAT_14304b6b8;
    FUN_1425e9430(self);
}
}   // namespace f4m_1425e9680

// @f4 0x1425e9690
namespace f4m_1425e9690 {
struct DispatchObject1425e9690 { const void* dispatch; };
extern const char DAT_14304b6b8[];
void FUN_1425e9430(DispatchObject1425e9690* self);

void FUN_1425e9690(DispatchObject1425e9690* self)
{
    self->dispatch = DAT_14304b6b8;
    FUN_1425e9430(self);
}
}   // namespace f4m_1425e9690

// @f4 0x1425e96a0
namespace f4m_1425e96a0 {
struct DispatchObject1425e96a0 { const void* dispatch; };
extern const char DAT_14304b6b8[];
void FUN_1425e9430(DispatchObject1425e96a0* self);

void FUN_1425e96a0(DispatchObject1425e96a0* self)
{
    self->dispatch = DAT_14304b6b8;
    FUN_1425e9430(self);
}
}   // namespace f4m_1425e96a0

// @f4 0x1425e96b0
namespace f4m_1425e96b0 {
extern "C" void* DAT_14304b6b8;
extern "C" void* DAT_1465a34c0;
extern "C" void FUN_1425e9430(void* self);

struct ConfigurationEntry_1425e96b0 {
    void* vtable;
    uint8_t unk08[0x88];
    void* unk90;
    void* unk98;
    void* unkA0;
};

extern "C" void FUN_1425e96b0(ConfigurationEntry_1425e96b0* self)
{
    void* p = self->unk90;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->unk90 = nullptr;
        self->unk98 = nullptr;
        self->unkA0 = nullptr;
    }
    self->vtable = &DAT_14304b6b8;
    FUN_1425e9430(self);
}
}   // namespace f4m_1425e96b0

// @f4 0x1425e9700
namespace f4m_1425e9700 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304b740[];
}

void FUN_1425e9700(void* self)
{
    *(void**)self = DAT_14304b740;
}
}   // namespace f4m_1425e9700

// @f4 0x1425e9710
namespace f4m_1425e9710 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304b718[];
}

void FUN_1425e9710(void* self)
{
    *(void**)self = DAT_14304b718;
}
}   // namespace f4m_1425e9710

// @f4 0x1425e9720
namespace f4m_1425e9720 {
extern void* DAT_14304b680[]; // ??_7RefCount@_impl@bnet@@6B@

namespace bnet
{
    namespace _impl
    {
        // src: RTTI (bnet::_impl::RefCount: a vtable and an atomic count)
        struct RefCount
        {
            void FUN_1425e9720(); // destructor body

            void**        vtable; // 0x00
            volatile long count;  // 0x08
        };

        // Reinstalls the vtable and reads the count atomically (a fence on the way out).
        void RefCount::FUN_1425e9720()
        {
            vtable = DAT_14304b680;
            _InterlockedOr(&count, 0);
        }
    }
}
}   // namespace f4m_1425e9720

// @f4 0x1425e9730
namespace f4m_1425e9730 {
void FUN_1425ddfc0(void* mutex);

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
class RefCount {
public:
    virtual ~RefCount() { _InterlockedOr(&m_refs, 0); }

    volatile long m_refs;   // src: reasoned
};

class SharedMutex : public RefCount {
protected:
    virtual ~SharedMutex();

    char m_mutex[0x10];   // src: reasoned
};

SharedMutex::~SharedMutex()
{
    FUN_1425ddfc0(m_mutex);
}

}
}
}   // namespace f4m_1425e9730

// @f4 0x1425e9770
namespace f4m_1425e9770 {
struct BnetBuffer_1425e9770;
void FUN_1425e9d50(BnetBuffer_1425e9770* self);
struct BnetBuffer_1425e9770 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_1425e9770& Reset();
};
BnetBuffer_1425e9770& BnetBuffer_1425e9770::Reset() { Clear(); FUN_1425e9d50(this); return *this; }
}   // namespace f4m_1425e9770

// @f4 0x1425e97a0
namespace f4m_1425e97a0 {
struct BnetBuffer_1425e97a0;
void FUN_1425e9d50(BnetBuffer_1425e97a0* self);
struct BnetBuffer_1425e97a0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_1425e97a0& Reset();
};
BnetBuffer_1425e97a0& BnetBuffer_1425e97a0::Reset() { Clear(); FUN_1425e9d50(this); return *this; }
}   // namespace f4m_1425e97a0

// @f4 0x1425e9800
namespace f4m_1425e9800 {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char DAT_14304b718[],DAT_14304b740[];
struct Object {const void* vtable0;const void* vtable8;Object* FUN_1425e9800(unsigned);};
Object* Object::FUN_1425e9800(unsigned flags){vtable8=DAT_14304b718;vtable0=DAT_14304b740;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9800

// @f4 0x1425e9840
namespace f4m_1425e9840 {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char DAT_14304b718[],DAT_14304b740[];
struct Object {const void* vtable0;const void* vtable8;Object* FUN_1425e9840(unsigned);};
Object* Object::FUN_1425e9840(unsigned flags){vtable8=DAT_14304b718;vtable0=DAT_14304b740;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9840

// @f4 0x1425e9880
namespace f4m_1425e9880 {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char DAT_14304b718[],DAT_14304b740[];
struct Object {const void* vtable0;const void* vtable8;Object* FUN_1425e9880(unsigned);};
Object* Object::FUN_1425e9880(unsigned flags){vtable8=DAT_14304b718;vtable0=DAT_14304b740;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9880

// @f4 0x1425e98c0
namespace f4m_1425e98c0 {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char DAT_14304b718[],DAT_14304b740[];
struct Object {const void* vtable0;const void* vtable8;Object* FUN_1425e98c0(unsigned);};
Object* Object::FUN_1425e98c0(unsigned flags){vtable8=DAT_14304b718;vtable0=DAT_14304b740;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e98c0

// @f4 0x1425e9900
namespace f4m_1425e9900 {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char DAT_14304b718[],DAT_14304b740[];
struct Object {const void* vtable0;const void* vtable8;Object* FUN_1425e9900(unsigned);};
Object* Object::FUN_1425e9900(unsigned flags){vtable8=DAT_14304b718;vtable0=DAT_14304b740;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9900

// @f4 0x1425e9940
namespace f4m_1425e9940 {
void FUN_140003110(void *object);

extern void *DAT_14304b718;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1425e9940(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_14304b718;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1425e9940

// @f4 0x1425e9970
namespace f4m_1425e9970 {
struct DispatchReleaser1425e9970 { const void* dispatch; };
extern const char DAT_14304b718[];
void FUN_140003110(DispatchReleaser1425e9970* self);

DispatchReleaser1425e9970* FUN_1425e9970(DispatchReleaser1425e9970* self, uint32_t flags)
{
    self->dispatch = DAT_14304b718;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425e9970

// @f4 0x1425e99a0
namespace f4m_1425e99a0 {
void FUN_1425e9430(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425e99a0(void* apArg1, int apArg2)
{
    FUN_1425e9430(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425e99a0

// @f4 0x1425e99d0
namespace f4m_1425e99d0 {
void FUN_1425e95c0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425e99d0(void* apArg1, int apArg2)
{
    FUN_1425e95c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425e99d0

// @f4 0x1425e9a00
namespace f4m_1425e9a00 {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char DAT_14304b6b8[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void FUN_1425e9430();Object* FUN_1425e9a00(unsigned);};
Object* Object::FUN_1425e9a00(unsigned flags){vtable=DAT_14304b6b8;FUN_1425e9430();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9a00

// @f4 0x1425e9a40
namespace f4m_1425e9a40 {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char DAT_14304b6b8[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void FUN_1425e9430();Object* FUN_1425e9a40(unsigned);};
Object* Object::FUN_1425e9a40(unsigned flags){vtable=DAT_14304b6b8;FUN_1425e9430();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9a40

// @f4 0x1425e9a80
namespace f4m_1425e9a80 {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char DAT_14304b6b8[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void FUN_1425e9430();Object* FUN_1425e9a80(unsigned);};
Object* Object::FUN_1425e9a80(unsigned flags){vtable=DAT_14304b6b8;FUN_1425e9430();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9a80

// @f4 0x1425e9ac0
namespace f4m_1425e9ac0 {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char DAT_14304b6b8[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void FUN_1425e9430();Object* FUN_1425e9ac0(unsigned);};
Object* Object::FUN_1425e9ac0(unsigned flags){vtable=DAT_14304b6b8;FUN_1425e9430();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9ac0

// @f4 0x1425e9b00
namespace f4m_1425e9b00 {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char DAT_14304b6b8[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void FUN_1425e9430();Object* FUN_1425e9b00(unsigned);};
Object* Object::FUN_1425e9b00(unsigned flags){vtable=DAT_14304b6b8;FUN_1425e9430();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9b00

// @f4 0x1425e9b40
namespace f4m_1425e9b40 {
void FreeDefaultAlignedAllocation(void* apMemory);

extern void (*DAT_1465a34c0)(void* apMemory);   // allocator free routine

namespace bnet
{
    namespace _impl
    {
        template <class T>
        class OneToManyObservable
        {
        public:
            virtual ~OneToManyObservable();

            char observers[0x88];
        };
    }

    // Owned character buffer: begin, end and capacity pointers.
    class StringBuffer
    {
    public:
        ~StringBuffer()
        {
            if (pBegin)
            {
                DAT_1465a34c0(pBegin);
                pBegin = 0;
                pEnd = 0;
                pCapacityEnd = 0;
            }
        }

        char* pBegin;         // 0x00
        char* pEnd;           // 0x08
        char* pCapacityEnd;   // 0x10
    };

    class ConfigurationEntry : public _impl::OneToManyObservable<ConfigurationEntry>
    {
    public:
        virtual ~ConfigurationEntry() {}
    };

    class ConfigurationEntryString : public ConfigurationEntry
    {
    public:
        void* FUN_1425e9b40(unsigned int auiFlags);   // scalar deleting destructor

        StringBuffer value;   // 0x90
    };

    void* ConfigurationEntryString::FUN_1425e9b40(unsigned int auiFlags)
    {
        this->ConfigurationEntryString::~ConfigurationEntryString();
        if (auiFlags & 1)
            FreeDefaultAlignedAllocation(this);
        return this;
    }
}
}   // namespace f4m_1425e9b40

// @f4 0x1425e9bc0
namespace f4m_1425e9bc0 {
struct DispatchReleaser1425e9bc0 { const void* dispatch; };
extern const char DAT_14304b740[];
void FUN_140003110(DispatchReleaser1425e9bc0* self);

DispatchReleaser1425e9bc0* FUN_1425e9bc0(DispatchReleaser1425e9bc0* self, uint32_t flags)
{
    self->dispatch = DAT_14304b740;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425e9bc0

// @f4 0x1425e9bf0
namespace f4m_1425e9bf0 {
struct DispatchReleaser1425e9bf0 { const void* dispatch; };
extern const char DAT_14304b718[];
void FUN_140003110(DispatchReleaser1425e9bf0* self);

DispatchReleaser1425e9bf0* FUN_1425e9bf0(DispatchReleaser1425e9bf0* self, uint32_t flags)
{
    self->dispatch = DAT_14304b718;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425e9bf0

// @f4 0x1425e9c20
namespace f4m_1425e9c20 {
void FreeDefaultAlignedAllocation(void* block);

extern void* DAT_14304b680[]; // ??_7RefCount@_impl@bnet@@6B@

namespace bnet
{
    namespace _impl
    {
        // src: RTTI (bnet::_impl::RefCount: a vtable and an atomic count)
        struct RefCount
        {
            RefCount* FUN_1425e9c20(uint32_t flags); // deleting destructor

            void**        vtable; // 0x00
            volatile long count;  // 0x08
        };

        // Reinstalls the vtable, reads the count atomically, then frees the object when bit 0 is set.
        RefCount* RefCount::FUN_1425e9c20(uint32_t flags)
        {
            vtable = DAT_14304b680;
            _InterlockedOr(&count, 0);
            if (flags & 1)
            {
                FreeDefaultAlignedAllocation(this);
            }
            return this;
        }
    }
}
}   // namespace f4m_1425e9c20

// @f4 0x1425e9c50
namespace f4m_1425e9c50 {
extern void FUN_1425ddfc0(void*);
extern void FreeDefaultAlignedAllocation(void*);
namespace bnet { namespace _impl {
class RefCount { public: virtual ~RefCount() { _InterlockedOr(&count,0); } long count; unsigned int reserved; };
class SharedMutex : public RefCount { public: unsigned __int64 storage[1]; virtual ~SharedMutex() { FUN_1425ddfc0(storage); } };
}}
void* FUN_1425e9c50(bnet::_impl::SharedMutex* object,unsigned int flags) {
 object->bnet::_impl::SharedMutex::~SharedMutex();
 if(flags & 1) FreeDefaultAlignedAllocation(object);
 return object;
}
}   // namespace f4m_1425e9c50

// @f4 0x1425e9cb0
namespace f4m_1425e9cb0 {
// Minimal stand-in for the fixed-size pool's implementation object.
struct FixedPoolImpl {
    char reserved0[8];
    void* (*allocate)(int size);
    char reserved1[0x5478 - 0x10];
    void* slots[50];
    int cursor;
};

void* FUN_1425e9cb0(FixedPoolImpl* self) {
    int index = self->cursor;
    void* entry = self->slots[index];
    if (entry == nullptr) {
        return self->allocate(0x1b0);
    }
    self->slots[index] = nullptr;
    ++self->cursor;
    if (self->cursor >= 50) {
        self->cursor = 0;
    }
    return entry;
}
}   // namespace f4m_1425e9cb0

// @f4 0x1425e9d00
namespace f4m_1425e9d00 {
// Minimal stand-in for ?$FixedPool@$0JI@$0DC@@_impl@bnet: only the fields this
// function touches. src: offsets derived from the function's memory accesses.
struct FixedPoolImpl {
    void* vtable;                          // +0x000
    void* (*allocateBlock)(unsigned int);  // +0x008
    unsigned char reserved[0x1dc8 - 0x10];
    void* blocks[0x32];                    // +0x1dc8
    int index;                             // +0x1f58
};

void* FUN_1425e9d00(FixedPoolImpl* self) {
    const int idx = self->index;
    void* block = self->blocks[idx];
    if (block == nullptr) return self->allocateBlock(0x98);
    self->blocks[idx] = nullptr;
    ++self->index;
    if (self->index >= 0x32) self->index = 0;
    return block;
}
}   // namespace f4m_1425e9d00

// @f4 0x1425e9d50
namespace f4m_1425e9d50 {
struct FixedString;
struct LogSink;
extern LogSink* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const char DAT_1430383c0[];

size_t FUN_14259b740(const char* text);
void FUN_1425e9dc0(FixedString* destination, const char* text, size_t length);
void FUN_142577820(int severity, const char* category, const char* message, ...);

void FUN_1425e9d50(FixedString* destination, const char* text)
{
    if (!text)
    {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
    }
    else
    {
        size_t length = FUN_14259b740(text);
        FUN_1425e9dc0(destination, text, length);
    }
}
}   // namespace f4m_1425e9d50

// @f4 0x1425e9dc0
namespace f4m_1425e9dc0 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];
extern void FUN_142577820(int32_t level, const char* tag, const char* msg);

struct DynFixedString_1425e9dc0 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x100];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0xff);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void FUN_14259b0e0(DynFixedString_1425e9dc0* self, size_t needed);

void DynFixedString_1425e9dc0::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            FUN_14259b0e0(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_1425e9dc0

// @f4 0x1425e9f60
namespace f4m_1425e9f60 {
struct _1425e9f60_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_1425eb100(_1425e9f60_Holder* self, size_t n);
extern "C" void __fastcall FUN_1425eb190(_1425e9f60_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1425e9f60_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425eb100(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_1425eb190(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_1425eb190(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1425e9f60
