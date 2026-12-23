// src/f4staging/f4blk_142220000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14222d090
namespace f4m_14222d090 {
struct Record_14222d090
{
    unsigned char unknown[0xa8];
    unsigned value;
};

void FUN_14222d090(const Record_14222d090* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_14222d090

// @f4 0x14222d0a0
namespace f4m_14222d0a0 {
struct Record_14222d0a0
{
    unsigned char unknown[0xa8];
    unsigned value;
};

void FUN_14222d0a0(Record_14222d0a0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_14222d0a0

// @f4 0x14222d0b0
namespace f4m_14222d0b0 {
struct RefCounted_14222d0b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_14222d0b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted_14222d0b0* target;   
};

void FUN_1421aca00(RefCounted_14222d0b0* object);

void FUN_14222d0b0(Owner_14222d0b0* owner, RefCounted_14222d0b0** slot)
{
    RefCounted_14222d0b0* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_14222d0b0* previous = *slot;
    if (--previous->refCount == 0)
        FUN_1421aca00(previous);

    *slot = incoming;
}
}   // namespace f4m_14222d0b0

// @f4 0x14222d0f0
namespace f4m_14222d0f0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class GestureEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::GestureEvent::updateAfterEvent() is not implemented"
void GestureEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::GestureEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14222d0f0

// @f4 0x14222d120
namespace f4m_14222d120 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method KeyboardEvent::updateAfterEvent() is not implemented"
void KeyboardEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method KeyboardEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14222d120

// @f4 0x14222d150
namespace f4m_14222d150 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method MouseEvent::updateAfterEvent() is not implemented"
void MouseEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method MouseEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14222d150

// @f4 0x14222d180
namespace f4m_14222d180 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class TimerEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method TimerEvent::updateAfterEvent() is not implemented"
void TimerEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method TimerEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14222d180

// @f4 0x14222d1b0
namespace f4m_14222d1b0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class TouchEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::TouchEvent::updateAfterEvent() is not implemented"
void TouchEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::TouchEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14222d1b0

// @f4 0x14222d1e0
namespace f4m_14222d1e0 {
struct Record_14222d1e0
{
    unsigned char unknown[0x80];
    unsigned __int64 value;
};

void FUN_14222d1e0(const Record_14222d1e0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_14222d1e0

// @f4 0x14222d1f0
namespace f4m_14222d1f0 {
struct Source_14222d1f0 { unsigned char unknown[0x10]; uint64_t value; };
struct Target_14222d1f0 { unsigned char unknown[0x80]; uint64_t value; };

void FUN_14222d1f0(Target_14222d1f0* target, const Source_14222d1f0* source)
{
    target->value = source->value;
}
}   // namespace f4m_14222d1f0

// @f4 0x14222d770
namespace f4m_14222d770 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo DAT_142ed5030;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void FUN_142166e80(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* FUN_142166ee0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142edcf40[];
extern const void* const DAT_142edcfa0[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class GraphicsPathCommand : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        FUN_142166e80(this, vm, info);
    }
};
}

namespace fl_display
{
class GraphicsPathCommand : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    GraphicsPathCommand(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142edcf40;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class GraphicsPathCommandClass : public Class
{
public:
    __declspec(nothrow) explicit GraphicsPathCommandClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142edcfa0;
        f0 = 6;
        f1 = 3;
        f2 = 2;
        f3 = 1;
        f4 = 0;
        f5 = 5;
        f6 = 4;
    }

private:
    unsigned int f0;
    unsigned int f1;
    unsigned int f2;
    unsigned int f3;
    unsigned int f4;
    unsigned int f5;
    unsigned int f6;
};
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14222d770
Pickable<Traits> GraphicsPathCommand::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(GraphicsPathCommand), 0)) GraphicsPathCommand(vm, DAT_142ed5030));
    InstanceTraits::fl_display::GraphicsPathCommand* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::GraphicsPathCommand), 0))
            InstanceTraits::fl_display::GraphicsPathCommand;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? FUN_142166ee0(instance, vm, DAT_142ed5030) : instance);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(GraphicsPathCommandClass), 0)) GraphicsPathCommandClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14222d770

// @f4 0x14222ddb0
namespace f4m_14222ddb0 {
struct MemoryHeap_14222ddb0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_14222ddb0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14222ddb0 {
    uint8_t unk00[0x30];
    MemoryHeap_14222ddb0* heap;
};

struct ClassTraitsObj_14222ddb0 {
    void* vtbl;
};

struct InstanceTraitsObj_14222ddb0 {
    void* vtbl;
};

struct ClassObj_14222ddb0 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits_14222ddb0 {
    ClassTraitsObj_14222ddb0* pV;
    PickableClassTraits_14222ddb0(ClassTraitsObj_14222ddb0* p) : pV(p) {}
};

extern "C" {
extern uint8_t DAT_142ed55f0;
extern uint8_t DAT_142edeea0;
extern uint8_t DAT_142edef00;
void FUN_142166e80(ClassTraitsObj_14222ddb0* self, VM_14222ddb0& vm, const void* ci);
InstanceTraitsObj_14222ddb0* FUN_142166ee0(void* mem, VM_14222ddb0& vm, const void* ci);
void FUN_1420cfe40(ClassTraitsObj_14222ddb0* ct, InstanceTraitsObj_14222ddb0* it);
void FUN_14205f840(ClassObj_14222ddb0* self, ClassTraitsObj_14222ddb0& ct);
}

// src: PC_PDB_2019 0x14222ddb0
PickableClassTraits_14222ddb0 MakeClassTraits_14222ddb0(VM_14222ddb0& vm) {
    MemoryHeap_14222ddb0* heap = vm.heap;
    ClassTraitsObj_14222ddb0* ct = (ClassTraitsObj_14222ddb0*)heap->Alloc(0xd0, 0);
    if (ct) {
        FUN_142166e80(ct, vm, &DAT_142ed55f0);
        ct->vtbl = &DAT_142edeea0;
    } else {
        ct = 0;
    }
    PickableClassTraits_14222ddb0 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_14222ddb0* it = 0;
    if (itMem) {
        it = FUN_142166ee0(itMem, vm, &DAT_142ed55f0);
    }
    FUN_1420cfe40(result.pV, it);
    ClassObj_14222ddb0* cls = (ClassObj_14222ddb0*)heap->Alloc(0x68, 0);
    if (cls) {
        FUN_14205f840(cls, *result.pV);
        cls->vtbl = &DAT_142edef00;
        cls->s0 = "fullScreen";
        cls->s1 = "fullScreenInteractive";
        cls->s2 = "normal";
    }
    return result;
}
}   // namespace f4m_14222ddb0

// @f4 0x14222df30
namespace f4m_14222df30 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580b18;
extern void (*DAT_146580b10)(uint64_t, void*, Object*, void*);

void FUN_14222df30(int32_t first, void* second, Object* object, void* value)
{
    DAT_146580b10(DAT_146580b18 + object->unknown010, value, object, value);
}
}   // namespace f4m_14222df30
