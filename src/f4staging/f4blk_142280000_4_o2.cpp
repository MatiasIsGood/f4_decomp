// src/f4staging/f4blk_142280000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142284040
namespace f4m_142284040 {
class AllocatorBase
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
    virtual void* unknown050(uint64_t count, const uint32_t& flags, uint32_t line);
};

void* FUN_142284040(const void* object, uint64_t count, const char* file, uint32_t line)
{
    AllocatorBase* allocator = (AllocatorBase*)object;
    uint32_t flags = 0x4a;
    return allocator->unknown050(count, flags, line);
}
}   // namespace f4m_142284040

// @f4 0x142284070
namespace f4m_142284070 {
// src: PC_PDB_2019 0x142284070

namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID, class Policy = ArrayDefaultPolicy>
class ArrayDH {};

namespace Render {
namespace Text {

class StyleManagerBase;
class TextFormat;
class ParagraphFormat;

class StyledText {
public:
    struct HTMLImageTagInfo {};

protected:
    friend class DocView;
    bool ParseHtml(
        char const* putf8Str,
        unsigned __int64 utf8Len,
        ArrayDH<HTMLImageTagInfo, 2, ArrayDefaultPolicy>* pimgInfoArr = 0,
        bool multiline = true,
        bool condenseWhite = false,
        StyleManagerBase const* pstyleMgr = 0,
        TextFormat const* pdefTextFmt = 0,
        ParagraphFormat const* pdefParaFmt = 0);
};

class DocView {
public:
    enum
    {
        Flags_Multiline = 0x4
    };

    enum
    {
        ViewNotify_TextChange            = 0x2,
        ViewNotify_ScrollingParamsChange = 0x4
    };

    virtual ~DocView();
    virtual void OnDocumentChanged(unsigned int notifyMask);

    void AppendHtml(
        char const* putf8Str,
        unsigned __int64 utf8Len,
        bool condenseWhite,
        ArrayDH<StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy>* pimgInfoArr);

    bool IsMultiline() const { return (Flags & Flags_Multiline) != 0; }

protected:
    char pad08[8];
    StyledText* pDocument;
    char pad18[328 - 24];
    unsigned char Flags;
    char pad149[336 - 329];
};

void DocView::AppendHtml(
    char const* putf8Str,
    unsigned __int64 utf8Len,
    bool condenseWhite,
    ArrayDH<StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy>* pimgInfoArr)
{
    if (utf8Len == (unsigned __int64)-1)
        utf8Len = strlen(putf8Str);
    pDocument->ParseHtml(putf8Str, utf8Len, pimgInfoArr, IsMultiline(), condenseWhite);
    OnDocumentChanged(ViewNotify_TextChange | ViewNotify_ScrollingParamsChange);
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142284070

// @f4 0x1422840e0
namespace f4m_1422840e0 {
struct DispatchObject_1422840e0
{
    virtual void unk00();
    virtual void unk08(int code);
    uint64_t field08;                  
    void* target;                    
    uint8_t unk18[0x130];            
    uint8_t flags;                   
};

int64_t FUN_142110020(void* source);
void FUN_1423e4af0(void* target, void* source, int64_t index, void* arg5, uint8_t bit, uint8_t flag, uint64_t zero1, uint64_t zero2, uint64_t zero3);

void FUN_1422840e0(DispatchObject_1422840e0* object, void* source, int64_t index, uint8_t flag, void* arg5)
{
    if (index == -1)
        index = FUN_142110020(source);

    uint8_t bit = (uint8_t)(object->flags >> 2) & 1;
    FUN_1423e4af0(object->target, source, index, arg5, bit, flag, 0, 0, 0);
    object->unk08(6);
}
}   // namespace f4m_1422840e0

// @f4 0x142284170
namespace f4m_142284170 {
namespace Scaleform {
namespace Render {
namespace Text {

class TextFormat;
class ParagraphFormat;

enum NewLinePolicy
{
    NEW_LINE_POLICY_0 = 0,
    NEW_LINE_POLICY_1 = 1
};

class StyledText
{
public:
    uint64_t GetLength() const;
    bool GetTextAndParagraphFormat(TextFormat const** textFormat, ParagraphFormat const** paragraphFormat, uint64_t index);
    uint64_t AppendString(char const* text, uint64_t len, NewLinePolicy policy);
    uint64_t AppendString(char const* text, uint64_t len, NewLinePolicy policy, TextFormat const* textFormat, ParagraphFormat const* paragraphFormat);
};

class DocView_284170
{
public:
    uint8_t pad00[0x10];
    StyledText* pDocument;
    uint8_t pad18[0x133];
    uint8_t FlagsEx;

    void AppendText(char const* putf8Str, unsigned __int64 utf8Len);
};

}
}
}

uint64_t FUN_14227c8d0(Scaleform::Render::Text::StyledText* styledText);
bool FUN_14227d320(Scaleform::Render::Text::StyledText* styledText,
    Scaleform::Render::Text::TextFormat const** textFormat,
    Scaleform::Render::Text::ParagraphFormat const** paragraphFormat,
    uint64_t index);
uint64_t FUN_142278730(Scaleform::Render::Text::StyledText* styledText, char const* text, uint64_t len,
    Scaleform::Render::Text::NewLinePolicy policy);
uint64_t FUN_142278750(Scaleform::Render::Text::StyledText* styledText, char const* text, uint64_t len,
    Scaleform::Render::Text::NewLinePolicy policy,
    Scaleform::Render::Text::TextFormat const* textFormat,
    Scaleform::Render::Text::ParagraphFormat const* paragraphFormat);

// src: PC_PDB_2019 0x142284170
void Scaleform::Render::Text::DocView_284170::AppendText(char const* putf8Str, unsigned __int64 utf8Len)
{
    Scaleform::Render::Text::TextFormat const* ptxtfmt;
    Scaleform::Render::Text::ParagraphFormat const* pparafmt;
    uint64_t length = FUN_14227c8d0(pDocument);

    if (length != 0 && FUN_14227d320(pDocument, &ptxtfmt, &pparafmt, length - 1))
    {
        uint64_t textFormat = *(uint64_t*)&ptxtfmt;
        uint64_t paragraphFormat = *(uint64_t*)&pparafmt;
        *(uint64_t*)(uint8_t*)&ptxtfmt = textFormat;
        *(uint64_t*)(uint8_t*)&pparafmt = paragraphFormat;
        FUN_142278750(pDocument, putf8Str, utf8Len,
            (Scaleform::Render::Text::NewLinePolicy)((~(FlagsEx >> 3)) & 1), ptxtfmt, pparafmt);
    }
    else
    {
        FUN_142278730(pDocument, putf8Str, utf8Len,
            (Scaleform::Render::Text::NewLinePolicy)((~(FlagsEx >> 3)) & 1));
    }

    void** vtable = *(void***)this;
    ((void (__fastcall *)(DocView_284170*, int))vtable[1])(this, 6);
}
}   // namespace f4m_142284170

// @f4 0x142284230
namespace f4m_142284230 {
// src: PC_PDB_2019 0x142284230
// Scaleform::Render::Text::DocView::AppendText: append a string using the formats of the document's last character
// (when there is one), then tell the view the text changed.

namespace Scaleform {
namespace Render {
namespace Text {

class TextFormat;
class ParagraphFormat;

class StyledText
{
public:
    enum NewLinePolicy
    {
        NLP_ReplaceCRLF,
        NLP_CompressCRLF
    };

    unsigned __int64 GetLength() const;
    bool GetTextAndParagraphFormat(const TextFormat** ppdestTextFmt, const ParagraphFormat** ppdestParaFmt,
        unsigned __int64 pos);
    unsigned __int64 AppendString(const wchar_t* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy);
    unsigned __int64 AppendString(const wchar_t* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy,
        const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);
};

class DocView
{
public:
    class DocumentText : public StyledText
    {
    };

    enum ViewNotificationMasks
    {
        ViewNotify_SignificantTextChange = 0x2,
        ViewNotify_TextChange = 0x4
    };

    enum RTFlagsType
    {
        RTFlags_ReplaceCRLF = 0x8
    };

    virtual ~DocView();
    virtual void OnDocumentChanged(unsigned notifyMask);

    StyledText::NewLinePolicy GetNewLinePolicy() const
    {
        return (RTFlags & RTFlags_ReplaceCRLF) ? StyledText::NLP_ReplaceCRLF : StyledText::NLP_CompressCRLF;
    }

    void AppendText(const wchar_t* pwStr, unsigned __int64 strLen);

    int RefCount;                   // 08 (RefCountImpl)
    DocumentText* pDocument;        // 10 (Ptr<DocumentText>)
    char Fields18[0x14b - 0x18];
    unsigned char RTFlags;          // 14B
};

void DocView::AppendText(const wchar_t* pwStr, unsigned __int64 strLen)
{
    const TextFormat* ptextFmt;
    const ParagraphFormat* pparaFmt;
    unsigned __int64 len = pDocument->GetLength();
    if (len > 0 && pDocument->GetTextAndParagraphFormat(&ptextFmt, &pparaFmt, len - 1))
        pDocument->AppendString(pwStr, strLen, GetNewLinePolicy(), ptextFmt, pparaFmt);
    else
        pDocument->AppendString(pwStr, strLen, GetNewLinePolicy());
    OnDocumentChanged(ViewNotify_SignificantTextChange | ViewNotify_TextChange);
}

}
}
}
}   // namespace f4m_142284230

// @f4 0x1422842f0
namespace f4m_1422842f0 {
namespace Scaleform { namespace Render { namespace Text {
class LineBuffer {
public:
    union FormatDataEntry { void* pFont; void* pFormat; };
    class GlyphIterator {
    public:
        GlyphIterator(void* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData);
        uint64_t m_data[8];
    };
    class Line {
    public:
        bool IsData8() const { return ((Flags >> 31) & 1) != 0; }
        unsigned GetNumGlyphs() const { return IsData8() ? Data8.GlyphsCount : Data32.GlyphsCount; }
        void* GetGlyphs() const { return IsData8() ? (void*)Data8.Glyphs : (void*)Data32.Glyphs; }
        FormatDataEntry* GetFormatData() const;
        GlyphIterator Begin() const;
        unsigned Flags;   // 00
        union {
            struct { unsigned GlyphsCount; uint8_t pad[0x22]; uint8_t Glyphs[1]; } Data32;   // count 04, glyphs 2a
            struct { uint8_t pad[0x18]; uint8_t GlyphsCount; uint8_t pad2; uint8_t Glyphs[1]; } Data8;   // count 1c, glyphs 1e
        };
    };
};
}}}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x1422842f0
LineBuffer::GlyphIterator LineBuffer::Line::Begin() const {
    unsigned numGlyphs = GetNumGlyphs();
    void* pglyphs = GetGlyphs();
    return GlyphIterator(pglyphs, numGlyphs, GetFormatData());
}
}   // namespace f4m_1422842f0

// @f4 0x1422843a0
namespace f4m_1422843a0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_14228e570(Container* object, void* context, uint64_t size);

void FUN_1422843a0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_14228e570(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_14228e570(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1422843a0

// @f4 0x1422843f0
namespace f4m_1422843f0 {
// Empty stub: returns immediately without touching any state.
void FUN_1422843f0() {
}
}   // namespace f4m_1422843f0

// @f4 0x142284660
namespace f4m_142284660 {
// src: PC_PDB_2019 0x142284660
// Scaleform HashSetBase<HashNode<const TextFormat*, Ptr<FontHandle>>>::Clear: drops the font handles of all used
// entries, marks them empty, frees the table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace Render
{
namespace Text
{
class TextFormat;

class FontHandle
{
public:
    void FUN_14210ec90();   // drops a reference (not bound to its name)
};
}
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->FUN_14210ec90();
    }

    C* pObject;
};

template <class C>
class IdentityHash
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorDH
{
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<const Render::Text::TextFormat*, Ptr<Render::Text::FontHandle>, IdentityHash<const Render::Text::TextFormat*> > SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorDH<SetC, 2> SetAllocator;
typedef HashsetNodeEntry<SetC, SetHashF> SetEntry;

template <>
void HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142284660

// @f4 0x1422846f0
namespace f4m_1422846f0 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

void FUN_14210ec90(void*);

void FUN_1422846f0(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        FUN_14210ec90(apArg1->m10);
    }
    apArg1->m0 = -2;
}
}   // namespace f4m_1422846f0

// @f4 0x1422847a0
namespace f4m_1422847a0 {
namespace Scaleform
{
	class MemoryHeap
	{
	public:
		virtual ~MemoryHeap();
		virtual void V01();
		virtual void V02();
		virtual void V03();
		virtual void V04();
		virtual void V05();
		virtual void V06();
		virtual void V07();
		virtual void V08();
		virtual void V09();
		virtual void* Alloc(size_t aSize, const void* apInfo);
		virtual void* Realloc(void* apOld, size_t aNewSize);
		virtual void Free(void* apMem);
	};

	extern MemoryHeap* DAT_146577eb0;

	template <class T, int Stat>
	struct AllocatorLH
	{
	};

	struct ArrayDefaultPolicy
	{
		size_t Capacity;
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		~ArrayDataBase();

		T* Data;
		size_t Size;
		SizePolicy Policy;
	};

	namespace Render
	{
		namespace Text
		{
			class DocView
			{
			public:
				struct ImageSubstitutor
				{
					struct Element
					{
						void* pImageDesc;
						uint64_t SubString;
					};

					static void operator delete(void* p) { DAT_146577eb0->Free(p); }

					ArrayDataBase<Element, AllocatorLH<Element, 2>, ArrayDefaultPolicy> Elements;
				};

				void ClearImageSubstitutor();

				const void* const* vtable;
				volatile int RefCount;
				void* pDocument;
				void* pFontManager;
				void* pDocumentListener;
				void* pHighlight;
				ImageSubstitutor* pImageSubstitutor;
			};

			// src: PC_PDB_2019 0x1422847a0
			void DocView::ClearImageSubstitutor()
			{
				delete pImageSubstitutor;
				pImageSubstitutor = 0;
			}
		}
	}
}
}   // namespace f4m_1422847a0

// @f4 0x142284870
namespace f4m_142284870 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct DocViewLayout
{
    uint8_t unknown000[0x148];
    uint8_t Flags;
    uint8_t unknown149[2];
    uint8_t RTFlags;
};

void FUN_142284870(DocViewLayout* object)
{
    uint8_t flags = object->Flags;
    if ((flags & 8) != 0)
    {
        object->Flags = flags & 0xf7;
        object->RTFlags |= 2;
    }
}
}   // namespace f4m_142284870

// @f4 0x142284890
namespace f4m_142284890 {
// src: PC_PDB_2019 0x142284890

extern "C" void FUN_14210ec90(void*);

namespace Scaleform {

class RefCountNTSImpl {
public:
    void Release() const;
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}
    Ptr(T* p) : pObject(p) {}

    void Clear() {
        if (pObject)
            pObject->Release();
        pObject = 0;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }
    bool operator!() const { return pObject == 0; }
};

namespace Render {
namespace Text {

class LineBuffer {
public:
    struct LineArray {
        void* Data;
        unsigned int Size;
        unsigned int Capacity;
    } Lines;
    char pad[0x44 - sizeof(LineArray)];
    unsigned char DummyLineFlag;
    char pad2[96 - 0x45];

    void RemoveLines(unsigned int start, unsigned int count);

    void Clear() {
        unsigned char& f = DummyLineFlag;
        f |= 1;
        RemoveLines(0, Lines.Size);
    }
};

class FontManagerBase;

class DocView {
public:
    class DocumentText : public RefCountNTSImpl {};
    class DocumentListener : public RefCountNTSImpl {};
    class EditorKitBase {
    public:
        void Release() {
            FUN_14210ec90(this);
        }
    };

    void* vfptr;
    uint64_t pad08;
    Ptr<DocumentText> pDocument;
    Ptr<FontManagerBase> pFontManager;
    Ptr<DocumentListener> pDocumentListener;
    void* pHighlight;
    void* pImageSubstitutor;
    uint64_t BeginSelection;
    uint64_t EndSelection;
    uint64_t pad48;
    LineBuffer mLineBuffer;
    char ViewRect[16];
    unsigned int TextWidth;
    unsigned int TextHeight;
    unsigned int MaxLength;
    char MaxVScroll[12];
    Ptr<EditorKitBase> pEditorKit;
    char Filter[80];
    void* pLog;
    unsigned long BorderColor;
    unsigned long BackgroundColor;
    unsigned short FormatCounter;
    unsigned short FontScaleFactor;
    float Outline;
    unsigned char Flags;
    unsigned char AlignProps;
    unsigned char FlagsEx;
    unsigned char RTFlags;
    char padEnd[4];

    void Close();
};

void DocView::Close() {
    if (!pDocument)
        return;

    pDocument.Clear();
    pDocumentListener.Clear();
    pEditorKit.Clear();
    mLineBuffer.Clear();
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142284890

// @f4 0x142284980
namespace f4m_142284980 {
// src: PC_PDB_2019 0x142284980
// Walks the document's lines and reports the first one that is not left-aligned.

namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class Format
			{
			public:
				bool IsNonLeftAligned() const { return (m_usFlags & 0x600) != 0; }

				unsigned char m_unk0[0x22];     // 0x0
				unsigned short m_usFlags;       // 0x22
			};

			class Line
			{
			public:
				unsigned char m_unk0[0x18];     // 0x0
				Format* pFormat;                // 0x18
			};

			class DocView
			{
			public:
				class DocumentText
				{
				public:
					Line* GetLine(unsigned int i) const { return (i < m_uiLineCount) ? m_pLines[i] : 0; }

					unsigned char m_unk0[0x18];     // 0x0
					Line** m_pLines;                // 0x18
					unsigned int m_uiLineCount;     // 0x20
				};

				bool ContainsNonLeftAlignment() const;

			private:
				unsigned char m_unk0[0x10];     // 0x0
				DocumentText* pDocument;        // 0x10
			};

			bool DocView::ContainsNonLeftAlignment() const
			{
				unsigned int uiCount = pDocument->m_uiLineCount;
				unsigned int i = 0;

				while (i < uiCount)
				{
					Line* pLine = pDocument->GetLine(i);

					if (pLine->pFormat->IsNonLeftAligned())
						return true;

					i++;
				}

				return false;
			}
		}
	}
}
}   // namespace f4m_142284980

// @f4 0x1422849d0
namespace f4m_1422849d0 {
struct Object_1422849d0
{
    float left;
    float top;
    float right;
    float bottom;
};

Object_1422849d0* FUN_1422849d0(Object_1422849d0* rect, float delta)
{
    rect->left = rect->left + delta;
    rect->right = rect->right - delta;
    rect->top = rect->top + delta;
    rect->bottom = rect->bottom - delta;
    return rect;
}
}   // namespace f4m_1422849d0

// @f4 0x142284a10
namespace f4m_142284a10 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Rect
{
public:
    // Moves each edge inwards by the given amount.
    // src: PC_PDB_2019 0x142284a10
    Rect& Contract(T l, T t, T r, T b)
    {
        x2 -= r;
        x1 += l;
        y1 += t;
        y2 -= b;
        return *this;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

template Rect<float>& Rect<float>::Contract(float l, float t, float r, float b);

}
}
}   // namespace f4m_142284a10

// @f4 0x142284a50
namespace f4m_142284a50 {
void* FUN_142936d6e(void* dest, const void* src, size_t count);

void* FUN_142284a50(void* dest, const void* src, size_t count)
{
    return FUN_142936d6e(dest, src, count * 0x38);
}
}   // namespace f4m_142284a50

// @f4 0x142284a60
namespace f4m_142284a60 {
void* FUN_142936d6e(void* dest, const void* src, size_t count);

void* FUN_142284a60(void* dest, const void* src, size_t count)
{
    return FUN_142936d6e(dest, src, count * 0x38);
}
}   // namespace f4m_142284a60

// @f4 0x142284a70
namespace f4m_142284a70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace Render
{
namespace Text
{
struct FontHandle;

class FontManagerBase
{
public:
    struct FontSearchPathInfo;

    virtual void* unknown000(uint32_t flags);
    virtual FontHandle* unknown008(const char* name, uint32_t style, bool allowList, FontSearchPathInfo* searchInfo) = 0;
    virtual FontHandle* unknown010() = 0;
    virtual void unknown018() = 0;
};
}
}
}

Scaleform::Render::Text::FontHandle* FUN_142284a70(
    Scaleform::Render::Text::FontManagerBase* object,
    const char* pfontName,
    bool bold,
    bool italic,
    bool device,
    bool allowListOfFonts,
    Scaleform::Render::Text::FontManagerBase::FontSearchPathInfo* searchInfo);

Scaleform::Render::Text::FontHandle* FUN_142284a70(
    Scaleform::Render::Text::FontManagerBase* object,
    const char* pfontName,
    bool bold,
    bool italic,
    bool device,
    bool allowListOfFonts,
    Scaleform::Render::Text::FontManagerBase::FontSearchPathInfo* searchInfo)
{
    return object->unknown008(pfontName,
        (bold ? 2 : 0) | (italic ? 1 : 0) | (device ? 0x10 : 0),
        allowListOfFonts, searchInfo);
}
}   // namespace f4m_142284a70

// @f4 0x142284b40
namespace f4m_142284b40 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, DocView::CreateVisibleTextLayout
// src: PC_PDB_2019 0x142284b40

namespace Scaleform { namespace Render {

struct GlyphParam
{
    void*          pFont;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;

    enum FlagsType
    {
        OptRead    = 0x0001,
        AutoFit    = 0x0002,
        FauxBold   = 0x0008,
        FauxItalic = 0x0010,
        BitmapFont = 0x0100,
        OutlineMask= 0xF000
    };
    void Clear() { pFont=0; GlyphIndex=0; FontSize=0; Flags=0; BlurX=0; BlurY=0; BlurStrength=16; }
    void SetOptRead(bool f)       { if(f) Flags |= OptRead;    else Flags &= ~OptRead; }
    void SetAutoFit(bool f)       { if(f) Flags |= AutoFit;    else Flags &= ~AutoFit; }
    void SetStretch(bool f)       { if(f) Flags |= 4;          else Flags &= ~4; }
    void SetFauxBold(bool f)      { if(f) Flags |= FauxBold;   else Flags &= ~FauxBold; }
    void SetFauxItalic(bool f)    { if(f) Flags |= FauxItalic; else Flags &= ~FauxItalic; }
    void SetBitmapFont(bool f)
    {
        if(f)
        {
            Flags |= BitmapFont;
            SetOptRead(true);
            SetAutoFit(false);
            SetStretch(false);
        }
        else
        {
            Flags &= ~BitmapFont;
        }
    }
    void SetOutline(unsigned outline)
    {
        Flags &= ~OutlineMask;
        Flags |= (outline & 0xF) << 12;
    }
};

struct TextFieldParam
{
    GlyphParam   TextParam;
    GlyphParam   ShadowParam;
    unsigned int ShadowColor;
    float        ShadowOffsetX;
    float        ShadowOffsetY;
    void Clear() { TextParam.Clear(); ShadowParam.Clear(); ShadowColor = 0; ShadowOffsetX = 0; ShadowOffsetY = 0; }
    TextFieldParam() { Clear(); }
};

struct RectF
{
    float x1, y1, x2, y2;
    void SetRect(float l, float t, float r, float b) { x1=l; y1=t; x2=r; y2=b; }
    void SetRect(const RectF& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
};

class Color
{
public:
    Color(unsigned raw32) { Raw = raw32; }
    unsigned char GetAlpha() const { return Channels.Alpha; }
private:
    struct Rgb32 { unsigned char Blue, Green, Red, Alpha; };
    union { Rgb32 Channels; unsigned Raw; };
};

class TextLayout
{
public:
    class Builder
    {
    public:
        void SetBackground(unsigned long bkColor, unsigned long brColor);
        void SetBounds(const RectF& b) { Bounds.SetRect(b); }
    private:
        TextFieldParam Param;
        RectF          Bounds;
    };
};

namespace Text {

class CompositionStringBase;

class Highlighter
{
public:
    void UpdateGlyphIndices(const CompositionStringBase* pcs);
    bool IsValid() const { return Valid; }
    void Validate() { Valid = true; }
private:
    char pad[48];
    bool Valid;
};

class EditorKitBase
{
public:
    virtual ~EditorKitBase();
    virtual void AddDrawCursorInfo(TextLayout::Builder& bld);
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual const CompositionStringBase* GetCompositionString();
};

struct TextFilter { char pad[80]; };

void LoadTextFieldParamFromTextFilter(TextFieldParam& params, const TextFilter& filter);

class LineBuffer
{
public:
    void CreateVisibleTextLayout(TextLayout::Builder& bld, const Highlighter* phighlighter, const TextFieldParam& textFieldParam);
private:
    char pad[96];
};

class DocView
{
public:
    void CreateVisibleTextLayout(TextLayout::Builder& bld);
    void Format();

    struct HighlightDescLoc
    {
        Highlighter HighlightManager;
    };

private:
    bool IsBidirectionalTextRTFlagSet() const { return (RTFlags & 0x40) != 0; }
    bool HasEditorKit() const { return pEditorKit != 0; }
    EditorKitBase* GetEditorKit() const { return pEditorKit; }
    bool IsAAForReadability() const { return (Flags & 0x40) != 0; }
    bool IsAutoFit() const { return (Flags & 0x80) != 0; }
    bool IsBitmapFontFlagSet() const { return (RTFlags & 0x20) != 0; }
    bool GetFauxBold() const { return (FlagsEx & 1) != 0; }
    bool GetFauxItalic() const { return (FlagsEx & 2) != 0; }
    float GetOutline() const { return Outline; }
    bool IsReformatReq() const { return (RTFlags & 3) != 0; }
    const RectF& GetViewRect()
    {
        if (IsReformatReq())
        {
            Format();
            RTFlags &= ~3;
        }
        return ViewRect;
    }

    char             pad0[40];
    HighlightDescLoc* pHighlight;
    char             pad1[32];
    LineBuffer       mLineBuffer;
    RectF            ViewRect;
    char             pad2[24];
    EditorKitBase*   pEditorKit;
    TextFilter       Filter;
    char             pad3[8];
    unsigned long    BorderColor;
    unsigned long    BackgroundColor;
    char             pad4[4];
    float            Outline;
    unsigned char    Flags;
    unsigned char    AlignProps;
    unsigned char    FlagsEx;
    unsigned char    RTFlags;
};

void DocView::CreateVisibleTextLayout(TextLayout::Builder& bld)
{
    if (!IsBidirectionalTextRTFlagSet() && pHighlight && !pHighlight->HighlightManager.IsValid())
    {
        pHighlight->HighlightManager.UpdateGlyphIndices
            ((HasEditorKit()) ? GetEditorKit()->GetCompositionString() : 0);
        pHighlight->HighlightManager.Validate();
    }

    TextFieldParam param;
    LoadTextFieldParamFromTextFilter(param, Filter);

    if (IsAAForReadability())
    {
        param.TextParam.SetOptRead(true);
        param.ShadowParam.SetOptRead(true);
    }
    if (IsAutoFit())
    {
        param.TextParam.SetAutoFit(true);
        param.ShadowParam.SetAutoFit(true);
    }
    param.TextParam.SetBitmapFont(IsBitmapFontFlagSet());
    param.TextParam.SetFauxBold(GetFauxBold());
    param.TextParam.SetFauxItalic(GetFauxItalic());
    param.TextParam.SetOutline((unsigned)GetOutline());

    mLineBuffer.CreateVisibleTextLayout(bld,
        (pHighlight && !IsBidirectionalTextRTFlagSet()) ? &pHighlight->HighlightManager : 0,
        param);

    if (Color(BorderColor).GetAlpha() > 0 || Color(BackgroundColor).GetAlpha() > 0)
    {
        bld.SetBackground(BackgroundColor, BorderColor);
    }

    if (pEditorKit)
        pEditorKit->AddDrawCursorInfo(bld);
    bld.SetBounds(GetViewRect());
}

}}}


}   // namespace f4m_142284b40
