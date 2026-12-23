// src/f4staging/f4blk_141a90000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141a95060
namespace f4m_141a95060 {
// src: PC_PDB_2019 0x141a95060 (Havok/Common/Visualize/Serialize/hkDisplaySerializeIStream.cpp)
// hkDisplaySerializeIStream::readVectorArray: reads an element count, then appends that many vectors read with
// readQuadVector4.

class hkMemoryAllocator;

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
struct hkResult
{
public:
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

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    __m128 m_quad;
};

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    struct Allocator
    {
        hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
    };
};

// src: Havok (hkArrayBase<T>, the parts used here)
template <class T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return 0;
    }

    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        const int oldSize = m_size;
        _reserve(alloc, oldSize + n);
        m_size += n;
        return m_data + oldSize;
    }

    T* m_data;                // 00
    int m_size;               // 08
    int m_capacityAndFlags;   // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(typename Allocator::Allocator().get(this), n); }
};

// src: PC_PDB_2019 (hkIArchive)
class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);

    int read32()
    {
        int i;
        readArrayGeneric(&i, 4, 1);
        return i;
    }
};

// src: PC_PDB_2019 (hkDisplaySerializeIStream)
class hkDisplaySerializeIStream : public hkIArchive
{
public:
    void readQuadVector4(hkVector4f& v);
    void readVectorArray(hkArray<hkVector4f, hkContainerHeapAllocator>& v);
};

// src: PC_PDB_2019 0x141a95060
void hkDisplaySerializeIStream::readVectorArray(hkArray<hkVector4f, hkContainerHeapAllocator>& v)
{
    int numElems = read32();
    for (int i = 0; i < numElems; ++i)
    {
        readQuadVector4(*v.expandBy(1));
    }
}
}   // namespace f4m_141a95060

// @f4 0x141a959f0
namespace f4m_141a959f0 {
void FUN_1419413e0(void* self, void** out, int count, int flags);

void FUN_141a959f0(void* self, void* dest)
{
    void* result;
    FUN_1419413e0(self, &result, 8, 1);
    *(void**)dest = result;
}
}   // namespace f4m_141a959f0

// @f4 0x141a95a30
namespace f4m_141a95a30 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141a94e70(void*, void*);

void FUN_141a95a30(void* apArg1, Object* apArg2)
{
    FUN_141a94e70(apArg1, apArg2);
    FUN_141a94e70(apArg1, &apArg2->m10);
}
}   // namespace f4m_141a95a30

// @f4 0x141a95a60
namespace f4m_141a95a60 {
struct GlobalVtbl_141a95a60
{
    uint8_t unk00[0x20];
    void* (*get)(void* self);
};

struct Global_141a95a60
{
    GlobalVtbl_141a95a60* vtbl;
};

struct TargetVtbl_141a95a60
{
    uint8_t unk00[0x38];
    void* (*invoke)(void* self, void* a, void* b);
};

struct Target_141a95a60
{
    TargetVtbl_141a95a60* vtbl;
};

extern Global_141a95a60* DAT_145b02b90;

void* FUN_141aab1e0();
void* FUN_1414ff3b0(void* arg);

void* FUN_141a95a60(Target_141a95a60* self)
{
    void* global = DAT_145b02b90->vtbl->get(DAT_145b02b90);
    TargetVtbl_141a95a60* vtbl = self->vtbl;
    void* a = FUN_1414ff3b0(FUN_141aab1e0());
    return vtbl->invoke(self, a, global);
}
}   // namespace f4m_141a95a60

// @f4 0x141a95ac0
namespace f4m_141a95ac0 {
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

void FUN_141a95ac0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a95ac0

// @f4 0x141a95af0
namespace f4m_141a95af0 {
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

void FUN_141a95af0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a95af0

// @f4 0x141a95b20
namespace f4m_141a95b20 {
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

void FUN_141a95b20(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a95b20

// @f4 0x141a95b50
namespace f4m_141a95b50 {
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

void FUN_141a95b50(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a95b50

// @f4 0x141a95b80
namespace f4m_141a95b80 {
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

void FUN_141a95b80(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a95b80

// @f4 0x141a95bb0
namespace f4m_141a95bb0 {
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

void FUN_141a95bb0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a95bb0

// @f4 0x141a95be0
namespace f4m_141a95be0 {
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

void FUN_141a95be0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a95be0

// @f4 0x141a95c10
namespace f4m_141a95c10 {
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

void FUN_141a95c10(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a95c10

// @f4 0x141a95c40
namespace f4m_141a95c40 {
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

void FUN_141a95c40(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a95c40

// @f4 0x141a95c90
namespace f4m_141a95c90 {
// src: PC_PDB_2019 0x141a95c90
// hkDisplaySerializeIStream::`scalar deleting destructor' (slot 0 of the
// class's vtable): destroy the archive, then release it back to the thread
// heap when the delete flag is set.

extern unsigned long DAT_145b02960;   // thread-local memory manager index

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The heap an archive block is released back to.
class hkMemoryHeap
{
public:
    virtual void* Allocate(unsigned int size);              // 0x00
    virtual void* Reallocate(void* p, unsigned int size);   // 0x08
    virtual void  Free(void* p, unsigned int size);         // 0x10
};

class hkThreadMemory
{
public:
    uint8_t      Reserved[0x58];    // 0x00
    hkMemoryHeap* pThreadHeap;      // 0x58

    static hkMemoryHeap* GetThreadHeap()
    {
        hkThreadMemory* pThread =
            (hkThreadMemory*)TlsGetValue(DAT_145b02960);
        return pThread->pThreadHeap;
    }
};

class hkIArchive
{
public:
    virtual ~hkIArchive();          // 0x00

    uint16_t f08;                   // 0x08
    uint16_t m_sizeHint;            // 0x0a allocation size kept by the owner
    uint32_t f0c;                   // 0x0c
    uint64_t f10;                   // 0x10
    uint64_t f18;                   // 0x18
};

class hkDisplaySerializeIStream : public hkIArchive
{
public:
    virtual ~hkDisplaySerializeIStream();
};

void* FUN_141a95c90(hkDisplaySerializeIStream* self, unsigned int flags)
{
    self->hkIArchive::~hkIArchive();
    if (flags & 1)
    {
        unsigned int size = (self->m_sizeHint == 0xffff)
            ? (unsigned int)sizeof(hkDisplaySerializeIStream)
            : (unsigned int)self->m_sizeHint;
        hkThreadMemory::GetThreadHeap()->Free(self, size);
    }
    return self;
}
}   // namespace f4m_141a95c90

// @f4 0x141a95cf0
namespace f4m_141a95cf0 {
void FUN_1419413e0(void*, void*, int, int);

int FUN_141a95cf0(void* apArg1)
{
    unsigned char tmp;
    FUN_1419413e0(apArg1, &tmp, 1, 1);
    return tmp;
}
}   // namespace f4m_141a95cf0

// @f4 0x141a95d40
namespace f4m_141a95d40 {
void FUN_1414b01b0(void* object);

void FUN_141a95d40(void* object)
{
    if (object != 0)
        FUN_1414b01b0(object);
}
}   // namespace f4m_141a95d40

// @f4 0x141a95d60
namespace f4m_141a95d60 {
void FUN_1414b01c0();

void FUN_141a95d60(void)
{
    FUN_1414b01c0();
    return;
}
}   // namespace f4m_141a95d60

// @f4 0x141a95d70
namespace f4m_141a95d70 {
extern uint8_t DAT_142de8a30;

void FUN_141a95d70(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de8a30;
    }
}
}   // namespace f4m_141a95d70

// @f4 0x141a95d90
namespace f4m_141a95d90 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141a95d90(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a95d90

// @f4 0x141a95da0
namespace f4m_141a95da0 {
extern unsigned char DAT_142de8a30[];

void* FUN_141a95da0()
{
    return DAT_142de8a30;
}
}   // namespace f4m_141a95da0

// @f4 0x141a95db0
namespace f4m_141a95db0 {
// src: PC_PDB_2019 0x141a95db0  hkEnum<hkbVariableBindingSet::Binding::BindingType,signed char>::hkEnum<hkbVariableBindingSet::Binding::BindingType,signed char>()
struct FUN_141a95db0
{
    FUN_141a95db0();
};

FUN_141a95db0::FUN_141a95db0()
{
}
}   // namespace f4m_141a95db0

// @f4 0x141a95dc0
namespace f4m_141a95dc0 {
// src: PC_PDB_2019 0x141a95dc0  hkArrayBase<hkbVariableBindingSet::Binding>::hkArrayBase<hkbVariableBindingSet::Binding>(hkFinishLoadedObjectFlag f)
struct FUN_141a95dc0
{
    FUN_141a95dc0();
};

FUN_141a95dc0::FUN_141a95dc0()
{
}
}   // namespace f4m_141a95dc0

// @f4 0x141a95dd0
namespace f4m_141a95dd0 {
// src: PC_PDB_2019 0x141a95dd0  hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags,signed char>::hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags,signed char>()
struct FUN_141a95dd0
{
    FUN_141a95dd0();
};

FUN_141a95dd0::FUN_141a95dd0()
{
}
}   // namespace f4m_141a95dd0

// @f4 0x141a95de0
namespace f4m_141a95de0 {
// src: PC_PDB_2019 0x141a95de0  hkEnum<hkClassMember::Type,unsigned char>::hkEnum<hkClassMember::Type,unsigned char>()
struct FUN_141a95de0
{
    FUN_141a95de0();
};

FUN_141a95de0::FUN_141a95de0()
{
}
}   // namespace f4m_141a95de0

// @f4 0x141a95df0
namespace f4m_141a95df0 {
// src: PC_PDB_2019 0x141a95df0  
struct FUN_141a95df0
{
    FUN_141a95df0();
};

FUN_141a95df0::FUN_141a95df0()
{
}
}   // namespace f4m_141a95df0

// @f4 0x141a95e00
namespace f4m_141a95e00 {
void FUN_1414b01b0(void*);

void* FUN_141a95e00(void* apArg1)
{
    FUN_1414b01b0(apArg1);
    return apArg1;
}
}   // namespace f4m_141a95e00

// @f4 0x141a95ff0
namespace f4m_141a95ff0 {
struct __declspec(align(32)) ParamBuffer_141a95ff0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
};

void FUN_141aacfd0(ParamBuffer_141a95ff0* params);
void* FUN_141a95ec0(void* arg, ParamBuffer_141a95ff0* params);

void* FUN_141a95ff0(void* arg)
{
    ParamBuffer_141a95ff0 params;
    FUN_141aacfd0(&params);
    return FUN_141a95ec0(arg, &params);
}
}   // namespace f4m_141a95ff0
