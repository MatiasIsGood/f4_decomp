// src/f4staging/f4blk_142260000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142264080
namespace f4m_142264080 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1422640a0(void*, Object*);

void* FUN_142264080(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_1422640a0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142264080

// @f4 0x1422641f0
namespace f4m_1422641f0 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_text { class TextSnapshot; } } 

struct StringConst { char d[8]; };
extern StringConst DAT_142edec78;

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
    SPtr<fl_text::TextSnapshot> textSnapshotGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_text::TextSnapshot> Stage::textSnapshotGet()
{
    SPtr<fl_text::TextSnapshot> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &DAT_142edec78);
    return result;
}

}}

}}}
}   // namespace f4m_1422641f0

// @f4 0x142264230
namespace f4m_142264230 {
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
namespace fl_text { class TextSnapshot; }
namespace fl_display {

class Stage
{
public:
    void textSnapshotGet(SPtr<fl_text::TextSnapshot>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::textSnapshotGet() is not implemented"
void Stage::textSnapshotGet(SPtr<fl_text::TextSnapshot>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::textSnapshotGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142264230

// @f4 0x142264600
namespace f4m_142264600 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x110];
    Object3* m110; // +0x110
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
    virtual int vf10(void*);
};

struct Object4
{
    int m0; // +0x0
};


void FUN_142264600(Object* apArg1, Object4* apArg2)
{
    apArg2->m0 = apArg1->m60->m110->vf10(apArg2);
}
}   // namespace f4m_142264600

// @f4 0x142264630
namespace f4m_142264630 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_TrackAsMenu = 0x4000 };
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
    void trackAsMenuGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "trackAsMenu" (property getter of the ActionScript class flash.display.MovieClip)
void MovieClip::trackAsMenuGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_TrackAsMenu) != 0;
}

}
}
}
}
}
}   // namespace f4m_142264630

// @f4 0x142264650
namespace f4m_142264650 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_TrackAsMenu = 0x4000 };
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
    void trackAsMenuGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "trackAsMenu" (property getter of the ActionScript class flash.display.SimpleButton)
void SimpleButton::trackAsMenuGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_TrackAsMenu) != 0;
}

}
}
}
}
}
}   // namespace f4m_142264650

// @f4 0x142264670
namespace f4m_142264670 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142264670;
struct Object2_142264670;

struct Object_142264670
{
    uint8_t pad0[0x60];
    Object2_142264670* m60; // +0x60
};

struct Object2_142264670
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* FUN_142264670(Object_142264670* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mb8 |= 0x4000;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mb8 &= -0x4001;
    return value2;
}
}   // namespace f4m_142264670

// @f4 0x142264690
namespace f4m_142264690 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142264690;
struct Object2_142264690;

struct Object_142264690
{
    uint8_t pad0[0x60];
    Object2_142264690* m60; // +0x60
};

struct Object2_142264690
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* FUN_142264690(Object_142264690* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mb8 |= 0x4000;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mb8 &= -0x4001;
    return value2;
}
}   // namespace f4m_142264690

// @f4 0x1422646b0
namespace f4m_1422646b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1422646d0(void*, Object*);

void* FUN_1422646b0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_1422646d0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1422646b0

// @f4 0x1422649a0
namespace f4m_1422649a0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances { namespace fl_display { class Loader; } }
class MovieRoot
{
public:
    void UnloadMovie(Instances::fl_display::Loader* loader, bool stop, bool collectGarbage);
};

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8;
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Loader
{
public:
    void unload(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "unload" (method of the ActionScript class flash.display.Loader)
void Loader::unload(const Value&)
{
    pTraits->pVM->pMovieRoot->UnloadMovie(this, false, false);
}

}
}
}
}
}
}   // namespace f4m_1422649a0

// @f4 0x1422649c0
namespace f4m_1422649c0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances { namespace fl_display { class Loader; } }
class MovieRoot
{
public:
    void UnloadMovie(Instances::fl_display::Loader* loader, bool stop, bool collectGarbage);
};

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8;
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Loader
{
public:
    void unloadAndStop(const Value& result, bool collectGarbage);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "unloadAndStop" (method of the ActionScript class flash.display.Loader)
void Loader::unloadAndStop(const Value&, bool collectGarbage)
{
    pTraits->pVM->pMovieRoot->UnloadMovie(this, true, collectGarbage);
}

}
}
}
}
}
}   // namespace f4m_1422649c0

// @f4 0x1422649f0
namespace f4m_1422649f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1422649f0()
{
}
}   // namespace f4m_1422649f0

// @f4 0x142264a00
namespace f4m_142264a00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142264a20(void*, Object*);

void* FUN_142264a00(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142264a20(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142264a00

// @f4 0x142264a20
namespace f4m_142264a20 {
struct RefCounted_142264a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;  
};

struct Holder_142264a20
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    RefCounted_142264a20* target;  
};

void FUN_1420c6790(RefCounted_142264a20* object);

void FUN_142264a20(Holder_142264a20* holder, RefCounted_142264a20** source)
{
    RefCounted_142264a20** slot = &holder->target;
    if (slot != source)
    {
        RefCounted_142264a20* previous = *slot;
        if (previous != 0)
        {
            uint32_t flags = previous->flags + 1;
            previous->flags = flags & 0x8fbfffff;
        }

        RefCounted_142264a20* incoming = *source;
        if (incoming != 0)
        {
            if (((uintptr_t)incoming) & 1)
            {
                *source = (RefCounted_142264a20*)((uintptr_t)incoming - 1);
            }
            else
            {
                uint32_t flags = incoming->flags;
                if ((flags & 0x3fffff) != 0)
                {
                    incoming->flags = flags - 1;
                    FUN_1420c6790(incoming);
                }
            }
        }

        *source = *slot;
    }
}
}   // namespace f4m_142264a20

// @f4 0x142264aa0
namespace f4m_142264aa0 {
// void Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::upStateSet(const Value& result, DisplayObject* value)
// src: PC_PDB_2019 0x142264aa0
namespace Scaleform { namespace GFx {

class DisplayObject
{
public:
    char pad[0x6d];
    unsigned char AvmObjOffset;
};

namespace AS3 {

class Value;

class AvmButton
{
public:
    void SetUpStateObject(GFx::DisplayObject* ch);
};

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p);
    T* pObject;
};

namespace Instances { namespace fl_display {

class DisplayObject
{
public:
    char pad[0x60];
    GFx::DisplayObject* pDispObj;
    char pad2[8];
};

class SimpleButton : public DisplayObject
{
public:
    char pad3[8];
    SPtr<DisplayObject> OverStateObject;
    SPtr<DisplayObject> UpStateObject;
    SPtr<DisplayObject> DownStateObject;
    SPtr<DisplayObject> HitTestStateObject;

    AvmButton* GetAvmButton() const
    {
        GFx::DisplayObject* d = pDispObj;
        if (d == 0)
            return 0;
        return (AvmButton*)((unsigned int*)d + d->AvmObjOffset);
    }
    void upStateSet(const Value& result, DisplayObject* value);
};

// src: PC_PDB_2019 0x142264aa0
void SimpleButton::upStateSet(const Value& result, DisplayObject* value)
{
    GFx::DisplayObject* ch = value->pDispObj;
    GetAvmButton()->SetUpStateObject(ch);
    UpStateObject.SetPtr(value);
}

}}}}}
}   // namespace f4m_142264aa0

// @f4 0x142264bc0
namespace f4m_142264bc0 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum
    {
        Flag_UseHandCursor = 0x200,
        Flag_UseHandCursorDefined = 0x400   // the property was set by the program
    };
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
    void useHandCursorGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "useHandCursor" (property getter of the ActionScript class flash.display.SimpleButton)
void SimpleButton::useHandCursorGet(bool& result)
{
    const unsigned int definedAndTrue = DisplayObjectBase::Flag_UseHandCursor | DisplayObjectBase::Flag_UseHandCursorDefined;
    result = (pDispObj->flags & definedAndTrue) == definedAndTrue;
}

}
}
}
}
}
}   // namespace f4m_142264bc0

// @f4 0x142264be0
namespace f4m_142264be0 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum
    {
        Flag_UseHandCursor = 0x200,
        Flag_UseHandCursorDefined = 0x400   // the property was set by the program
    };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class Sprite
{
public:
    void useHandCursorGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "useHandCursor" (property getter of the ActionScript class flash.display.Sprite)
void Sprite::useHandCursorGet(bool& result)
{
    const unsigned int definedAndTrue = DisplayObjectBase::Flag_UseHandCursor | DisplayObjectBase::Flag_UseHandCursorDefined;
    result = (pDispObj->flags & definedAndTrue) == definedAndTrue;
}

}
}
}
}
}
}   // namespace f4m_142264be0

// @f4 0x142264c00
namespace f4m_142264c00 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142264c00;
struct Object2_142264c00;

struct Object_142264c00
{
    uint8_t pad0[0x60];
    Object2_142264c00* m60; // +0x60
};

struct Object2_142264c00
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* FUN_142264c00(Object_142264c00* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mb8 |= 0x600;
        return value;
    }
    Object2_142264c00* value2 = apArg1->m60;
    apArg1->m60->mb8 &= -0x201;
    value2->mb8 |= 0x400;
    return value2;
}
}   // namespace f4m_142264c00

// @f4 0x142264c30
namespace f4m_142264c30 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142264c30;
struct Object2_142264c30;

struct Object_142264c30
{
    uint8_t pad0[0x60];
    Object2_142264c30* m60; // +0x60
};

struct Object2_142264c30
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* FUN_142264c30(Object_142264c30* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mb8 |= 0x600;
        return value;
    }
    Object2_142264c30* value2 = apArg1->m60;
    apArg1->m60->mb8 &= -0x201;
    value2->mb8 |= 0x400;
    return value2;
}
}   // namespace f4m_142264c30

// @f4 0x142264c60
namespace f4m_142264c60 {
struct Object;
struct Object2;
struct Object3;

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
    virtual unsigned char vf59(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};


void FUN_142264c60(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m60->vf59(apArg2);
}
}   // namespace f4m_142264c60

// @f4 0x142264c80
namespace f4m_142264c80 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C(); virtual void unkSlot1D(); virtual void unkSlot1E(); virtual void unkSlot1F();
    virtual void unkSlot20(); virtual void unkSlot21(); virtual void unkSlot22(); virtual void unkSlot23();
    virtual void unkSlot24(); virtual void unkSlot25(); virtual void unkSlot26(); virtual void unkSlot27();
    virtual void unkSlot28(); virtual void unkSlot29(); virtual void unkSlot2A(); virtual void unkSlot2B();
    virtual void unkSlot2C(); virtual void unkSlot2D(); virtual void unkSlot2E(); virtual void unkSlot2F();
    virtual void unkSlot30(); virtual void unkSlot31(); virtual void unkSlot32(); virtual void unkSlot33();
    virtual void unkSlot34(); virtual void unkSlot35(); virtual void unkSlot36(); virtual void unkSlot37();
    virtual void unkSlot38(); virtual void unkSlot39();
    virtual void SetVisible(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void visibleSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "visible" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::visibleSet(const Value&, bool value)
{
    pDispObj->SetVisible(value);
}

}
}
}
}
}
}   // namespace f4m_142264c80

// @f4 0x142264ca0
namespace f4m_142264ca0 {
struct Object_142264ca0 {
    uint8_t unk00[0x40];
    void* field40;   
    void* field48;   
};

void FUN_142254070(void* obj, int mode);
void FUN_142253fe0(void* obj, float value);

void FUN_142264ca0(Object_142264ca0* self, float a, float b, float c)
{
    FUN_142254070(self->field40, 5);
    FUN_142253fe0(self->field48, b);
    FUN_142253fe0(self->field48, c);
}
}   // namespace f4m_142264ca0

// @f4 0x142264cf0
namespace f4m_142264cf0 {
struct Object_142264cf0 {
    uint8_t unk00[0x40];
    void* field40;
    void* field48;
};

void FUN_142254070(void* target, int mode);
void FUN_142253fe0(void* target, float value);

void FUN_142264cf0(Object_142264cf0* self, float a, float b, float c)
{
    FUN_142254070(self->field40, 4);
    FUN_142253fe0(self->field48, b);
    FUN_142253fe0(self->field48, c);
}
}   // namespace f4m_142264cf0

// @f4 0x142264db0
namespace f4m_142264db0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual double unknown170();
};

}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
};

}
}
}
}
}

void FUN_142264db0(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* const object, double& result)
{
    result = object->pDispObj->unknown170();
}
}   // namespace f4m_142264db0

// @f4 0x142264dd0
namespace f4m_142264dd0 {
void FUN_14210ecb0(void*);

struct ZeroSlot
{
    volatile int value; // +0x0
};

void FUN_142264dd0(void* owner, int* result)
{
    void* content = *(void**)((uint8_t*)owner + 0x60);
    ZeroSlot slot;
    slot.value = 0;
    int* out = result;
    if (content != 0)
    {
        void* loader = *(void**)((uint8_t*)content + 0x60);
        if (loader != 0)
        {
            *(int*)((uint8_t*)loader + 8) = *(int*)((uint8_t*)loader + 8) + 1;
        }
        content = *(void**)((uint8_t*)content + 0x60);
        if (content != 0)
        {
            FUN_14210ecb0(content);
        }
        void* vtable = *(void**)content;
        void* obj = ((void*(*)(void*))(*(void**)((uint8_t*)vtable + 0x210)))(content);
        *out = (int)(((float(*)(void*))(*(void**)((uint8_t*)(*(void**)obj) + 0x30)))(obj));
        return;
    }
    *result = 0;
}
}   // namespace f4m_142264dd0

// @f4 0x142264ec0
namespace f4m_142264ec0 {
struct Object_142264ec0;
struct Operations_142264ec0
{
    void* preceding[45];
    void (*set)(Object_142264ec0*, double);
};
struct Object_142264ec0 { Operations_142264ec0* operations; };
struct Binding_142264ec0 { unsigned char unknown[0x60]; Object_142264ec0* target; };

void FUN_142264ec0(Binding_142264ec0* self, void*, double value)
{
    Object_142264ec0* target = self->target;
    target->operations->set(target, value);
}
}   // namespace f4m_142264ec0

// @f4 0x142264ee0
namespace f4m_142264ee0 {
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
    void widthSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::widthSet() is not implemented"
void Stage::widthSet(const Value&, double)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::widthSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142264ee0

// @f4 0x142264f10
namespace f4m_142264f10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14222d200();

void FUN_142264f10(void)
{
    FUN_14222d200();
    return;
}
}   // namespace f4m_142264f10

// @f4 0x142264f20
namespace f4m_142264f20 {
struct RefCounted_142260a90;

struct RefCounted_142264f20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;          
};

struct Owner_142264f20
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
    RefCounted_142264f20* target;  
};
void FUN_1421aca00(RefCounted_142260a90*);

void FUN_142264f20(Owner_142264f20* owner, RefCounted_142264f20** slot)
{
    RefCounted_142264f20* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_142264f20* previous = *slot;
    if (--previous->refCount == 0)
        FUN_1421aca00((RefCounted_142260a90*)previous);

    *slot = incoming;
}
}   // namespace f4m_142264f20

// @f4 0x142264f60
namespace f4m_142264f60 {
struct RefCounted_142264f20;

struct RefCountedName_142264f60
{
    const char* name;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct ObjectHolder_142264f60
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* unk80;
};

struct Manager_142264f60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ObjectHolder_142264f60* holder;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    RefCountedName_142264f60* current;
};

struct LookupResult_142264f60
{
    void* unk00;
    RefCountedName_142264f60* result;
};
void FUN_1421aca00(RefCounted_142264f20*);
struct ErrorHolder_142262160;
struct ManagerChild_142262160;
void* FUN_14205fb80(ErrorHolder_142262160*, int, ManagerChild_142262160*);
void FUN_1420d83e0(void* arg, void* value);

void FUN_142264f60(Manager_142264f60* manager, void* unused, RefCountedName_142264f60** objectOut)
{
    RefCountedName_142264f60* object = *objectOut;
    const char* name = object->name;

    if (strcmp(name, "evenOdd") == 0 || strcmp(name, "nonZero") == 0)
    {
        ++object->refCount;
        RefCountedName_142264f60* previous = manager->current;
        if (--previous->refCount == 0)
            FUN_1421aca00((RefCounted_142264f20*)previous);
        manager->current = object;
        return;
    }

    LookupResult_142264f60 result;
    void* arg = manager->holder->unk80;
    void* value = FUN_14205fb80(reinterpret_cast<ErrorHolder_142262160*>(&result), 0x7df, reinterpret_cast<ManagerChild_142262160*>(arg));
    FUN_1420d83e0(arg, value);
    RefCountedName_142264f60* released = result.result;
    if (--released->refCount == 0)
        FUN_1421aca00((RefCounted_142264f20*)released);
}
}   // namespace f4m_142264f60
