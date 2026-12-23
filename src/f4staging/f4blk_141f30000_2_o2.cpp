// src/f4staging/f4blk_141f30000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f32140
namespace f4m_141f32140 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    int m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
};

extern unsigned char DAT_142e641c8[];
extern unsigned char DAT_14382a4d0[];
void FUN_141f32950(Object2*, void*, void*, int);

Object* FUN_141f32140(Object* apArg1, Object3* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e641c8;
    Object2* sub = (Object2*)&apArg1->m10;
    sub->mc = 0x80000000;
    sub->m0 = 0;
    sub->m8 = 0;
    apArg1->m20 = apArg2->m20;
    FUN_141f32950(sub, DAT_14382a4d0, apArg2->m10, apArg2->m18);
    return apArg1;
}
}   // namespace f4m_141f32140

// @f4 0x141f32200
namespace f4m_141f32200 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141f32200(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f32200

// @f4 0x141f32260
namespace f4m_141f32260 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f32260)

struct hkMemoryAllocator_141f32260 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f32260 {
    uint32_t f[5];
};

template <typename T>
struct hkArray_141f32260 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f32260() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f32260*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f32260<Elem_141f32260>;
}   // namespace f4m_141f32260

// @f4 0x141f322c0
namespace f4m_141f322c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f322c0)

struct hkMemoryAllocator_141f322c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f322c0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f322c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f322c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f322c0<Elem_141f322c0>;
}   // namespace f4m_141f322c0

// @f4 0x141f32320
namespace f4m_141f32320 {
// src: PC_PDB_2019 0x141572400 (twin 0x141f32320)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141f32320 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_141f32320 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_141f32320() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f32320*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_141f32320 {
    InnerArr_141f32320* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f32320();
};

hkArray_141f32320::~hkArray_141f32320() {
    InnerArr_141f32320* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_141f32320();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_141f32320*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_141f32320)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f32320

// @f4 0x141f32420
namespace f4m_141f32420 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141f32420 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141f32420();
};

hkRefPtr_141f32420::~hkRefPtr_141f32420() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141f32420

// @f4 0x141f32480
namespace f4m_141f32480 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141f32480 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141f32480();
};

hkRefPtr_141f32480::~hkRefPtr_141f32480() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141f32480

// @f4 0x141f324e0
namespace f4m_141f324e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f324e0)

struct hkMemoryAllocator_141f324e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f324e0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f324e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f324e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f324e0<Elem_141f324e0>;
}   // namespace f4m_141f324e0

// @f4 0x141f32540
namespace f4m_141f32540 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141f32540(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f32540

// @f4 0x141f32570
namespace f4m_141f32570 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141f32570(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141f32570

// @f4 0x141f325b0
namespace f4m_141f325b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141f325b0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f325b0

// @f4 0x141f32620
namespace f4m_141f32620 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141f32620 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f32620
template <>
void hkRefPtr<Obj_141f32620>::operator=(Obj_141f32620* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f32620

// @f4 0x141f327d0
namespace f4m_141f327d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141f327d0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141f327d0

// @f4 0x141f32850
namespace f4m_141f32850 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f2b770(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f32850(hkObj* self, uint32_t flags) {
    FUN_141f2b770(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f32850

// @f4 0x141f328b0
namespace f4m_141f328b0 {
class hkMemoryAllocator { public: virtual void v0(); };

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

namespace hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant {}; }

template <class T, unsigned N, class D> struct hkHandle { unsigned int m_value; };

template <class T> struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert);
    void reserve(hkMemoryAllocator& alloc, int n)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int grown = cap * 2;
            hkResult r = hkArrayUtil::_reserve(alloc, this, n < grown ? grown : n, 4);
        }
    }
};

typedef hkHandle<unsigned int, 268435455u, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

// src: PC_PDB_2019 0x141f328b0
template <>
void hkArrayBase<PlaneId>::_append(hkMemoryAllocator& alloc, const PlaneId* a, int numtoinsert)
{
    int oldSize = m_size;
    int newSize = oldSize + numtoinsert;
    if (newSize > (m_capacityAndFlags & 0x3fffffff))
        reserve(alloc, newSize);
    PlaneId* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; i++)
        dst[i] = a[i];
    m_size = newSize;
}
}   // namespace f4m_141f328b0

// @f4 0x141f32950
namespace f4m_141f32950 {
// src: PDB 1.10.155

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hkcdPlanarSolid { struct Node { uint32_t m[7]; }; };

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void _append_141f32950(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hkcdPlanarSolid::Node>::_append_141f32950(hkMemoryAllocator& alloc, const hkcdPlanarSolid::Node* t, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hkcdPlanarSolid::Node* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        ::new (dst + i) hkcdPlanarSolid::Node(t[i]);
    }
    m_size = newSize;
}
}   // namespace f4m_141f32950

// @f4 0x141f32a20
namespace f4m_141f32a20 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f32a20)

struct hkMemoryAllocator_141f32a20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f32a20 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141f32a20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f32a20& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f32a20<Elem_141f32a20>;
}   // namespace f4m_141f32a20

// @f4 0x141f32a80
namespace f4m_141f32a80 {
// src: PC_PDB_2019 0x141f32a80

struct hkMemoryAllocator_141f32a80 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141f32a80 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141f32a80(hkArrayBase_141f32a80* self, hkMemoryAllocator_141f32a80* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 20u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141f32a80

// @f4 0x141f32ad0
namespace f4m_141f32ad0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141f32ad0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f32ad0

// @f4 0x141f32b30
namespace f4m_141f32b30 {
// src: PC_PDB_2019 0x141571400 (twin 0x141f32b30)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141f32b30 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f32b30 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem_141f32b30() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f32b30*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase_141f32b30 {
    Elem_141f32b30* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_141f32b30(hkMemoryAllocator_141f32b30& alloc) {
        Elem_141f32b30* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem_141f32b30();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem_141f32b30)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call_141f32b30(hkArrayBase_141f32b30* a, hkMemoryAllocator_141f32b30& alloc) {
    a->FUN_141f32b30(alloc);
}
}   // namespace f4m_141f32b30

// @f4 0x141f32c00
namespace f4m_141f32c00 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141f32c00
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdBspImpl { 
struct Job
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
};
} 

template hkcdBspImpl::Job* hkArrayBase<hkcdBspImpl::Job>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141f32c00

// @f4 0x141f32c70
namespace f4m_141f32c70 {
struct QwordArray_141f3b360;

struct Object_141f32c70
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct EntryArray_141f32c70
{
    Object_141f32c70* data;
    int32_t size;
    uint32_t flags;
};
void FUN_1414d7200(void*,QwordArray_141f3b360*,uint32_t);

Object_141f32c70* FUN_141f32c70(EntryArray_141f32c70* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(lock, (QwordArray_141f3b360*)array, 0x14);

    Object_141f32c70* entry = &array->data[array->size];
    ++array->size;
    return entry;
}
}   // namespace f4m_141f32c70

// @f4 0x141f32cc0
namespace f4m_141f32cc0 {
struct QwordArray_141f3b360;

struct Object_141f32cc0
{
    int32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct EntryArray_141f32cc0
{
    Object_141f32cc0* data;
    int32_t size;
    uint32_t flags;
};
void FUN_1414d7200(void*,QwordArray_141f3b360*,uint32_t);

Object_141f32cc0* FUN_141f32cc0(EntryArray_141f32cc0* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(lock, (QwordArray_141f3b360*)array, 0x1c);

    Object_141f32cc0* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk00 = -1;
        entry->unk18 = 0xf;
    }

    return array->data + array->size++;
}
}   // namespace f4m_141f32cc0

// @f4 0x141f32d20
namespace f4m_141f32d20 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x14197bd50 (the real name: struct hkgpIndexedMesh::SetInfos & hkArrayBase<struct hkgpIndexedMesh::SetInfos>::FUN_141f32d20(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)



class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& FUN_141f32d20(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_expandOne (src: PC_PDB_2019 0x14197bd50); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
T& hkArrayBase<T>::FUN_141f32d20(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

// src: PDB 1.10.155 (the member of hkgpIndexedMesh::SetInfos)
class hkgpIndexedMesh
{
public:
    struct SetInfos
    {
        hkArray<int, hkContainerHeapAllocator> m_links;
    };
};

template hkgpIndexedMesh::SetInfos& hkArrayBase<hkgpIndexedMesh::SetInfos>::FUN_141f32d20(hkMemoryAllocator& alloc);
}   // namespace f4m_141f32d20

// @f4 0x141f32d80
namespace f4m_141f32d80 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x141f32d80
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdPlanarSolid { 
struct Node
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};
} 

template void hkArrayBase<hkcdPlanarSolid::Node>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace f4m_141f32d80

// @f4 0x141f32df0
namespace f4m_141f32df0 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkcdPlanarGeometryPrimitives
{
public:
    struct PlaneIdDiscriminant
    {
    };
};

// src: PC_PDB_2019 0x141f32df0
template <>
void hkArrayBase<hkHandle<unsigned int, 0xFFFFFFFu, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::_pushBack(hkMemoryAllocator& alloc, hkHandle<unsigned int, 0xFFFFFFFu, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkHandle<unsigned int, 0xFFFFFFFu, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>)));
    hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 0xFFFFFFFu, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_141f32df0

// @f4 0x141f32e40
namespace f4m_141f32e40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

void FUN_1414d7200(void*, Object*, int);

void FUN_141f32e40(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(apArg2, apArg1, 0x1c);
    }
    if (((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x1c)) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x1c));
        sub->m0 = apArg3->m0;
        sub->m4 = apArg3->m4;
        sub->m8 = apArg3->m8;
        sub->mc = apArg3->mc;
        sub->m10 = apArg3->m10;
        sub->m14 = apArg3->m14;
        sub->m18 = apArg3->m18;
    }
    ++apArg1->m8;
}
}   // namespace f4m_141f32e40

// @f4 0x141f32ec0
namespace f4m_141f32ec0 {
// src: PC_PDB_2019 0x141f32ec0
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int);
    virtual void blockFree(void*,int);
    virtual void* bufAlloc(int&);
};
extern hkMemoryAllocator DAT_14382a4d0;
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
class hkArrayUtil { public: static void _reserveMore(hkMemoryAllocator&,void*,int); };
class hkcdPlanarGeometryPrimitives { public: struct PlaneIdDiscriminant {}; };
template<class T,T invalid,class Tag> struct hkHandle { T value; };
template<class T> class hkArrayBase {
public:
    T* data;
    int size,capacity;
    void _pushBack(hkMemoryAllocator& alloc,const T& value);
};
template<class T,class Allocator> class hkArray : public hkArrayBase<T> {
public:
    static T* allocate(int& count) {
        if (!count) return 0;
        int bytes=count * sizeof(T);
        T* data=static_cast<T*>(Allocator::get().bufAlloc(bytes));
        count=bytes/int(sizeof(T));
        return data;
    }
    static void copy(T* dest,const T* source,int count) {
        for(int i=0;i<count;++i) dest[i]=source[i];
    }
    hkArray() { data=0; size=0; capacity=0x80000000; }
};
typedef hkHandle<unsigned,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneHandle;
typedef hkArray<PlaneHandle,hkContainerHeapAllocator> PlaneArray;
template<> void hkArrayBase<PlaneArray>::_pushBack(hkMemoryAllocator& alloc,const PlaneArray& value) {
    if (size == (capacity & 0x3fffffff)) hkArrayUtil::_reserveMore(alloc,this,sizeof(PlaneArray));
    PlaneArray* element = data + size;
    if (element) {
        new (element) PlaneArray;
        int allocated = value.size;
        const int count = allocated;
        PlaneHandle* buffer = PlaneArray::allocate(allocated);
        element->size = count;
        element->data = buffer;
        element->capacity = allocated ? allocated : 0x80000000;
        PlaneArray::copy(buffer,value.data,count);
    }
    ++size;
}
}   // namespace f4m_141f32ec0

// @f4 0x141f32fa0
namespace f4m_141f32fa0 {
struct HashSlot_141f32fa0
{
    uint32_t value;
};

struct HashTable_141f32fa0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141f32fa0* slot, void* key, HashTable_141f32fa0* table, int capacity, int mode);

HashSlot_141f32fa0* FUN_141f32fa0(HashTable_141f32fa0* table, HashSlot_141f32fa0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f32fa0

// @f4 0x141f32ff0
namespace f4m_141f32ff0 {
struct HashSlot_141f32fa0;
struct HashTable_141f32fa0;

struct HashSlot_141f32ff0
{
    uint32_t value;
};

struct HashTable_141f32ff0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141f32fa0*, void*, HashTable_141f32fa0*, int, int);

HashSlot_141f32ff0* FUN_141f32ff0(HashTable_141f32ff0* table, HashSlot_141f32ff0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(reinterpret_cast<HashSlot_141f32fa0*>(slot), key, reinterpret_cast<HashTable_141f32fa0*>(table), capacity, 0x14);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f32ff0
