// src/f4staging/f4blk_142280000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142283000
namespace f4m_142283000 {
namespace Scaleform {
class RefCountNTSImpl { public: void Release() const; uint64_t unk00; uint64_t unk08; };
template <class Base, int StatType> class RefCountBaseNTS : public Base {};
template <class C>
class Ptr {
public:
    const Ptr<C>& operator=(C& robj);
    C* pObject;
};
namespace Render { namespace Text {
class DocView {
public:
    class DocumentText : public RefCountBaseNTS<RefCountNTSImpl, 2> {};
};
}}
}

using namespace Scaleform;

// src: PC_PDB_2019 0x142283000
template <>
const Ptr<Render::Text::DocView::DocumentText>& Ptr<Render::Text::DocView::DocumentText>::operator=(Render::Text::DocView::DocumentText& robj) {
    if (pObject)
        pObject->Release();
    pObject = &robj;
    return *this;
}
}   // namespace f4m_142283000

// @f4 0x142283040
namespace f4m_142283040 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_142283040(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_142283040

// @f4 0x142283090
namespace f4m_142283090 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_142283090(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_142283090

// @f4 0x1422830d0
namespace f4m_1422830d0 {
// src: PC_PDB_2019 0x1422830d0
namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class FontHandle;
		}
	}
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::Text::FontHandle>;
}
}   // namespace f4m_1422830d0

// @f4 0x142283110
namespace f4m_142283110 {
// The line cursor used while formatting a paragraph; copying it copies every member in declaration order, with
// the font and composition string references counted.

namespace Scaleform {

class RefCountVImpl
{
public:
    // AddRef and Release; the shared symbol list does not name these two yet.
    void FUN_14210ebf0();
    void FUN_14210ec90();
};

template <class C>
class Ptr
{
public:
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->FUN_14210ebf0();
        if (pObject)
            pObject->FUN_14210ec90();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

namespace Render { namespace Text {

class FontHandle : public RefCountVImpl
{
};

class CompositionStringBase : public RefCountVImpl
{
};

class DocView;
class TextFormat;

class Paragraph
{
public:
    struct CharacterInfo
    {
        CharacterInfo& operator=(const CharacterInfo& src);

        Ptr<TextFormat> pFormat;
        unsigned __int64 Index;
        wchar_t Character;
    };

    class CharactersIterator
    {
    public:
        CharacterInfo PlaceHolder;
        const Paragraph* pParagraph;
        const void* pFormatIter;
        unsigned __int64 CurTextIndex;
        unsigned __int64 FormatIndex;
        unsigned __int64 ParaLength;
    };
};

class LineBuffer
{
public:
    struct GlyphEntry;

    class GlyphInserter
    {
    public:
        GlyphInserter& operator=(const GlyphInserter& src)
        {
            pGlyphs = src.pGlyphs;
            pLine = src.pLine;
            GlyphIndex = src.GlyphIndex;
            GlyphsCount = src.GlyphsCount;
            NextGlyphIndex = src.NextGlyphIndex;
            return *this;
        }

        GlyphEntry* pGlyphs;
        void* pLine;
        unsigned GlyphIndex;
        unsigned GlyphsCount;
        unsigned NextGlyphIndex;
    };
};

class RightToLeftIterator
{
public:
    const void* pBuffer;
    const void* pBegin;
    const void* pEnd;
    const void* pCur;
    unsigned Index;
    unsigned Length;
    unsigned Pos;
    Paragraph::CharacterInfo CharInfo;
};

class GFxLineCursor
{
public:
    GFxLineCursor& operator=(const GFxLineCursor& src);

    LineBuffer::GlyphEntry* pPrevGrec;
    Ptr<FontHandle> pLastFont;
    unsigned LastCharCode;
    unsigned LastGlyphIndex;
    float LastAdvance;
    int LastGlyphWidth;
    int FirstGlyphWidth;
    unsigned long LastColor;
    Ptr<CompositionStringBase> pComposStr;
    unsigned __int64 ComposStrPosition;
    unsigned __int64 ComposStrLength;
    unsigned __int64 ComposStrCurPos;
    DocView* pDocView;
    const Paragraph* pParagraph;
    int LineWidth;
    int LineWidthWithoutTrailingSpaces;
    unsigned LineLength;
    float MaxFontAscent;
    float MaxFontDescent;
    float MaxFontLeading;
    Paragraph::CharactersIterator CharIter;
    Paragraph::CharacterInfo CharInfoHolder;
    int Indent;
    int LeftMargin;
    int RightMargin;
    LineBuffer::GlyphInserter GlyphIns;
    unsigned NumOfSpaces;
    unsigned NumOfTrailingSpaces;
    float FontScaleFactor;
    RightToLeftIterator RLCharIter;
    bool RightToLeft;
    bool LastKerning;
    bool LineHasNewLine;
    unsigned __int64 NumChars;
};

// src: PC_PDB_2019 0x142283110
GFxLineCursor& GFxLineCursor::operator=(const GFxLineCursor& src)
{
    pPrevGrec = src.pPrevGrec;
    pLastFont = src.pLastFont;
    LastCharCode = src.LastCharCode;
    LastGlyphIndex = src.LastGlyphIndex;
    LastAdvance = src.LastAdvance;
    LastGlyphWidth = src.LastGlyphWidth;
    FirstGlyphWidth = src.FirstGlyphWidth;
    LastColor = src.LastColor;
    pComposStr = src.pComposStr;
    ComposStrPosition = src.ComposStrPosition;
    ComposStrLength = src.ComposStrLength;
    ComposStrCurPos = src.ComposStrCurPos;
    pDocView = src.pDocView;
    pParagraph = src.pParagraph;
    LineWidth = src.LineWidth;
    LineWidthWithoutTrailingSpaces = src.LineWidthWithoutTrailingSpaces;
    LineLength = src.LineLength;
    MaxFontAscent = src.MaxFontAscent;
    MaxFontDescent = src.MaxFontDescent;
    MaxFontLeading = src.MaxFontLeading;
    CharIter = src.CharIter;
    CharInfoHolder = src.CharInfoHolder;
    Indent = src.Indent;
    LeftMargin = src.LeftMargin;
    RightMargin = src.RightMargin;
    GlyphIns = src.GlyphIns;
    NumOfSpaces = src.NumOfSpaces;
    NumOfTrailingSpaces = src.NumOfTrailingSpaces;
    FontScaleFactor = src.FontScaleFactor;
    RLCharIter = src.RLCharIter;
    RightToLeft = src.RightToLeft;
    LastKerning = src.LastKerning;
    LineHasNewLine = src.LineHasNewLine;
    NumChars = src.NumChars;
    return *this;
}

}}
}
}   // namespace f4m_142283110

// @f4 0x1422833e0
namespace f4m_1422833e0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph
{
public:
    struct CharacterInfo
    {
        CharacterInfo& operator=(const CharacterInfo& src);
    };
};

class RightToLeftIterator
{
public:
    RightToLeftIterator& operator=(const RightToLeftIterator& __that);
    const Paragraph* pParagraph;
    const wchar_t* ParaText;
    const unsigned int* IndexMap;
    const bool* MirroredBits;
    unsigned int ParaLen;
    int Index;
    unsigned int VIndex;
    uint8_t pad2c[0x4];
    Paragraph::CharacterInfo PlaceHolder;
};
}
}
}

void FUN_142277430(void*, const void*);

namespace Scaleform {
namespace Render {
namespace Text {
// src: PC_PDB_2019 0x1422833e0
RightToLeftIterator& RightToLeftIterator::operator=(const RightToLeftIterator& __that)
{
    pParagraph = __that.pParagraph;
    ParaText = __that.ParaText;
    IndexMap = __that.IndexMap;
    MirroredBits = __that.MirroredBits;
    ParaLen = __that.ParaLen;
    Index = __that.Index;
    VIndex = __that.VIndex;
    FUN_142277430(&PlaceHolder, &__that.PlaceHolder);
    return *this;
}
}
}
}
}   // namespace f4m_1422833e0

// @f4 0x142283790
namespace f4m_142283790 {
namespace Scaleform
{
    // src: Scaleform SDK (MemoryHeap; only the slots up to Free)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
        virtual void* Alloc(unsigned __int64 size, const void* info);
        virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
        virtual void Free(void* ptr);
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform
{
    // src: Scaleform SDK (Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        __forceinline Ptr& operator=(C* pobj)
        {
            if (pobj)
                pobj->AddRef();
            if (pObject)
                pObject->Release();
            pObject = pobj;
            return *this;
        }

        C* pObject;
    };

namespace Render
{
namespace Text
{
    // src: PC_PDB_2019 (Scaleform::Render::Text::TextFormat, reduced): non-thread-safe reference count at +8
    class TextFormat
    {
    public:
        ~TextFormat();

        static void operator delete(void* p) { DAT_146577eb0->Free(p); }

        void AddRef() { ++RefCount; }
        __forceinline void Release()
        {
            if (--RefCount == 0)
                delete this;
        }

        void* pAllocator;   // 00
        int RefCount;       // 08
    };

    // src: PC_PDB_2019 (Scaleform::Render::Text::Paragraph, reduced)
    class Paragraph
    {
    public:
        // src: PC_PDB_2019 (Paragraph::CharacterInfo)
        struct CharacterInfo
        {
            Ptr<TextFormat> pFormat;      // 00
            unsigned __int64 Index;       // 08
            wchar_t Character;            // 10
        };

        TextFormat* GetTextFormatPtr(unsigned __int64 index) const;
    };

    // src: PC_PDB_2019 (Scaleform::Render::Text::RightToLeftIterator)
    class RightToLeftIterator
    {
    public:
        Paragraph::CharacterInfo& operator*();

        const Paragraph* pParagraph;            // 00
        const wchar_t* ParaText;                // 08
        const unsigned int* IndexMap;           // 10
        const bool* MirroredBits;               // 18
        unsigned int ParaLen;                   // 20
        int Index;                              // 24
        unsigned int VIndex;                    // 28
        Paragraph::CharacterInfo PlaceHolder;   // 30
    };

    // src: PC_PDB_2019 0x142283790 (Scaleform/Render/Text/Text_DocView.cpp)
    Paragraph::CharacterInfo& RightToLeftIterator::operator*()
    {
        if (Index >= 0) {
            PlaceHolder.Character = ParaText[Index];
            PlaceHolder.Index = VIndex;
            PlaceHolder.pFormat = pParagraph->GetTextFormatPtr(IndexMap[Index]);
        } else {
            PlaceHolder.Character = 0;
            PlaceHolder.Index = 0;
            PlaceHolder.pFormat = 0;
        }
        return PlaceHolder;
    }
}
}
}
}   // namespace f4m_142283790

// @f4 0x142283970
namespace f4m_142283970 {
namespace Scaleform {
namespace Render {
namespace Text {

class CompositionStringBase {
public:
    virtual ~CompositionStringBase();
    virtual uint64_t GetPosition() const = 0;
    virtual uint64_t GetLength() const = 0;
};

class Paragraph {
public:
    class CharactersIterator {
    public:
        void* pParagraph;
        void* pTextPos;
        void* pFormatPos;
        void* pCurFormat;
        uint64_t CurTextIndex;
        uint64_t FormatRunLen;
        uint64_t FormatRunPos;
        uint64_t CurIndex;

        void operator+=(uint64_t n);
    };

    uint64_t pVtableOrBase;
    uint64_t Field08;
    uint64_t Field10;
    uint64_t Field18;
    uint64_t Field20;
    uint64_t Field28;
    uint64_t Field30;
    uint64_t StartIndex;
};

class RightToLeftIterator {
public:
    uint64_t Field00;
    uint64_t Field08;
    uint64_t Field10;
    uint64_t Field18;
    uint32_t Field20;
    int32_t CurIndex;
    uint32_t CurOffset;
    uint32_t Field2C;
    uint64_t Field30;
    uint64_t Field38;
    uint64_t Field40;

    void operator+=(unsigned int n) {
        if (CurIndex >= 0) {
            CurIndex -= static_cast<int32_t>(n);
            CurOffset += n;
        }
    }
};

class GFxLineCursor {
public:
    void operator+=(unsigned int n);

private:
    void* pPrevGrec;
    void* pLastFont;
    uint32_t LastCharCode;
    uint32_t LastGlyphIndex;
    float LastAdvance;
    int32_t LastGlyphWidth;
    int32_t FirstGlyphWidth;
    uint32_t LastColor;
    CompositionStringBase* pComposStr;
    uint64_t ComposStrPosition;
    uint64_t ComposStrLength;
    uint64_t ComposStrCurPos;
    void* pDocView;
    const Paragraph* pParagraph;
    int32_t LineWidth;
    int32_t LineWidthWithoutTrailingSpaces;
    uint32_t LineLength;
    float MaxFontAscent;
    float MaxFontDescent;
    float MaxFontLeading;
    Paragraph::CharactersIterator CharIter;
    uint64_t CharInfo0;
    uint64_t CharInfo1;
    uint64_t CharInfo2;
    int32_t Indent;
    int32_t LeftMargin;
    int32_t RightMargin;
    uint32_t MarginPad;
    uint64_t GlyphIns0;
    uint64_t GlyphIns1;
    uint64_t GlyphIns2;
    uint64_t GlyphIns3;
    uint32_t NumOfSpaces;
    uint32_t NumOfTrailingSpaces;
    float FontScaleFactor;
    uint32_t ScalePad;
    RightToLeftIterator RLCharIter;
    bool RightToLeft;
    bool LastKerning;
    bool LineHasNewLine;
    uint64_t NumChars;
};

// src: PC_PDB_2019 0x142283970
void GFxLineCursor::operator+=(unsigned int n) {
    if (pComposStr && pComposStr->GetLength() != 0) {
        uint64_t curPos = pParagraph->StartIndex + CharIter.CurIndex;
        if (curPos <= pComposStr->GetPosition()) {
            uint64_t count = n;
            uint64_t origN = n;
            if (curPos + count >= pComposStr->GetPosition()) {
                uint64_t diff = pComposStr->GetPosition() - curPos;
                if (diff < count) {
                    count = diff;
                }
                uint64_t newComposPos = ComposStrCurPos + (origN - count);
                if (newComposPos > pComposStr->GetLength()) {
                    count = ComposStrCurPos + origN - pComposStr->GetLength();
                    uint64_t composLen = pComposStr->GetLength();
                    NumChars += composLen;
                    ComposStrCurPos = composLen;
                } else {
                    ComposStrCurPos = newComposPos;
                    NumChars += origN - count;
                }
                n = static_cast<unsigned int>(count);
            }
        }
    }

    if (n != 0) {
        uint64_t delta = n;
        if (!RightToLeft) {
            CharIter += delta;
            NumChars += delta;
            return;
        }
        RLCharIter += static_cast<unsigned int>(delta);
        NumChars += delta;
    }
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142283970

// @f4 0x142283ad0
namespace f4m_142283ad0 {
// Scaleform release helpers and the aligned block allocator used by this destructor.
extern "C" void FUN_14210ecb0(void* object);   // Scaleform::RefCountNTSImpl::Release
extern "C" void FUN_14210ec90(void* object);   // Scaleform::RefCountVImpl::Release
extern "C" void FUN_140003110(void* block);    // operator delete

// src: PDB 1.10.155
struct FormatDataEntry_ {
    void* reserved00;
    void* pFont;
    void* pImage;
    void* reserved18;
}; // 0x20 bytes

// src: reasoned
struct FormatDataHeader_ {
    int count;
    int reserved04;
};

void* FUN_142283ad0(FormatDataEntry_* object, unsigned int flags) // src: PC_PDB_2019 0x142283ad0
{
    unsigned int bits = flags;
    if ((bits & 2) != 0)
    {
        FormatDataHeader_* header = reinterpret_cast<FormatDataHeader_*>(
            reinterpret_cast<char*>(object) - 8);
        char* block = reinterpret_cast<char*>(header);
        int count = header->count;
        __int64 entryOffset = static_cast<__int64>(count) * 32 + 8;
        if (--count >= 0)
        {
            void** cursor = reinterpret_cast<void**>(
                reinterpret_cast<char*>(object) + entryOffset);
            do
            {
                void* image = cursor[-3];
                cursor -= 4;
                if (image)
                    FUN_14210ecb0(image);
                if (*cursor)
                    FUN_14210ec90(*cursor);
            } while (--count >= 0);
        }
        if ((bits & 1) != 0)
            FUN_140003110(block);
        return block;
    }

    void* image = object->pImage;
    if (image)
        FUN_14210ecb0(image);
    void* font = object->pFont;
    if (font)
        FUN_14210ec90(font);
    if ((bits & 1) != 0)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_142283ad0

// @f4 0x142283ba0
namespace f4m_142283ba0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_140003110(void*);
void FUN_14210ec90(void*, int);

void* FUN_142283ba0(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        FUN_14210ec90(apArg1->m8, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142283ba0

// @f4 0x142283be0
namespace f4m_142283be0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142283be0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142283be0

// @f4 0x142283c20
namespace f4m_142283c20 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210eae0(void*, int);

void* FUN_142283c20(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142283c20

// @f4 0x142283c60
namespace f4m_142283c60 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_142282a70(void*, int);

void* FUN_142283c60(void* apArg1, int apArg2)
{
    FUN_142282a70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142283c60

// @f4 0x142283ca0
namespace f4m_142283ca0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_142276fa0(void*, int);

void* FUN_142283ca0(void* apArg1, int apArg2)
{
    FUN_142276fa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142283ca0

// @f4 0x142283ce0
namespace f4m_142283ce0 {
struct Object;
struct Object2;

struct Object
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
    virtual void vf12(void*);
};

struct Object2
{
    void* m0; // +0x0
};

extern Object* DAT_146577eb0;

void* FUN_142283ce0(Object2* apArg1, int apArg2)
{
    DAT_146577eb0->vf12(apArg1->m0);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142283ce0

// @f4 0x142283d30
namespace f4m_142283d30 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_142067270(void*, int);

void* FUN_142283d30(void* apArg1, int apArg2)
{
    FUN_142067270(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142283d30

// @f4 0x142283d70
namespace f4m_142283d70 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210eae0(void*, int);

void* FUN_142283d70(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142283d70

// @f4 0x142283e30
namespace f4m_142283e30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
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
    virtual Object3* vf14(void*, int, void*);
};

struct Object3
{
    uint8_t pad0[0x38];
    unsigned int m38; // +0x38
    unsigned int m3c; // +0x3c
    unsigned short m40; // +0x40
};

extern Object2* DAT_146577eb0;
void* FUN_1423e76e0(Object3*);
void* FUN_1423e7d10(void*, void*);

bool FUN_142283e30(Object* apArg1, void* apArg2)
{
    int tmp;
    if (apArg1->m28 == 0)
    {
        tmp = 0x4a;
        Object3* result = (Object3*)(DAT_146577eb0->vf14(apArg1, 0 + 0x48, &tmp));
        Object3* value4;
        if (result != 0)
        {
            FUN_1423e76e0(result);
            result->m38 = 0xbf800000;
            result->m3c = 0xbf800000;
            result->m40 = 0;
            value4 = result;
        }
        else
        {
            value4 = 0;
        }
        apArg1->m28 = value4;
    }
    void* result3 = FUN_1423e7d10(apArg1->m28, apArg2);
    return (result3 != 0);
}
}   // namespace f4m_142283e30

// @f4 0x142283f10
namespace f4m_142283f10 {
namespace Scaleform {

struct ArrayDefaultPolicy;
template <class T, int Stat> struct AllocatorLH;

template <class T, class Allocator, class Policy>
struct ArrayData {
    typedef T ValueType;

    T* Data;
    size_t Size;
    size_t Capacity;
};

template <class Data>
class ArrayBase {
    Data Storage;

public:
    size_t GetSize() const { return Storage.Size; }
    const typename Data::ValueType& operator[](size_t index) const { return Storage.Data[index]; }
    void InsertAt(size_t index, const typename Data::ValueType& value);
};

template <class T, int Stat, class Policy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, Policy> > {};

template <class T>
class Ptr {
    T* pObject;

public:
    ~Ptr();
};

namespace Alg {
template <class Array, class Value, class Compare>
size_t LowerBoundSliced(const Array& array, size_t first, size_t last, const Value& value,
                        Compare less)
{
    ptrdiff_t count = last - first;
    while (count > 0) {
        const ptrdiff_t half = count >> 1;
        const size_t middle = first + half;
        if (less(array[middle], value)) {
            first = middle + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return first;
}

template <class Array, class Value, class Compare>
size_t LowerBound(const Array& array, const Value& value, Compare less)
{
    return LowerBoundSliced(array, 0, array.GetSize(), value, less);
}
}

namespace Render {
namespace Text {

struct ImageDesc;

class DocView {
public:
    struct ImageSubstitutor {
        struct Element;
        void AddImageDesc(const Element& element);
        ImageDesc* FindImageDesc(const wchar_t* text, size_t length, size_t* foundLength);

    private:
        ArrayLH<Element, 2, ArrayDefaultPolicy> Elements;
    };
};

struct DocView::ImageSubstitutor::Element {
    wchar_t Text[20];
    Ptr<ImageDesc> Image;
    unsigned char Length;
};

class ImageSubstCmp {
public:
    struct Comparable {
        const wchar_t* Text;
        size_t Length;
    };

    static int StrCompare(const wchar_t* text, size_t length, const wchar_t* other,
                          size_t otherLength, bool prefix)
    {
        int difference;
        if (length) {
            const size_t originalLength = length;
            const size_t originalOtherLength = otherLength;
            int first;
            int second;
            do {
                first = *text++;
                second = *other++;
            } while (--length && first && first == second && --otherLength);

            if (first == second && otherLength && (!prefix || length))
                difference = static_cast<int>(originalLength - originalOtherLength);
            else
                difference = first - second;
        } else {
            difference = -static_cast<int>(otherLength);
        }
        return difference;
    }

    static int InsLess(const DocView::ImageSubstitutor::Element& element, const Comparable& value)
    {
        return -StrCompare(value.Text, value.Length, element.Text, element.Length, true) < 0;
    }
};

// src: PC_PDB_2019 0x142283f10
void DocView::ImageSubstitutor::AddImageDesc(const Element& element)
{
    if (!FindImageDesc(element.Text, element.Length, nullptr)) {
        const ImageSubstCmp::Comparable comparable = {element.Text, element.Length};
        const size_t index = Alg::LowerBound(Elements, comparable, ImageSubstCmp::InsLess);
        Elements.InsertAt(index, element);
    }
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142283f10
