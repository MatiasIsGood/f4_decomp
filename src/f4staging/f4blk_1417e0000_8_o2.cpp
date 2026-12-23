// src/f4staging/f4blk_1417e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1417e8030
namespace f4m_1417e8030 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1417e8030 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1417e8030 {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417e8030
template <>
void hkArray<Elem_1417e8030, Alloc_1417e8030>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417e8030::get(), this, newCap, static_cast<int>(sizeof(Elem_1417e8030)));
    }
    m_size = n;
}
}   // namespace f4m_1417e8030

// @f4 0x1417e8160
namespace f4m_1417e8160 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * FUN_1417e8160(uint64_t *argument1,int64_t *argument2,uint64_t argument3)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0x50)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument3));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace f4m_1417e8160

// @f4 0x1417e81b0
namespace f4m_1417e81b0 {
typedef void (*Callback1V)(uint64_t);
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern void FUN_1417e8850(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1417e8d30(uint64_t);
extern void FUN_1417ecb80(uint64_t, uint64_t, uint64_t);

uint32_t * FUN_1417e81b0(uint64_t argument1,uint32_t *argument2,uint64_t argument3,int64_t *argument4, uint64_t argument5,uint64_t argument6)
{
  char *value1;
  uint8_t buffer10 [8];
  uint8_t bufferc8 [192];

  FUN_1417e8850((uint64_t)(bufferc8), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6));
  FUN_1417ecb80((uint64_t)(bufferc8), (uint64_t)(buffer10), (uint64_t)(argument3));
  ((Callback1V)(*(uint64_t *)(*argument4 + 0x30)))((uint64_t)(argument4));
  value1 = (char *)((Callback2R)(*(uint64_t *)(*argument4 + 0x20)))((uint64_t)(argument4), (uint64_t)(buffer10));
  *argument2 = (uint32_t)(*value1 == '\0');
  FUN_1417e8d30((uint64_t)(bufferc8));
  return argument2;
}
}   // namespace f4m_1417e81b0

// @f4 0x1417e86a0
namespace f4m_1417e86a0 {
extern char DAT_14382a4d0;

void FUN_1417eb0a0(void* self, const char* name, uint32_t length);

struct State_1417e86a0
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State_1417e86a0* FUN_1417e86a0(State_1417e86a0* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        FUN_1417eb0a0(self, &DAT_14382a4d0, length);

    return self;
}
}   // namespace f4m_1417e86a0

// @f4 0x1417e86e0
namespace f4m_1417e86e0 {
void FUN_1417e8720(void*);

void* FUN_1417e86e0(void* apArg1)
{
    FUN_1417e8720(apArg1);
    return apArg1;
}
}   // namespace f4m_1417e86e0

// @f4 0x1417e8720
namespace f4m_1417e8720 {
void FUN_1417eabe0(void*);

void* FUN_1417e8720(void* apArg1)
{
    FUN_1417eabe0(apArg1);
    return apArg1;
}
}   // namespace f4m_1417e8720

// @f4 0x1417e8a70
namespace f4m_1417e8a70 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e8a70)

struct hkMemoryAllocator_1417e8a70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417e8a70 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417e8a70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e8a70*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e8a70<Elem_1417e8a70>;
}   // namespace f4m_1417e8a70

// @f4 0x1417e8ad0
namespace f4m_1417e8ad0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417e8ad0)

struct hkMemoryAllocator_1417e8ad0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417e8ad0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1417e8ad0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417e8ad0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e8ad0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e8ad0<Elem_1417e8ad0>;
}   // namespace f4m_1417e8ad0

// @f4 0x1417e8b30
namespace f4m_1417e8b30 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417e8b30)

struct hkMemoryAllocator_1417e8b30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417e8b30 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1417e8b30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417e8b30() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e8b30*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e8b30<Elem_1417e8b30>;
}   // namespace f4m_1417e8b30

// @f4 0x1417e8cd0
namespace f4m_1417e8cd0 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4c8;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1417e8cd0(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4c8;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417e8cd0

// @f4 0x1417e8d30
namespace f4m_1417e8d30 {
struct Allocator
{
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void Free(void*, int) {}
};

extern "C" void* DAT_14382a4c8;
extern "C" void* DAT_14382a4d0;
extern "C" void FUN_1417c58a0(void*);
extern "C" void FUN_1417c8910(void*);
extern "C" void FUN_1417e8be0(void*);
extern "C" void FUN_1417ea2f0(void*, void*);

template <typename T>
struct hkArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    ~hkArray() throw()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            ((Allocator*)&DAT_14382a4c8)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Elem24
{
    uint8_t pad[0x18];
};

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x17];
    unsigned char m38;
    uint8_t pad39[0x1f];
    unsigned char m58;
    uint8_t pad59[0xf];
    hkArray<uint8_t> m68;
    hkArray<Elem24> m78;
    unsigned char m88;
};

void FUN_1417e8d30(Object* apArg1)
{
    FUN_1417e8be0(&apArg1->m88);
    apArg1->m78.~hkArray();
    apArg1->m68.~hkArray();
    FUN_1417ea2f0(&apArg1->m58, &DAT_14382a4d0);
    FUN_1417c8910(&apArg1->m38);
    FUN_1417c8910(&apArg1->m20);
    FUN_1417c58a0(apArg1);
}
}   // namespace f4m_1417e8d30

// @f4 0x1417e8e00
namespace f4m_1417e8e00 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* FUN_1417e8e00()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1417e8e00

// @f4 0x1417e8e40
namespace f4m_1417e8e40 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* FUN_1417e8e40()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1417e8e40

// @f4 0x1417e8e80
namespace f4m_1417e8e80 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1417e8e80(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(8));
  return;
}
}   // namespace f4m_1417e8e80

// @f4 0x1417e8ec0
namespace f4m_1417e8ec0 {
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

void FUN_1417e8ec0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1417e8ec0

// @f4 0x1417e8f10
namespace f4m_1417e8f10 {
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

void FUN_1417e8f10(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1417e8f10

// @f4 0x1417e8f50
namespace f4m_1417e8f50 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1417e8f50(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_1417e8f50

// @f4 0x1417e8f90
namespace f4m_1417e8f90 {
struct hkDataObject_Handle
{
    void* p0;
    void* p1;

};

inline bool operator==(const hkDataObject_Handle& a, const hkDataObject_Handle& b)
{
    return b.p0 == a.p0 && b.p1 == a.p1;
}

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl();
    virtual hkDataObject_Handle getHandle() const = 0;
};

class hkDataObject
{
public:
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    bool operator==(const hkDataObject& o);

    bool operator!=(const hkDataObject& o);

    hkDataObjectImpl* m_impl;
};

// src: PC_PDB_2019 0x1417e8f90
bool hkDataObject::operator==(const hkDataObject& o)
{
    hkDataObject_Handle h = getHandle();
    return o.getHandle() == h;
}
}   // namespace f4m_1417e8f90
