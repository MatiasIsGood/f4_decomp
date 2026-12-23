// src/f4staging/f4blk_141de0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141de4020
namespace f4m_141de4020 {
class hkbFootIkModifier_Leg {
public:
    char pad[0x58];
    hkReferencedObject* m_ground;
    char pad2[0x90 - 0x60];

    __forceinline void operator delete(void* p, hk_size_t) {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, 0x90);
    }
};

// src: PC_PDB_2019 0x141de4020
extern "C" hkbFootIkModifier_Leg* FUN_141de4020(hkbFootIkModifier_Leg* self, unsigned int flags)
{
    hkReferencedObject** g = (hkReferencedObject**)((char*)self + 0x58);
    if (*g) (*g)->removeReference();
    *g = 0;
    if ((flags & 1) && self) {
        hkbFootIkModifier_Leg::operator delete(self, 0x90);
    }
    return self;
}
}   // namespace f4m_141de4020

// @f4 0x141de40d0
namespace f4m_141de40d0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1418d3cf0(void* apThis);

void FUN_141de40d0(void* apThis)
{
	if (apThis)
		FUN_1418d3cf0(apThis);
}
}   // namespace f4m_141de40d0

// @f4 0x141de40f0
namespace f4m_141de40f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de40f0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de40f0

// @f4 0x141de4100
namespace f4m_141de4100 {
// src: REASONED - constructs an hkbGeneratorTransitionEffect on the stack (zeroed finish flag) and
// returns the pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbGeneratorTransitionEffect
{
public:
    hkbGeneratorTransitionEffect(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x1a];   // 0x08
};

void *FUN_141de4100()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbGeneratorTransitionEffect tmp(flag);
    return tmp.m_first;
}
}   // namespace f4m_141de4100

// @f4 0x141de4140
namespace f4m_141de4140 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de98a0;

void FUN_141de4140(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de98a0;
    }
}
}   // namespace f4m_141de4140

// @f4 0x141de4160
namespace f4m_141de4160 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de4160(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4160

// @f4 0x141de4170
namespace f4m_141de4170 {
extern unsigned char DAT_142de98a0[];

void* FUN_141de4170()
{
    return DAT_142de98a0;
}
}   // namespace f4m_141de4170

// @f4 0x141de4180
namespace f4m_141de4180 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de98a0[];

Object* FUN_141de4180(Object* apArg1)
{
    apArg1->m0 = DAT_142de98a0;
    return apArg1;
}
}   // namespace f4m_141de4180

// @f4 0x141de4190
namespace f4m_141de4190 {
class hkbGeneratorTransitionEffectInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbGeneratorTransitionEffectInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de4190

// @f4 0x141de41a0
namespace f4m_141de41a0 {
extern unsigned char DAT_146567750[];

void* FUN_141de41a0()
{
    return DAT_146567750;
}
}   // namespace f4m_141de41a0

// @f4 0x141de41b0
namespace f4m_141de41b0 {
void FUN_141ede050(void* object);

void FUN_141de41b0(void* object)
{
    if (object != 0)
        FUN_141ede050(object);
}
}   // namespace f4m_141de41b0

// @f4 0x141de41d0
namespace f4m_141de41d0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de41d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de41d0

// @f4 0x141de4220
namespace f4m_141de4220 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141eded50(void* apThis);

void FUN_141de4220(void* apThis)
{
	if (apThis)
		FUN_141eded50(apThis);
}
}   // namespace f4m_141de4220

// @f4 0x141de4240
namespace f4m_141de4240 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de4240(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4240

// @f4 0x141de4250
namespace f4m_141de4250 {
// src: PC_PDB_2019 0x141de4250
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbGetUpModifier
{
public:
	hkbGetUpModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x88];
};

void* getVtablehkbGetUpModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbGetUpModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de4250

// @f4 0x141de4290
namespace f4m_141de4290 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e54700;

void FUN_141de4290(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e54700;
    }
}
}   // namespace f4m_141de4290

// @f4 0x141de42b0
namespace f4m_141de42b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de42b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de42b0

// @f4 0x141de42c0
namespace f4m_141de42c0 {
extern unsigned char DAT_142e54700[];

void* FUN_141de42c0()
{
    return DAT_142e54700;
}
}   // namespace f4m_141de42c0

// @f4 0x141de42d0
namespace f4m_141de42d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e54700[];

Object* FUN_141de42d0(Object* apArg1)
{
    apArg1->m0 = DAT_142e54700;
    return apArg1;
}
}   // namespace f4m_141de42d0

// @f4 0x141de42e0
namespace f4m_141de42e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de42e0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de42e0

// @f4 0x141de42f0
namespace f4m_141de42f0 {
class hkbGetUpModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbGetUpModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de42f0

// @f4 0x141de4300
namespace f4m_141de4300 {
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

void FUN_141de4300(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de4300

// @f4 0x141de4350
namespace f4m_141de4350 {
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

hkObj* target_141de4350(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de4350

// @f4 0x141de43c0
namespace f4m_141de43c0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141edefa0(void* apThis);

void FUN_141de43c0(void* apThis)
{
	if (apThis)
		FUN_141edefa0(apThis);
}
}   // namespace f4m_141de43c0

// @f4 0x141de43e0
namespace f4m_141de43e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de43e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de43e0

// @f4 0x141de43f0
namespace f4m_141de43f0 {
// src: PC_PDB_2019 0x141de43f0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int flag) : m_flag(flag) {}

    int m_flag;
};

struct hkbGetWorldFromModelModifier
{
    hkbGetWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

    void* vfptr;
    int   unk08[0x1c];
};

void* getVtablehkbGetWorldFromModelModifier()
{
    hkbGetWorldFromModelModifier u(hkFinishLoadedObjectFlag(0));
    return u.vfptr;
}
}   // namespace f4m_141de43f0

// @f4 0x141de4430
namespace f4m_141de4430 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e54968;

void FUN_141de4430(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e54968;
    }
}
}   // namespace f4m_141de4430

// @f4 0x141de4450
namespace f4m_141de4450 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de4450(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4450

// @f4 0x141de4460
namespace f4m_141de4460 {
extern unsigned char DAT_142e54968[];

void* FUN_141de4460()
{
    return DAT_142e54968;
}
}   // namespace f4m_141de4460

// @f4 0x141de4470
namespace f4m_141de4470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e54968[];

Object* FUN_141de4470(Object* apArg1)
{
    apArg1->m0 = DAT_142e54968;
    return apArg1;
}
}   // namespace f4m_141de4470

// @f4 0x141de4480
namespace f4m_141de4480 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de4480(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de4480

// @f4 0x141de4490
namespace f4m_141de4490 {
class hkbGetWorldFromModelModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbGetWorldFromModelModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de4490

// @f4 0x141de44a0
namespace f4m_141de44a0 {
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

void FUN_141de44a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de44a0

// @f4 0x141de44f0
namespace f4m_141de44f0 {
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

hkObj* target_141de44f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de44f0

// @f4 0x141de4570
namespace f4m_141de4570 {
// Empty stub: returns immediately without touching any state.
void FUN_141de4570() {
}
}   // namespace f4m_141de4570

// @f4 0x141de4580
namespace f4m_141de4580 {
// Empty stub: returns immediately without touching any state.
void FUN_141de4580() {
}
}   // namespace f4m_141de4580

// @f4 0x141de4590
namespace f4m_141de4590 {
void FUN_141edfaa0(void* object);

void FUN_141de4590(void* object)
{
    if (object != 0)
        FUN_141edfaa0(object);
}
}   // namespace f4m_141de4590

// @f4 0x141de45b0
namespace f4m_141de45b0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de45b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de45b0

// @f4 0x141de45c0
namespace f4m_141de45c0 {
// The flag a Havok object constructor is given for a plain construction.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;   // 0x00
};

// A behavior graph modifier: the first member is its table pointer.
class hkbHandIkControlsModifier
{
public:
    hkbHandIkControlsModifier(hkFinishLoadedObjectFlag finishLoadedObjectFlag);

    void* m_first;            // 0x00
    uint8_t m_rest[0x60];     // 0x08
};

// src: PC_PDB_2019 0x141de45c0
void* FUN_141de45c0()
{
    hkbHandIkControlsModifier obj((hkFinishLoadedObjectFlag()));
    return obj.m_first;
}
}   // namespace f4m_141de45c0

// @f4 0x141de4650
namespace f4m_141de4650 {
// addr: 0x1419b5830
// src: RTTI

void FUN_1414b01b0(void* p);

void FUN_141de4650(void* obj)
{
    if (obj != 0)
        FUN_1414b01b0((uint8_t*)obj + 0x58);
}
}   // namespace f4m_141de4650

// @f4 0x141de4670
namespace f4m_141de4670 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void FUN_1414b01c0(void*);

void FUN_141de4670(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m58);
}
}   // namespace f4m_141de4670

// @f4 0x141de4680
namespace f4m_141de4680 {
void FUN_141ee4010(void* object);

void FUN_141de4680(void* object)
{
    if (object != 0)
        FUN_141ee4010(object);
}
}   // namespace f4m_141de4680

// @f4 0x141de46a0
namespace f4m_141de46a0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de46a0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de46a0

// @f4 0x141de46b0
namespace f4m_141de46b0 {
// src: PC_PDB_2019 0x141de46b0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbHandIkModifier
{
public:
	hkbHandIkModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkbHandIkModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbHandIkModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de46b0

// @f4 0x141de46d0
namespace f4m_141de46d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void FUN_1414b01b0(void*);

void* FUN_141de46d0(Object* apArg1)
{
    FUN_1414b01b0(&apArg1->m58);
    return apArg1;
}
}   // namespace f4m_141de46d0

// @f4 0x141de4720
namespace f4m_141de4720 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141de4720(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return;
}
}   // namespace f4m_141de4720

// @f4 0x141de4760
namespace f4m_141de4760 {
extern uint32_t DAT_145b02960;
void FUN_1414b01c0(void* arg);

struct TaskData_141de4760
{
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
    void* threadState;
};

struct Dispatcher_141de4760
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* data, uint32_t size);
};

struct ThreadContext_141de4760
{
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
    Dispatcher_141de4760* dispatcher;
};

TaskData_141de4760* FUN_141de4760(TaskData_141de4760* task, uint32_t flags)
{
    FUN_1414b01c0(&task->threadState);

    if ((flags & 1) != 0 && task != 0)
    {
        ThreadContext_141de4760* context = (ThreadContext_141de4760*)TlsGetValue(DAT_145b02960);
        Dispatcher_141de4760* dispatcher = context->dispatcher;
        dispatcher->unk10(task, 0x60);
    }

    return task;
}
}   // namespace f4m_141de4760

// @f4 0x141de47c0
namespace f4m_141de47c0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dcc548;

void FUN_141de47c0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dcc548;
    }
}
}   // namespace f4m_141de47c0

// @f4 0x141de47e0
namespace f4m_141de47e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de47e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de47e0

// @f4 0x141de47f0
namespace f4m_141de47f0 {
extern unsigned char DAT_142dcc548[];

void* FUN_141de47f0()
{
    return DAT_142dcc548;
}
}   // namespace f4m_141de47f0

// @f4 0x141de4800
namespace f4m_141de4800 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dcc548[];

Object* FUN_141de4800(Object* apArg1)
{
    apArg1->m0 = DAT_142dcc548;
    return apArg1;
}
}   // namespace f4m_141de4800

// @f4 0x141de4810
namespace f4m_141de4810 {
class hkbHandle {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbHandle::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de4810

// @f4 0x141de4820
namespace f4m_141de4820 {
extern unsigned char DAT_146567bf0[];

void* FUN_141de4820()
{
    return DAT_146567bf0;
}
}   // namespace f4m_141de4820

// @f4 0x141de4830
namespace f4m_141de4830 {
extern uint8_t DAT_142e56388[];

void FUN_141de4830(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
    argument1[3] = 0;
    *(uint32_t *)(argument1 + 4) = 0;
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e56388);
  }
  return;
}
}   // namespace f4m_141de4830

// @f4 0x141de4860
namespace f4m_141de4860 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de4860(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4860

// @f4 0x141de4870
namespace f4m_141de4870 {
extern unsigned char DAT_142e56388[];

void* FUN_141de4870()
{
    return DAT_142e56388;
}
}   // namespace f4m_141de4870

// @f4 0x141de4880
namespace f4m_141de4880 {
struct Obj_141de4880
{
    void* FUN_141de4880();
};

void* Obj_141de4880::FUN_141de4880()
{
    return this;
}
}   // namespace f4m_141de4880

// @f4 0x141de4890
namespace f4m_141de4890 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char DAT_142e56388[];

Object* FUN_141de4890(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142e56388;
    return apArg1;
}
}   // namespace f4m_141de4890

// @f4 0x141de48b0
namespace f4m_141de48b0 {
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

struct hkRefPtr_141de48b0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141de48b0();
};

hkRefPtr_141de48b0::~hkRefPtr_141de48b0() {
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
}   // namespace f4m_141de48b0

// @f4 0x141de4920
namespace f4m_141de4920 {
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

void FUN_141de4920(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de4920

// @f4 0x141de4970
namespace f4m_141de4970 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ee5850(void* self);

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

hkObj* target_141de4970(hkObj* self, uint32_t flags) {
    FUN_141ee5850(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de4970

// @f4 0x141de49e0
namespace f4m_141de49e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ee8640(void* apThis);

void FUN_141de49e0(void* apThis)
{
	if (apThis)
		FUN_141ee8640(apThis);
}
}   // namespace f4m_141de49e0

// @f4 0x141de4a00
namespace f4m_141de4a00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de4a00(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4a00

// @f4 0x141de4a10
namespace f4m_141de4a10 {
// src: REASONED - constructs an hkbJigglerModifier on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbJigglerModifier
{
public:
    hkbJigglerModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x12];   // 0x08
};

void *FUN_141de4a10()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbJigglerModifier tmp(flag);
    return tmp.m_first;
}
}   // namespace f4m_141de4a10

// @f4 0x141de4a50
namespace f4m_141de4a50 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e566e8;

void FUN_141de4a50(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e566e8;
    }
}
}   // namespace f4m_141de4a50

// @f4 0x141de4a70
namespace f4m_141de4a70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de4a70(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4a70

// @f4 0x141de4a80
namespace f4m_141de4a80 {
extern unsigned char DAT_142e566e8[];

void* FUN_141de4a80()
{
    return DAT_142e566e8;
}
}   // namespace f4m_141de4a80

// @f4 0x141de4a90
namespace f4m_141de4a90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e566e8[];

Object* FUN_141de4a90(Object* apArg1)
{
    apArg1->m0 = DAT_142e566e8;
    return apArg1;
}
}   // namespace f4m_141de4a90

// @f4 0x141de4aa0
namespace f4m_141de4aa0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];

void* FUN_141de4aa0(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m20, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    int value2 = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value2 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m10, (value2 & 0x3fffffff) * 0x10);
    }
    apArg1->m10 = 0;
    (&apArg1->m1c)[0] = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de4aa0

// @f4 0x141de4b50
namespace f4m_141de4b50 {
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

void FUN_141de4b50(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de4b50

// @f4 0x141de4ba0
namespace f4m_141de4ba0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141de4aa0(void* self);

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

hkObj* target_141de4ba0(hkObj* self, uint32_t flags) {
    FUN_141de4aa0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de4ba0

// @f4 0x141de4c20
namespace f4m_141de4c20 {
// Empty stub: returns immediately without touching any state.
void FUN_141de4c20() {
}
}   // namespace f4m_141de4c20

// @f4 0x141de4c30
namespace f4m_141de4c30 {
// Empty stub: returns immediately without touching any state.
void FUN_141de4c30() {
}
}   // namespace f4m_141de4c30

// @f4 0x141de4c40
namespace f4m_141de4c40 {
void FUN_141ee9520(void* object);

void FUN_141de4c40(void* object)
{
    if (object != 0)
        FUN_141ee9520(object);
}
}   // namespace f4m_141de4c40

// @f4 0x141de4c60
namespace f4m_141de4c60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de4c60(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4c60

// @f4 0x141de4c70
namespace f4m_141de4c70 {
// src: PC_PDB_2019 0x141de4c70

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbKeyframeBonesModifier
{
public:
    hkbKeyframeBonesModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x70];
};

void* getVtablehkbKeyframeBonesModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbKeyframeBonesModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141de4c70

// @f4 0x141de4cd0
namespace f4m_141de4cd0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ee9ed0(void* apThis);

void FUN_141de4cd0(void* apThis)
{
	if (apThis)
		FUN_141ee9ed0(apThis);
}
}   // namespace f4m_141de4cd0

// @f4 0x141de4cf0
namespace f4m_141de4cf0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de4cf0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4cf0

// @f4 0x141de4d00
namespace f4m_141de4d00 {
// src: REASONED - constructs an hkbLayer on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbLayer
{
public:
    hkbLayer(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0xa];    // 0x08
};

void *FUN_141de4d00()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbLayer tmp(flag);
    return tmp.m_first;
}
}   // namespace f4m_141de4d00

// @f4 0x141de4d50
namespace f4m_141de4d50 {
// Empty stub: returns immediately without touching any state.
void FUN_141de4d50() {
}
}   // namespace f4m_141de4d50

// @f4 0x141de4d60
namespace f4m_141de4d60 {
// Empty stub: returns immediately without touching any state.
void FUN_141de4d60() {
}
}   // namespace f4m_141de4d60

// @f4 0x141de4d70
namespace f4m_141de4d70 {
void FUN_141eebe80(void* object);

void FUN_141de4d70(void* object)
{
    if (object != 0)
        FUN_141eebe80(object);
}
}   // namespace f4m_141de4d70

// @f4 0x141de4d90
namespace f4m_141de4d90 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de4d90(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4d90

// @f4 0x141de4da0
namespace f4m_141de4da0 {
void FUN_141eebe80(void* pObject, int flag);

void* FUN_141de4da0()
{
    char object[0xc0];
    FUN_141eebe80(object, 0);
    return *(void**)object;
}
}   // namespace f4m_141de4da0

// @f4 0x141de4e10
namespace f4m_141de4e10 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e57660;

void FUN_141de4e10(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e57660;
    }
}
}   // namespace f4m_141de4e10

// @f4 0x141de4e30
namespace f4m_141de4e30 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de4e30(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4e30

// @f4 0x141de4e40
namespace f4m_141de4e40 {
extern unsigned char DAT_142e57660[];

void* FUN_141de4e40()
{
    return DAT_142e57660;
}
}   // namespace f4m_141de4e40

// @f4 0x141de4e50
namespace f4m_141de4e50 {
// Empty stub: returns immediately without touching any state.
void FUN_141de4e50() {
}
}   // namespace f4m_141de4e50

// @f4 0x141de4e60
namespace f4m_141de4e60 {
struct Obj_141de4e60
{
    void* FUN_141de4e60();
};

void* Obj_141de4e60::FUN_141de4e60()
{
    return this;
}
}   // namespace f4m_141de4e60

// @f4 0x141de4e70
namespace f4m_141de4e70 {
struct Obj_141de4e70
{
    void* FUN_141de4e70();
};

void* Obj_141de4e70::FUN_141de4e70()
{
    return this;
}
}   // namespace f4m_141de4e70

// @f4 0x141de4e80
namespace f4m_141de4e80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e57660[];

Object* FUN_141de4e80(Object* apArg1)
{
    apArg1->m0 = DAT_142e57660;
    return apArg1;
}
}   // namespace f4m_141de4e80

// @f4 0x141de4e90
namespace f4m_141de4e90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de4e90)

struct hkMemoryAllocator_141de4e90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de4e90 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141de4e90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de4e90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de4e90<Elem_141de4e90>;
}   // namespace f4m_141de4e90

// @f4 0x141de4f70
namespace f4m_141de4f70 {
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

void FUN_141de4f70(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de4f70
