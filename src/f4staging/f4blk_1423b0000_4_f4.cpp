// src/f4staging/f4blk_1423b0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1423b42c0
namespace f4m_1423b42c0 {
// src: PC_PDB_2019 0x1423b42c0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, FontFlags, GetFontStyleFlags)
        class Font
        {
        public:
            enum FontFlags
            {
                FF_Italic = 1,
                FF_Bold = 2,
                FF_BoldItalic = 3,
                FF_Style_Mask = 3
            };

            unsigned int GetFontStyleFlags() const { return Flags & FF_Style_Mask; }

            uint8_t unknown000[0x1c];
            unsigned int Flags;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, AddRef, Release)
        struct ASStringNode
        {
            void ReleaseNode();

            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, constructor, GetLength)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) { pNode = node; }

            unsigned int GetLength() const;
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (CreateConstStringNode, CreateConstString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* str, unsigned __int64 length, unsigned long stringFlags);

            ASString CreateConstString(const char* str) { return ASString(CreateConstStringNode(str, strlen(str), 0)); }
        };

        // src: PDB 1.10.155 (members, CreateConstString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateConstString(const char* str) const { return pStringManager->CreateConstString(str); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;
            class Object;

            // src: PDB 1.10.155 (enum)
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (members, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, kind helpers, SetNull, Assign, assignment, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9,
                    kObject = 12
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VU(Object* v) { VS._1.VObj = v; }

                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                void SetKind(KindType v) { Flags = (Flags & ~0x1fu) | static_cast<unsigned long>(v); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void SetNull()
                {
                    Release();
                    SetKind(kObject);
                    value = (Object*)0;
                }

                void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, members)
                    class Font : public fl::Object
                    {
                    public:
                        void fontStyleGet(Value& result);

                        Ptr<Render::Font> pFont;
                        ASString fontName;
                        ASString fontStyle;
                        ASString fontType;
                    };

                    void Font::fontStyleGet(Value& result)
                    {
                        Render::Font* font = pFont.GetPtr();
                        if (font)
                        {
                            // the style name follows the font's bold and italic bits
                            const unsigned int style = font->GetFontStyleFlags();
                            if (style & Render::Font::FF_BoldItalic)
                            {
                                result = GetVM().GetStringManager().CreateConstString("boldItalic");
                            }
                            else if (style & Render::Font::FF_Bold)
                            {
                                result = GetVM().GetStringManager().CreateConstString("bold");
                            }
                            else if (style & Render::Font::FF_Italic)
                            {
                                result = GetVM().GetStringManager().CreateConstString("italic");
                            }
                            else
                            {
                                result = GetVM().GetStringManager().CreateConstString("regular");
                            }
                        }
                        else if (fontStyle.GetLength() > 0)
                        {
                            result = fontStyle;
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
}   // namespace f4m_1423b42c0

// @f4 0x1423b4410
namespace f4m_1423b4410 {
// src: PC_PDB_2019 0x1423b4410
// Scaleform::GFx::AS3::Instances::fl_text::Font::fontTypeGet (the AS3 Font.fontType getter): "device" or
// "embedded" for a bound font, else the stored type string, else null.

namespace Scaleform {

namespace Render {
    // src: Scaleform GFx 4 (Render::Font, reduced)
    class Font
    {
    public:
        enum FontFlags
        {
            FF_DeviceFont = 0x10
        };

        bool IsDeviceFont() const { return ((Flags >> 4) & 1) != 0; }

        char unk00[0x1c];
        unsigned int Flags;   // 1C
    };
}

namespace GFx {

    // src: Scaleform GFx 4 (ASStringNode)
    struct ASStringNode
    {
        void AddRef() { ++RefCount; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }
        void ReleaseNode() throw();

        const char* pData;          // 00
        void* pManager;             // 08
        ASStringNode* pNextAlloc;   // 10
        unsigned int RefCount;      // 18
    };

    // src: Scaleform GFx 4 (ASConstString / ASString)
    class ASConstString
    {
    public:
        unsigned int GetLength() const throw();

    protected:
        ASStringNode* pNode;   // 00
    };

    class ASString : public ASConstString
    {
    public:
        explicit ASString(ASStringNode* pnode) { pNode = pnode; pNode->AddRef(); }
        ~ASString() { pNode->Release(); }
    };

    // src: Scaleform GFx 4 (ASStringManager)
    class ASStringManager
    {
    public:
        ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags) throw();

        ASString CreateConstString(const char* pstr) throw()
        {
            return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
        }
    };

namespace AS3 {

    // src: Scaleform GFx 4 (Value::ReleaseInternal)
    void FUN_1420c6890(class Value* value) throw();

    // src: Scaleform GFx 4 (AS3::Value, reduced)
    class Value
    {
    public:
        enum KindType
        {
            kObject = 12
        };

        // src: Scaleform GFx 4 (Value::VU: the payload)
        union VU
        {
            VU() {}
            explicit VU(void* pobj) { VS._1 = pobj; }

            struct
            {
                void* _1;
                void* _2;
            } VS;
        };

        void Assign(const ASString& v) throw();

        void SetNull()
        {
            Release();
            SetKind(kObject);
            value = VU((void*)0);
        }

    private:
        int GetKind() const { return Flags & 0x1f; }
        bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
        void SetKind(KindType k) { Flags = (Flags & ~0x1fu) | k; }
        void Release()
        {
            if (GetKind() > 9) {
                if (IsWeakRef())
                    ReleaseWeakRef();
                else
                    FUN_1420c6890(this);
            }
        }
        void ReleaseWeakRef() throw();

        unsigned int Flags;   // 00
        void* Bonus;          // 08
        VU value;             // 10
    };

    // src: Scaleform GFx 4 (StringManager, reduced)
    class StringManager
    {
    public:
        ASStringManager* GetStringManager() const { return pStringManager; }

        char unk000[0x208];
        ASStringManager* pStringManager;   // 208
    };

    // src: PC_PDB_2019 (VM, reduced)
    class VM
    {
    public:
        StringManager& GetStringManager() const { return *pStringManagerRef; }

        char unk00[0x10];
        StringManager* pStringManagerRef;   // 10 (StringManager&)
    };

    // src: Scaleform GFx 4 (Traits, reduced)
    class Traits
    {
    public:
        VM& GetVM() const { return *pVM; }

        char unk00[0x80];
        VM* pVM;   // 80 (VM&)
    };

namespace Instances { namespace fl_text {

    // src: PC_PDB_2019 (Instances::fl_text::Font, reduced)
    class Font
    {
    public:
        void fontTypeGet(Value& result);

    private:
        VM& GetVM() const { return pTraits->GetVM(); }

        char unk00[0x28];
        Traits* pTraits;              // 28
        char unk30[0x40 - 0x30];
        Render::Font* pFont;          // 40 (Ptr<Render::Font>)
        ASString fontName;            // 48
        ASString fontStyle;           // 50
        ASString fontType;            // 58
    };

    void Font::fontTypeGet(Value& result)
    {
        if (pFont) {
            if (pFont->IsDeviceFont())
                result.Assign(GetVM().GetStringManager().GetStringManager()->CreateConstString("device"));
            else
                result.Assign(GetVM().GetStringManager().GetStringManager()->CreateConstString("embedded"));
        } else {
            if (fontType.GetLength() != 0)
                result.Assign(fontType);
            else
                result.SetNull();
        }
    }

} }
}
} }
}   // namespace f4m_1423b4410

// @f4 0x1423b47c0
namespace f4m_1423b47c0 {
// FUN_1423b47c0: a script object's method that is not implemented: it returns an empty object pointer and prints a
// warning (kind 2) through the output of the object's machine. The object, its type, the machine, its output and the
// object pointer are private stand-ins in own words, with untouched fields named by offset.

struct MessageOutput
{
    virtual void unknown000();
    virtual void unknown008(int kind, const char* text);
};

struct ScriptMachine
{
    uint8_t unknown00[0x20];
    MessageOutput* output;
};

struct ScriptType
{
    uint8_t unknown00[0x80];
    ScriptMachine* machine;
};

// A counted pointer to a script object; empty here.
struct ObjectPointer
{
    ObjectPointer() : object(0) {}
    ~ObjectPointer();

    void* object;
};

struct ScriptObject
{
    ObjectPointer FUN_1423b47c0();

    uint8_t unknown00[0x28];
    ScriptType* type;
};

ObjectPointer ScriptObject::FUN_1423b47c0()
{
    ObjectPointer result;
    type->machine->output->unknown008(2, "The method TextField::getImageReference() is not implemented\n");
    return result;
}
}   // namespace f4m_1423b47c0

// @f4 0x1423b4c80
namespace f4m_1423b4c80 {
extern const char DAT_142c4bb83[];
namespace Scaleform {
class MemoryHeap {
    struct VirtualMethods {
        void (*precedingMethods[12])();
        void (*Free)(MemoryHeap*, void*);
    };
    const VirtualMethods* methods;

public:
    void Free(void* storage) { methods->Free(this, storage); }
};

extern "C" MemoryHeap* DAT_146577eb0;

class String {
    struct DataDesc {
        size_t Size;
        volatile long RefCount;
        char Data[1];

        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                DAT_146577eb0->Free(this);
        }
    };

    uintptr_t TaggedData;
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(TaggedData & ~uintptr_t(3)); }

public:
    String();
    ~String() { GetData()->Release(); }
    void AppendString(const wchar_t* text, ptrdiff_t length);
    const char* ToCStr() const { return GetData()->Data; }
    size_t GetSize() const { return GetData()->Size & (size_t(-1) >> 1); }
};

namespace Render { namespace Text {
class DocView {
public:
    const wchar_t* GetLineText(unsigned lineIndex, size_t* length);
};
}}

namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString {
    ASStringNode* pNode;

public:
    explicit ASString(ASStringNode* node) : pNode(node) { ++pNode->RefCount; }
    ~ASString() { pNode->Release(); }
    ASString& operator=(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        ++node->RefCount;
        pNode->Release();
        pNode = node;
        return *this;
    }
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char* text, size_t size);
    ASStringNode* CreateConstStringNode(const char* text, size_t size, unsigned long flags);

    ASString CreateString(const String& text)
    {
        return ASString(CreateStringNode(text.ToCStr(), text.GetSize()));
    }
    ASString CreateEmptyString() { return ASString(CreateConstStringNode(DAT_142c4bb83, 0, 0)); }
};

class TextField {
    unsigned char fieldState[0xe0];

public:
    Render::Text::DocView* pDocument;

    Render::Text::DocView* GetDocument() const { return pDocument; }
};

namespace AS3 {
class MovieRoot {
    unsigned char movieState[0x208];

public:
    ASStringManager* pStringManager;
};

class VM {
    unsigned char vmState[0x10];
    MovieRoot* pMovieRoot;

public:
    ASStringManager& GetStringManager() const { return *pMovieRoot->pStringManager; }
};

class Traits {
    unsigned char traitState[0x80];

public:
    VM* pVM;
};

namespace Instances { namespace fl_text {
class TextField {
    unsigned char objectState[0x28];
    Traits* pTraits;
    unsigned char displayState[0x30];
    GFx::TextField* pTextField;

    VM& GetVM() const { return *pTraits->pVM; }

public:
    void getLineText(ASString& result, long lineIndex);
};
// src: PC_PDB_2019 0x1423b4c80
void TextField::getLineText(ASString& result, long lineIndex)
{
    const unsigned index = static_cast<unsigned>(lineIndex);
    GFx::TextField* field = pTextField;
    size_t length = 0;
    Render::Text::DocView* document = field->GetDocument();
    const wchar_t* line = document->GetLineText(index, &length);
    if (line) {
        String text;
        text.AppendString(line, static_cast<ptrdiff_t>(length));
        result = GetVM().GetStringManager().CreateString(text);
    } else {
        result = GetVM().GetStringManager().CreateEmptyString();
    }
}
}}
}
}
}
}   // namespace f4m_1423b4c80

// @f4 0x1423b4ee0
namespace f4m_1423b4ee0 {
// src: PC_PDB_2019 0x1423b4ee0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, enum values, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0 is the destructor; slot Free)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknownVirtual008();
        virtual void unknownVirtual010();
        virtual void unknownVirtual018();
        virtual void unknownVirtual020();
        virtual void unknownVirtual028();
        virtual void unknownVirtual030();
        virtual void unknownVirtual038();
        virtual void unknownVirtual040();
        virtual void unknownVirtual048();
        virtual void unknownVirtual050();
        virtual void unknownVirtual058();
        virtual void Free(void* p) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, DataDesc with members, Release, GetSize; constructor, destructor, GetData, ToCStr,
    // GetSize, AppendChar)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 GetSize() const { return Size & 0x7fffffffffffffffull; }
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    DAT_146577eb0->Free(this);
                }
            }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        // the low two bits of the pointer carry the heap type
        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<unsigned __int64>(pData) & ~3ull); }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }
        void AppendChar(unsigned long ch);

        union
        {
            DataDesc* pData;
            uint8_t unknown000[0x8];
        };
    };

    // src: PDB 1.10.155 (member, GetPtr, operator->)
    template <class Pointee>
    class Pickable
    {
    public:
        Pointee* GetPtr() const { return pV; }
        Pointee* operator->() const { return pV; }

        Pointee* pV;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, constructor, GetRed, GetGreen, GetBlue)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color(unsigned long raw) : Raw(raw) {}

            unsigned char GetRed() const { return Channels.Red; }
            unsigned char GetGreen() const { return Channels.Green; }
            unsigned char GetBlue() const { return Channels.Blue; }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
                uint8_t unknown000[0x4];
            };
        };

        namespace Text
        {
            // src: PDB 1.10.155 (function name): twentieths of a point to points
            template <class Number> Number FixpToPixels(Number fixp) { return Number(fixp / Number(20.)); }
            template <> inline float FixpToPixels(float fixp) { return fixp * 0.05f; }

            // src: PDB 1.10.155 (members, getters). The gap holds pointers, so it is 8-byte aligned.
            class TextFormat
            {
            public:
                bool IsBold() const { return (FormatFlags & 0x1) != 0; }
                bool IsItalic() const { return (FormatFlags & 0x2) != 0; }
                bool IsUnderline() const { return (FormatFlags & 0x4) != 0; }
                bool IsKerning() const { return (FormatFlags & 0x8) != 0; }

                Color GetColor() const { return Color(ColorV); }
                float GetLetterSpacing() const { return FixpToPixels(LetterSpacing); }
                float GetFontSize() const { return FixpToPixels((float)FontSize); }
                const String& GetFontList() const;

                // which values the format carries: one bit of PresentMask each
                bool IsBoldSet() const { return (PresentMask & 0x10) != 0; }
                bool IsItalicSet() const { return (PresentMask & 0x20) != 0; }
                bool IsUnderlineSet() const { return (PresentMask & 0x40) != 0; }
                bool IsKerningSet() const { return (PresentMask & 0x80) != 0; }
                bool IsFontSizeSet() const { return (PresentMask & 0x8) != 0; }
                bool IsFontListSet() const { return (PresentMask & 0x4) != 0; }
                bool IsColorSet() const { return (PresentMask & 0x1) != 0; }
                bool IsLetterSpacingSet() const { return (PresentMask & 0x2) != 0; }

                uint64_t unknown000[0x8];
                unsigned long ColorV;
                short LetterSpacing;
                unsigned short FontSize;
                unsigned char FormatFlags;
                unsigned short PresentMask;
            };

            // src: PDB 1.10.155 (members, AlignType, getters). The gap holds pointers, so it is 8-byte aligned.
            class ParagraphFormat
            {
            public:
                enum AlignType
                {
                    Align_Left = 0,
                    Align_Right = 1,
                    Align_Justify = 2,
                    Align_Center = 3
                };

                bool IsAlignmentSet() const { return (PresentMask & 0x1) != 0; }
                bool IsLeftAlignment() const { return IsAlignmentSet() && GetAlignment() == Align_Left; }
                bool IsRightAlignment() const { return IsAlignmentSet() && GetAlignment() == Align_Right; }
                bool IsCenterAlignment() const { return IsAlignmentSet() && GetAlignment() == Align_Center; }
                // the alignment sits in bits 9 and 10 of PresentMask
                AlignType GetAlignment() const { return (AlignType)((PresentMask & 0x600) >> 9); }

                int GetIndent() const { return Indent; }
                bool IsIndentSet() const { return (PresentMask & 0x4) != 0; }
                int GetLeading() const { return Leading; }
                bool IsLeadingSet() const { return (PresentMask & 0x8) != 0; }
                unsigned int GetLeftMargin() const { return LeftMargin; }
                bool IsLeftMarginSet() const { return (PresentMask & 0x10) != 0; }
                unsigned int GetRightMargin() const { return RightMargin; }
                bool IsRightMarginSet() const { return (PresentMask & 0x20) != 0; }

                uint8_t unknown000[0x1a];
                short Indent;
                short Leading;
                unsigned short LeftMargin;
                unsigned short RightMargin;
                unsigned short PresentMask;
            };

            // src: PDB 1.10.155 (members)
            class Style
            {
            public:
                TextFormat mTextFormat;
                ParagraphFormat mParagraphFormat;
            };

            // src: PDB 1.10.155 (KeyType, slots: the destructor, then the three GetStyle overloads)
            class StyleManagerBase
            {
            public:
                enum KeyType
                {
                    CSS_Tag = 0,
                    CSS_Class = 1
                };

                virtual ~StyleManagerBase();
                virtual const Style* GetStyle(KeyType kind, const String& key) const = 0;
                virtual const Style* GetStyle(KeyType kind, const char* key, unsigned __int64 keyLength) const = 0;
                virtual const Style* GetStyle(KeyType kind, const wchar_t* key, unsigned __int64 keyLength) const = 0;
            };
        }
    }

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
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
            uint8_t unknown01c[0x4];
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr, GetSize, operator[])
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
            char operator[](unsigned int position) const { return pNode->pData[position]; }
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (CreateStringNode, CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* chars);
            ASStringNode* CreateStringNode(const char* chars, unsigned __int64 count);

            ASString CreateString(const char* chars) { return ASString(CreateStringNode(chars)); }
            ASString CreateString(const String& text) { return ASString(CreateStringNode(text.ToCStr(), text.GetSize())); }
        };

        // src: PDB 1.10.155 (members, CreateString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* chars) const { return pStringManager->CreateString(chars); }
            ASString CreateString(const String& text) const { return pStringManager->CreateString(text); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace Text
        {
            // src: PDB 1.10.155 (base, the GetStyle overrides)
            class StyleManager : public Render::Text::StyleManagerBase
            {
            public:
                virtual const Render::Text::Style* GetStyle(KeyType kind, const String& key) const;
                virtual const Render::Text::Style* GetStyle(KeyType kind, const char* key, unsigned __int64 keyLength) const;
                virtual const Render::Text::Style* GetStyle(KeyType kind, const wchar_t* key, unsigned __int64 keyLength) const;

                uint8_t unknown008[0x28];
            };
        }

        namespace AS3
        {
            enum BuiltinType
            {
            };

            class Multiname;
            class Traits;
            class VM;
            class WeakProxy;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                    class Object;
                }
            }

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                ~CheckResult() {}

                void DoNotCheck() const {}

                bool Result;
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Increment, Decrement, AddRef, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                void Increment() const { ++RefCount; }
                unsigned int Decrement() const { return --RefCount; }

                void AddRef() const { Increment(); }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, operator=, SetPtr, Pick, operator*, Release)
            template <class Pointee>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                SPtr& operator=(Pointee* other) { return SetPtr(other); }
                SPtr& operator=(Pickable<Pointee> other) { return Pick(other); }

                SPtr& SetPtr(Pointee* other)
                {
                    if (other != pObject)
                    {
                        Release();
                        if (other)
                        {
                            other->AddRef();
                        }
                        pObject = other;
                    }
                    return *this;
                }

                // takes over a reference that is already counted
                SPtr& Pick(Pickable<Pointee> other)
                {
                    if (other.GetPtr() != pObject)
                    {
                        Release();
                        pObject = other.GetPtr();
                    }
                    return *this;
                }

                Pointee& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Pointee* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructors, destructor, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    long VInt;
                    unsigned long VUInt;
                    uint64_t unknown000[0x1];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VU(double number) : VNumber(number) {}
                    VU(long integer) { VS._1.VInt = integer; }
                    VU(unsigned long integer) { VS._1.VUInt = integer; }

                    double VNumber;
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value(const ASString& text);
                Value(float number) : Flags(kNumber), value((double)number) {}
                Value(unsigned long integer) : Flags(kUInt), value(integer) {}
                Value(long integer) : Flags(kInt), value(integer) {}
                ~Value() { Release(); }

                // the kind is the low five bits of Flags
                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (members, constructor; the destructor is the compiler's)
            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& space, const Value& name);

                uint8_t unknown000[0x8];
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (base, member, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, slot SetProperty, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname& property, const Value& newValue);

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public Instance
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (members, MakeObject, GetStringManager, GetPublicNamespace)
            class VM
            {
            public:
                Pickable<Instances::fl::Object> MakeObject() const;
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x190];
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, member, getStyle)
                    class StyleSheet : public fl_events::EventDispatcher
                    {
                    public:
                        void getStyle(SPtr<fl::Object>& result, const ASString& styleName);

                        GFx::Text::StyleManager CSS;
                    };

                    // A copy of the named style as a plain object with one property per value the style
                    // carries; null when there is no such style. A name that starts with a dot is a class.
                    void StyleSheet::getStyle(SPtr<fl::Object>& result, const ASString& styleName)
                    {
                        const Render::Text::Style* found;
                        if (styleName.GetSize() != 0 && styleName[0] == '.')
                        {
                            found = CSS.GetStyle(GFx::Text::StyleManager::CSS_Class, styleName.ToCStr() + 1,
                                styleName.GetSize() - 1);
                        }
                        else
                        {
                            found = CSS.GetStyle(GFx::Text::StyleManager::CSS_Tag, styleName.ToCStr(), styleName.GetSize());
                        }
                        if (!found)
                        {
                            result = 0;
                            return;
                        }

                        Pickable<fl::Object> pobj = GetVM().MakeObject();

                        const Render::Text::TextFormat& characters = found->mTextFormat;
                        const Render::Text::ParagraphFormat& paragraph = found->mParagraphFormat;

                        StringManager& strings = GetVM().GetStringManager();
                        fl::Namespace& publicNamespace = GetVM().GetPublicNamespace();

                        if (characters.IsColorSet())
                        {
                            // "#RRGGBB"
                            String colorStr;
                            colorStr.AppendChar('#');
                            Render::Color color = characters.GetColor();
                            const char* digits = "0123456789ABCDEF";
                            unsigned char channel = color.GetRed();
                            colorStr.AppendChar(digits[channel >> 4]);
                            colorStr.AppendChar(digits[channel & 0x0F]);
                            channel = color.GetGreen();
                            colorStr.AppendChar(digits[channel >> 4]);
                            colorStr.AppendChar(digits[channel & 0x0F]);
                            channel = color.GetBlue();
                            colorStr.AppendChar(digits[channel >> 4]);
                            colorStr.AppendChar(digits[channel & 0x0F]);

                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("color")),
                                Value(strings.CreateString(colorStr))).DoNotCheck();
                        }

                        if (characters.IsFontListSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("fontFamily")),
                                Value(strings.CreateString(characters.GetFontList()))).DoNotCheck();
                        }

                        if (characters.IsFontSizeSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("fontSize")),
                                Value(characters.GetFontSize())).DoNotCheck();
                        }

                        if (characters.IsItalicSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("fontStyle")),
                                Value(strings.CreateString(characters.IsItalic() ? "italic" : "normal"))).DoNotCheck();
                        }

                        if (characters.IsBoldSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("fontWeight")),
                                Value(strings.CreateString(characters.IsBold() ? "bold" : "normal"))).DoNotCheck();
                        }

                        if (characters.IsKerningSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("kerning")),
                                Value(strings.CreateString(characters.IsKerning() ? "true" : "false"))).DoNotCheck();
                        }

                        if (paragraph.IsLeadingSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("leading")),
                                Value((long)paragraph.GetLeading())).DoNotCheck();
                        }

                        if (characters.IsLetterSpacingSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("letterSpacing")),
                                Value(characters.GetLetterSpacing())).DoNotCheck();
                        }

                        if (paragraph.IsLeftMarginSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("marginLeft")),
                                Value((unsigned long)paragraph.GetLeftMargin())).DoNotCheck();
                        }

                        if (paragraph.IsRightMarginSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("marginRight")),
                                Value((unsigned long)paragraph.GetRightMargin())).DoNotCheck();
                        }

                        if (paragraph.IsAlignmentSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("textAlign")),
                                Value(strings.CreateString(paragraph.IsLeftAlignment() ? "left"
                                    : paragraph.IsCenterAlignment() ? "center"
                                    : paragraph.IsRightAlignment() ? "right" : "justify"))).DoNotCheck();
                        }

                        if (characters.IsUnderlineSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("textDecoration")),
                                Value(strings.CreateString(characters.IsUnderline() ? "underline" : "none"))).DoNotCheck();
                        }

                        if (paragraph.IsIndentSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("textIndent")),
                                Value((long)paragraph.GetIndent())).DoNotCheck();
                        }

                        result = pobj;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423b4ee0
