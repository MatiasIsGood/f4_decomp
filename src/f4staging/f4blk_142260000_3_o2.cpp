// src/f4staging/f4blk_142260000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422630a0
namespace f4m_1422630a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_142262fb0();

void FUN_1422630a0(void)
{
    FUN_142262fb0();
    return;
}
}   // namespace f4m_1422630a0

// @f4 0x1422630b0
namespace f4m_1422630b0 {
namespace Scaleform { namespace GFx { class ASString; namespace AS3 {
class Stage { public: void SetOrientation(const ASString&); };
}}}
struct StageBinding { unsigned char unknown[0x60]; Scaleform::GFx::AS3::Stage* stage; };

void FUN_1422630b0(StageBinding* self, void*, const Scaleform::GFx::ASString& orientation)
{
    self->stage->SetOrientation(orientation);
}
}   // namespace f4m_1422630b0

// @f4 0x1422630c0
namespace f4m_1422630c0 {
struct RefCounted_142260a90 {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Temp_1422630c0 {
    uint64_t unk00;
    RefCounted_142260a90* object;
    uint64_t unk10;
};

struct Provider_1422630c0 {
    uint8_t unk00[0x80];
    void* creator;
};

struct Container_1422630c0 {
    uint8_t unk00[0x28];
    Provider_1422630c0* provider;
};

struct Found_1422630c0 {
    uint64_t unk00;
};

extern Found_1422630c0* FUN_14225c840(Container_1422630c0* container, void* context);
extern void FUN_1422dbc00(Found_1422630c0* found, uint32_t first, uint32_t second, uint32_t* value);
extern void* FUN_14205fb80(Temp_1422630c0* temp, uint32_t code, void* creator);
extern void FUN_1420d83e0(void* creator, void* result);
extern void FUN_1421aca00(RefCounted_142260a90* object);

// src: PC_PDB_2019 0x1422630c0
void FUN_1422630c0(Container_1422630c0* container, void* context, uint32_t first, uint32_t second, uint32_t value)
{
    Found_1422630c0* found = FUN_14225c840(container, container);
    if (found == 0) {
        void* creator = container->provider->creator;
        Temp_1422630c0 temp;
        void* result = FUN_14205fb80(&temp, 0x7df, creator);
        FUN_1420d83e0(creator, result);
        RefCounted_142260a90* object = temp.object;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
        return;
    }
    uint32_t localValue = value;
    FUN_1422dbc00(found, first, second, &localValue);
}
}   // namespace f4m_1422630c0

// @f4 0x142263490
namespace f4m_142263490 {
namespace Scaleform { namespace GFx { namespace AS3 {

// Where the VM reports messages; Output is the second virtual function.
class FlashUI {
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning, Output_Action };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* msg);
};

class VM {
public:
    FlashUI& GetUI() const { return *UI; }

    uint8_t unk00[0x20];
    FlashUI* UI;   // 20
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;   // 80
};

// A strong reference to a collected object.
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

namespace Instances {

namespace fl {
class Object {
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;   // 28
};
}

namespace fl_events {
class EventDispatcher : public fl::Object {
public:
    uint8_t unk30[0x28];
};
}

namespace fl_display {

class DisplayObject;
class Loader;

// src: PC_PDB_2019
class LoaderInfo : public fl_events::EventDispatcher {
public:
    SPtr<fl_events::EventDispatcher> sharedEventsGet();

    unsigned long BytesLoaded;   // 58
    unsigned long BytesTotal;    // 5C
    void* Content;               // 60
    void* pLoader;               // 68
    void* AppDomain;             // 70
};

} }   // namespace Instances::fl_display

} } }   // namespace Scaleform::GFx::AS3

extern const char DAT_142edd998[];   // the "not implemented" warning for this getter

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

// src: PC_PDB_2019 0x142263490
SPtr<fl_events::EventDispatcher> LoaderInfo::sharedEventsGet()
{
    SPtr<fl_events::EventDispatcher> result;
    GetVM().GetUI().Output(FlashUI::Output_Warning, DAT_142edd998);
    return result;
}

} } } } }
}   // namespace f4m_142263490

// @f4 0x1422634d0
namespace f4m_1422634d0 {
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
namespace fl_events { class EventDispatcher; }
namespace fl_display {

class LoaderInfo
{
public:
    void sharedEventsGet(SPtr<fl_events::EventDispatcher>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::sharedEventsGet() is not implemented"
void LoaderInfo::sharedEventsGet(SPtr<fl_events::EventDispatcher>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::sharedEventsGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422634d0

// @f4 0x142263500
namespace f4m_142263500 {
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
    void showDefaultContextMenuGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::showDefaultContextMenuGet() is not implemented"
void Stage::showDefaultContextMenuGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::showDefaultContextMenuGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263500

// @f4 0x142263530
namespace f4m_142263530 {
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
    void showDefaultContextMenuSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::showDefaultContextMenuSet() is not implemented"
void Stage::showDefaultContextMenuSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::showDefaultContextMenuSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263530

// @f4 0x142263560
namespace f4m_142263560 {
struct Record_142263560
{
    unsigned char unknown[0x7c];
    unsigned char value;
};

void FUN_142263560(const Record_142263560* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142263560

// @f4 0x142263570
namespace f4m_142263570 {
namespace Scaleform { namespace Render { class TreeNode; } namespace GFx { namespace AS3 {
class AvmBitmap { public: Render::TreeNode* RecreateRenderNode() const; };
}}}
struct BitmapBinding { unsigned char unknown[0x60]; Scaleform::GFx::AS3::AvmBitmap* bitmap; unsigned char gap[0x14]; bool enabled; };

void FUN_142263570(BitmapBinding* self, void*, bool enabled)
{
    self->enabled = enabled;
    if (self->bitmap)
        self->bitmap->RecreateRenderNode();
}
}   // namespace f4m_142263570

// @f4 0x142263590
namespace f4m_142263590 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_media { class SoundTransform; } } 

struct StringConst { char d[8]; };
extern StringConst DAT_142ede510;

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

class SimpleButton {
public:
    SPtr<fl_media::SoundTransform> soundTransformGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_media::SoundTransform> SimpleButton::soundTransformGet()
{
    SPtr<fl_media::SoundTransform> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &DAT_142ede510);
    return result;
}

}}

}}}
}   // namespace f4m_142263590

// @f4 0x1422635d0
namespace f4m_1422635d0 {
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
namespace fl_media { class SoundTransform; }
namespace fl_display {

class SimpleButton
{
public:
    void soundTransformGet(SPtr<fl_media::SoundTransform>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method SimpleButton::soundTransformGet() is not implemented"
void SimpleButton::soundTransformGet(SPtr<fl_media::SoundTransform>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method SimpleButton::soundTransformGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422635d0

// @f4 0x142263600
namespace f4m_142263600 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_media { class SoundTransform; } } 

struct StringConst { char d[8]; };
extern StringConst DAT_142ede6d8;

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

class Sprite {
public:
    SPtr<fl_media::SoundTransform> soundTransformGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_media::SoundTransform> Sprite::soundTransformGet()
{
    SPtr<fl_media::SoundTransform> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &DAT_142ede6d8);
    return result;
}

}}

}}}
}   // namespace f4m_142263600

// @f4 0x142263640
namespace f4m_142263640 {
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
namespace fl_media { class SoundTransform; }
namespace fl_display {

class Sprite
{
public:
    void soundTransformGet(SPtr<fl_media::SoundTransform>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Sprite::soundTransformGet() is not implemented"
void Sprite::soundTransformGet(SPtr<fl_media::SoundTransform>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Sprite::soundTransformGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263640

// @f4 0x142263670
namespace f4m_142263670 {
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
namespace fl_media { class SoundTransform; }
namespace fl_display {

class SimpleButton
{
public:
    void soundTransformSet(const Value& result, fl_media::SoundTransform* value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method SimpleButton::soundTransformSet() is not implemented"
void SimpleButton::soundTransformSet(const Value&, fl_media::SoundTransform*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method SimpleButton::soundTransformSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263670

// @f4 0x1422636a0
namespace f4m_1422636a0 {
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
namespace fl_media { class SoundTransform; }
namespace fl_display {

class Sprite
{
public:
    void soundTransformSet(const Value& result, fl_media::SoundTransform* value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Sprite::soundTransformSet() is not implemented"
void Sprite::soundTransformSet(const Value&, fl_media::SoundTransform*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Sprite::soundTransformSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422636a0

// @f4 0x1422636d0
namespace f4m_1422636d0 {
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
    virtual unsigned char vf88(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};


void FUN_1422636d0(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m60->vf88(apArg2);
}
}   // namespace f4m_1422636d0

// @f4 0x1422636f0
namespace f4m_1422636f0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1422636f0;
struct Object2_1422636f0;

struct Object_1422636f0
{
    uint8_t pad0[0x60];
    Object2_1422636f0* m60; // +0x60
};

struct Object2_1422636f0
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* FUN_1422636f0(Object_1422636f0* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mb8 |= 0x180;
        return value;
    }
    Object2_1422636f0* value2 = apArg1->m60;
    apArg1->m60->mb8 &= -0x81;
    value2->mb8 |= 0x100;
    return value2;
}
}   // namespace f4m_1422636f0

// @f4 0x142263720
namespace f4m_142263720 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142263740(void*, Object*);

void* FUN_142263720(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142263740(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142263720

// @f4 0x142263740
namespace f4m_142263740 {
// src: PC_PDB_2019 0x142263740 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        class AvmInteractiveObjBase;
        class AvmSpriteBase;
        class AvmButtonBase;
        class AvmTextFieldBase;

        // src: PDB 1.10.155 (class, the destructor and the To... slots)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        // src: PDB 1.10.155 (class, the destructor and the first five slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual AvmButtonBase* ToAvmButttonBase() = 0;
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
        };

        // src: PDB 1.10.155 (class, member AvmObjOffset, GetAvmObjImpl): the Avm part of a display object lies that many
        // 4-byte units from its start; the members before it are one gap
        class DisplayObject
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

        private:
            unsigned char unknown000[0x6d];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (classes, bases)
        class InteractiveObject : public DisplayObject
        {
        };

        class DisplayObjContainer : public InteractiveObject
        {
        };

        // src: PDB 1.10.155 (class template, member pObject, the conversion to a pointer)
        template <class T>
        class Ptr
        {
        public:
            operator T*() const { return pObject; }

            T* pObject;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
            // count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
            // the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
            // the assignment from a pointer, GetPtr, the conversion to a pointer, AddRef, Release); a pointer with its
            // low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* object)
                {
                    if (object != pObject)
                    {
                        if (object)
                            object->AddRef();
                        Release();

                        pObject = object;
                    }
                    return *this;
                }

                SPtr& operator=(T* object) { return SetPtr(object); }

                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, base): the stage display object
            class Stage : public DisplayObjContainer
            {
            };

            // src: PDB 1.10.155 (class, base)
            class Object : public GASRefCountBase
            {
            public:
                unsigned char unknown028[0x8];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    public:
                        unsigned char unknown030[0x10];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, a gap for VMRef and pImpl)
                    class EventDispatcher : public fl::Object
                    {
                    private:
                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    class Stage;

                    // src: PDB 1.10.155 (class, base, members pDispObj, stageGet)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        void stageGet(SPtr<Stage>& result);

                    private:
                        unsigned char unknown058[0x8];
                        Ptr<GFx::DisplayObject> pDispObj;
                        unsigned char unknown068[0x8];
                    };

                    // src: PDB 1.10.155 (class, base)
                    class Stage : public DisplayObject
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr and pAS3RawPtr, the virtual slots up to
            // CreateASInstance, IsStageAccessible, GetStage (called as FUN_1420ad360), GetAS3Obj); a pointer with its
            // low bit set is read without it
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                virtual ~AvmDisplayObj();
                virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
                virtual AvmSpriteBase* ToAvmSpriteBase();
                virtual AvmButtonBase* ToAvmButttonBase();
                virtual AvmTextFieldBase* ToAvmTextFieldBase();
                virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();
                virtual const char* GetAbsolutePath(void*) const;
                virtual bool HasEventHandler(const void*) const;
                virtual bool OnEvent(const void*);
                virtual void OnEventLoad();
                virtual void OnEventUnload();
                virtual bool OnUnloading(bool);
                virtual void Bind(DisplayObject*);
                virtual void OnRemoved(bool);
                virtual unsigned int CreateASInstance(bool execute);

                bool IsStageAccessible() const;
                Stage* FUN_1420ad360();

                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    union
                    {
                        unsigned __int64 v;
                        Instances::fl_display::DisplayObject* p;
                    } u;
                    u.p = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    if (u.v & 1)
                        u.v -= 1;
                    return u.p;
                }

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (classes, bases and sizes)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            private:
                unsigned char unknown038[0x10];
            };

            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            };

            // an Avm part of a display object, or nothing for no display object
            inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            inline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
            }

            namespace Instances
            {
                namespace fl_display
                {
                    // written after the Scaleform GFx 4.3 source: the stage is handed out only when this display object
                    // can reach it; its ActionScript instance is made first
                    void DisplayObject::stageGet(SPtr<Stage>& result)
                    {
                        if (ToAvmDisplayObj(pDispObj)->IsStageAccessible())
                        {
                            AvmDisplayObjContainer* pcontObj = ToAvmDisplayObjContainer(ToAvmDisplayObj(pDispObj)->FUN_1420ad360());

                            pcontObj->CreateASInstance(true);
                            result = static_cast<Stage*>(pcontObj->GetAS3Obj());
                        }
                        else
                        {
                            result = 0;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142263740

// @f4 0x1422638a0
namespace f4m_1422638a0 {
namespace Scaleform {
typedef long SInt32;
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
    void stageHeightSet(const Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::stageHeightSet() is not implemented"
void Stage::stageHeightSet(const Value&, SInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::stageHeightSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422638a0

// @f4 0x142263930
namespace f4m_142263930 {
namespace Scaleform {
typedef long SInt32;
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
    void stageWidthSet(const Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::stageWidthSet() is not implemented"
void Stage::stageWidthSet(const Value&, SInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::stageWidthSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263930

// @f4 0x142263960
namespace f4m_142263960 {
namespace Scaleform
{
namespace GFx
{
struct InteractiveObject;
struct MovieImpl;

struct ASMovieRootBase
{
    uint8_t pad00[0x10];
    MovieImpl* pMovieImpl; // +0x10
};

struct InteractiveObject
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual int CheckAdvanceStatus(bool playingNow); // +0x338

    uint8_t pad08[0x18];
    ASMovieRootBase* pASRoot; // +0x20
    uint8_t pad28[0x90];
    uint32_t Flags;           // +0xb8

    void FUN_142203f40(); // AddToOptimizedPlayList

    bool IsOptAdvListFlagSet() const { return (static_cast<uint8_t>(Flags >> 21) & 1) != 0; }
    bool IsNoAdvanceLocalFlagSet() const { return (static_cast<uint8_t>(Flags >> 22) & 1) != 0; }

    void ModifyOptimizedPlayListLocal()
    {
        bool playingNow = IsOptAdvListFlagSet() && !IsNoAdvanceLocalFlagSet();
        int res = CheckAdvanceStatus(playingNow);
        if (res == -1)
            Flags |= 0x400000u;
        else if (res == 1)
            FUN_142203f40();
    }
};

struct MovieImpl
{
    struct DragState
    {
        InteractiveObject* pCharacter; // +0x00
        void* pUnk08;                  // +0x08
        bool LockCenter;               // +0x10
        bool Bound;                    // +0x11
        float BoundLT_x;               // +0x14
        float BoundLT_y;               // +0x18
        float BoundRB_x;               // +0x1c
        float BoundRB_y;               // +0x20
        float CenterDelta_x;           // +0x24
        float CenterDelta_y;           // +0x28
        uint32_t MouseIndex;           // +0x2c

        DragState()
            : pUnk08(0)
            , LockCenter(false)
            , Bound(false)
            , BoundLT_x(0.0f)
            , BoundLT_y(0.0f)
            , BoundRB_x(0.0f)
            , BoundRB_y(0.0f)
            , CenterDelta_x(0.0f)
            , CenterDelta_y(0.0f)
            , MouseIndex(~0u)
        {
        }

        void FUN_142102c50(bool lockCenter, uint32_t mouseIndex); // InitCenterDelta
    };

    bool FUN_1421034a0(uint32_t mouseIndex) const; // IsDragging
    void FUN_142109220(const DragState& st);       // SetDragState
};

namespace AS3
{
class Value;

namespace Instances
{
namespace fl_geom
{
struct Rectangle
{
    uint8_t pad00[0x40];
    double height; // +0x40
    double width;  // +0x48
    double x;      // +0x50
    double y;      // +0x58
};
} // namespace fl_geom

namespace fl_display
{
struct Sprite
{
    uint8_t pad00[0x60];
    InteractiveObject* pDispObj; // +0x60

    void startDrag(const Value& result, bool lockCenter, fl_geom::Rectangle* bounds);
};

// src: PC_PDB_2019 0x142263960
void Sprite::startDrag(const Value&, bool lockCenter, fl_geom::Rectangle* bounds)
{
    MovieImpl* pmovie = pDispObj->pASRoot->pMovieImpl;
    if (!pmovie->FUN_1421034a0(0))
    {
        MovieImpl::DragState st;
        if (bounds)
        {
            float x = static_cast<float>(bounds->x);
            float y = static_cast<float>(bounds->y);
            st.Bound = true;
            st.BoundLT_x = x * 20.0f;
            st.BoundLT_y = y * 20.0f;
            st.BoundRB_x = static_cast<float>(x + bounds->width) * 20.0f;
            st.BoundRB_y = static_cast<float>(y + bounds->height) * 20.0f;
        }
        st.pCharacter = pDispObj;
        st.FUN_142102c50(lockCenter, 0);
        pmovie->FUN_142109220(st);
        InteractiveObject* obj = pDispObj;
        int res = obj->CheckAdvanceStatus(obj->IsOptAdvListFlagSet() && !obj->IsNoAdvanceLocalFlagSet());
        switch (res)
        {
        case -1:
            obj->Flags |= 0x400000u;
            break;
        case 1:
            obj->FUN_142203f40();
            break;
        }
    }
}
} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142263960

// @f4 0x142263ac0
namespace f4m_142263ac0 {
namespace Scaleform {
typedef long SInt32;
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

class Sprite
{
public:
    void startTouchDrag(const Value& result, SInt32, bool, fl_geom::Rectangle*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Sprite::startTouchDrag() - multitouch support is OFF is not implemented"
void Sprite::startTouchDrag(const Value&, SInt32, bool, fl_geom::Rectangle*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Sprite::startTouchDrag() - multitouch support is OFF is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263ac0

// @f4 0x142263af0
namespace f4m_142263af0 {
struct Target_142263af0;
struct Operations_142263af0 { void* preceding[114]; void (*set)(Target_142263af0*, unsigned); };
struct Target_142263af0 { Operations_142263af0* operations; };
struct Binding_142263af0 { unsigned char unknown[0x60]; Target_142263af0* target; };

void FUN_142263af0(Binding_142263af0* self)
{
    self->target->operations->set(self->target, 1);
}
}   // namespace f4m_142263af0

// @f4 0x142263b80
namespace f4m_142263b80 {
namespace Scaleform {
typedef long SInt32;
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

class Sprite
{
public:
    void stopTouchDrag(const Value& result, SInt32);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Sprite::stopTouchDrag() - multitouch support is OFF is not implemented"
void Sprite::stopTouchDrag(const Value&, SInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Sprite::stopTouchDrag() - multitouch support is OFF is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263b80

// @f4 0x142263bb0
namespace f4m_142263bb0 {
// FUN_142263bb0: clears the byte pointed to by the second parameter.
void FUN_142263bb0(int unused, uint8_t* value)
{
    (void)unused;
    *value = 0;
}
}   // namespace f4m_142263bb0

// @f4 0x142263bc0
namespace f4m_142263bc0 {
struct ASStringNode_142263bc0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint32_t refCount;                    
};

struct Error_142263bc0
{
    uint64_t unk00;                       
    ASStringNode_142263bc0* stringNode;   
};

struct VMHolder_142263bc0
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
    void* vm;                             
};

struct Slot_142263bc0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* getObject();
};

struct Thing_142263bc0
{
    uint32_t entries[0x1b];               
    uint8_t unk6c;                        
    uint8_t index;                        
};

struct AvmContainer_142263bc0;

struct Child_142263bc0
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
    void* displayObject;                  
};

struct Container_142263bc0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    uint64_t unk20;                       
    VMHolder_142263bc0* vmHolder;         
    uint64_t unk30;                       
    uint64_t unk38;                       
    uint64_t unk40;                       
    uint64_t unk48;                       
    uint64_t unk50;                       
    uint64_t unk58;                       
    Thing_142263bc0* thing;               
};

extern Error_142263bc0* FUN_14205fb80(Error_142263bc0* error, uint32_t id, void* vm);
extern void FUN_1420d8800(void* vm, Error_142263bc0* error);
extern void FUN_1421aca00(ASStringNode_142263bc0* node);
extern bool FUN_1420d7d00(AvmContainer_142263bc0* container, void* child1, void* child2);

static inline void throwUninitialized_142263bc0(Container_142263bc0* container)
{
    VMHolder_142263bc0* holder = container->vmHolder;
    void* vm = holder->vm;
    Error_142263bc0 error;
    Error_142263bc0* errorPtr = FUN_14205fb80(&error, 0x7d7, vm);
    FUN_1420d8800(vm, errorPtr);
    ASStringNode_142263bc0* node = error.stringNode;
    if (--node->refCount == 0)
        FUN_1421aca00(node);
}

// src: PC_PDB_2019 0x142263bc0
void FUN_142263bc0(Container_142263bc0* container, uint32_t result, Child_142263bc0* child1, Child_142263bc0* child2)
{
    Thing_142263bc0* thing = container->thing;

    if (child1 == 0)
    {
        throwUninitialized_142263bc0(container);
        return;
    }

    if (child2 == 0)
    {
        throwUninitialized_142263bc0(container);
        return;
    }

    if (child1->displayObject == 0 || child2->displayObject == 0)
        return;

    AvmContainer_142263bc0* avm;
    if (thing != 0)
    {
        uint8_t index = thing->index;
        Slot_142263bc0* slot = reinterpret_cast<Slot_142263bc0*>(&thing->entries[index]);
        void* obj = slot->getObject();
        if (obj != 0)
            avm = reinterpret_cast<AvmContainer_142263bc0*>(reinterpret_cast<char*>(obj) - 0x48);
        else
            avm = 0;
    }
    else
        avm = 0;

    FUN_1420d7d00(avm, child1->displayObject, child2->displayObject);
}
}   // namespace f4m_142263bc0

// @f4 0x142263c70
namespace f4m_142263c70 {
// src: PC_PDB_2019 0x142263c70

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void ReleaseNode() throw();
    void Release() throw() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM {
public:
    enum ErrorID {
        eParamRangeError = 2006
    };

    class Error {
    public:
        uint64_t ID;
        ASStringNode* pNode;

        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() {
            pNode->Release();
        }
    };

    void ThrowSecurityError(const Error& err) throw();
};

class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};

class AvmDispContainerBase {
public:
    virtual ~AvmDispContainerBase();
};

class AvmDisplayObjBase {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual AvmDispContainerBase* ToAvmDispContainerBase() throw();
};

class AvmDisplayObjContainer {
public:
    uint8_t pad00[0x48];
    AvmDispContainerBase base;

    bool SwapChildrenAt(unsigned int index1, unsigned int index2) throw();
};

class DisplayObjectContainerImpl {
public:
    uint8_t pad00[0x6D];
    uint8_t AvmObjOffset;
    uint8_t pad6E[0x72];
    int32_t NumChildren;
};

namespace Instances {
namespace fl_display {

class DisplayObjectContainer {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];
    DisplayObjectContainerImpl* pDispObj;

    void swapChildrenAt(const Value& result, long index1, long index2);
};

void DisplayObjectContainer::swapChildrenAt(const Value& result, long index1, long index2) {
    (void)result;
    DisplayObjectContainerImpl* pObj = pDispObj;
    if (index1 < 0 || index1 >= pObj->NumChildren || index2 < 0 || index2 >= pObj->NumChildren) {
        VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(VM::Error(VM::eParamRangeError, *vm));
        return;
    }

    AvmDisplayObjBase* pAvm = reinterpret_cast<AvmDisplayObjBase*>(
        reinterpret_cast<uint8_t*>(pObj) + static_cast<size_t>(pObj->AvmObjOffset) * 4);
    AvmDispContainerBase* pContBase = pAvm->ToAvmDispContainerBase();
    AvmDisplayObjContainer* pCont = pContBase
        ? reinterpret_cast<AvmDisplayObjContainer*>(reinterpret_cast<uint8_t*>(pContBase) - 0x48)
        : 0;
    pCont->SwapChildrenAt(static_cast<unsigned int>(index1), static_cast<unsigned int>(index2));
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142263c70

// @f4 0x142263d20
namespace f4m_142263d20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_142263c70();

void FUN_142263d20(void)
{
    FUN_142263c70();
    return;
}
}   // namespace f4m_142263d20

// @f4 0x142263da0
namespace f4m_142263da0 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_NoTabChildren = 0x8000 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class DisplayObjectContainer
{
public:
    void tabChildrenGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "tabChildren" (property getter of the ActionScript class flash.display.DisplayObjectContainer)
void DisplayObjectContainer::tabChildrenGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_NoTabChildren) == 0;
}

}
}
}
}
}
}   // namespace f4m_142263da0

// @f4 0x142263dc0
namespace f4m_142263dc0 {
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
    void tabChildrenGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::tabChildrenGet() is not implemented"
void Stage::tabChildrenGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::tabChildrenGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263dc0

// @f4 0x142263df0
namespace f4m_142263df0 {
namespace Scaleform
{
namespace GFx
{

class ASStringManager;

struct ASStringNode
{
    unsigned char pad0[0x18];
    int RefCount;
};

extern "C" ASStringNode* FUN_1421abe60(ASStringManager* manager, const char* text, uint64_t length, uint64_t flags);
extern "C" void FUN_1421aca00(ASStringNode* node);

struct ASString
{
    ASStringNode* node;
};

struct StringManagerHolder
{
    unsigned char pad0[0x208];
    ASStringManager* manager;
};

struct VM
{
    unsigned char pad0[0x10];
    StringManagerHolder* holder;
};

struct ClassTraits
{
    unsigned char pad0[0x80];
    VM* vm;
};

struct DisplayObject_263df0
{
    unsigned char pad0[0xb8];
    unsigned int Flags;
};

namespace AS3
{

struct Value;

template <class T>
struct SPtr
{
    T* object;
};

struct RefCountBaseGC
{
    unsigned char pad0[0x20];
    unsigned int RefCount;
};

namespace Instances
{
namespace fl_events
{
struct Event;
}
namespace fl_display
{

class DisplayObjectContainer
{
public:
    unsigned char pad0[0x28];
    SPtr<ClassTraits> traits;
    unsigned char pad1[0x30];
    SPtr<DisplayObject_263df0> displayObject;

    void tabChildrenSet(const Value& result, bool value);
};

}
}
}
}
}

extern "C" void* FUN_14221f1a0(void* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event>* event,
                               const Scaleform::GFx::ASString* name, bool suspend, bool bubbles);
extern "C" bool FUN_142220b70(void* self, Scaleform::GFx::AS3::Instances::fl_events::Event* event, Scaleform::GFx::DisplayObject_263df0* target);
extern "C" void FUN_1420c6790(const Scaleform::GFx::AS3::RefCountBaseGC* object);

extern const char DAT_142ed1ad8[];

// src: PC_PDB_2019 0x142263df0
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::tabChildrenSet(const Scaleform::GFx::AS3::Value& result, bool value)
{
    Scaleform::GFx::DisplayObject_263df0* display = displayObject.object;
    if (!value)
        display->Flags |= 0x8000u;
    else
        display->Flags &= ~0x8000u;

    Scaleform::GFx::ASString name;
    Scaleform::GFx::ASStringManager* manager = traits.object->vm->holder->manager;
    name.node = FUN_1421abe60(manager, DAT_142ed1ad8, 0x11, 0);
    ++name.node->RefCount;

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> event;
    FUN_14221f1a0(this, &event, &name, true, false);

    Scaleform::GFx::ASStringNode* e = name.node;
    if (--e->RefCount == 0)
        FUN_1421aca00(e);

    FUN_142220b70(this, event.object, displayObject.object);

    Scaleform::GFx::AS3::RefCountBaseGC* eventObject = reinterpret_cast<Scaleform::GFx::AS3::RefCountBaseGC*>(event.object);
    if (eventObject != 0 && (reinterpret_cast<uintptr_t>(eventObject) & 1) == 0)
    {
        unsigned int count = eventObject->RefCount;
        if ((count & 0x3fffff) != 0)
        {
            eventObject->RefCount = count - 1;
            FUN_1420c6790(eventObject);
        }
    }
}
}   // namespace f4m_142263df0

// @f4 0x142263eb0
namespace f4m_142263eb0 {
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
    void tabChildrenSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::tabChildrenSet() is not implemented"
void Stage::tabChildrenSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::tabChildrenSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263eb0

// @f4 0x142263ee0
namespace f4m_142263ee0 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum
    {
        Flag_TabEnabled = 0x20,
        Flag_TabEnabledDefined = 0x40   // the property was set by the program
    };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class InteractiveObject
{
public:
    void tabEnabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "tabEnabled" (property getter of the ActionScript class flash.display.InteractiveObject)
void InteractiveObject::tabEnabledGet(bool& result)
{
    const unsigned int definedAndTrue = DisplayObjectBase::Flag_TabEnabled | DisplayObjectBase::Flag_TabEnabledDefined;
    result = (pDispObj->flags & definedAndTrue) == definedAndTrue;
}

}
}
}
}
}
}   // namespace f4m_142263ee0

// @f4 0x142263fc0
namespace f4m_142263fc0 {
struct FieldData_142263fc0 { unsigned char unknown[0xbc]; short value; };
struct Record_142263fc0 { unsigned char unknown[0x60]; FieldData_142263fc0* data; };

void FUN_142263fc0(const Record_142263fc0* self, int* result)
{
    *result = self->data->value;
}
}   // namespace f4m_142263fc0
