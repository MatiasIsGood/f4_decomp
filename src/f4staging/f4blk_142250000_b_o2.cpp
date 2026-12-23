// src/f4staging/f4blk_142250000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14225b030
namespace f4m_14225b030 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_Enabled = 0x10 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class MovieClip
{
public:
    void enabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "enabled" (property getter of the ActionScript class flash.display.MovieClip)
void MovieClip::enabledGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_Enabled) != 0;
}

}
}
}
}
}
}   // namespace f4m_14225b030

// @f4 0x14225b050
namespace f4m_14225b050 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_Enabled = 0x10 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class SimpleButton
{
public:
    void enabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "enabled" (property getter of the ActionScript class flash.display.SimpleButton)
void SimpleButton::enabledGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_Enabled) != 0;
}

}
}
}
}
}
}   // namespace f4m_14225b050

// @f4 0x14225b070
namespace f4m_14225b070 {
struct Flags_14225b070 { unsigned char unknown[0xb8]; unsigned bits; };
struct Owner_14225b070 { unsigned char unknown[0x60]; Flags_14225b070* flags; };

void FUN_14225b070(Owner_14225b070* self, void*, bool enabled)
{
    if (enabled)
        self->flags->bits |= 0x10u;
    else
        self->flags->bits &= ~0x10u;
}
}   // namespace f4m_14225b070

// @f4 0x14225b090
namespace f4m_14225b090 {
struct Flags_14225b090 { unsigned char unknown[0xb8]; unsigned bits; };
struct Owner_14225b090 { unsigned char unknown[0x60]; Flags_14225b090* flags; };

void FUN_14225b090(Owner_14225b090* self, void*, bool enabled)
{
    if (enabled)
        self->flags->bits |= 0x10u;
    else
        self->flags->bits &= ~0x10u;
}
}   // namespace f4m_14225b090

// @f4 0x14225b0b0
namespace f4m_14225b0b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    void* m48; // +0x48
};

void FUN_1421e71b0(void*);
void FUN_1421e84a0(void*);
void FUN_1422658b0(void*, unsigned char);
void FUN_142266990(void*);

void FUN_14225b0b0(Object* apArg1)
{
    FUN_1421e84a0(apArg1->m48);
    FUN_1421e71b0(apArg1->m48);
    FUN_1422658b0(apArg1->m40, 1);
    FUN_142266990(apArg1->m40);
}
}   // namespace f4m_14225b0b0

// @f4 0x14225b210
namespace f4m_14225b210 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225b230(void*, Object*);

void* FUN_14225b210(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225b230(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225b210

// @f4 0x14225b6b0
namespace f4m_14225b6b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj28
{
    int m0;
    int m4;
    Object3* m8;
};

void* FUN_14205fb80(void*, int, void*);
void FUN_1420d83e0(void*, void*);
void FUN_1421aca00(void*);
void* FUN_14225c840(void*, void*);
void FUN_1422d9910(void*, void*, void*);

void FUN_14225b6b0(Object* apArg1, void* apArg2, int apArg3, int apArg4, int apArg5)
{
    StackObj28 tmp;
    unsigned int tmp2;
    void* result = FUN_14225c840(apArg1, apArg1);
    if (result == 0)
    {
        void* value2 = (&apArg1->m28->m80)[0];
        void* result2 = FUN_14205fb80(&tmp, 0x7df, value2);
        FUN_1420d83e0(value2, result2);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            FUN_1421aca00(node);
        }
        return;
    }
    tmp.m0 = apArg3;
    tmp.m4 = apArg4;
    tmp2 = apArg5;
    FUN_1422d9910(result, &tmp, &tmp2);
}
}   // namespace f4m_14225b6b0

// @f4 0x14225b750
namespace f4m_14225b750 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225b770(void*, Object*);

void* FUN_14225b750(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225b770(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225b750

// @f4 0x14225b8a0
namespace f4m_14225b8a0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kObject = 12
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* V1;
            void* V2;
        } VS;

        VU(bool v) : VBool(v) {}
        VU(void* v) : VObj(v) {}
    };

    void ReleaseInternal();

private:
    void ReleaseWeakRef();

public:
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsWeakRef() const
    {
        return ((Flags >> 9) & 1) != 0;
    }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    void SetKind(KindType k)
    {
        Flags = (Flags & ~0x1Fu) | static_cast<unsigned long>(k);
    }

    void SetBool(bool v)
    {
        Release();
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNull()
    {
        Release();
        SetKind(kObject);
        value = VU(static_cast<void*>(nullptr));
    }

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

inline void Value::ReleaseInternal()
{
    FUN_1420c6890(this);
}

namespace Instances
{
namespace fl_display
{

struct InteractiveObjectImpl
{
    uint8_t aPad00[0xB8];
    uint32_t uiFlags;
};

class InteractiveObject
{
public:
    uint8_t aPad00[0x60];
    InteractiveObjectImpl* pDispObj;

    void focusRectGet(Value& result);
};

// src: PC_PDB_2019 0x14225b8a0
void InteractiveObject::focusRectGet(Value& result)
{
    if ((pDispObj->uiFlags & 0x60) != 0)
    {
        result.SetBool((pDispObj->uiFlags & 0x60) == 0x60);
    }
    else
    {
        result.SetNull();
    }
}

}
}
}
}
}
}   // namespace f4m_14225b8a0

// @f4 0x14225b950
namespace f4m_14225b950 {
struct Target_14225b950
{
    uint8_t unk00[0xb8];
    uint32_t flags;   
};

struct Owner_14225b950
{
    uint8_t unk00[0x60];
    Target_14225b950* target;   
};

bool FUN_142086f10(void* source);

void FUN_14225b950(Owner_14225b950* owner, void* unused, uint8_t* source)
{
    if ((*source & 0x1f) != 0)
    {
        Target_14225b950* target = owner->target;
        if (FUN_142086f10(source))
        {
            target->flags |= 0x180;
        }
        else
        {
            target->flags &= 0xffffff7f;
            target->flags |= 0x100;
        }
    }
    else
    {
        owner->target->flags &= 0xffffff9f;
    }
}
}   // namespace f4m_14225b950

// @f4 0x14225b9c0
namespace f4m_14225b9c0 {
// Scaleform::GFx::AS3::Instances::fl_display::Stage::focusSet
// src: PC_PDB_2019 0x14225b9c0

class MemoryManager_14225b9c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

struct RefObject_14225b9c0 {
    uint64_t unk00;
    int32_t refCount;
    uint32_t unk0c;
};

struct RefBase_14225b9c0 {
    uint64_t unk00;
    int32_t refCount;
};

struct RefCounted_14225b9c0 {
    uint64_t unk00;
    int32_t refCount;
    uint32_t unk0c;
};

struct Handle_14225b9c0 {
    int32_t refCount;
    uint32_t unk04;
    union {
        RefObject_14225b9c0* object;
        RefObject_14225b9c0* target;
    };
};

struct FocusSlot_14225b9c0 {
    Handle_14225b9c0* handle;
    uint8_t pad[0x58];
};

struct Table_14225b9c0 {
    uint8_t pad0[0x2978];
    FocusSlot_14225b9c0 slots[15];
    uint8_t pad1[0x3c];
    uint8_t index;
};

struct ObjectC_14225b9c0 {
    uint8_t unk00[0x10];
    Table_14225b9c0* table;
};

struct ObjectB_14225b9c0 {
    uint8_t unk00[0x2d0];
    ObjectC_14225b9c0* ptr2d0;
};

struct ObjectA_14225b9c0 {
    uint8_t unk00[0x80];
    ObjectB_14225b9c0* ptr80;
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
};

namespace Instances {
namespace fl_display {

class InteractiveObject {
public:
    uint8_t unk00[0x60];
    RefObject_14225b9c0* focusObject;
};

class Stage {
public:
    void focusSet(const Value& result, InteractiveObject* value);

private:
    uint8_t unk00[0x28];
    ObjectA_14225b9c0* objectA;
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern MemoryManager_14225b9c0* DAT_146577eb0;

void FUN_14210ecb0(RefObject_14225b9c0* object);
void FUN_142109590(Table_14225b9c0* table, RefObject_14225b9c0* object, int arg, int flags);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

void Stage::focusSet(const Value& result, InteractiveObject* value)
{
    RefObject_14225b9c0* newObject = 0;
    ObjectB_14225b9c0* holder = objectA->ptr80;

    if (value != 0) {
        newObject = value->focusObject;
        if (newObject != 0)
            ++newObject->refCount;
    }

    Table_14225b9c0* table = holder->ptr2d0->table;
    RefObject_14225b9c0* oldObject = 0;

    uint64_t index = table->index;
    FocusSlot_14225b9c0* slot = &table->slots[index];
    Handle_14225b9c0* handle = slot->handle;

    if (handle != 0) {
        RefObject_14225b9c0* current = handle->object;
        if (current != 0) {
            oldObject = handle->target;
            int32_t count = current->refCount;
            if (count == 0) {
                oldObject = 0;
            } else {
                oldObject->refCount = ++count;
                int32_t* pBaseCount = &((RefBase_14225b9c0*)oldObject)->refCount;
                ++*pBaseCount;
                FUN_14210ecb0(oldObject);
            }
        } else {
            if (--handle->refCount == 0)
                DAT_146577eb0->unk60(handle);
            slot->handle = 0;
        }
    }

    if (oldObject != newObject)
        FUN_142109590(holder->ptr2d0->table, newObject, 0, 3);

    if (oldObject != 0)
        FUN_14210ecb0(oldObject);
    if (newObject != 0)
        FUN_14210ecb0(newObject);
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14225b9c0

// @f4 0x14225bab0
namespace f4m_14225bab0 {
// Same code as 0x1421a5df0 (matched). Original name unknown.

void FUN_14225bab0(char* self, unsigned long& result)
{
    result = *reinterpret_cast<unsigned long*>(self + 0x40);
}
}   // namespace f4m_14225bab0

// @f4 0x14225bb40
namespace f4m_14225bb40 {
struct InterfaceB_14225bb40 {
    virtual void unk00();   
    virtual void unk08();   
    virtual void unk10();   
    virtual void unk18();   
    virtual void unk20();   
    virtual void unk28();   
    virtual void unk30();   
    virtual void unk38();   
    virtual void unk40();   
    virtual float unk48();  
};

struct InterfaceA_14225bb40 {
    virtual void unk00();                    
    virtual InterfaceB_14225bb40* unk08();   
};

struct HolderD_14225bb40 {
    uint8_t unk00[0x10];                     
    InterfaceA_14225bb40* unk10;             
};

struct HolderC_14225bb40 {
    uint8_t unk00[0x2d0];                    
    HolderD_14225bb40* unk2d0;               
};

struct HolderB_14225bb40 {
    uint8_t unk00[0x80];                     
    HolderC_14225bb40* unk80;                
};

struct HolderA_14225bb40 {
    uint8_t unk00[0x28];                     
    HolderB_14225bb40* unk28;                
};

void FUN_14225bb40(HolderA_14225bb40* source, double* result)
{
    HolderB_14225bb40* b = source->unk28;
    HolderC_14225bb40* c = b->unk80;
    HolderD_14225bb40* d = c->unk2d0;
    InterfaceA_14225bb40* a = d->unk10;
    InterfaceB_14225bb40* iface = a->unk08();
    *result = (double)iface->unk48();
}
}   // namespace f4m_14225bb40

// @f4 0x14225bb80
namespace f4m_14225bb80 {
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
namespace fl_display {

class Stage
{
public:
    void frameRateSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::frameRateSet() is not implemented"
void Stage::frameRateSet(const Value&, double)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::frameRateSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225bb80

// @f4 0x14225bbb0
namespace f4m_14225bbb0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    Object3* m60; // +0x60
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual int vf111(Object2*);
};


void FUN_14225bbb0(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m60 == 0)
    {
        apArg2->m0 = 1;
        return;
    }
    apArg2->m0 = apArg1->m60->vf111(apArg2);
}
}   // namespace f4m_14225bbb0

// @f4 0x14225bbe0
namespace f4m_14225bbe0 {
namespace Scaleform {
typedef unsigned long UInt32;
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
namespace fl_display {

class Stage
{
public:
    void fullScreenHeightGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::fullScreenHeightGet() is not implemented"
void Stage::fullScreenHeightGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::fullScreenHeightGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225bbe0

// @f4 0x14225bc10
namespace f4m_14225bc10 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_geom { class Rectangle; } } 

struct StringConst { char d[8]; };
extern StringConst DAT_142ede910;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class Stage {
public:
    SPtr<fl_geom::Rectangle> fullScreenSourceRectGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_geom::Rectangle> Stage::fullScreenSourceRectGet()
{
    SPtr<fl_geom::Rectangle> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &DAT_142ede910);
    return result;
}

}}

}}}
}   // namespace f4m_14225bc10

// @f4 0x14225bc50
namespace f4m_14225bc50 {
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

template <class T> class SPtr;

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
namespace fl_geom { class Rectangle; }
namespace fl_display {

class Stage
{
public:
    void fullScreenSourceRectGet(SPtr<fl_geom::Rectangle>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::fullScreenSourceRectGet() is not implemented"
void Stage::fullScreenSourceRectGet(SPtr<fl_geom::Rectangle>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::fullScreenSourceRectGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225bc50

// @f4 0x14225bc80
namespace f4m_14225bc80 {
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
namespace fl_geom { class Rectangle; }
namespace fl_display {

class Stage
{
public:
    void fullScreenSourceRectSet(const Value& result, fl_geom::Rectangle* value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::fullScreenSourceRectSet() is not implemented"
void Stage::fullScreenSourceRectSet(const Value&, fl_geom::Rectangle*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::fullScreenSourceRectSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225bc80

// @f4 0x14225bcb0
namespace f4m_14225bcb0 {
namespace Scaleform {
typedef unsigned long UInt32;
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
namespace fl_display {

class Stage
{
public:
    void fullScreenWidthGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::fullScreenWidthGet() is not implemented"
void Stage::fullScreenWidthGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::fullScreenWidthGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225bcb0

// @f4 0x14225bce0
namespace f4m_14225bce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225bd00(void*, Object*);

void* FUN_14225bce0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225bd00(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225bce0
