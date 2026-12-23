// src/f4staging/f4blk_141500000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x141505020
namespace f4m_141505020 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141505020(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x48)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141505020

// @f4 0x141505060
namespace f4m_141505060 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141505060(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141505060

// @f4 0x141505090
namespace f4m_141505090 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141505090(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141505090

// @f4 0x1415050d0
namespace f4m_1415050d0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1415050d0(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x18)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1415050d0

// @f4 0x141505100
namespace f4m_141505100 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141505100(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x20)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141505100

// @f4 0x141505140
namespace f4m_141505140 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, int, void*);
};

extern int DAT_145b02960;
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int, void*, int, void*);

void FUN_141505140(void* apArg1, void* apArg2, int apArg3, void* apArg4)
{
    ((TlsGetValue(DAT_145b02960, apArg2, apArg3, apArg4))->m60)->vf5(apArg2, apArg3, apArg4);
}
}   // namespace f4m_141505140

// @f4 0x141505190
namespace f4m_141505190 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141505190(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x40)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141505190

// @f4 0x1415051c0
namespace f4m_1415051c0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1415051c0(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x48)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1415051c0

// @f4 0x141505280
namespace f4m_141505280 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141505280(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_141505280

// @f4 0x1415052c0
namespace f4m_1415052c0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1415052c0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_1415052c0

// @f4 0x141505300
namespace f4m_141505300 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141505300(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_141505300

// @f4 0x141505350
namespace f4m_141505350 {
extern uint32_t DAT_145b02960;

void FUN_14174c980();

struct Reporter_141505350 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData_141505350 {
    void* unk00;    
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
    Reporter_141505350* reporter;    
};

void* FUN_141505350(void* object, uint32_t flags)
{
    FUN_14174c980();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData_141505350* data = (ThreadData_141505350*)TlsGetValue(DAT_145b02960);
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace f4m_141505350

// @f4 0x1415053a0
namespace f4m_1415053a0 {
extern uint32_t DAT_145b02960;

void FUN_14174c980();

struct Reporter_1415053a0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData_1415053a0 {
    void* unk00;    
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
    Reporter_1415053a0* reporter;    
};

void* FUN_1415053a0(void* object, uint32_t flags)
{
    FUN_14174c980();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData_1415053a0* data = (ThreadData_1415053a0*)TlsGetValue(DAT_145b02960);
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace f4m_1415053a0

// @f4 0x1415053f0
namespace f4m_1415053f0 {
extern uint32_t DAT_145b02960;

void FUN_14174c980();

struct Reporter_1415053f0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData_1415053f0 {
    void* unk00;    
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
    Reporter_1415053f0* reporter;    
};

void* FUN_1415053f0(void* object, uint32_t flags)
{
    FUN_14174c980();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData_1415053f0* data = (ThreadData_1415053f0*)TlsGetValue(DAT_145b02960);
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace f4m_1415053f0

// @f4 0x141505440
namespace f4m_141505440 {
void FUN_14174c980(void*);

void* FUN_141505440(void* apArg1)
{
    FUN_14174c980(apArg1);
    return apArg1;
}
}   // namespace f4m_141505440

// @f4 0x141505470
namespace f4m_141505470 {
int FUN_141505470()
{
    return 0;
}
}   // namespace f4m_141505470

// @f4 0x141505480
namespace f4m_141505480 {
// src: PC_PDB_2019 (hkMemoryAllocator), 8 bytes
class hkMemoryAllocator {
public:
    virtual void resetPeakMemoryStatistics();
};

// src: PC_PDB_2019 0x141505480
void hkMemoryAllocator::resetPeakMemoryStatistics()
{
}
}   // namespace f4m_141505480

// @f4 0x141505490
namespace f4m_141505490 {
// src: PC_PDB_2019 0x141505490
class hkMemoryAllocator;
class hkMemoryRouter {
public:
    class hkMemoryAllocator & temp();
};

class hkMemoryAllocator & hkMemoryRouter::temp()
{
    return **reinterpret_cast<class hkMemoryAllocator* const*>(reinterpret_cast<const char*>(this) + 0x50);
}
}   // namespace f4m_141505490

// @f4 0x1415054a0
namespace f4m_1415054a0 {
class hkTypeInfo { public: const char* m_typeName; const char* m_scopedName; void* m_finish; void* m_cleanup; const void* m_vtable; unsigned long long m_size; };
class hkClass {
public:
    const char* getName() const;
    int getNumInterfaces() const;
};

class hkClassNameRegistry_x {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void registerClass(const hkClass* klass, const char* name);
};
class hkTypeInfoRegistry_x {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void addType(const hkTypeInfo* info);
};
class hkVtableClassRegistry_x {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void registerVtable(const void* vtable, const hkClass* klass);
};
extern hkClassNameRegistry_x* DAT_145b070b0;
extern hkTypeInfoRegistry_x* DAT_145b070b8;
extern hkVtableClassRegistry_x* DAT_145b070a8;

class hkBuiltinTypeRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void addType(const hkTypeInfo* info, const hkClass* klass);
};

// src: PC_PDB_2019 0x1415054a0
void hkBuiltinTypeRegistry::addType(const hkTypeInfo* info, const hkClass* klass)
{
    hkClassNameRegistry_x* names = DAT_145b070b0;
    names->registerClass(klass, klass->getName());
    DAT_145b070b8->addType(info);
    if (klass->getNumInterfaces() > 0)
        DAT_145b070a8->registerVtable(info->m_vtable, klass);
}
}   // namespace f4m_1415054a0

// @f4 0x1415056d0
namespace f4m_1415056d0 {
// src: PC_PDB_2019 0x1415056d0
// hkStringMap<hkClass const*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

class hkClass;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

// The hash table a string map is built on.
template <typename OPS, typename ALLOC>
struct hkCachedHashMap
{
public:
	hkCachedHashMap(OPS a_ops);
};

template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<hkClass const*, hkContainerHeapAllocator>;
}   // namespace f4m_1415056d0

// @f4 0x141505730
namespace f4m_141505730 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142dbd218[];
void FUN_141506460(Object*);

void* FUN_141505730(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dbd218;
    FUN_141506460(apArg1);
    return apArg1;
}
}   // namespace f4m_141505730

// @f4 0x141505760
namespace f4m_141505760 {
// addr: 0x141505760
// src: reasoned name -- hkDefaultClassNameRegistry constructor

struct hkStringMapOperations_141505760 {};

struct hkCachedHashMap_141505760 {
    void* impl;
};

void FUN_1417c88c0(hkCachedHashMap_141505760* self, hkStringMapOperations_141505760 ops);

extern void* DAT_142dbd0e8[];
extern const char DAT_142dbcc80[];
extern void* DAT_142dbd158[];

struct hkDefaultClassNameRegistry_141505760 {
    void* vtable;
    uint32_t memSizeAndRefCount;
    const char* name;
    hkCachedHashMap_141505760 map;
};

hkDefaultClassNameRegistry_141505760* FUN_141505760(hkDefaultClassNameRegistry_141505760* self)
{
    self->memSizeAndRefCount = 0xffff0001u;
    self->vtable = DAT_142dbd0e8;
    self->name = DAT_142dbcc80;
    FUN_1417c88c0(&self->map, hkStringMapOperations_141505760());
    self->vtable = DAT_142dbd158;
    return self;
}
}   // namespace f4m_141505760

// @f4 0x1415057b0
namespace f4m_1415057b0 {
extern const void* const DAT_142dbd0e8[];

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

struct hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator
{
};

void FUN_1417c88c0(hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map, hkStringMapOperations operations);

struct hkClassNameRegistry
{
    const void* vtable;
    uint32_t field08;
    uint8_t pad0C[4];
};

struct hkDynamicClassNameRegistry : hkClassNameRegistry
{
    const char* m_name;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator m_map;

    // src: PC_PDB_2019 0x1415057b0
    hkDynamicClassNameRegistry(char const* name);
};

hkDynamicClassNameRegistry::hkDynamicClassNameRegistry(char const* name)
{
    m_name = name;
    vtable = DAT_142dbd0e8;
    field08 = 0xffff0001u;
    FUN_1417c88c0(&m_map, hkStringMapOperations());
}
}   // namespace f4m_1415057b0

// @f4 0x141505820
namespace f4m_141505820 {
class hkClass;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
};

extern hkMemoryAllocator DAT_14382a4d0;

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141505820
template <>
hkArray<const hkClass*, hkContainerHeapAllocator>::~hkArray()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &DAT_14382a4d0;
        allocator->bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(const hkClass*)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141505820

// @f4 0x141505890
namespace f4m_141505890 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141505890(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141505890

// @f4 0x141505900
namespace f4m_141505900 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1417c8910(void*);

void* FUN_141505900(Object* apArg1)
{
    FUN_1417c8910(&apArg1->m18);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141505900

// @f4 0x141505930
namespace f4m_141505930 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1417c8910(void*);

void* FUN_141505930(Object* apArg1)
{
    FUN_1417c8910(&apArg1->m18);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141505930

// @f4 0x141505970
namespace f4m_141505970 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void* FUN_141505970(Object* apArg1)
{
    FUN_1416dc710(&apArg1->m10, DAT_14382a4d0);
    FUN_1416dc570(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141505970

// @f4 0x1415059b0
namespace f4m_1415059b0 {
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

void FUN_1415059b0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1415059b0

// @f4 0x1415059e0
namespace f4m_1415059e0 {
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

void FUN_1415059e0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1415059e0

// @f4 0x141505a10
namespace f4m_141505a10 {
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

void FUN_141505a10(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141505a10

// @f4 0x141505a40
namespace f4m_141505a40 {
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

void FUN_141505a40(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141505a40

// @f4 0x141505a70
namespace f4m_141505a70 {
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

void FUN_141505a70(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141505a70

// @f4 0x141505ac0
namespace f4m_141505ac0 {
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

void FUN_141505ac0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141505ac0

// @f4 0x141505b10
namespace f4m_141505b10 {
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

void FUN_141505b10(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141505b10

// @f4 0x141505b60
namespace f4m_141505b60 {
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

void FUN_141505b60(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141505b60

// @f4 0x141505bb0
namespace f4m_141505bb0 {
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

void FUN_141505bb0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141505bb0

// @f4 0x141505c10
namespace f4m_141505c10 {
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

hkObj* target_141505c10(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141505c10

// @f4 0x141505c70
namespace f4m_141505c70 {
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

hkObj* target_141505c70(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141505c70

// @f4 0x141505cd0
namespace f4m_141505cd0 {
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

hkObj* target_141505cd0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141505cd0

// @f4 0x141505d30
namespace f4m_141505d30 {
void FUN_1417c8910(void* self);

extern char DAT_142c4a7c0;
extern uint32_t DAT_145b02960;

struct Allocator_141505d30 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsBlock_141505d30 {
    char pad00[0x58];
    Allocator_141505d30* allocator;
};

struct Object_141505d30 {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
    char pad0c[0x0c];
};

Object_141505d30* FUN_141505d30(Object_141505d30* self, int flags)
{
    FUN_1417c8910((char*)self + 0x18);
    self->vtable = &DAT_142c4a7c0;

    if (flags & 1)
    {
        uint32_t size = 0x38;
        if (self->memSize != 0xffff)
            size = self->memSize;

        TlsBlock_141505d30* tls = (TlsBlock_141505d30*)TlsGetValue(DAT_145b02960);
        Allocator_141505d30* allocator = tls->allocator;
        allocator->unk10(self, size);
    }

    return self;
}
}   // namespace f4m_141505d30

// @f4 0x141505da0
namespace f4m_141505da0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
void FUN_1417c8910(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_141505da0(Object* apArg1, int apArg2)
{
    FUN_1417c8910(&apArg1->m18, apArg2);
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x30;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        TlsGetValue(DAT_145b02960)->m58->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace f4m_141505da0

// @f4 0x141505e10
namespace f4m_141505e10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_141505e10(Object* apArg1, int apArg2)
{
    FUN_1416dc710(&apArg1->m10, DAT_14382a4d0);
    FUN_1416dc570(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x20;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        TlsGetValue(DAT_145b02960)->m58->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace f4m_141505e10

// @f4 0x141505ed0
namespace f4m_141505ed0 {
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

void FUN_141505ed0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141505ed0

// @f4 0x141505f30
namespace f4m_141505f30 {
// src: PC_PDB_2019 0x141505f30
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct hkClass
{
	struct hkClass;;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141505f30
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<const hkClass*>;
}   // namespace f4m_141505f30

// @f4 0x141505f80
namespace f4m_141505f80 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkClass;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141505f80
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hkClass*>::_pushBack(hkMemoryAllocator& alloc, const hkClass* const& t);
}   // namespace f4m_141505f80

// @f4 0x141505fe0
namespace f4m_141505fe0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141505fe0)

struct hkMemoryAllocator_141505fe0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141505fe0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141505fe0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141505fe0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141505fe0<Elem_141505fe0>;
}   // namespace f4m_141505fe0
