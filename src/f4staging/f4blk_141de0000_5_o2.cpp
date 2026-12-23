// src/f4staging/f4blk_141de0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5060
namespace f4m_141de5060 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141de5060)

struct hkMemoryAllocator_141de5060 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141de5060 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141de5060 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141de5060& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141de5060<Elem_141de5060>;
}   // namespace f4m_141de5060

// @f4 0x141de50d0
namespace f4m_141de50d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de50d0)

struct hkMemoryAllocator_141de50d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de50d0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141de50d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de50d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de50d0<Elem_141de50d0>;
}   // namespace f4m_141de50d0

// @f4 0x141de5150
namespace f4m_141de5150 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141eecb40(void* apThis);

void FUN_141de5150(void* apThis)
{
	if (apThis)
		FUN_141eecb40(apThis);
}
}   // namespace f4m_141de5150

// @f4 0x141de5170
namespace f4m_141de5170 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de5170(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5170

// @f4 0x141de5180
namespace f4m_141de5180 {
void FUN_141eecb40(void* pObject, int flag);

void* FUN_141de5180()
{
    char object[0x100];
    FUN_141eecb40(object, 0);
    return *(void**)object;
}
}   // namespace f4m_141de5180

// @f4 0x141de51c0
namespace f4m_141de51c0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e58500;

void FUN_141de51c0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e58500;
    }
}
}   // namespace f4m_141de51c0

// @f4 0x141de51e0
namespace f4m_141de51e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de51e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de51e0

// @f4 0x141de51f0
namespace f4m_141de51f0 {
extern unsigned char DAT_142e58500[];

void* FUN_141de51f0()
{
    return DAT_142e58500;
}
}   // namespace f4m_141de51f0

// @f4 0x141de5200
namespace f4m_141de5200 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e58500[];

Object* FUN_141de5200(Object* apArg1)
{
    apArg1->m0 = DAT_142e58500;
    return apArg1;
}
}   // namespace f4m_141de5200

// @f4 0x141de5210
namespace f4m_141de5210 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de5210(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de5210

// @f4 0x141de5220
namespace f4m_141de5220 {
class hkbLookAtModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbLookAtModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de5220

// @f4 0x141de5230
namespace f4m_141de5230 {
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

void FUN_141de5230(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de5230

// @f4 0x141de5280
namespace f4m_141de5280 {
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

hkObj* target_141de5280(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de5280

// @f4 0x141de52f0
namespace f4m_141de52f0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141eedf40(void* apThis);

void FUN_141de52f0(void* apThis)
{
	if (apThis)
		FUN_141eedf40(apThis);
}
}   // namespace f4m_141de52f0

// @f4 0x141de5310
namespace f4m_141de5310 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de5310(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5310

// @f4 0x141de5320
namespace f4m_141de5320 {
// src: REASONED 0x141de5320
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbManualSelectorGenerator
{
public:
	hkbManualSelectorGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xc8];
};

void* getVtablehkbManualSelectorGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbManualSelectorGenerator obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de5320

// @f4 0x141de5360
namespace f4m_141de5360 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e58ad0;

void FUN_141de5360(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e58ad0;
    }
}
}   // namespace f4m_141de5360

// @f4 0x141de5380
namespace f4m_141de5380 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de5380(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5380

// @f4 0x141de5390
namespace f4m_141de5390 {
extern unsigned char DAT_142e58ad0[];

void* FUN_141de5390()
{
    return DAT_142e58ad0;
}
}   // namespace f4m_141de5390

// @f4 0x141de53a0
namespace f4m_141de53a0 {
struct Obj_141de53a0
{
    void* FUN_141de53a0();
};

void* Obj_141de53a0::FUN_141de53a0()
{
    return this;
}
}   // namespace f4m_141de53a0

// @f4 0x141de53b0
namespace f4m_141de53b0 {
struct Obj_141de53b0
{
    void* FUN_141de53b0();
};

void* Obj_141de53b0::FUN_141de53b0()
{
    return this;
}
}   // namespace f4m_141de53b0

// @f4 0x141de53c0
namespace f4m_141de53c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e58ad0[];

Object* FUN_141de53c0(Object* apArg1)
{
    apArg1->m0 = DAT_142e58ad0;
    return apArg1;
}
}   // namespace f4m_141de53c0

// @f4 0x141de53d0
namespace f4m_141de53d0 {
class Object_141de0800;

struct Item_141de53d0 {
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
};

struct ItemArray_141de53d0 {
    void* vptr;                 
    uint64_t unk08;             
    uint64_t unk10;             
    Item_141de53d0* items;      
    uint32_t size;              
    uint32_t capacity;          
};

class MemoryAllocator_141de53d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t byteSize);
};

extern Object_141de0800 DAT_14382a4d0;
extern char DAT_142c4a7c0;

void FUN_14189a230(Item_141de53d0* item);

static inline MemoryAllocator_141de53d0* Allocator_141de53d0()
{
    return reinterpret_cast<MemoryAllocator_141de53d0*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
}

void FUN_141de53d0(ItemArray_141de53d0* array)
{
    Item_141de53d0* items = array->items;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        FUN_14189a230(&items[index]);
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141de53d0()->unk20(array->items, (capacity & 0x3fffffff) * 40);
    array->items = 0;
    (&array->capacity)[0] = 0x80000000;
    array->vptr = reinterpret_cast<uint8_t*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141de53d0

// @f4 0x141de5470
namespace f4m_141de5470 {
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

void FUN_141de5470(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de5470

// @f4 0x141de54c0
namespace f4m_141de54c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141de53d0(void* self);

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

hkObj* target_141de54c0(hkObj* self, uint32_t flags) {
    FUN_141de53d0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de54c0

// @f4 0x141de5530
namespace f4m_141de5530 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141eeeda0(void* apThis);

void FUN_141de5530(void* apThis)
{
	if (apThis)
		FUN_141eeeda0(apThis);
}
}   // namespace f4m_141de5530

// @f4 0x141de5550
namespace f4m_141de5550 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de5550(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5550

// @f4 0x141de5560
namespace f4m_141de5560 {
void FUN_141eeeda0(void* buffer, uint32_t flags);

void* FUN_141de5560()
{
    uint8_t buffer[0xF0];
    FUN_141eeeda0(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141de5560

// @f4 0x141de55a0
namespace f4m_141de55a0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e58f10;

void FUN_141de55a0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e58f10;
    }
}
}   // namespace f4m_141de55a0

// @f4 0x141de55c0
namespace f4m_141de55c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de55c0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de55c0

// @f4 0x141de55d0
namespace f4m_141de55d0 {
extern unsigned char DAT_142e58f10[];

void* FUN_141de55d0()
{
    return DAT_142e58f10;
}
}   // namespace f4m_141de55d0

// @f4 0x141de55e0
namespace f4m_141de55e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e58f10[];

Object* FUN_141de55e0(Object* apArg1)
{
    apArg1->m0 = DAT_142e58f10;
    return apArg1;
}
}   // namespace f4m_141de55e0

// @f4 0x141de55f0
namespace f4m_141de55f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de55f0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de55f0

// @f4 0x141de5600
namespace f4m_141de5600 {
class hkbManualSelectorTransitionEffectInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbManualSelectorTransitionEffectInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de5600

// @f4 0x141de5610
namespace f4m_141de5610 {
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

void FUN_141de5610(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de5610

// @f4 0x141de5660
namespace f4m_141de5660 {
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

hkObj* target_141de5660(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de5660

// @f4 0x141de56d0
namespace f4m_141de56d0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141eef540(void* apThis);

void FUN_141de56d0(void* apThis)
{
	if (apThis)
		FUN_141eef540(apThis);
}
}   // namespace f4m_141de56d0

// @f4 0x141de56f0
namespace f4m_141de56f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de56f0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de56f0

// @f4 0x141de5700
namespace f4m_141de5700 {
// src: REASONED - constructs an hkbMirrorModifier on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbMirrorModifier
{
public:
    hkbMirrorModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0xa];    // 0x08
};

void *FUN_141de5700()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbMirrorModifier tmp(flag);
    return tmp.m_first;
}
}   // namespace f4m_141de5700

// @f4 0x141de5740
namespace f4m_141de5740 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ef00c0(void* apThis);

void FUN_141de5740(void* apThis)
{
	if (apThis)
		FUN_141ef00c0(apThis);
}
}   // namespace f4m_141de5740

// @f4 0x141de5760
namespace f4m_141de5760 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de5760(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5760

// @f4 0x141de5770
namespace f4m_141de5770 {
// src: PC_PDB_2019 0x141de5770
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbModifierGenerator
{
public:
	hkbModifierGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x98];
};

void* getVtablehkbModifierGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbModifierGenerator obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de5770

// @f4 0x141de57b0
namespace f4m_141de57b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ef09b0(void* apThis);

void FUN_141de57b0(void* apThis)
{
	if (apThis)
		FUN_141ef09b0(apThis);
}
}   // namespace f4m_141de57b0

// @f4 0x141de57d0
namespace f4m_141de57d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de57d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de57d0

// @f4 0x141de57e0
namespace f4m_141de57e0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbModifierList
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;
    __int64 m_field9;
    __int64 m_field10;
    __int64 m_field11;
    __int64 m_field12;

    hkbModifierList(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de57e0
void* FUN_141de57e0()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbModifierList u(flag);
    return u.m_vtable;
}
}   // namespace f4m_141de57e0

// @f4 0x141de5820
namespace f4m_141de5820 {
extern uint8_t DAT_142e591e8[];
extern void FUN_1418bb890(void);

void FUN_141de5820(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1418bb890();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e591e8);
  }
  return;
}
}   // namespace f4m_141de5820

// @f4 0x141de5850
namespace f4m_141de5850 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de5850(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5850

// @f4 0x141de5860
namespace f4m_141de5860 {
// src: PC_PDB_2019 0x141de5860

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkbModifierWrapper : public hkbNode
{
public:
    hkbModifierWrapper(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0x50];
};

// src: PC_PDB_2019 0x141de5860
const void* FUN_141de5860()
{
    hkbModifierWrapper u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141de5860

// @f4 0x141de58a0
namespace f4m_141de58a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e591e8[];
void FUN_1418bb890(void*);

void* FUN_141de58a0(Object* apArg1)
{
    FUN_1418bb890(apArg1);
    apArg1->m0 = DAT_142e591e8;
    return apArg1;
}
}   // namespace f4m_141de58a0

// @f4 0x141de58d0
namespace f4m_141de58d0 {
// src: PC_PDB_2019 0x141de58d0

// Havok's reference-counted base object. The reference count and the
// memory-size flags share one 32-bit word at +0x8.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSizeAndFlags == 0)
            return;

        long oldValue;
        long newValue;
        do
        {
            oldValue = m_referenceCountAndFlags;
            newValue = (long)(((unsigned long)oldValue & 0xffff0000UL) |
                              (((unsigned long)oldValue - 1) & 0xffffUL));
        } while (_InterlockedCompareExchange(&m_referenceCountAndFlags, newValue, oldValue) != oldValue);

        if ((unsigned short)newValue == 0)
            deleteThisReferencedObject();
    }

    union
    {
        long m_referenceCountAndFlags;   // 0x08
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

// A behavior modifier; only the inherited reference handling is used here.
class hkbModifier : public hkReferencedObject
{
};

// A counted pointer to a Havok object; releasing it drops one reference.
template <typename T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr != 0)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

template class hkRefPtr<hkbModifier>;
}   // namespace f4m_141de58d0

// @f4 0x141de5940
namespace f4m_141de5940 {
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

void FUN_141de5940(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de5940

// @f4 0x141de5990
namespace f4m_141de5990 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ef1050(void* self);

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

hkObj* target_141de5990(hkObj* self, uint32_t flags) {
    FUN_141ef1050(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de5990

// @f4 0x141de5a00
namespace f4m_141de5a00 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ef1510(void* apThis);

void FUN_141de5a00(void* apThis)
{
	if (apThis)
		FUN_141ef1510(apThis);
}
}   // namespace f4m_141de5a00

// @f4 0x141de5a20
namespace f4m_141de5a20 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de5a20(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5a20

// @f4 0x141de5a30
namespace f4m_141de5a30 {
// src: PC_PDB_2019 0x141de5a30

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbMoveBoneAttachmentModifier
{
public:
    hkbMoveBoneAttachmentModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x70];
};

void* getVtablehkbMoveBoneAttachmentModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbMoveBoneAttachmentModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141de5a30

// @f4 0x141de5a70
namespace f4m_141de5a70 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ef1800(void* apThis);

void FUN_141de5a70(void* apThis)
{
	if (apThis)
		FUN_141ef1800(apThis);
}
}   // namespace f4m_141de5a70

// @f4 0x141de5a90
namespace f4m_141de5a90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de5a90(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5a90

// @f4 0x141de5aa0
namespace f4m_141de5aa0 {
// src: PC_PDB_2019 0x141de5aa0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbMoveCharacterModifier
{
public:
	hkbMoveCharacterModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkbMoveCharacterModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbMoveCharacterModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de5aa0

// @f4 0x141de5ae0
namespace f4m_141de5ae0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e596c0;

void FUN_141de5ae0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e596c0;
    }
}
}   // namespace f4m_141de5ae0

// @f4 0x141de5b00
namespace f4m_141de5b00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de5b00(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5b00

// @f4 0x141de5b10
namespace f4m_141de5b10 {
extern unsigned char DAT_142e596c0[];

void* FUN_141de5b10()
{
    return DAT_142e596c0;
}
}   // namespace f4m_141de5b10

// @f4 0x141de5b20
namespace f4m_141de5b20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e596c0[];

Object* FUN_141de5b20(Object* apArg1)
{
    apArg1->m0 = DAT_142e596c0;
    return apArg1;
}
}   // namespace f4m_141de5b20

// @f4 0x141de5b30
namespace f4m_141de5b30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de5b30(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de5b30

// @f4 0x141de5b40
namespace f4m_141de5b40 {
class hkbMoveCharacterModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbMoveCharacterModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de5b40

// @f4 0x141de5b50
namespace f4m_141de5b50 {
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

void FUN_141de5b50(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de5b50

// @f4 0x141de5ba0
namespace f4m_141de5ba0 {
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

hkObj* target_141de5ba0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de5ba0

// @f4 0x141de5c10
namespace f4m_141de5c10 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1419b12f0(void* apThis);

void FUN_141de5c10(void* apThis)
{
	if (apThis)
		FUN_1419b12f0(apThis);
}
}   // namespace f4m_141de5c10

// @f4 0x141de5c30
namespace f4m_141de5c30 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de5c30(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5c30

// @f4 0x141de5c40
namespace f4m_141de5c40 {
void FUN_1419b12f0(void* buffer, uint32_t flags);

void* FUN_141de5c40()
{
    uint8_t buffer[0xF0];
    FUN_1419b12f0(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141de5c40

// @f4 0x141de5c80
namespace f4m_141de5c80 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dc27e0;

void FUN_141de5c80(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dc27e0;
    }
}
}   // namespace f4m_141de5c80

// @f4 0x141de5ca0
namespace f4m_141de5ca0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de5ca0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5ca0

// @f4 0x141de5cb0
namespace f4m_141de5cb0 {
extern unsigned char DAT_142dc27e0[];

void* FUN_141de5cb0()
{
    return DAT_142dc27e0;
}
}   // namespace f4m_141de5cb0

// @f4 0x141de5cc0
namespace f4m_141de5cc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dc27e0[];

Object* FUN_141de5cc0(Object* apArg1)
{
    apArg1->m0 = DAT_142dc27e0;
    return apArg1;
}
}   // namespace f4m_141de5cc0

// @f4 0x141de5cd0
namespace f4m_141de5cd0 {
class hkbPoseMatchingGeneratorInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbPoseMatchingGeneratorInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de5cd0

// @f4 0x141de5ce0
namespace f4m_141de5ce0 {
extern unsigned char DAT_1465687a0[];

void* FUN_141de5ce0()
{
    return DAT_1465687a0;
}
}   // namespace f4m_141de5ce0

// @f4 0x141de5cf0
namespace f4m_141de5cf0 {
void FUN_141ef1ff0(void* object);

void FUN_141de5cf0(void* object)
{
    if (object != 0)
        FUN_141ef1ff0(object);
}
}   // namespace f4m_141de5cf0

// @f4 0x141de5d10
namespace f4m_141de5d10 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de5d10(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5d10

// @f4 0x141de5d20
namespace f4m_141de5d20 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbPoweredRagdollControlsModifier
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;
    __int64 m_field9;
    __int64 m_field10;
    __int64 m_field11;
    __int64 m_field12;
    __int64 m_field13;
    __int64 m_field14;
    __int64 m_field15;
    __int64 m_field16;
    __int64 m_field17;
    __int64 m_field18;

    hkbPoweredRagdollControlsModifier(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de5d20
void* FUN_141de5d20()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbPoweredRagdollControlsModifier u(flag);
    return u.m_vtable;
}
}   // namespace f4m_141de5d20

// @f4 0x141de5d70
namespace f4m_141de5d70 {
// Empty stub: returns immediately without touching any state.
void FUN_141de5d70() {
}
}   // namespace f4m_141de5d70

// @f4 0x141de5d80
namespace f4m_141de5d80 {
void FUN_14182f120(void* object);

void FUN_141de5d80(void* object)
{
    if (object != 0)
        FUN_14182f120(object);
}
}   // namespace f4m_141de5d80

// @f4 0x141de5da0
namespace f4m_141de5da0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de5da0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5da0

// @f4 0x141de5db0
namespace f4m_141de5db0 {
// addr: 0x141de5db0
// src: reasoned from disassembly of hkGeometry construction

struct hkFinishLoadedObjectFlag_141de5db0
{
    int m_finishing;
};

struct Geometry_141de5db0
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void FUN_14182f120(Geometry_141de5db0* self, hkFinishLoadedObjectFlag_141de5db0 flag);
}

void* FUN_141de5db0()
{
    hkFinishLoadedObjectFlag_141de5db0 flag = {0};
    Geometry_141de5db0 obj;
    FUN_14182f120(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de5db0

// @f4 0x141de5df0
namespace f4m_141de5df0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1418a5230(void* apThis);

void FUN_141de5df0(void* apThis)
{
	if (apThis)
		FUN_1418a5230(apThis);
}
}   // namespace f4m_141de5df0

// @f4 0x141de5e10
namespace f4m_141de5e10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de5e10(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5e10

// @f4 0x141de5e20
namespace f4m_141de5e20 {
// src: PC_PDB_2019 0x141de5e20
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbReferencePoseGenerator
{
public:
	hkbReferencePoseGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x88];
};

void* getVtablehkbReferencePoseGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbReferencePoseGenerator obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de5e20

// @f4 0x141de5e60
namespace f4m_141de5e60 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t FUN_1414b01b0(uint64_t);

extern unsigned char DAT_142e5a198[];

void FUN_141de5e60(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e5a198);
        FUN_1414b01b0((arg1 + 16));
    }
}
}   // namespace f4m_141de5e60

// @f4 0x141de5e90
namespace f4m_141de5e90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de5e90(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5e90

// @f4 0x141de5ea0
namespace f4m_141de5ea0 {
// src: PC_PDB_2019 0x141de5ea0
//
// A generated vtable getter for a type whose constructor is inline: the object is
// built with the finish-loaded flag clear and its first word is the table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkStringPtr
{
public:
	hkStringPtr(hkFinishLoadedObjectFlag flag);

	void* m_pString;   // +0
};

class hkStringObject
{
public:
	hkStringObject(hkFinishLoadedObjectFlag flag) : m_name(flag)
	{
	}

	virtual void ReservedVfunc();
	void* m_pUnused08;   // +8
	hkStringPtr m_name;  // +0x10
};

void* getVtablehkStringObject()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkStringObject obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de5ea0

// @f4 0x141de5ed0
namespace f4m_141de5ed0 {
// src: PC_PDB_2019 0x141de5ed0
// hkStringObject constructor: installs the vtable and starts the string member empty.

class hkFinishLoadedObjectFlag
{
public:
	int m_finishing;
};

class __declspec(align(16)) hkStringPtr
{
public:
	hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkStringObject
{
public:
	hkStringObject(hkFinishLoadedObjectFlag flag);

	virtual ~hkStringObject();

	hkStringPtr m_string;   // 0x10
};

hkStringObject::hkStringObject(hkFinishLoadedObjectFlag flag)
	: m_string(flag)
{
}
}   // namespace f4m_141de5ed0

// @f4 0x141de5f00
namespace f4m_141de5f00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1414b01c0(void*);

void* FUN_141de5f00(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de5f00

// @f4 0x141de5f40
namespace f4m_141de5f40 {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t);

extern uint32_t DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    int16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
};

class hkStringObject : public hkReferencedObject {
public:
    hkStringPtr m_string;

    static void operator delete(void* p, unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x141de5f40
void hkStringObject::operator delete(void* p, unsigned __int64 nbytes)
{
    hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
    unsigned __int64 size = nbytes;
    uint16_t storedSize = object->m_memSizeAndFlags;
    if (storedSize != 0xffff) {
        size = storedSize;
    }
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        reinterpret_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);
    heap->blockFree(p, static_cast<int>(size));
}
}   // namespace f4m_141de5f40
