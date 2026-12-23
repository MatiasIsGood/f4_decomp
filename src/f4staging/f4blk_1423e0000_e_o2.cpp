// src/f4staging/f4blk_1423e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1423ee080
namespace f4m_1423ee080 {
extern "C" const char DAT_142e0f314[];

struct TextBuffer_FUN_1422f69c0
{
    const char* data;
    void* length;
    void* reserved[2];
    const char* c_str() const { return data ? data : DAT_142e0f314; }
};

struct TextDocument_FUN_1423ee080
{
    void* FUN_142279f20(uint64_t start, uint64_t end);
};

void FUN_14227ce50(TextDocument_FUN_1423ee080* owner, TextBuffer_FUN_1422f69c0* text, uint64_t start, uint64_t end);
void FUN_1422f9c50(void* target, const char* text, void* length, void* extra);
void FUN_1422f9bd0(void* target, const char* text, void* length);
void FUN_14210ecb0(void* extra);
void FUN_1422f69c0(TextBuffer_FUN_1422f69c0* text);

struct ExtraRef_FUN_14210ecb0
{
    void* p;
    ExtraRef_FUN_14210ecb0(void* v) : p(v) {}
};

struct TextSource_FUN_1423ee080
{
    void* pad[2];
    TextDocument_FUN_1423ee080* document;
    uint8_t pad2[0x130];
    uint8_t flags;
};

struct TextRange_FUN_1423ee080
{
    void* pad[2];
    TextSource_FUN_1423ee080* source;
    void* target;
};

// Copies the text between two positions of the source to the target, optionally with extra data.
void FUN_1423ee080(TextRange_FUN_1423ee080* self, uint64_t start, uint64_t end, bool withExtra)
{
    if (self->target == 0)
        return;
    TextSource_FUN_1423ee080* source = self->source;
    if (source->flags & 0x10)
        return;
    if (end < start)
    {
        uint64_t t = start;
        start = end;
        end = t;
    }
    TextBuffer_FUN_1422f69c0 text = { 0, 0, { 0, 0 } };
    FUN_14227ce50(source->document, &text, start, end);
    if (withExtra)
    {
        TextDocument_FUN_1423ee080* document = self->source->document;
        ExtraRef_FUN_14210ecb0 extra(document->FUN_142279f20(start, end));
        FUN_1422f9c50(self->target, text.c_str(), text.length, extra.p);
        if (extra.p)
            FUN_14210ecb0(extra.p);
    }
    else
    {
        FUN_1422f9bd0(self->target, text.c_str(), text.length);
    }
    FUN_1422f69c0(&text);
}
}   // namespace f4m_1423ee080

// @f4 0x1423ee190
namespace f4m_1423ee190 {
struct Object;
class Type_146577eb0;
struct Local8;

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
};

class Type_146577eb0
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
	virtual unsigned __int64 V14(Object*, unsigned int, void*);
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

extern Type_146577eb0* DAT_146577eb0;
unsigned __int64 FUN_1423ec290(unsigned __int64, Object*);
void FUN_14210ec90(unsigned __int64);

unsigned __int64 FUN_1423ee190(Object* apThis)
{
	Local8 kLocal8;
	Type_146577eb0* v0 = (Type_146577eb0*)DAT_146577eb0;
	kLocal8.u0 = 0x4a;
	unsigned __int64 r0 = v0->V14(apThis, 0x100, &kLocal8);
	unsigned __int64 v1;
	if (r0)
	{
	unsigned __int64 r1 = FUN_1423ec290(r0, apThis);
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	unsigned __int64 v2 = apThis->u28;
	if (v2)
	{
	FUN_14210ec90(v2);
	}
	apThis->u28 = v1;
	return v1;
}
}   // namespace f4m_1423ee190

// @f4 0x1423ee200
namespace f4m_1423ee200 {
// src: PC_PDB_2019 0x1423ee200
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp line 1191 (EditorKit::CutToClipboard)
// Layouts: Text_EditorKit.h (EditorKit), Render/Text/Text_DocView.h (DocView, DocumentListener), SF_RefCount.h (Ptr)

namespace Scaleform {

typedef size_t UPInt;

template<class C>
class Ptr
{
protected:
    C* pObject;

public:
    Ptr() : pObject(0) { }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
};

namespace Render { namespace Text {

class EditorKitBase
{
public:
    virtual ~EditorKitBase() { }
    UPInt BaseStub;
};

class DocView;

class DocumentListener
{
public:
    virtual ~DocumentListener() { }
    virtual void Reserved1() { }
    virtual void Reserved2() { }
    virtual void View_OnHScroll(DocView&, unsigned newScroll) { }
    virtual void View_OnVScroll(DocView&, unsigned newScroll) { }
    virtual void View_OnMaxScrollChanged(DocView&) { }
    virtual void View_OnChanged(DocView&) { }
    virtual unsigned Editor_OnKey(EditorKitBase&, unsigned keyCode) { return keyCode; }
    virtual wchar_t Editor_OnCharacter(EditorKitBase&, wchar_t srcChar) { return srcChar; }
    virtual void Editor_OnChanged(EditorKitBase&) { }
    virtual void Editor_OnCursorMoved(EditorKitBase&) { }
    virtual void Editor_OnCursorBlink(EditorKitBase&, bool cursorState) { }
    virtual bool Editor_OnInsertingText(EditorKitBase&, UPInt pos, UPInt len, const wchar_t*) { return true; }
    virtual bool Editor_OnRemovingText(EditorKitBase&, UPInt pos, UPInt len) { return true; }
};

class Document
{
public:
    void FUN_14227f040(UPInt startPos, UPInt len);
};

class DocView
{
public:
    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    void RemoveText(UPInt startPos, UPInt endPos)
    {
        UPInt len = (endPos >= startPos) ? endPos - startPos : 0;
        pDocument->FUN_14227f040(startPos, len);
    }

    UPInt             Stub0[2];
    Document*         pDocument;
    UPInt             Stub1;
    DocumentListener* pDocumentListener;
};

} } // namespace Render::Text

namespace GFx { namespace Text {

class Clipboard
{
public:
    virtual ~Clipboard() { }
};

class EditorKit : public Render::Text::EditorKitBase
{
public:
    virtual void Reserved1() { }
    virtual bool IsReadOnly() const;
    virtual bool HasCompositionString() const { return false; }

    void CutToClipboard(UPInt startPos, UPInt endPos, bool useRichClipboard);
    void FUN_1423ee080(UPInt startPos, UPInt endPos, bool useRichClipboard);

    Ptr<Render::Text::DocView> pDocView;
    Ptr<Clipboard> pClipboard;
};

void EditorKit::CutToClipboard(UPInt startPos, UPInt endPos, bool useRichClipboard)
{
    if (pClipboard.GetPtr())
    {
        if (endPos < startPos)
        {
            UPInt t = endPos;
            endPos = startPos;
            startPos = t;
        }
        FUN_1423ee080(startPos, endPos, useRichClipboard);
        if (!IsReadOnly())
        {
            if (pDocView->GetDocumentListener())
            {
                if (!pDocView->GetDocumentListener()->Editor_OnRemovingText(*this, startPos, endPos - startPos))
                    return;
            }
            pDocView->RemoveText(startPos, endPos);
        }
    }
}

} } // namespace GFx::Text

} // namespace Scaleform
}   // namespace f4m_1423ee200

// @f4 0x1423ee2d0
namespace f4m_1423ee2d0 {
namespace Scaleform {
struct ArrayDefaultPolicy {
};

template <class T>
struct RangeData {
    intptr_t NextIndex() const { return Index + Length - 1; }
    bool Contains(intptr_t index) const { return index >= Index && index <= NextIndex(); }
    int CompareTo(intptr_t index) const {
        if (Contains(index))
            return 0;
        if (index < Index)
            return int(Index - index);
        return int(NextIndex() - index);
    }
    intptr_t Index;    // 00
    intptr_t Length;   // 08
    T Data;            // 10
};

template <class T, int SID, class SizePolicy>
class ArrayLH {
public:
    size_t GetSize() const { return Size; }
    const T& operator[](size_t i) const { return Data[i]; }
    T* Data;       // 00
    size_t Size;   // 08
    size_t Policy; // 10
};

template <class T, class Array>
class RangeDataArray {
public:
    size_t FindNearestRangeIndex(intptr_t index) const;
    Array Ranges;
};
}

typedef Scaleform::ArrayLH<Scaleform::RangeData<void*>, 2, Scaleform::ArrayDefaultPolicy> VoidRangeArray;

// src: PC_PDB_2019 0x1423ee2d0
template <>
size_t Scaleform::RangeDataArray<void*, VoidRangeArray>::FindNearestRangeIndex(intptr_t index) const {
    if (Ranges.GetSize() == 0)
        return 0;
    size_t lower = 0;
    size_t upper = Ranges.GetSize() - 1;
    size_t lowerBound = 0;
    while (lower < upper && upper != size_t(-1)) {
        size_t middle = (lower + upper) / 2;
        int c = Ranges[middle].CompareTo(index);
        if (c == 0)
            return middle;
        if (c < 0) {
            lowerBound = lower;
            lower = middle + 1;
        } else {
            upper = middle - 1;
        }
    }
    if (lower == upper && Ranges[lower].CompareTo(index) == 0)
        return lower;
    while (lowerBound < upper && Ranges[lowerBound + 1].CompareTo(index) < 0)
        ++lowerBound;
    return lowerBound;
}
}   // namespace f4m_1423ee2d0

// @f4 0x1423ee420
namespace f4m_1423ee420 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // src: Scaleform (ArrayDefaultPolicy)
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    // src: Scaleform (ArrayLH<T, SID, SizePolicy>)
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }
        const T& operator[](UPInt index) const { return Data[index]; }

        T* Data;                // 00
        UPInt Size;             // 08
        SizePolicy Policy;      // 10
    };

    // src: Scaleform (Range)
    class Range
    {
    public:
        SPInt FirstIndex() const { return Index; }
        SPInt LastIndex() const { return Index + Length - 1; }
        bool Contains(SPInt index) const { return index >= FirstIndex() && index <= LastIndex(); }

        int CompareTo(SPInt index) const
        {
            if (Contains(index))
                return 0;
            if (index < Index)
                return int(Index - index);
            return int(LastIndex() - index);
        }

        SPInt Index;    // 00
        UPInt Length;   // 08
    };

    // src: Scaleform (RangeData<T>)
    template <class T>
    class RangeData : public Range
    {
    public:
        T Data;         // 10
    };

    // src: PC_PDB_2019 (RangeDataArray<T, Array>)
    template <class T, class Array = ArrayLH<RangeData<T> > >
    class RangeDataArray
    {
    public:
        UPInt FindRangeIndex(SPInt index) const;

        Array Ranges;   // 00
    };

    // src: PC_PDB_2019 0x1423ee420
    template <class T, class Array>
    UPInt RangeDataArray<T, Array>::FindRangeIndex(SPInt index) const
    {
        UPInt lower = 0;
        UPInt upper = Ranges.GetSize() - 1;
        UPInt mid = 0;
        while (lower < upper && upper != ~UPInt(0))
        {
            mid = (lower + upper) >> 1;
            int cmpRes = Ranges[mid].CompareTo(index);
            if (cmpRes == 0)
                return mid;
            if (cmpRes < 0)
                lower = mid + 1;
            else
                upper = mid - 1;
        }
        if (lower == upper && Ranges[lower].CompareTo(index) == 0)
            return lower;
        return ~UPInt(0);
    }

    template class RangeDataArray<void*, ArrayLH<RangeData<void*>, 2, ArrayDefaultPolicy> >;
}
}   // namespace f4m_1423ee420

// @f4 0x1423ee510
namespace f4m_1423ee510 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1423ee510(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1423ee510

// @f4 0x1423ee520
namespace f4m_1423ee520 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1423ee520(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1423ee520

// @f4 0x1423ee530
namespace f4m_1423ee530 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_1423ee530(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1423ee530

// @f4 0x1423ee540
namespace f4m_1423ee540 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1423ee540(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1423ee540

// @f4 0x1423ee550
namespace f4m_1423ee550 {
struct UnkObject {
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
    void* unk70;
};

void* FUN_1423ee550(UnkObject* self) {
    return self->unk70;
}
}   // namespace f4m_1423ee550

// @f4 0x1423ee560
namespace f4m_1423ee560 {
namespace Scaleform { namespace Render {
template <class T> struct Rect
{
    T x1, y1, x2, y2;
    Rect(T ax1, T ay1, T ax2, T ay2) : x1(ax1), y1(ay1), x2(ax2), y2(ay2) {}
};
namespace Text {
template <class T> struct CachedValue
{
    T Value;
    unsigned short FormatCounter;
    CachedValue(const CachedValue& v) : Value(v.Value.x1, v.Value.y1, v.Value.x2, v.Value.y2), FormatCounter(v.FormatCounter) {}
};
}}

namespace GFx { namespace Text {
class EditorKit
{
public:
    Render::Text::CachedValue<Render::Rect<float> > GetCursorRect() const;

    char pad00[0x50];
    Render::Text::CachedValue<Render::Rect<float> > CursorRect;   // 0x50
};

// src: PC_PDB_2019 0x1423ee560
Render::Text::CachedValue<Render::Rect<float> > EditorKit::GetCursorRect() const
{
    return CursorRect;
}
}}}
}   // namespace f4m_1423ee560

// @f4 0x1423ee590
namespace f4m_1423ee590 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_1423ee590(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1423ee590

// @f4 0x1423ee5a0
namespace f4m_1423ee5a0 {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp, CompositionString::GetDefaultStyles
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Highlight.h (HighlightInfo), Src/GFx/Text/Text_EditorKit.h (IMEStyle)
// src: PC_PDB_2019 0x1423ee5a0

namespace Scaleform {

typedef uint8_t UByte;
typedef uint32_t UInt32;
typedef uint64_t UPInt;

namespace Render {

class Color
{
public:
    struct Rgb32 { UByte B; UByte G; UByte R; UByte A; };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color()                                          { }
    inline Color(UByte red, UByte green, UByte blue, UByte a8 = 0) { Channels.G = green; Channels.R = red; Channels.B = blue; Channels.A = a8; }
    inline Color(UInt32 raw32)                              { Raw = raw32; }
    inline Color(const Color& c)                            { Raw = c.Raw; }
    inline Color& operator=(const Color& c)                 { Raw = c.Raw; return *this; }
};

namespace Text {

struct HighlightInfo
{
    enum UnderlineStyle
    {
        Underline_None   = 0,
        Underline_Single = 1,
        Underline_Thick  = 2,
        Underline_Dotted = 3,
        Underline_DottedThick    = 4,
        Underline_DitheredSingle = 5,
        Underline_DitheredThick  = 6
    };
    enum
    {
        Flag_UnderlineStyle     = 0x7,
        Flag_Background         = 0x8,
        Flag_TextColor          = 0x10,
        Flag_UnderlineColor     = 0x20
    };
    Color       BackgroundColor;
    Color       TextColor;
    Color       UnderlineColor;
    UByte       Flags;

    HighlightInfo()                  { Reset(); }
    HighlightInfo(UnderlineStyle st) { Reset(); SetUnderlineStyle(st); }
    HighlightInfo(const HighlightInfo& o) { BackgroundColor = o.BackgroundColor; TextColor = o.TextColor; UnderlineColor = o.UnderlineColor; Flags = o.Flags; }
    HighlightInfo& operator=(const HighlightInfo& o) { BackgroundColor = o.BackgroundColor; TextColor = o.TextColor; UnderlineColor = o.UnderlineColor; Flags = o.Flags; return *this; }

    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }

    void ClearUnderlineStyle() { Flags &= ~Flag_UnderlineStyle; }
    void SetUnderlineStyle(UnderlineStyle us) { ClearUnderlineStyle(); Flags |= (us & Flag_UnderlineStyle); }

    void SetBackgroundColor(const Color& backgr) { Flags |= Flag_Background; BackgroundColor = backgr; }
    void SetTextColor(const Color& color) { Flags |= Flag_TextColor; TextColor = color; }
    void SetUnderlineColor(const Color& color) { Flags |= Flag_UnderlineColor; UnderlineColor = color; }
};

} // Text
} // Render

namespace GFx {
namespace Text {

using Render::Color;
using Render::Text::HighlightInfo;

struct IMEStyle
{
    enum Category
    {
        SC_CompositionSegment   = 0,
        SC_ClauseSegment        = 1,
        SC_ConvertedSegment     = 2,
        SC_PhraseLengthAdj      = 3,
        SC_LowConfSegment       = 4,

        SC_MaxNum
    };
    HighlightInfo   HighlightStyles[SC_MaxNum];
    UByte           PresenceMask;

    IMEStyle() : PresenceMask(0) {}

    void SetElement(UPInt n, const HighlightInfo& hinfo)
    {
        PresenceMask |= (1 << n);
        HighlightStyles[n] = hinfo;
    }
};

class CompositionString
{
public:
    static IMEStyle GetDefaultStyles();
};

IMEStyle CompositionString::GetDefaultStyles()
{
    IMEStyle styles;
    styles.SetElement(IMEStyle::SC_CompositionSegment,
        HighlightInfo(HighlightInfo::Underline_Dotted));
    styles.SetElement(IMEStyle::SC_ClauseSegment,
        HighlightInfo(HighlightInfo::Underline_Thick));
    styles.SetElement(IMEStyle::SC_ConvertedSegment,
        HighlightInfo(HighlightInfo::Underline_Single));
    HighlightInfo plainfo;
    plainfo.SetBackgroundColor(Color(0xFF000000u));
    plainfo.SetTextColor(Color(0xFFFFFFFFu));
    styles.SetElement(IMEStyle::SC_PhraseLengthAdj, plainfo);
    HighlightInfo lcsinfo(HighlightInfo::Underline_Single);
    lcsinfo.SetUnderlineColor(Color(0, 255, 0));
    styles.SetElement(IMEStyle::SC_LowConfSegment, lcsinfo);
    return styles;
}

} // Text
} // GFx
} // Scaleform
}   // namespace f4m_1423ee5a0

// @f4 0x1423ee640
namespace f4m_1423ee640 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1423ee640(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1423ee640

// @f4 0x1423ee650
namespace f4m_1423ee650 {
// Pointer to the index-th 16-byte element of an array.
void* FUN_1423ee650(void* base, unsigned __int64 index)
{
    return (char*)base + index * 16;
}
}   // namespace f4m_1423ee650

// @f4 0x1423ee660
namespace f4m_1423ee660 {
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt140(const uint16_t* fields) {
    return fields[160];
}
}   // namespace f4m_1423ee660

// @f4 0x1423ee860
namespace f4m_1423ee860 {
// src: PC_PDB_2019 0x1423ee860 (declaration types; members are read and written at byte offsets)

uint64_t FUN_1423ee420(uint8_t*, int64_t);

uint8_t* FUN_1423ee860(uint8_t* self, uint8_t* a1, int64_t a2)
{
    uint64_t v0;
    uint64_t r0;
    r0 = FUN_1423ee420(self, a2);
    if ((r0 != 0xffffffffffffffffull)) {
        *(uint64_t*)(a1) = (uint64_t)self;
        *(uint64_t*)(a1 + 0x8) = (uint64_t)0;
        if (((int64_t)r0 < (int64_t)0)) {
            *(uint64_t*)(a1 + 0x8) = (uint64_t)0;
            return a1;
        } else {
            if ((r0 >= *(uint64_t*)(self + 0x8))) {
                v0 = (*(uint64_t*)(self + 0x8) + 0xffffffffffffffffull);
            } else {
                v0 = r0;
            }
            *(uint64_t*)(a1 + 0x8) = v0;
            return a1;
        }
    } else {
        *(uint64_t*)(a1) = (uint64_t)0;
        *(uint64_t*)(a1 + 0x8) = 0xffffffffffffffffull;
        return a1;
    }
}
}   // namespace f4m_1423ee860

// @f4 0x1423ee8e0
namespace f4m_1423ee8e0 {
struct RangeDataArrayP;
uint64_t FUN_1423ee2d0(const RangeDataArrayP* self, int64_t index);

struct RangeDataArrayP
{
    struct Iterator
    {
        RangeDataArrayP* pArray;
        int64_t Index;
    };

    void* Data;
    uint64_t Size;

    Iterator FUN_1423ee8e0(int64_t index);
};

RangeDataArrayP::Iterator RangeDataArrayP::FUN_1423ee8e0(int64_t index)
{
    int64_t i = (int64_t)FUN_1423ee2d0(this, index);
    Iterator it;
    it.pArray = this;
    it.Index = 0;
    uint64_t idx;
    if (i < 0)
        idx = 0;
    else if ((uint64_t)i >= Size)
        idx = Size - 1;
    else
        idx = i;
    it.Index = idx;
    return it;
}
}   // namespace f4m_1423ee8e0

// @f4 0x1423ee940
namespace f4m_1423ee940 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

unsigned __int64 FUN_14227c8a0(void*);

void FUN_1423ee940(Object* apArg1)
{
    FUN_14227c8a0(&apArg1->m28);
}
}   // namespace f4m_1423ee940

// @f4 0x1423ee950
namespace f4m_1423ee950 {
struct UnkObject {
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
    uint8_t unk50;
};

void* FUN_1423ee950(UnkObject* self) {
    return &self->unk50;
}
}   // namespace f4m_1423ee950

// @f4 0x1423ee960
namespace f4m_1423ee960 {
struct UnkObject {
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
    void* unk60;
};

void* FUN_1423ee960(UnkObject* self) {
    return self->unk60;
}
}   // namespace f4m_1423ee960

// @f4 0x1423ee970
namespace f4m_1423ee970 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x18.  src: reasoned name
struct Part {
    char unknown000[0x18];
    Member member;
};

// An object with an optional part at +0x30.  src: reasoned name
struct Owner {
    char unknown000[0x30];
    Part* part;

    Member* FUN_1423ee970() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_1423ee970() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_1423ee970

// @f4 0x1423ee980
namespace f4m_1423ee980 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1423ee980(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1423ee980

// @f4 0x1423ee990
namespace f4m_1423ee990 {
struct IndexedArray_1423ee990
{
    void** items;
    int32_t count;
};

struct Lookup_1423ee990
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Holder_1423ee990
{
    uint8_t unk00[0x10];
    Lookup_1423ee990* lookup;
};

struct Source_1423ee990
{
    virtual void unk00() = 0;
    virtual uint64_t unk08() = 0;

    uint8_t unk10[0x10];
    Holder_1423ee990* holder;
};

struct Result_1423ee990
{
    IndexedArray_1423ee990* array;
    int64_t index;
};

void FUN_14227ca50(void* lookup, Result_1423ee990* result, uint64_t key, int flags);

void* FUN_1423ee990(Source_1423ee990* source)
{
    uint64_t key = source->unk08();
    Result_1423ee990 result;
    FUN_14227ca50(source->holder->lookup->unk10, &result, key, 0);

    IndexedArray_1423ee990* array = result.array;
    if (array == 0 || result.index < 0 || result.index >= array->count)
    {
        return 0;
    }
    return array->items[result.index];
}
}   // namespace f4m_1423ee990

// @f4 0x1423ee9f0
namespace f4m_1423ee9f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_1423ee9f0(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1423ee9f0

// @f4 0x1423eea00
namespace f4m_1423eea00 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void FUN_14227d730(void*);

void FUN_1423eea00(Object* apArg1)
{
    FUN_14227d730(&apArg1->m28);
}
}   // namespace f4m_1423eea00

// @f4 0x1423eea10
namespace f4m_1423eea10 {
// src: PC_PDB_2019 0x1423eea10
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp line 1399 (EditorKit::GlyphPos2TextPos)
// Layouts: Text_EditorKit.h (EditorKit, CompositionString), SF_RefCount.h (Ptr)

namespace Scaleform {

typedef size_t UPInt;

template<class C>
class Ptr
{
protected:
    C* pObject;

public:
    Ptr() : pObject(0) { }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
};

namespace Render { namespace Text {

class Paragraph
{
public:
    UPInt StartIndex;
    UPInt Length;

    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetLength() const { return Length; }
};

class EditorKitBase
{
public:
    virtual ~EditorKitBase() { }
    UPInt BaseStub;
};

} } // namespace Render::Text

namespace GFx { namespace Text {

class CompositionString
{
public:
    virtual void Reserved0() { }
    virtual UPInt GetPosition() const { return String.GetStartIndex(); }
    virtual UPInt GetLength() const { return String.GetLength(); }

    Render::Text::Paragraph String;
};

class EditorKit : public Render::Text::EditorKitBase
{
public:
    virtual void Reserved1() { }
    virtual void Reserved2() { }
    virtual bool HasCompositionString() const { return (pComposStr.GetPtr() && pComposStr->GetLength() > 0); }

    virtual UPInt GlyphPos2TextPos(UPInt glyphPos);

    Ptr<void> pDocView;
    Ptr<void> pClipboard;
    Ptr<void> pKeyMap;
    Ptr<CompositionString> pComposStr;
};

UPInt EditorKit::GlyphPos2TextPos(UPInt glyphPos)
{
    if (HasCompositionString())
    {
        if (glyphPos <= pComposStr->GetPosition())
            return glyphPos;
        if (glyphPos >= pComposStr->GetPosition() + pComposStr->GetLength())
        {
            return glyphPos - pComposStr->GetLength();
        }
        else
            return pComposStr->GetPosition();
    }
    return glyphPos;
}

} } // namespace GFx::Text

} // namespace Scaleform
}   // namespace f4m_1423eea10

// @f4 0x1423eeaa0
namespace f4m_1423eeaa0 {
struct Object;
class Type1_28;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

class Type1_28
{

public:
	virtual void V0();
	virtual void V1();
	virtual unsigned __int64 V2();
};



unsigned char FUN_1423eeaa0(Object* apThis)
{
	Type1_28* v0 = apThis->p28;
	if (v0)
	{
	unsigned __int64 r0 = v0->V2();
	unsigned __int64 v1 = r0;
	if (v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1423eeaa0

// @f4 0x1423eeaf0
namespace f4m_1423eeaf0 {
// src: PC_PDB_2019 0x1423eeaf0

namespace Scaleform {

template <typename T>
struct Ptr {
    T* pObject;
};

namespace Render {
namespace Text {

class TextFormat;
class Allocator;

struct HighlightInfo {
    uint32_t TextColor;
    uint32_t BackgroundColor;
    uint32_t UnderlineColor;
    uint8_t Flags;

    HighlightInfo& operator=(const HighlightInfo& o) {
        TextColor = o.TextColor;
        BackgroundColor = o.BackgroundColor;
        UnderlineColor = o.UnderlineColor;
        Flags = o.Flags;
        return *this;
    }
};

struct HighlightDesc {
    uint64_t StartPos;
    uint64_t Length;
    uint64_t Offset;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t Id;
    HighlightInfo Info;
};

class Highlighter {
public:
    HighlightDesc* GetHighlighterPtr(unsigned int id);
};

class DocView {
public:
    Highlighter* CreateHighlighterManager();
    void UpdateHighlight(const HighlightDesc& desc);
};

class Paragraph {
    uint8_t pad[72];
};

class CompositionStringBase {
public:
    virtual ~CompositionStringBase() {}
    virtual uint64_t GetPosition() const = 0;
    uint64_t unk08;
};

} // namespace Text
} // namespace Render

namespace GFx {
namespace Text {

class EditorKit {
public:
    uint8_t pad00[0x10];
    Render::Text::DocView* pDocView;
    uint8_t pad18[0x89];
    uint8_t Flags;

    bool ScrollToPosition(uint64_t pos, bool b1, bool b2);
};

struct IMEStyle {
    enum Category {
        SC_CompositionSegment = 0
    };
    Render::Text::HighlightInfo Styles[5];
    uint32_t Flags;
};

class CompositionString : public Render::Text::CompositionStringBase {
public:
    Ptr<Render::Text::TextFormat> pDefaultFormat;
    EditorKit* pEditorKit;
    Ptr<Render::Text::Allocator> pAllocator;
    Render::Text::Paragraph String;
    uint64_t CursorPos;
    bool HasHighlightingFlag;
    IMEStyle Styles;
    unsigned int HighlightIds[10];
    unsigned char HighlightIdsUsed;

    void HighlightText(unsigned __int64 pos, unsigned __int64 len, IMEStyle::Category styleCategory);
};

void CompositionString::HighlightText(unsigned __int64 pos, unsigned __int64 len, IMEStyle::Category styleCategory) {
    HasHighlightingFlag = true;
    if (HighlightIdsUsed >= 10) {
        return;
    }
    Render::Text::DocView* docView = pEditorKit->pDocView;
    Render::Text::Highlighter* highlighter = docView->CreateHighlighterManager();
    unsigned int id = HighlightIds[HighlightIdsUsed++];
    Render::Text::HighlightDesc* desc = highlighter->GetHighlighterPtr(id);
    desc->StartPos = GetPosition();
    desc->Offset = pos;
    desc->Length = len;
    desc->Info = Styles.Styles[styleCategory];
    pEditorKit->pDocView->UpdateHighlight(*desc);
    if (len) {
        pEditorKit->ScrollToPosition(pos + GetPosition() + len, false, (pEditorKit->Flags & 1) != 0);
        pEditorKit->ScrollToPosition(pos + GetPosition(), false, (pEditorKit->Flags & 1) != 0);
    }
}

} // namespace Text
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423eeaf0

// @f4 0x1423eec50
namespace f4m_1423eec50 {
extern "C" void* FUN_142936d6e(void* dst, const void* src, size_t n);

namespace sf_ia_1423eec50 {

struct SpanHeader {
    uint64_t a;
    uint64_t b;
    SpanHeader(const SpanHeader& o) {
        uint64_t t0 = o.a;
        uint64_t t1 = o.b;
        a = t0;
        b = t1;
    }
};

struct RangeItem {
    SpanHeader p;
    uint64_t c;
    RangeItem(const RangeItem& o) : p(o.p), c(o.c) {}
};

struct ArrayData {
    RangeItem* Data;
    size_t Size;
    size_t Policy;
};

struct ArrayBase {
    ArrayData Data;
    __forceinline void InsertAt(size_t index, const RangeItem& val);
};

} // namespace sf_ia_1423eec50

extern "C" void FUN_1423f0810(sf_ia_1423eec50::ArrayData* self, size_t newSize);

namespace sf_ia_1423eec50 {

__forceinline void ArrayBase::InsertAt(size_t index, const RangeItem& val) {
    FUN_1423f0810(&Data, Data.Size + 1);
    if (index < Data.Size - 1) {
        FUN_142936d6e(Data.Data + index + 1, Data.Data + index, (Data.Size - index - 1) * sizeof(RangeItem));
    }
    RangeItem* dst = Data.Data + index;
    if (dst) {
        ::new (dst) RangeItem(val);
    }
}

} // namespace sf_ia_1423eec50

extern "C" void FUN_1423eec50(sf_ia_1423eec50::ArrayBase* self, size_t index, const sf_ia_1423eec50::RangeItem& val) {
    self->InsertAt(index, val);
}
}   // namespace f4m_1423eec50

// @f4 0x1423eed00
namespace f4m_1423eed00 {
extern "C" void FUN_14228da60(void* self, uint32_t value);
extern "C" void FUN_14228d990(void* self, uint32_t value);

struct Cls_1423eed00 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint8_t unk18[0x78];
    uint32_t u90;
    uint32_t u94;
    uint32_t u98;
    uint32_t u9c;
    uint16_t flagsA0;
};

extern "C" void FUN_1423eed00(Cls_1423eed00* self)
{
    if (self->flagsA0 & 0x400) {
        FUN_14228da60(self->ptr10, self->u94);
        FUN_14228d990(self->ptr10, self->u90);
    } else {
        FUN_14228da60(self->ptr10, self->u9c);
        FUN_14228d990(self->ptr10, self->u98);
    }
}
}   // namespace f4m_1423eed00

// @f4 0x1423eeda0
namespace f4m_1423eeda0 {
struct FUN_1423eeda0_Container
{
    uint64_t unk00;
    uint64_t size; // 0x08
};

// Reasoned: whether an iterator (container at 0x00, index at 0x08) is out of range.
struct FUN_1423eeda0_Iterator
{
    bool FUN_1423eeda0() const;

    FUN_1423eeda0_Container* container; // 0x00
    int64_t                  index;     // 0x08
};

bool FUN_1423eeda0_Iterator::FUN_1423eeda0() const
{
    if (index < 0 || (uint64_t)index >= container->size)
        return true;
    return false;
}
}   // namespace f4m_1423eeda0

// @f4 0x1423eedc0
namespace f4m_1423eedc0 {
// An object with packed flags at +0xa0.  src: reasoned name
struct Flags {
    char unknown000[0xa0];
    uint16_t bits;

    uint32_t FUN_1423eedc0() const;
};

// The 1-bit field at bit 10.
uint32_t Flags::FUN_1423eedc0() const
{
    return (bits >> 10) & 1;
}
}   // namespace f4m_1423eedc0

// @f4 0x1423eedd0
namespace f4m_1423eedd0 {
// An object with packed flags at +0xa0.  src: reasoned name
struct Flags {
    char unknown000[0xa0];
    uint16_t bits;

    uint32_t FUN_1423eedd0() const;
};

// The 1-bit field at bit 9.
uint32_t Flags::FUN_1423eedd0() const
{
    return (bits >> 9) & 1;
}
}   // namespace f4m_1423eedd0

// @f4 0x1423eede0
namespace f4m_1423eede0 {
extern float DAT_142c49190[4];

uint32_t FUN_1423eadc0(void* object);
void FUN_1423eb0f0(void* object, uint32_t value, float delta);

void FUN_1423eede0(void* object, uint32_t value)
{
    uint32_t current = FUN_1423eadc0(object);
    float delta = -(float)(int64_t)(uint64_t)current;
    FUN_1423eb0f0(object, value, delta);
}
}   // namespace f4m_1423eede0

// @f4 0x1423eee30
namespace f4m_1423eee30 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAtA0By1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[80]) & 0x1;
}
}   // namespace f4m_1423eee30

// @f4 0x1423eee40
namespace f4m_1423eee40 {
// An object with packed flags at +0xa0.  src: reasoned name
struct Flags {
    char unknown000[0xa0];
    uint16_t bits;

    uint32_t FUN_1423eee40() const;
};

// The 1-bit field at bit 6.
uint32_t Flags::FUN_1423eee40() const
{
    return (bits >> 6) & 1;
}
}   // namespace f4m_1423eee40

// @f4 0x1423eee50
namespace f4m_1423eee50 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool WordAt10Equals(const uint16_t* fields, uint16_t expected) {
    return fields[8] == expected;
}
}   // namespace f4m_1423eee50

// @f4 0x1423eee60
namespace f4m_1423eee60 {
// An object with packed flags at +0xa0.  src: reasoned name
struct Flags {
    char unknown000[0xa0];
    uint16_t bits;

    uint32_t FUN_1423eee60() const;
};

// The 1-bit field at bit 8.
uint32_t Flags::FUN_1423eee60() const
{
    return (bits >> 8) & 1;
}
}   // namespace f4m_1423eee60

// @f4 0x1423eee70
namespace f4m_1423eee70 {
// Object whose running count at 0x44 this bumps.
struct CounterObject {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    uint64_t unk10;  // 0x10
    uint64_t unk18;  // 0x18
    uint64_t unk20;  // 0x20
    uint64_t unk28;  // 0x28
    uint64_t unk30;  // 0x30
    uint64_t unk38;  // 0x38
    uint32_t unk40;  // 0x40
    uint16_t count;  // 0x44
};

void FUN_1423eee70(CounterObject* object)
{
    object->count++;
}
}   // namespace f4m_1423eee70

// @f4 0x1423eee80
#pragma push_macro("SF_MAX_UPINT")
namespace f4m_1423eee80 {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp, EditorKit::OnChar
// src: PC_PDB_2019 0x1423eee80

namespace Scaleform {

typedef size_t   UPInt;
typedef ptrdiff_t SPInt;
typedef unsigned int UInt32;

#define SF_MAX_UPINT ((UPInt)-1)

struct ArrayDefaultPolicy {};

template<class T, int SID, class Policy>
class ArrayLH
{
public:
    UPInt GetSize() const { return Size; }
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};

namespace Alg {
template <typename T> inline const T PMin(const T a, const T b) { return (a < b) ? a : b; }
template <typename T> inline const T PMax(const T a, const T b) { return (b < a) ? a : b; }

}
using Alg::PMin;
using Alg::PMax;

int SFtowupper(wchar_t charCode);
int SFtowlower(wchar_t charCode);

template<class T>
class RangeData
{
public:
    SPInt Index;
    UPInt Length;
    T     Data;
};

template <class T, class Array>
class RangeDataArray
{
    UPInt FindRangeIndex(SPInt index) const;
public:
    typedef RangeData<T> TypedRangeData;
    typedef Array        RangeArrayType;

    RangeArrayType Ranges;

    UPInt Count() const { return Ranges.GetSize(); }

    class Iterator
    {
        friend class RangeDataArray<T, Array>;
        RangeDataArray<T, Array>*   pArray;
        SPInt                       Index;

        explicit Iterator(RangeDataArray<T, Array>& arr) : pArray(&arr), Index(0) {}
    public:
        Iterator(const Iterator& it) : pArray(it.pArray), Index(it.Index) {}
        Iterator() : pArray(0), Index(-1) {}

        Iterator operator+(SPInt delta) const
        {
            Iterator it(*this);
            if (Index + delta < 0)
                it.Index = 0;
            else if (UPInt(Index + delta) >= pArray->Count())
                it.Index = pArray->Count() - 1;
            else
                it.Index += delta;
            return it;
        }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
    Iterator Begin() { return Iterator(*this); }
    Iterator GetIteratorAt(SPInt index)
    {
        UPInt rangeIndex = FindRangeIndex(index);
        if (rangeIndex != SF_MAX_UPINT)
            return Begin() + rangeIndex;
        return Iterator();
    }
};

namespace Render { namespace Text {

class EditorKitBase
{
public:
    virtual ~EditorKitBase() {}
    virtual void AddDrawCursorInfo(void* bld) = 0;
    virtual bool IsReadOnly() const = 0;
    virtual bool HasCompositionString() const = 0;
    virtual UPInt TextPos2GlyphOffset(UPInt textPos) = 0;
    virtual UPInt TextPos2GlyphPos(UPInt textPos) = 0;
    virtual UPInt GlyphPos2TextPos(UPInt glyphPos) = 0;
    virtual void* GetCompositionString() = 0;
    int RefCount;
};

class StyledText
{
public:
    char pad[0x40];
    unsigned char RTFlags;
    bool IsNewLine0D() const { return (RTFlags & 2) != 0; }
    unsigned char NewLineChar() const { return IsNewLine0D() ? '\r' : '\n'; }
};

class DocView
{
public:
    enum CommandType
    {
        Cmd_InsertChar,
        Cmd_InsertPlainText,
        Cmd_InsertStyledText,
        Cmd_DeleteChar,
        Cmd_DeleteText,
        Cmd_ReplaceTextByChar,
        Cmd_ReplaceTextByPlainText,
        Cmd_ReplaceTextByStyledText,
        Cmd_BackspaceChar
    };
    struct InsertCharCommand
    {
        UPInt   PosAt;
        wchar_t CharCode;
        InsertCharCommand(UPInt pos, wchar_t c):PosAt(pos), CharCode(c) {}
    };
    struct ReplaceTextByCharCommand
    {
        UPInt   BeginPos;
        UPInt   EndPos;
        wchar_t CharCode;
        ReplaceTextByCharCommand(UPInt startPos, UPInt endPos, wchar_t c):
            BeginPos(startPos), EndPos(endPos), CharCode(c) {}
    };
    class DocumentListener
    {
    public:
        virtual ~DocumentListener() {}
        virtual void s1() {}
        virtual void s2() {}
        virtual void s3() {}
        virtual void s4() {}
        virtual void s5() {}
        virtual void s6() {}
        virtual void s7() {}
        virtual void s8() {}
        virtual void Editor_OnChanged(EditorKitBase& ) {}
    };

    UPInt EditCommand(CommandType cmdId, const void* command);

    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    bool IsMultiline() const { return (Flags & 4) != 0; }
    unsigned char NewLineChar() const { return pDocument->NewLineChar(); }
    UPInt GetBeginSelection() const { return PMin(BeginSelection, EndSelection); }
    UPInt GetEndSelection()   const { return PMax(BeginSelection, EndSelection); }

    char              pad0[0x10];
    StyledText*       pDocument;
    char              pad1[0x8];
    DocumentListener* pDocumentListener;
    char              pad2[0x10];
    UPInt             BeginSelection;
    UPInt             EndSelection;
    char              pad3[0x148 - 0x48];
    unsigned char     Flags;
};

}} // Render::Text

namespace GFx { namespace Text {

using Render::Text::DocView;

template<class T>
class Ptr
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

template<class T>
class AutoPtr
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

class EditorKit : public Render::Text::EditorKitBase
{
public:
    enum
    {
        Flags_ReadOnly              = 1,
        Flags_MouseCaptured         = 0x20,
        Flags_ShiftPressed          = 0x40,
        Flags_OverwriteMode         = 0x80
    };

    struct RestrictParams
    {
        typedef RangeDataArray<void*, ArrayLH<RangeData<void*>, 2, ArrayDefaultPolicy> > RestrictRangesArrayType;
        RestrictRangesArrayType RestrictRanges;
    };

    Ptr<DocView>        pDocView;
    void*               pClipboard;
    void*               pKeyMap;
    void*               pComposStr;
    AutoPtr<RestrictParams> pRestrict;
    UPInt               pad56;
    UPInt               CursorPos;
    char                pad72[0xa0 - 72];
    unsigned short      Flags;

    virtual bool IsReadOnly() const { return (Flags & Flags_ReadOnly) != 0; }
    void ClearShiftPressed()   { Flags &= (~Flags_ShiftPressed); }
    bool IsOverwriteMode() const { return (Flags & Flags_OverwriteMode) != 0; }
    bool IsMouseCaptured() const { return (Flags & Flags_MouseCaptured) != 0; }
    DocView* GetDocument() const { return pDocView; }
    void SetCursorPos(UPInt pos, bool selectionAllowed);

    bool CheckRestrict(wchar_t wcharCode) const
    {
        if (pRestrict)
        {
            return !(pRestrict->RestrictRanges.GetIteratorAt(int(wcharCode)).IsFinished());
        }
        return true;
    }

    bool OnChar(UInt32 wcharCode);
};

bool EditorKit::OnChar(UInt32 wcharCode)
{
    if (!wcharCode || IsMouseCaptured())
        return false;

    if (pRestrict)
    {
        if (!CheckRestrict(wchar_t(wcharCode)))
        {
            int up  = SFtowupper((wchar_t)wcharCode);
            int low = SFtowlower((wchar_t)wcharCode);
            if ((int)wcharCode != up)
                wcharCode = (UInt32)up;
            else
                wcharCode = (UInt32)low;
            if (!CheckRestrict(wchar_t(wcharCode)))
                return false;
        }
    }

    DocView* pdocument = GetDocument();
    bool rv = false;
    UPInt newPos = CursorPos;

    UPInt beginSel = pDocView->GetBeginSelection(),
          endSel   = pDocView->GetEndSelection();

    bool needChangeNotify = false;
    if (!IsReadOnly())
    {
        wchar_t wc;
        wc = (wchar_t)wcharCode;
        if (wc == 13 || wc >= 32)
        {
            if (wc >= 32)
            {
                if (beginSel == endSel && IsOverwriteMode())
                {
                    ++endSel;
                }
                if (beginSel == endSel)
                {
                    DocView::InsertCharCommand cmd(CursorPos, wc);
                    newPos += pDocView->EditCommand(DocView::Cmd_InsertChar, &cmd);
                    needChangeNotify = true;
                }
                else
                {
                    DocView::ReplaceTextByCharCommand cmd(beginSel, endSel, wc);
                    UPInt res = pDocView->EditCommand(DocView::Cmd_ReplaceTextByChar, &cmd);
                    newPos = PMin(beginSel, endSel) + res;
                    needChangeNotify = true;
                }
            }
            else
            {
                if (pDocView->IsMultiline())
                {
                    ClearShiftPressed();
                    if (beginSel == endSel)
                    {
                        DocView::InsertCharCommand cmd(CursorPos, pDocView->NewLineChar());
                        pDocView->EditCommand(DocView::Cmd_InsertChar, &cmd);
                        ++newPos;
                        needChangeNotify = true;
                    }
                    else
                    {
                        DocView::ReplaceTextByCharCommand cmd(beginSel, endSel, pDocView->NewLineChar());
                        pDocView->EditCommand(DocView::Cmd_ReplaceTextByChar, &cmd);
                        newPos = PMin(beginSel, endSel) + 1;
                        needChangeNotify = true;
                    }
                }
            }
            if (CursorPos != newPos || beginSel != newPos || endSel != newPos)
            {
                SetCursorPos(newPos, false);
                rv = true;
            }
            if (needChangeNotify)
            {
                if (pdocument->GetDocumentListener())
                {
                    pdocument->GetDocumentListener()->Editor_OnChanged(*this);
                }
            }
        }
    }

    return rv;
}

}}}
}   // namespace f4m_1423eee80
#pragma pop_macro("SF_MAX_UPINT")
