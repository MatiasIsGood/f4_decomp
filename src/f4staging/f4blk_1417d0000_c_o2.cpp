// src/f4staging/f4blk_1417d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1417dc1c0
namespace f4m_1417dc1c0 {
extern char DAT_14382a4d0;

void FUN_1417df190(void* self, const char* name, uint32_t length);

struct State_1417dc1c0
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State_1417dc1c0* FUN_1417dc1c0(State_1417dc1c0* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        FUN_1417df190(self, &DAT_14382a4d0, length);

    return self;
}
}   // namespace f4m_1417dc1c0

// @f4 0x1417dc200
namespace f4m_1417dc200 {
extern char DAT_14382a4d0;

void FUN_1417df1c0(void* self, const char* name, uint32_t length);

struct State_1417dc200
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State_1417dc200* FUN_1417dc200(State_1417dc200* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        FUN_1417df1c0(self, &DAT_14382a4d0, length);

    return self;
}
}   // namespace f4m_1417dc200

// @f4 0x1417dc240
namespace f4m_1417dc240 {
void FUN_1417dc2e0(void*);

void* FUN_1417dc240(void* apArg1)
{
    FUN_1417dc2e0(apArg1);
    return apArg1;
}
}   // namespace f4m_1417dc240

// @f4 0x1417dc270
namespace f4m_1417dc270 {
extern char DAT_14382a4d0;

void FUN_1417df1f0(void* self, const char* name, uint32_t length);

struct State_1417dc270
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State_1417dc270* FUN_1417dc270(State_1417dc270* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        FUN_1417df1f0(self, &DAT_14382a4d0, length);

    return self;
}
}   // namespace f4m_1417dc270

// @f4 0x1417dc2e0
namespace f4m_1417dc2e0 {
void FUN_1417de3f0(void*);

void* FUN_1417dc2e0(void* apArg1)
{
    FUN_1417de3f0(apArg1);
    return apArg1;
}
}   // namespace f4m_1417dc2e0

// @f4 0x1417dc490
namespace f4m_1417dc490 {
// src: PC_PDB_2019 0x1417dc490
// hkDataObjectToNative::CopyInfoOut::CopyInfoOut() (Havok hkDataObjectUtil.cpp): two empty temp-allocator arrays,
// with room reserved for 32 pointer fix-ups.

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator DAT_14382a4c8;   // hkContainerTempAllocator::s_alloc

// src: Havok (hkContainerTempAllocator)
struct hkContainerTempAllocator
{
    struct Allocator
    {
        hkMemoryAllocator& get(const void*) { return DAT_14382a4c8; }
    };
};

// src: Havok (hkArrayBase<T>)
template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef typename Allocator::Allocator AllocatorType;

    void reserve(int n)
    {
        const int capacity = this->getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(AllocatorType().get(this), this, newSize, sizeof(T));
        }
    }
};

class hkDataObjectToNative
{
public:
    // src: Havok (hkDataObjectToNative::PointerInfo), 32 bytes
    struct PointerInfo
    {
        void* addr;
        void* object;
        const char* className;
        bool isVariant;
    };

    // src: Havok (hkDataObjectToNative::Alloc)
    struct Alloc
    {
        void* addr;
        int size;
    };

    struct CopyInfoOut
    {
        CopyInfoOut();

        hkArray<PointerInfo, hkContainerTempAllocator> pointersOut;   // 00
        hkArray<Alloc, hkContainerTempAllocator> allocs;              // 10
    };
};

hkDataObjectToNative::CopyInfoOut::CopyInfoOut()
{
    pointersOut.reserve(32);
}
}   // namespace f4m_1417dc490

// @f4 0x1417dc550
namespace f4m_1417dc550 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dc550)

struct hkMemoryAllocator_1417dc550 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417dc550 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417dc550 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dc550*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dc550<Elem_1417dc550>;
}   // namespace f4m_1417dc550

// @f4 0x1417dc5b0
namespace f4m_1417dc5b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dc5b0)

struct hkMemoryAllocator_1417dc5b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417dc5b0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_1417dc5b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dc5b0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dc5b0<Elem_1417dc5b0>;
}   // namespace f4m_1417dc5b0

// @f4 0x1417dc610
namespace f4m_1417dc610 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417dc610)

struct hkMemoryAllocator_1417dc610 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417dc610 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1417dc610 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417dc610() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dc610*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dc610<Elem_1417dc610>;
}   // namespace f4m_1417dc610

// @f4 0x1417dc670
namespace f4m_1417dc670 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dc670)

struct hkMemoryAllocator_1417dc670 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417dc670 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417dc670 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dc670*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dc670<Elem_1417dc670>;
}   // namespace f4m_1417dc670

// @f4 0x1417dc770
namespace f4m_1417dc770 {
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

struct hkRefPtr_1417dc770 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1417dc770();
};

hkRefPtr_1417dc770::~hkRefPtr_1417dc770() {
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
}   // namespace f4m_1417dc770

// @f4 0x1417dc7d0
namespace f4m_1417dc7d0 {
class Allocator_1417dc7d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern char DAT_14382a4d0;

void FUN_1417dd440(void* object, Allocator_1417dc7d0* allocator);

struct Object_1417dc7d0 {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint8_t unk10[16];
};

void FUN_1417dc7d0(Object_1417dc7d0* buffer)
{
    Allocator_1417dc7d0* allocator = reinterpret_cast<Allocator_1417dc7d0*>(&DAT_14382a4d0);
    FUN_1417dd440(&buffer->unk10, allocator);
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t masked = static_cast<uint32_t>(count) & 0x3fffffffu;
        uint32_t scaled = masked + (masked << 1);
        allocator->unk20(buffer->data, scaled << 3);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417dc7d0

// @f4 0x1417dc9c0
namespace f4m_1417dc9c0 {
class Allocator_1417dc9c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern "C" {
    extern void* DAT_14382a4c8;
}

struct CountCell_1417dc9c0 {
    int32_t value;                   
};

struct TailPart_1417dc9c0 {
    void* data;                      
    uint32_t unk;                    
    int32_t count;                   
};

struct HeadPart_1417dc9c0 {
    void* data;                      
    uint32_t unk;                    
    int32_t count;                   
};

struct DualBuffer_1417dc9c0 {
    HeadPart_1417dc9c0 head;         
    TailPart_1417dc9c0 tail;         
};

void FUN_1417dc9c0(DualBuffer_1417dc9c0* buffer)
{
    TailPart_1417dc9c0* tail = &buffer->tail;
    int32_t count2 = tail->count;
    tail->unk = 0;
    if (count2 >= 0)
    {
        uint32_t bytes2 = static_cast<uint32_t>(count2 & 0x3fffffff) * 16;
        Allocator_1417dc9c0* allocator = reinterpret_cast<Allocator_1417dc9c0*>(&DAT_14382a4c8);
        allocator->unk20(tail->data, bytes2);
    }
    tail->data = 0;
    tail->count = static_cast<int32_t>(0x80000000u);

    HeadPart_1417dc9c0* head = &buffer->head;
    int32_t count1 = head->count;
    head->unk = 0;
    if (count1 >= 0)
    {
        uint32_t bytes1 = static_cast<uint32_t>(count1 & 0x3fffffff) * 32;
        Allocator_1417dc9c0* allocator = reinterpret_cast<Allocator_1417dc9c0*>(&DAT_14382a4c8);
        allocator->unk20(head->data, bytes1);
    }
    CountCell_1417dc9c0* countCell = reinterpret_cast<CountCell_1417dc9c0*>(&head->count);
    countCell->value = static_cast<int32_t>(0x80000000u);
    head->data = 0;
}
}   // namespace f4m_1417dc9c0

// @f4 0x1417dca60
namespace f4m_1417dca60 {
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

void* FUN_1417dca60()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1417dca60

// @f4 0x1417dcaa0
namespace f4m_1417dcaa0 {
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

void* FUN_1417dcaa0()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1417dcaa0

// @f4 0x1417dcae0
namespace f4m_1417dcae0 {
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

void FUN_1417dcae0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417dcae0

// @f4 0x1417dcb10
namespace f4m_1417dcb10 {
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

void FUN_1417dcb10(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417dcb10

// @f4 0x1417dcb50
namespace f4m_1417dcb50 {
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

void FUN_1417dcb50(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1417dcb50

// @f4 0x1417dcba0
namespace f4m_1417dcba0 {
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

void FUN_1417dcba0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1417dcba0

// @f4 0x1417dcbe0
namespace f4m_1417dcbe0 {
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

class Obj_1417dcbe0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1417dcbe0
template <>
void hkRefPtr<Obj_1417dcbe0>::operator=(Obj_1417dcbe0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1417dcbe0

// @f4 0x1417dcce0
namespace f4m_1417dcce0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*);
};


void* FUN_1417dcce0(Object* apArg1, void* apArg2)
{
    apArg1->m0->vf3(apArg2);
    return apArg2;
}
}   // namespace f4m_1417dcce0

// @f4 0x1417dcd70
namespace f4m_1417dcd70 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417dcd70)

struct hkMemoryAllocator_1417dcd70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1417dcd70 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1417dcd70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1417dcd70& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1417dcd70<Elem_1417dcd70>;
}   // namespace f4m_1417dcd70

// @f4 0x1417dcdd0
namespace f4m_1417dcdd0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417dcdd0)

struct hkMemoryAllocator_1417dcdd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1417dcdd0 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_1417dcdd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1417dcdd0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1417dcdd0<Elem_1417dcdd0>;
}   // namespace f4m_1417dcdd0

// @f4 0x1417dce30
namespace f4m_1417dce30 {
// src: PC_PDB_2019 0x1417dce30

struct hkMemoryAllocator_1417dce30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1417dce30 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1417dce30(hkArrayBase_1417dce30* self, hkMemoryAllocator_1417dce30* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1417dce30

// @f4 0x1417dce80
namespace f4m_1417dce80 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417dce80)

struct hkMemoryAllocator_1417dce80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1417dce80 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1417dce80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1417dce80& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1417dce80<Elem_1417dce80>;
}   // namespace f4m_1417dce80

// @f4 0x1417dcee0
namespace f4m_1417dcee0 {
struct PointerArray_1417dd0a0;

struct Object_1417dcee0
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint32_t unk10;                      
    uint32_t unk14;                      
};

struct Table_1417dcee0
{
    Object_1417dcee0* entries;            
    int32_t size;                        
    uint32_t capacityBits;               
};
void FUN_1414d7200(void*,PointerArray_1417dd0a0*,uint32_t);

Object_1417dcee0* FUN_1417dcee0(Table_1417dcee0* table, void* lock)
{
    if (table->size == (int32_t)(table->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, (PointerArray_1417dd0a0*)table, 0x18);

    Object_1417dcee0* slot = &table->entries[table->size];
    if (slot != 0)
        slot->unk10 = 0xffffffff;

    return &table->entries[table->size++];
}
}   // namespace f4m_1417dcee0

// @f4 0x1417dcf40
namespace f4m_1417dcf40 {
// addr: 0x1417dcf40
// src: reasoned name -- Havok array push-back for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);

struct Pair16_1417dcf40
{
    uint64_t first;
    uint64_t second;
};

struct hkArray_1417dcf40
{
    Pair16_1417dcf40* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

void FUN_1417dcf40(hkArray_1417dcf40* array, hkMemoryAllocator& allocator, const Pair16_1417dcf40* value)
{
    if (array->size == (int32_t)(array->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(allocator, array, sizeof(Pair16_1417dcf40));

    Pair16_1417dcf40* slot = array->data + array->size;
    if (slot != 0)
        *slot = *value;

    array->size++;
}
}   // namespace f4m_1417dcf40

// @f4 0x1417dcfa0
namespace f4m_1417dcfa0 {
struct PointerArray_1417dd0a0;

struct TwoQwordEntry_1417dcfa0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray_1417dcfa0
{
    TwoQwordEntry_1417dcfa0* data;
    int32_t size;
    uint32_t capacityBits;
};
void FUN_1414d7200(void*,PointerArray_1417dd0a0*,uint32_t);

void FUN_1417dcfa0(TwoQwordEntryArray_1417dcfa0* array, void* lock, const TwoQwordEntry_1417dcfa0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, (PointerArray_1417dd0a0*)array, 0x10);

    TwoQwordEntry_1417dcfa0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_1417dcfa0
