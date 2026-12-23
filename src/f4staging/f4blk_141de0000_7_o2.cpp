// src/f4staging/f4blk_141de0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de7070
namespace f4m_141de7070 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e005c0;

void FUN_141de7070(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e005c0;
    }
}
}   // namespace f4m_141de7070

// @f4 0x141de7090
namespace f4m_141de7090 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de7090(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de7090

// @f4 0x141de70a0
namespace f4m_141de70a0 {
extern unsigned char DAT_142e005c0[];

void* FUN_141de70a0()
{
    return DAT_142e005c0;
}
}   // namespace f4m_141de70a0

// @f4 0x141de70b0
namespace f4m_141de70b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e005c0[];

Object* FUN_141de70b0(Object* apArg1)
{
    apArg1->m0 = DAT_142e005c0;
    return apArg1;
}
}   // namespace f4m_141de70b0

// @f4 0x141de70c0
namespace f4m_141de70c0 {
class hkbSequenceInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbSequenceInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de70c0

// @f4 0x141de70d0
namespace f4m_141de70d0 {
extern unsigned char DAT_146569120[];

void* FUN_141de70d0()
{
    return DAT_146569120;
}
}   // namespace f4m_141de70d0

// @f4 0x141de70e0
namespace f4m_141de70e0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de70e0() {
}
}   // namespace f4m_141de70e0

// @f4 0x141de70f0
namespace f4m_141de70f0 {
extern unsigned char DAT_146569170[];

void* FUN_141de70f0()
{
    return DAT_146569170;
}
}   // namespace f4m_141de70f0

// @f4 0x141de7120
namespace f4m_141de7120 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de7120(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de7120

// @f4 0x141de7130
namespace f4m_141de7130 {
// src: PC_PDB_2019 0x141de7130
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbSetWorldFromModelModifier
{
public:
	hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x88];
};

void* getVtablehkbSetWorldFromModelModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbSetWorldFromModelModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de7130

// @f4 0x141de7170
namespace f4m_141de7170 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7170() {
}
}   // namespace f4m_141de7170

// @f4 0x141de7180
namespace f4m_141de7180 {
extern unsigned char DAT_146569240[];

void* FUN_141de7180()
{
    return DAT_146569240;
}
}   // namespace f4m_141de7180

// @f4 0x141de7190
namespace f4m_141de7190 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7190() {
}
}   // namespace f4m_141de7190

// @f4 0x141de71a0
namespace f4m_141de71a0 {
extern unsigned char DAT_146569640[];

void* FUN_141de71a0()
{
    return DAT_146569640;
}
}   // namespace f4m_141de71a0

// @f4 0x141de71b0
namespace f4m_141de71b0 {
extern unsigned char DAT_146569290[];

void* FUN_141de71b0()
{
    return DAT_146569290;
}
}   // namespace f4m_141de71b0

// @f4 0x141de71c0
namespace f4m_141de71c0 {
extern unsigned char DAT_1465692e0[];

void* FUN_141de71c0()
{
    return DAT_1465692e0;
}
}   // namespace f4m_141de71c0

// @f4 0x141de71d0
namespace f4m_141de71d0 {
extern unsigned char DAT_146569330[];

void* FUN_141de71d0()
{
    return DAT_146569330;
}
}   // namespace f4m_141de71d0

// @f4 0x141de71e0
namespace f4m_141de71e0 {
extern unsigned char DAT_146569380[];

void* FUN_141de71e0()
{
    return DAT_146569380;
}
}   // namespace f4m_141de71e0

// @f4 0x141de71f0
namespace f4m_141de71f0 {
extern unsigned char DAT_1465693d0[];

void* FUN_141de71f0()
{
    return DAT_1465693d0;
}
}   // namespace f4m_141de71f0

// @f4 0x141de7200
namespace f4m_141de7200 {
extern unsigned char DAT_146569420[];

void* FUN_141de7200()
{
    return DAT_146569420;
}
}   // namespace f4m_141de7200

// @f4 0x141de7210
namespace f4m_141de7210 {
extern unsigned char DAT_1465694a0[];

void* FUN_141de7210()
{
    return DAT_1465694a0;
}
}   // namespace f4m_141de7210

// @f4 0x141de7220
namespace f4m_141de7220 {
extern unsigned char DAT_146569520[];

void* FUN_141de7220()
{
    return DAT_146569520;
}
}   // namespace f4m_141de7220

// @f4 0x141de7230
namespace f4m_141de7230 {
extern unsigned char DAT_1465695a0[];

void* FUN_141de7230()
{
    return DAT_1465695a0;
}
}   // namespace f4m_141de7230

// @f4 0x141de7240
namespace f4m_141de7240 {
extern unsigned char DAT_1465695f0[];

void* FUN_141de7240()
{
    return DAT_1465695f0;
}
}   // namespace f4m_141de7240

// @f4 0x141de7250
namespace f4m_141de7250 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7250() {
}
}   // namespace f4m_141de7250

// @f4 0x141de7260
namespace f4m_141de7260 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7260() {
}
}   // namespace f4m_141de7260

// @f4 0x141de7270
namespace f4m_141de7270 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7270() {
}
}   // namespace f4m_141de7270

// @f4 0x141de7280
namespace f4m_141de7280 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7280() {
}
}   // namespace f4m_141de7280

// @f4 0x141de7290
namespace f4m_141de7290 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7290() {
}
}   // namespace f4m_141de7290

// @f4 0x141de72a0
namespace f4m_141de72a0 {
void FUN_14189a230();

void FUN_141de72a0(void)
{
    FUN_14189a230();
    return;
}
}   // namespace f4m_141de72a0

// @f4 0x141de72b0
namespace f4m_141de72b0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de72b0() {
}
}   // namespace f4m_141de72b0

// @f4 0x141de72c0
namespace f4m_141de72c0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de72c0() {
}
}   // namespace f4m_141de72c0

// @f4 0x141de72f0
namespace f4m_141de72f0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de72f0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de72f0

// @f4 0x141de7300
namespace f4m_141de7300 {
class hkFinishLoadedObjectFlag { public: int m_finishing; };

namespace hkbStateMachine {
struct TransitionInfoArray
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    TransitionInfoArray(hkFinishLoadedObjectFlag);
};
}

void* FUN_141de7300()
{
    hkFinishLoadedObjectFlag flag = {0};
    hkbStateMachine::TransitionInfoArray obj(flag);
    return obj.vtable;
}
}   // namespace f4m_141de7300

// @f4 0x141de7320
namespace f4m_141de7320 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dcd8a0;

void FUN_141de7320(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dcd8a0;
    }
}
}   // namespace f4m_141de7320

// @f4 0x141de7340
namespace f4m_141de7340 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de7340(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de7340

// @f4 0x141de7350
namespace f4m_141de7350 {
extern unsigned char DAT_142dcd8a0[];

void* FUN_141de7350()
{
    return DAT_142dcd8a0;
}
}   // namespace f4m_141de7350

// @f4 0x141de73a0
namespace f4m_141de73a0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de73a0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de73a0

// @f4 0x141de73b0
namespace f4m_141de73b0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbStateMachine
{
public:
    class StateInfo
    {
    public:
        virtual void v0();
        char unk08[0x10];
        void* m_data;
        int m_size;
        int m_capacityAndFlags;
        char unk28[0x38];
        hkStringPtr m_name;
        char unk68[0x10];
        StateInfo(hkFinishLoadedObjectFlag flag) : m_data(0), m_size(0), m_capacityAndFlags(0x80000000), m_name(flag) {}
    };
};

// src: PC_PDB_2019 0x141de73b0
void* getVtablehkbStateMachineStateInfo()
{
    hkbStateMachine::StateInfo u((hkFinishLoadedObjectFlag()));
    return *(void**)&u;
}
}   // namespace f4m_141de73b0

// @f4 0x141de7400
namespace f4m_141de7400 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7400() {
}
}   // namespace f4m_141de7400

// @f4 0x141de7410
namespace f4m_141de7410 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7410() {
}
}   // namespace f4m_141de7410

// @f4 0x141de7420
namespace f4m_141de7420 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7420() {
}
}   // namespace f4m_141de7420

// @f4 0x141de7430
namespace f4m_141de7430 {
void FUN_1418a0a30(void* object);

void FUN_141de7430(void* object)
{
    if (object != 0)
        FUN_1418a0a30(object);
}
}   // namespace f4m_141de7430

// @f4 0x141de7450
namespace f4m_141de7450 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de7450(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de7450

// @f4 0x141de7460
namespace f4m_141de7460 {
void FUN_1418a0a30(void* pObject, int flag);

void* FUN_141de7460()
{
    char object[0x150];
    FUN_1418a0a30(object, 0);
    return *(void**)object;
}
}   // namespace f4m_141de7460

// @f4 0x141de7520
namespace f4m_141de7520 {
extern uint8_t DAT_142dcd8c8[];
extern void FUN_1414b01b0(uint64_t);

uint64_t * FUN_141de7520(uint64_t *argument1)
{
  *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
  argument1[3] = 0;
  *(uint32_t *)(argument1 + 4) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dcd8c8);
  FUN_1414b01b0((uint64_t)(argument1 + 0xc));
  return argument1;
}
}   // namespace f4m_141de7520

// @f4 0x141de7600
namespace f4m_141de7600 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de3b58;

void FUN_141de7600(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de3b58;
    }
}
}   // namespace f4m_141de7600

// @f4 0x141de7620
namespace f4m_141de7620 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de7620(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de7620

// @f4 0x141de7630
namespace f4m_141de7630 {
extern unsigned char DAT_142de3b58[];

void* FUN_141de7630()
{
    return DAT_142de3b58;
}
}   // namespace f4m_141de7630

// @f4 0x141de7640
namespace f4m_141de7640 {
struct Obj_141de7640
{
    void* FUN_141de7640();
};

void* Obj_141de7640::FUN_141de7640()
{
    return this;
}
}   // namespace f4m_141de7640

// @f4 0x141de7650
namespace f4m_141de7650 {
struct Obj_141de7650
{
    void* FUN_141de7650();
};

void* Obj_141de7650::FUN_141de7650()
{
    return this;
}
}   // namespace f4m_141de7650

// @f4 0x141de7660
namespace f4m_141de7660 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de3b58[];

Object* FUN_141de7660(Object* apArg1)
{
    apArg1->m0 = DAT_142de3b58;
    return apArg1;
}
}   // namespace f4m_141de7660

// @f4 0x141de7670
namespace f4m_141de7670 {
// src: PC_PDB_2019 0x141de7670
class hkbStateMachineInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbStateMachineInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de7670

// @f4 0x141de7680
namespace f4m_141de7680 {
extern unsigned char DAT_146569740[];

void* FUN_141de7680()
{
    return DAT_146569740;
}
}   // namespace f4m_141de7680

// @f4 0x141de7690
namespace f4m_141de7690 {
extern unsigned char DAT_146569790[];

void* FUN_141de7690()
{
    return DAT_146569790;
}
}   // namespace f4m_141de7690

// @f4 0x141de76a0
namespace f4m_141de76a0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de76a0() {
}
}   // namespace f4m_141de76a0

// @f4 0x141de76b0
namespace f4m_141de76b0 {
extern unsigned char DAT_1465697e0[];

void* FUN_141de76b0()
{
    return DAT_1465697e0;
}
}   // namespace f4m_141de76b0

// @f4 0x141de76c0
namespace f4m_141de76c0 {
// src: PC_PDB_2019 0x141de76c0
class hkFinishLoadedObjectFlag { public: int unk00; };

struct hkStringPtr {
    hkStringPtr(hkFinishLoadedObjectFlag finishing) {
        uint64_t a = 1, b = 2, c = 3, d = 4;
        a = a + finishing.unk00; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        data = a + b + c + d;
    }
    uint64_t data;
};

extern char DAT_142e5e380;

struct hkbStringCondition {
    void* vftable;
    uint64_t unk08;
    hkStringPtr m_string;
};

void finishLoadedObjecthkbStringCondition(hkbStringCondition* p, hkFinishLoadedObjectFlag finishing) {
    if (!p) return;
    p->vftable = &DAT_142e5e380;
    p->m_string.hkStringPtr::hkStringPtr(finishing);
}
}   // namespace f4m_141de76c0

// @f4 0x141de76f0
namespace f4m_141de76f0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de76f0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de76f0

// @f4 0x141de7700
namespace f4m_141de7700 {
extern "C" uint8_t DAT_142e5e380;

struct Sub_141de7700 {
    uint64_t unk00;    
};

struct Object_141de7700 {
    void* vtbl;                  
    uint64_t unk08;              
    Sub_141de7700 subObject;     
};

void FUN_1414b01b0(void* object, int arg);

void* FUN_141de7700()
{
    Object_141de7700 object;
    object.vtbl = &DAT_142e5e380;
    FUN_1414b01b0(&object.subObject, 0);
    return object.vtbl;
}
}   // namespace f4m_141de7700

// @f4 0x141de7730
namespace f4m_141de7730 {
// src: PC_PDB_2019 0x141de7730

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    void *m_ptr;   // 0x00
};

class hkbCondition
{
public:
    virtual void clone() const;
};

class hkbStringCondition : public hkbCondition
{
public:
    hkbStringCondition(hkFinishLoadedObjectFlag flag);

private:
    __int64 m_unknown08;   // 0x08
    hkStringPtr m_string;  // 0x10
};

hkbStringCondition::hkbStringCondition(hkFinishLoadedObjectFlag flag)
    : m_string(flag)
{
}
}   // namespace f4m_141de7730

// @f4 0x141de7760
namespace f4m_141de7760 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1414b01c0(void*);

void* FUN_141de7760(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de7760

// @f4 0x141de77a0
namespace f4m_141de77a0 {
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

void FUN_141de77a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de77a0

// @f4 0x141de77f0
namespace f4m_141de77f0 {
extern "C" {
void FUN_1414b01c0(void* string);
extern const unsigned char DAT_142c4a7c0[1];
extern unsigned DAT_145b02960;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

// Memory allocator reached through the thread-local block table.
struct AllocatorBlock;

struct AllocatorVtable {
    void* reserved[2];
    void (__fastcall* deallocate)(AllocatorBlock* self, void* object, unsigned int size);
};

struct AllocatorBlock {
    AllocatorVtable* vtable;
};

// hkbStringCondition layout from the PDB.
struct hkbStringCondition {
    void* vftable;
    unsigned int memSizeAndRefCount;
    unsigned int pad;
    void* conditionString;
};

void* FUN_141de77f0(hkbStringCondition* object, unsigned int flags)
{
    FUN_1414b01c0(&object->conditionString);
    object->vftable = (void*)DAT_142c4a7c0;
    if ((flags & 1) != 0) {
        unsigned short memSize = (unsigned short)(object->memSizeAndRefCount >> 16);
        unsigned int size = 24;
        if (memSize != 0xFFFF)
            size = memSize;
        void** blocks = (void**)TlsGetValue(DAT_145b02960);
        AllocatorBlock* block = (AllocatorBlock*)blocks[11];
        block->vtable->deallocate(block, object, size);
    }
    return object;
}
}   // namespace f4m_141de77f0

// @f4 0x141de7870
namespace f4m_141de7870 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7870() {
}
}   // namespace f4m_141de7870

// @f4 0x141de7880
namespace f4m_141de7880 {
extern unsigned char DAT_1465698b0[];

void* FUN_141de7880()
{
    return DAT_1465698b0;
}
}   // namespace f4m_141de7880

// @f4 0x141de7890
namespace f4m_141de7890 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7890() {
}
}   // namespace f4m_141de7890

// @f4 0x141de78a0
namespace f4m_141de78a0 {
extern unsigned char DAT_146569900[];

void* FUN_141de78a0()
{
    return DAT_146569900;
}
}   // namespace f4m_141de78a0

// @f4 0x141de78b0
namespace f4m_141de78b0 {
void FUN_141ef6230(void* object);

void FUN_141de78b0(void* object)
{
    if (object != 0)
        FUN_141ef6230(object);
}
}   // namespace f4m_141de78b0

// @f4 0x141de78d0
namespace f4m_141de78d0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de78d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de78d0

// @f4 0x141de78e0
namespace f4m_141de78e0 {
// src: PC_PDB_2019 0x141de78e0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbTimerModifier
{
public:
	hkbTimerModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkbTimerModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbTimerModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de78e0

// @f4 0x141de7920
namespace f4m_141de7920 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e5e750;

void FUN_141de7920(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e5e750;
    }
}
}   // namespace f4m_141de7920

// @f4 0x141de7940
namespace f4m_141de7940 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de7940(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de7940

// @f4 0x141de7950
namespace f4m_141de7950 {
extern unsigned char DAT_142e5e750[];

void* FUN_141de7950()
{
    return DAT_142e5e750;
}
}   // namespace f4m_141de7950

// @f4 0x141de7960
namespace f4m_141de7960 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e5e750[];

Object* FUN_141de7960(Object* apArg1)
{
    apArg1->m0 = DAT_142e5e750;
    return apArg1;
}
}   // namespace f4m_141de7960

// @f4 0x141de7970
namespace f4m_141de7970 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de7970(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de7970

// @f4 0x141de7980
namespace f4m_141de7980 {
class hkbTimerModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbTimerModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de7980

// @f4 0x141de7990
namespace f4m_141de7990 {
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

void FUN_141de7990(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de7990

// @f4 0x141de79e0
namespace f4m_141de79e0 {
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

hkObj* target_141de79e0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de79e0

// @f4 0x141de7a80
namespace f4m_141de7a80 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7a80() {
}
}   // namespace f4m_141de7a80

// @f4 0x141de7a90
namespace f4m_141de7a90 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7a90() {
}
}   // namespace f4m_141de7a90

// @f4 0x141de7aa0
namespace f4m_141de7aa0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7aa0() {
}
}   // namespace f4m_141de7aa0

// @f4 0x141de7ab0
namespace f4m_141de7ab0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7ab0)

struct hkMemoryAllocator_141de7ab0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de7ab0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7ab0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7ab0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7ab0<Elem_141de7ab0>;
}   // namespace f4m_141de7ab0

// @f4 0x141de7b20
namespace f4m_141de7b20 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7b20() {
}
}   // namespace f4m_141de7b20

// @f4 0x141de7b30
namespace f4m_141de7b30 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkSetUint32 {
    uint32_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int32_t>(sizeof(uint32_t)));
        }
        m_data = nullptr;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000);
    }

    ~hkSetUint32() {
        clearAndDeallocate(DAT_14382a4d0);
    }
};

// src: PC_PDB_2019 0x141de7b30
void cleanupLoadedObjecthkSetUint32(void* p) {
    static_cast<hkSetUint32*>(p)->~hkSetUint32();
}
}   // namespace f4m_141de7b30

// @f4 0x141de7ba0
namespace f4m_141de7ba0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7ba0() {
}
}   // namespace f4m_141de7ba0

// @f4 0x141de7bb0
namespace f4m_141de7bb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7bb0)

struct hkMemoryAllocator_141de7bb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de7bb0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7bb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7bb0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7bb0<Elem_141de7bb0>;
}   // namespace f4m_141de7bb0

// @f4 0x141de7c20
namespace f4m_141de7c20 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7c20() {
}
}   // namespace f4m_141de7c20

// @f4 0x141de7c30
namespace f4m_141de7c30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7c30)

struct hkMemoryAllocator_141de7c30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de7c30 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7c30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7c30*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7c30<Elem_141de7c30>;
}   // namespace f4m_141de7c30

// @f4 0x141de7ca0
namespace f4m_141de7ca0 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7ca0() {
}
}   // namespace f4m_141de7ca0

// @f4 0x141de7cb0
namespace f4m_141de7cb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7cb0)

struct hkMemoryAllocator_141de7cb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de7cb0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de7cb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7cb0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7cb0<Elem_141de7cb0>;
}   // namespace f4m_141de7cb0

// @f4 0x141de7d20
namespace f4m_141de7d20 {
// Empty stub: returns immediately without touching any state.
void FUN_141de7d20() {
}
}   // namespace f4m_141de7d20

// @f4 0x141de7d30
namespace f4m_141de7d30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7d30)

struct hkMemoryAllocator_141de7d30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de7d30 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7d30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7d30*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7d30<Elem_141de7d30>;
}   // namespace f4m_141de7d30

// @f4 0x141de7e50
namespace f4m_141de7e50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7e50)

struct hkMemoryAllocator_141de7e50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de7e50 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7e50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7e50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7e50<Elem_141de7e50>;
}   // namespace f4m_141de7e50

// @f4 0x141de7ec0
namespace f4m_141de7ec0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7ec0)

struct hkMemoryAllocator_141de7ec0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de7ec0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de7ec0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7ec0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7ec0<Elem_141de7ec0>;
}   // namespace f4m_141de7ec0

// @f4 0x141de7f20
namespace f4m_141de7f20 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7f20)

struct hkMemoryAllocator_141de7f20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de7f20 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7f20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7f20*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7f20<Elem_141de7f20>;
}   // namespace f4m_141de7f20

// @f4 0x141de7f80
namespace f4m_141de7f80 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7f80)

struct hkMemoryAllocator_141de7f80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de7f80 {
    uint64_t f;
};

template <typename T>
struct hkArray_141de7f80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de7f80*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de7f80<Elem_141de7f80>;
}   // namespace f4m_141de7f80

// @f4 0x141de7fe0
namespace f4m_141de7fe0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hkIntFloatPair { int m_key; float m_value; };
class hkSetIntFloatPair {
public:
    ~hkSetIntFloatPair();
    hkArray<hkIntFloatPair, hkContainerHeapAllocator> m_elem;   // 00
    int m_numElems;                                              // 10
};

// src: PC_PDB_2019 0x141de7fe0
hkSetIntFloatPair::~hkSetIntFloatPair() {
}
}   // namespace f4m_141de7fe0
