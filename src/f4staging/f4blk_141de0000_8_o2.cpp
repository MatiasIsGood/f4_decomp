// src/f4staging/f4blk_141de0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8040
namespace f4m_141de8040 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de8040)

struct hkMemoryAllocator_141de8040 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de8040 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de8040 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de8040*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de8040<Elem_141de8040>;
}   // namespace f4m_141de8040

// @f4 0x141de80a0
namespace f4m_141de80a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de80a0)

struct hkMemoryAllocator_141de80a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de80a0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de80a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de80a0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de80a0<Elem_141de80a0>;
}   // namespace f4m_141de80a0

// @f4 0x141de8170
namespace f4m_141de8170 {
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

void FUN_141de8170(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de8170

// @f4 0x141de81b0
namespace f4m_141de81b0 {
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

void FUN_141de81b0(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de81b0

// @f4 0x141de81f0
namespace f4m_141de81f0 {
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

void FUN_141de81f0(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de81f0

// @f4 0x141de8230
namespace f4m_141de8230 {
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

void FUN_141de8230(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de8230

// @f4 0x141de8270
namespace f4m_141de8270 {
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

void FUN_141de8270(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de8270

// @f4 0x141de82b0
namespace f4m_141de82b0 {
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

void FUN_141de82b0(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de82b0

// @f4 0x141de82f0
namespace f4m_141de82f0 {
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

hkArr* target_141de82f0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de82f0

// @f4 0x141de8370
namespace f4m_141de8370 {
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

hkArr* target_141de8370(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de8370

// @f4 0x141de83f0
namespace f4m_141de83f0 {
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

hkArr* target_141de83f0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de83f0

// @f4 0x141de8470
namespace f4m_141de8470 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};


extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkIntRealPair {
    int m_key;
    float m_value;
};
template <typename T>
struct hkMapOperations {
};

template <typename T, typename Allocator, typename Ops>
class hkSet {
public:
    hkArray<T, Allocator> m_elem;   // 00
    int m_numElems;                 // 10
};

class hkSetIntFloatPair : public hkSet<hkIntRealPair, hkContainerHeapAllocator, hkMapOperations<hkIntRealPair> > {
public:
    static void operator delete(void* p, size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(nbytes)); }
    void* FUN_141de8470(unsigned int auiFlags);   // hkSetIntFloatPair::`scalar deleting destructor'
};

// hkSetIntFloatPair's scalar deleting destructor.
void* hkSetIntFloatPair::FUN_141de8470(unsigned int auiFlags) {
    this->~hkSetIntFloatPair();
    if (auiFlags & 1)
        hkSetIntFloatPair::operator delete(this, sizeof(hkSetIntFloatPair));
    return this;
}
}   // namespace f4m_141de8470

// @f4 0x141de84f0
namespace f4m_141de84f0 {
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

hkArr* target_141de84f0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de84f0

// @f4 0x141de8570
namespace f4m_141de8570 {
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

hkArr* target_141de8570(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de8570

// @f4 0x141de85f0
namespace f4m_141de85f0 {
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

void FUN_141de85f0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141de85f0

// @f4 0x141de8660
namespace f4m_141de8660 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de8660)

struct hkMemoryAllocator_141de8660 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de8660 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de8660 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de8660*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de8660<Elem_141de8660>;
}   // namespace f4m_141de8660

// @f4 0x141de86e0
namespace f4m_141de86e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ef6560(void* apThis);

void FUN_141de86e0(void* apThis)
{
	if (apThis)
		FUN_141ef6560(apThis);
}
}   // namespace f4m_141de86e0

// @f4 0x141de8700
namespace f4m_141de8700 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de8700(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de8700

// @f4 0x141de8710
namespace f4m_141de8710 {
// src: PC_PDB_2019 0x141de8710
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// The flag Havok's finish-loaded constructors take.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int flag) : m_flag(flag) {}

    int m_flag; // 0x00
};

class hkbTransformVectorModifier
{
public:
    hkbTransformVectorModifier(hkFinishLoadedObjectFlag flag);

    void* m_pFirst;               // 0x00
    unsigned char m_rest[0xa0];   // 0x08
};

// Builds the modifier and yields its first word.
void* FUN_141de8710()
{
    hkbTransformVectorModifier modifier(hkFinishLoadedObjectFlag(0));
    return modifier.m_pFirst;
}
}   // namespace f4m_141de8710

// @f4 0x141de8760
namespace f4m_141de8760 {
void FUN_14192eff0(void* object);

void FUN_141de8760(void* object)
{
    if (object != 0)
        FUN_14192eff0(object);
}
}   // namespace f4m_141de8760

// @f4 0x141de8780
namespace f4m_141de8780 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8780() {
}
}   // namespace f4m_141de8780

// @f4 0x141de8790
namespace f4m_141de8790 {
extern uint8_t DAT_142dd67d8[];
extern void FUN_14192eff0(uint64_t, uint64_t);
extern void FUN_1419c8290(void);

void FUN_141de8790(uint64_t *argument1,uint32_t argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd67d8);
    FUN_14192eff0((uint64_t)(argument1 + 4), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_141de8790

// @f4 0x141de87d0
namespace f4m_141de87d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de87d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de87d0

// @f4 0x141de87e0
namespace f4m_141de87e0 {
extern uint8_t DAT_142dd67d8;

void FUN_1419c8290(void* object, uint32_t flags);
void FUN_14192eff0(void* object, uint32_t flags);

struct LocalState141de87e0
{
    void* vtable;
    uint8_t unk08[0x118];
};

void* FUN_141de87e0()
{
    LocalState141de87e0 state;
    FUN_1419c8290(&state, 0);
    state.vtable = &DAT_142dd67d8;
    FUN_14192eff0((uint8_t*)&state + 0x20, 0);
    return state.vtable;
}
}   // namespace f4m_141de87e0

// @f4 0x141de8820
namespace f4m_141de8820 {
// addr: 0x141de8820
// src: reasoned from disassembly of prismatic constraint data construction

struct Flag141de8820 { int v; };

extern "C" {
void FUN_1419c8290(void* self, Flag141de8820 flag);
void FUN_14192eff0(void* self, Flag141de8820 flag);
extern char DAT_142dd67d8[];
}

struct Obj141de8820 {
    char base[0x20];
    char atoms[1];
};

Obj141de8820* FUN_141de8820(Obj141de8820* self, Flag141de8820 flag)
{
    FUN_1419c8290(self, flag);
    *(void**)self = DAT_142dd67d8;
    FUN_14192eff0(self->atoms, flag);
    return self;
}
}   // namespace f4m_141de8820

// @f4 0x141de8890
namespace f4m_141de8890 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e5f490;

void FUN_141de8890(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e5f490;
    }
}
}   // namespace f4m_141de8890

// @f4 0x141de88b0
namespace f4m_141de88b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de88b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de88b0

// @f4 0x141de88c0
namespace f4m_141de88c0 {
extern unsigned char DAT_142e5f490[];

void* FUN_141de88c0()
{
    return DAT_142e5f490;
}
}   // namespace f4m_141de88c0

// @f4 0x141de88d0
namespace f4m_141de88d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e5f490[];

Object* FUN_141de88d0(Object* apArg1)
{
    apArg1->m0 = DAT_142e5f490;
    return apArg1;
}
}   // namespace f4m_141de88d0

// @f4 0x141de88e0
namespace f4m_141de88e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de88e0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de88e0

// @f4 0x141de88f0
namespace f4m_141de88f0 {
class hkbTransformVectorModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbTransformVectorModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de88f0

// @f4 0x141de8900
namespace f4m_141de8900 {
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

void FUN_141de8900(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de8900

// @f4 0x141de8950
namespace f4m_141de8950 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    void* m_stack[11];          // +0x00
    hkMemoryAllocator* m_heap;  // +0x58
};

extern unsigned long DAT_145b02960;
extern const void* DAT_142c4a7c0[];

class hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
        int size = object->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : object->m_memSizeAndFlags;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_heap->blockFree(p, size);
    }

    const void* const* vtable;   // +0x00
    uint16_t m_referenceCount;   // +0x08
    uint16_t m_memSizeAndFlags;  // +0x0A
};

struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

class hkbTransformVectorModifierInternalState : public hkReferencedObject {
public:
    void* FUN_141de8950(unsigned int flags);

    hkVector4f m_vectorOut;  // +0x10
};

// Scalar deleting destructor: resets the vtable to the base object's and frees the block when asked.
void* hkbTransformVectorModifierInternalState::FUN_141de8950(unsigned int flags)
{
    vtable = DAT_142c4a7c0;
    if (flags & 1) {
        operator delete(this, sizeof(hkbTransformVectorModifierInternalState));
    }
    return this;
}
}   // namespace f4m_141de8950

// @f4 0x141de89c0
namespace f4m_141de89c0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ef6b40(void* apThis);

void FUN_141de89c0(void* apThis)
{
	if (apThis)
		FUN_141ef6b40(apThis);
}
}   // namespace f4m_141de89c0

// @f4 0x141de89e0
namespace f4m_141de89e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de89e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de89e0

// @f4 0x141de89f0
namespace f4m_141de89f0 {
// src: REASONED - constructs an hkbTwistModifier on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbTwistModifier
{
public:
    hkbTwistModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x12];   // 0x08
};

void *FUN_141de89f0()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbTwistModifier tmp(flag);
    return tmp.m_first;
}
}   // namespace f4m_141de89f0

// @f4 0x141de8a30
namespace f4m_141de8a30 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8a30() {
}
}   // namespace f4m_141de8a30

// @f4 0x141de8a40
namespace f4m_141de8a40 {
extern unsigned char DAT_146569ed0[];

void* FUN_141de8a40()
{
    return DAT_146569ed0;
}
}   // namespace f4m_141de8a40

// @f4 0x141de8a50
namespace f4m_141de8a50 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8a50() {
}
}   // namespace f4m_141de8a50

// @f4 0x141de8a60
namespace f4m_141de8a60 {
extern unsigned char DAT_146569f70[];

void* FUN_141de8a60()
{
    return DAT_146569f70;
}
}   // namespace f4m_141de8a60

// @f4 0x141de8a70
namespace f4m_141de8a70 {
extern unsigned char DAT_146569fc0[];

void* FUN_141de8a70()
{
    return DAT_146569fc0;
}
}   // namespace f4m_141de8a70

// @f4 0x141de8a80
namespace f4m_141de8a80 {
extern unsigned char DAT_146569f20[];

void* FUN_141de8a80()
{
    return DAT_146569f20;
}
}   // namespace f4m_141de8a80

// @f4 0x141de8a90
namespace f4m_141de8a90 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8a90() {
}
}   // namespace f4m_141de8a90

// @f4 0x141de8aa0
namespace f4m_141de8aa0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8aa0() {
}
}   // namespace f4m_141de8aa0

// @f4 0x141de8ab0
namespace f4m_141de8ab0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8ab0() {
}
}   // namespace f4m_141de8ab0

// @f4 0x141de8ac0
namespace f4m_141de8ac0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8ac0() {
}
}   // namespace f4m_141de8ac0

// @f4 0x141de8ad0
namespace f4m_141de8ad0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8ad0() {
}
}   // namespace f4m_141de8ad0

// @f4 0x141de8ae0
namespace f4m_141de8ae0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8ae0() {
}
}   // namespace f4m_141de8ae0

// @f4 0x141de8af0
namespace f4m_141de8af0 {
// src: PC_PDB_2019 0x141de8af0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbAiControlControlDataNonBlendable {
public:
    hkbAiControlControlDataNonBlendable(class hkFinishLoadedObjectFlag);
};

hkbAiControlControlDataNonBlendable::hkbAiControlControlDataNonBlendable(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141de8af0

// @f4 0x141de8b00
namespace f4m_141de8b00 {
// src: PC_PDB_2019 0x141de8b00
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbAiControlControlDataBlendable {
public:
    hkbAiControlControlDataBlendable(class hkFinishLoadedObjectFlag);
};

hkbAiControlControlDataBlendable::hkbAiControlControlDataBlendable(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141de8b00

// @f4 0x141de8b10
namespace f4m_141de8b10 {
struct Obj_141de8b10
{
    void* FUN_141de8b10();
};

void* Obj_141de8b10::FUN_141de8b10()
{
    return this;
}
}   // namespace f4m_141de8b10

// @f4 0x141de8b20
namespace f4m_141de8b20 {
class hkbAiControlControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbAiControlControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8b20

// @f4 0x141de8b30
namespace f4m_141de8b30 {
// src: PC_PDB_2019 0x141de8b30
class hkbAiControlControlDataNonBlendable {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbAiControlControlDataNonBlendable::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8b30

// @f4 0x141de8b40
namespace f4m_141de8b40 {
void* FUN_141de8b40(__int64, void* p)
{
    return p;
}
}   // namespace f4m_141de8b40

// @f4 0x141de8b50
namespace f4m_141de8b50 {
extern unsigned char DAT_14656a010[];

void* FUN_141de8b50()
{
    return DAT_14656a010;
}
}   // namespace f4m_141de8b50

// @f4 0x141de8b60
namespace f4m_141de8b60 {
extern unsigned char DAT_14656a060[];

void* FUN_141de8b60()
{
    return DAT_14656a060;
}
}   // namespace f4m_141de8b60

// @f4 0x141de8b70
namespace f4m_141de8b70 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8b70() {
}
}   // namespace f4m_141de8b70

// @f4 0x141de8b80
namespace f4m_141de8b80 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8b80() {
}
}   // namespace f4m_141de8b80

// @f4 0x141de8b90
namespace f4m_141de8b90 {
extern unsigned char DAT_14656a0b0[];

void* FUN_141de8b90()
{
    return DAT_14656a0b0;
}
}   // namespace f4m_141de8b90

// @f4 0x141de8ba0
namespace f4m_141de8ba0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8ba0() {
}
}   // namespace f4m_141de8ba0

// @f4 0x141de8bb0
namespace f4m_141de8bb0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8bb0() {
}
}   // namespace f4m_141de8bb0

// @f4 0x141de8bc0
namespace f4m_141de8bc0 {
// src: PC_PDB_2019 0x141de8bc0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkQTransform {
public:
    hkQTransform(class hkFinishLoadedObjectFlag);
};

hkQTransform::hkQTransform(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141de8bc0

// @f4 0x141de8bd0
namespace f4m_141de8bd0 {
struct Obj_141de8bd0
{
    void* FUN_141de8bd0();
};

void* Obj_141de8bd0::FUN_141de8bd0()
{
    return this;
}
}   // namespace f4m_141de8bd0

// @f4 0x141de8be0
namespace f4m_141de8be0 {
// src: PC_PDB_2019 0x141de8be0
class hkQTransform {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkQTransform::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8be0

// @f4 0x141de8bf0
namespace f4m_141de8bf0 {
extern unsigned char DAT_14656a100[];

void* FUN_141de8bf0()
{
    return DAT_14656a100;
}
}   // namespace f4m_141de8bf0

// @f4 0x141de8c00
namespace f4m_141de8c00 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8c00() {
}
}   // namespace f4m_141de8c00

// @f4 0x141de8c10
namespace f4m_141de8c10 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8c10() {
}
}   // namespace f4m_141de8c10

// @f4 0x141de8c20
namespace f4m_141de8c20 {
class hkQTransformf {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkQTransformf::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8c20

// @f4 0x141de8c30
namespace f4m_141de8c30 {
extern unsigned char DAT_14656a150[];

void* FUN_141de8c30()
{
    return DAT_14656a150;
}
}   // namespace f4m_141de8c30

// @f4 0x141de8c40
namespace f4m_141de8c40 {
void FUN_1417205b0();

void FUN_141de8c40(void)
{
    FUN_1417205b0();
    return;
}
}   // namespace f4m_141de8c40

// @f4 0x141de8c50
namespace f4m_141de8c50 {
extern unsigned char DAT_14656a1a0[];

void* FUN_141de8c50()
{
    return DAT_14656a1a0;
}
}   // namespace f4m_141de8c50

// @f4 0x141de8c60
namespace f4m_141de8c60 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8c60() {
}
}   // namespace f4m_141de8c60

// @f4 0x141de8c70
namespace f4m_141de8c70 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8c70() {
}
}   // namespace f4m_141de8c70

// @f4 0x141de8c80
namespace f4m_141de8c80 {
struct Obj_141de8c80
{
    void* FUN_141de8c80();
};

void* Obj_141de8c80::FUN_141de8c80()
{
    return this;
}
}   // namespace f4m_141de8c80

// @f4 0x141de8c90
namespace f4m_141de8c90 {
// src: PC_PDB_2019 0x141de8c90
class hkbDefaultMessageLog {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDefaultMessageLog::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8c90

// @f4 0x141de8ca0
namespace f4m_141de8ca0 {
extern unsigned char DAT_14656a240[];

void* FUN_141de8ca0()
{
    return DAT_14656a240;
}
}   // namespace f4m_141de8ca0

// @f4 0x141de8cb0
namespace f4m_141de8cb0 {
extern unsigned char DAT_14656a1f0[];

void* FUN_141de8cb0()
{
    return DAT_14656a1f0;
}
}   // namespace f4m_141de8cb0

// @f4 0x141de8cc0
namespace f4m_141de8cc0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8cc0() {
}
}   // namespace f4m_141de8cc0

// @f4 0x141de8cd0
namespace f4m_141de8cd0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8cd0() {
}
}   // namespace f4m_141de8cd0

// @f4 0x141de8ce0
namespace f4m_141de8ce0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8ce0() {
}
}   // namespace f4m_141de8ce0

// @f4 0x141de8cf0
namespace f4m_141de8cf0 {
struct Obj_141de8cf0
{
    void* FUN_141de8cf0();
};

void* Obj_141de8cf0::FUN_141de8cf0()
{
    return this;
}
}   // namespace f4m_141de8cf0

// @f4 0x141de8d00
namespace f4m_141de8d00 {
class hkSimplePropertyValue {
public:
    hkSimplePropertyValue();
};

hkSimplePropertyValue::hkSimplePropertyValue()
{
}
}   // namespace f4m_141de8d00

// @f4 0x141de8d10
namespace f4m_141de8d10 {
// src: PC_PDB_2019 0x141de8d10
class hkSimpleProperty {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkSimpleProperty::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8d10

// @f4 0x141de8d20
namespace f4m_141de8d20 {
extern unsigned char DAT_14656a290[];

void* FUN_141de8d20()
{
    return DAT_14656a290;
}
}   // namespace f4m_141de8d20

// @f4 0x141de8d30
namespace f4m_141de8d30 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8d30() {
}
}   // namespace f4m_141de8d30

// @f4 0x141de8d40
namespace f4m_141de8d40 {
extern unsigned char DAT_14656a2e0[];

void* FUN_141de8d40()
{
    return DAT_14656a2e0;
}
}   // namespace f4m_141de8d40

// @f4 0x141de8d50
namespace f4m_141de8d50 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8d50() {
}
}   // namespace f4m_141de8d50

// @f4 0x141de8d60
namespace f4m_141de8d60 {
extern unsigned char DAT_14656a330[];

void* FUN_141de8d60()
{
    return DAT_14656a330;
}
}   // namespace f4m_141de8d60

// @f4 0x141de8d70
namespace f4m_141de8d70 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8d70() {
}
}   // namespace f4m_141de8d70

// @f4 0x141de8d80
namespace f4m_141de8d80 {
extern unsigned char DAT_14656a380[];

void* FUN_141de8d80()
{
    return DAT_14656a380;
}
}   // namespace f4m_141de8d80

// @f4 0x141de8d90
namespace f4m_141de8d90 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8d90() {
}
}   // namespace f4m_141de8d90

// @f4 0x141de8da0
namespace f4m_141de8da0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8da0() {
}
}   // namespace f4m_141de8da0

// @f4 0x141de8db0
namespace f4m_141de8db0 {
struct Obj_141de8db0
{
    void* FUN_141de8db0();
};

void* Obj_141de8db0::FUN_141de8db0()
{
    return this;
}
}   // namespace f4m_141de8db0

// @f4 0x141de8dc0
namespace f4m_141de8dc0 {
// src: PC_PDB_2019 0x141de8dc0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbFootIkGains {
public:
    hkbFootIkGains(class hkFinishLoadedObjectFlag);
};

hkbFootIkGains::hkbFootIkGains(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141de8dc0

// @f4 0x141de8dd0
namespace f4m_141de8dd0 {
// src: PC_PDB_2019 0x141de8dd0
class hkbFootIkControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbFootIkControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8dd0

// @f4 0x141de8de0
namespace f4m_141de8de0 {
extern unsigned char DAT_14656a3d0[];

void* FUN_141de8de0()
{
    return DAT_14656a3d0;
}
}   // namespace f4m_141de8de0

// @f4 0x141de8df0
namespace f4m_141de8df0 {
extern uint8_t DAT_142e60b40;

void FUN_141de8df0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e60b40;
    }
}
}   // namespace f4m_141de8df0

// @f4 0x141de8e10
namespace f4m_141de8e10 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de8e10(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de8e10

// @f4 0x141de8e20
namespace f4m_141de8e20 {
extern unsigned char DAT_142e60b40[];

void* FUN_141de8e20()
{
    return DAT_142e60b40;
}
}   // namespace f4m_141de8e20

// @f4 0x141de8e30
namespace f4m_141de8e30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e60b40[];

Object* FUN_141de8e30(Object* apArg1)
{
    apArg1->m0 = DAT_142e60b40;
    return apArg1;
}
}   // namespace f4m_141de8e30

// @f4 0x141de8e40
namespace f4m_141de8e40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de8e40(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de8e40

// @f4 0x141de8e50
namespace f4m_141de8e50 {
class hkpVelocityConstraintMotor {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkpVelocityConstraintMotor::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8e50

// @f4 0x141de8e60
namespace f4m_141de8e60 {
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

void FUN_141de8e60(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de8e60

// @f4 0x141de8eb0
namespace f4m_141de8eb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141de8eb0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de8eb0

// @f4 0x141de8f20
namespace f4m_141de8f20 {
void FUN_141ef6eb0(void* object);

void FUN_141de8f20(void* object)
{
    if (object != 0)
        FUN_141ef6eb0(object);
}
}   // namespace f4m_141de8f20

// @f4 0x141de8f40
namespace f4m_141de8f40 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8f40() {
}
}   // namespace f4m_141de8f40

// @f4 0x141de8f50
namespace f4m_141de8f50 {
class hkUuid {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkUuid::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8f50

// @f4 0x141de8f60
namespace f4m_141de8f60 {
extern unsigned char DAT_14656a4a0[];

void* FUN_141de8f60()
{
    return DAT_14656a4a0;
}
}   // namespace f4m_141de8f60

// @f4 0x141de8f70
namespace f4m_141de8f70 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8f70() {
}
}   // namespace f4m_141de8f70

// @f4 0x141de8f80
namespace f4m_141de8f80 {
// Empty stub: returns immediately without touching any state.
void FUN_141de8f80() {
}
}   // namespace f4m_141de8f80

// @f4 0x141de8f90
namespace f4m_141de8f90 {
class hkbFootIkGains {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbFootIkGains::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8f90

// @f4 0x141de8fa0
namespace f4m_141de8fa0 {
extern unsigned char DAT_14656a640[];

void* FUN_141de8fa0()
{
    return DAT_14656a640;
}
}   // namespace f4m_141de8fa0

// @f4 0x141de8fb0
namespace f4m_141de8fb0 {
extern unsigned char DAT_14656a6e0[];

void* FUN_141de8fb0()
{
    return DAT_14656a6e0;
}
}   // namespace f4m_141de8fb0

// @f4 0x141de8fc0
namespace f4m_141de8fc0 {
extern unsigned char DAT_14656a690[];

void* FUN_141de8fc0()
{
    return DAT_14656a690;
}
}   // namespace f4m_141de8fc0

// @f4 0x141de8fd0
namespace f4m_141de8fd0 {
extern unsigned char DAT_14656a5c0[];

void* FUN_141de8fd0()
{
    return DAT_14656a5c0;
}
}   // namespace f4m_141de8fd0

// @f4 0x141de8fe0
namespace f4m_141de8fe0 {
extern unsigned char DAT_14656a570[];

void* FUN_141de8fe0()
{
    return DAT_14656a570;
}
}   // namespace f4m_141de8fe0

// @f4 0x141de8ff0
namespace f4m_141de8ff0 {
extern unsigned char DAT_14656a4f0[];

void* FUN_141de8ff0()
{
    return DAT_14656a4f0;
}
}   // namespace f4m_141de8ff0
