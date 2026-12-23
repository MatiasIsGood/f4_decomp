// src/f4staging/f4blk_142280000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142281170
namespace f4m_142281170 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142281170
typedef __int64 ptrdiff_t;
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
typedef unsigned __int64    UInt64;
}
namespace Scaleform { namespace Alg {
template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;
    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}
template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}}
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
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
    SizePolicy  Policy;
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
    typedef ArrayBase<ArrayData>                SelfType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;
    public:
        Iterator() : pArray(0), CurIndex(-1) {}
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        Iterator& operator++()
        {
            if (pArray)
            {
                if (CurIndex < (SPInt)pArray->GetSize())
                    ++CurIndex;
            }
            return *this;
        }
        Iterator operator+(int delta) const
        {
            return Iterator(pArray, CurIndex + delta);
        }
        ValueType& operator*() const    { ((void)0); return  (*pArray)[CurIndex]; }
        ValueType* operator->() const   { ((void)0); return &(*pArray)[CurIndex]; }
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
    Iterator Begin() { return Iterator(this); }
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
    UPInt       GetLength() const;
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
protected:
    mutable int    RefCount;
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
    inline operator C* () const            { return pObject; }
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
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
};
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
    SInt16                          LetterSpacing;
    UInt16                          FontSize;
    UInt8       FormatFlags;
    enum
    {
        PresentMask_Color         = 1,
        PresentMask_LetterSpacing = 2,
        PresentMask_FontList      = 4,
        PresentMask_FontSize      = 8,
        PresentMask_Bold          = 0x10,
        PresentMask_Italic        = 0x20,
        PresentMask_Underline     = 0x40,
        PresentMask_Kerning       = 0x80,
        PresentMask_Url           = 0x100,
        PresentMask_ImageDesc     = 0x200,
        PresentMask_Alpha         = 0x400,
        PresentMask_FontHandle    = 0x800,
        PresentMask_SingleFontName= 0x1000
    };
    UInt16       PresentMask;
public:
    bool IsUrlSet() const       { return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() != 0; }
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
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const;
    };
public:
    bool HasTermNull() const;
public:
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetLength() const;
    UPInt GetSize() const       { return Text.GetSize(); }
    void SetTextFormat(Allocator* pallocator, const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        Paragraph* GetPtr() { return pPara; }
        operator Paragraph*()                { return pPara; }
        operator const Paragraph*() const    { return pPara; }
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;
private:
    struct ParagraphComparator
    {
        static int Compare(const Paragraph* pp1, UPInt index)
        {
            UPInt si1 = pp1->GetStartIndex();
            if (index >= si1 && index < (si1 + pp1->GetSize()))
                return 0;
            return (int)(si1 - index);
        }
        static int Less(const Paragraph* pp1, UPInt index)
        {
            return Compare(pp1, index) < 0;
        }
    };
public:
    void SetTextFormat(const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
    void CheckIntegrity() const {}
public:
    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);
protected:
    void SetMayHaveUrl()        { RTFlags |= RTFlags_MayHaveUrl; }
    virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt);
protected:
    mutable Ptr<Allocator>  pTextAllocator;
    ParagraphArrayType      Paragraphs;
    Ptr<ParagraphFormat>    pDefaultParagraphFormat;
    Ptr<TextFormat>         pDefaultTextFormat;
    enum
    {
        RTFlags_MayHaveUrl = 0x1,
        RTFlags_NewLine0D  = 0x2
    };
    UByte                           RTFlags;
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
const wchar_t* Paragraph::TextBuffer::GetCharPtrAt(UPInt pos) const
{
    if (!pText || pos >= Size)
        return 0;
    return &pText[pos];
}
bool Paragraph::HasTermNull() const
{
    UPInt l = Text.GetSize();
    return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0');
}
// @f4-second-body 0x14227c8a0
UPInt Paragraph::GetLength() const
{
    UPInt len = GetSize();
    if (len > 0 && HasTermNull())
        --len;
    return len;
}
// @f4-second-body 0x14227ca50
StyledText::ParagraphsIterator StyledText::GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
{
    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
    {
        ParagraphsIterator it(Paragraphs.Begin() + (int)i);
        if (pindexInParagraph)
            *pindexInParagraph = index - it->GetPtr()->GetStartIndex();
        return it;
    }
    return ParagraphsIterator();
}
void StyledText::SetTextFormat(const TextFormat& fmt, UPInt startPos, UPInt endPos)
{
    UPInt indexInPara, endIndexInPara;
    ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInPara);
    UPInt runLen = endPos - startPos;
    while(!paraIter.IsFinished())
    {
        Paragraph* ppara = *paraIter;
        UPInt paraLength = ppara->GetLength();
        if (indexInPara + runLen > paraLength)
            endIndexInPara = indexInPara + paraLength - indexInPara;
        else
            endIndexInPara = indexInPara + runLen;
        if (endIndexInPara == paraLength && ppara->HasTermNull())
        {
            ++endIndexInPara;
            if (runLen != Scaleform::UInt64(0xFFFFFFFFFFFFFFFF))
                ++runLen;
        }
        ppara->SetTextFormat(pTextAllocator, fmt, indexInPara, endIndexInPara);
        runLen -= (endIndexInPara - indexInPara);
        indexInPara = 0;
        ++paraIter;
    }
    if (fmt.IsUrlSet())
        SetMayHaveUrl();
    CheckIntegrity();
}
}}}
}   // namespace f4m_142281170

// @f4 0x142281370
namespace f4m_142281370 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp, Paragraph::FormatRunIterator::SetTextPos
// src: PC_PDB_2019 0x142281370
namespace Scaleform {

typedef unsigned long long UPInt;
typedef long long           SPInt;

template<class T> class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

template<class T> class ArrayLH
{
public:
    T*      pData;
    UPInt   Size;
    UPInt   Capacity;
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) { return pData[i]; }
    const T& operator[](UPInt i) const { return pData[i]; }
};

namespace Render {
namespace Text {

class TextFormat;

class TextBuffer
{
public:
    const wchar_t* pText;
    UPInt          Size;
    UPInt          Allocated;
    UPInt GetSize() const { return Size; }
};

template<class T> class RangeData
{
public:
    SPInt   Index;
    UPInt   Length;
    T       Data;
};

template<class T> class RangeDataArray
{
public:
    typedef RangeData<T> TypedRangeData;
    ArrayLH<TypedRangeData> Ranges;

    UPInt Count() const { return Ranges.GetSize(); }
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }

    class ConstIterator
    {
        const RangeDataArray* pArray;
        SPInt                 Index;
    public:
        ConstIterator() : pArray(0), Index(-1) {}
        explicit ConstIterator(const RangeDataArray& arr) : pArray(&arr), Index(0) {}

        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
        const TypedRangeData& operator*() const { return (*pArray)[Index]; }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };

    ConstIterator Begin() const { return ConstIterator(*this); }
};

class Paragraph
{
public:
    struct StyledTextRun
    {
        const wchar_t*  pText;
        SPInt           Index;
        UPInt           Length;
        Ptr<TextFormat> pFormat;
    };

    typedef RangeDataArray<Ptr<TextFormat> > TextFormatArrayType;
    typedef RangeData<Ptr<TextFormat> >      TextFormatRunType;

    class FormatRunIterator
    {
        StyledTextRun                               PlaceHolder;
        const TextFormatArrayType*                  pFormatInfo;
        TextFormatArrayType::ConstIterator          FormatIterator;
        const TextBuffer*                           pText;
        UPInt                                       CurTextIndex;

    public:
        bool IsFinished() const { return CurTextIndex >= pText->GetSize(); }
        const StyledTextRun& FUN_1422779a0();
        void operator++();
        void SetTextPos(UPInt newTextPos);
    };
};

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

void Paragraph::FormatRunIterator::SetTextPos(UPInt newTextPos)
{
    while (!IsFinished())
    {
        const StyledTextRun& stRun = FUN_1422779a0();
        if (stRun.Index >= (SPInt)newTextPos)
            break;
        operator++();
    }
}

}
}
}
}   // namespace f4m_142281370

// @f4 0x1422815d0
namespace f4m_1422815d0 {
// src: PC_PDB_2019 0x1422815d0
// Scaleform HashSetBase<HashNode<const TextFormat*, Ptr<FontHandle>>>::GetAlt: looks the text format up (identity
// hash) and returns its node, or null when it is not in the table.

namespace Scaleform
{
namespace Render
{
namespace Text
{
class TextFormat;
class FontHandle;
}
}

template <class C>
class Ptr
{
public:
    C* pObject;
};

// HashSetBase<...TextFormat...>::findIndexCore<const TextFormat*> (not bound to its name in the symbol map)
__int64 FUN_142281b70(const void* apSet, const void* apKey, unsigned __int64 auiHashValue);

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorDH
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
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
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

    template <class K>
    C* GetAlt(const K& key);

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = FUN_142281b70(this, &key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    U* Get(const C& key);

    Container mHash;
};

typedef const Render::Text::TextFormat* MovieDefKey;
typedef Ptr<Render::Text::FontHandle> LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey> > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorDH<MovieDefKey, 74>, LoadedEntry>
    LoadedSet;

template <>
template <>
LoadedNode* HashSetBase<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorDH<MovieDefKey, 74>,
                        LoadedEntry>::GetAlt<MovieDefKey>(const MovieDefKey& key)
{
    TableType* ptable = pTable;
    if (!ptable)
        return 0;
    __int64 index = FUN_142281b70(this, &key, LoadedNode::NodeAltHashF()(key) & ptable->SizeMask);
    if (index >= 0)
        return &reinterpret_cast<LoadedEntry*>(ptable + 1)[index].Value;
    return 0;
}
}
}   // namespace f4m_1422815d0

// @f4 0x142281610
namespace f4m_142281610 {
extern void FUN_142281630(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_142281610(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  FUN_142281630((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_142281610

// @f4 0x142281630
namespace f4m_142281630 {
struct Element_142281630
{
    uint8_t unk00[0x38];
};

struct Container_142281630
{
    Element_142281630* data;
};

typedef int (*Compare_142281630)(Element_142281630* element, void* context);

int64_t FUN_142281630(Container_142281630* container, int64_t first, int64_t last, void* context, Compare_142281630 compare)
{
    int64_t count = last - first;
    while (count > 0)
    {
        int64_t half = count >> 1;
        int64_t mid = half + first;
        Element_142281630* element = &container->data[mid];
        if (compare(element, context))
        {
            first = mid + 1;
            count += -1 - half;
        }
        else
        {
            count = half;
        }
    }
    return first;
}
}   // namespace f4m_142281630

// @f4 0x1422816f0
namespace f4m_1422816f0 {
struct Object_1422816f0
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
};

struct Table_1422816f0
{
    Object_1422816f0 entries[1]; 
};

struct Holder_1422816f0
{
    Table_1422816f0* table;     
};

struct Source_1422816f0
{
    uint64_t* value;            
    uint64_t* binding;          
};

int64_t FUN_142281be0(Holder_1422816f0* holder, Source_1422816f0* source, uint64_t filter);
void FUN_14210ebf0(void*);
void FUN_14210ec90(void*);
void FUN_142281960(Holder_1422816f0* holder, uint64_t context, Source_1422816f0* source, uint64_t value);

void FUN_1422816f0(Holder_1422816f0* holder, uint64_t context, Source_1422816f0* source)
{
    uint64_t value = *source->value;
    Table_1422816f0* table = holder->table;

    if (table)
    {
        int64_t index = FUN_142281be0(holder, source, table->entries[0].unk08 & value);
        if (index >= 0)
        {
            table->entries[index + 1].unk00 = value;
            uint64_t* binding = source->binding;
            Object_1422816f0* slot = &table->entries[index + 1];
            uint64_t owner = *binding;
            if (owner)
                FUN_14210ebf0((void*)owner);
            if (slot->unk08)
                FUN_14210ec90((void*)slot->unk08);
            slot->unk08 = *binding;
            return;
        }
    }

    FUN_142281960(holder, context, source, value);
}
}   // namespace f4m_1422816f0

// @f4 0x142281b70
namespace f4m_142281b70 {
struct Object_142281b70 {
    int64_t next;
    uint64_t hash;
    uint64_t unk10;
};

struct Table_142281b70 {
    uint64_t unk00;
    uint64_t mask;
    Object_142281b70 entries[1];
};

struct HashMap_142281b70 {
    Table_142281b70* table;
};

int64_t FUN_142281b70(HashMap_142281b70* self, uint64_t* key, int64_t bucket)
{
    Table_142281b70* table = self->table;
    int64_t index = bucket;
    Object_142281b70* entry = &table->entries[index];
    if (entry->next != -2 && (entry->hash & table->mask) == bucket)
    {
        uint64_t mask = table->mask;
        for (;;)
        {
            uint64_t hash = entry->hash;
            if ((hash & mask) == bucket && hash == *key)
                return index;
            index = entry->next;
            if (index == -1)
                break;
            entry = &table->entries[index];
        }
    }
    return -1;
}
}   // namespace f4m_142281b70

// @f4 0x142281be0
namespace f4m_142281be0 {
// src: PC_PDB_2019 0x142281be0

namespace Scaleform {
    namespace Render {
        namespace Text {
            class TextFormat;
            class FontHandle;
        }
    }

    template <class T>
    class Ptr {
    public:
        T* pObject;
    };

    template <class C>
    class IdentityHash {
    public:
        unsigned __int64 operator()(const C& data) const {
            return (unsigned __int64)data;
        }
    };

    template <class C, class U, class HashF>
    struct HashNode {
        typedef HashNode<C, U, HashF> SelfType;
        C First;
        U Second;

        struct NodeRef {
            const C* pFirst;
            const U* pSecond;

            NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
            NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

            inline unsigned __int64 GetHash() const { return HashF()(*pFirst); }
            operator const C& () const { return *pFirst; }
        };

        template <class K>
        bool operator==(const K& src) const { return (First == src); }

        template <class K>
        static unsigned __int64 CalcHash(const K& data) { return HashF()(data); }
        inline unsigned __int64 GetHash() const { return HashF()(First); }

        struct NodeHashF {
            template <class K>
            unsigned __int64 operator()(const K& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF {
            template <class K>
            unsigned __int64 operator()(const K& data) const { return HashNode<C, U, HashF>::CalcHash(data); }
        };
    };

    template <class T, int SID>
    struct AllocatorDH {};

    template <class C, class HashF>
    class HashsetNodeEntry {
    public:
        __int64 NextInChain;
        C Value;

        bool IsEmpty() const { return NextInChain == -2; }
        bool IsEndOfChain() const { return NextInChain == -1; }
        unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const {
            return HashF()(Value) & maskValue;
        }
        void SetCachedHash(unsigned __int64 hashValue) {}
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase {
    public:
        typedef struct {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        } TableType;
        TableType* pTable;

        const Entry& E(unsigned __int64 index) const {
            return *(((const Entry*)(pTable + 1)) + index);
        }

    private:
        template <class K>
        __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    template <class K>
    __int64 HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        while (1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }

            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;

            e = &E(index);
        }
        return -1;
    }
}

typedef Scaleform::Render::Text::TextFormat const* TextFormatPtr;
typedef Scaleform::Ptr<Scaleform::Render::Text::FontHandle> FontHandlePtr;
typedef Scaleform::IdentityHash<TextFormatPtr> TextFormatHash;
typedef Scaleform::HashNode<TextFormatPtr, FontHandlePtr, TextFormatHash> TextFormatHashNode;
typedef TextFormatHashNode::NodeHashF TextFormatNodeHashF;
typedef TextFormatHashNode::NodeAltHashF TextFormatNodeAltHashF;
typedef Scaleform::AllocatorDH<TextFormatHashNode, 74> TextFormatAllocator;
typedef Scaleform::HashsetNodeEntry<TextFormatHashNode, TextFormatNodeHashF> TextFormatEntry;

typedef Scaleform::HashSetBase<
    TextFormatHashNode,
    TextFormatNodeHashF,
    TextFormatNodeAltHashF,
    TextFormatAllocator,
    TextFormatEntry
> TextFormatHashSetBase;

template __int64 TextFormatHashSetBase::findIndexCore<TextFormatHashNode::NodeRef>(
    TextFormatHashNode::NodeRef const&,
    unsigned __int64
) const;
}   // namespace f4m_142281be0

// @f4 0x142281c90
namespace f4m_142281c90 {
// src: PC_PDB_2019 0x142281c90

namespace Scaleform {
namespace Render {
namespace Text {

class TextFormat;
class FontHandle;

// A counted handle to a font; one pointer, no other state.
class Ptr {
public:
    FontHandle* p;
};

typedef const TextFormat* Key;

}  // namespace Text
}  // namespace Render
}  // namespace Scaleform

void FUN_14210ebf0(Scaleform::Render::Text::FontHandle* apFont);

// A hash bucket node: the key, the value, and the chain link the hash set adds.
struct HashNode {
    HashNode(HashNode const& src);

    Scaleform::Render::Text::Key key;
    Scaleform::Render::Text::Ptr value;
};

HashNode::HashNode(HashNode const& src) {
    key = src.key;
    if (src.value.p)
        FUN_14210ebf0(src.value.p);
    value.p = src.value.p;
}
}   // namespace f4m_142281c90

// @f4 0x142281cd0
namespace f4m_142281cd0 {
void FUN_14210ebf0(void* object);

struct HandleSlot_142281cd0
{
    void* value;
};

struct Object_142281cd0
{
    HandleSlot_142281cd0* first;
    HandleSlot_142281cd0* second;
};

struct Result_142281cd0
{
    void* first;
    void* second;
};

Result_142281cd0* FUN_142281cd0(Result_142281cd0* destination, Object_142281cd0* source)
{
    destination->first = source->first->value;

    HandleSlot_142281cd0* second = source->second;
    if (second->value != nullptr)
        FUN_14210ebf0(second->value);

    destination->second = second->value;
    return destination;
}
}   // namespace f4m_142281cd0

// @f4 0x142281d40
namespace f4m_142281d40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_14210ebf0(void*, Object2*, void*);

Object* FUN_142281d40(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    apArg1->m8 = apArg2->m0;
    if (apArg2->m8 != 0)
    {
        FUN_14210ebf0(apArg2->m8, apArg2, apArg3);
    }
    apArg1->m10 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_142281d40

// @f4 0x142281d80
namespace f4m_142281d80 {
void FUN_14210ebf0(void* object);

struct Slot_142281d80
{
    void* value;
};

struct Source_142281d80
{
    Slot_142281d80* first;   
    Slot_142281d80* second;  
};

struct Result_142281d80
{
    void* unk00;   
    void* unk08;   
    void* unk10;   
};

Result_142281d80* FUN_142281d80(Result_142281d80* result, Source_142281d80* source, void* value)
{
    result->unk00 = value;
    result->unk08 = source->first->value;

    Slot_142281d80* second = source->second;
    if (second->value != nullptr)
        FUN_14210ebf0(second->value);

    result->unk10 = second->value;
    return result;
}
}   // namespace f4m_142281d80

// @f4 0x142281dc0
namespace f4m_142281dc0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

struct ObjectSlotPair
{
    ObjectSlot first;
    ObjectSlot second;
    void* pointer;
};

ObjectSlotPair* FUN_142281dc0(ObjectSlotPair* destination, ObjectSlotPair* source)
{
    destination->first = source->first;
    destination->second = source->second;
    void* pointer = source->pointer;
    if (pointer)
        FUN_14210ebf0(pointer);
    destination->pointer = source->pointer;
    return destination;
}
}   // namespace f4m_142281dc0

// @f4 0x142281e80
namespace f4m_142281e80 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142281e80(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_142281e80
