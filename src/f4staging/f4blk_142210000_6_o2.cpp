// src/f4staging/f4blk_142210000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142216450
namespace f4m_142216450 {
// src: PC_PDB_2019 0x142216450 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void FUN_1420c6890(void *object) throw();
extern char DAT_142ed5d90[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *FUN_142216450(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(DAT_142ed5d90), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace f4m_142216450

// @f4 0x1422164e0
namespace f4m_1422164e0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo DAT_142ecedd8;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_events { class Event; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<bool, Instances::fl_events::Event*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_events::Event*>& da);
    VM& vm;
    Value& result;
    bool flag;
    Instances::fl_events::Event* a0;
};

// src: PC_PDB_2019 0x1422164e0
UnboxArgV1<bool, Instances::fl_events::Event*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_events::Event*>& da)
    : vm(vm), result(result), flag(false), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, DAT_142ecedd8, r, argv[0]);
        a0 = (Instances::fl_events::Event*)r.object;
    }
}

}}}
}   // namespace f4m_1422164e0

// @f4 0x142216570
namespace f4m_142216570 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142166e80(ConstructedObject* object);

extern const char DAT_142ed0b30;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_142216570(ConstructedObject* object)
{
    FUN_142166e80(object);
    object->vtable = &DAT_142ed0b30;
    return object;
}
}   // namespace f4m_142216570

// @f4 0x1422165a0
namespace f4m_1422165a0 {
extern uint8_t DAT_142ed0b90[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422165a0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed0b90);
  argument1[10] = (uint64_t)"update";
  return argument1;
}
}   // namespace f4m_1422165a0

// @f4 0x1422165d0
namespace f4m_1422165d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed0ab0[];
void FUN_142166ee0(void*);

void* FUN_1422165d0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed0ab0;
    return apArg1;
}
}   // namespace f4m_1422165d0

// @f4 0x142216600
namespace f4m_142216600 {
struct Object_142216d30;

extern const char DAT_142ed0780;
extern const char DAT_142ed09f0;

struct Counted_142216600 {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Object_142216600 {
    uint8_t unk00[0x208];
    char* unk208;
};

struct Mid_142216600 {
    uint8_t unk00[0x10];
    Object_142216600* unk10;
};

struct Outer_142216600 {
    uint8_t unk00[0x80];
    Mid_142216600* unk80;
};

struct Target_142216600 {
    const void* vtable;
    uint8_t unk08[0x20];
    Outer_142216600* unk28;
    uint8_t unk30[0x10];
    Counted_142216600* unk40;
    void* unk48;
    void* unk50;
    uint32_t unk58;
    uint8_t unk5c;
};
void FUN_142166f40(Object_142216d30*);

Target_142216600* FUN_142216600(Target_142216600* object)
{
    FUN_142166f40((Object_142216d30*)object);
    object->vtable = &DAT_142ed0780;

    Outer_142216600* outer = object->unk28;
    Mid_142216600* mid = outer->unk80;
    Object_142216600* buffer = mid->unk10;
    char* bytes = buffer->unk208;
    void* zero = 0;
    Counted_142216600* counted = (Counted_142216600*)(bytes + 0x40);

    object->unk40 = counted;
    ++counted->refCount;
    object->unk48 = zero;
    (&object->unk50)[0] = zero;
    object->unk5c &= 0xc0;
    const void* finalVtable = &DAT_142ed09f0;
    object->unk58 = 2;
    object->vtable = finalVtable;

    return object;
}
}   // namespace f4m_142216600

// @f4 0x142216670
namespace f4m_142216670 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed0eb0[];
void FUN_142166e80(void*);

void* FUN_142216670(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed0eb0;
    return apArg1;
}
}   // namespace f4m_142216670

// @f4 0x1422166a0
namespace f4m_1422166a0 {
extern uint8_t DAT_142ed0f10[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422166a0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed0f10);
  argument1[10] = (uint64_t)"activity";
  return argument1;
}
}   // namespace f4m_1422166a0

// @f4 0x1422166d0
namespace f4m_1422166d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4ab0[];
void FUN_142166e80(void*);

void* FUN_1422166d0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed4ab0;
    return apArg1;
}
}   // namespace f4m_1422166d0

// @f4 0x142216700
namespace f4m_142216700 {
extern uint8_t DAT_142ed4b10[];
extern void FUN_14205f840(void);

uint64_t * FUN_142216700(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed4b10);
  argument1[10] = (uint64_t)"onPause";
  argument1[0xb] = (uint64_t)"onResume";
  return argument1;
}
}   // namespace f4m_142216700

// @f4 0x142216740
namespace f4m_142216740 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4a30[];
void FUN_142166ee0(void*);

void* FUN_142216740(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed4a30;
    return apArg1;
}
}   // namespace f4m_142216740

// @f4 0x142216830
namespace f4m_142216830 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1610[];
void FUN_142166e80(void*);

void* FUN_142216830(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed1610;
    return apArg1;
}
}   // namespace f4m_142216830

// @f4 0x142216860
namespace f4m_142216860 {
extern uint8_t DAT_142ed1670[];
extern void FUN_14205f840(void);

uint64_t * FUN_142216860(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1670);
  argument1[10] = (uint64_t)"asyncError";
  return argument1;
}
}   // namespace f4m_142216860

// @f4 0x142216890
namespace f4m_142216890 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1590[];
void FUN_142166ee0(void*);

void* FUN_142216890(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed1590;
    return apArg1;
}
}   // namespace f4m_142216890

// @f4 0x1422168c0
namespace f4m_1422168c0 {
extern uint8_t DAT_142ed14d0[];
extern void FUN_142218150(void);

uint64_t * FUN_1422168c0(uint64_t *argument1)
{
  FUN_142218150();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed14d0);
  argument1[0xe] = 0;
  return argument1;
}
}   // namespace f4m_1422168c0

// @f4 0x142216900
namespace f4m_142216900 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1750[];
void FUN_142166e80(void*);

void* FUN_142216900(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed1750;
    return apArg1;
}
}   // namespace f4m_142216900

// @f4 0x142216930
namespace f4m_142216930 {
extern uint8_t DAT_142ed17b0[];
extern void FUN_14205f840(void);

uint64_t * FUN_142216930(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed17b0);
  argument1[10] = (uint64_t)"menuItemSelect";
  argument1[0xb] = (uint64_t)"menuSelect";
  return argument1;
}
}   // namespace f4m_142216930

// @f4 0x142216970
namespace f4m_142216970 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed18a0[];
void FUN_142166e80(void*);

void* FUN_142216970(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed18a0;
    return apArg1;
}
}   // namespace f4m_142216970

// @f4 0x1422169a0
namespace f4m_1422169a0 {
extern uint8_t DAT_142dcedf8[];
extern uint8_t DAT_142ed1900[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422169a0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1900);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142dcedf8);
  argument1[0xb] = (uint64_t)"uploadCompleteData";
  return argument1;
}
}   // namespace f4m_1422169a0

// @f4 0x1422169e0
namespace f4m_1422169e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed13a0[];
void FUN_142166e80(void*);

void* FUN_1422169e0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed13a0;
    return apArg1;
}
}   // namespace f4m_1422169e0

// @f4 0x142216a10
namespace f4m_142216a10 {
extern uint8_t DAT_142ed1400[];
extern void FUN_14205f840(void);

uint64_t * FUN_142216a10(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1400);
  argument1[10] = (uint64_t)"error";
  return argument1;
}
}   // namespace f4m_142216a10

// @f4 0x142216a40
namespace f4m_142216a40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1320[];
void FUN_142166ee0(void*);

void* FUN_142216a40(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed1320;
    return apArg1;
}
}   // namespace f4m_142216a40

// @f4 0x142216a70
namespace f4m_142216a70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1260[];
void FUN_142218150(void*);

void* FUN_142216a70(Object* apArg1)
{
    FUN_142218150(apArg1);
    apArg1->m0 = DAT_142ed1260;
    return apArg1;
}
}   // namespace f4m_142216a70

// @f4 0x142216aa0
namespace f4m_142216aa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed08c0[];
void FUN_142166e80(void*);

void* FUN_142216aa0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed08c0;
    return apArg1;
}
}   // namespace f4m_142216aa0

// @f4 0x142216ad0
namespace f4m_142216ad0 {
extern uint8_t DAT_142d387cc[];
extern uint8_t DAT_142eaf13c[];
extern uint8_t DAT_142ed0920[];
extern uint8_t DAT_142ed1a94[];
extern void FUN_14205f840(void);

uint64_t * FUN_142216ad0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed0920);
  argument1[10] = (uint64_t)"activate";
  argument1[0xb] = (uint64_t)"added";
  argument1[0xc] = (uint64_t)"addedToStage";
  argument1[0xd] = (uint64_t)"cancel";
  argument1[0xe] = (uint64_t)"change";
  argument1[0xf] = (uint64_t)"close";
  argument1[0x10] = (uint64_t)"closing";
  argument1[0x11] = (uint64_t)"complete";
  argument1[0x12] = (uint64_t)"connect";
  argument1[0x13] = (uint64_t)"deactivate";
  argument1[0x14] = (uint64_t)"displaying";
  argument1[0x15] = (uint64_t)"enterFrame";
  argument1[0x16] = (uint64_t)"exiting";
  argument1[0x17] = (uint64_t)"exitFrame";
  argument1[0x18] = (uint64_t)"frameConstructed";
  argument1[0x19] = (uint64_t)"fullScreen";
  argument1[0x1a] = (uint64_t)"htmlBoundsChange";
  argument1[0x1b] = (uint64_t)"htmlDOMInitialize";
  argument1[0x1c] = (uint64_t)"htmlRender";
  argument1[0x1d] = reinterpret_cast<uint64_t>(DAT_142ed1a94);
  argument1[0x1e] = reinterpret_cast<uint64_t>(DAT_142eaf13c);
  argument1[0x1f] = (uint64_t)"locationChange";
  argument1[0x20] = (uint64_t)"mouseLeave";
  argument1[0x21] = (uint64_t)"networkChange";
  argument1[0x22] = reinterpret_cast<uint64_t>(DAT_142d387cc);
  argument1[0x23] = (uint64_t)"removed";
  argument1[0x24] = (uint64_t)"removedFromStage";
  argument1[0x25] = (uint64_t)"render";
  argument1[0x26] = (uint64_t)"resize";
  argument1[0x27] = (uint64_t)"scroll";
  argument1[0x28] = (uint64_t)"select";
  argument1[0x29] = (uint64_t)"soundComplete";
  argument1[0x2a] = (uint64_t)"tabChildrenChange";
  argument1[0x2b] = (uint64_t)"tabEnabledChange";
  argument1[0x2c] = (uint64_t)"tabIndexChange";
  argument1[0x2d] = (uint64_t)"unload";
  argument1[0x2e] = (uint64_t)"userIdle";
  argument1[0x2f] = (uint64_t)"userPresent";
  return argument1;
}
}   // namespace f4m_142216ad0

// @f4 0x142216d00
namespace f4m_142216d00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed0840[];
void FUN_142166ee0(void*);

void* FUN_142216d00(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed0840;
    return apArg1;
}
}   // namespace f4m_142216d00

// @f4 0x142216d30
namespace f4m_142216d30 {
struct RefCounted_142216d30 {
    uint8_t unk00[0x18];
    long refCount;   
};

struct Inner_142216d30 {
    uint8_t unk00[0x208];
    uint8_t* ptr208;          
};

struct Mid_142216d30 {
    uint8_t unk00[0x10];
    Inner_142216d30* inner;   
};

struct Outer_142216d30 {
    uint8_t unk00[0x80];
    Mid_142216d30* mid;       
};

struct Object_142216d30 {
    const void* vtable;       
    uint8_t unk08[0x28 - 0x08];
    Outer_142216d30* outer;   
    uint8_t unk30[0x40 - 0x30];
    RefCounted_142216d30* ref; 
    uint64_t unk48;           
    uint64_t unk50;           
    uint32_t unk58;           
    uint8_t flags5c;          
};

void FUN_142166f40(Object_142216d30* object);

extern const char DAT_142ed0780;

Object_142216d30* FUN_142216d30(Object_142216d30* object)
{
    FUN_142166f40(object);
    object->vtable = &DAT_142ed0780;
    Outer_142216d30* outer = object->outer;
    Mid_142216d30* mid = outer->mid;
    Inner_142216d30* inner = mid->inner;
    RefCounted_142216d30* ref = (RefCounted_142216d30*)(inner->ptr208 + 0x40);
    object->ref = ref;
    ++ref->refCount;
    uint64_t* qwords = (uint64_t*)object;
    qwords[9] = 0;
    qwords[10] = 0;
    object->flags5c &= 0xc0;
    object->unk58 = 2;
    return object;
}
}   // namespace f4m_142216d30

// @f4 0x142216d90
namespace f4m_142216d90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed0d80[];
void FUN_142166e80(void*);

void* FUN_142216d90(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed0d80;
    return apArg1;
}
}   // namespace f4m_142216d90

// @f4 0x142216dc0
namespace f4m_142216dc0 {
// src: PC_PDB_2019 0x142216dc0
extern "C" uint8_t DAT_142ed0de0[];
extern "C" void* FUN_14205f840(void* self, void* t);
struct Class { void* vtable; uint8_t pad[0x48]; void* traits1; void* traits2; };
void* FUN_142216dc0(Class* self, void* t)
{
    FUN_14205f840(self, t);
    self->vtable = DAT_142ed0de0;
    self->traits1 = nullptr;
    self->traits2 = nullptr;
    return self;
}
}   // namespace f4m_142216dc0

// @f4 0x142216df0
namespace f4m_142216df0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed0d00[];
void FUN_142166ee0(void*);

void* FUN_142216df0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed0d00;
    return apArg1;
}
}   // namespace f4m_142216df0

// @f4 0x142216e20
namespace f4m_142216e20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

extern unsigned char DAT_142ed0c60[];
void FUN_142166f40(void*, void*);

void* FUN_142216e20(Object* apArg1, Object2* apArg2)
{
    FUN_142166f40(apArg1, apArg2);
    apArg1->m0 = DAT_142ed0c60;
    apArg1->m40 = apArg2->m80;
    apArg1->m48 = 0;
    apArg1->m50 = 1;
    return apArg1;
}
}   // namespace f4m_142216e20

// @f4 0x142216e80
namespace f4m_142216e80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3920[];
void FUN_142166e80(void*);

void* FUN_142216e80(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed3920;
    return apArg1;
}
}   // namespace f4m_142216e80

// @f4 0x142216eb0
namespace f4m_142216eb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
};

extern unsigned char DAT_142ed3980[];
void FUN_14205f840(void*);

void* FUN_142216eb0(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ed3980;
    apArg1->m50 = 2;
    apArg1->m54 = 3;
    apArg1->m58 = 1;
    return apArg1;
}
}   // namespace f4m_142216eb0

// @f4 0x142216ef0
namespace f4m_142216ef0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2d90[];
void FUN_142166e80(void*);

void* FUN_142216ef0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed2d90;
    return apArg1;
}
}   // namespace f4m_142216ef0

// @f4 0x142216f20
namespace f4m_142216f20 {
extern uint8_t DAT_142ed2df0[];
extern void FUN_14205f840(void);

uint64_t * FUN_142216f20(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2df0);
  argument1[10] = (uint64_t)"focusIn";
  argument1[0xb] = (uint64_t)"focusOut";
  argument1[0xc] = (uint64_t)"keyFocusChange";
  argument1[0xd] = (uint64_t)"mouseFocusChange";
  return argument1;
}
}   // namespace f4m_142216f20

// @f4 0x142216f70
namespace f4m_142216f70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2d10[];
void FUN_142166ee0(void*);

void* FUN_142216f70(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed2d10;
    return apArg1;
}
}   // namespace f4m_142216f70

// @f4 0x142216fa0
namespace f4m_142216fa0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    unsigned char m5c; // +0x5c
    uint8_t pad5d[0x3];
    unsigned char m60; // +0x60
    uint8_t pad61[0x3];
    int m64; // +0x64
    void* m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208; // +0x208
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char DAT_142ed0780[];
extern unsigned char DAT_142ed2c50[];
void FUN_142166f40(void*);

void* FUN_142216fa0(Object* apArg1)
{
    FUN_142166f40(apArg1);
    apArg1->m0 = DAT_142ed0780;
    unsigned char* hoist0 = &apArg1->m28->m80->m10->m208->m40;
    (&apArg1->m40)[0] = hoist0;
    Object6* sub = (Object6*)hoist0;
    ++sub->m18;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m5c)[0] &= -0x40;
    apArg1->m0 = DAT_142ed2c50;
    apArg1->m58 = 2;
    apArg1->m60 = 0;
    (&apArg1->m64)[0] = 0;
    apArg1->m68 = 0;
    return apArg1;
}
}   // namespace f4m_142216fa0
