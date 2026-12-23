// src/f4staging/f4blk_142270000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x14227d000
namespace f4m_14227d000 {
namespace Scaleform {
class MemoryHeap {
public:
  struct Dispatch {
    void *preceding[15];
    MemoryHeap *(*GetAllocHeap)(MemoryHeap *, const void *);
  } *ops;
};
extern MemoryHeap *DAT_146577eb0;
namespace Render {
namespace Text {
class TextFormat {
public:
  void *pAllocator;
  unsigned RefCount;
  struct StringDH {
    size_t Data;
    MemoryHeap *pHeap;
  } FontList, Url;
  void *pImageDesc, *pFontHandle;
  unsigned long ColorV;
  short LetterSpacing;
  unsigned short FontSize;
  unsigned char FormatFlags;
  unsigned short PresentMask;
  explicit TextFormat(MemoryHeap *);
  ~TextFormat();
  TextFormat &operator=(const TextFormat &);
  TextFormat Intersection(const TextFormat &) const;
};
class ParagraphFormat {
public:
  void *pAllocator;
  unsigned RefCount;
  unsigned *pTabStops;
  short BlockIndent, Indent, Leading, LeftMargin, RightMargin;
  unsigned short PresentMask;
  ParagraphFormat()
      : pAllocator(0), RefCount(1), pTabStops(0), BlockIndent(0), Indent(0),
        Leading(0), LeftMargin(0), RightMargin(0), PresentMask(0) {}
  ~ParagraphFormat();
  ParagraphFormat &operator=(const ParagraphFormat &);
  ParagraphFormat Intersection(const ParagraphFormat &) const;
};
class Paragraph {
public:
  struct TextBuffer {
    wchar_t *pText;
    size_t Size, Capacity;
    wchar_t *GetCharPtr(size_t i) const {
      return pText && i < Size ? pText + i : 0;
    }
  } Text;
  ParagraphFormat *pFormat;
  char FormatInfo[24];
  size_t StartIndex;
  size_t GetLength() const {
    size_t n = Text.Size;
    if (n && !*Text.GetCharPtr(n - 1))
      n = Text.Size - 1;
    return n;
  }
  int CompareTo(size_t pos) const {
    size_t start = StartIndex;
    if (pos >= start && pos < start + Text.Size)
      return 0;
    return int(start - pos);
  }
  TextFormat GetTextFormat(size_t, size_t) const;
};
class StyledText {
  char allocatorState[24];
  struct ParagraphArray {
    struct ParagraphPtrWrapper {
      Paragraph *pObject;
      operator Paragraph *() const { return pObject; }
    };
    ParagraphPtrWrapper *Data;
    size_t Size, Capacity;
    struct Iterator {
      const ParagraphArray *array;
      __int64 index;
      Iterator(const ParagraphArray *a = 0, __int64 i = -1)
          : array(a), index(i) {}
      bool IsFinished() const {
        return !array || index < 0 || index >= int(array->Size);
      }
      void operator++() {
        if (index < __int64(array->Size))
          ++index;
      }
      Paragraph *operator*() const { return array->Data[index].pObject; }
    };

  } Paragraphs;
  ParagraphArray::Iterator Find(size_t pos, size_t *indexInPara) const {
    const ParagraphArray &array = Paragraphs;
    __int64 first = 0, count = array.Size;
    while (count > 0) {
      __int64 half = count >> 1, mid = first + half;
      if (array.Data[mid].pObject->CompareTo(pos) < 0) {
        first = mid + 1;
        count -= half + 1;
      } else
        count = half;
    }
    if (size_t(first) < Paragraphs.Size &&
        Paragraphs.Data[first].pObject->CompareTo(pos) == 0) {
      ParagraphArray::Iterator result(&Paragraphs, int(first));
      *indexInPara = pos - (*result)->StartIndex;
      return result;
    }
    return ParagraphArray::Iterator();
  }

public:
  void GetTextAndParagraphFormat(TextFormat *, ParagraphFormat *, size_t,
                                 size_t);
};
// src: PC_PDB_2019 0x14227d000
void StyledText::GetTextAndParagraphFormat(TextFormat *pdestTextFmt,
                                           ParagraphFormat *pdestParaFmt,
                                           size_t startPos, size_t endPos) {
  size_t length = endPos - startPos, indexInPara;
  ParagraphArray::Iterator paraIter = Find(startPos, &indexInPara);
  TextFormat finalTextFmt(
      DAT_146577eb0->ops->GetAllocHeap(DAT_146577eb0, this));
  ParagraphFormat finalParaFmt;
  unsigned textCount = 0, paraCount = 0;
  while (length && !paraIter.IsFinished()) {
    Paragraph *para = *paraIter;
    const size_t paraLength = para->GetLength();
    size_t count = length < paraLength ? length : paraLength;
    if (!count)
      break;
    if (textCount++ == 0)
      finalTextFmt = para->GetTextFormat(indexInPara, indexInPara + count);
    else
      finalTextFmt = para->GetTextFormat(indexInPara, indexInPara + count)
                         .Intersection(finalTextFmt);
    if (!indexInPara && para->pFormat) {
      if (paraCount++ == 0)
        finalParaFmt = *para->pFormat;
      else
        finalParaFmt = para->pFormat->Intersection(finalParaFmt);
    }
    length -= count;
    ++paraIter;
  }
  if (pdestTextFmt)
    *pdestTextFmt = finalTextFmt;
  if (pdestParaFmt)
    *pdestParaFmt = finalParaFmt;
}
} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14227d000

// @f4 0x14227d490
namespace f4m_14227d490 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14227d490
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef __int64             SInt64;
typedef unsigned __int64    UInt64;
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
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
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
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
    virtual MemoryHeap* GetAllocHeap(const void *thisPtr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
    static MemoryHeap*  __stdcall GetHeapByAddress(const void* p)  { return DAT_146577eb0->GetAllocHeap(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
              void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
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
class ConstructorMov
{
};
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
public:
    void        operator =  (const String& src);
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
     void    Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const ;
     void    Release() const;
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
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class Range
{
public:
    SPInt    Index;
    UPInt    Length;
    bool    Contains(SPInt index) const         ;
};
template <class T>
class RangeData : public Range
{
    T       Data;
public:
    const T& GetData() const               { return Data; }
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
    UPInt FindNearestRangeIndex(SPInt index) const;
public:
    typedef RangeData<T>                            TypedRangeData;
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }
    class ConstIterator
    {
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
    public:
        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
        const TypedRangeData& operator*() const  { return (*pArray)[Index]; }
        const TypedRangeData* operator->() const { return &(*pArray)[Index]; }
        ConstIterator operator+(SPInt delta) const
        {
            ConstIterator it(*this);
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
    ConstIterator Begin() const ;
    ConstIterator GetIteratorByNearestIndex(SPInt index) const;
};
template <class T, class Array>
typename RangeDataArray<T, Array>::ConstIterator RangeDataArray<T, Array>::GetIteratorByNearestIndex(SPInt index) const
{
    return Begin() + FindNearestRangeIndex(index);
}
}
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
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
    float                           LetterSpacing;
    UInt16                          FontSize;
public:
    TextFormat(MemoryHeap* pheap = 0);
    TextFormat(const TextFormat& srcfmt, Allocator* allocator = 0);
    ~TextFormat();
    void AddRef() const  { ++RefCount; }
    void Release() const { if (--RefCount == 0) delete this; }
    TextFormat Intersection(const TextFormat& fmt) const;
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
template <class T>
class PtrCompare
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    typedef RangeData<Ptr<TextFormat> > TextFormatRunType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        wchar_t* ToWStr() const
        {
            return pText;
        }
        UPInt GetSize() const { return Size; }
    };
public:
    struct StyledTextRun
    {
        const wchar_t*  pText;
        SPInt           Index;
        UPInt           Length;
        Ptr<TextFormat>  pFormat;
        StyledTextRun& Set(const wchar_t* ptext, SPInt index, UPInt len, TextFormat* pfmt)
        {
            pText   = ptext;
            Index   = index;
            Length  = len;
            pFormat = pfmt;
            return *this;
        }
    };
    class FormatRunIterator
    {
        StyledTextRun                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    public:
        FormatRunIterator(const TextFormatArrayType& fmts, const TextBuffer& textHandle, UPInt index);
        inline bool IsFinished() const  { return CurTextIndex >= pText->GetSize(); }
        const StyledTextRun& operator* ();
        void operator++();
    };
public:
    FormatRunIterator GetIteratorAt(UPInt index) const;
    TextFormat GetTextFormat(UPInt startPos, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF)) const;
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
TextFormat Paragraph::GetTextFormat(UPInt startPos, UPInt endPos) const
{
    FormatRunIterator it = GetIteratorAt(startPos);
    if (endPos < startPos) endPos = startPos;
    SPInt length = (endPos == Scaleform::UInt64(0xFFFFFFFFFFFFFFFF)) ? Scaleform::SInt64(0x7FFFFFFFFFFFFFFF) : endPos - startPos;
    TextFormat finalTextFmt(Memory::GetHeapByAddress(this));
    unsigned i = 0;
    while(length > 0 && !it.IsFinished())
    {
        const StyledTextRun& run = *it;
        if (run.pFormat)
        {
            if (i++ == 0)
                finalTextFmt = *run.pFormat;
            else
                finalTextFmt = run.pFormat->Intersection(finalTextFmt);
        }
        length -= (run.Length - (startPos - run.Index));
        startPos = run.Index + run.Length;
        ++it;
    }
    return finalTextFmt;
}
Paragraph::FormatRunIterator Paragraph::GetIteratorAt(UPInt index) const
{
    return FormatRunIterator(FormatInfo, Text, index);
}
Paragraph::FormatRunIterator::FormatRunIterator
    (const TextFormatArrayType& fmts, const TextBuffer& textHandle, UPInt index)
:   pFormatInfo(&fmts), FormatIterator(pFormatInfo->GetIteratorByNearestIndex(index)),
    pText(&textHandle), CurTextIndex(0)
{
    if (!FormatIterator.IsFinished())
    {
        if (!FormatIterator->Contains((SPInt)index))
        {
            if ((SPInt)index > FormatIterator->Index)
            {
                CurTextIndex = (UPInt)FormatIterator->Index;
                CurTextIndex += FormatIterator->Length;
                ++FormatIterator;
            }
        }
        else
        {
            CurTextIndex = (UPInt)FormatIterator->Index;
        }
    }
}
const Paragraph::StyledTextRun& Paragraph::FormatRunIterator::operator* ()
{
    if (!FormatIterator.IsFinished())
    {
        const TextFormatRunType& fmtRange = *FormatIterator;
        if (CurTextIndex < (UPInt)fmtRange.Index)
        {
            return PlaceHolder.Set(pText->ToWStr() + CurTextIndex,
                                   CurTextIndex, fmtRange.Index - CurTextIndex, 0);
        }
        else
        {
            return PlaceHolder.Set(pText->ToWStr() + fmtRange.Index,
                fmtRange.Index, fmtRange.Length, fmtRange.GetData());
        }
    }
    return PlaceHolder.Set(pText->ToWStr() + CurTextIndex, CurTextIndex, pText->GetSize() - CurTextIndex, 0);
}
void Paragraph::FormatRunIterator::operator++()
{
    if (!FormatIterator.IsFinished())
    {
        const TextFormatRunType& fmtRange = *FormatIterator;
        if (CurTextIndex < UPInt(fmtRange.Index))
        {
            CurTextIndex = fmtRange.Index;
        }
        else
        {
            CurTextIndex += fmtRange.Length;
            ++FormatIterator;
        }
    }
    else
        CurTextIndex = pText->GetSize();
}
}}}
}   // namespace f4m_14227d490

// @f4 0x14227d730
namespace f4m_14227d730 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14227d730
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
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
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
              void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class Range
{
public:
    SPInt    Index;
    UPInt    Length;
};
template <class T>
class RangeData : public Range
{
    T       Data;
public:
    const T& GetData() const               { return Data; }
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef RangeData<T>                            TypedRangeData;
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }
    class ConstIterator
    {
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
    public:
        const TypedRangeData& operator*() const  { return (*pArray)[Index]; }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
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
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
public:
    ~TextFormat();
    void AddRef() const  ;
    void Release() const { if (--RefCount == 0) delete this; }
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    typedef RangeData<Ptr<TextFormat> > TextFormatRunType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        wchar_t* ToWStr() const
        {
            return pText;
        }
        UPInt GetSize() const { return Size; }
    };
public:
    TextFormat* GetTextFormatPtr(UPInt pos) const;
public:
    struct StyledTextRun
    {
        const wchar_t*  pText;
        SPInt           Index;
        UPInt           Length;
        Ptr<TextFormat>  pFormat;
        StyledTextRun& Set(const wchar_t* ptext, SPInt index, UPInt len, TextFormat* pfmt)
        {
            pText   = ptext;
            Index   = index;
            Length  = len;
            pFormat = pfmt;
            return *this;
        }
    };
    class FormatRunIterator
    {
        StyledTextRun                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    public:
        FormatRunIterator(const TextFormatArrayType& fmts, const TextBuffer& textHandle, UPInt index);
        inline bool IsFinished() const  { return CurTextIndex >= pText->GetSize(); }
        const StyledTextRun& operator* ();
    };
public:
    FormatRunIterator GetIteratorAt(UPInt index) const;
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
TextFormat* Paragraph::GetTextFormatPtr(UPInt startPos) const
{
    FormatRunIterator it = GetIteratorAt(startPos);
    TextFormat* pfmt = 0;
    if (!it.IsFinished())
    {
        const StyledTextRun& run = *it;
        if (run.pFormat)
        {
            pfmt = run.pFormat;
        }
    }
    return pfmt;
}
// @f4-second-body 0x14227c750
Paragraph::FormatRunIterator Paragraph::GetIteratorAt(UPInt index) const
{
    return FormatRunIterator(FormatInfo, Text, index);
}
const Paragraph::StyledTextRun& Paragraph::FormatRunIterator::operator* ()
{
    if (!FormatIterator.IsFinished())
    {
        const TextFormatRunType& fmtRange = *FormatIterator;
        if (CurTextIndex < (UPInt)fmtRange.Index)
        {
            return PlaceHolder.Set(pText->ToWStr() + CurTextIndex,
                                   CurTextIndex, fmtRange.Index - CurTextIndex, 0);
        }
        else
        {
            return PlaceHolder.Set(pText->ToWStr() + fmtRange.Index,
                fmtRange.Index, fmtRange.Length, fmtRange.GetData());
        }
    }
    return PlaceHolder.Set(pText->ToWStr() + CurTextIndex, CurTextIndex, pText->GetSize() - CurTextIndex, 0);
}
}}}
}   // namespace f4m_14227d730

// @f4 0x14227daa0
namespace f4m_14227daa0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, UPInt align);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
        void operator delete(void* p, MemoryHeap*) { DAT_146577eb0->Free(p); }
        void operator delete(void* p) { DAT_146577eb0->Free(p); }
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayDataBase
    {
    public:
        ~ArrayDataBase();

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef T ValueType;

        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            for (UPInt i = oldSize; i < newSize; ++i)
                ::new (this->Data + i) T();
        }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;
        typedef ArrayBase<ArrayData> SelfType;

        class Iterator
        {
        public:
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
            SPInt GetIndex() const { return CurIndex; }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        void InsertAt(UPInt index, const ValueType& val = ValueType())
        {
            Data.Resize(Data.Size + 1);
            if (index < Data.Size - 1)
                memmove(Data.Data + index + 1, Data.Data + index, (Data.Size - 1 - index) * sizeof(ValueType));
            ::new (Data.Data + index) ValueType(val);
        }

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    template <class T>
    class RangeData
    {
    public:
        SPInt Index;
        UPInt Length;
        T Data;
    };

    namespace Render
    {
        namespace Text
        {
            class TextFormat;

            class ParagraphFormat : public NewOverrideBase<74>
            {
            public:
                ~ParagraphFormat();

                void Release()
                {
                    if (--RefCount == 0)
                        delete this;
                }

                void* unk00;
                int RefCount;
            };

            class Allocator;

            class Paragraph : public NewOverrideBase<74>
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* GetCharPtrAt(UPInt pos) const
                    {
                        if (!pText || pos >= Size)
                            return 0;
                        return pText + pos;
                    }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                Paragraph(const Paragraph& o, Allocator* pallocator);
                ~Paragraph() {}

                UPInt GetStartIndex() const { return StartIndex; }
                void SetStartIndex(UPInt i) { StartIndex = i; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    return HasTermNull() ? Text.GetSize() - 1 : Text.GetSize();
                }

                TextBuffer Text;
                Ptr<ParagraphFormat> pFormat;
                ArrayDataBase<RangeData<Ptr<TextFormat> >, AllocatorLH<RangeData<Ptr<TextFormat> >, 2>, ArrayDefaultPolicy> FormatInfo;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            class AllocatorBase
            {
            public:
                virtual ~AllocatorBase();

                int RefCount;
            };

            class Allocator : public AllocatorBase
            {
            public:
                MemoryHeap* GetHeap() const { return pHeap; }
                Paragraph* AllocateParagraph(const Paragraph& srcPara) { return new (GetHeap()) Paragraph(srcPara, this); }

                void* unk10[4];
                MemoryHeap* pHeap;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();

                int RefCount;
            };

            class StyledText : public StyledTextBase
            {
            public:
                class ParagraphPtrWrapper
                {
                public:
                    ParagraphPtrWrapper(Paragraph* ppara = 0) : pPara(ppara) {}
                    ParagraphPtrWrapper(const ParagraphPtrWrapper& ptr) : pPara(ptr.pPara) { const_cast<ParagraphPtrWrapper&>(ptr).pPara = 0; }
                    ~ParagraphPtrWrapper() { delete pPara; }

                    Paragraph* operator->() const { return pPara; }
                    operator Paragraph*() const { return pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

            protected:
                Paragraph* AppendCopyOfParagraph(const Paragraph& srcPara);
                Paragraph* InsertCopyOfParagraph(ParagraphsIterator& iter, const Paragraph& srcPara);
                Allocator* GetAllocator() const;

            public:
                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227daa0
            Paragraph* StyledText::InsertCopyOfParagraph(ParagraphsIterator& iter, const Paragraph& srcPara)
            {
                if (iter.IsFinished())
                    return AppendCopyOfParagraph(srcPara);
                UPInt index = iter.GetIndex();
                UPInt newStartIndex = 0;
                if (index != 0)
                {
                    Paragraph* pprevPara = Paragraphs[index - 1];
                    newStartIndex = pprevPara->GetStartIndex() + pprevPara->GetLength();
                }
                Allocator* pallocator = GetAllocator();
                Paragraph* ppara = pallocator->AllocateParagraph(srcPara);
                Paragraphs.InsertAt(index, ppara);
                ppara = Paragraphs[index];
                ppara->SetStartIndex(newStartIndex);
                return ppara;
            }
        }
    }
}
}   // namespace f4m_14227daa0

// @f4 0x14227dbf0
namespace f4m_14227dbf0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, UPInt align);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
        void operator delete(void* p, MemoryHeap*) { DAT_146577eb0->Free(p); }
        void operator delete(void* p) { DAT_146577eb0->Free(p); }
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayDataBase
    {
    public:
        ~ArrayDataBase();

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef T ValueType;

        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            for (UPInt i = oldSize; i < newSize; ++i)
                ::new (this->Data + i) T();
        }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;
        typedef ArrayBase<ArrayData> SelfType;

        class Iterator
        {
        public:
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
            SPInt GetIndex() const { return CurIndex; }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        void InsertAt(UPInt index, const ValueType& val = ValueType())
        {
            Data.Resize(Data.Size + 1);
            if (index < Data.Size - 1)
                memmove(Data.Data + index + 1, Data.Data + index, (Data.Size - 1 - index) * sizeof(ValueType));
            ::new (Data.Data + index) ValueType(val);
        }

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    template <class T>
    class RangeData
    {
    public:
        SPInt Index;
        UPInt Length;
        T Data;
    };

    namespace Render
    {
        namespace Text
        {
            class TextFormat;

            class ParagraphFormat : public NewOverrideBase<74>
            {
            public:
                ~ParagraphFormat();

                void Release()
                {
                    if (--RefCount == 0)
                        delete this;
                }

                void* unk00;
                int RefCount;
            };

            class Allocator;

            class Paragraph : public NewOverrideBase<74>
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* GetCharPtrAt(UPInt pos) const
                    {
                        if (!pText || pos >= Size)
                            return 0;
                        return pText + pos;
                    }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                Paragraph(const Paragraph& o, Allocator* pallocator);
                ~Paragraph() {}

                void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);

                UPInt GetStartIndex() const { return StartIndex; }
                void SetStartIndex(UPInt i) { StartIndex = i; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    return HasTermNull() ? Text.GetSize() - 1 : Text.GetSize();
                }

                TextBuffer Text;
                Ptr<ParagraphFormat> pFormat;
                ArrayDataBase<RangeData<Ptr<TextFormat> >, AllocatorLH<RangeData<Ptr<TextFormat> >, 2>, ArrayDefaultPolicy> FormatInfo;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            class AllocatorBase
            {
            public:
                virtual ~AllocatorBase();

                int RefCount;
            };

            class Allocator : public AllocatorBase
            {
            public:
                MemoryHeap* GetHeap() const { return pHeap; }
                Paragraph* AllocateParagraph();

                void* unk10[4];
                MemoryHeap* pHeap;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();

                int RefCount;
            };

            class StyledText : public StyledTextBase
            {
            public:
                class ParagraphPtrWrapper
                {
                public:
                    ParagraphPtrWrapper(Paragraph* ppara = 0) : pPara(ppara) {}
                    ParagraphPtrWrapper(const ParagraphPtrWrapper& ptr) : pPara(ptr.pPara) { const_cast<ParagraphPtrWrapper&>(ptr).pPara = 0; }
                    ~ParagraphPtrWrapper() { delete pPara; }

                    Paragraph* operator->() const { return pPara; }
                    operator Paragraph*() const { return pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

            protected:
                Paragraph* AppendCopyOfParagraph(const Paragraph& srcPara);
                Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);
                Paragraph* InsertNewParagraph(ParagraphsIterator& iter, const ParagraphFormat* pdefParaFmt = 0);
                Allocator* GetAllocator() const;

            public:
                Allocator* pTextAllocator;
                ParagraphArray Paragraphs;
                ParagraphFormat* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227dbf0
            Paragraph* StyledText::InsertNewParagraph(ParagraphsIterator& iter, const ParagraphFormat* pdefParaFmt)
            {
                if (iter.IsFinished())
                    return AppendNewParagraph(pdefParaFmt);
                UPInt index = iter.GetIndex();
                UPInt newStartIndex = 0;
                if (index > 0)
                {
                    Paragraph* pprevPara = Paragraphs[index - 1];
                    newStartIndex = pprevPara->GetStartIndex() + pprevPara->GetLength();
                }
                Paragraphs.InsertAt(index, GetAllocator()->AllocateParagraph());
                Paragraph* ppara = Paragraphs[index];
                if (!pdefParaFmt)
                    pdefParaFmt = pDefaultParagraphFormat;
                ppara->SetFormat(pTextAllocator, *pdefParaFmt);
                ppara->SetStartIndex(newStartIndex);
                return ppara;
            }
        }
    }
}
}   // namespace f4m_14227dbf0
