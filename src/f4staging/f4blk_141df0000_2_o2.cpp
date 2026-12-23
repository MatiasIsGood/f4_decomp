// src/f4staging/f4blk_141df0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141df2020
namespace f4m_141df2020 {
// Empty stub: returns immediately without touching any state.
void FUN_141df2020() {
}
}   // namespace f4m_141df2020

// @f4 0x141df2030
namespace f4m_141df2030 {
// Empty stub: returns immediately without touching any state.
void FUN_141df2030() {
}
}   // namespace f4m_141df2030

// @f4 0x141df2040
namespace f4m_141df2040 {
extern uint8_t DAT_142dd5758[];
extern void FUN_1419c8290(void);

void FUN_141df2040(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd5758);
  }
  return;
}
}   // namespace f4m_141df2040

// @f4 0x141df2070
namespace f4m_141df2070 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df2070(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2070

// @f4 0x141df2080
namespace f4m_141df2080 {
// src: PC_PDB_2019 0x141df2080

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkpFixedConstraintData : public hkpConstraintData
{
public:
    hkpFixedConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xd0];
};

// src: PC_PDB_2019 0x141df2080
const void* FUN_141df2080()
{
    hkpFixedConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141df2080

// @f4 0x141df20d0
namespace f4m_141df20d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd5758[];
void FUN_1419c8290(void*);

void* FUN_141df20d0(Object* apArg1)
{
    FUN_1419c8290(apArg1);
    apArg1->m0 = DAT_142dd5758;
    return apArg1;
}
}   // namespace f4m_141df20d0

// @f4 0x141df2130
namespace f4m_141df2130 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f726d0(void* apThis);

void FUN_141df2130(void* apThis)
{
	if (apThis)
		FUN_141f726d0(apThis);
}
}   // namespace f4m_141df2130

// @f4 0x141df2150
namespace f4m_141df2150 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df2150(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2150

// @f4 0x141df2160
namespace f4m_141df2160 {
// src: REASONED 0x141df2160
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class BSRandomAlarmModifier
{
public:
	BSRandomAlarmModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtableBSRandomAlarmModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	BSRandomAlarmModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141df2160

// @f4 0x141df21b0
namespace f4m_141df21b0 {
// Empty stub: returns immediately without touching any state.
void FUN_141df21b0() {
}
}   // namespace f4m_141df21b0

// @f4 0x141df21c0
namespace f4m_141df21c0 {
// Empty stub: returns immediately without touching any state.
void FUN_141df21c0() {
}
}   // namespace f4m_141df21c0

// @f4 0x141df2200
namespace f4m_141df2200 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df2200(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2200

// @f4 0x141df2210
namespace f4m_141df2210 {
// src: PC_PDB_2019 0x141df2210

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkpHingeLimitsData : public hkpConstraintData
{
public:
    hkpHingeLimitsData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xa8];
};

// src: PC_PDB_2019 0x141df2210
const void* FUN_141df2210()
{
    hkpHingeLimitsData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141df2210

// @f4 0x141df2250
namespace f4m_141df2250 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd5d88[];
void FUN_1419c8290(void*);

void* FUN_141df2250(Object* apArg1)
{
    FUN_1419c8290(apArg1);
    apArg1->m0 = DAT_142dd5d88;
    return apArg1;
}
}   // namespace f4m_141df2250

// @f4 0x141df22b0
namespace f4m_141df22b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f72c50(void* apThis);

void FUN_141df22b0(void* apThis)
{
	if (apThis)
		FUN_141f72c50(apThis);
}
}   // namespace f4m_141df22b0

// @f4 0x141df22d0
namespace f4m_141df22d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df22d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df22d0

// @f4 0x141df22e0
namespace f4m_141df22e0 {
// src: PC_PDB_2019 0x141df22e0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class BSRetargetBodyBlend
{
public:
    BSRetargetBodyBlend(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xb0];
};

void* getVtableBSRetargetBodyBlend()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSRetargetBodyBlend shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141df22e0

// @f4 0x141df2330
namespace f4m_141df2330 {
void FUN_14192a6c0(void* object);

void FUN_141df2330(void* object)
{
    if (object != 0)
        FUN_14192a6c0(object);
}
}   // namespace f4m_141df2330

// @f4 0x141df2350
namespace f4m_141df2350 {
// Empty stub: returns immediately without touching any state.
void FUN_141df2350() {
}
}   // namespace f4m_141df2350

// @f4 0x141df2360
namespace f4m_141df2360 {
extern uint8_t DAT_142dd5548[];
extern void FUN_14192a6c0(uint64_t, uint64_t);
extern void FUN_1419c8290(void);

void FUN_141df2360(uint64_t *argument1,uint32_t argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd5548);
    FUN_14192a6c0((uint64_t)(argument1 + 4), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_141df2360

// @f4 0x141df23a0
namespace f4m_141df23a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df23a0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df23a0

// @f4 0x141df23b0
namespace f4m_141df23b0 {
extern unsigned char DAT_142dd5548[];
void FUN_14192a6c0(void*, int);
void FUN_1419c8290(void*, int);

void* FUN_141df23b0(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    void* tmp;
    unsigned char tmp2[280];
    FUN_1419c8290(&tmp, 0);
    tmp = DAT_142dd5548;
    FUN_14192a6c0(&tmp2[0x10], 0);
    return tmp;
}
}   // namespace f4m_141df23b0

// @f4 0x141df23f0
namespace f4m_141df23f0 {
// addr: 0x141de8820
// src: reasoned from disassembly of prismatic constraint data construction

struct Flag141de8820 { int v; };

extern "C" {
void FUN_1419c8290(void* self, Flag141de8820 flag);
void FUN_14192a6c0(void* self, Flag141de8820 flag);
extern char DAT_142dd5548[];
}

struct Obj141de8820 {
    char base[0x20];
    char atoms[1];
};

Obj141de8820* FUN_141df23f0(Obj141de8820* self, Flag141de8820 flag)
{
    FUN_1419c8290(self, flag);
    *(void**)self = DAT_142dd5548;
    FUN_14192a6c0(self->atoms, flag);
    return self;
}
}   // namespace f4m_141df23f0

// @f4 0x141df2470
namespace f4m_141df2470 {
void FUN_141f730b0(void* object);

void FUN_141df2470(void* object)
{
    if (object != 0)
        FUN_141f730b0(object);
}
}   // namespace f4m_141df2470

// @f4 0x141df2490
namespace f4m_141df2490 {
// Empty stub: returns immediately without touching any state.
void FUN_141df2490() {
}
}   // namespace f4m_141df2490

// @f4 0x141df24a0
namespace f4m_141df24a0 {
extern uint8_t DAT_142e7d028[];
extern void FUN_1419c8290(void);
extern void FUN_141f730b0(uint64_t, uint64_t);

void FUN_141df24a0(uint64_t *argument1,uint32_t argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e7d028);
    FUN_141f730b0((uint64_t)(argument1 + 4), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_141df24a0

// @f4 0x141df24e0
namespace f4m_141df24e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df24e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df24e0

// @f4 0x141df2530
namespace f4m_141df2530 {
// addr: 0x141de8820
// src: reasoned from disassembly of prismatic constraint data construction

struct Flag141de8820 { int v; };

extern "C" {
void FUN_1419c8290(void* self, Flag141de8820 flag);
void FUN_141f730b0(void* self, Flag141de8820 flag);
extern char DAT_142e7d028[];
}

struct Obj141de8820 {
    char base[0x20];
    char atoms[1];
};

Obj141de8820* FUN_141df2530(Obj141de8820* self, Flag141de8820 flag)
{
    FUN_1419c8290(self, flag);
    *(void**)self = DAT_142e7d028;
    FUN_141f730b0(self->atoms, flag);
    return self;
}
}   // namespace f4m_141df2530

// @f4 0x141df2590
namespace f4m_141df2590 {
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

void FUN_141df2590(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df2590

// @f4 0x141df25e0
namespace f4m_141df25e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f73260(void* self);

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

hkObj* target_141df25e0(hkObj* self, uint32_t flags) {
    FUN_141f73260(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df25e0

// @f4 0x141df2660
namespace f4m_141df2660 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f742f0(void* apThis);

void FUN_141df2660(void* apThis)
{
	if (apThis)
		FUN_141f742f0(apThis);
}
}   // namespace f4m_141df2660

// @f4 0x141df2680
namespace f4m_141df2680 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df2680(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2680

// @f4 0x141df2690
namespace f4m_141df2690 {
// src: PC_PDB_2019 0x141df2690

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class BSReverseSpineTwistModifier
{
public:
    BSReverseSpineTwistModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x100];
};

void* getVtableBSReverseSpineTwistModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSReverseSpineTwistModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141df2690

// @f4 0x141df26c0
namespace f4m_141df26c0 {
class BSSpringState;

// The state's finish-loading entry (no name in the shared symbol map).
void FUN_141f73a40(BSSpringState* p, bool finishing);

// src: REASONED (the recorded name for this entry is the BSSpringState one; the
// constructor it forwards to has no name in the shared symbol map)
void finishLoadedObjectBSSpringState(BSSpringState* p, bool finishing)
{
    if (p)
        FUN_141f73a40(p, finishing);
}
}   // namespace f4m_141df26c0

// @f4 0x141df26e0
namespace f4m_141df26e0 {
// Empty stub: returns immediately without touching any state.
void FUN_141df26e0() {
}
}   // namespace f4m_141df26e0

// @f4 0x141df26f0
namespace f4m_141df26f0 {
// src: PC_PDB_2019 0x141df26f0
class BSSpringState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * BSSpringState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141df26f0

// @f4 0x141df2700
namespace f4m_141df2700 {
void* FUN_141df2700(__int64, void* p)
{
    return p;
}
}   // namespace f4m_141df2700

// @f4 0x141df2710
namespace f4m_141df2710 {
extern unsigned char DAT_14656f440[];

void* FUN_141df2710()
{
    return DAT_14656f440;
}
}   // namespace f4m_141df2710

// @f4 0x141df2720
namespace f4m_141df2720 {
extern uint8_t DAT_142e7e458;

void FUN_141df2720(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e7e458;
    }
}
}   // namespace f4m_141df2720

// @f4 0x141df2740
namespace f4m_141df2740 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141df2740(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2740

// @f4 0x141df2750
namespace f4m_141df2750 {
extern unsigned char DAT_142e7e458[];

void* FUN_141df2750()
{
    return DAT_142e7e458;
}
}   // namespace f4m_141df2750

// @f4 0x141df2760
namespace f4m_141df2760 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e7e458[];

Object* FUN_141df2760(Object* apArg1)
{
    apArg1->m0 = DAT_142e7e458;
    return apArg1;
}
}   // namespace f4m_141df2760

// @f4 0x141df2770
namespace f4m_141df2770 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e7e3d8[];

Object* FUN_141df2770(Object* apArg1)
{
    apArg1->m0 = DAT_142e7e3d8;
    return apArg1;
}
}   // namespace f4m_141df2770

// @f4 0x141df2780
namespace f4m_141df2780 {
// src: reasoned 0x141df2780
class hkMemoryAllocator {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void* p, int size);
};
extern char DAT_14382a4d0[];
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) {}
    hkBaseObject() {}
};
struct hkArrayRaw { void* data; int size; int capAndFlags; };
struct hkbBlenderGeneratorInternalState_x {
    void* vt; int ref; int pad; char pad2[0x20];
    hkArrayRaw children;
    hkArrayRaw weights;
};
static void hkArrayClear(hkArrayRaw& a, int elemSize)
{
    a.size = 0;
    if (a.capAndFlags >= 0)
        ((hkMemoryAllocator*)DAT_14382a4d0)->bufFree(a.data, (a.capAndFlags & 0x3fffffff) * elemSize);
    a.data = 0;
    a.capAndFlags = 0x80000000;
}
void FUN_141df2780(hkbBlenderGeneratorInternalState_x* self)
{
    hkArrayClear(self->weights, 4);
    hkArrayClear(self->children, 16);
    new ((void*)self) hkBaseObject();
}
}   // namespace f4m_141df2780

// @f4 0x141df2840
namespace f4m_141df2840 {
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

void FUN_141df2840(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df2840

// @f4 0x141df2890
namespace f4m_141df2890 {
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

void FUN_141df2890(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df2890

// @f4 0x141df28e0
namespace f4m_141df28e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141df2780(void* self);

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

hkObj* target_141df28e0(hkObj* self, uint32_t flags) {
    FUN_141df2780(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df28e0

// @f4 0x141df2940
namespace f4m_141df2940 {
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

hkObj* target_141df2940(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df2940

// @f4 0x141df29b0
namespace f4m_141df29b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f75480(void* apThis);

void FUN_141df29b0(void* apThis)
{
	if (apThis)
		FUN_141f75480(apThis);
}
}   // namespace f4m_141df29b0

// @f4 0x141df29d0
namespace f4m_141df29d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df29d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df29d0

// @f4 0x141df29e0
namespace f4m_141df29e0 {
// src: PC_PDB_2019 0x141df29e0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class BSRootTwistModifier
{
public:
    BSRootTwistModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x90];
};

void* getVtableBSRootTwistModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSRootTwistModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141df29e0

// @f4 0x141df2a20
namespace f4m_141df2a20 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f75b90(void* apThis);

void FUN_141df2a20(void* apThis)
{
	if (apThis)
		FUN_141f75b90(apThis);
}
}   // namespace f4m_141df2a20

// @f4 0x141df2a40
namespace f4m_141df2a40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df2a40(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2a40

// @f4 0x141df2a50
namespace f4m_141df2a50 {
// src: REASONED 0x141df2a50
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class BSSpeedSamplerModifier
{
public:
	BSSpeedSamplerModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtableBSSpeedSamplerModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	BSSpeedSamplerModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141df2a50

// @f4 0x141df2aa0
namespace f4m_141df2aa0 {
// Empty stub: returns immediately without touching any state.
void FUN_141df2aa0() {
}
}   // namespace f4m_141df2aa0

// @f4 0x141df2ab0
namespace f4m_141df2ab0 {
// Empty stub: returns immediately without touching any state.
void FUN_141df2ab0() {
}
}   // namespace f4m_141df2ab0

// @f4 0x141df2ac0
namespace f4m_141df2ac0 {
extern uint8_t DAT_142dd6bf8[];
extern void FUN_1419c8290(void);

void FUN_141df2ac0(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd6bf8);
  }
  return;
}
}   // namespace f4m_141df2ac0

// @f4 0x141df2af0
namespace f4m_141df2af0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df2af0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2af0

// @f4 0x141df2b00
namespace f4m_141df2b00 {
// src: PC_PDB_2019 0x141df2b00

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A cog-wheel constraint's data block, 0xb8 bytes.
class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    hkpPointToPlaneConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xb0];
};

// src: PC_PDB_2019 0x141df2b00
const void* FUN_141df2b00()
{
    hkpPointToPlaneConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141df2b00

// @f4 0x141df2b40
namespace f4m_141df2b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd6bf8[];
void FUN_1419c8290(void*);

void* FUN_141df2b40(Object* apArg1)
{
    FUN_1419c8290(apArg1);
    apArg1->m0 = DAT_142dd6bf8;
    return apArg1;
}
}   // namespace f4m_141df2b40

// @f4 0x141df2ba0
namespace f4m_141df2ba0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f75ec0(void* apThis);

void FUN_141df2ba0(void* apThis)
{
	if (apThis)
		FUN_141f75ec0(apThis);
}
}   // namespace f4m_141df2ba0

// @f4 0x141df2bc0
namespace f4m_141df2bc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df2bc0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2bc0

// @f4 0x141df2bd0
namespace f4m_141df2bd0 {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class BSTimerModifier {
public:
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    BSTimerModifier(hkFinishLoadedObjectFlag flag) throw();
    char pad[0x80];
};

// src: PC_PDB_2019 0x141df2bd0
const void* getVtableBSTimerModifier() {
    union {
        void* ptr;
        char buf[sizeof(BSTimerModifier)];
    } u;
    new (u.buf) BSTimerModifier(hkFinishLoadedObjectFlag());
    return u.ptr;
}
}   // namespace f4m_141df2bd0

// @f4 0x141df2c10
namespace f4m_141df2c10 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f76360(void* apThis);

void FUN_141df2c10(void* apThis)
{
	if (apThis)
		FUN_141f76360(apThis);
}
}   // namespace f4m_141df2c10

// @f4 0x141df2c30
namespace f4m_141df2c30 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df2c30(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2c30

// @f4 0x141df2c40
namespace f4m_141df2c40 {
// src: PC_PDB_2019 0x141df2c40

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class BSTweenerModifier
{
public:
    BSTweenerModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xd0];
};

void* getVtableBSTweenerModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSTweenerModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141df2c40

// @f4 0x141df2c90
namespace f4m_141df2c90 {
// Empty stub: returns immediately without touching any state.
void FUN_141df2c90() {
}
}   // namespace f4m_141df2c90

// @f4 0x141df2ca0
namespace f4m_141df2ca0 {
// Empty stub: returns immediately without touching any state.
void FUN_141df2ca0() {
}
}   // namespace f4m_141df2ca0

// @f4 0x141df2cb0
namespace f4m_141df2cb0 {
extern uint8_t DAT_142dd6e08[];
extern void FUN_1419c8290(void);

void FUN_141df2cb0(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd6e08);
  }
  return;
}
}   // namespace f4m_141df2cb0

// @f4 0x141df2ce0
namespace f4m_141df2ce0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df2ce0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2ce0

// @f4 0x141df2cf0
namespace f4m_141df2cf0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_value;  // 0x00
};

class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    hkpPulleyConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    uint8_t m_pad[0x88];  // 0x08
};

void* FUN_141df2cf0()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpPulleyConstraintData temp(flag);
    return *(void**)&temp;
}
}   // namespace f4m_141df2cf0

// @f4 0x141df2d40
namespace f4m_141df2d40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd6e08[];
void FUN_1419c8290(void*);

void* FUN_141df2d40(Object* apArg1)
{
    FUN_1419c8290(apArg1);
    apArg1->m0 = DAT_142dd6e08;
    return apArg1;
}
}   // namespace f4m_141df2d40

// @f4 0x141df2db0
namespace f4m_141df2db0 {
// Empty stub: returns immediately without touching any state.
void FUN_141df2db0() {
}
}   // namespace f4m_141df2db0

// @f4 0x141df2dc0
namespace f4m_141df2dc0 {
// Empty stub: returns immediately without touching any state.
void FUN_141df2dc0() {
}
}   // namespace f4m_141df2dc0

// @f4 0x141df2dd0
namespace f4m_141df2dd0 {
extern uint8_t DAT_142e7f7d8[];
extern void FUN_1419c8290(void);

void FUN_141df2dd0(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e7f7d8);
  }
  return;
}
}   // namespace f4m_141df2dd0

// @f4 0x141df2e00
namespace f4m_141df2e00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df2e00(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2e00

// @f4 0x141df2e10
namespace f4m_141df2e10 {
// src: PC_PDB_2019 0x141df2e10

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A cog-wheel constraint's data block, 0xb8 bytes.
class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
    hkpRackAndPinionConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xb0];
};

// src: PC_PDB_2019 0x141df2e10
const void* FUN_141df2e10()
{
    hkpRackAndPinionConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141df2e10

// @f4 0x141df2e60
namespace f4m_141df2e60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e7f7d8[];
void FUN_1419c8290(void*);

void* FUN_141df2e60(Object* apArg1)
{
    FUN_1419c8290(apArg1);
    apArg1->m0 = DAT_142e7f7d8;
    return apArg1;
}
}   // namespace f4m_141df2e60

// @f4 0x141df2ec0
namespace f4m_141df2ec0 {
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

void FUN_141df2ec0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df2ec0

// @f4 0x141df2f10
namespace f4m_141df2f10 {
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

hkObj* target_141df2f10(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df2f10

// @f4 0x141df2f90
namespace f4m_141df2f90 {
// Empty stub: returns immediately without touching any state.
void FUN_141df2f90() {
}
}   // namespace f4m_141df2f90

// @f4 0x141df2fa0
namespace f4m_141df2fa0 {
// Empty stub: returns immediately without touching any state.
void FUN_141df2fa0() {
}
}   // namespace f4m_141df2fa0

// @f4 0x141df2fb0
namespace f4m_141df2fb0 {
extern uint8_t DAT_142dd5b78[];
extern void FUN_14192c880(uint64_t, uint8_t);
extern void FUN_1419c8290(void);

void FUN_141df2fb0(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd5b78);
    if ((argument2 != 0) && (*(char *)((int64_t)argument1 + 0xb6) != '\0')) {
      FUN_14192c880((uint64_t)(argument1), (uint8_t)(1));
    }
  }
  return;
}
}   // namespace f4m_141df2fb0
