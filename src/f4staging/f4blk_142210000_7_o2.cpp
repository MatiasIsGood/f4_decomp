// src/f4staging/f4blk_142210000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142217010
namespace f4m_142217010 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct ClassInfo;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void FUN_142166e80(void* self, Scaleform::GFx::AS3::VM& vm, Scaleform::GFx::AS3::ClassInfo const& ci);
extern const void* DAT_142ed3ad0;

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
namespace fl_events {

class FullScreenEvent {
public:
    const void* vtable;
    FullScreenEvent(VM& vm, ClassInfo const& ci);
};

// src: PC_PDB_2019 0x142217010
FullScreenEvent::FullScreenEvent(VM& vm, ClassInfo const& ci) {
    FUN_142166e80(this, vm, ci);
    vtable = &DAT_142ed3ad0;
}

} // namespace fl_events
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142217010

// @f4 0x142217040
namespace f4m_142217040 {
extern uint8_t DAT_142ed3b30[];
extern void FUN_14205f840(void);

uint64_t * FUN_142217040(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3b30);
  argument1[10] = (uint64_t)"fullScreen";
  return argument1;
}
}   // namespace f4m_142217040

// @f4 0x142217070
namespace f4m_142217070 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3750[];
void FUN_142166e80(void*);

void* FUN_142217070(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed3750;
    return apArg1;
}
}   // namespace f4m_142217070

// @f4 0x1422170a0
namespace f4m_1422170a0 {
extern uint8_t DAT_142ed37b0[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422170a0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed37b0);
  argument1[10] = (uint64_t)"update";
  return argument1;
}
}   // namespace f4m_1422170a0

// @f4 0x1422170d0
namespace f4m_1422170d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed36d0[];
void FUN_142166ee0(void*);

void* FUN_1422170d0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed36d0;
    return apArg1;
}
}   // namespace f4m_1422170d0

// @f4 0x142217100
namespace f4m_142217100 {
struct Object_142216d30;

extern const char DAT_142ed0780;
extern const char DAT_142ed3610;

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
    const void* finalVtable = &DAT_142ed3610;
    object->unk58 = 2;
    object->vtable = finalVtable;

    return object;
}
}   // namespace f4m_142217100

// @f4 0x142217170
namespace f4m_142217170 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2160[];
void FUN_142166e80(void*);

void* FUN_142217170(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed2160;
    return apArg1;
}
}   // namespace f4m_142217170

// @f4 0x1422171a0
namespace f4m_1422171a0 {
extern uint8_t DAT_142ed21c0[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422171a0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed21c0);
  argument1[10] = (uint64_t)"gestureTwoFingerTap";
  return argument1;
}
}   // namespace f4m_1422171a0

// @f4 0x1422171d0
namespace f4m_1422171d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed20e0[];
void FUN_142166ee0(void*);

void* FUN_1422171d0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed20e0;
    return apArg1;
}
}   // namespace f4m_1422171d0

// @f4 0x142217200
namespace f4m_142217200 {
// The virtual function tables of the event classes; the shared symbols do not name them.
extern const void* const DAT_142ed0780[];
extern const void* const DAT_142ed2020[];

namespace Scaleform { namespace GFx { namespace AS3 {

struct ASStringNode {
    const char* text;
    void* manager;
    ASStringNode* nextAllocation;
    uint32_t referenceCount;
};

struct ASStringManager {
    uint8_t internTable[0x208];
    ASStringNode* builtins;
};

struct VM {
    void* heap;
    void* fileLoader;
    ASStringManager* strings;
};

namespace InstanceTraits {
class Traits {
public:
    uint8_t traitData[0x80];
    VM* vm;
};
}

class ASString {
public:
    explicit ASString(ASStringNode& node) : node(&node) { ++this->node->referenceCount; }

private:
    ASStringNode* node;
};

namespace Instances { namespace fl {

class Object {
public:
    virtual ~Object();

protected:
    explicit Object(InstanceTraits::Traits& t);
    InstanceTraits::Traits* GetTraits() const { return traits; }

private:
    void* collector;
    Object* next;
    Object* prev;
    uint32_t referenceCount;
    InstanceTraits::Traits* traits;
    void* dynamicSlots;
    void* weakProxy;
};

} namespace fl_events {

template <class T>
class SPtr {
public:
    SPtr() { ptr = 0; }
private:
    T* ptr;
};

// Stands for Event's own virtual function table, which the shared symbols do not name: sets it where the
// compiler would.
class __declspec(novtable) EventTable : public fl::Object {
protected:
    explicit EventTable(InstanceTraits::Traits& t) : fl::Object(t)
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142ed0780;
    }
};

class __declspec(novtable) Event : public EventTable {
protected:
    explicit Event(InstanceTraits::Traits& t)
        : EventTable(t), type(GetTraits()->vm->strings->builtins[2])
    {
        bubbles = false;
        cancelable = false;
        defaultPrevented = false;
        needsCloning = false;
        propagationStopped = false;
        immediatePropagationStopped = false;
        eventPhase = 2;
    }

private:
    ASString type;
    SPtr<fl::Object> target;
    SPtr<fl::Object> currentTarget;
    uint32_t eventPhase;
    bool bubbles : 1;
    bool cancelable : 1;
    bool defaultPrevented : 1;
    bool needsCloning : 1;
    bool propagationStopped : 1;
    bool immediatePropagationStopped : 1;
};

// Stands for GestureEvent's own virtual function table in the same way.
class __declspec(novtable) GestureEventTable : public Event {
protected:
    explicit GestureEventTable(InstanceTraits::Traits& t) : Event(t)
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142ed2020;
    }
};

class __declspec(novtable) GestureEvent : public GestureEventTable {
protected:
    explicit GestureEvent(InstanceTraits::Traits& t);

private:
    enum PhaseType { kAll, kBegin };

    bool AltKey;
    bool CtrlKey;
    bool ShiftKey;
    bool CommandKey;
    bool ControlKey;
    double LocalX;
    double LocalY;
    double StageX;
    double StageY;
    PhaseType Phase;
    bool LocalInitialized;
};

// src: PC_PDB_2019 0x142217200
GestureEvent::GestureEvent(InstanceTraits::Traits& t) : GestureEventTable(t)
{
    CtrlKey = ShiftKey = CommandKey = ControlKey = false;
    AltKey = false;
    LocalY = 0.0;
    LocalX = 0.0;
    StageY = 0.0;
    StageX = 0.0;
    Phase = kBegin;
    LocalInitialized = false;
}

} } } } }
}   // namespace f4m_142217200

// @f4 0x142217290
namespace f4m_142217290 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4840[];
void FUN_142166e80(void*);

void* FUN_142217290(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed4840;
    return apArg1;
}
}   // namespace f4m_142217290

// @f4 0x1422172c0
namespace f4m_1422172c0 {
extern uint8_t DAT_142c9c95c[];
extern uint8_t DAT_142d8f0bc[];
extern uint8_t DAT_142ed48a0[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422172c0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed48a0);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142c9c95c);
  argument1[0xb] = (uint64_t)"begin";
  argument1[0xc] = reinterpret_cast<uint64_t>(DAT_142d8f0bc);
  argument1[0xd] = (uint64_t)"update";
  return argument1;
}
}   // namespace f4m_1422172c0

// @f4 0x142217310
namespace f4m_142217310 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3c20[];
void FUN_142166e80(void*);

void* FUN_142217310(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed3c20;
    return apArg1;
}
}   // namespace f4m_142217310

// @f4 0x142217340
namespace f4m_142217340 {
extern uint8_t DAT_142ed3c80[];
extern void FUN_14205f840(void);

uint64_t * FUN_142217340(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3c80);
  argument1[10] = (uint64_t)"httpResponseStatus";
  argument1[0xb] = (uint64_t)"httpStatus";
  return argument1;
}
}   // namespace f4m_142217340

// @f4 0x142217380
namespace f4m_142217380 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3d70[];
void FUN_142166e80(void*);

void* FUN_142217380(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed3d70;
    return apArg1;
}
}   // namespace f4m_142217380

// @f4 0x1422173b0
namespace f4m_1422173b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3f10[];
void FUN_142166e80(void*);

void* FUN_1422173b0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed3f10;
    return apArg1;
}
}   // namespace f4m_1422173b0

// @f4 0x1422173e0
namespace f4m_1422173e0 {
extern uint8_t DAT_142ed3f70[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422173e0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3f70);
  argument1[10] = (uint64_t)"imeComposition";
  return argument1;
}
}   // namespace f4m_1422173e0

// @f4 0x142217410
namespace f4m_142217410 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3e90[];
void FUN_142166ee0(void*);

void* FUN_142217410(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed3e90;
    return apArg1;
}
}   // namespace f4m_142217410

// @f4 0x142217440
namespace f4m_142217440 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3dd0[];
void FUN_142218150(void*);

void* FUN_142217440(Object* apArg1)
{
    FUN_142218150(apArg1);
    apArg1->m0 = DAT_142ed3dd0;
    return apArg1;
}
}   // namespace f4m_142217440

// @f4 0x142217470
namespace f4m_142217470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3000[];
void FUN_142166e80(void*);

void* FUN_142217470(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed3000;
    return apArg1;
}
}   // namespace f4m_142217470

// @f4 0x1422174a0
namespace f4m_1422174a0 {
extern uint8_t DAT_142ed3060[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422174a0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3060);
  argument1[10] = (uint64_t)"ioError";
  return argument1;
}
}   // namespace f4m_1422174a0

// @f4 0x1422174d0
namespace f4m_1422174d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2f80[];
void FUN_142166ee0(void*);

void* FUN_1422174d0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed2f80;
    return apArg1;
}
}   // namespace f4m_1422174d0

// @f4 0x142217500
namespace f4m_142217500 {
extern uint8_t DAT_142ed2ec0[];
extern void FUN_142218150(void);

uint64_t * FUN_142217500(uint64_t *argument1)
{
  int *value1;
  int64_t value2;

  FUN_142218150();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2ec0);
  value2 = **(int64_t **)(*(int64_t *)(argument1[5] + 0x80) + 0x10);
  argument1[0xe] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  return argument1;
}
}   // namespace f4m_142217500

// @f4 0x142217550
namespace f4m_142217550 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed28b0[];
void FUN_142166e80(void*);

void* FUN_142217550(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed28b0;
    return apArg1;
}
}   // namespace f4m_142217550

// @f4 0x142217580
namespace f4m_142217580 {
extern uint8_t DAT_142ed2910[];
extern void FUN_14205f840(void);

uint64_t * FUN_142217580(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2910);
  argument1[10] = (uint64_t)"keyDown";
  argument1[0xb] = (uint64_t)"keyUp";
  return argument1;
}
}   // namespace f4m_142217580

// @f4 0x1422175c0
namespace f4m_1422175c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2830[];
void FUN_142166ee0(void*);

void* FUN_1422175c0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed2830;
    return apArg1;
}
}   // namespace f4m_1422175c0

// @f4 0x1422175f0
namespace f4m_1422175f0 {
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
    void* m60; // +0x60
    int m68; // +0x68
    unsigned char m6c; // +0x6c
    uint8_t pad6d[0x3];
    int m70; // +0x70
    unsigned int m74; // +0x74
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
extern unsigned char DAT_142ed2770[];
void FUN_142166f40(void*);

void* FUN_1422175f0(Object* apArg1)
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
    apArg1->m0 = DAT_142ed2770;
    apArg1->m58 = 2;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m6c)[0] = 0;
    apArg1->m70 = 0xff00;
    (&apArg1->m74)[0] = 0xffffffff;
    return apArg1;
}
}   // namespace f4m_1422175f0

// @f4 0x142217670
namespace f4m_142217670 {
struct Value
{
    uint32_t Type;
    uint8_t pad4[0x4];
    uint64_t data0;
    uint64_t data1;
    uint64_t data2;
};

extern "C" void FUN_14207db50(const Value* value, uint32_t refType);
extern "C" void FUN_14207dae0(const Value* value, uint32_t refType);

struct Listener
{
    uint32_t Priority;
    Value mFunction;

    Listener* FUN_142217670(const Listener& __that);
};

Listener* Listener::FUN_142217670(const Listener& __that)
{
    Priority = __that.Priority;
    mFunction.Type = __that.mFunction.Type;
    const Value* value = &__that.mFunction;
    mFunction.data0 = value->data0;
    mFunction.data1 = value->data1;
    mFunction.data2 = value->data2;

    int flags = (int)value->Type;
    if ((flags & 0x1f) > 9)
    {
        uint32_t refType = (uint32_t)flags >> 9;
        if ((refType & 1) != 0)
        {
            FUN_14207db50(value, refType);
            return this;
        }
        FUN_14207dae0(value, refType);
    }
    return this;
}
}   // namespace f4m_142217670

// @f4 0x1422176d0
namespace f4m_1422176d0 {
struct Source_1422176d0
{
    uint32_t flags;               
    uint32_t unk04;               
    uint64_t field08;             
    uint64_t field10;             
    uint64_t field18;             
};

struct Destination_1422176d0
{
    uint32_t value;               
    uint32_t unk04;               
    uint32_t flags;               
    uint32_t unk0c;               
    uint64_t field10;             
    uint64_t field18;             
    uint64_t field20;             
};

void FUN_14207dae0(Source_1422176d0* source);
void FUN_14207db50(Source_1422176d0* source);

Destination_1422176d0* FUN_1422176d0(Destination_1422176d0* destination, uint32_t value, Source_1422176d0* source)
{
    destination->value = value;
    destination->flags = source->flags;
    destination->field10 = source->field08;
    destination->field18 = source->field10;
    destination->field20 = source->field18;

    uint32_t flags = source->flags;
    if ((int)(flags & 0x1f) > 9) {
        uint8_t high = (uint8_t)(flags >> 9);
        if (high & 1) {
            FUN_14207db50(source);
            return destination;
        }
        FUN_14207dae0(source);
    }
    return destination;
}
}   // namespace f4m_1422176d0

// @f4 0x142217750
namespace f4m_142217750 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1c80[];
void FUN_142166e80(void*);

void* FUN_142217750(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed1c80;
    return apArg1;
}
}   // namespace f4m_142217750

// @f4 0x142217780
namespace f4m_142217780 {
extern uint8_t DAT_142ed1ce0[];
extern void FUN_14205f840(void);

uint64_t * FUN_142217780(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1ce0);
  argument1[10] = (uint64_t)"click";
  argument1[0xb] = (uint64_t)"contextMenu";
  argument1[0xc] = (uint64_t)"doubleClick";
  argument1[0xd] = (uint64_t)"middleClick";
  argument1[0xe] = (uint64_t)"middleMouseDown";
  argument1[0xf] = (uint64_t)"middleMouseUp";
  argument1[0x10] = (uint64_t)"mouseDown";
  argument1[0x11] = (uint64_t)"mouseMove";
  argument1[0x12] = (uint64_t)"mouseOut";
  argument1[0x13] = (uint64_t)"mouseOver";
  argument1[0x14] = (uint64_t)"mouseUp";
  argument1[0x15] = (uint64_t)"mouseWheel";
  argument1[0x16] = (uint64_t)"rightClick";
  argument1[0x17] = (uint64_t)"rightMouseDown";
  argument1[0x18] = (uint64_t)"rightMouseUp";
  argument1[0x19] = (uint64_t)"rollOut";
  argument1[0x1a] = (uint64_t)"rollOver";
  return argument1;
}
}   // namespace f4m_142217780

// @f4 0x142217880
namespace f4m_142217880 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1c00[];
void FUN_142166ee0(void*);

void* FUN_142217880(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed1c00;
    return apArg1;
}
}   // namespace f4m_142217880

// @f4 0x1422178b0
namespace f4m_1422178b0 {
extern "C" {
void FUN_142166f40(void* object);
extern char DAT_142ed0780;
extern uint32_t DAT_142ed1b40;
}

struct SubObject_1422178b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Container_1422178b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    SubObject_1422178b0 sub;
};

struct LevelC_1422178b0 {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    Container_1422178b0* unk208;
};

struct LevelB_1422178b0 {
    uint64_t unk00;
    uint64_t unk08;
    LevelC_1422178b0* unk10;
};

struct LevelA_1422178b0 {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    LevelB_1422178b0* unk80;
};

struct Object_1422178b0 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    LevelA_1422178b0* unk28;
    uint64_t unk30;
    uint64_t unk38;
    SubObject_1422178b0* unk40;
    void* unk48;
    void* unk50;
    uint32_t unk58;
    uint8_t unk5c;
    uint32_t unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    uint32_t unk80;
    uint8_t unk84;
    uint8_t unk85;
    uint8_t unk86;
};

// src: placeholder name; the PDB names this Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::MouseEvent
Object_1422178b0* FUN_1422178b0(Object_1422178b0* object)
{
    FUN_142166f40(object);

    object->unk00 = &DAT_142ed0780;

    LevelA_1422178b0* __restrict levelA = object->unk28;
    LevelB_1422178b0* __restrict levelB;
    levelB = (&levelA->unk80)[0];
    LevelC_1422178b0* levelC = levelB->unk10;
    SubObject_1422178b0* sub = &levelC->unk208->sub;

    object->unk40 = sub;
    ++sub->refCount;
    object->unk48 = 0;
    (&object->unk50)[0] = 0;
    object->unk5c &= 0xc0;
    object->unk00 = &DAT_142ed1b40;
    object->unk58 = 2;
    (&object->unk68)[0] = 0;
    object->unk86 = 0;
    object->unk85 = 0;
    object->unk84 = 0;
    object->unk60 = 0;
    object->unk78 = 0;
    object->unk70 = 0;
    object->unk80 = 0;

    return object;
}
}   // namespace f4m_1422178b0

// @f4 0x142217940
namespace f4m_142217940 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3270[];
void FUN_142166e80(void*);

void* FUN_142217940(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed3270;
    return apArg1;
}
}   // namespace f4m_142217940

// @f4 0x142217970
namespace f4m_142217970 {
extern uint8_t DAT_142ed32d0[];
extern void FUN_14205f840(void);

uint64_t * FUN_142217970(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed32d0);
  argument1[10] = (uint64_t)"netStatus";
  return argument1;
}
}   // namespace f4m_142217970

// @f4 0x1422179a0
namespace f4m_1422179a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed31f0[];
void FUN_142166ee0(void*);

void* FUN_1422179a0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed31f0;
    return apArg1;
}
}   // namespace f4m_1422179a0

// @f4 0x1422179d0
namespace f4m_1422179d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int32_t m58;
    uint8_t m5c;
    uint8_t pad5d[0x3];
    void* m60;
    void* m68;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    void* m208;
};

extern "C" unsigned char DAT_142ed0780[];
extern "C" unsigned char DAT_142ed3130[];
void FUN_142166f40(Object*, void*);

Object* FUN_1422179d0(Object* apArg1, void* apArg2)
{
    FUN_142166f40(apArg1, apArg2);
    apArg1->m0 = DAT_142ed0780;
    void* temp1 = apArg1->m28->m80->m10->m208;
    temp1 = (uint8_t*)temp1 + 0x40;
    apArg1->m40 = temp1;
    ++*(int32_t*)((uint8_t*)temp1 + 0x18);
    apArg1->m48 = 0;
    (&apArg1->m50)[0] = 0;
    apArg1->m5c &= 0xc0;
    apArg1->m58 = 2;
    apArg1->m0 = DAT_142ed3130;
    void* temp2 = apArg1->m28->m80->m10->m208;
    temp2 = (uint8_t*)temp2 + 0x40;
    apArg1->m60 = temp2;
    ++*(int32_t*)((uint8_t*)temp2 + 0x18);
    void* temp3 = apArg1->m28->m80->m10->m208;
    temp3 = (uint8_t*)temp3 + 0x40;
    apArg1->m68 = temp3;
    ++*(int32_t*)((uint8_t*)temp3 + 0x18);
    return apArg1;
}
}   // namespace f4m_1422179d0

// @f4 0x142217a90
namespace f4m_142217a90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2640[];
void FUN_142166e80(void*);

void* FUN_142217a90(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed2640;
    return apArg1;
}
}   // namespace f4m_142217a90

// @f4 0x142217ac0
namespace f4m_142217ac0 {
extern uint8_t DAT_142ed26a0[];
extern void FUN_14205f840(void);

uint64_t * FUN_142217ac0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed26a0);
  argument1[10] = (uint64_t)"gesturePressAndTap";
  return argument1;
}
}   // namespace f4m_142217ac0

// @f4 0x142217af0
namespace f4m_142217af0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed25c0[];
void FUN_142166ee0(void*);

void* FUN_142217af0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed25c0;
    return apArg1;
}
}   // namespace f4m_142217af0

// @f4 0x142217b20
namespace f4m_142217b20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x88];
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    unsigned short mb0; // +0xb0
};

extern unsigned char DAT_142ed2500[];
void FUN_142217200(void*);

void* FUN_142217b20(Object* apArg1)
{
    FUN_142217200(apArg1);
    apArg1->m0 = DAT_142ed2500;
    apArg1->m98 = 0;
    apArg1->m90 = 0;
    apArg1->ma8 = 0;
    apArg1->ma0 = 0;
    apArg1->mb0 = 0;
    return apArg1;
}
}   // namespace f4m_142217b20

// @f4 0x142217b70
namespace f4m_142217b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2b20[];
void FUN_142166e80(void*);

void* FUN_142217b70(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed2b20;
    return apArg1;
}
}   // namespace f4m_142217b70

// @f4 0x142217ba0
namespace f4m_142217ba0 {
extern uint8_t DAT_142ed2b80[];
extern void FUN_14205f840(void);

uint64_t * FUN_142217ba0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2b80);
  argument1[10] = (uint64_t)"progress";
  argument1[0xb] = (uint64_t)"socketData";
  return argument1;
}
}   // namespace f4m_142217ba0

// @f4 0x142217be0
namespace f4m_142217be0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2aa0[];
void FUN_142166ee0(void*);

void* FUN_142217be0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed2aa0;
    return apArg1;
}
}   // namespace f4m_142217be0

// @f4 0x142217c10
namespace f4m_142217c10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* __restrict m0; // +0x0
    char pad8[0x20];
    Object2* m28; // +0x28
    char pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    unsigned char m5c; // +0x5c
    bool pad5d[0x3];
    void* m60; // +0x60
    void* m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[16];
    Object4* m10; // +0x10
};

struct Object4
{
    int8_t pad0[0x208];
    Object5* __restrict m208; // +0x208
};

struct Object5
{
    bool pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char DAT_142ed0780[];
extern unsigned char DAT_142ed29e0[];
void FUN_142166f40(void*) throw();
void* FUN_142217c10(Object* apArg1)
{
    FUN_142166f40(apArg1);
    apArg1->m0 = DAT_142ed0780;
    uint8_t* hoist0;
    hoist0 = &apArg1->m28->m80->m10->m208->m40;
    (&apArg1->m40)[0] = hoist0;
    ++((((((Object6*)hoist0)))))->m18;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m0)[0] = DAT_142ed29e0;
    (&apArg1->m5c)[0] &= -0x40;
    (&apArg1->m58)[0] = 2;
    (&apArg1->m68)[0] = 0;
    (&apArg1->m60)[0] = 0;
    return apArg1;
}
}   // namespace f4m_142217c10

// @f4 0x142217c80
namespace f4m_142217c80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4190[];
void FUN_142166e80(void*);

void* FUN_142217c80(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed4190;
    return apArg1;
}
}   // namespace f4m_142217c80

// @f4 0x142217cb0
namespace f4m_142217cb0 {
extern uint8_t DAT_142ed41f0[];
extern void FUN_14205f840(void);

uint64_t * FUN_142217cb0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed41f0);
  argument1[10] = (uint64_t)"securityError";
  return argument1;
}
}   // namespace f4m_142217cb0

// @f4 0x142217ce0
namespace f4m_142217ce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4e90[];
void FUN_142166e80(void*);

void* FUN_142217ce0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed4e90;
    return apArg1;
}
}   // namespace f4m_142217ce0

// @f4 0x142217d10
namespace f4m_142217d10 {
extern uint8_t DAT_142ed4ef0[];
extern void FUN_14205f840(void);

uint64_t * FUN_142217d10(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed4ef0);
  argument1[10] = (uint64_t)"default";
  argument1[0xb] = (uint64_t)"rotatedLeft";
  argument1[0xc] = (uint64_t)"rotatedRight";
  argument1[0xd] = (uint64_t)"unknown";
  argument1[0xe] = (uint64_t)"upsideDown";
  return argument1;
}
}   // namespace f4m_142217d10

// @f4 0x142217d70
namespace f4m_142217d70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4d30[];
void FUN_142166e80(void*);

void* FUN_142217d70(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed4d30;
    return apArg1;
}
}   // namespace f4m_142217d70

// @f4 0x142217da0
namespace f4m_142217da0 {
extern uint8_t DAT_142ed4d90[];
extern void FUN_14205f840(void);

uint64_t * FUN_142217da0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed4d90);
  argument1[10] = (uint64_t)"orientationChange";
  argument1[0xb] = (uint64_t)"orientationChanging";
  return argument1;
}
}   // namespace f4m_142217da0

// @f4 0x142217de0
namespace f4m_142217de0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4cb0[];
void FUN_142166ee0(void*);

void* FUN_142217de0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed4cb0;
    return apArg1;
}
}   // namespace f4m_142217de0

// @f4 0x142217f10
namespace f4m_142217f10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed34e0[];
void FUN_142166e80(void*);

void* FUN_142217f10(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed34e0;
    return apArg1;
}
}   // namespace f4m_142217f10

// @f4 0x142217f40
namespace f4m_142217f40 {
extern uint8_t DAT_142ed3540[];
extern void FUN_14205f840(void);

uint64_t * FUN_142217f40(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3540);
  argument1[10] = (uint64_t)"status";
  return argument1;
}
}   // namespace f4m_142217f40

// @f4 0x142217f70
namespace f4m_142217f70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3460[];
void FUN_142166ee0(void*);

void* FUN_142217f70(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed3460;
    return apArg1;
}
}   // namespace f4m_142217f70

// @f4 0x142217fa0
namespace f4m_142217fa0 {
// src: PC_PDB_2019 0x142217fa0
extern void* DAT_142ed0780; // Instances::fl_events::Event vtable
extern void* DAT_142ed33a0; // Instances::fl_events::StatusEvent vtable

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    unsigned int RefCount;
    void AddRef() { ++RefCount; }
};

struct ASStringManager_142217fa0
{
    char pad[0x40];
    ASStringNode EmptyStringNode; // +0x40 (builtin)
};

class ASString
{
public:
    ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASStringNode* pNode;
};

namespace AS3 {

struct StringHolder_142217fa0 { char pad[0x208]; ASStringManager_142217fa0* pStringManager; };
class VM { public: char pad[0x10]; StringHolder_142217fa0* pHolder; ASStringManager_142217fa0& GetStringManager() const { return *pHolder->pStringManager; } };

class Traits
{
public:
    char pad[0x80];
    VM* pVM;
    VM& GetVM() const { return *pVM; }
    void* Alloc() const;
};

class Object;

class Value
{
public:
    void Pick(Object* v);
};

template <class T> class SPtr { public: SPtr() : pObject(0) {} T* pObject; };

namespace InstanceTraits { class Traits : public AS3::Traits {}; }

namespace Instances {
namespace fl {
class Object
{
protected:
    Object(InstanceTraits::Traits& t);
public:
    void* vtbl;
    char pad08[0x20];
    AS3::Traits* pTraits; // +0x28
    char pad30[0x10];
    AS3::Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
};
}
namespace fl_events {
// installs the Event vtable right after the base constructor
class EventVTable_142217fa0 : public fl::Object
{
public:
    EventVTable_142217fa0(InstanceTraits::Traits& t) : fl::Object(t) { vtbl = &DAT_142ed0780; }
};
class Event : public EventVTable_142217fa0
{
public:
    Event(InstanceTraits::Traits& t)
        : EventVTable_142217fa0(t), Type(&GetVM().GetStringManager().EmptyStringNode)
    {
        Bubbles = 0;
        Cancelable = 0;
        NoDefault = 0;
        StopProcessing = 0;
        StopImmediately = 0;
        Removed = 0;
        Phase = 2;
    }
    ASString Type;                   // +0x40
    SPtr<fl::Object> Target;         // +0x48
    SPtr<fl::Object> CurrentTarget;  // +0x50
    int Phase;                       // +0x58
    unsigned char Bubbles : 1;       // +0x5c
    unsigned char Cancelable : 1;
    unsigned char NoDefault : 1;
    unsigned char StopProcessing : 1;
    unsigned char StopImmediately : 1;
    unsigned char Removed : 1;
};
class StatusEventVTable_142217fa0 : public Event
{
public:
    StatusEventVTable_142217fa0(InstanceTraits::Traits& t) : Event(t) { vtbl = &DAT_142ed33a0; }
};
class StatusEvent : public StatusEventVTable_142217fa0
{
public:
    StatusEvent(InstanceTraits::Traits& t);
    ASString Code;  // +0x60
    ASString Level; // +0x68
};

StatusEvent::StatusEvent(InstanceTraits::Traits& t)
    : StatusEventVTable_142217fa0(t)
    , Code(&GetVM().GetStringManager().EmptyStringNode)
    , Level(&GetVM().GetStringManager().EmptyStringNode)
{
}
}
}

} } }
}   // namespace f4m_142217fa0
