// src/f4staging/f4blk_1425f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>

// @f4 0x1425f1100
namespace f4m_1425f1100 {
struct Triplet {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

Triplet* FUN_1425f1100(Triplet* result, uint64_t first, uint64_t second, uint64_t third)
{
    result->first = first;
    result->second = second;
    result->third = third;

    if (third > second)
        _invalid_parameter_noinfo_noreturn();

    return result;
}
}   // namespace f4m_1425f1100

// @f4 0x1425f1160
namespace f4m_1425f1160 {
extern "C" {
    void FUN_1425ef530(void* self, uint32_t param);
}

struct TargetObject_1425edb90 {
    uint64_t field_0;
    uint64_t field_8;
};

void* FUN_1425f1160(void* self) {
    TargetObject_1425edb90* obj = (TargetObject_1425edb90*)self;
    obj->field_0 = 0;
    obj->field_8 = 0;
    FUN_1425ef530(self, 0);
    return self;
}
}   // namespace f4m_1425f1160

// @f4 0x1425f1220
namespace f4m_1425f1220 {
extern "C" void FUN_14257a330(void* self, void* src, void* arg);

struct Src_1425f1220 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Dst_1425f1220 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

extern "C" Dst_1425f1220* FUN_1425f1220(Dst_1425f1220* self, Src_1425f1220* src)
{
    self->unk00 = src->unk00;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    *reinterpret_cast<uint64_t*>(p + 8) = 0;
    *reinterpret_cast<uint8_t*>(p + 0x10) = 0;
    FUN_14257a330(p, reinterpret_cast<uint8_t*>(src) + 0x18, reinterpret_cast<void*>(src->unk10));
    return self;
}
}   // namespace f4m_1425f1220

// @f4 0x1425f1260
namespace f4m_1425f1260 {
extern "C" void FUN_1425f35b0(void* self, void* arg);

struct Cls_1425f1260 {
    void* unk00;
    uint8_t unk08[8];
    void* unk10;
    uint8_t unk18;
};

extern "C" Cls_1425f1260* FUN_1425f1260(Cls_1425f1260* self, void* a, void* b)
{
    self->unk00 = a;
    void* p = &self->unk08;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8) = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x10) = 0;
    void* arg = b;
    FUN_1425f35b0(p, arg);
    return self;
}
}   // namespace f4m_1425f1260

// @f4 0x1425f16d0
namespace f4m_1425f16d0 {
struct ResourceSlot
{
    uint8_t storage[0xa68];
};

struct ResourceSlots
{
    ResourceSlot slots[20];
};

struct ResourceSet
{
    ResourceSlots resources;
    uint64_t runtimeState;
    uint32_t activeCount;
    uint32_t nextSlot;
    void* owner;
    void* resourceTable;
    void* fallbackResource;
};

ResourceSlots* FUN_142643d80(ResourceSlots* destination, const ResourceSlots* source);

ResourceSet* FUN_1425f16d0(ResourceSet* destination, const ResourceSet* source)
{
    FUN_142643d80(&destination->resources, &source->resources);
    destination->activeCount = source->activeCount;
    destination->nextSlot = source->nextSlot;
    destination->owner = source->owner;
    destination->resourceTable = source->resourceTable;
    destination->fallbackResource = source->fallbackResource;
    return destination;
}
}   // namespace f4m_1425f16d0

// @f4 0x1425f1740
namespace f4m_1425f1740 {
struct Arg2;
struct Object;
struct Arg5;
struct Arg4;

struct Arg2
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x1b0];
	unsigned int u1c8;
};

struct Object
{
	char pad00[0xd028];
	unsigned int ud028;
	unsigned int ud02c;
	unsigned __int64 ud030;
	unsigned __int64 ud038;
	unsigned __int64 ud040;
};

struct Arg5
{
	unsigned __int64 u0;
};

struct Arg4
{
	unsigned __int64 u0;
};

void FUN_142643d80();

Object* FUN_1425f1740(Object* apThis, void*, Arg2* apArg2, unsigned __int64 auiArg3, Arg4* apArg4, Arg5* apArg5)
{
	FUN_142643d80();
	apThis->ud028 = apArg2->u14;
	apThis->ud02c = apArg2->u1c8;
	apThis->ud030 = auiArg3;
	apThis->ud038 = apArg5->u0;
	apThis->ud040 = apArg4->u0;
	return apThis;
}
}   // namespace f4m_1425f1740

// @f4 0x1425f18c0
namespace f4m_1425f18c0 {
extern "C" void FUN_1425f1a20(void* self, void* src);

extern "C" void* FUN_1425f18c0(void* self, void* src)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* s = reinterpret_cast<uint8_t*>(src);
    *reinterpret_cast<uint64_t*>(dst) = *reinterpret_cast<uint64_t*>(s);
    *reinterpret_cast<uint64_t*>(dst + 8) = *reinterpret_cast<uint64_t*>(s + 8);
    FUN_1425f1a20(dst + 0x10, s + 0x10);
    *reinterpret_cast<uint64_t*>(dst + 0x80) = *reinterpret_cast<uint64_t*>(s + 0x80);
    return self;
}
}   // namespace f4m_1425f18c0

// @f4 0x1425f1910
namespace f4m_1425f1910 {
struct Object;

struct Member10_Object
{
	char data[0x70];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	Member10_Object k10;
	unsigned __int64 u80;
};

void FUN_1425f1a20(void*, unsigned __int64);

Object* FUN_1425f1910(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	FUN_1425f1a20(&apThis->k10, auiArg3);
	apThis->u80 = 0;
	return apThis;
}
}   // namespace f4m_1425f1910

// @f4 0x1425f1a20
namespace f4m_1425f1a20 {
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

}
}

// bnet::_impl::FixedVector<T, 4, 1, StdAllocator<T> > with 8-byte elements (layout from the PDB of other
// FixedVector instantiations: std::vector base, m_size at 0x18, inline m_buffer at 0x20); operator= is
// named by address.
class FixedVector8_1425f2700 : public std::vector<unsigned __int64, bnet::_impl::StdAllocator<unsigned __int64> >
{
public:
    FixedVector8_1425f2700(const FixedVector8_1425f2700& that) : m_size(0) { FUN_1425f2700(that); }
    FixedVector8_1425f2700& FUN_1425f2700(const FixedVector8_1425f2700& that);   // operator=

    unsigned __int64 m_size;                // 0x18
    unsigned char m_buffer[4 * 8];          // 0x20
};

// the same with 4-byte elements
class FixedVector4_1425f2680 : public std::vector<unsigned int, bnet::_impl::StdAllocator<unsigned int> >
{
public:
    FixedVector4_1425f2680(const FixedVector4_1425f2680& that) : m_size(0) { FUN_1425f2680(that); }
    FixedVector4_1425f2680& FUN_1425f2680(const FixedVector4_1425f2680& that);   // operator=

    unsigned __int64 m_size;                // 0x18
    unsigned char m_buffer[4 * 4];          // 0x20
};

struct Pair_1425f1a20
{
    Pair_1425f1a20(const Pair_1425f1a20& src);

    FixedVector8_1425f2700 first;           // 0x00
    FixedVector4_1425f2680 second;          // 0x40
};

Pair_1425f1a20::Pair_1425f1a20(const Pair_1425f1a20& src)
    : first(src.first), second(src.second)
{
}
}   // namespace f4m_1425f1a20

// @f4 0x1425f1af0
namespace f4m_1425f1af0 {
extern "C" {
    void FUN_1425ddfa0(void* self);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t unk_0x18;
    uint64_t unk_0x20;
    uint64_t field_0x28;
    uint64_t field_0x30;
    uint64_t field_0x38;
};

void* FUN_1425f1af0(void* self) {
    TargetObject* obj = (TargetObject*)self;
    FUN_1425ddfa0(self);
    obj->field_0x28 = 0;
    obj->field_0x30 = 0;
    obj->field_0x38 = 0;
    return self;
}
}   // namespace f4m_1425f1af0

// @f4 0x1425f1b20
namespace f4m_1425f1b20 {
extern "C" {
    void FUN_1425ddfa0(void* self);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t unk_0x18;
    uint64_t unk_0x20;
    uint64_t field_0x28;
    uint64_t field_0x30;
    uint64_t field_0x38;
};

void* FUN_1425f1b20(void* self) {
    TargetObject* obj = (TargetObject*)self;
    FUN_1425ddfa0(self);
    obj->field_0x28 = 0;
    obj->field_0x30 = 0;
    obj->field_0x38 = 0;
    return self;
}
}   // namespace f4m_1425f1b20

// @f4 0x1425f1b50
namespace f4m_1425f1b50 {
extern "C" __declspec(dllimport) void FUN_142c17e88(void* self, const void* other);
extern "C" uint8_t DAT_14304ca80[];

struct Cls_1425f1b50 {
    void* vftable;
};

extern "C" Cls_1425f1b50* FUN_1425f1b50(Cls_1425f1b50* self, const void* other)
{
    FUN_142c17e88(self, other);
    self->vftable = DAT_14304ca80;
    return self;
}
}   // namespace f4m_1425f1b50

// @f4 0x1425f1b80
namespace f4m_1425f1b80 {
extern "C" {
    extern void* DAT_142c17b08;
    extern void* DAT_14304ca80;
}

struct BadWeakPtr_1425f1b80 {
    void* vtable;
};

extern "C" BadWeakPtr_1425f1b80* FUN_1425f1b80(BadWeakPtr_1425f1b80* self)
{
    typedef void (__stdcall *ExceptionCtor)();
    ExceptionCtor ctor = (ExceptionCtor)DAT_142c17b08;
    ctor();
    self->vtable = &DAT_14304ca80;
    return self;
}
}   // namespace f4m_1425f1b80

// @f4 0x1425f1bc0
namespace f4m_1425f1bc0 {
struct NetworkLoop {
    virtual ~NetworkLoop();
    char m_pad[0xa60];
};

void FUN_1425f24f0();
void FUN_1429372a8(void*, int, int, void (*)());

extern void (*DAT_1465a34c0)(void*);

struct NetworkLoopArray {
    char m_storage[0xd048];
    unsigned __int64 m_count;
    NetworkLoop* m_ptr;
    ~NetworkLoopArray()
    {
        FUN_1429372a8(this, 0xa68, 0x14, FUN_1425f24f0);
    }
};

void FUN_1425f1bc0(NetworkLoopArray self)
{
    NetworkLoop* base = self.m_ptr;
    if (base != 0) {
        unsigned __int64 n = self.m_count;
        if (n != 0) {
            NetworkLoop* p = base;
            do {
                if (p != 0)
                    p->~NetworkLoop();
                p = (NetworkLoop*)((char*)p + 0xd590);
            } while (--n != 0);
        }
        DAT_1465a34c0(base);
    }
    self.m_ptr = 0;
    self.m_count = 0;
}
}   // namespace f4m_1425f1bc0

// @f4 0x1425f1c60
namespace f4m_1425f1c60 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_FUN_1425ed7e0
{
    char bytes[0x20];
    ~Elem_FUN_1425ed7e0();
};

struct Base_FUN_1425f25c0
{
    char bytes[0x78];
    ~Base_FUN_1425f25c0();
};

struct EntryBase_1425f1c60
{
    char pad00[0x10];
    Base_FUN_1425f25c0 base;        // 0x10
    ~EntryBase_1425f1c60() {}
};

struct Holder_1425f1c60 : EntryBase_1425f1c60
{
    uint64_t count;                 // 0x88
    Elem_FUN_1425ed7e0* items;      // 0x90

    ~Holder_1425f1c60();
};

Holder_1425f1c60::~Holder_1425f1c60()
{
    Elem_FUN_1425ed7e0* p = items;
    if (p)
    {
        uint64_t n = count;
        if (n)
        {
            Elem_FUN_1425ed7e0* it = p;
            do
            {
                if (it)
                    it->~Elem_FUN_1425ed7e0();
                ++it;
                --n;
            } while (n);
        }
        DAT_1465a34c0(p);
    }
    items = 0;
    count = 0;
}
}   // namespace f4m_1425f1c60

// @f4 0x1425f1cf0
namespace f4m_1425f1cf0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425f1cf0(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425f1cf0

// @f4 0x1425f1d00
namespace f4m_1425f1d00 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425f1d00(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425f1d00

// @f4 0x1425f1d10
namespace f4m_1425f1d10 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425f1d10(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425f1d10

// @f4 0x1425f1d20
namespace f4m_1425f1d20 {
void FUN_1425f1f30();

void FUN_1425f1d20(void)
{
    FUN_1425f1f30();
    return;
}
}   // namespace f4m_1425f1d20

// @f4 0x1425f1d30
namespace f4m_1425f1d30 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425f1d30(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f1d30

// @f4 0x1425f1d60
namespace f4m_1425f1d60 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425f1d60(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f1d60

// @f4 0x1425f1d90
namespace f4m_1425f1d90 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425f1d90(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f1d90

// @f4 0x1425f1dc0
namespace f4m_1425f1dc0 {
struct OwnedBlock
{
    void* data;       
    void* end;        
    void* unk10;      
    void* capacity;   
};

extern void (*DAT_1465a34c0)(void*);

void FUN_1425f1dc0(OwnedBlock* block)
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
}   // namespace f4m_1425f1dc0

// @f4 0x1425f1e10
namespace f4m_1425f1e10 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_1425f1e10(ArrayBuffer* buffer)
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
}   // namespace f4m_1425f1e10

// @f4 0x1425f1e60
namespace f4m_1425f1e60 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_1425f1e60(ArrayBuffer* buffer)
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
}   // namespace f4m_1425f1e60

// @f4 0x1425f1eb0
namespace f4m_1425f1eb0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425f1eb0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f1eb0

// @f4 0x1425f1ee0
namespace f4m_1425f1ee0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304cbf8[];
}

void FUN_1425f1ee0(void* self)
{
    *(void**)self = DAT_14304cbf8;
}
}   // namespace f4m_1425f1ee0

// @f4 0x1425f1ef0
namespace f4m_1425f1ef0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304cb50[];
}

void FUN_1425f1ef0(void* self)
{
    *(void**)self = DAT_14304cb50;
}
}   // namespace f4m_1425f1ef0

// @f4 0x1425f1f00
namespace f4m_1425f1f00 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425f1f00(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f1f00

// @f4 0x1425f1f30
namespace f4m_1425f1f30 {
extern void (*DAT_1465a34c0)(void*);
void FUN_1425ddfd0(void* lock);
void FUN_1425ddfe0(void* lock);
void FUN_1425f5aa0(void* observable, void* observer);

namespace bnet {
class ConfigurationEntry;
namespace _impl {

struct SharedState_1425f1f30 {
    virtual void Destroy(int flags) = 0;
    volatile long refCount;
    int unk0C;
    void* lock;
};

struct LockGuard_1425f1f30 {
    SharedState_1425f1f30* state;
    LockGuard_1425f1f30(SharedState_1425f1f30* s) : state(s) {
        FUN_1425ddfd0(&state->lock);
    }
    ~LockGuard_1425f1f30() {
        FUN_1425ddfe0(&state->lock);
    }
};

// src: RTTI 0x1425f1f30
template <typename T>
class OneToManyObserver {
public:
    virtual ~OneToManyObserver() {
        if (state) {
            {
                LockGuard_1425f1f30 guard(state);
                FUN_1425f5aa0(observable, this);
            }
            SharedState_1425f1f30* s = state;
            if (_InterlockedDecrement(&s->refCount) <= 0 && s) {
                s->Destroy(0);
                DAT_1465a34c0(s);
            }
        }
    }

    void* observable;
    SharedState_1425f1f30* state;
};

template class OneToManyObserver<ConfigurationEntry>;

} // namespace _impl
} // namespace bnet
}   // namespace f4m_1425f1f30

// @f4 0x1425f1fb0
namespace f4m_1425f1fb0 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_1425f1fb0(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425f1fb0

// @f4 0x1425f1fc0
namespace f4m_1425f1fc0 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_1425f1fc0(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425f1fc0

// @f4 0x1425f1fd0
namespace f4m_1425f1fd0 {
extern char DAT_14304cb50[];
extern void FUN_1425f2650(void* element);
extern void FUN_1429372a8(void* array, unsigned __int64 elementSize, int count, void (*destroy)(void*));
struct QueueElement_1425f1fd0 { unsigned __int64 fields[8]; };
struct QueueBase_1425f1fd0 { void* vtable; unsigned __int64 field08; ~QueueBase_1425f1fd0() { vtable = DAT_14304cb50; } };
class FUN_1425f1fd0 : public QueueBase_1425f1fd0 { public: QueueElement_1425f1fd0 elements[2]; ~FUN_1425f1fd0(); };
FUN_1425f1fd0::~FUN_1425f1fd0() {
 FUN_1429372a8(elements, sizeof(QueueElement_1425f1fd0), 2, FUN_1425f2650);
}
}   // namespace f4m_1425f1fd0
