// src/f4staging/f4blk_1423b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x1423b8010
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b8010 {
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
struct Binding_1423b8010
{
    unsigned char unknown[0x1e0];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b8010(const Binding_1423b8010* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b8010
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b8030
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b8030 {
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
struct Binding_1423b8030
{
    unsigned char unknown[0x1e0];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b8030(Binding_1423b8030* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b8030
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b8040
namespace f4m_1423b8040 {
struct Self;
struct Result;
void FUN_1423b8060(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423b8040(Self* self, Result** out)
{
    *out = 0;
    FUN_1423b8060(self, out);
    return out;
}
}   // namespace f4m_1423b8040

// @f4 0x1423b82d0
namespace f4m_1423b82d0 {
// The virtual interface the lookup goes through.
// src: reasoned name
struct LookupInterface
{
    virtual void Unused();     // vtable slot 0
    virtual void* GetEntry();  // vtable slot 1
};

// The map that carries the interface index.
// src: reasoned name
struct LookupMap
{
    char pad0[0x6D];
    unsigned char m_ucInterfaceIndex;  // +0x6D
};

// The owner of the map.
// src: reasoned name
struct LookupOwner
{
    char pad0[0x60];
    LookupMap* m_pField60;  // +0x60
};

// The object the interface resolves to (base sub-object at +0x38).
// src: reasoned name
struct LookupTarget
{
    char pad0[0x18];
    void* m_pField18;  // +0x18
};

// The record returned by FUN_1422931e0.
// src: reasoned name
struct LookupRecord
{
    char pad0[0x28];
    void* m_pField28;  // +0x28
};

// The result handed back to the caller.
// src: reasoned name
struct LookupResult
{
    void* m_pField0;  // +0x00
};

// Resolves the record from the object.  src: reasoned name
extern "C" void* FUN_1422931e0(void* aSource);

// Stores the record in the result.  src: reasoned name
extern "C" void FUN_1423ad920(LookupResult* aResult, void** aField);

// Resolves and stores the lookup record for the object.
// src: reasoned name
LookupResult* FUN_1423b82d0(LookupOwner* self, LookupResult* out)
{
    out->m_pField0 = NULL;

    LookupMap* map = self->m_pField60;
    LookupInterface* iface = (LookupInterface*)((char*)map + (size_t)map->m_ucInterfaceIndex * 4);
    void* entry = iface->GetEntry();

    LookupTarget* target = NULL;
    if (entry)
        target = (LookupTarget*)((char*)entry - 0x38);

    if (FUN_1422931e0(target->m_pField18) != NULL &&
        ((LookupRecord*)FUN_1422931e0(target->m_pField18))->m_pField28 != NULL)
    {
        LookupRecord* record = (LookupRecord*)FUN_1422931e0(target->m_pField18);
        FUN_1423ad920(out, &record->m_pField28);
    }
    return out;
}
}   // namespace f4m_1423b82d0

// @f4 0x1423b8340
namespace f4m_1423b8340 {
// src: PC_PDB_2019 0x1423b8340
// Scaleform::GFx::AS3::Instances::fl_text::TextField::styleSheetGet (the AS3 TextField.styleSheet getter):
// hands out the style sheet object kept with the text field's CSS data, if there is one.

namespace Scaleform { namespace GFx {

    class DisplayObject
    {
    public:
        virtual ~DisplayObject();
    };

    class TextField : public DisplayObject
    {
    public:
        struct CSSHolderBase
        {
            virtual ~CSSHolderBase();
        };

        CSSHolderBase* GetCSSData() const;
    };

namespace AS3 {

    template <class T>
    class SPtr
    {
    public:
        SPtr& operator=(const SPtr& other);

        T* pObject;    // 00
    };

    namespace Instances { namespace fl_text {
        class StyleSheet;
    } }

    // CSS data of an AS3 text field: keeps the AS3 StyleSheet object it came from.
    struct CSSHolder : public GFx::TextField::CSSHolderBase
    {
        char unk08[0x28 - 0x08];
        SPtr<Instances::fl_text::StyleSheet> pASStyleSheet;    // 28
    };

    class AvmTextFieldBase
    {
    public:
        virtual ~AvmTextFieldBase();
    };

    class AvmDisplayObjBase
    {
    public:
        virtual ~AvmDisplayObjBase();
        virtual AvmTextFieldBase* ToAvmTextFieldBase();
    };

    class AvmDisplayObj : public AvmDisplayObjBase
    {
    public:
        char unk08[0x18 - 0x08];
        DisplayObject* pDispObj;    // 18
        char unk20[0x38 - 0x20];
    };

    class AvmTextField : public AvmDisplayObj, public AvmTextFieldBase
    {
    public:
        GFx::TextField* GetTextField() const { return static_cast<GFx::TextField*>(pDispObj); }
    };

    // the AVM part of a display object lives AvmObjOffset * 4 bytes into it
    class DisplayObjectBaseView
    {
    public:
        AvmDisplayObjBase* GetAvmObjImpl() const { return (AvmDisplayObjBase*)((const unsigned int*)this + AvmObjOffset); }

        char unk00[0x6d];
        unsigned char AvmObjOffset;    // 6d
    };

    namespace Instances { namespace fl_text {
        class TextField
        {
        public:
            AvmTextField* GetAvmTextField() const
            {
                return static_cast<AvmTextField*>(pDispObj->GetAvmObjImpl()->ToAvmTextFieldBase());
            }

            void styleSheetGet(SPtr<StyleSheet>& result);

            char unk00[0x60];
            DisplayObjectBaseView* pDispObj;    // 60
        };

        void TextField::styleSheetGet(SPtr<StyleSheet>& result)
        {
            AvmTextField* ptxtDisp = GetAvmTextField();
            if (ptxtDisp->GetTextField()->GetCSSData() && static_cast<CSSHolder*>(ptxtDisp->GetTextField()->GetCSSData())->pASStyleSheet.pObject)
                result = static_cast<CSSHolder*>(ptxtDisp->GetTextField()->GetCSSData())->pASStyleSheet;
        }
    } }
}
} }
}   // namespace f4m_1423b8340

// @f4 0x1423b83b0
namespace f4m_1423b83b0 {
namespace Scaleform {
extern "C" const void* const DAT_142f04e80[];

class MemoryHeap {
public:
    struct AllocInfo;

private:
    struct VirtualMethods {
        void (*precedingMethods[10])();
        void* (*Alloc)(MemoryHeap*, size_t, const AllocInfo*);
    };
    const VirtualMethods* methods;

public:
    void* Alloc(size_t size, const AllocInfo* info) { return methods->Alloc(this, size, info); }
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace GFx { namespace Text {
class EditorKit {
    unsigned char editorState[0xa0];
    unsigned short Flags;

public:
    void SetReadOnly() { Flags |= 1; }
};
class StyleManager;
}}

namespace Render { namespace Text {
class DocView {
    unsigned char documentState[0xd8];
    GFx::Text::EditorKit* pEditorKit;

public:
    GFx::Text::EditorKit* GetEditorKit() const { return pEditorKit; }
};
}}

namespace GFx {
class AvmInteractiveObjBase;
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

class AvmInteractiveObjBase {
public:
    virtual ~AvmInteractiveObjBase();
};

class TextField {
public:
    struct CSSHolderBase {
        struct UrlZone;

        CSSHolderBase(const void* vt) : UrlZones(), Mice() { vftable = vt; }

    private:
        const void* vftable;
        struct UrlZoneArray {
            UrlZone* Data;
            size_t Size;
            size_t Capacity;

            UrlZoneArray() : Data(nullptr), Size(0), Capacity(0) {}
        };

        UrlZoneArray UrlZones;
        struct MouseState {
            unsigned Zone;
            bool Hovered;
            bool Pressed;

            MouseState() : Zone(0), Hovered(false), Pressed(false) {}
        };
        MouseState Mice[1];
    };

    CSSHolderBase* GetCSSData() const;
    void SetCSSData(CSSHolderBase* holder);
    void SetDirtyFlag();
    void CollectUrlZones();
    void UpdateUrlStyles();
    Render::Text::DocView* GetDocument() const { return pDocument; }
    void SetStyleSheetChanged() { TextFlags |= StyleSheetChanged; }

    AvmDisplayObjBase* GetAvmObj()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned char*>(this) +
                                                     AvmObjOffset * sizeof(uint32_t));
    }

private:
    enum { StyleSheetChanged = 0x10000 };
    unsigned char characterState[0x6d];
    unsigned char AvmObjOffset;
    unsigned char textState[0x72];
    Render::Text::DocView* pDocument;
    unsigned char documentState[0x14];
    unsigned TextFlags;
};

namespace AS3 {
template <int Stat> class RefCountBaseGC {
    unsigned char gcState[0x20];
    mutable unsigned long RefCount;
    void ReleaseInternal() const;

public:
    void Release() const
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T> class SPtr {
    T* pObject;

public:
    SPtr() : pObject(nullptr) {}
    ~SPtr() { Clear(); }
    SPtr& SetPtr(T* next);
    void Clear()
    {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = nullptr;
        }
    }
};

class AvmDisplayObj : public AvmDisplayObjBase {
    unsigned char avatarState[0x10];

protected:
    GFx::TextField* pDispObj;
};

class AvmInteractiveObj : public AvmDisplayObj {
    unsigned char interactiveState[0x18];
};

class AvmTextField : public AvmInteractiveObj, public AvmInteractiveObjBase {
public:
    GFx::TextField* GetTextField() const { return pDispObj; }
};

class Value;
namespace Instances { namespace fl_text {
class StyleSheet : public RefCountBaseGC<328> {};

struct CSSHolder : GFx::TextField::CSSHolderBase {
    SPtr<StyleSheet> pStyleSheet;

    CSSHolder() : GFx::TextField::CSSHolderBase(DAT_142f04e80) {}
};

class TextField {
    unsigned char objectState[0x60];
    GFx::TextField* pTextField;

public:
    void styleSheetSet(const Value&, StyleSheet* styleSheet);
};

// src: PC_PDB_2019 0x1423b83b0
void TextField::styleSheetSet(const Value&, StyleSheet* styleSheet)
{
    GFx::TextField* field = pTextField;
    AvmTextField* avm = static_cast<AvmTextField*>(field->GetAvmObj()->ToAvmInteractiveObjBase());
    if (styleSheet) {
        if (!field->GetCSSData()) {
            void* storage = DAT_146577eb0->Alloc(sizeof(CSSHolder), nullptr);
            CSSHolder* holder = storage ? new (storage) CSSHolder : nullptr;
            field->SetCSSData(holder);
        }
        static_cast<CSSHolder*>(avm->GetTextField()->GetCSSData())->pStyleSheet.SetPtr(styleSheet);
        GFx::Text::EditorKit* editor = field->GetDocument()->GetEditorKit();
        if (editor)
            editor->SetReadOnly();
        avm->GetTextField()->SetDirtyFlag();
    } else if (avm->GetTextField()->GetCSSData()) {
        static_cast<CSSHolder*>(avm->GetTextField()->GetCSSData())->pStyleSheet.Clear();
    }
    field->CollectUrlZones();
    field->UpdateUrlStyles();
    field->SetStyleSheetChanged();
}
}}
}
}
}
}   // namespace f4m_1423b83b0

// @f4 0x1423b8500
namespace f4m_1423b8500 {
struct Self;
struct Result;
void FUN_1423b8520(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423b8500(Self* self, Result** out)
{
    *out = 0;
    FUN_1423b8520(self, out);
    return out;
}
}   // namespace f4m_1423b8500

// @f4 0x1423b8520
namespace f4m_1423b8520 {
// Releases one reference on a refcounted object.  src: reasoned name
extern "C" void FUN_1420c6790(void* object);

// A refcounted object: the count and flag bits share the word at +0x20.
// src: reasoned name
struct TaggedObject
{
    uint8_t unknown000[0x20];   // 0x000
    uint32_t countAndFlags;     // 0x020
};

// The object that owns a tagged reference slot at +0x200.  src: reasoned name
struct TaggedOwner
{
    uint8_t unknown000[0x200];  // 0x000
    void* slot;                 // 0x200
};

// Copies the owner's tagged slot into another slot, taking one reference on the
// new object and releasing the slot's old value.  src: reasoned name
void FUN_1423b8520(TaggedOwner* self, void** other)
{
    if (&self->slot != other) {
        void* current = self->slot;
        if (current != NULL) {
            TaggedObject* object = (TaggedObject*)current;
            object->countAndFlags = (object->countAndFlags + 1) & 0x8fbfffff;
        }

        void* value = *other;
        if (value != NULL) {
            if (((uintptr_t)value & 1) != 0) {
                *other = (void*)((uintptr_t)value - 1);
            } else {
                TaggedObject* object = (TaggedObject*)value;
                if ((object->countAndFlags & 0x3fffff) != 0) {
                    object->countAndFlags = object->countAndFlags - 1;
                    FUN_1420c6790(object);
                }
            }
        }

        *other = self->slot;
    }
}
}   // namespace f4m_1423b8520

// @f4 0x1423b85a0
namespace f4m_1423b85a0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl { class Array; }
namespace fl_text {

class TextFormat
{
public:
    void tabStopsSet(const Value& result, fl::Array* value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    SPtr<fl::Array> tabStops;
};

// src: STRING "tabStops" (property setter of the ActionScript class flash.text.TextFormat)
void TextFormat::tabStopsSet(const Value&, fl::Array* value)
{
    tabStops.SetPtr(value);
}

}
}
}
}
}
}   // namespace f4m_1423b85a0

// @f4 0x1423b85b0
namespace f4m_1423b85b0 {
// src: PC_PDB_2019 0x1423b85b0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::targetGet (the AS3 TextFormat.target getter):
// a null target reads as the null string, anything else as the stored string.

namespace Scaleform { namespace GFx {

    class ASStringManager;

    // src: Scaleform GFx 4 (ASStringNode)
    class ASStringNode
    {
    public:
        void AddRef() { ++RefCount; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }
        void ReleaseNode();

        const char* pData;              // 00
        ASStringManager* pManager;      // 08
        ASStringNode* pNextAlloc;       // 10
        unsigned int RefCount;          // 18
        unsigned int HashFlags;         // 1C
        unsigned int Size;              // 20
        ASStringNode* pLower;           // 28
    };

    // src: Scaleform GFx 4 (ASStringManager, reduced)
    class ASStringManager
    {
    public:
        char unk00[0x68];
        ASStringNode NullStringNode;    // 68
    };

    // src: Scaleform GFx 4 (ASConstString / ASString)
    class ASConstString
    {
    public:
        ASStringManager* GetManager() const { return pNode->pManager; }

    protected:
        void AssignNode(ASStringNode* pnode)
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        ASStringNode* pNode;    // 00
    };

    class ASString : public ASConstString
    {
    public:
        void SetNull() { AssignNode(&GetManager()->NullStringNode); }
        void SetNode(ASStringNode* pnode) { AssignNode(pnode); }
    };

namespace AS3 {

    // src: Scaleform GFx 4 (AS3::Value, reduced)
    class Value
    {
    public:
        enum KindType
        {
            kString = 10,
            kObject = 12,
            kClass = 13,
            kFunction = 14,
            kThunkFunction = 15
        };

        KindType GetKind() const { return (KindType)(Flags & 0x1f); }
        bool IsString() const { return GetKind() == kString; }
        bool IsObject() const { return (unsigned int)(GetKind() - kObject) <= kThunkFunction - kObject; }
        bool IsNull() const { return (IsObject() || IsString()) && pValue == 0; }
        ASStringNode* GetStringNode() const { return (ASStringNode*)pValue; }

        unsigned int Flags;     // 00
        void* Bonus;            // 08
        void* pValue;           // 10
        void* pValue2;          // 18
    };

namespace Instances { namespace fl_text {

    class TextFormat
    {
    public:
        void targetGet(ASString& result);

        char unk00[0x208];
        Value mTarget;    // 208
    };

    void TextFormat::targetGet(ASString& result)
    {
        if (mTarget.IsNull())
            result.SetNull();
        else
            result.SetNode(mTarget.GetStringNode());
    }

} }
}
} }
}   // namespace f4m_1423b85b0

// @f4 0x1423b8610
namespace f4m_1423b8610 {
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
    void targetSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200;
    Value target;
};

// src: STRING "target" (property setter of the ActionScript class flash.text.TextFormat)
void TextFormat::targetSet(const Value&, const ASString& value)
{
    target.Assign(value);
}

}
}
}
}
}
}   // namespace f4m_1423b8610

// @f4 0x1423b8620
namespace f4m_1423b8620 {
extern "C" {
    int32_t FUN_1422948e0(void* param);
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

void FUN_1423b8620(TargetObject* self, void* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    int32_t result = FUN_1422948e0(target);
    *(int32_t*)out_ptr = result;
}
}   // namespace f4m_1423b8620

// @f4 0x1423b8640
#pragma push_macro("F4_TEXT_FIELD_DECL")
namespace f4m_1423b8640 {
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
struct Binding_1423b8640 { unsigned char unknown[0x60]; Scaleform::GFx::TextField* field; };

void FUN_1423b8640(Binding_1423b8640* self, void*, unsigned long color)
{
    self->field->SetTextColor(color);
}
}   // namespace f4m_1423b8640
#pragma pop_macro("F4_TEXT_FIELD_DECL")

// @f4 0x1423b8650
namespace f4m_1423b8650 {
struct Block_1423b8650
{
    uint64_t handle;
    long refCount;
    uint32_t unk0c;
};

struct RefObject_1423b8650
{
    uint8_t unk00[0x18];
    long refCount;
};

struct LocalRef_1423b8650
{
    uintptr_t tag;
};

struct Record_1423b8650
{
    uint8_t unk00[0x18];
    uintptr_t blockTag;
};

struct Provider_1423b8650
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void* find(uint32_t code, uint32_t flags) = 0;
};

struct SubC_1423b8650
{
    uint8_t unk00[0x208];
    void* factory;
};

struct SubB_1423b8650
{
    uint8_t unk00[0x10];
    SubC_1423b8650* subC;
    uint8_t unk18[0x18];
    Provider_1423b8650* provider;
};

struct SubA_1423b8650
{
    uint8_t unk00[0x80];
    SubB_1423b8650* subB;
};

struct Context_1423b8650
{
    uint8_t unk00[0x28];
    SubA_1423b8650* subA;
    uint8_t unk30[0x30];
    void* data60;
};

struct Allocator_1423b8650
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void Deallocate(void* ptr) = 0;
};

extern Allocator_1423b8650* DAT_146577eb0;

Record_1423b8650* FUN_1422fe140(void* source);
void FUN_1422fea30(Record_1423b8650* record, void* data);
void* FUN_1422ff8e0(Record_1423b8650* record);
LocalRef_1423b8650* FUN_1422ffc60(Record_1423b8650* record, LocalRef_1423b8650* out, uint32_t flags, void* context, bool cached);
RefObject_1423b8650* FUN_1421ac390(void* factory, void* target, uint64_t handle);
void FUN_1421aca00(RefObject_1423b8650* ref);
void FUN_1422fe250(Record_1423b8650* record);

void FUN_1423b8650(Context_1423b8650* self, RefObject_1423b8650** out)
{
    SubA_1423b8650* subA = self->subA;
    void* data60 = self->data60;
    Context_1423b8650* savedSelf = self;
    SubB_1423b8650* subB = subA->subB;
    RefObject_1423b8650** outSlot = out;

    Provider_1423b8650* provider = subB->provider;
    void* found = provider->find(0x28, 0);

    Record_1423b8650* record;
    if (found != 0)
        record = FUN_1422fe140(found);
    else
        record = 0;

    FUN_1422fea30(record, data60);
    void* context = FUN_1422ff8e0(record);

    SubB_1423b8650* subB2 = savedSelf->subA->subB;
    SubC_1423b8650* subC = subB2->subC;
    LocalRef_1423b8650 local;
    LocalRef_1423b8650* result = FUN_1422ffc60(record, &local, 0, context, true);

    void* factory = subC->factory;
    Block_1423b8650* block = (Block_1423b8650*)(result->tag & ~3ull);
    RefObject_1423b8650* fresh = FUN_1421ac390(factory, &block->unk0c, block->handle & 0x7fffffffffffffffULL);

    fresh->refCount += 2;
    RefObject_1423b8650* previous = *outSlot;
    if (--previous->refCount != 0)
    {
    }
    else
        FUN_1421aca00(previous);
    *outSlot = fresh;
    if (--fresh->refCount != 0)
    {
    }
    else
        FUN_1421aca00(fresh);

    Block_1423b8650* localBlock = (Block_1423b8650*)(local.tag & ~3ull);
    if (_InterlockedDecrement(&localBlock->refCount) != 0)
    {
    }
    else
        DAT_146577eb0->Deallocate(localBlock);

    if (record != 0)
    {
        Block_1423b8650* recordBlock = (Block_1423b8650*)(record->blockTag & ~3ull);
        if (_InterlockedDecrement(&recordBlock->refCount) != 0)
        {
        }
        else
            DAT_146577eb0->Deallocate(recordBlock);
        FUN_1422fe250(record);
        DAT_146577eb0->Deallocate(record);
    }
}
}   // namespace f4m_1423b8650

// @f4 0x1423b8790
namespace f4m_1423b8790 {
// AS3 text field string node: data at 0x00, manager 0x08,
// lower|next at 0x10, refcount at 0x18 // src: PDB 1.10.155
struct ASStringNode {
    const char     *data;
    void           *manager;
    union {
        ASStringNode *lower;
        ASStringNode *next;
    };
    unsigned int   refCount;
};

// Scaleform::GFx::ASString holds the wrapped node at pNode // src: PDB 1.10.155
struct ASString {
    ASStringNode *pNode;
};

// game functions called by the unit // src: PDB 1.10.155
ASString *FUN_142294760(void *pDispObj, ASString *outStr, bool ignoreFlag);
void FUN_1421aca00(ASStringNode *pNode);

// Scaleform::GFx::AS3::Instances::fl_text::TextField::textGet // src: PDB 1.10.155
void __fastcall FUN_1423b8790(void *pTextField, ASString *result)
{
    ASString textLocal;
    ASString *textOut =
        FUN_142294760(*(void **)((uint8_t *)pTextField + 0x60), &textLocal, false);
    ASStringNode *pNode = textOut->pNode;
    ++pNode->refCount;
    ASStringNode *oldNode = result->pNode;
    if (--oldNode->refCount == 0) {
        FUN_1421aca00(oldNode);
    }
    result->pNode = pNode;
    ASStringNode *tempNode = textLocal.pNode;
    if (--tempNode->refCount == 0) {
        FUN_1421aca00(tempNode);
    }
}
}   // namespace f4m_1423b8790

// @f4 0x1423b87e0
namespace f4m_1423b87e0 {
extern "C" {
    double FUN_142294950(void* param);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t unk_0x18;
    uint64_t unk_0x20;
    uint64_t unk_0x28;
    uint64_t unk_0x30;
    uint64_t unk_0x38;
    uint64_t unk_0x40;
    uint64_t unk_0x48;
    uint64_t unk_0x50;
    uint64_t unk_0x58;
    void* member_0x60;
};

void FUN_1423b87e0(TargetObject* self, double* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    double result = FUN_142294950(target);
    out_ptr[0] = result;
}
}   // namespace f4m_1423b87e0

// @f4 0x1423b8800
namespace f4m_1423b8800 {
namespace Scaleform {
namespace GFx {

// src: ASStringNode::ReleaseNode symbols and the string reference count.
class ASStringNode
{
public:
    const char* pData;
    const void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
};

// src: PC_PDB_2019 0x1423b8800
class ASConstString
{
protected:
    ASStringNode* pNode;
};

// src: PC_PDB_2019 0x1423b8800
class ASString : public ASConstString
{
public:
    ASString(const ASString& string)
    {
        pNode = string.pNode;
        ++pNode->RefCount;
    }

    ~ASString() throw();

    const char* ToCStr() const
    {
        return pNode->pData;
    }
};

void FUN_1421aca00(ASStringNode* node) throw();

inline ASString::~ASString() throw()
{
    if (--pNode->RefCount == 0) {
        FUN_1421aca00(pNode);
    }
}

// src: SetTextValue symbols and the HTML flag cleared for plain text.
class TextField
{
    // Unrecovered members.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t : 32;

public:
    unsigned long TextFlags;

    enum
    {
        Html = 1 << 1
    };
};

bool FUN_142299a50(TextField* field, const char* text, bool html, bool notify) throw();

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

// src: PC_PDB_2019 0x1423b8800
class InteractiveObject
{
    // Unrecovered members.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

protected:
    // src: Native text field used to update the displayed text.
    GFx::TextField* pDispObj;
};

} // namespace fl_display

namespace fl_text {

// src: PC_PDB_2019 0x1423b8800
class TextField : public fl_display::InteractiveObject
{
public:
    void textSet(const Value& result, const ASString& value);
};

// src: PC_PDB_2019 0x1423b8800
void TextField::textSet(const Value&, const ASString& value)
{
    GFx::TextField* field = pDispObj;
    field->TextFlags &= ~GFx::TextField::Html;

    ASString text(value);
    unsigned long flags = field->TextFlags;
    const char* contents = text.ToCStr();
    unsigned char html = static_cast<unsigned char>(flags >> 1) & 1;
    if (html == 1) {
        field->TextFlags = flags & ~(static_cast<unsigned long>(html) << 1);
    }
    FUN_142299a50(field, contents, false, true);
}

} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423b8800

// @f4 0x1423b8860
namespace f4m_1423b8860 {
extern "C" {
    double FUN_1422949a0(void* param);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t unk_0x18;
    uint64_t unk_0x20;
    uint64_t unk_0x28;
    uint64_t unk_0x30;
    uint64_t unk_0x38;
    uint64_t unk_0x40;
    uint64_t unk_0x48;
    uint64_t unk_0x50;
    uint64_t unk_0x58;
    void* member_0x60;
};

void FUN_1423b8860(TargetObject* self, double* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    double result = FUN_1422949a0(target);
    out_ptr[0] = result;
}
}   // namespace f4m_1423b8860

// @f4 0x1423b8880
namespace f4m_1423b8880 {
struct Log_1423b8880
{
    virtual ~Log_1423b8880();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b8880 { unsigned char unknown[0x20]; Log_1423b8880* log; };
struct Runtime_1423b8880 { unsigned char unknown[0x80]; Services_1423b8880* services; };
struct Binding_1423b8880 { unsigned char unknown[0x28]; Runtime_1423b8880* runtime; };
extern const char DAT_142f04fe8[];

void FUN_1423b8880(const Binding_1423b8880* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f04fe8);
}
}   // namespace f4m_1423b8880

// @f4 0x1423b88b0
namespace f4m_1423b88b0 {
struct Log_1423b88b0
{
    virtual ~Log_1423b88b0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b88b0 { unsigned char unknown[0x20]; Log_1423b88b0* log; };
struct Runtime_1423b88b0 { unsigned char unknown[0x80]; Services_1423b88b0* services; };
struct Binding_1423b88b0 { unsigned char unknown[0x28]; Runtime_1423b88b0* runtime; };
extern const char DAT_142f05028[];

void FUN_1423b88b0(const Binding_1423b88b0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f05028);
}
}   // namespace f4m_1423b88b0

// @f4 0x1423b88e0
namespace f4m_1423b88e0 {
struct Self;
struct Result;
void FUN_1423b8900(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423b88e0(Self* self, Result** out)
{
    *out = 0;
    FUN_1423b8900(self, out);
    return out;
}
}   // namespace f4m_1423b88e0

// @f4 0x1423b8900
namespace f4m_1423b8900 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template<int Stat>
class RefCountBaseGC {
    void ReleaseInternal() const throw();
public:
    char pad00[0x20];
    mutable unsigned int RefCount;

    void Release() const {
        unsigned int rc = RefCount;
        if (rc & 0x3FFFFFu) {
            RefCount = rc - 1;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
};

template<class T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
    ~SPtr() {
        if (pObject) {
            if ((unsigned __int64)pObject & 1) {
                pObject = (T*)((unsigned __int64)pObject - 1);
            } else {
                pObject->Release();
            }
        }
    }

    SPtr& operator=(const SPtr& other) {
        T* p = other.pObject;
        if (&other != this) {
            if (p) {
                ++p->RefCount;
                p->RefCount &= 0x8FBFFFFFu;
                p = other.pObject;
            }
            if (pObject) {
                if ((unsigned __int64)pObject & 1) {
                    pObject = (T*)((unsigned __int64)pObject - 1);
                } else {
                    pObject->Release();
                    p = other.pObject;
                }
            }
            pObject = p;
        }
        return *this;
    }
};

namespace Instances {
namespace fl_text {
class TextFormat : public Object {
};
}
}

class CheckResult {
public:
    bool Result;
};

class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    Object* VObj;
    void* VObj2;
};

struct StyleSheet_1423b8900;

class VM {
    friend struct StyleSheet_1423b8900;
    CheckResult constructBuiltinObject(SPtr<Object>& result, const char* name, unsigned int argc, const Value* argv) throw();
};

class CSSTextFormatLoader {
public:
    static void Process(Instances::fl_text::TextFormat* tf, Object* styleObject) throw();
};

struct Traits_1423b8900 {
    char pad00[0x80];
    VM* pVM;
};

struct StyleSheet_1423b8900 {
    char pad00[0x28];
    Traits_1423b8900* pTraits;

    void transform_1423b8900(SPtr<Object>& result, const Value& styleObject);
};

void StyleSheet_1423b8900::transform_1423b8900(SPtr<Object>& result, const Value& styleObject) {
    unsigned int kind = styleObject.Flags & 0x1Fu;
    if (kind < 12u || kind > 15u) {
        return;
    }
    Object* obj = styleObject.VObj;
    if (!obj) {
        return;
    }
    SPtr<Object> tf;
    pTraits->pVM->constructBuiltinObject(tf, "flash.text.TextFormat", 0, 0);
    CSSTextFormatLoader::Process(static_cast<Instances::fl_text::TextFormat*>(tf.pObject), obj);
    result = tf;
}

}
}
}
}   // namespace f4m_1423b8900

// @f4 0x1423b89f0
namespace f4m_1423b89f0 {
struct Obj_1423b89f0
{
    char pad00[0x18];
    int refCount;
};

struct Pool_1423b89f0
{
    char pad00[0x208];
    void* factory;                  // 0x208
};

struct Inner_1423b89f0
{
    char pad00[0x10];
    Pool_1423b89f0* pool;           // 0x10
};

struct Mid_1423b89f0
{
    char pad00[0x80];
    Inner_1423b89f0* inner;         // 0x80
};

void FUN_1421aca00(Obj_1423b89f0* obj);
Obj_1423b89f0* FUN_1421abe60(void* factory, const char* name, size_t length, int flags);
bool FUN_142295830(void* source);

struct Owner_1423b89f0
{
    void FUN_1423b89f0(Obj_1423b89f0** out);

    char pad00[0x28];
    Mid_1423b89f0* mid;             // 0x28
    char pad30[0x30];
    void* source;                   // 0x60
};

void Owner_1423b89f0::FUN_1423b89f0(Obj_1423b89f0** out)
{
    Pool_1423b89f0* pool = mid->inner->pool;
    const char* name = FUN_142295830(source) ? "dynamic" : "input";
    Obj_1423b89f0* result = FUN_1421abe60(pool->factory, name, strlen(name), 0);
    result->refCount += 2;
    Obj_1423b89f0* old = *out;
    if (--old->refCount == 0)
        FUN_1421aca00(old);
    *out = result;
    if (--result->refCount == 0)
        FUN_1421aca00(result);
}
}   // namespace f4m_1423b89f0

// @f4 0x1423b8a80
namespace f4m_1423b8a80 {
struct Flags_1423b8a80
{
    char pad00[0xa0];
    uint16_t flags;                 // 0xa0
};

struct Part_1423b8a80
{
    char pad00[0xd8];
    Flags_1423b8a80* flagsOwner;    // 0xd8
    char pad0e0[0x14b - 0xe0];
    uint8_t stateFlags;             // 0x14b
};

struct Target_1423b8a80
{
    char pad00[0xe0];
    Part_1423b8a80* part;           // 0xe0
};

struct Temp_1423b8a80
{
    void* object;                   // 0x00
};

struct Message_1423b8a80
{
    const char* name;
};

bool FUN_142295270(Target_1423b8a80* target) throw();
Flags_1423b8a80** FUN_1422927a0(Target_1423b8a80* target, Temp_1423b8a80* temp) throw();
void FUN_14210ec90(void* object) throw();

struct Handler_1423b8a80
{
    void FUN_1423b8a80(void* unused, Message_1423b8a80** message);

    char pad00[0x60];
    Target_1423b8a80* target;       // 0x60
};

void Handler_1423b8a80::FUN_1423b8a80(void* unused, Message_1423b8a80** message)
{
    const char* name = (*message)->name;
    Target_1423b8a80* t = target;
    if (strcmp(name, "dynamic") == 0)
    {
        Flags_1423b8a80* f = t->part->flagsOwner;
        if (f)
            f->flags |= 1;
    }
    else if (strcmp(name, "input") == 0)
    {
        if (!FUN_142295270(t))
        {
            Temp_1423b8a80 temp;
            Flags_1423b8a80* f = *FUN_1422927a0(t, &temp);
            if (temp.object)
                FUN_14210ec90(temp.object);
            f->flags &= 0xfffe;
        }
    }
    t->part->stateFlags |= 1;
}
}   // namespace f4m_1423b8a80

// @f4 0x1423b8b50
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b8b50 {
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
struct Binding_1423b8b50
{
    unsigned char unknown[0x228];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b8b50(const Binding_1423b8b50* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b8b50
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b8b70
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b8b70 {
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
struct Binding_1423b8b70
{
    unsigned char unknown[0x228];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b8b70(Binding_1423b8b70* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b8b70
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b8b80
namespace f4m_1423b8b80 {
namespace Scaleform { namespace GFx {
class ASStringManager;
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
    const char* pData;          // 00
    ASStringManager* pManager;  // 08
    uint64_t unk10;
    int RefCount;               // 18
};
class ASStringManager {
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
    uint8_t pad[0x68];
    ASStringNode NullStringNode;   // 68
};
class ASString {
public:
    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* node) {
        node->AddRef();
        pNode->Release();
        pNode = node;
    }
    ASStringNode* pNode;
};
namespace AS3 {
class Value {
public:
    unsigned GetKindRaw() const { return Flags & 0x1f; }
    bool IsNullObject() const {
        unsigned k = GetKindRaw();
        return (k - 12 <= 3 || k == 10) && pNode == 0;
    }
    uint32_t Flags;     // 00
    void* Bonus;        // 08
    ASStringNode* pNode;   // 10 (string node / object pointer)
    void* v2;           // 18
};
namespace Instances { namespace fl_text {
class TextFormat {
public:
    void urlGet(ASString& result);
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
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    Value url;   // 248
};
}}
}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1423b8b80
void Instances::fl_text::TextFormat::urlGet(ASString& result) {
    if (url.IsNullObject())
        result.AssignNode(result.GetManager()->GetNullStringNode());
    else
        result.AssignNode(url.pNode);
}
}   // namespace f4m_1423b8b80

// @f4 0x1423b8be0
namespace f4m_1423b8be0 {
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
    void urlSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240;
    Value url;
};

// src: STRING "url" (property setter of the ActionScript class flash.text.TextFormat)
void TextFormat::urlSet(const Value&, const ASString& value)
{
    url.Assign(value);
}

}
}
}
}
}
}   // namespace f4m_1423b8be0

// @f4 0x1423b8bf0
namespace f4m_1423b8bf0 {
struct Data_1423b8bf0 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b8bf0 { unsigned char unknown[0x60]; Data_1423b8bf0* data; };

void FUN_1423b8bf0(const Binding_1423b8bf0* self, unsigned char* result)
{
    *result = (self->data->flags & 0x100u) != 0;
}
}   // namespace f4m_1423b8bf0

// @f4 0x1423b8c10
namespace f4m_1423b8c10 {
namespace Scaleform {
namespace GFx {

class EditorKit
{
public:
    enum { Flag_RichClipboard = 0x04 };

    void SetRichClipboard(bool enabled)
    {
        if (enabled)
            flags |= Flag_RichClipboard;
        else
            flags &= ~Flag_RichClipboard;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98;
    uint16_t flags;
};

// Layout and look of the text.
class TextDocView
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0;
    EditorKit* pEditorKit;
};

class TextField
{
public:
    enum { Flag_RichClipboard = 0x100 };

    bool UsesRichClipboard() const { return (flags >> 8) & 1; }
    void SetUseRichClipboard(bool enabled)
    {
        if (enabled)
            flags |= Flag_RichClipboard;
        else
            flags &= ~Flag_RichClipboard;
        if (pDocument->pEditorKit)
            pDocument->pEditorKit->SetRichClipboard(UsesRichClipboard());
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
    void useRichTextClipboardSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "useRichTextClipboard" (property setter of the ActionScript class flash.text.TextField)
void TextField::useRichTextClipboardSet(const Value&, bool value)
{
    pField->SetUseRichClipboard(value);
}

}
}
}
}
}
}   // namespace f4m_1423b8c10

// @f4 0x1423b8c70
namespace f4m_1423b8c70 {
namespace Scaleform {
namespace GFx {

// Lays out and draws the text of a text field.
class TextDocumentView
{
public:
    enum { Flag_WordWrap = 0x08 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140;
    uint8_t flags;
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
    void wordWrapGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "wordWrap" (property getter of the ActionScript class flash.text.TextField)
void TextField::wordWrapGet(bool& result)
{
    result = (pTextField->pDocument->flags & TextDocumentView::Flag_WordWrap) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423b8c70

// @f4 0x1423b8c90
namespace f4m_1423b8c90 {
uint64_t FUN_1422982b0(uint64_t);
uint64_t FUN_142284870(uint64_t);
uint64_t FUN_1423b30e0(uint64_t);
uint64_t FUN_14228dfb0(uint64_t);

uint64_t FUN_1423b8c90(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x148);
    if (!(((static_cast<uint8_t>(static_cast<uint32_t>(value3)) >> 3) & 1) == static_cast<uint8_t>(arg3))) {
        if (!(static_cast<uint8_t>(arg3) == 0)) {
            const uint64_t callResult1 = FUN_14228dfb0(value2);
            const uint64_t callResult2 = FUN_1423b30e0(arg1);
            return FUN_1422982b0(value1);
        }
        const uint64_t callResult1 = FUN_142284870(value2);
        const uint64_t callResult2 = FUN_1423b30e0(arg1);
        return FUN_1422982b0(value1);
    }
    return FUN_1422982b0(value1);
}
}   // namespace f4m_1423b8c90

// @f4 0x1423b8cf0
namespace f4m_1423b8cf0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double FUN_1421ae900(void* first, Object* object, Source* source);
void FUN_1420872e0(void* context, uint32_t* count, double* amount);
extern int DAT_146592628;
extern void (*DAT_146592620)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423b8cf0(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = FUN_1421ae900(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        FUN_1420872e0(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        DAT_146592620(DAT_146592628 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423b8cf0

// @f4 0x1423b8d80
namespace f4m_1423b8d80 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146592630;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b8d80(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592630)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b8d80

// @f4 0x1423b8df0
namespace f4m_1423b8df0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double FUN_1421ae900(void* first, Object* object, Source* source);
void FUN_1420872e0(void* context, uint32_t* count, double* amount);
extern int DAT_146592648;
extern void (*DAT_146592640)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423b8df0(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = FUN_1421ae900(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        FUN_1420872e0(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        DAT_146592640(DAT_146592648 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423b8df0

// @f4 0x1423b8e80
namespace f4m_1423b8e80 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f05a90;
extern const void* const DAT_142f07920[];
extern const void* const DAT_142f07980[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class SoundMixer
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundMixer(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f07920;
    }
    static Pickable<SoundMixer> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class SoundMixer;
}}

namespace Classes { namespace fl_media {
class SoundMixer
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundMixer(ClassTraits::fl_media::SoundMixer& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f07980;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f05a90 (TypeInfo "SoundMixer", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::SoundMixer> ClassTraits::fl_media::SoundMixer::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SoundMixer> ctr(new (mh) SoundMixer(vm, DAT_142f05a90));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_media::SoundMixer> itr(static_cast<InstanceTraits::fl_media::SoundMixer*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f05a90) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_media::SoundMixer> cl(new (mh) Classes::fl_media::SoundMixer(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423b8e80

// @f4 0x1423b8f70
namespace f4m_1423b8f70 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146592650;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423b8f70(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592650)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423b8f70

// @f4 0x1423b8fe0
namespace f4m_1423b8fe0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double FUN_1421ae900(void* first, Object* object, Source* source);
void FUN_1420872e0(void* context, uint32_t* count, double* amount);
extern int DAT_146592668;
extern void (*DAT_146592660)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423b8fe0(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = FUN_1421ae900(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        FUN_1420872e0(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        DAT_146592660(DAT_146592668 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423b8fe0
