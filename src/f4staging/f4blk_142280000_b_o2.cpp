// src/f4staging/f4blk_142280000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x14228b270
namespace f4m_14228b270 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14228b270
typedef __int64 ptrdiff_t;
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return DAT_146577eb0; }
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    class ConstIterator
    {
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
    };
};
}
namespace Scaleform {
class String
{
};
class StringDH : public String
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform {
template<class C>
class IdentityHash
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
    void* pHeap;
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedDH
    : public HashDH<C, U, HashF, StatId, HashNode<C,U,HashF>,
    HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
template<class C, class U, int SID = Stat_Default_Mem, class HashF = IdentityHash<C> >
class HashIdentityDH
    : public HashUncachedDH<C, U, HashF, SID>
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
protected:
    friend class FontManagerBase;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator* pAllocator;
};
template <typename T>
struct CachedPrimValue
{
    mutable T       Value;
    mutable UInt16  FormatCounter;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    class TextBuffer
    {
        wchar_t* pText;
    public:
        wchar_t* ToWStr() const
        {
            return pText;
        }
    };
public:
    struct CharacterInfo
    {
        Ptr<TextFormat>     pFormat;
        UPInt               Index;
        wchar_t             Character;
    };
    class CharactersIterator
    {
        CharacterInfo                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    };
public:
    UPInt GetLength() const;
    const wchar_t* GetText() const  { return Text.ToWStr(); }
private:
    TextBuffer              Text;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
};
}}}
namespace Scaleform { namespace Render {
struct BlurFilterParams
{
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];
};
}}
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    UInt8    Flags;
};
class LineBuffer
{
public:
    class GlyphEntry
    {
    };
    union FormatDataEntry
    {
        FontHandle*             pFont;
        ImageDesc*              pImage;
        UInt32                  ColorV;
    };
    class GlyphInserter
    {
        GlyphEntry*         pGlyphs;
        FormatDataEntry*    pNextFormatData;
        unsigned            GlyphIndex;
        unsigned            GlyphsCount;
        unsigned            FormatDataIndex;
    };
    class Line
    {
    };
public:
    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;
    class TextLineAllocator
    {
    public:
    } LineAllocator;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class CompositionStringBase : public RefCountBase<CompositionStringBase, StatRender_Text_Mem>
{
};
class EditorKitBase : public RefCountBase<EditorKitBase, StatRender_Text_Mem>
{
};
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
    friend class ParagraphFormatter;
public:
    typedef HashIdentityDH<const TextFormat*, Ptr<FontHandle>, StatRender_Text_Mem> FontCache;
public:
    struct LineFormatDesc
    {
    };
    class DocumentListener : public RefCountBaseNTS<DocumentListener, StatRender_Text_Mem>
    {
    protected:
        enum
        {
            Mask_OnLineFormat       = 0x01,
            Mask_OnScroll           = 0x02,
            Mask_OnMaxScrollChanged = 0x04,
            Mask_OnViewChanged      = 0x08,
            Mask_BidirectionalText  = 0x10,
            Mask_All = (Mask_OnLineFormat | Mask_OnScroll | Mask_OnMaxScrollChanged | Mask_OnViewChanged)
        };
        UInt8           HandlersMask;
    public:
        bool DoesHandleBidirectionalText() const { return (HandlersMask & Mask_BidirectionalText) != 0; }
        virtual bool    View_OnLineFormat(DocView&, LineFormatDesc&) ;
        virtual bool    View_PrepareBidiText(DocView&, const wchar_t* paraText, UPInt textLen,
                                             wchar_t* newParaText, unsigned* indexMap, bool* mirroredBits);
    };
    struct ImageSubstitutor : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
    struct FindFontInfo
    {
        FontCache*          pFontCache;
        const TextFormat*   pCurrentFormat;
        const TextFormat*   pPrevFormat;
        Ptr<FontHandle>     pCurrentFont;
    };
protected:
    void SetBidirectionalTextRTFlag()     { RTFlags |= RTFlags_HasBidirectionalText; }
    void ClearBidirectionalTextRTFlag()   { RTFlags &= (~RTFlags_HasBidirectionalText); }
public:
    bool IsBidirectionalTextEnabled() const
    {
        return (FlagsEx & FlagsEx_BidiEnabled) && pDocumentListener &&
            pDocumentListener->DoesHandleBidirectionalText();
    }
public:
    class DocumentText : public StyledText
    {
    };
protected:
    Ptr<DocumentText>       pDocument;
    Ptr<FontManagerBase>    pFontManager;
    Ptr<DocumentListener>   pDocumentListener;
    struct HighlightDescLoc : public NewOverrideBase<StatRender_Text_Mem>
    {
    } *pHighlight;
    ImageSubstitutor*       pImageSubstitutor;
    UPInt                   BeginSelection, EndSelection;
    Text::LineBuffer        mLineBuffer;
    RectF                   ViewRect;
    unsigned                TextWidth;
    unsigned                TextHeight;
    unsigned                MaxLength;
    CachedPrimValue<unsigned> MaxVScroll;
    Ptr<EditorKitBase>      pEditorKit;
    TextFilter              Filter;
    Ptr<Log>                pLog;
    UInt32                  BorderColor, BackgroundColor;
    UInt16                  FormatCounter;
    float                   Outline;
    UInt8                   Flags;
    UInt8                   AlignProps;
    enum
    {
        FlagsEx_FauxBold    = 0x1,
        FlagsEx_FauxItalic  = 0x2,
        FlagsEx_BidiEnabled = 0x4,
        FlagsEx_ForceVector = 0x8
    };
    UInt8                           FlagsEx;
    enum
    {
        RTFlags_ReformatReq         = 0x1,
        RTFlags_CompleteReformatReq = 0x2,
        RTFlags_HasFontScaleFactor  = 0x4,
        RTFlags_CompressCRLF        = 0x8,
        RTFlags_FontErrorDetected   = 0x10,
        RTFlags_BitmapFontUsed      = 0x20,
        RTFlags_HasBidirectionalText= 0x40
    };
    UInt8                           RTFlags;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class RightToLeftIterator
{
    typedef Paragraph::CharacterInfo CharacterInfo;
public:
    void Init(const Paragraph& paragraph, const wchar_t* text, unsigned len,
        const unsigned* indexMap, const bool* mirroredBits)
    {
        pParagraph = &paragraph;
        ParaText   = text;
        ParaLen    = len;
        IndexMap   = indexMap;
        MirroredBits=mirroredBits;
        Index      = int(len) - 1;
        VIndex     = 0;
    }
protected:
    const Paragraph*            pParagraph;
    const wchar_t*              ParaText;
    const unsigned*             IndexMap;
    const bool*                 MirroredBits;
    unsigned                    ParaLen;
    int                         Index;
    unsigned                    VIndex;
    CharacterInfo               PlaceHolder;
};
class GFxLineCursor
{
public:
    LineBuffer::GlyphEntry*     pPrevGrec;
    Ptr<FontHandle>             pLastFont;
    unsigned                    LastCharCode;
    unsigned                    LastGlyphIndex;
    float                       LastAdvance;
    int                         LastGlyphWidth;
    int                         FirstGlyphWidth;
    Ptr<CompositionStringBase>  pComposStr;
    UPInt                       ComposStrPosition;
    UPInt                       ComposStrLength;
    UPInt                       ComposStrCurPos;
    DocView*                    pDocView;
    const Paragraph*            pParagraph;
    int                         LineWidthWithoutTrailingSpaces;
    unsigned                    LineLength;
    float                       MaxFontAscent;
    float                       MaxFontDescent;
    float                       MaxFontLeading;
    Paragraph::CharactersIterator CharIter;
    Paragraph::CharacterInfo    CharInfoHolder;
    int                         Indent;
    int                         LeftMargin;
    int                         RightMargin;
    LineBuffer::GlyphInserter   GlyphIns;
    unsigned                    NumOfSpaces;
    unsigned                    NumOfTrailingSpaces;
    float                       FontScaleFactor;
    RightToLeftIterator         RLCharIter;
    bool                        RightToLeft;
    UPInt                       NumChars;
};
class ParagraphFormatter
{
    DocView*                        pDocView;
    const Paragraph*                pParagraph;
    const ParagraphFormat*          pParaFormat;
    LineBuffer::Line*               pTempLine;
    GFxLineCursor                   LineCursor;
    DocView::FontCache              FontCache;
    DocView::FindFontInfo           FindFontInfo;
    GFxLineCursor                   StartPoint, HalfPoint, WordWrapPoint;
    float                           TextRectWidth;
    unsigned                        TabStopsNum, TabStopsIndex;
    unsigned                        DeltaText;
    int                             Pass;
    bool                            HyphenationRequested;
    unsigned                        RequestedWordWrapPos;
    wchar_t                         TextBufForCustomFormat[256];
    wchar_t*                        pTextBufForCustomFormat;
    UPInt                           TextBufLen;
    unsigned                        NewLen;
    unsigned                        NewSize;
    wchar_t*                        NewParaText;
    unsigned*                       IndexMap;
    bool*                           MirroredBits;
public:
    void InitBidiText();
};
void ParagraphFormatter::InitBidiText()
{
    if (pDocView->IsBidirectionalTextEnabled())
    {
        const UPInt len = pParagraph->GetLength();
        if (len > NewSize)
        {
            NewSize = unsigned(len);
            Scaleform::Memory::Free((NewParaText));
            Scaleform::Memory::Free((IndexMap));
            Scaleform::Memory::Free((MirroredBits));
            NewParaText = (wchar_t*)Scaleform::Memory::AllocInHeap((Memory::GetGlobalHeap()),(sizeof(wchar_t)*len));
            IndexMap = (unsigned*)Scaleform::Memory::AllocInHeap((Memory::GetGlobalHeap()),(sizeof(unsigned)*len));
            MirroredBits = (bool*)Scaleform::Memory::AllocInHeap((Memory::GetGlobalHeap()),(sizeof(bool)*len));
        }
        NewLen = unsigned(len);
        memset(NewParaText, 0, sizeof(NewParaText[0])*len);
        memset(IndexMap, 0, sizeof(IndexMap[0])*len);
        memset(MirroredBits, 0, sizeof(MirroredBits[0])*len);
        LineCursor.RightToLeft = pDocView->pDocumentListener->View_PrepareBidiText(*pDocView, pParagraph->GetText(),
            len, NewParaText, IndexMap, MirroredBits);
        if (LineCursor.RightToLeft)
        {
            LineCursor.RLCharIter.Init(*pParagraph, NewParaText, NewLen, IndexMap, MirroredBits);
            pDocView->SetBidirectionalTextRTFlag();
        }
        else
        {
            LineCursor.RightToLeft = false;
        }
    }
    else
        pDocView->ClearBidirectionalTextRTFlag();
}
}}}
}   // namespace f4m_14228b270

// @f4 0x14228b470
namespace f4m_14228b470 {
// src: PC_PDB_2019 0x14228b470 (function name, class names)
// src: PDB 1.10.155 (member and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
    };

    // src: PDB 1.10.155 (member, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            class DocView;

            // src: PDB 1.10.155 (member, AllocText)
            class Allocator
            {
            public:
                wchar_t* AllocText(unsigned __int64 numChar) { return static_cast<wchar_t*>(pHeap->Alloc(numChar * sizeof(wchar_t), 0)); }

                uint8_t unknown000[0x30];
                MemoryHeap* pHeap;
            };

            // src: PDB 1.10.155 (GetAllocator)
            class StyledText
            {
                friend class DocView;

            protected:
                Allocator* GetAllocator() const;
            };

            // src: PDB 1.10.155 (slots)
            class CompositionStringBase
            {
            public:
                virtual ~CompositionStringBase();
                virtual void unknown008();
                virtual void unknown010();
                virtual const wchar_t* GetText() const = 0;
            };

            // src: PDB 1.10.155 (members, GetText, GetStartIndex, GetLength)
            class Paragraph
            {
            public:
                class TextBuffer
                {
                public:
                    wchar_t* ToWStr() const { return pText; }

                    wchar_t* pText;
                    uint8_t unknown008[0x10];
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                unsigned __int64 GetStartIndex() const { return StartIndex; }
                unsigned __int64 GetLength() const;

                TextBuffer Text;
                uint8_t unknown018[0x20];
                unsigned __int64 StartIndex;
            };

            // src: PDB 1.10.155 (members, DocumentText, DocumentListener, GetAllocator)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                };

                class DocumentListener
                {
                public:
                    // 1: the listener formats lines itself
                    bool DoesHandleLineFormat() const { return (HandlersMask & 1) != 0; }

                    uint8_t unknown000[0x10];
                    unsigned char HandlersMask;
                };

                Allocator* GetAllocator() { return pDocument->GetAllocator(); }

                uint8_t unknown000[0x10];
                Ptr<DocumentText> pDocument;
                uint8_t unknown018[0x8];
                Ptr<DocumentListener> pDocumentListener;
            };

            // src: PDB 1.10.155 (members)
            class GFxLineCursor
            {
            public:
                uint8_t unknown000[0x28];
                Ptr<CompositionStringBase> pComposStr;
                unsigned __int64 ComposStrPosition;
                unsigned __int64 ComposStrLength;
                uint8_t unknown040[0x120];
            };

            // src: PDB 1.10.155 (members, InitCustomWordWrapping)
            class ParagraphFormatter
            {
            public:
                void InitCustomWordWrapping();

                DocView* pDocView;
                const Paragraph* pParagraph;
                uint8_t unknown010[0x10];
                GFxLineCursor LineCursor;
                uint8_t unknown180[0x46c];
                bool HasLineFormatHandler;
                wchar_t TextBufForCustomFormat[256];
                wchar_t* pTextBufForCustomFormat;
                unsigned __int64 TextBufLen;
            };

            void ParagraphFormatter::InitCustomWordWrapping()
            {
                HasLineFormatHandler = (pDocView->pDocumentListener && pDocView->pDocumentListener->DoesHandleLineFormat());
                pTextBufForCustomFormat = 0;

                // the line format handler gets the paragraph's text with the composition string put in
                if (HasLineFormatHandler)
                {
                    unsigned __int64 size = pParagraph->GetLength();
                    bool composing = (LineCursor.ComposStrPosition >= pParagraph->GetStartIndex() &&
                                      LineCursor.ComposStrPosition <= pParagraph->GetStartIndex() + pParagraph->GetLength());
                    if (composing)
                    {
                        size = pParagraph->GetLength() + LineCursor.ComposStrLength;
                    }

                    // the formatter's own buffer when the text fits, a heap one otherwise
                    wchar_t* buffer;
                    if (size < sizeof(TextBufForCustomFormat) / sizeof(TextBufForCustomFormat[0]))
                    {
                        buffer = TextBufForCustomFormat;
                    }
                    else
                    {
                        buffer = pDocView->GetAllocator()->AllocText(size + 1);
                    }

                    const wchar_t* text = pParagraph->GetText();
                    if (composing && LineCursor.ComposStrLength > 0)
                    {
                        unsigned __int64 offset = LineCursor.ComposStrPosition - pParagraph->GetStartIndex();
                        memcpy(buffer, text, offset * sizeof(wchar_t));
                        text += offset;
                        memcpy(buffer + offset, LineCursor.pComposStr->GetText(), LineCursor.ComposStrLength * sizeof(wchar_t));
                        memcpy(buffer + offset + LineCursor.ComposStrLength, text, (pParagraph->GetLength() - offset) * sizeof(wchar_t));
                    }
                    else
                    {
                        memcpy(buffer, text, size * sizeof(wchar_t));
                    }
                    buffer[size] = 0;
                    pTextBufForCustomFormat = buffer;
                    TextBufLen = size;
                }
            }
        }
    }
}
}   // namespace f4m_14228b470

// @f4 0x14228b980
namespace f4m_14228b980 {
struct FixedWStr {
    unsigned short Data[24]; // +0x00
    unsigned char Len;       // +0x30
};

struct WStrRef {
    const unsigned short* pStr; // +0x00
    unsigned __int64 Len;       // +0x08
};

static inline int CompareWStr(const unsigned short* s1, unsigned __int64 len1, const unsigned short* s2, unsigned __int64 len2) {
    if (len1) {
        int ilen2 = static_cast<int>(len2);
        int ilen1 = static_cast<int>(len1);
        unsigned int c1, c2;
        do {
            c1 = *s1++;
            c2 = *s2++;
            --len1;
        } while (len1 && c1 && c1 == c2 && --len2);
        if (c1 == c2 && len2 && len1)
            return ilen1 - ilen2;
        return static_cast<int>(c1) - static_cast<int>(c2);
    }
    return -static_cast<int>(len2);
}

int LessWStr_14228b980(const FixedWStr& a, const WStrRef& b) {
    return (-CompareWStr(b.pStr, b.Len, a.Data, a.Len)) < 0;
}
}   // namespace f4m_14228b980

// @f4 0x14228ba10
namespace f4m_14228ba10 {
void* FUN_142936d6e(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

namespace Scaleform {

template<class T, int N> struct AllocatorLH {
    static void ConstructArray(T* p, size_t n) {
        for (size_t i = 0; i < n; ++i) ::new (&p[i]) T();
    }
    static void Construct(T* p, const T& val) { ::new (p) T(val); }
    static void CopyArray(T* out, const T* in, size_t n) { FUN_142936d6e(out, in, n * sizeof(T)); }
};
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src) { if (src.pObject) ++src.pObject->RefCount; pObject = src.pObject; }
    T* pObject;
};

namespace Render { namespace Text {

class ImageDesc
{
public:
    uint64_t pad;
    uint32_t RefCount;
};

namespace DocView {
struct ImageSubstitutor
{
    struct Element
    {
        Element() {}
        wchar_t SubString[20];
        Ptr<ImageDesc> pImageDesc;
        unsigned char SubStringLen;
    };
};
}
}}

template<class T, class A, class P>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);
    T* Data;
    unsigned __int64 Size;
    P Policy;
};

template<class T, class A, class P>
struct ArrayData : public ArrayDataBase<T, A, P> {
    typedef A Allocator;
    void Resize(size_t newSize) {
        size_t oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize) {
            A::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    }
};

template<class D>
struct ArrayBase
{
    typedef Render::Text::DocView::ImageSubstitutor::Element T;
    void FUN_14228ba10(unsigned __int64 index, const T& val);
    size_t GetSize() const { return Data.Size; }
    D Data;
};

// src: PC_PDB_2019 0x14228ba10
template<class D>
void ArrayBase<D>::FUN_14228ba10(unsigned __int64 index, const T& val)
{
    Data.Resize(GetSize() + 1);
    if (index < GetSize() - 1)
        D::Allocator::CopyArray(Data.Data + index + 1, Data.Data + index, GetSize() - 1 - index);
    D::Allocator::Construct(Data.Data + index, val);
}

template struct ArrayBase<ArrayData<Render::Text::DocView::ImageSubstitutor::Element, AllocatorLH<Render::Text::DocView::ImageSubstitutor::Element, 2>, ArrayDefaultPolicy> >;

}
}   // namespace f4m_14228ba10

// @f4 0x14228bb10
namespace f4m_14228bb10 {
struct Counter_14228bb10
{
    void* target;              
    uint32_t unk08;
    uint32_t unk0c;
    int32_t count;             
};

void FUN_1423eaf70(void* target, int32_t index, int32_t a, int32_t b, int32_t c);

void FUN_14228bb10(Counter_14228bb10* counter, int32_t a, int32_t b, int32_t c)
{
    int32_t index = counter->count;
    if (index < 0)
        index = *(int32_t*)((uint8_t*)counter->target + 8);
    else if (index == -1)
        index = *(int32_t*)((uint8_t*)counter->target + 8);

    FUN_1423eaf70(counter->target, index, a, b, c);
    ++counter->count;
}
}   // namespace f4m_14228bb10

// @f4 0x14228bb50
namespace f4m_14228bb50 {
// src: PC_PDB_2019 0x14228bb50

namespace Scaleform {
namespace Render {
namespace Text {

struct StyledText
{
    enum NewLinePolicy
    {
        NewLinePolicy_None = 0,
        NewLinePolicy_Insert = 1
    };

    unsigned __int64 InsertString(wchar_t const* pstr, unsigned __int64 startPos, unsigned __int64 strLen, NewLinePolicy policy);
};

struct DocView
{
    void* vptr;
    unsigned __int64 refCount;
    StyledText* pDocument;

    unsigned __int64 InsertText(wchar_t const* pstr, unsigned __int64 startPos, unsigned __int64 strLen);
};

unsigned __int64 DocView::InsertText(wchar_t const* pstr, unsigned __int64 startPos, unsigned __int64 strLen)
{
    return pDocument->InsertString(pstr, startPos, strLen, StyledText::NewLinePolicy_Insert);
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14228bb50

// @f4 0x14228bbc0
namespace f4m_14228bbc0 {
namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class WordWrapHelper
			{
			public:
				enum { WWT_NoHangulWrap = 4 };
				static bool IsAsianChar(unsigned wwMode, wchar_t c);

			private:
				static bool InRange(wchar_t c, wchar_t lo, wchar_t hi) { return static_cast<wchar_t>(c - lo) <= static_cast<wchar_t>(hi - lo); }
			};

			// src: PC_PDB_2019 0x14228bbc0
			bool WordWrapHelper::IsAsianChar(unsigned wwMode, wchar_t c)
			{
				if (wwMode & WWT_NoHangulWrap) {
					if (InRange(c, 0x1100, 0x11FF) || InRange(c, 0x3130, 0x318F) || InRange(c, 0xAC00, 0xD7A3))
						return false;
				}
				return InRange(c, 0x1100, 0x11FF) || InRange(c, 0x3000, 0xD7AF) || InRange(c, 0xF900, 0xFAFF) || InRange(c, 0xFF00, 0xFFDC);
			}
		}
	}
}
}   // namespace f4m_14228bbc0

// @f4 0x14228bc60
namespace f4m_14228bc60 {
struct Object_14228bc60
{
    uint8_t unk000[0x148];   
    uint8_t flags;           
};

uint32_t FUN_14228bc60(Object_14228bc60* object)
{
    return object->flags >> 7;
}
}   // namespace f4m_14228bc60

// @f4 0x14228bc70
namespace f4m_14228bc70 {
struct Object;

struct Object
{
    uint8_t pad0[0x148];
    unsigned char m148; // +0x148
};


int FUN_14228bc70(Object* apArg1)
{
    return apArg1->m148 & 1;
}
}   // namespace f4m_14228bc70

// @f4 0x14228bc80
namespace f4m_14228bc80 {
struct UnkObject_14228bc80 {
    uint8_t unk00[0x148];
    uint8_t flags;                  
};

uint32_t FUN_14228bc80(const UnkObject_14228bc80* obj)
{
    return (obj->flags >> 1) & 1;
}
}   // namespace f4m_14228bc80

// @f4 0x14228bc90
namespace f4m_14228bc90 {
struct Inner_14228bc90
{
    uint8_t unk00[0x10];
    uint8_t flags10;                 
};

struct Outer_14228bc90
{
    uint8_t unk00[0x20];
    Inner_14228bc90* inner;          
    uint8_t unk28[0x122];
    uint8_t flags14a;                
};

bool FUN_14228bc90(Outer_14228bc90* outer)
{
    if ((outer->flags14a & 4) != 0)
    {
        Inner_14228bc90* inner = outer->inner;
        if (inner != 0 && (inner->flags10 & 0x10) != 0)
            return true;
    }
    return false;
}
}   // namespace f4m_14228bc90

// @f4 0x14228bcb0
namespace f4m_14228bcb0 {
struct UnkObject_14228bcb0 {
    uint8_t unk00[0x14b];
    uint8_t unk14b;
};

uint32_t FUN_14228bcb0(UnkObject_14228bcb0* obj)
{
    return (obj->unk14b >> 6) & 1;
}
}   // namespace f4m_14228bcb0

// @f4 0x14228bcc0
namespace f4m_14228bcc0 {
class FUN_14228bcc0_Class
{
public:
    bool FUN_14228bcc0() const;

    unsigned char unknown000[0x14b];
    uint8_t flags;
};

bool FUN_14228bcc0_Class::FUN_14228bcc0() const
{
    return (flags >> 5) & 1;
}
}   // namespace f4m_14228bcc0

// @f4 0x14228bcd0
namespace f4m_14228bcd0 {
// src: PC_PDB_2019 0x14228bcd0
namespace Scaleform {
namespace Render {
namespace Text {

class ParagraphFormat {
    void* pAllocator;            // 0
    unsigned int RefCount;       // 8
    unsigned int* pTabStops;     // 16
    unsigned short BlockIndent;  // 24
    short Indent;                // 26
    short Leading;               // 28
    unsigned short LeftMargin;   // 30
    unsigned short RightMargin;  // 32
    union {
        unsigned short PresentMask;     // 34
        unsigned char PresentMaskByte;  // 34
    };

public:
    bool IsCenterAlignment() const;
};

bool ParagraphFormat::IsCenterAlignment() const {
    if ((PresentMaskByte & 1) && ((PresentMask & 0x600) == 0x600))
        return true;
    return false;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14228bcd0

// @f4 0x14228bcf0
namespace f4m_14228bcf0 {
class ScaleformDocView;

// Reads the RTFlags byte of the document view; bit 1 requests a complete reformat.
// src: PC_PDB_2019 0x14228bcf0
bool FUN_14228bcf0(const ScaleformDocView* apView)
{
    return (*((const unsigned char*)apView + 0x14b) >> 1) & 1;
}
}   // namespace f4m_14228bcf0

// @f4 0x14228bd00
namespace f4m_14228bd00 {
namespace Scaleform {
namespace Render {
namespace Text {

struct LineBuffer
{
    struct LineData32 { unsigned long Data[8]; };
    struct LineData8 { unsigned long Data[4]; };

    struct Line
    {
        unsigned long MemSize;
        LineData32 Data32;
        LineData8 Data8;

        bool IsData8() const;
    };
};

bool Scaleform::Render::Text::LineBuffer::Line::IsData8() const // src: PC_PDB_2019 0x14228bd00
{
    return (MemSize >> 31) != 0;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14228bd00

// @f4 0x14228bd10
namespace f4m_14228bd10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_14228bd10(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_14228bd10

// @f4 0x14228bd20
namespace f4m_14228bd20 {
struct Target_14228bd20
{
    uint8_t unk00[0xa0];
    void* unkA0;                      
    uint64_t unkA8;                   
    uint8_t unkB0[0x12c - 0xb0];
    int32_t unk12C;                   
    uint8_t unk130[0x150 - 0x130];
    uint8_t unk150;                   
};

bool FUN_14228bd20(Target_14228bd20* target)
{
    if (target->unk150 == 0)
    {
        void* block = target->unkA0;
        if (block != 0)
        {
            void* end = *(void**)((char*)block + 8);
            if (target->unkA8 < (uint64_t)end)
                return false;
        }

        return true;
    }

    if (target->unk12C < 0)
        return true;

    return false;
}
}   // namespace f4m_14228bd20

// @f4 0x14228bd60
namespace f4m_14228bd60 {
struct Object
{
    void* unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
    uint32_t unknown014;
};

bool FUN_14228bd60(Object* object)
{
    if (object->unknown000 && object->unknown010 < object->unknown014)
        return false;
    return true;
}
}   // namespace f4m_14228bd60

// @f4 0x14228bd80
namespace f4m_14228bd80 {
struct UnknownData
{
    uint64_t unknown000;
    uint64_t unknown008;
};

bool FUN_14228bd80(const UnknownData* object)
{
    if (object->unknown000 == 0 || object->unknown000 >= object->unknown008)
        return true;
    return false;
}
}   // namespace f4m_14228bd80

// @f4 0x14228bda0
namespace f4m_14228bda0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {
namespace Text {

struct LineBuffer
{
    uint8_t unknown000[8];
    uint64_t length;
};

struct LineBufferIterator
{
    LineBuffer* buffer;
    uint8_t unknown008[8];
    uint32_t position;
};

bool FUN_14228bda0(const LineBufferIterator* object)
{
    LineBuffer* buffer = object->buffer;
    if (buffer != NULL)
    {
        uint64_t position = object->position;
        if (position < buffer->length && (int32_t)position >= 0)
            return false;
    }
    return true;
}

}
}
}
}   // namespace f4m_14228bda0

// @f4 0x14228bdc0
namespace f4m_14228bdc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x24];
    int m24; // +0x24
};


bool FUN_14228bdc0(Object* apArg1)
{
    return (apArg1->m24 < 0);
}
}   // namespace f4m_14228bdc0

// @f4 0x14228bdd0
namespace f4m_14228bdd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    uint8_t pad48[0x8];
    Object3* m50;
    uint8_t pad58[0x18];
    unsigned char m70;
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    virtual void* vf2();
};

struct Object3
{
    uint8_t pad0[0x38];
    void* m38;
};

struct Object4
{
    uint8_t pad0[0x8];
    __int64 m8;
};

Object4* FUN_1422777b0(void*);

bool FUN_14228bdd0(Object* apArg1)
{
    if (apArg1->m28 != 0)
    {
        if (apArg1->m28->vf2() != 0)
        {
            Object4* value = FUN_1422777b0(&apArg1->m70);
            void* rbx = (uint8_t*)apArg1->m50->m38 + value->m8;
            if ((void*)rbx >= (void*)apArg1->m28->vf1())
            {
                if ((void*)apArg1->m40 < (void*)apArg1->m28->vf2())
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_14228bdd0

// @f4 0x14228be70
namespace f4m_14228be70 {
// Deciding whether a line may break between two characters: after white space, around Asian characters or after a
// hyphen, unless the next character is white space or the characters forbid starting or ending a line.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned long UInt32;

extern const UInt16 DAT_142eb5e00[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb5e00, charCode);
}

namespace Render { namespace Text {

class WordWrapHelper
{
public:
    enum
    {
        Cannot_Start_Line = 1,
        Cannot_End_Line = 2
    };

    static bool IsAsianChar(unsigned wwMode, wchar_t c);
    static bool FindCharWithFlags(unsigned wwMode, wchar_t c, unsigned charBreakFlags);
    static bool IsLineBreakOpportunityAt(unsigned wwMode, wchar_t prevChar, wchar_t curChar);
};

// src: PC_PDB_2019 0x14228be70
bool WordWrapHelper::IsLineBreakOpportunityAt(unsigned wwMode, wchar_t prevChar, wchar_t curChar)
{
    if (prevChar == 0)
        return false;
    return (SFiswspace(prevChar) || IsAsianChar(wwMode, curChar) || IsAsianChar(wwMode, prevChar) || prevChar == '-') &&
           !SFiswspace(curChar) && !FindCharWithFlags(wwMode, curChar, Cannot_Start_Line) &&
           !FindCharWithFlags(wwMode, prevChar, Cannot_End_Line);
}

}}
}
}   // namespace f4m_14228be70

// @f4 0x14228bfe0
namespace f4m_14228bfe0 {
extern "C" const unsigned short DAT_142eb5e00[];

namespace Scaleform {
static int IsSpaceCharacter(wchar_t character)
{
    const unsigned page = DAT_142eb5e00[character >> 8];
    if (!page)
        return 0;
    if (page == 1)
        return 1;
    const unsigned bits = DAT_142eb5e00[page + ((character >> 4) & 15)];
    return (bits & (1u << (character & 15))) != 0;
}
namespace Render { namespace Text {
class WordWrapHelper {
public:
    static bool FindCharWithFlags(unsigned mode, wchar_t character, unsigned flags);
    static bool IsNonStartingChar(unsigned mode, wchar_t character);
};

// src: PC_PDB_2019 0x14228bfe0
bool WordWrapHelper::IsNonStartingChar(unsigned mode, wchar_t character)
{
    return IsSpaceCharacter(character) || FindCharWithFlags(mode, character, 1);
}
}}}
}   // namespace f4m_14228bfe0
