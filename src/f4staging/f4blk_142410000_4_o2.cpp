// src/f4staging/f4blk_142410000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142414570
namespace f4m_142414570 {
struct StringNode;
void FUN_1421aca00(StringNode* node) throw();

// A reference-counted string node of the script VM.
struct StringNode {
    void Release()
    {
        if (--refCount == 0) {
            FUN_1421aca00(this);
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct VM;

// A script error: its id and message.  src: reasoned name (built from an error id and the VM, then thrown)
struct Error {
    ~Error() { message->Release(); }

    int32_t id;
    StringNode* message;
};

Error* FUN_14205fb80(Error* error, int32_t id, VM* vm) throw();
void FUN_1420d83e0(VM* vm, const Error& error) throw();

struct Traits {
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
    VM* vm;
};

struct RenderState {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t flags;
};

struct DisplayData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RenderState* state;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint16_t unk148;
    uint8_t flags;
};

struct DisplayNode {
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    DisplayData* data;
};

struct DisplayInstance {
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
    DisplayNode* node;
};

struct ScriptObject {
    void FUN_142414570(bool& result, DisplayInstance* instance);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* traits;
};

// Script method: reports whether the given display object has both of its state bits set; a null argument throws
// error 1507 (null argument).
void ScriptObject::FUN_142414570(bool& result, DisplayInstance* instance)
{
    if (!instance) {
        VM* vm = traits->vm;
        Error error;
        FUN_1420d83e0(vm, *FUN_14205fb80(&error, 1507, vm));
        return;
    }

    DisplayData* data = instance->node->data;
    result = (data->flags & 4) && data->state && (data->state->flags & 0x10);
}
}   // namespace f4m_142414570

// @f4 0x142414600
namespace f4m_142414600 {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class VM
{
public:
    void GetCodeFileName(ASString& fileName) const;
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class SystemEx
{
public:
    void getCodeFileName(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "getCodeFileName" (method of the ActionScript class SystemEx)
void SystemEx::getCodeFileName(ASString& result)
{
    traits->GetVM().GetCodeFileName(result);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142414600

// @f4 0x142414830
namespace f4m_142414830 {
struct Object;
struct Type1_28;
struct Type2_80;
struct Type3_2d0;
class Type4_10;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x2d0];
	Type3_2d0* p2d0;
	char pad2d8[0xe8];
	unsigned char u3c0;
};

struct Type3_2d0
{
	char pad00[0x10];
	Type4_10* p10;
};

class Type4_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual unsigned int V57(unsigned int);
};

struct Arg1
{
	unsigned int u0;
};



void FUN_142414830(Object* apThis, Arg1* apArg1, unsigned int auiArg2)
{
	Type2_80* v0 = apThis->p28->p80;
	if (v0->u3c0)
	{
	unsigned int r0 = v0->p2d0->p10->V57((unsigned int)auiArg2);
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned int)v1;
	return;
	}
	apArg1->u0 = 0;
}
}   // namespace f4m_142414830

// @f4 0x142414880
namespace f4m_142414880 {
uint64_t FUN_1421004a0(uint64_t, uint32_t);

uint64_t FUN_142414880(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x80);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x3c0);
    if (!(value3 == 0)) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x2d0);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x10);
        const uint64_t callResult1 = FUN_1421004a0(value5, static_cast<uint32_t>(arg3));
        *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(callResult1);
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return value2;
}
}   // namespace f4m_142414880

// @f4 0x1424148d0
namespace f4m_1424148d0 {
// src: PC_PDB_2019 0x1424148d0
namespace Scaleform {
namespace Render {

enum EdgeAAMode { EdgeAA_Inherit = 0, EdgeAA_On = 4, EdgeAA_Off = 8, EdgeAA_Disable = 0xc, EdgeAA_Mask = 0xc };

struct NodeData
{
    char pad00[0xa];
    unsigned short Flags; // +0x0a
    EdgeAAMode GetEdgeAAMode() const { return (EdgeAAMode)(Flags & EdgeAA_Mask); }
};

struct EntryTable
{
    char pad00[0x28];
    NodeData* pData[1]; // +0x28
};

struct EntryPage
{
    char pad00[0x20];
    EntryTable* pTable; // +0x20
    char pad28[0x10];
    // entries start at +0x38
};

class TreeNode
{
public:
    char data[0x38];
    const NodeData* GetReadOnlyData() const
    {
        EntryPage* pPage = (EntryPage*)((unsigned __int64)this & ~(unsigned __int64)0xfff);
        unsigned int uiIndex = (unsigned int)(((const char*)this - ((const char*)pPage + 0x38)) / (__int64)sizeof(TreeNode));
        return pPage->pTable->pData[uiIndex];
    }
};

}

namespace GFx {
class DisplayObjectBase
{
public:
    Render::TreeNode* GetRenderNode() const;
};
class DisplayObject : public DisplayObjectBase {};

namespace AS3 {
namespace Instances { namespace fl_display {
class DisplayObject
{
public:
    char pad00[0x60];
    GFx::DisplayObject* pDispObj; // +0x60
};
} }

namespace Classes { namespace fl_gfx {
class Extensions
{
public:
    void getEdgeAAMode(unsigned long& result, Instances::fl_display::DisplayObject* dispObj);
    char pad00[0x50];
    const unsigned long EDGEAA_INHERIT;  // +0x50
    const unsigned long EDGEAA_ON;       // +0x54
    const unsigned long EDGEAA_OFF;      // +0x58
    const unsigned long EDGEAA_DISABLE;  // +0x5c
};

void Extensions::getEdgeAAMode(unsigned long& result, Instances::fl_display::DisplayObject* dispObj)
{
    switch (dispObj->pDispObj->GetRenderNode()->GetReadOnlyData()->GetEdgeAAMode())
    {
    case Render::EdgeAA_On:
        result = EDGEAA_ON;
        break;
    case Render::EdgeAA_Off:
        result = EDGEAA_OFF;
        break;
    case Render::EdgeAA_Disable:
        result = EDGEAA_DISABLE;
        break;
    default:
        result = EDGEAA_INHERIT;
        break;
    }
}

} }
} } }
}   // namespace f4m_1424148d0

// @f4 0x142414b20
namespace f4m_142414b20 {
struct Object;
struct Type1_28;
struct Type2_80;
struct Arg2;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x3c0];
	unsigned char u3c0;
};

struct Arg2
{
	char pad00[0x60];
	unsigned __int64 u60;
};

struct Arg1
{
	unsigned int u0;
};

unsigned short FUN_1422045a0(unsigned __int64);

void FUN_142414b20(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	if (apThis->p28->p80->u3c0)
	{
	Type1_28* v0 = apThis->p28;
	unsigned short r0 = FUN_1422045a0(apArg2->u60);
	unsigned int v1 = (unsigned short)r0;
	apArg1->u0 = v1;
	}
}
}   // namespace f4m_142414b20

// @f4 0x142414b60
namespace f4m_142414b60 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void getHitTestDisable(bool& result, Instances::fl_display::InteractiveObject* object);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "getHitTestDisable" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::getHitTestDisable(bool& result, Instances::fl_display::InteractiveObject* object)
{
    if (object && object->pDispObj && object->pDispObj->IsInteractiveObject())
        result = static_cast<GFx::InteractiveObject*>(object->pDispObj)->IsHitTestDisabled();
    else
        result = false;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142414b60

// @f4 0x142414b90
namespace f4m_142414b90 {
// Scaleform IME candidate list style (layout from the Scaleform GFx SDK).
class IMECandidateListStyle {
public:
    IMECandidateListStyle() : flags(0) {}
    bool HasTextColor() const { return (flags >> 0) & 1; }
    bool HasBackgroundColor() const { return (flags >> 1) & 1; }
    bool HasIndexBackgroundColor() const { return (flags >> 2) & 1; }
    bool HasSelectedTextColor() const { return (flags >> 3) & 1; }
    bool HasSelectedTextBackgroundColor() const { return (flags >> 4) & 1; }
    bool HasSelectedIndexBackgroundColor() const { return (flags >> 5) & 1; }
    bool HasFontSize() const { return (flags >> 6) & 1; }
    bool HasReadingWindowTextColor() const { return (flags >> 7) & 1; }
    bool HasReadingWindowBackgroundColor() const { return (flags >> 8) & 1; }
    bool HasReadingWindowFontSize() const { return (flags >> 9) & 1; }

    uint32_t textColor;
    uint32_t backgroundColor;
    uint32_t indexBackgroundColor;
    uint32_t selectedTextColor;
    uint32_t selectedTextBackgroundColor;
    uint32_t selectedIndexBackgroundColor;
    uint32_t readingWindowTextColor;
    uint32_t readingWindowBackgroundColor;
    uint32_t fontSize;
    uint32_t readingWindowFontSize;
    uint16_t flags;
};

struct StringDataPtr {
    StringDataPtr(const char* str, size_t size) : pStr(str), size(size) {}
    const char* pStr;
    size_t size;
};

// AS3 instance of scaleform.gfx.IMECandidateListStyle
struct IMECandidateListStyleObject {
    char pad00[0x40];
    uint32_t textColor;                     // 0x40
    uint32_t selectedTextColor;             // 0x44
    uint32_t fontSize;                      // 0x48
    uint32_t backgroundColor;               // 0x4c
    uint32_t selectedTextBackgroundColor;   // 0x50
    uint32_t indexBackgroundColor;          // 0x54
    uint32_t selectedIndexBackgroundColor;  // 0x58
    uint32_t readingWindowTextColor;        // 0x5c
    uint32_t readingWindowBackgroundColor;  // 0x60
    uint32_t readingWindowFontSize;         // 0x64
};

struct MovieImpl;
struct ClassTraits;
struct Value;

struct MovieRoot {
    char pad00[0x10];
    MovieImpl* movieImpl;                   // 0x10
};

struct VM {
    char pad000[0x1a0];
    void* appDomain;                        // 0x1a0
    char pad1a8[0x2d0 - 0x1a8];
    MovieRoot* movieRoot;                   // 0x2d0
};

struct Traits {
    char pad00[0x80];
    VM* vm;                                 // 0x80
};

void FUN_142100860(MovieImpl* movie, IMECandidateListStyle* style);
ClassTraits* FUN_1420a2ef0(VM* vm, const StringDataPtr* name, void* appDomain);
bool FUN_1420dbef0(VM* vm, IMECandidateListStyleObject** result, ClassTraits* traits, uint32_t argc, const Value* argv);

class IMEEx_142414b90 {
public:
    void FUN_142414b90(IMECandidateListStyleObject** result);

    char pad00[0x28];
    Traits* traits;                         // 0x28
};

void IMEEx_142414b90::FUN_142414b90(IMECandidateListStyleObject** result) {
    IMECandidateListStyle st;
    VM* vm = traits->vm;
    MovieImpl* movie = vm->movieRoot->movieImpl;
    if (!movie)
        return;
    FUN_142100860(movie, &st);
    StringDataPtr name("scaleform.gfx.IMECandidateListStyle", 0x23);
    ClassTraits* ctraits = FUN_1420a2ef0(traits->vm, &name, traits->vm->appDomain);
    if (!FUN_1420dbef0(vm, result, ctraits, 0, 0))
        return;
    if (st.HasTextColor())
        (*result)->textColor = st.textColor & 0xffffff;
    if (st.HasBackgroundColor())
        (*result)->backgroundColor = st.backgroundColor & 0xffffff;
    if (st.HasIndexBackgroundColor())
        (*result)->indexBackgroundColor = st.indexBackgroundColor & 0xffffff;
    if (st.HasSelectedTextColor())
        (*result)->selectedTextColor = st.selectedTextColor & 0xffffff;
    if (st.HasSelectedTextBackgroundColor())
        (*result)->selectedTextBackgroundColor = st.selectedTextBackgroundColor & 0xffffff;
    if (st.HasSelectedIndexBackgroundColor())
        (*result)->selectedIndexBackgroundColor = st.selectedIndexBackgroundColor & 0xffffff;
    if (st.HasFontSize())
        (*result)->fontSize = st.fontSize;
    if (st.HasReadingWindowTextColor())
        (*result)->readingWindowTextColor = st.readingWindowTextColor;
    if (st.HasReadingWindowBackgroundColor())
        (*result)->readingWindowBackgroundColor = st.readingWindowBackgroundColor;
    if (st.HasReadingWindowFontSize())
        (*result)->readingWindowFontSize = st.readingWindowFontSize;
}
}   // namespace f4m_142414b90

// @f4 0x142414d50
namespace f4m_142414d50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x3c0];
    unsigned char m3c0;
};

struct Object5
{
    uint8_t pad0[0x60];
    Object6* m60;
};

struct Object6
{
    uint8_t pad0[0xe0];
    Object7* me0;
};

struct Object7
{
    uint8_t pad0[0xd8];
    Object8* md8;
};

struct Object8
{
    uint8_t pad0[0x98];
    int m98;
};

struct Object9
{
    unsigned int m0;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* FUN_14205fb80(void*, int, void*);
void* FUN_1420d83e0(void*, void*);
void FUN_1421aca00(Object3*);

void FUN_142414d50(Object* apArg1, Object9* apArg2, Object5* apArg3)
{
    StackObj20 tmp;
    if (apArg3 == 0)
    {
        Object4* vm = apArg1->m28->m80;
        FUN_1420d83e0(vm, FUN_14205fb80(&tmp, 0x5e3, vm));
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            FUN_1421aca00(node);
        }
        return;
    }
    if (apArg1->m28->m80->m3c0 && apArg3->m60->me0->md8)
    {
        apArg2->m0 = apArg3->m60->me0->md8->m98;
    }
}
}   // namespace f4m_142414d50

// @f4 0x142414e70
namespace f4m_142414e70 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_display {
class Sprite
{
public:
    uint8_t pad0[0x20];
    unsigned int RefCount;
    uint8_t pad24[0x48];
    unsigned int Type;
};
}
}

template <class T>
class SPtr
{
public:
    void SetPtr(T* p);
    T* pObject;
};

namespace Classes {
namespace fl_gfx {

class FocusManager
{
public:
    void getModalClip(SPtr<Instances::fl_display::Sprite>& result, unsigned long controllerIdx);
    uint8_t pad0[0x28];
    void* pMovieView;
};

}
}
}

extern "C" void FUN_1420c6790(void*);
extern "C" void* FUN_142101320(void*, unsigned long);
extern "C" void FUN_142255df0(void*, void*);

// src: PC_PDB_2019 0x142414e70
struct MovieRoot_142414e70 { uint8_t pad0[0x10]; void* pMovieImpl; void* GetMovieImpl() const { return pMovieImpl; } };
struct VM_142414e70 { uint8_t pad0[0x2d0]; MovieRoot_142414e70* pMovieRoot; uint8_t pad2d8[0x3c0 - 0x2d8]; bool ExtensionsEnabled;
    MovieRoot_142414e70* GetMovieRoot() const { return pMovieRoot; } void* GetMovieImpl() const { return GetMovieRoot()->GetMovieImpl(); } };
struct Traits_142414e70 { uint8_t pad0[0x80]; VM_142414e70* pVM; VM_142414e70& GetVM() const { return *pVM; } };
static inline Traits_142414e70& GetTraits_142414e70(void* p) { return *(Traits_142414e70*)p; }
void Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getModalClip(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite>& result, unsigned long controllerIdx)
{
    VM_142414e70& vm = GetTraits_142414e70(pMovieView).GetVM();
    if (!vm.ExtensionsEnabled)
        return;
    Instances::fl_display::Sprite* modal = (Instances::fl_display::Sprite*)FUN_142101320(vm.GetMovieImpl(), controllerIdx);
    if (modal == 0)
        return;

    uintptr_t index = *(uint8_t*)((uint8_t*)modal + 0x6d);
    uintptr_t sprite = *(uintptr_t*)((uint8_t*)modal + index * 4 + 0x10);
    if (sprite == 0)
        sprite = *(uintptr_t*)((uint8_t*)modal + index * 4 + 8);
    if ((sprite & 1) != 0)
        --sprite;

    if (sprite != 0)
    {
        void* desc = *(void**)((uint8_t*)sprite + 0x28);
        unsigned int type = *(unsigned int*)((uint8_t*)desc + 0x78);
        if (type == 25 || type == 26)
        {
            FUN_142255df0(&result, (void*)sprite);
            return;
        }
    }

    Instances::fl_display::Sprite* old = result.pObject;
    if (old != 0)
    {
        if (((uintptr_t)old & 1) != 0)
        {
            result.pObject = (Instances::fl_display::Sprite*)((uintptr_t)old - 1);
        }
        else
        {
            unsigned int refCount = old->RefCount;
            if ((refCount & 0x3fffff) != 0)
            {
                old->RefCount = refCount - 1;
                FUN_1420c6790(old);
            }
        }
        result.pObject = 0;
    }
}

}
}
}   // namespace f4m_142414e70

// @f4 0x142414f30
namespace f4m_142414f30 {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class MovieRoot
{
public:
    void GetMouseCursorType(ASString& cursorType, unsigned long mouseIndex);
};


class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class Extensions
{
public:
    void getMouseCursorType(ASString& result, unsigned long mouseIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "getMouseCursorType" (method of the ActionScript class Extensions)
void Extensions::getMouseCursorType(ASString& result, unsigned long mouseIndex)
{
    traits->GetVM().GetMovieRoot().GetMouseCursorType(result, mouseIndex);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142414f30

// @f4 0x142414f50
namespace f4m_142414f50 {
// src: PC_PDB_2019 0x142414f50
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::getMouseTopMostEntity

namespace Scaleform
{
namespace Render
{
struct PointF
{
    float x;
    float y;

    PointF(float ax, float ay) : x(ax), y(ay) {}
    PointF(const PointF& p) : x(p.x), y(p.y) {}
};
}

namespace GFx
{
class InteractiveObject;

namespace AS3
{
namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
    uint8_t objectData[0x20];
    uint32_t RefCount; // +0x20, low 22 bits are the count

    void FUN_1420c6790() const; // RefCountBaseGC<328>::ReleaseInternal

    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        FUN_1420c6790();
    }
};
}
}

typedef Instances::fl_display::DisplayObject DisplayObject;

class SPtrDisplayObject
{
public:
    DisplayObject* pObject;

    SPtrDisplayObject& FUN_1420d18b0(DisplayObject* p); // SPtr::SetPtr

    // A set low bit marks a pointer that holds no reference.
    void SetNull()
    {
        if (pObject)
        {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<DisplayObject*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }
};

class AvmDisplayObj
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void CreateASInstance(bool execute); // +0x70

    DisplayObject* AS3RawPtr;      // +0x08
    DisplayObject* AS3Obj;         // +0x10, tagged like SPtr
    uint8_t avmData[0x20];
    // +0x38: the AvmDisplayObjBase interface

    DisplayObject* GetAS3Obj() const
    {
        DisplayObject* object = AS3Obj ? AS3Obj : AS3RawPtr;
        if (reinterpret_cast<uintptr_t>(object) & 1)
            object = reinterpret_cast<DisplayObject*>(reinterpret_cast<uintptr_t>(object) - 1);
        return object;
    }
};

class AvmInteractiveObjBase
{
public:
    virtual void v0();
    virtual void* ToAvmDisplayObjBase(); // +0x08, returns the interface 0x38 into an AvmDisplayObj
};

inline AvmDisplayObj* ToAvmDisplayObj(void* interfacePointer)
{
    return interfacePointer ? reinterpret_cast<AvmDisplayObj*>(static_cast<char*>(interfacePointer) - 0x38) : 0;
}
}

class InteractiveObject
{
public:
    uint8_t objectData[0x6d];
    uint8_t AvmObjOffset; // +0x6d, in 4-byte units

    AS3::AvmInteractiveObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AS3::AvmInteractiveObjBase*>(reinterpret_cast<char*>(this) +
                                                             (static_cast<size_t>(AvmObjOffset) << 2));
    }
};

class MouseState
{
public:
    uint8_t stateData[0x38];
    Render::PointF LastPosition; // +0x38
    uint8_t buttonData[0x10];

    Render::PointF GetLastPosition() const { return Render::PointF(LastPosition.x, LastPosition.y); }
};

class MovieImpl
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual unsigned GetMouseCursorCount() const; // +0x160

    uint8_t movieData[0x21c8];
    MouseState mMouseState[1]; // +0x21d0

    const MouseState* GetMouseState(unsigned mouseIndex) const
    {
        if (mouseIndex >= 1)
            return 0;
        return &mMouseState[mouseIndex];
    }

    InteractiveObject* FUN_1421019e0(const Render::PointF& mousePos, unsigned controllerIdx, bool testAll,
                                     const InteractiveObject* ignoreMC); // GetTopMostEntity
};

struct MovieRoot
{
    void* vtable;
    void* refCount;
    MovieImpl* pMovieImpl; // +0x10
};

namespace AS3
{
struct ASVM
{
    uint8_t vmData[0x2d0];
    MovieRoot* pMovieRoot; // +0x2d0
};

struct Traits
{
    uint8_t traitsData[0x80];
    ASVM* pVM; // +0x80
};

class Extensions
{
public:
    uint8_t classData[0x28];
    Traits* pTraits; // +0x28

    void FUN_142414f50(SPtrDisplayObject& result, bool testAll, unsigned long mouseIndex);
};

void Extensions::FUN_142414f50(SPtrDisplayObject& result, bool testAll, unsigned long mouseIndex)
{
    MovieImpl* proot = pTraits->pVM->pMovieRoot->pMovieImpl;
    if (mouseIndex >= proot->GetMouseCursorCount())
        return;
    const MouseState* ms = proot->GetMouseState(mouseIndex);
    Render::PointF mousePos = ms->GetLastPosition();
    InteractiveObject* ptopMost = proot->FUN_1421019e0(mousePos, mouseIndex, testAll, 0);
    if (ptopMost)
    {
        AvmDisplayObj* avm = ToAvmDisplayObj(ptopMost->GetAvmObjImpl()->ToAvmDisplayObjBase());
        avm->CreateASInstance(true);
        result.FUN_1420d18b0(avm->GetAS3Obj());
    }
    else
        result.SetNull();
}
}
}
}
}   // namespace f4m_142414f50
