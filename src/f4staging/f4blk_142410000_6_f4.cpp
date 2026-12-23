// src/f4staging/f4blk_142410000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <cstring>
#include <intrin.h>

// @f4 0x142416070
namespace f4m_142416070 {
// Scaleform GFx ActionScript 3: TextFieldEx.setImageSubstitutions(textField, substInfo).

namespace Scaleform {

class MemoryHeap
{
public:
    virtual void CreateArena(size_t arena, void* systemAllocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* description);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const void* info);
    virtual void* AllocAligned(size_t size, size_t alignment, const void* info);
    virtual void* Realloc(void* oldPointer, size_t newSize);
    virtual void* AllocAutoHeap(const void* pointer, size_t size, const void* info);
    virtual void Free(void* pointer);
};

}  // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Render {
namespace Text {

class DocView
{
public:
    // Replaces character sequences of the text with images.
    struct ImageSubstitutor
    {
        struct Element;

        // The element array (ArrayLH<Element>).
        struct ElementArray
        {
            ~ElementArray();

            Element* data;
            size_t size;
            size_t capacity;
        };

        void operator delete(void* pointer) { DAT_146577eb0->Free(pointer); }

        ElementArray elements;
    };

    void SetCompleteReformatRequired() { reformatFlags |= 2; }

    void* vtable;
    void* documentFields[5];
    ImageSubstitutor* imageSubstitutor;
    uint8_t layoutFields[0x113];
    uint8_t reformatFlags;
};

}  // namespace Text
}  // namespace Render
}  // namespace Scaleform

void FUN_142067270(Scaleform::Render::Text::DocView::ImageSubstitutor::ElementArray* elements);

inline Scaleform::Render::Text::DocView::ImageSubstitutor::ElementArray::~ElementArray()
{
    FUN_142067270(this);
}

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--refCount == 0)
            ReleaseNode();
    }

    const char* data;
    void* manager;
    ASStringNode* nextAlloc;
    uint32_t refCount;
    uint32_t hashFlags;
    size_t size;
};

class ASString
{
public:
    ~ASString() { node->Release(); }
    const char* ToCStr() const { return node->data; }

    ASStringNode* node;
};

class DisplayObjectBase;

template <class T>
class LogBase
{
public:
    void LogScriptWarning(const char* format, ...) const;

    void* vtable;
};

namespace AS3 {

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

}  // namespace AS3

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();

    int32_t refCount;
    void* heap;
};

class DisplayObject : public RefCountNTSImpl, public LogBase<DisplayObjectBase>
{
public:
    ASString GetName() const;
};

class TextField : public DisplayObject
{
public:
    void ClearIdImageDescAssoc();
    void SetDirtyFlag();

    AS3::AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<AS3::AvmDisplayObjBase*>(
            reinterpret_cast<uint8_t*>(const_cast<TextField*>(this)) + static_cast<size_t>(avmObjOffset) * 4);
    }
    AS3::AvmTextFieldBase* GetAvmTextField() const { return GetAvmObjImpl()->ToAvmTextFieldBase(); }


    void* displayFields[9];
    uint8_t depthFields[5];
    uint8_t avmObjOffset;
    uint8_t flagFields[0x72];
    Render::Text::DocView* document;
};

namespace AS3 {

class VM;

namespace ClassTraits {
class Traits;
}

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kVTableInd,
        kMethodInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction
    };

    KindType GetKind() const { return static_cast<KindType>(flags & 0x1f); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsObject() const { const KindType kind = GetKind(); return kind >= kObject && kind <= kThunkFunction; }
    bool IsString() const { return GetKind() == kString; }
    bool IsNull() const { return (IsObject() || IsString()) && object == 0; }
    bool IsNullOrUndefined() const { return IsNull() || IsUndefined(); }

    uint32_t flags;
    void* bonus;
    void* object;
};

namespace Impl {
class SparseArray
{
public:
    size_t GetSize() const { return length; }
    const Value& At(size_t index) const;

    size_t length;
};
}  // namespace Impl

namespace Instances {
namespace fl {
class Array
{
public:
    size_t GetSize() const { return elements.GetSize(); }
    const Value& At(size_t index) const { return elements.At(index); }

    void* objectFields[8];
    Impl::SparseArray elements;
};
}  // namespace fl

namespace fl_text {
class TextField
{
public:
    GFx::TextField* GetTextField() const { return displayObject; }

    void* objectFields[12];
    GFx::TextField* displayObject;
};
}  // namespace fl_text
}  // namespace Instances

class VM
{
public:
    enum ErrorID
    {
        eNullArgumentError = 1507
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID id;
        ASString message;
    };

    bool IsOfType(const Value& value, const ClassTraits::Traits& traits) const;
    const ClassTraits::Traits& GetClassTraitsArray() const { return *arrayTraits; }

    void* runtimeFields[67];
    ClassTraits::Traits* arrayTraits;
};

class AvmInteractiveObj : public AvmDisplayObjBase
{
public:
    void* displayFields[6];
};

class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
{
public:
    void ProceedImageSubstitution(VM& vm, int index, const Value& substitution);
};

namespace ClassTraits {
class Traits
{
public:
    void* traitsFields[16];
    VM* vm;
};
}  // namespace ClassTraits

namespace Classes {
namespace fl_gfx {

class TextFieldEx
{
public:
    VM& GetVM() const { return *traits->vm; }

    void setImageSubstitutions(const Value& result, Instances::fl_text::TextField* textField, const Value& substInfo);

    void* objectFields[5];
    ClassTraits::Traits* traits;
};

}  // namespace fl_gfx
}  // namespace Classes
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

void FUN_1420d83e0(Scaleform::GFx::AS3::VM& vm, const Scaleform::GFx::AS3::VM::Error& error);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Classes {
namespace fl_gfx {

// src: RTTI (decorated name in the symbol map) 0x142416070
void TextFieldEx::setImageSubstitutions(const Value& result, Instances::fl_text::TextField* textField,
                                        const Value& substInfo)
{
    if (!textField)
    {
        FUN_1420d83e0(GetVM(), VM::Error(VM::eNullArgumentError, GetVM()));
        return;
    }

    GFx::TextField* display = textField->GetTextField();
    VM& vm = GetVM();
    if (substInfo.IsNullOrUndefined())
    {
        display->ClearIdImageDescAssoc();
        Render::Text::DocView* view = display->document;
        delete view->imageSubstitutor;
        view->imageSubstitutor = 0;
        display->document->SetCompleteReformatRequired();
        display->SetDirtyFlag();
        return;
    }

    if (substInfo.IsObject())
    {
        const Instances::fl::Array* substitutions = static_cast<const Instances::fl::Array*>(substInfo.object);
        if (vm.IsOfType(substInfo, vm.GetClassTraitsArray()))
        {
            for (size_t index = 0, count = substitutions->GetSize(); index < count; ++index)
            {
                const Value& element = substitutions->At(index);
                if (element.IsObject())
                {
                    AvmTextField* avmTextField = static_cast<AvmTextField*>(display->GetAvmTextField());
                    avmTextField->ProceedImageSubstitution(vm, static_cast<int>(index), element);
                }
            }
        }
        else if (substInfo.IsObject())
        {
            AvmTextField* avmTextField = static_cast<AvmTextField*>(display->GetAvmTextField());
            avmTextField->ProceedImageSubstitution(vm, 0, substInfo);
        }
    }
    else
    {
        display->LogScriptWarning(
            "%s.setImageSubstitutions() failed: parameter should be either 'null', object or array",
            display->GetName().ToCStr());
    }
}

}  // namespace fl_gfx
}  // namespace Classes
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142416070

// @f4 0x142416320
namespace f4m_142416320 {
// src: PC_PDB_2019 0x142416320
// TextFieldEx.setInactiveSelectionTextColor: throws a null-argument error without a text field; with the VM's
// extensions on, sets the colour of an unfocused selection's text on the field's editor.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    char pad00[0x18];
    int RefCount;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace Text
{
class EditorKit
{
public:
    void SetInactiveSelectTextColor(unsigned long color)
    {
        InactiveSelectionTextColor = color;
        InvalidateSelectionColors();
    }

protected:
    void InvalidateSelectionColors();

public:
    char pad00[0x9c];
    unsigned long InactiveSelectionTextColor;
};

class DocView
{
public:
    EditorKit* GetEditorKit() const { return pEditorKit; }

    char pad00[0xd8];
    EditorKit* pEditorKit;
};
}

class TextField
{
public:
    Text::EditorKit* GetEditorKit() const { return pDocument->GetEditorKit(); }

    char pad00[0xe0];
    Text::DocView* pDocument;
};

namespace AS3
{
class VM
{
public:
    enum ErrorID
    {
        eNullArgumentError = 1507
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };


    char pad00[0x3c0];
    bool ExtensionsEnabled;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char pad00[0x80];
    VM* pVM;
};

class Value;

class Class
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    char pad00[0x28];
    Traits* pTraits;
};

namespace Instances
{
namespace fl_text
{
class TextField
{
public:
    GFx::TextField* GetTextField() const { return pDispObj; }

    char pad00[0x60];
    GFx::TextField* pDispObj;
};
}
}

void FUN_1420d83e0(VM* apVM, const VM::Error& arError);  // VM::ThrowError

namespace Classes
{
namespace fl_gfx
{
class TextFieldEx : public Class
{
public:
    void setInactiveSelectionTextColor(const Value& result, Instances::fl_text::TextField* textField,
                                       unsigned long selColor);
};

void TextFieldEx::setInactiveSelectionTextColor(const Value& result, Instances::fl_text::TextField* textField,
                                                unsigned long selColor)
{
    if (!textField)
    {
        VM& vm = GetVM();
        FUN_1420d83e0(&vm, VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    if (!GetVM().ExtensionsEnabled)
        return;
    GFx::TextField* ptf = textField->GetTextField();
    Text::EditorKit* peditor = ptf->GetEditorKit();
    if (peditor)
        peditor->SetInactiveSelectTextColor(selColor);
}
}
}
}
}
}
}   // namespace f4m_142416320

// @f4 0x1424165e0
namespace f4m_1424165e0 {
// src: PC_PDB_2019 0x1424165e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

    // src: PDB 1.10.155 (member, operator->, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members, ViewTextAutoSize, SetTextAutoSize, SetReformatReq)
            class DocView
            {
            public:
                enum ViewTextAutoSize
                {
                    TAS_None = 0,
                    TAS_Shrink = 1,
                    TAS_Fit = 2
                };

                // bit 0 of RTFlags asks for a reformat
                void SetReformatReq() { RTFlags |= 0x1; }

                // the auto-size mode sits in bits 4 and 5 of AlignProps
                void SetTextAutoSize(ViewTextAutoSize tas)
                {
                    AlignProps = (unsigned char)((AlignProps & ~(0x3 << 4)) | ((tas & 0x3) << 4));
                    SetReformatReq();
                }

                uint8_t unknown000[0x149];
                unsigned char AlignProps;
                unsigned char FlagsEx;
                unsigned char RTFlags;
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetBuffer)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* GetBuffer() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (base, destructor, operator==)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }

            bool operator==(const char* str) const { return SFstrcmp(GetBuffer(), str) == 0; }
        };

        // src: PDB 1.10.155 (layout)
        class DisplayObject
        {
        public:
            uint8_t unknown000[0x90];
        };

        // src: PDB 1.10.155 (base, layout)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x48];
        };

        // src: PDB 1.10.155 (base, member, SetTextAutoSize, SetDirtyFlag)
        class TextField : public InteractiveObject
        {
        public:
            void SetTextAutoSize(Render::Text::DocView::ViewTextAutoSize va) { pDocument->SetTextAutoSize(va); }
            void SetDirtyFlag();

            uint8_t unknown0d8[0x8];
            Ptr<Render::Text::DocView> pDocument;
        };

        namespace AS3
        {
            class Value;

            // src: PDB 1.10.155 (ErrorID value, Error with its members and constructor, ThrowArgumentError)
            class VM
            {
            public:
                enum ErrorID
                {
                    eNullArgumentError = 0x5e3
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void FUN_1420d83e0(const Error& error);   // VM::ThrowArgumentError (src: PDB 1.10.155)
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                Traits* pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (base, member)
            class ASVM : public VM
            {
            public:
                uint8_t unknown000[0x3c0];
                bool ExtensionsEnabled;
            };

            namespace Instances
            {
                namespace fl_text
                {
                    // src: PDB 1.10.155 (member, GetTextField)
                    class TextField : public Object
                    {
                    public:
                        GFx::TextField* GetTextField() const { return static_cast<GFx::TextField*>(pDispObj.GetPtr()); }

                        uint8_t unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };
                }
            }
        }

        namespace AS3
        {
            namespace Classes
            {
                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (base, setTextAutoSize)
                    class TextFieldEx : public Class
                    {
                    public:
                        void setTextAutoSize(const Value& result, Instances::fl_text::TextField* textField, const ASString& autoSize);
                    };

                    void TextFieldEx::setTextAutoSize(const Value& result, Instances::fl_text::TextField* textField, const ASString& autoSize)
                    {
                        if (!textField)
                        {
                            GetVM().FUN_1420d83e0(VM::Error(VM::eNullArgumentError, GetVM()));
                            return;
                        }

                        // the gfx extensions must be on
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        if (vm.ExtensionsEnabled)
                        {
                            GFx::TextField* field = textField->GetTextField();
                            if (autoSize == "none")
                            {
                                field->SetTextAutoSize(Render::Text::DocView::TAS_None);
                            }
                            else
                            {
                                if (autoSize == "shrink")
                                {
                                    field->SetTextAutoSize(Render::Text::DocView::TAS_Shrink);
                                }
                                else if (autoSize == "fit")
                                {
                                    field->SetTextAutoSize(Render::Text::DocView::TAS_Fit);
                                }
                            }
                            field->SetDirtyFlag();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1424165e0

// @f4 0x1424167a0
namespace f4m_1424167a0 {
namespace Scaleform
{
namespace GFx
{

struct ASStringNode
{
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
};

class ASConstString
{
public:
    const char* ToCStr() const { return pNode->pData; }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }

    bool operator==(const char* str) const
    {
        return std::strcmp(pNode->pData, str) == 0;
    }
};

namespace Text
{

class DocView
{
public:
    enum VAlignment
    {
        VAlign_None = 0,
        VAlign_Top = 1,
        VAlign_Bottom = 2,
        VAlign_Center = 3
    };

    void SetVAlignment(VAlignment a)
    {
        uint8_t v = static_cast<uint8_t>(a);
        Flags = static_cast<uint8_t>((Flags & ~0x0Cu) | ((v & 3u) << 2));
        RTFlags |= 1u;
    }

    uint64_t field_000;
    uint64_t field_008;
    uint64_t field_010;
    uint64_t field_018;
    uint64_t field_020;
    uint64_t field_028;
    uint64_t field_030;
    uint64_t field_038;
    uint64_t field_040;
    uint64_t field_048;
    uint64_t field_050;
    uint64_t field_058;
    uint64_t field_060;
    uint64_t field_068;
    uint64_t field_070;
    uint64_t field_078;
    uint64_t field_080;
    uint64_t field_088;
    uint64_t field_090;
    uint64_t field_098;
    uint64_t field_0A0;
    uint64_t field_0A8;
    uint64_t field_0B0;
    uint64_t field_0B8;
    uint64_t field_0C0;
    uint64_t field_0C8;
    uint64_t field_0D0;
    uint64_t field_0D8;
    uint64_t field_0E0;
    uint64_t field_0E8;
    uint64_t field_0F0;
    uint64_t field_0F8;
    uint64_t field_100;
    uint64_t field_108;
    uint64_t field_110;
    uint64_t field_118;
    uint64_t field_120;
    uint64_t field_128;
    uint64_t field_130;
    uint64_t field_138;
    uint64_t field_140;
    uint8_t f148;
    uint8_t Flags;
    uint8_t f14A;
    uint8_t RTFlags;
};

}

class TextField
{
public:
    void SetDirtyFlag();

    uint64_t field_000;
    uint64_t field_008;
    uint64_t field_010;
    uint64_t field_018;
    uint64_t field_020;
    uint64_t field_028;
    uint64_t field_030;
    uint64_t field_038;
    uint64_t field_040;
    uint64_t field_048;
    uint64_t field_050;
    uint64_t field_058;
    uint64_t field_060;
    uint64_t field_068;
    uint64_t field_070;
    uint64_t field_078;
    uint64_t field_080;
    uint64_t field_088;
    uint64_t field_090;
    uint64_t field_098;
    uint64_t field_0A0;
    uint64_t field_0A8;
    uint64_t field_0B0;
    uint64_t field_0B8;
    uint64_t field_0C0;
    uint64_t field_0C8;
    uint64_t field_0D0;
    uint64_t field_0D8;
    Text::DocView* pDocument;
};

namespace AS3
{

class VM
{
public:
    enum ErrorID
    {
        eNullArgumentError = 1507
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    uint64_t field_000;
    uint64_t field_008;
    uint64_t field_010;
    uint64_t field_018;
    uint64_t field_020;
    uint64_t field_028;
    uint64_t field_030;
    uint64_t field_038;
    uint64_t field_040;
    uint64_t field_048;
    uint64_t field_050;
    uint64_t field_058;
    uint64_t field_060;
    uint64_t field_068;
    uint64_t field_070;
    uint64_t field_078;
    uint64_t field_080;
    uint64_t field_088;
    uint64_t field_090;
    uint64_t field_098;
    uint64_t field_0A0;
    uint64_t field_0A8;
    uint64_t field_0B0;
    uint64_t field_0B8;
    uint64_t field_0C0;
    uint64_t field_0C8;
    uint64_t field_0D0;
    uint64_t field_0D8;
    uint64_t field_0E0;
    uint64_t field_0E8;
    uint64_t field_0F0;
    uint64_t field_0F8;
    uint64_t field_100;
    uint64_t field_108;
    uint64_t field_110;
    uint64_t field_118;
    uint64_t field_120;
    uint64_t field_128;
    uint64_t field_130;
    uint64_t field_138;
    uint64_t field_140;
    uint64_t field_148;
    uint64_t field_150;
    uint64_t field_158;
    uint64_t field_160;
    uint64_t field_168;
    uint64_t field_170;
    uint64_t field_178;
    uint64_t field_180;
    uint64_t field_188;
    uint64_t field_190;
    uint64_t field_198;
    uint64_t field_1A0;
    uint64_t field_1A8;
    uint64_t field_1B0;
    uint64_t field_1B8;
    uint64_t field_1C0;
    uint64_t field_1C8;
    uint64_t field_1D0;
    uint64_t field_1D8;
    uint64_t field_1E0;
    uint64_t field_1E8;
    uint64_t field_1F0;
    uint64_t field_1F8;
    uint64_t field_200;
    uint64_t field_208;
    uint64_t field_210;
    uint64_t field_218;
    uint64_t field_220;
    uint64_t field_228;
    uint64_t field_230;
    uint64_t field_238;
    uint64_t field_240;
    uint64_t field_248;
    uint64_t field_250;
    uint64_t field_258;
    uint64_t field_260;
    uint64_t field_268;
    uint64_t field_270;
    uint64_t field_278;
    uint64_t field_280;
    uint64_t field_288;
    uint64_t field_290;
    uint64_t field_298;
    uint64_t field_2A0;
    uint64_t field_2A8;
    uint64_t field_2B0;
    uint64_t field_2B8;
    uint64_t field_2C0;
    uint64_t field_2C8;
    uint64_t field_2D0;
    uint64_t field_2D8;
    uint64_t field_2E0;
    uint64_t field_2E8;
    uint64_t field_2F0;
    uint64_t field_2F8;
    uint64_t field_300;
    uint64_t field_308;
    uint64_t field_310;
    uint64_t field_318;
    uint64_t field_320;
    uint64_t field_328;
    uint64_t field_330;
    uint64_t field_338;
    uint64_t field_340;
    uint64_t field_348;
    uint64_t field_350;
    uint64_t field_358;
    uint64_t field_360;
    uint64_t field_368;
    uint64_t field_370;
    uint64_t field_378;
    uint64_t field_380;
    uint64_t field_388;
    uint64_t field_390;
    uint64_t field_398;
    uint64_t field_3A0;
    uint64_t field_3A8;
    uint64_t field_3B0;
    uint64_t field_3B8;
    bool ExtensionsEnabled;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    void* pVftable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    uint32_t RefCount;
    void* pFirstOwnSlotNum;
    void* pFixedMemSize;
    void* pMemSize;
    void* pFlags;
    void* pObjectType;
    void* pParent;
    void* pConstructor;
    void* pVTable;
    void* pTraitsSlots;
    void* pTraitsNames;
    void* pTraitsData;
    VM* pVM;
};

class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    void* pVftable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    uint32_t RefCount;
    Traits* pTraits;
    void* pDynAttrs;
    void* pExtra;
};

class Class : public Object
{
public:
    void* pClassData0;
    void* pClassData1;
};

class Value
{
public:
    struct Extra
    {
        void* pWeakProxy;
    };

    union VU
    {
        bool VBool;
        int32_t VInt;
        uint32_t VUInt;
        double VNumber;
        void* VPtr;
        struct
        {
            void* pObj;
            void* pAux;
        } VPair;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};
}

namespace fl_display
{
class DisplayObject : public fl::Object
{
public:
    void* pLoaderInfo;
    void* pStage;
    void* pParent;
    void* pScale9Grid;
    GFx::TextField* pDispObj;
};

class InteractiveObject : public DisplayObject
{
};
}

namespace fl_text
{
class TextField : public fl_display::InteractiveObject
{
public:
    GFx::TextField* GetTextField() const { return pDispObj; }
};
}
}

namespace Classes
{
namespace fl_gfx
{

class TextFieldEx : public Class
{
public:
    void setVerticalAlign(
        const Value& result,
        Instances::fl_text::TextField* textField,
        const ASString& valign);

    const char* VALIGN_NONE;
    const char* VALIGN_TOP;
    const char* VALIGN_CENTER;
    const char* VALIGN_BOTTOM;
    const char* TEXTAUTOSZ_NONE;
    const char* TEXTAUTOSZ_SHRINK;
    const char* TEXTAUTOSZ_FIT;
    const char* VAUTOSIZE_NONE;
    const char* VAUTOSIZE_TOP;
    const char* VAUTOSIZE_CENTER;
    const char* VAUTOSIZE_BOTTOM;
};

}
}
}
}
}

void FUN_1420d83e0(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& e);

// src: PC_PDB_2019 0x1424167a0
void Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setVerticalAlign(
    const Scaleform::GFx::AS3::Value&,
    Scaleform::GFx::AS3::Instances::fl_text::TextField* textField,
    const Scaleform::GFx::ASString& valign)
{
    if (!textField) {
        VM& vm = GetVM();
        FUN_1420d83e0(&vm, VM::Error(VM::eNullArgumentError, vm));
        return;
    }

    if (!GetVM().ExtensionsEnabled)
        return;

    GFx::TextField* tf = textField->GetTextField();
    if (valign == "none")
        tf->pDocument->SetVAlignment(Text::DocView::VAlign_None);
    else if (valign == "top")
        tf->pDocument->SetVAlignment(Text::DocView::VAlign_Top);
    else if (valign == "bottom")
        tf->pDocument->SetVAlignment(Text::DocView::VAlign_Bottom);
    else if (valign == "center")
        tf->pDocument->SetVAlignment(Text::DocView::VAlign_Center);

    tf->SetDirtyFlag();
}
}   // namespace f4m_1424167a0

// @f4 0x142416940
namespace f4m_142416940 {
// src: PC_PDB_2019 0x142416940 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetPtr, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members, ViewVAlignment, ClearAutoSizeY, SetAutoSizeY, SetVAlignment, SetReformatReq)
            class DocView
            {
            public:
                enum ViewVAlignment
                {
                    VAlign_None = 0,
                    VAlign_Top = 1,
                    VAlign_Bottom = 2,
                    VAlign_Center = 3
                };

                // the y auto-size bit is 0x2 of Flags
                void ClearAutoSizeY() { Flags &= ~0x2; }
                void FUN_14228d040();   // DocView::SetAutoSizeY (src: PDB 1.10.155)

                // the vertical alignment is the two bits above bit 1 of AlignProps
                void SetVAlignment(ViewVAlignment valign)
                {
                    AlignProps = static_cast<unsigned char>((AlignProps & ~(0x3 << 2)) | ((valign & 0x3) << 2));
                    SetReformatReq();
                }
                // the reformat request is bit 0x1 of RTFlags
                void SetReformatReq() { RTFlags |= 0x1; }

                uint8_t unknown000[0x148];
                unsigned char Flags;
                unsigned char AlignProps;
                unsigned char FlagsEx;
                unsigned char RTFlags;
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release, operator==)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (operator==)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            bool operator==(const char* str) const { return strcmp(pNode->pData, str) == 0; }
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        class DisplayObject
        {
        };

        // src: PDB 1.10.155 (member, ClearAutoSizeY, SetAutoSizeY, SetVAlignment, SetDirtyFlag)
        class TextField : public DisplayObject
        {
        public:
            void ClearAutoSizeY() { pDocument->ClearAutoSizeY(); }
            void SetAutoSizeY() { pDocument->FUN_14228d040(); }
            void SetVAlignment(Render::Text::DocView::ViewVAlignment valign) { pDocument->SetVAlignment(valign); }
            void SetDirtyFlag();

            uint8_t unknown000[0xe0];
            Ptr<Render::Text::DocView> pDocument;
        };

        namespace AS3
        {
            class VM;

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator->)
            template <class T>
            class SPtr
            {
            public:
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Object
            {
            public:
                VM& GetVM() const { return pTraits->GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            // src: PDB 1.10.155 (size)
            class Class : public Object
            {
            public:
                uint8_t unknown040[0x10];
            };

            class Value;

            // src: PDB 1.10.155 (ErrorID, Error)
            class VM
            {
            public:
                enum ErrorID
                {
                    eNullArgumentError = 0x5e3
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void FUN_1420d83e0(const Error& e);   // VM::ThrowArgumentError (src: PDB 1.10.155)

                uint8_t unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (base, member)
            class ASVM : public VM
            {
            public:
                uint8_t unknown2d0[0xf0];
                bool ExtensionsEnabled;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (members)
                    class DisplayObject : public Object
                    {
                    public:
                        uint8_t unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, GetTextField)
                    class TextField : public fl_display::DisplayObject
                    {
                    public:
                        GFx::TextField* GetTextField() const { return static_cast<GFx::TextField*>(pDispObj.GetPtr()); }
                    };
                }
            }

            namespace Classes
            {
                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (base, setVerticalAutoSize)
                    class TextFieldEx : public Class
                    {
                    public:
                        void setVerticalAutoSize(const Value& result, Instances::fl_text::TextField* textField, const ASString& vautoSize);
                    };

                    // "none" clears the y auto-size and the alignment; otherwise auto-size and the named alignment
                    void TextFieldEx::setVerticalAutoSize(const Value& result, Instances::fl_text::TextField* textField, const ASString& vautoSize)
                    {
                        if (!textField)
                        {
                            GetVM().FUN_1420d83e0(VM::Error(VM::eNullArgumentError, GetVM()));
                            return;
                        }
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        if (!vm.ExtensionsEnabled)
                        {
                            return;
                        }
                        GFx::TextField* field = textField->GetTextField();
                        if (vautoSize == "none")
                        {
                            field->ClearAutoSizeY();
                            field->SetVAlignment(Render::Text::DocView::VAlign_None);
                        }
                        else
                        {
                            field->SetAutoSizeY();
                            if (vautoSize == "top")
                            {
                                field->SetVAlignment(Render::Text::DocView::VAlign_Top);
                            }
                            else if (vautoSize == "bottom")
                            {
                                field->SetVAlignment(Render::Text::DocView::VAlign_Bottom);
                            }
                            else if (vautoSize == "center")
                            {
                                field->SetVAlignment(Render::Text::DocView::VAlign_Center);
                            }
                        }
                        field->SetDirtyFlag();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142416940

// @f4 0x142416ed0
namespace f4m_142416ed0 {
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::updateImageSubstitution
// src: PC_PDB_2019 0x142416ed0
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Gfx/AS3_Obj_Gfx_TextFieldEx.cpp:313 (function body)


namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef int              SInt32;
typedef unsigned char    UInt8;

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_MemoryHeap.h (MemoryHeap virtual interface)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void        CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void        DestroyArena(UPInt arena) = 0;
    virtual bool        ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void        SetLimitHandler(void* handler) = 0;
    virtual void        SetLimit(UPInt newLimit) = 0;
    virtual void        AddRef() = 0;
    virtual void        Release() = 0;
    virtual void*       Alloc(UPInt size, const void* info) = 0;
    virtual void*       Alloc(UPInt size, UPInt align, const void* info) = 0;
    virtual void*       Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void        Free(void* ptr) = 0;
    virtual void*       AllocAutoHeap(const void* thisPtr, UPInt size, const void* info) = 0;
    virtual void*       AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const void* info) = 0;
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr) = 0;
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Memory.h (Memory; pGlobalHeap is DAT_146577eb0)
class Memory
{
public:
    static MemoryHeap* DAT_146577eb0;

    static void        Free(void* p)                    { DAT_146577eb0->Free(p); }
    static MemoryHeap* GetHeapByAddress(const void* p)  { return DAT_146577eb0->GetAllocHeap(p); }
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_RefCount.h
class RefCountImplCore
{
protected:
    volatile SInt32 RefCount;
public:
    virtual ~RefCountImplCore();
};

class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void AddRef();
    virtual void Release();
};

class RefCountNTSImplCore
{
protected:
    mutable SInt32 RefCount;
public:
    virtual ~RefCountNTSImplCore();
};

template<class C>
class Ptr
{
protected:
    C* pObject;

public:
    Ptr() : pObject(0) { }
    Ptr(C& robj) : pObject(&robj) { }
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }

    const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }

    C* operator -> () const { return pObject; }
    C* GetPtr() const       { return pObject; }
    operator C* () const    { return pObject; }
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Log.h
class LogMessageId
{
    int Id;
public:
    LogMessageId(int id = 0) : Id(id) { }
    LogMessageId(const LogMessageId& other) : Id(other.Id) { }
};

enum LogConstants
{
    Log_Warning = 0x21000   // LogChannel_General | LogMessage_Warning
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Debug.h:28
void LogDebugMessage(LogMessageId id, const char* fmt, ...);

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_String.h
class String
{
protected:
    enum FlagConstants
    {
        Flag_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
    };

    struct DataDesc
    {
        UPInt           Size;
        volatile long   RefCount;       // volatile SInt32 in the source
        char            Data[1];

        void Release()
        {
            if ((_InterlockedExchangeAdd(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }

        static UPInt GetLengthFlagBit() { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt        GetSize() const    { return Size & ~GetLengthFlagBit(); }
    };

    enum HeapType
    {
        HT_Mask = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    String(const char* data);
    ~String()
    {
        GetData()->Release();
    }

    const char* ToCStr() const  { return GetData()->Data; }
    UPInt       GetSize() const { return GetData()->GetSize(); }

    static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

    bool operator == (const String& str) const
    {
        return strcmp(GetData()->Data, str.GetData()->Data) == 0;
    }

    struct NoCaseHashFunctor
    {
        UPInt operator()(const String& data) const
        {
            UPInt size = data.GetSize();
            return String::BernsteinHashFunctionCIS(data.ToCStr(), size);
        }
    };
};

class StringLH : public String
{
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_StringHash.h (StringLH_HashNode, StringHashLH)
template<class U, class HashF>
struct StringLH_HashNode
{
    StringLH First;
    U        Second;

    template<class K>
    bool operator == (const K& src) const { return (First == src); }

    template<class K>
    static UPInt CalcHash(const K& data) { return HashF()(data); }

    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return StringLH_HashNode<U, HashF>::CalcHash(data); }
    };
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Hash.h (HashsetCachedNodeEntry)
template<class C>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;

    bool  IsEmpty() const                       { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt /*maskValue*/) const { return HashValue; }
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Hash.h (HashSetBase lookup)
template<class C, class AltHashF, class Entry>
class HashSet
{
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType* pTable;

    const Entry& E(UPInt index) const
    {
        return *(((Entry*)(pTable + 1)) + index);
    }
    Entry& E(UPInt index)
    {
        return *(((Entry*)(pTable + 1)) + index);
    }

    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt        index = hashValue;
        const Entry* e     = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        while (1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }

            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

public:
    template<class K>
    C* GetAlt(const K& key)
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
};

template<class U, class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U, HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode> >
class StringHashLH
{
public:
    typedef HashSet<HashNode, typename HashNode::NodeAltHashF, Entry> Container;

    Container mHash;

    U* Get(const String& key)
    {
        HashNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
};

namespace Render {

// src: Scaleform GFx 4.3.28 Src/Render/Render_Image.h:1205
class ImageBase : public RefCountVImpl
{
public:
    enum ImageType
    {
        Type_ImageBase
    };
    virtual ImageType GetImageType() const;
};

class Image : public ImageBase
{
};

class ImageSource : public ImageBase
{
};

enum ImageUse
{
    ImageUse_Wrap = 0x0001
};

namespace Text {

// src: Scaleform GFx 4.3.28 Src/Render/Text/Text_Core.h:85
struct ImageDesc : public RefCountNTSImplCore
{
    Ptr<Image> pImage;

    void AddRef() const;
    void Release() const;
};

// src: Scaleform GFx 4.3.28 Src/Render/Text/Text_DocView.h
class DocView
{
public:
    struct ImageSubstitutor
    {
        void RemoveImageDesc(ImageDesc* pimageDesc);
    };

    enum
    {
        RTFlags_CompleteReformatReq = 0x2
    };

    char  pad_00[0x14b];
    UInt8 RTFlags;              // run-time flags (offset from the game's listing)

    void SetCompleteReformatReq() { RTFlags |= RTFlags_CompleteReformatReq; }
};

} // namespace Text
} // namespace Render

namespace GFx {

// src: Scaleform GFx 4.3.28 Src/GFx/AS2/AS2_StringManager.h / GFx_ASString.h (ASStringNode, ASString)
class ASStringNode
{
public:
    const char* pData;
    void*       pManager;
    void*       pNextAlloc;
    unsigned    RefCount;

    void ReleaseNode();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
    ASStringNode* pNode;
public:
    ~ASString()
    {
        pNode->Release();
    }
    const char* ToCStr() const { return pNode->pData; }
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_Resource.h
class Resource
{
public:
    enum ResourceUse
    {
        Use_Bitmap = 1
    };

    virtual ~Resource();
    void AddRef();
    void Release();

    SInt32 RefCount;
    void*  pLib;
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_Loader.h:146
class State : public RefCountImpl
{
public:
    enum StateType
    {
        State_ImageCreator = 14
    };
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ImageCreator.h:49
class ImageCreateInfo
{
public:
    enum CreateType
    {
        Create_Protocol,
        Create_FileImage,
        Create_ExportImage,
        Create_SourceImage
    };
    CreateType           Type;
    Scaleform::MemoryHeap* pHeap;
    unsigned             Use;
    Resource::ResourceUse RUse;
    void*                pLog;
    void*                pFileOpener;
    void*                pIFHRegistry;
    void*                pMovie;

    ImageCreateInfo(CreateType type, Scaleform::MemoryHeap* heap = 0, unsigned imageUse = Render::ImageUse_Wrap,
                    Resource::ResourceUse resourceUse = Resource::Use_Bitmap)
    : Type(type), pHeap(heap), Use(imageUse), RUse(resourceUse),
      pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
    {
    }
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ImageCreator.h:115
class ImageCreator : public State
{
public:
    virtual Render::Image* LoadProtocolImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadImageFile(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadExportedImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* CreateImage(const ImageCreateInfo& info, Render::ImageSource* source);
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_Loader.h:1227
class StateBag
{
protected:
    virtual StateBag* GetStateBagImpl() const;
public:
    virtual ~StateBag();
    virtual void   SetState(State::StateType state, State* pstate);
    virtual State* GetStateAddRef(State::StateType state) const;

    // src: Scaleform GFx 4.3.28 Src/GFx/GFx_ImageCreator.h:183
    Ptr<ImageCreator> GetImageCreator() const
    {
        return *(ImageCreator*)GetStateAddRef(State::State_ImageCreator);
    }
};

class MovieDef : public Resource, public StateBag
{
};

class MovieDefImpl : public MovieDef
{
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ImageResource.h
class ImageResource : public Resource
{
public:
    Render::ImageBase* pImage;

    Render::ImageBase* GetImage() { return pImage; }
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_TextField.h (vtable slots up to GetResourceMovieDef, slot 66 in the game)
class TextField
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63();
    virtual void Slot64(); virtual void Slot65();
    virtual MovieDefImpl* GetResourceMovieDef() const;

    char                       pad_08[0xe0 - 0x08];
    Ptr<Render::Text::DocView> pDocument;
    char                       pad_e8[0x120 - 0xe8];
    StringHashLH<Ptr<Render::Text::ImageDesc> >* pImageDescAssoc;

    Render::Text::DocView::ImageSubstitutor* CreateImageSubstitutor();
    void RemoveIdImageDescAssoc(const char* id);
    void SetDirtyFlag();

    void ForceCompleteReformat() { pDocument->SetCompleteReformatReq(); }
    StringHashLH<Ptr<Render::Text::ImageDesc> >* GetImageDescAssoc() const { return pImageDescAssoc; }
};

namespace AS3 {

class Value;
class VM;

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Traits.h:440
class Traits
{
public:
    char pad_00[0x80];
    VM*  pVM;               // VM& VMRef in the source

    VM& GetVM() const { return *pVM; }
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h
class VM
{
public:
    enum ErrorID
    {
        eNullArgumentError = 1507
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
    private:
        int      ID;
        ASString Message;
    };
};

// VM::ThrowArgumentError(const Error&)
void FUN_1420d83e0(VM& vm, const VM::Error& e);

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h
class Class
{
public:
    char    pad_00[0x28];
    Traits* pTraits;

    VM& GetVM() const { return pTraits->GetVM(); }
};

namespace Instances {
namespace fl_text {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Text/AS3_Obj_Text_TextField.h:129
class TextField
{
public:
    char            pad_00[0x60];
    GFx::TextField* pDispObj;

    GFx::TextField* GetTextField() const { return pDispObj; }
};

} // namespace fl_text

namespace fl_display {

class BitmapData
{
public:
    ImageResource* GetImageResource();
};

} // namespace fl_display
} // namespace Instances

namespace Classes {
namespace fl_gfx {

class TextFieldEx : public Class
{
public:
    void updateImageSubstitution(const Value& result, Instances::fl_text::TextField* textField,
                                 const ASString& id, Instances::fl_display::BitmapData* image);
};

void TextFieldEx::updateImageSubstitution(const Value& /*result*/, Instances::fl_text::TextField* textField,
                                          const ASString& id, Instances::fl_display::BitmapData* image)
{
    if (!textField)
    {
        VM& vm = GetVM();
        FUN_1420d83e0(vm, VM::Error(VM::eNullArgumentError, vm));
        return;
    }

    GFx::TextField* pthis = textField->GetTextField();
    StringHashLH<Ptr<Render::Text::ImageDesc> >* pimageDescAssoc = pthis->GetImageDescAssoc();
    if (pimageDescAssoc)
    {
        Ptr<Render::Text::ImageDesc>* ppimgDesc = pimageDescAssoc->Get(id.ToCStr());
        if (ppimgDesc)
        {
            Render::Text::ImageDesc* pimageDesc = ppimgDesc->GetPtr();
            if (!image)
            {
                // if null or undefined - remove the substitution and reformat
                Render::Text::DocView::ImageSubstitutor* pimgSubst = pthis->CreateImageSubstitutor();
                if (pimgSubst)
                {
                    pimgSubst->RemoveImageDesc(pimageDesc);
                    pthis->ForceCompleteReformat();
                    pthis->RemoveIdImageDescAssoc(id.ToCStr());
                    pthis->SetDirtyFlag();
                }
            }
            else
            {
                ImageResource* pimgRes = image->GetImageResource();

                Ptr<MovieDefImpl> md = pthis->GetResourceMovieDef();
                Ptr<Render::Image> img;
                if (pimgRes->GetImage()->GetImageType() != Render::ImageBase::Type_ImageBase)
                    img = static_cast<Render::Image*>(pimgRes->GetImage());
                else
                {
                    if (!md->GetImageCreator())
                        LogDebugMessage(Log_Warning, "ImageCreator is null in UpdateImageSubstitution");
                    else
                    {
                        ImageCreateInfo cinfo(ImageCreateInfo::Create_SourceImage, Memory::GetHeapByAddress(pthis));
                        img = *md->GetImageCreator()->CreateImage(cinfo, static_cast<Render::ImageSource*>(pimgRes->GetImage()));
                    }
                }
                pimageDesc->pImage = img;
                pthis->SetDirtyFlag();
            }
        }
    }
}

} // namespace fl_gfx
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142416ed0
