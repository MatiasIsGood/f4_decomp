// src/f4staging/f4blk_1423b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x1423b30b0
namespace f4m_1423b30b0 {
class DispatchInterface1423b30b0_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1423b30b0(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x6d);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423b30b0_f*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(value1)) * 4))->Invoke();
    if (!(callResult1 == 0)) {
        return (callResult1 + 0xffffffffffffffc8ULL);
    }
    return callResult1;
}
}   // namespace f4m_1423b30b0

// @f4 0x1423b30e0
namespace f4m_1423b30e0 {
namespace Scaleform {
namespace Render { namespace Text { class DocView; } }
extern "C" void FUN_14228d020(Render::Text::DocView*);
extern "C" void FUN_14228d040(Render::Text::DocView*);

namespace Render { namespace Text {
class DocView {
public:
    unsigned char& FormatFlags() { return *(reinterpret_cast<unsigned char*>(this) + 0x148); }
    bool IsWordWrap() { return (FormatFlags() & 8) != 0; }
};
} }

namespace GFx {
class TextField {
public:
    Render::Text::DocView* Document() {
        return *reinterpret_cast<Render::Text::DocView**>(reinterpret_cast<char*>(this) + 0xe0);
    }
    unsigned& Flags() { return *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 0xfc); }
    void SetAutoSizeX(bool enable) {
        if (enable) FUN_14228d020(Document());
        else Document()->FormatFlags() &= ~1;
    }
    void SetAutoSizeY(bool enable) {
        if (enable) FUN_14228d040(Document());
        else Document()->FormatFlags() &= ~2;
    }
    void SetDirtyFlag();
};

namespace AS3 { namespace Instances { namespace fl_text {
class TextField {
protected:
    void UpdateAutosizeSettings();
    GFx::TextField* DisplayField() {
        return *reinterpret_cast<GFx::TextField**>(reinterpret_cast<char*>(this) + 0x60);
    }
};

// src: PC_PDB_2019 0x1423b30e0
void TextField::UpdateAutosizeSettings() {
    GFx::TextField* field = DisplayField();
    bool autosize = (field->Flags() & 1) != 0;
    // Q14: Fetch the horizontal setter receiver separately from the flag checks.
    DisplayField()->SetAutoSizeX(autosize && !field->Document()->IsWordWrap());
    field->SetAutoSizeY(autosize);
    field->Flags() |= 0x2000;
    field->SetDirtyFlag();
}
} } }
} }
}   // namespace f4m_1423b30e0

// @f4 0x1423b3170
namespace f4m_1423b3170 {
// The interface the kind is read from.  src: reasoned name
struct KindSourceVtable;

struct KindSource
{
    KindSourceVtable* m_pVtable;  // +0x00
    char pad08[0x10];        // +0x08
    unsigned long long m_uiField18;  // +0x18
};

// The part of the vtable this function uses.  src: reasoned name
struct KindSourceVtable
{
    void* m_pUnused[0x10 / 8];
    unsigned int (*m_pGetKind)(KindSource* aSelf);
};

// The owner whose field is forwarded.  src: reasoned name
struct KindOwner
{
    char pad0[8];
    void* m_pField8;  // +0x08
};

void FUN_1420f59b0(void* aTarget, void* aTarget2, unsigned long long* aValue);

// Forwards the value when the source reports the expected kind.
// src: reasoned name
void FUN_1423b3170(KindOwner* aOwner, void* aArg2, KindSource* aSource)
{
    if ((aSource->m_pVtable->m_pGetKind(aSource) & 0xFF00) != 0x200)
        return;

    unsigned long long value = aSource->m_uiField18;
    FUN_1420f59b0(aOwner->m_pField8, aOwner->m_pField8, &value);
}
}   // namespace f4m_1423b3170

// @f4 0x1423b31c0
namespace f4m_1423b31c0 {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }


    void ReleaseNode();
};

class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

private:
    unsigned char allocatorState[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

namespace AS3 { class Value; }

class ASString : public ASConstString
{
public:
    ASStringManager* GetManager() const { return pNode->pManager; }
    void operator=(const AS3::Value& value);


    void AssignNode(ASStringNode* node)
    {
        ++node->RefCount;
        pNode->Release();
        pNode = node;
    }
};

namespace AS3
{
class Value
{
public:
    bool IsNull() const
    {
        const unsigned kind = Flags & KindMask;
        return ((kind >= kObject && kind <= kThunkFunction) || kind == kString) && value.VStr == nullptr;
    }

    ASStringNode* GetStringNode() const { return value.VStr; }

private:
    enum KindType { kString = 10, kObject = 12, kThunkFunction = 15, KindMask = 0x1f };

    unsigned Flags;
    uintptr_t Bonus;
    union
    {
        ASStringNode* VStr;
        uintptr_t words[2];
    } value;
};
} // namespace AS3

inline void ASString::operator=(const AS3::Value& value)
{
    if (value.IsNull())
        AssignNode(GetManager()->GetNullStringNode());
    else
        AssignNode(value.GetStringNode());
}

namespace AS3
{

namespace Instances
{
namespace fl_text
{
class TextFormat
{
public:
    void alignGet(ASString& result);

private:
    unsigned char objectState[0x40];
    Value Align;
};

// src: PC_PDB_2019 0x1423b31c0
void TextFormat::alignGet(ASString& result)
{
    result = Align;
}
} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423b31c0

// @f4 0x1423b3220
namespace f4m_1423b3220 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_text {

class TextFormat
{
public:
    void alignSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    Value align;
};

// src: STRING "align" (property setter of the ActionScript class flash.text.TextFormat)
void TextFormat::alignSet(const Value&, const ASString& value)
{
    align.Assign(value);
}

}
}
}
}
}
}   // namespace f4m_1423b3220

// @f4 0x1423b3230
namespace f4m_1423b3230 {
struct Data_1423b3230 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b3230 { unsigned char unknown[0x60]; Data_1423b3230* data; };

void FUN_1423b3230(const Binding_1423b3230* self, unsigned char* result)
{
    *result = (self->data->flags & 0x200u) != 0;
}
}   // namespace f4m_1423b3230

// @f4 0x1423b3250
namespace f4m_1423b3250 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b3250;
struct Object2_1423b3250;

struct Object_1423b3250
{
    uint8_t pad0[0x60];
    Object2_1423b3250* m60; // +0x60
};

struct Object2_1423b3250
{
    uint8_t pad0[0xfc];
    int mfc; // +0xfc
};


void* FUN_1423b3250(Object_1423b3250* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mfc |= 0x200;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mfc &= -0x201;
    return value2;
}
}   // namespace f4m_1423b3250

// @f4 0x1423b3300
namespace f4m_1423b3300 {
struct Flags_1423b3300 {
    char pad[0x148];
    uint8_t flags;
};

struct Target_1423b3300 {
    char pad[0xe0];
    Flags_1423b3300* data;
};

struct Owner_1423b3300 {
    char pad[0x60];
    Target_1423b3300* target;
};

struct StrRef_1423b3300 {
    const char* str;
};

void FUN_1422982b0(Target_1423b3300* t);

void FUN_1423b3300(Owner_1423b3300* self, void* unused, StrRef_1423b3300** name)
{
    Target_1423b3300* t = self->target;
    const char* s = (*name)->str;
    if (strcmp(s, "normal") == 0) {
        t->data->flags &= 0xbf;
    } else if (strcmp(s, "advanced") == 0) {
        t->data->flags |= 0x40;
    }
    FUN_1422982b0(t);
}
}   // namespace f4m_1423b3300

// @f4 0x1423b3380
namespace f4m_1423b3380 {
extern "C" bool FUN_142295270(void* self);
extern "C" void FUN_142284170(void* self, void* ptr, int64_t count);
extern "C" void FUN_1422982b0(void* self);

struct Cls_1423b3380 {
    uint8_t unk00[0x60];
    void* field60;
};

extern "C" void FUN_1423b3380(Cls_1423b3380* self, void* arg2, void** arg3)
{
    void* rbx = self->field60;
    void** rdi = arg3;
    if (!FUN_142295270(rbx)) {
        void* rdx = *rdi;
        void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0xe0);
        rdx = *reinterpret_cast<void**>(rdx);
        FUN_142284170(rcx, rdx, -1);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rbx) + 0xfc) |= 0x10000U;
        FUN_1422982b0(rbx);
    }
}
}   // namespace f4m_1423b3380

// @f4 0x1423b33d0
namespace f4m_1423b33d0 {
struct RefObj_1423b33d0 {
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Heap_1423b33d0 {
    uint8_t unk00[0x208];
    void* unk208;
};

struct Env_1423b33d0 {
    uint8_t unk00[0x10];
    Heap_1423b33d0* unk10;
};

struct Owner_1423b33d0 {
    uint8_t unk00[0x80];
    Env_1423b33d0* unk80;
};

struct Style_1423b33d0 {
    uint8_t unk00[0x149];
    uint8_t unk149;
};

struct Source_1423b33d0 {
    uint8_t unk00[0xe0];
    Style_1423b33d0* unkE0;
};

struct Node_1423b33d0 {
    uint8_t unk00[0xe0];
    Style_1423b33d0* unkE0;
    uint8_t unkE8[0x14];
    uint8_t unkFC;
};

struct Widget_1423b33d0 {
    uint8_t unk00[0x28];
    Owner_1423b33d0* unk28;
    uint8_t unk30[0x30];
    Node_1423b33d0* unk60;
};

RefObj_1423b33d0* FUN_1421abe60(void* heap, const char* text, uint32_t length, uint32_t flags);
void FUN_1421aca00(RefObj_1423b33d0* object);

static inline RefObj_1423b33d0* MakeText_1423b33d0(Widget_1423b33d0* widget, const char* text, uint32_t length)
{
    Heap_1423b33d0* heap = widget->unk28->unk80->unk10;
    void* pool = heap->unk208;
    return FUN_1421abe60(pool, text, length, 0);
}
struct TextRef_1423b33d0 {
    RefObj_1423b33d0* object;
};

static inline void AssignText_1423b33d0(Widget_1423b33d0* widget, RefObj_1423b33d0** out, const char* text, uint32_t length)
{
    TextRef_1423b33d0 result;
    result.object = MakeText_1423b33d0(widget, text, length);
    result.object->refCount += 2;
    RefObj_1423b33d0* previous = *out;
    if (--previous->refCount == 0)
        FUN_1421aca00(previous);
    *out = result.object;
    if (--result.object->refCount == 0)
        FUN_1421aca00(result.object);
}

void FUN_1423b33d0(Widget_1423b33d0* widget, RefObj_1423b33d0** out)
{
    if (!(widget->unk60->unkFC & 1)) {
        AssignText_1423b33d0(widget, out, "none", 4);
        return;
    }
    switch (widget->unk60->unkE0->unk149 & 3) {
    case 0:
        AssignText_1423b33d0(widget, out, "left", 4);
        break;
    case 1:
        AssignText_1423b33d0(widget, out, "right", 5);
        break;
    case 2:
        AssignText_1423b33d0(widget, out, "center", 6);
        break;
    }
}
}   // namespace f4m_1423b33d0

// @f4 0x1423b34a0
namespace f4m_1423b34a0 {
namespace Scaleform {
namespace Render {
namespace Text {
class DocView {
    enum {
        Flag_AutoSizeX = 1,
        Flag_AutoSizeY = 2,
        Flag_WordWrap = 8,
        AlignmentMask = 3,
        Reformat_Required = 1
    };

    unsigned char reserved[0x148];
    unsigned char layoutFlags;
    unsigned char alignmentFlags;
    unsigned char reservedTextFlags;
    unsigned char reformatFlags;

public:
    enum ViewAlignment { Align_Left, Align_Right, Align_Center };

    ViewAlignment GetAlignment() const
    {
        return static_cast<ViewAlignment>(alignmentFlags & AlignmentMask);
    }
    void SetAlignment(ViewAlignment alignment)
    {
        alignmentFlags = (alignmentFlags & ~AlignmentMask) | alignment;
        reformatFlags |= Reformat_Required;
    }
    bool IsWordWrap() const { return (layoutFlags & Flag_WordWrap) != 0; }
    void ClearAutoSizeX() { layoutFlags &= ~Flag_AutoSizeX; }
    void ClearAutoSizeY() { layoutFlags &= ~Flag_AutoSizeY; }
    void FUN_14228d020();
    void FUN_14228d040();
};
}
}

namespace GFx {
struct ASStringNode {
    const char* pData;
};

class ASString {
    ASStringNode* pNode;

public:
    const char* ToCStr() const { return pNode->pData; }
    bool operator==(const char* other) const { return strcmp(ToCStr(), other) == 0; }
};

class TextField {
    enum {
        Flag_AutoSize = 1,
        Flag_NeedUpdateLayout = 0x2000
    };

    unsigned char reserved[0xe0];

public:
    Render::Text::DocView* pDocument;

private:
    unsigned char reservedAfterDocument[0x14];
    unsigned int flags;

public:
    bool IsAutoSize() const { return (flags & Flag_AutoSize) != 0; }
    bool IsWordWrap() const { return pDocument->IsWordWrap(); }
    void SetAutoSize(bool enable)
    {
        if (enable)
            flags |= Flag_AutoSize;
        else
            flags &= ~Flag_AutoSize;
    }
    void SetAutoSizeX(bool enable)
    {
        if (enable)
            pDocument->FUN_14228d020();
        else
            pDocument->ClearAutoSizeX();
    }
    void SetDirtyFlag();
    void SetNeedUpdateLayoutFlag() { flags |= Flag_NeedUpdateLayout; }
};

namespace AS3 {
class Value;
namespace Instances {
namespace fl_text {
class TextField {
    unsigned char reserved[0x60];
    GFx::TextField* pTextField;

protected:
    void UpdateAutosizeSettings();

public:
    void autoSizeSet(const Value& result, const ASString& value);
};

// src: symbol map, Scaleform AS3 TextField autoSize setter
void TextField::autoSizeSet(const Value&, const ASString& value)
{
    typedef Render::Text::DocView DocView;
    GFx::TextField* field = pTextField;
    const bool oldAutoSize = field->IsAutoSize();
    const DocView::ViewAlignment oldAlignment = field->pDocument->GetAlignment();

    if (value == "none") {
        field->SetAutoSize(false);
        field->pDocument->SetAlignment(DocView::Align_Left);
    } else {
        field->SetAutoSize(true);
        if (value == "left")
            field->pDocument->SetAlignment(DocView::Align_Left);
        else if (value == "right")
            field->pDocument->SetAlignment(DocView::Align_Right);
        else if (value == "center")
            field->pDocument->SetAlignment(DocView::Align_Center);
    }

    if (oldAlignment != field->pDocument->GetAlignment() || oldAutoSize != field->IsAutoSize())
        UpdateAutosizeSettings();
    field->SetDirtyFlag();
}

inline void TextField::UpdateAutosizeSettings()
{
    GFx::TextField* field = pTextField;
    const bool autoSize = field->IsAutoSize();
    pTextField->SetAutoSizeX(autoSize && !field->IsWordWrap());
    if (autoSize)
        field->pDocument->FUN_14228d040();
    else
        field->pDocument->ClearAutoSizeY();
    field->SetNeedUpdateLayoutFlag();
    field->SetDirtyFlag();
}
}
}
}
}
}
}   // namespace f4m_1423b34a0

// @f4 0x1423b3680
namespace f4m_1423b3680 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// Lays out and draws the text of a text field.
class TextDocumentView
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint32_t unk138;
    uint32_t backgroundColor;   // alpha in the top byte
};

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocumentView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void backgroundColorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "backgroundColor" (property getter of the ActionScript class flash.text.TextField)
void TextField::backgroundColorGet(UInt32& result)
{
    result = pTextField->pDocument->backgroundColor & 0xFFFFFF;
}

}
}
}
}
}
}   // namespace f4m_1423b3680

// @f4 0x1423b36a0
#pragma push_macro("F4_TEXT_FIELD_DECL")
namespace f4m_1423b36a0 {
#ifndef F4_TEXT_FIELD_DECL
#define F4_TEXT_FIELD_DECL
namespace Scaleform { namespace GFx {
class TextField
{
public:
    void SetBackgroundColor(unsigned long);
    void SetBorderColor(unsigned long);
    void SetTextColor(unsigned long);
};
}}
#endif
struct Binding_1423b36a0 { unsigned char unknown[0x60]; Scaleform::GFx::TextField* field; };

void FUN_1423b36a0(Binding_1423b36a0* self, void*, unsigned long color)
{
    self->field->SetBackgroundColor(color);
}
}   // namespace f4m_1423b36a0
#pragma pop_macro("F4_TEXT_FIELD_DECL")

// @f4 0x1423b36b0
namespace f4m_1423b36b0 {
namespace Scaleform {
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    uint8_t GetAlpha() const { return channels.alpha; }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// Layout and look of the text.
class TextDocView
{
public:
    Color GetBackgroundColor() const { return backgroundColor; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint32_t unk138;
    Color backgroundColor;
};

class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void backgroundGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "background" (property getter of the ActionScript class flash.text.TextField)
void TextField::backgroundGet(bool& result)
{
    result = pField->pDocument->GetBackgroundColor().GetAlpha() != 0;
}

}
}
}
}
}
}   // namespace f4m_1423b36b0

// @f4 0x1423b36d0
namespace f4m_1423b36d0 {
namespace Scaleform {
namespace GFx {

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    void SetBackground(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void backgroundSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "background" (property setter of the ActionScript class flash.text.TextField)
void TextField::backgroundSet(const Value&, bool value)
{
    pTextField->SetBackground(value);
}

}
}
}
}
}
}   // namespace f4m_1423b36d0

// @f4 0x1423b36e0
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b36e0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b36e0
{
    unsigned char unknown[0x60];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b36e0(const Binding_1423b36e0* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b36e0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b36f0
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b36f0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b36f0
{
    unsigned char unknown[0x60];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b36f0(Binding_1423b36f0* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b36f0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b3700
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b3700 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b3700
{
    unsigned char unknown[0xa0];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b3700(const Binding_1423b3700* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b3700
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b3720
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b3720 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b3720
{
    unsigned char unknown[0xa0];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b3720(Binding_1423b3720* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b3720
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b3730
namespace f4m_1423b3730 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// Lays out and draws the text of a text field.
class TextDocumentView
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint32_t borderColor;   // alpha in the top byte
};

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocumentView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void borderColorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "borderColor" (property getter of the ActionScript class flash.text.TextField)
void TextField::borderColorGet(UInt32& result)
{
    result = pTextField->pDocument->borderColor & 0xFFFFFF;
}

}
}
}
}
}
}   // namespace f4m_1423b3730

// @f4 0x1423b3750
#pragma push_macro("F4_TEXT_FIELD_DECL")
namespace f4m_1423b3750 {
#ifndef F4_TEXT_FIELD_DECL
#define F4_TEXT_FIELD_DECL
namespace Scaleform { namespace GFx {
class TextField
{
public:
    void SetBackgroundColor(unsigned long);
    void SetBorderColor(unsigned long);
    void SetTextColor(unsigned long);
};
}}
#endif
struct Binding_1423b3750 { unsigned char unknown[0x60]; Scaleform::GFx::TextField* field; };

void FUN_1423b3750(Binding_1423b3750* self, void*, unsigned long color)
{
    self->field->SetBorderColor(color);
}
}   // namespace f4m_1423b3750
#pragma pop_macro("F4_TEXT_FIELD_DECL")

// @f4 0x1423b3760
namespace f4m_1423b3760 {
namespace Scaleform {
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    uint8_t GetAlpha() const { return channels.alpha; }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// Layout and look of the text.
class TextDocView
{
public:
    Color GetBorderColor() const { return borderColor; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    Color borderColor;
};

class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void borderGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "border" (property getter of the ActionScript class flash.text.TextField)
void TextField::borderGet(bool& result)
{
    result = pField->pDocument->GetBorderColor().GetAlpha() != 0;
}

}
}
}
}
}
}   // namespace f4m_1423b3760

// @f4 0x1423b3780
namespace f4m_1423b3780 {
namespace Scaleform {
namespace GFx {

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    void SetBorder(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void borderSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "border" (property setter of the ActionScript class flash.text.TextField)
void TextField::borderSet(const Value&, bool value)
{
    pTextField->SetBorder(value);
}

}
}
}
}
}
}   // namespace f4m_1423b3780

// @f4 0x1423b3790
namespace f4m_1423b3790 {
extern "C" {
    uint32_t FUN_142288800(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    void* unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_a;
    uint64_t unk_field_b;
    uint64_t unk_field_c;
    uint64_t unk_field_d;
    uint64_t unk_field_e;
    void* unk_field_f;
};

void FUN_1423b3790(TargetObject* self, uint32_t* out_param) {
    void* unk_ptr = *(void**)((uint8_t*)self + 0x60);
    void* arg_rcx = *(void**)((uint8_t*)unk_ptr + 0xe0);
    
    uint32_t result = FUN_142288800(arg_rcx);
    
    out_param[0] = result + 1;
}
}   // namespace f4m_1423b3790

// @f4 0x1423b37c0
namespace f4m_1423b37c0 {
// Same code as 0x14165a310 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80;
};

void FUN_142080fd0(void*, void*);

void FUN_1423b37c0(Object* apArg1, void* apArg2)
{
    FUN_142080fd0(apArg2, &apArg1->m80);
}
}   // namespace f4m_1423b37c0

// @f4 0x1423b37e0
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b37e0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b37e0
{
    unsigned char unknown[0x80];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b37e0(Binding_1423b37e0* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b37e0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b37f0
namespace f4m_1423b37f0 {
extern "C" {
    int32_t FUN_142293220(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    void* member;
};

void FUN_1423b37f0(TargetObject* self, void* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    int32_t result = FUN_142293220(target);
    *(int32_t*)out_ptr = result;
}
}   // namespace f4m_1423b37f0

// @f4 0x1423b3810
namespace f4m_1423b3810 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

unsigned int FUN_1422ff8e0(unsigned __int64);

void FUN_1423b3810(unsigned __int64 auiArg0, Arg1* apArg1)
{
	unsigned int r0 = FUN_1422ff8e0(auiArg0 + 0x40);
	unsigned __int64 v0 = r0;
	apArg1->u0 = (unsigned int)v0;
}
}   // namespace f4m_1423b3810

// @f4 0x1423b3830
namespace f4m_1423b3830 {
// Same code as 0x1417d9220 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58;
};

void FUN_142454a10(void*);

void FUN_1423b3830(Object* apArg1)
{
    FUN_142454a10(&apArg1->m58);
}
}   // namespace f4m_1423b3830

// @f4 0x1423b3840
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b3840 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b3840
{
    unsigned char unknown[0xc0];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b3840(const Binding_1423b3840* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b3840
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b3860
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b3860 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b3860
{
    unsigned char unknown[0xc0];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b3860(Binding_1423b3860* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b3860
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b3870
namespace f4m_1423b3870 {
struct Data_1423b3870 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b3870 { unsigned char unknown[0x60]; Data_1423b3870* data; };

void FUN_1423b3870(const Binding_1423b3870* self, unsigned char* result)
{
    *result = (self->data->flags & 0x10u) != 0;
}
}   // namespace f4m_1423b3870

// @f4 0x1423b3890
namespace f4m_1423b3890 {
struct Flags_1423b3890 { unsigned char unknown[0xfc]; unsigned bits; };
struct Owner_1423b3890 { unsigned char unknown[0x60]; Flags_1423b3890* flags; };

void FUN_1423b3890(Owner_1423b3890* self, void*, bool enabled)
{
    if (enabled)
        self->flags->bits |= 0x10u;
    else
        self->flags->bits &= ~0x10u;
}
}   // namespace f4m_1423b3890

// @f4 0x1423b38b0
namespace f4m_1423b38b0 {
struct Log_1423b38b0
{
    virtual ~Log_1423b38b0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b38b0 { unsigned char unknown[0x20]; Log_1423b38b0* log; };
struct Runtime_1423b38b0 { unsigned char unknown[0x80]; Services_1423b38b0* services; };
struct Binding_1423b38b0 { unsigned char unknown[0x28]; Runtime_1423b38b0* runtime; };
extern const char DAT_142f04ea0[];

void FUN_1423b38b0(const Binding_1423b38b0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f04ea0);
}
}   // namespace f4m_1423b38b0

// @f4 0x1423b38e0
namespace f4m_1423b38e0 {
struct Arg1;
struct Object;
struct Type2_60;
struct Type3_e0;
struct Type4_10;
struct Type5_28;
struct Type6_80;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x28];
	Type5_28* p28;
	char pad30[0x30];
	Type2_60* p60;
};

struct Type2_60
{
	char pad00[0xe0];
	Type3_e0* pe0;
};

struct Type3_e0
{
	char pad00[0x10];
	Type4_10* p10;
};

struct Type4_10
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned __int64 u38;
};

struct Type5_28
{
	char pad00[0x80];
	Type6_80* p80;
};

struct Type6_80
{
	char pad00[0x3a0];
	unsigned __int64 u3a0;
};

void FUN_1420dbef0(Type6_80*, Arg1*, unsigned __int64, unsigned int, unsigned __int64);
void FUN_1423b20f0(unsigned __int64, unsigned __int64, unsigned __int64);

Arg1* FUN_1423b38e0(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 0;
	unsigned __int64 v0 = apThis->p60->pe0->p10->u38;
	unsigned __int64 v1 = apThis->p60->pe0->p10->u30;
	FUN_1420dbef0(apThis->p28->p80, apArg1, apThis->p28->p80->u3a0, 0, 0);
	FUN_1423b20f0(apArg1->u0, v1, v0);
	return apArg1;
}
}   // namespace f4m_1423b38e0

// @f4 0x1423b3960
namespace f4m_1423b3960 {
struct Object;
struct Type1_60;
struct Type2_e0;
struct Type3_10;
struct Type4_28;
struct Type5_80;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type4_28* p28;
	char pad30[0x30];
	Type1_60* p60;
};

struct Type1_60
{
	char pad00[0xe0];
	Type2_e0* pe0;
};

struct Type2_e0
{
	char pad00[0x10];
	Type3_10* p10;
};

struct Type3_10
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned __int64 u38;
};

struct Type4_28
{
	char pad00[0x80];
	Type5_80* p80;
};

struct Type5_80
{
	char pad00[0x3a0];
	unsigned __int64 u3a0;
};

struct Arg1
{
	unsigned __int64 u0;
};

void FUN_1420dbef0(Type5_80*, Arg1*, unsigned __int64, unsigned int, unsigned __int64);
void FUN_1423b20f0(unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1423b3960(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->p60->pe0->p10->u38;
	unsigned __int64 v1 = apThis->p60->pe0->p10->u30;
	FUN_1420dbef0(apThis->p28->p80, apArg1, apThis->p28->p80->u3a0, 0, 0);
	FUN_1423b20f0(apArg1->u0, v1, v0);
}
}   // namespace f4m_1423b3960

// @f4 0x1423b3b10
namespace f4m_1423b3b10 {
struct Data_1423b3b10 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b3b10 { unsigned char unknown[0x60]; Data_1423b3b10* data; };

void FUN_1423b3b10(const Binding_1423b3b10* self, unsigned char* result)
{
    *result = (self->data->flags & 0x4u) != 0;
}
}   // namespace f4m_1423b3b10

// @f4 0x1423b3b30
namespace f4m_1423b3b30 {
namespace Scaleform {
namespace GFx {

// Layout and look of the text.
class TextDocView
{
public:
    enum { Mode_Password = 0x10 };
    enum { Change_Reformat = 0x02 };

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140;
    uint8_t modeFlags;
    uint8_t unk149, unk14A;
    uint8_t changeFlags;
};

class TextField
{
public:
    enum { Flag_Password = 0x04 };

    void SetDirtyFlag();
    bool IsPassword() const { return (flags >> 2) & 1; }
    void SetPassword(bool password)
    {
        TextDocView* const document = pDocument;
        if (password)
        {
            flags |= Flag_Password;
            document->modeFlags |= TextDocView::Mode_Password;
        }
        else
        {
            flags &= ~Flag_Password;
            document->modeFlags &= ~TextDocView::Mode_Password;
        }
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocView* pDocument;
    uint64_t unkE8, unkF0;
    uint32_t unkF8;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void displayAsPasswordSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "displayAsPassword" (property setter of the ActionScript class flash.text.TextField)
void TextField::displayAsPasswordSet(const Value&, bool value)
{
    GFx::TextField* const field = pField;
    if (field->IsPassword() != value)
    {
        field->SetPassword(value);
        field->pDocument->changeFlags |= TextDocView::Change_Reformat;
    }
    field->SetDirtyFlag();
}

}
}
}
}
}
}   // namespace f4m_1423b3b30

// @f4 0x1423b3b90
namespace f4m_1423b3b90 {
struct Style_1423b3b90 { unsigned char unknown[0x148]; unsigned char value; };
struct Field_1423b3b90 { unsigned char unknown[0xe0]; Style_1423b3b90* style; };
struct Entry_1423b3b90 { unsigned char unknown[0x60]; Field_1423b3b90* field; };

void FUN_1423b3b90(const Entry_1423b3b90* self, bool* result)
{
    *result = (self->field->style->value & 32) == 0;
}
}   // namespace f4m_1423b3b90

// @f4 0x1423b3bb0
namespace f4m_1423b3bb0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b3bb0;
struct Object2_1423b3bb0;
struct Object3_1423b3bb0;

struct Object_1423b3bb0
{
    uint8_t pad0[0x60];
    Object2_1423b3bb0* m60; // +0x60
};

struct Object2_1423b3bb0
{
    uint8_t pad0[0xe0];
    Object3_1423b3bb0* me0; // +0xe0
};

struct Object3_1423b3bb0
{
    uint8_t pad0[0x148];
    unsigned char m148; // +0x148
};


void* FUN_1423b3bb0(Object_1423b3bb0* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->me0->m148 &= -0x21;
        return value;
    }
    void* value3 = apArg1->m60;
    apArg1->m60->me0->m148 |= 0x20;
    return value3;
}
}   // namespace f4m_1423b3bb0
