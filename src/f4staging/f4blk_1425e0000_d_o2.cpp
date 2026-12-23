// src/f4staging/f4blk_1425e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <xutility>
#include <intrin.h>

// @f4 0x1425ed090
namespace f4m_1425ed090 {
// Job smart pointer: the object plus the function that destroys it.
struct UniquePtrJob
{
    void* object;
    void (*destroy)(void*);
};

// bnet::_impl::FixedVector<bnet::UniquePtr<bnet::Job>, 10, 1,
//     bnet::_impl::StdAllocator<bnet::UniquePtr<bnet::Job>>>  // src: PDB 1.10.155
class FixedVector
{
public:
    UniquePtrJob* first;     // heap storage begin
    UniquePtrJob* last;      // heap storage end
    UniquePtrJob* allocated; // heap storage capacity end
    size_t inlineCount;
    UniquePtrJob inlineItems[10];
};

// std::vector<bnet::UniquePtr<bnet::Job>, bnet::_impl::StdAllocator<...>>::clear
void FUN_1425ed130();

// Empties the vector's heap storage when it spilled, otherwise destroys the
// objects in the inline slots one by one.  // src: PDB 1.10.155
void FUN_1425ed090(FixedVector* a)
{
    if (a->first == a->last)
    {
        size_t i = 0;
        if (i < a->inlineCount)
        {
            UniquePtrJob* item = a->inlineItems;
            do
            {
                if (item->destroy != nullptr)
                    item->destroy(item->object);
                item->object = nullptr;
                ++i;
                ++item;
            } while (i < a->inlineCount);
        }
        else
        {
            a->inlineCount = 0;
            return;
        }
        a->inlineCount = 0;
    }
    else
    {
        FUN_1425ed130();
        a->inlineCount = 0;
    }
}
}   // namespace f4m_1425ed090

// @f4 0x1425ed130
namespace f4m_1425ed130 {
struct Object_1425ed130;
struct Object2_1425ed130;

struct Object_1425ed130
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2_1425ed130
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void FUN_1425ed130(Object_1425ed130* apArg1)
{
    Object2_1425ed130* end = (Object2_1425ed130*)apArg1->m8;
    Object2_1425ed130* cur = (Object2_1425ed130*)apArg1->m0;
    if (cur != end)
    {
        do
        {
            if (cur != 0)
            {
                if (cur->m8 != 0)
                {
                    ((void* (*)(void*))cur->m8)(cur->m0);
                }
                cur->m0 = 0;
            }
            ++cur;
        } while (cur != end);
    }
    apArg1->m8 = apArg1->m0;
}
}   // namespace f4m_1425ed130

// @f4 0x1425ed250
namespace f4m_1425ed250 {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator FUN_1425ed250(Iterator from, Iterator to);
};

Entry* FUN_1425ebb40(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_1425b0c30(EntryArray* array, Entry* from, Entry* to);
void FUN_1425ed130(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_1425ed250(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_1425ed130(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_1425ebb40(to.position, last, from.position, from);
        FUN_1425b0c30(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_1425ed250

// @f4 0x1425ed330
namespace f4m_1425ed330 {
// src: reasoned name unknown; kept as the placeholder.

// A movable pair of pointers: moving leaves the source empty.
struct Element1425ed330 {
    void* first;
    void* second;

    Element1425ed330(Element1425ed330& arOther) : first(arOther.first), second(arOther.second)
    {
        arOther.first = 0;
        arOther.second = 0;
    }
};

// Up to ten elements live inline; past that they move to a heap vector.
struct SmallVector1425ed330 {
    Element1425ed330* heapBegin;
    Element1425ed330* heapEnd;
    Element1425ed330* heapCapacity;
    size_t count;
    uint8_t inlineStorage[10 * sizeof(Element1425ed330)];

    void FUN_1425ed330(Element1425ed330& arElement);
};

void FUN_1425eca70(SmallVector1425ed330* apVector, size_t auiCount);
void FUN_1425ed3c0(SmallVector1425ed330* apVector, Element1425ed330& arElement);

// Appends an element, moving it into the inline storage while it fits.
void SmallVector1425ed330::FUN_1425ed330(Element1425ed330& arElement)
{
    if (heapBegin != heapEnd) {
        FUN_1425ed3c0(this, arElement);
    } else {
        size_t newCount = count + 1;
        if (newCount > 10) {
            FUN_1425eca70(this, newCount);
            FUN_1425ed3c0(this, arElement);
        } else {
            new (reinterpret_cast<Element1425ed330*>(inlineStorage) + newCount - 1) Element1425ed330(arElement);
            ++count;
            return;
        }
    }
    count = heapEnd - heapBegin;
}
}   // namespace f4m_1425ed330

// @f4 0x1425ed3c0
namespace f4m_1425ed3c0 {
extern "C" void FUN_1425ecf50(void* self, int32_t flag);

struct Container_1425ed3c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1425ed3c0(Container_1425ed3c0* self, uint64_t param)
{
    uint64_t end = self->unk08;
    uint64_t ptr;

    if (param < end && self->unk00 <= param) {
        ptr = param - self->unk00;
        if (end == self->unk10) {
            FUN_1425ecf50(self, 1);
        }
        ptr = (ptr & 0xFFFFFFFFFFFFFFF0ULL) + self->unk00;
    } else {
        if (end == self->unk10) {
            FUN_1425ecf50(self, 1);
        }
        ptr = param;
    }

    uint64_t dst = self->unk08;
    if (dst != 0) {
        *(uint64_t*)dst = *(uint64_t*)ptr;
        *(uint64_t*)(dst + 8) = *(uint64_t*)(ptr + 8);
        *(uint64_t*)ptr = 0;
        *(uint64_t*)(ptr + 8) = 0;
    }
    self->unk08 += 0x10;
}
}   // namespace f4m_1425ed3c0

// @f4 0x1425ed450
namespace f4m_1425ed450 {
struct _1425ed450_Item {
    uint8_t data[0x10];
};

extern "C" void __fastcall FUN_1425ece70(void* v, size_t n);

struct _1425ed450_Vec {
    _1425ed450_Item* first;
    _1425ed450_Item* last;
    _1425ed450_Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0xfffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_1425ece70(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 10;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1425ed450_Helper {
    // src: reasoned name
    static void EnsureVecCap_1425ed450(_1425ed450_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1425ed450_Helper::EnsureVecCap_1425ed450(_1425ed450_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_1425ed450

// @f4 0x1425ed4b0
namespace f4m_1425ed4b0 {
uint64_t FUN_1425ece70();

extern unsigned char DAT_142c67f50[];

uint64_t FUN_1425ed4b0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 4)) >= arg2)) {
        if (!(arg2 <= 0xfffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c67f50)));
        }
        return FUN_1425ece70();
    }
    return static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 4));
}
}   // namespace f4m_1425ed4b0

// @f4 0x1425ed4f0
namespace f4m_1425ed4f0 {
// Callback table with a small inline buffer of sixteen slots.
struct CallbackSlot1425ed4f0 {
    void* object;
    void (*release)(void*);
};

inline void ClearSlot1425ed4f0(CallbackSlot1425ed4f0* slot) {
    if (slot) {
        slot->object = 0;
        slot->release = 0;
    }
}

struct CallbackTable1425ed4f0 {
    CallbackSlot1425ed4f0* begin;
    CallbackSlot1425ed4f0* end;
    CallbackSlot1425ed4f0* capacity;
    uint64_t count;
    CallbackSlot1425ed4f0 slots[1];
};

extern void FUN_1425ed610(CallbackTable1425ed4f0* table, uint64_t count);
extern void FUN_1425eca70(CallbackTable1425ed4f0* table, uint64_t count);

void FUN_1425ed4f0(CallbackTable1425ed4f0* table, uint64_t count)
{
    if (table->begin != table->end) {
        FUN_1425ed610(table, count);
        table->count = static_cast<uint64_t>(table->end - table->begin);
        return;
    }

    if (count > table->count) {
        if (count > 10) {
            FUN_1425eca70(table, count);
            FUN_1425ed610(table, count);
            table->count = static_cast<uint64_t>(table->end - table->begin);
            return;
        }
        const uint64_t current = table->count;
        for (uint64_t i = current; i < count; ++i) {
            ClearSlot1425ed4f0(&table->slots[i]);
        }
    } else {
        for (uint64_t i = count; i < table->count; ++i) {
            CallbackSlot1425ed4f0& slot = table->slots[i];
            if (slot.release)
                slot.release(slot.object);
            slot.object = 0;
        }
    }
    table->count = count;
}
}   // namespace f4m_1425ed4f0

// @f4 0x1425ed610
namespace f4m_1425ed610 {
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

// src: PDB 1.10.155
class Job;

template <class T>
class UniquePtr
{
    void* unk00;
    void* unk08;
};

typedef UniquePtr<Job> UniquePtrJob;
}

typedef std::vector<bnet::UniquePtrJob, bnet::_impl::StdAllocator<bnet::UniquePtrJob> > JobVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::UniquePtrJob> > JobAlloc;

bnet::UniquePtrJob* FUN_1425ebb40(bnet::UniquePtrJob* first, bnet::UniquePtrJob* last, bnet::UniquePtrJob* dest,
                                   std::_Nonscalar_ptr_iterator_tag tag);
void FUN_1425ebde0(bnet::UniquePtrJob* first, size_t count, JobAlloc& al, bnet::UniquePtrJob* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::UniquePtrJob* first, size_t count, JobAlloc& al)
{
    FUN_1425ebde0(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

struct JobVector : JobVec
{
    void FUN_1425ed130();
    void FUN_1425b0d40();  // _Tidy
    void FUN_1425b0c30(bnet::UniquePtrJob* first, bnet::UniquePtrJob* last);
    void FUN_1425ece70(size_t count);
    void FUN_1425ed610(size_t _Newsize);
};

// src: PDB 1.10.155
// std::vector<bnet::UniquePtr<bnet::Job>, bnet::_impl::StdAllocator<bnet::UniquePtr<bnet::Job> > >::resize
void JobVector::FUN_1425ed610(size_t _Newsize)
{
    if (_Newsize < size())
    {
        bnet::UniquePtrJob* newLast = this->_Myfirst + _Newsize;
        if (newLast == this->_Myfirst)
            FUN_1425ed130();
        else if (newLast != this->_Mylast)
        {
            bnet::UniquePtrJob* ptr = FUN_1425ebb40(this->_Mylast, this->_Mylast, newLast, std::_Ptr_cat(this->_Mylast, newLast));
            FUN_1425b0c30(ptr, this->_Mylast);
            this->_Mylast = ptr;
        }
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        size_t _Count = _Newsize - size();
        if (_Unused_capacity() < _Count)
        {
            if (max_size() - size() < _Count)
                _Xlen();
            size_t wanted = size() + _Count;
            size_t capacity = this->capacity();
            capacity = max_size() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
            if (capacity < wanted)
                capacity = wanted;
            FUN_1425ece70(capacity);
        }
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            FUN_1425b0d40();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_1425ed610

// @f4 0x1425ed7b0
namespace f4m_1425ed7b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425ed7b0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425ed7b0

// @f4 0x1425ed7e0
namespace f4m_1425ed7e0 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" void* DAT_1465a34c0;

struct Cls_1425ed7e0 {
    void* unk00;
    void* handle;
};

extern "C" void FUN_1425ed7e0(Cls_1425ed7e0* self)
{
    if (self->handle != nullptr) {
        WaitForSingleObject(self->handle, 0xFFFFFFFFU);
        CloseHandle(self->handle);
        self->handle = nullptr;
    }
    void* obj = self->unk00;
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, int);
        Fn fn = reinterpret_cast<Fn>(vtbl[0]);
        fn(obj, 0);
        typedef void (*Fn2)(void*);
        Fn2 fn2 = reinterpret_cast<Fn2>(DAT_1465a34c0);
        fn2(obj);
    }
}
}   // namespace f4m_1425ed7e0

// @f4 0x1425ed840
namespace f4m_1425ed840 {
// FUN_1425ed840: starts the worker thread (2 MB stack) running FUN_1425ed9a0 on this object
// and records its handle and id; returns 0, or the last-error result when either step fails.

extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* a_attributes, unsigned long long a_stackSize,
                                                              unsigned long(__stdcall* a_start)(void*),
                                                              void* a_parameter, unsigned long a_flags,
                                                              unsigned long* a_threadId);
extern "C" __declspec(dllimport) unsigned long __stdcall GetThreadId(void* a_thread);

unsigned long __stdcall FUN_1425ed9a0(void* a_parameter);
int FUN_142643170();

struct WorkerThread
{
    int FUN_1425ed840();

    void* unk00;
    void* handle;
    unsigned long id;
};

int WorkerThread::FUN_1425ed840()
{
    handle = CreateThread(0, 0x200000, FUN_1425ed9a0, this, 0, 0);
    if (!handle) {
        return FUN_142643170();
    }
    id = GetThreadId(handle);
    if (!id) {
        return FUN_142643170();
    }
    return 0;
}
}   // namespace f4m_1425ed840

// @f4 0x1425ed8a0
namespace f4m_1425ed8a0 {
extern "C" {
typedef unsigned long (__stdcall* ThreadStartRoutine)(void*);
__declspec(dllimport) void* __stdcall CreateThread(
    void* threadAttributes,
    size_t stackSize,
    ThreadStartRoutine startAddress,
    void* parameter,
    uint32_t creationFlags,
    uint32_t* threadId);
__declspec(dllimport) uint32_t __stdcall GetThreadId(void* thread);
__declspec(dllimport) size_t __stdcall SetThreadAffinityMask(void* thread, size_t threadAffinityMask);
__declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int priority);
}

extern unsigned long __stdcall FUN_1425ed9a0(void* arg);
extern uint64_t FUN_142643170();

extern const size_t DAT_14304b070;
extern const int DAT_14304b078;

struct ThreadObject {
    uint64_t pad0;
    void* handle;
    uint32_t threadId;

    uint64_t FUN_1425ed8a0(size_t affinityMask, int priority);
};

uint64_t ThreadObject::FUN_1425ed8a0(size_t affinityMask, int priority) {
    handle = CreateThread(nullptr, 0x200000, &FUN_1425ed9a0, this, 0, nullptr);
    if (!handle || (threadId = GetThreadId(handle)) == 0) {
        uint64_t err = FUN_142643170();
        if (err != 0) {
            return err;
        }
    }
    if (handle) {
        if (affinityMask != DAT_14304b070) {
            if (!SetThreadAffinityMask(handle, affinityMask)) {
                return FUN_142643170();
            }
        }
        if (priority != DAT_14304b078) {
            if (!SetThreadPriority(handle, priority)) {
                return FUN_142643170();
            }
        }
    }
    return 0;
}
}   // namespace f4m_1425ed8a0

// @f4 0x1425ed960
namespace f4m_1425ed960 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct FUN_1425ed960_Struct {
    uint64_t unk00;
    void* handle;
};

extern "C" void FUN_1425ed960(FUN_1425ed960_Struct* self)
{
    void* handle = self->handle;
    if (handle != nullptr) {
        WaitForSingleObject(handle, 0xFFFFFFFF);
        CloseHandle(self->handle);
        self->handle = nullptr;
    }
}
}   // namespace f4m_1425ed960

// @f4 0x1425ed9a0
namespace f4m_1425ed9a0 {
struct Target_1425ed9a0 {
    virtual void Unused0();
    virtual void Run();
};

// Runs the second virtual function of the object the holder points to; returns 0.
int FUN_1425ed9a0(Target_1425ed9a0** holder)
{
    (*holder)->Run();
    return 0;
}
}   // namespace f4m_1425ed9a0

// @f4 0x1425ed9c0
namespace f4m_1425ed9c0 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct FUN_1425ed960_Struct {
    uint64_t unk00;
    void* handle;
};

extern "C" void FUN_1425ed9c0(FUN_1425ed960_Struct* self)
{
    void* handle = self->handle;
    if (handle != nullptr) {
        WaitForSingleObject(handle, 0xFFFFFFFF);
        CloseHandle(self->handle);
        self->handle = nullptr;
    }
}
}   // namespace f4m_1425ed9c0

// @f4 0x1425eda60
namespace f4m_1425eda60 {
extern "C" void* FUN_1425ed8a0(void* self, void* a, uint32_t b);
extern "C" void* DAT_1465a34b8;
extern "C" void* DAT_14304cf78;

struct Cls_1425eda60 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
};

extern "C" Cls_1425eda60* FUN_1425eda60(Cls_1425eda60* self, void* a, void* b, void* c, uint32_t d)
{
    void* rsi = a;
    void* rdi = b;
    void* rbp = c;
    void* mem = reinterpret_cast<void*(*)(uint64_t)>(DAT_1465a34b8)(0x18);
    void* obj;
    if (mem != nullptr) {
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mem) + 8) = rsi;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mem) + 0x10) = rdi;
        *reinterpret_cast<void**>(mem) = &DAT_14304cf78;
        obj = mem;
    } else {
        obj = nullptr;
    }
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->unk00 = obj;
    self->unk18 = FUN_1425ed8a0(self, rbp, d);
    return self;
}
}   // namespace f4m_1425eda60

// @f4 0x1425edae0
namespace f4m_1425edae0 {
struct RefCounted_1425edae0
{
    void*         vtable;
    volatile long refCount; // 0x08
};

// A reference passed by value (the caller adds the reference).
struct Ref_1425edae0
{
    RefCounted_1425edae0* object;
};

struct Source_1425edae0
{
    void*                 unk00;
    RefCounted_1425edae0* object; // 0x08
};

struct Object_1425edae0;
void FUN_1425f6c50(Object_1425edae0* object, void* value, Ref_1425edae0 ref);

struct Object_1425edae0
{
    Object_1425edae0* FUN_1425edae0(const Source_1425edae0* source, void* value); // constructor

    void* unk00; // 0x00
    void* unk08; // 0x08
};

Object_1425edae0* Object_1425edae0::FUN_1425edae0(const Source_1425edae0* source, void* value)
{
    unk00 = NULL;
    unk08 = NULL;
    Ref_1425edae0 ref;
    ref.object = source->object;
    if (ref.object)
    {
        _InterlockedIncrement(&ref.object->refCount);
    }
    FUN_1425f6c50(this, value, ref);
    return this;
}
}   // namespace f4m_1425edae0

// @f4 0x1425edb20
namespace f4m_1425edb20 {
extern "C" {
    void FUN_1425ef420(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* FUN_1425edb20(TargetObject* self) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    FUN_1425ef420(self);

    return self;
}
}   // namespace f4m_1425edb20

// @f4 0x1425edb40
namespace f4m_1425edb40 {
extern "C" {
    void FUN_1425ef610(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* FUN_1425edb40(TargetObject* self) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    FUN_1425ef610(self);

    return self;
}
}   // namespace f4m_1425edb40

// @f4 0x1425edb60
namespace f4m_1425edb60 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void FUN_1425ef4c0(Object*, unsigned int);

Object* FUN_1425edb60(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	FUN_1425ef4c0(apThis, 0);
	return apThis;
}
}   // namespace f4m_1425edb60

// @f4 0x1425edb90
namespace f4m_1425edb90 {
extern "C" {
    void FUN_1425ef5a0(void* self, uint32_t param);
}

struct TargetObject_1425edb90 {
    uint64_t field_0;
    uint64_t field_8;
};

void* FUN_1425edb90(void* self) {
    TargetObject_1425edb90* obj = (TargetObject_1425edb90*)self;
    obj->field_0 = 0;
    obj->field_8 = 0;
    FUN_1425ef5a0(self, 0);
    return self;
}
}   // namespace f4m_1425edb90

// @f4 0x1425edbc0
namespace f4m_1425edbc0 {
namespace bnet {
namespace _impl {
template <class T> class StdAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef StdAllocator<U> other;
  };
  T *allocate(size_t);
  void deallocate(T *, size_t);
};
template <class T, int N, int Dynamic, class A = StdAllocator<T>>
class FixedVector;

template <class T, int N, class A> class FixedVector<T, N, 0, A> {
  size_t m_size;
  T m_buffer[N];

public:
  const T *begin() const { return m_buffer; }
  const T *end() const { return m_buffer + m_size; }
  size_t size() const { return m_size; }
};
extern void FUN_1425f6940(void *, size_t);
extern void FUN_1425c2ae0(void *, const int &);
extern void FUN_1425f8540(void *, const unsigned __int64 &);
extern void FUN_1425f3d80(void *, size_t);
extern void FUN_1425f3b00(void *, size_t);
template <class T, int N, class A> class FixedVector<T, N, 1, A> {
  std::vector<T, A> m_dynamicBuffer;
  size_t m_size;
  T m_buffer[N];

public:
  FixedVector() : m_size(0) {}
  ~FixedVector();
  void reserve(size_t count);
  void push_back(const T &value);
};

template <>
inline void FixedVector<unsigned __int64, 4, 1>::reserve(size_t count) {
  size_t capacity = !m_dynamicBuffer.empty() ? m_dynamicBuffer.capacity() : 4;
  if (count > capacity && m_dynamicBuffer.capacity() < count) {
    if (count > m_dynamicBuffer.max_size())
      std::_Xlength_error("vector<T> too long");
    FUN_1425f6940(&m_dynamicBuffer, count);
  }
}
template <> inline void FixedVector<int, 4, 1>::reserve(size_t count) {
  if (count > (!m_dynamicBuffer.empty() ? m_dynamicBuffer.capacity() : 4))
    m_dynamicBuffer.reserve(count);
}
template <>
inline void
FixedVector<unsigned __int64, 4, 1>::push_back(const unsigned __int64 &value) {
  if (!m_dynamicBuffer.empty()) {
    FUN_1425f8540(&m_dynamicBuffer, value);
    m_size = m_dynamicBuffer.size();
  } else {
    size_t size = m_size + 1;
    if (size > 4) {
      FUN_1425f3d80(this, size);
      FUN_1425f8540(&m_dynamicBuffer, value);
      m_size = m_dynamicBuffer.size();
    } else {
      new (m_buffer + (size - 1)) unsigned __int64(value);
      ++m_size;
    }
  }
}
template <> inline void FixedVector<int, 4, 1>::push_back(const int &value) {
  if (!m_dynamicBuffer.empty()) {
    m_dynamicBuffer.push_back(value);
    m_size = m_dynamicBuffer.size();
  } else {
    size_t size = m_size + 1;
    if (size > 4) {
      FUN_1425f3b00(this, size);
      FUN_1425c2ae0(&m_dynamicBuffer, value);
      m_size = m_dynamicBuffer.size();
    } else {
      new (m_buffer + (size - 1)) int(value);
      ++m_size;
    }
  }
}
} // namespace _impl
namespace Network {
class ThreadContainer {
public:
  class ThreadOptions {
    _impl::FixedVector<unsigned __int64, 4, 1> affinity;
    _impl::FixedVector<int, 4, 1> priorities;

  public:
    template <class Affinity, class Priority>
    ThreadOptions(const Affinity &, const Priority &);
  };
};
typedef _impl::FixedVector<unsigned __int64, 32, 0> Affinity;
typedef _impl::FixedVector<int, 32, 0> Priority;
// src: PDB 1.10.155
template <>
ThreadContainer::ThreadOptions::ThreadOptions(const Affinity &cpus,
                                              const Priority &levels) {
  affinity.reserve(cpus.size());
  for (const unsigned __int64 *i = cpus.begin(), *last = cpus.end(); i != last;
       ++i)
    affinity.push_back(*i);
  priorities.reserve(levels.size());
  for (const int *i = levels.begin(), *last = levels.end(); i != last; ++i)
    priorities.push_back(*i);
}
} // namespace Network
} // namespace bnet
}   // namespace f4m_1425edbc0

// @f4 0x1425edff0
namespace f4m_1425edff0 {
struct RefCounted_1425edff0 {
    void* vtable;
    uint32_t unk08;
    volatile long refCount;
};

struct Ptr_1425edff0 {
    void* ptr;
    RefCounted_1425edff0* ref;
};

extern "C" Ptr_1425edff0* FUN_1425edff0(Ptr_1425edff0* self, Ptr_1425edff0* src)
{
    RefCounted_1425edff0* newRef = src->ref;
    void* newPtr = src->ptr;
    if (newRef != nullptr) {
        _InterlockedIncrement(&newRef->refCount);
    }
    RefCounted_1425edff0* oldRef = self->ref;
    if (oldRef != nullptr) {
        if (_InterlockedDecrement(&oldRef->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(oldRef);
            reinterpret_cast<void(*)(RefCounted_1425edff0*)>(vt[1])(oldRef);
        }
    }
    self->ptr = newPtr;
    self->ref = newRef;
    return self;
}
}   // namespace f4m_1425edff0
