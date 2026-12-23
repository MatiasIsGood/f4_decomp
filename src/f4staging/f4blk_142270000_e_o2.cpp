// src/f4staging/f4blk_142270000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14227e610
namespace f4m_14227e610 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp, StyledText::InsertStyledText
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.h, Src/Kernel/SF_Array.h, Src/Kernel/SF_Alg.h (inline helpers inlined by the game in this function)
// src: PC_PDB_2019 0x14227e610
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned char    UByte;

enum StatBasicValues
{
    StatGroup_Default = 0,
    Stat_Mem          = StatGroup_Default + 1,
    Stat_Default_Mem  = Stat_Mem + 1
};

enum GStatRenderer
{
    StatRender_Default        = 64,
    StatRender_Mem,
    StatRender_MeshStaging_Mem,
    StatRender_RenderPipeline_Mem,
    StatRender_MeshCacheMgmt_Mem,
    StatRender_RenderBuffer_Mem,
    StatRender_TreeCache_Mem,
    StatRender_TextureManager_Mem,
    StatRender_MatrixPool_Mem,
    StatRender_Text_Mem,
    StatRender_Font_Mem
};

namespace Alg {

template <typename T>
const T PMin(const T a, const T b)
{
    return (a < b) ? a : b;
}

template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val))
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

}

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template<class T, int SID = Stat_Default_Mem>
struct AllocatorLH
{
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T            ValueType;
    typedef Allocator    AllocatorType;
    typedef SizePolicy   SizePolicyType;

    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
};

template<class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType     ValueType;
    typedef typename ArrayData::AllocatorType AllocatorType;
    typedef ArrayBase<ArrayData>              SelfType;

    UPInt GetSize() const { return Data.Size; }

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
        SelfType* pArray;
        SPInt     CurIndex;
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
        ValueType& operator*() const { return (*pArray)[CurIndex]; }
        ValueType* operator->() const { return &(*pArray)[CurIndex]; }

        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

        SPInt GetIndex() const { return CurIndex; }
    };

    void PushBack(const ValueType& value);
    void InsertAt(UPInt index, const ValueType& value);

    Iterator Begin() { return Iterator(this); }
    Iterator Last()  { return Iterator(this, (SPInt)GetSize() - 1); }

protected:
    ArrayData Data;
};

template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};

class RefCountNTSImplCore
{
protected:
    mutable int RefCount;
public:
    virtual ~RefCountNTSImplCore();
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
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
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
};

template<class T>
struct RangeData
{
    char Pad[16];
};

template<class T, class Array>
class RangeDataArray
{
public:
    Array Ranges;
};

namespace Render {
namespace Text {

class TextFormat
{
public:
    void Release() const;
};

class ParagraphFormat
{
public:
    void Release() const;
};

class Paragraph;

class Allocator
{
public:
    void Release() const;
    Paragraph* AllocateParagraph();
    Paragraph* AllocateParagraph(const Paragraph& para);
};

class Paragraph
{
    class TextBuffer
    {
public:
        ~TextBuffer();
    private:
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const
        {
            if (!pText || pos >= Size)
                return 0;
            return &pText[pos];
        }
    };

    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;

public:
    ~Paragraph();
    void SetStartIndex(UPInt i) { StartIndex = i; }

    bool HasTermNull() const;
    bool HasNewLine() const;

    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetLength() const;
    UPInt GetSize() const { return Text.GetSize(); }

    const ParagraphFormat* GetFormat() const { return pFormat.GetPtr(); }

    void Copy(Allocator* pallocator, const Paragraph& psrcPara, UPInt startSrcIndex, UPInt startDestIndex, UPInt length);
    void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
    void Remove(UPInt startPos, UPInt endPos);
    void AppendTermNull(Allocator* pallocator, const TextFormat* pdefTextFmt);
    void Shrink(UPInt delta);

private:
    TextBuffer          Text;
    Ptr<ParagraphFormat> pFormat;
    TextFormatArrayType FormatInfo;
    UPInt               StartIndex;
    unsigned int        UniqueId;
    unsigned short      ModCounter;
};

class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        ParagraphPtrWrapper() : pPara(0) {}
        ParagraphPtrWrapper(Paragraph* ptr) : pPara(ptr) {}
        ~ParagraphPtrWrapper() { delete pPara; }
        Paragraph* GetPtr() { return pPara; }
        const Paragraph* GetPtr() const { return pPara; }
        Paragraph* operator->() { return pPara; }
        const Paragraph* operator->() const { return pPara; }
        operator Paragraph*() { return pPara; }
        operator const Paragraph*() const { return pPara; }
    };

    typedef ArrayLH<ParagraphPtrWrapper> ParagraphArrayType;
    typedef ParagraphArrayType::Iterator ParagraphsIterator;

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
    UPInt GetLength() const;
    UPInt InsertStyledText(const StyledText& text, UPInt pos, UPInt length);

    void CheckIntegrity() const {}

protected:
    virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt) {}

    void SetMayHaveUrl() { RTFlags |= RTFlags_MayHaveUrl; }
    bool MayHaveUrl() const { return (RTFlags & RTFlags_MayHaveUrl) != 0; }

    ParagraphsIterator GetNearestParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);
    ParagraphsIterator GetParagraphIterator() { return Paragraphs.Begin(); }
    ParagraphsIterator GetParagraphIterator() const { return const_cast<StyledText*>(this)->Paragraphs.Begin(); }

    Allocator* GetAllocator() const;

    Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);
    Paragraph* AppendCopyOfParagraph(const Paragraph& srcPara);
    Paragraph* InsertNewParagraph(ParagraphsIterator& iter, const ParagraphFormat* pdefParaFmt = 0);
    Paragraph* InsertCopyOfParagraph(ParagraphsIterator& iter, const Paragraph& srcPara);

    Paragraph* GetLastParagraph();
    void EnsureTermNull();

protected:
    mutable Ptr<Allocator>       pTextAllocator;
    ParagraphArrayType           Paragraphs;
    Ptr<ParagraphFormat>         pDefaultParagraphFormat;
    Ptr<TextFormat>              pDefaultTextFormat;
    enum
    {
        RTFlags_MayHaveUrl = 0x1,
        RTFlags_NewLine0D  = 0x2
    };
    UByte RTFlags;
};

inline bool Paragraph::HasTermNull() const
{
    UPInt l = Text.GetSize();
    return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0');
}

inline bool Paragraph::HasNewLine() const
{
    UPInt l = Text.GetSize();
    if (l > 0)
    {
        wchar_t c = *Text.GetCharPtrAt(l - 1);
        return (c == '\r' || c == '\n');
    }
    return false;
}

inline UPInt Paragraph::GetLength() const
{
    UPInt len = GetSize();
    if (len > 0 && HasTermNull())
        --len;
    return len;
}

inline void Paragraph::Shrink(UPInt delta)
{
    UPInt len = GetSize();
    delta = Alg::PMin(delta, len);
    Remove(len - delta, len);
}

inline StyledText::ParagraphsIterator StyledText::GetNearestParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
{
    if (Paragraphs.GetSize() > 0)
    {
        UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
        if (i == Paragraphs.GetSize())
            --i;
        ParagraphsIterator it(Paragraphs.Begin() + (int)i);
        if (pindexInParagraph)
        {
            *pindexInParagraph = index - (*it)->GetStartIndex();
        }
        return it;
    }
    return ParagraphsIterator();
}

inline Paragraph* StyledText::GetLastParagraph()
{
    ParagraphsIterator paraIter = Paragraphs.Last();
    if (!paraIter.IsFinished())
    {
        return paraIter->GetPtr();
    }
    return 0;
}

inline void StyledText::EnsureTermNull()
{
    Paragraph* ppara = GetLastParagraph();
    if (!ppara)
        ppara = AppendNewParagraph();
    if (ppara && !ppara->HasNewLine())
    {
        ppara->AppendTermNull(pTextAllocator, pDefaultTextFormat);
    }
}

// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp:891 AppendNewParagraph,
// :912 AppendCopyOfParagraph, :932 InsertNewParagraph, :958 InsertCopyOfParagraph
// (defined in this TU before InsertStyledText, as in the real file; asserts stripped as in shipping)
Paragraph* StyledText::AppendNewParagraph(const ParagraphFormat* pdefParaFmt)
{
    UPInt sz = Paragraphs.GetSize();
    UPInt nextPos = 0;
    if (sz > 0)
    {
        Paragraph* ppara = Paragraphs[sz - 1];
        nextPos = ppara->GetStartIndex() + ppara->GetLength();
    }

    Paragraphs.PushBack(GetAllocator()->AllocateParagraph());

    sz = Paragraphs.GetSize();
    Paragraph* ppara = Paragraphs[sz - 1];
    ppara->SetFormat(pTextAllocator, (pdefParaFmt == 0) ? *pDefaultParagraphFormat : *pdefParaFmt);
    ppara->SetStartIndex(nextPos);
    return ppara;
}

Paragraph* StyledText::AppendCopyOfParagraph(const Paragraph& srcPara)
{
    UPInt sz = Paragraphs.GetSize();
    UPInt nextPos = 0;
    if (sz > 0)
    {
        Paragraph* ppara = Paragraphs[sz - 1];
        nextPos = ppara->GetStartIndex() + ppara->GetLength();
    }

    Paragraphs.PushBack(GetAllocator()->AllocateParagraph(srcPara));

    sz = Paragraphs.GetSize();
    Paragraph* ppara = Paragraphs[sz - 1];
    ppara->SetStartIndex(nextPos);
    return ppara;
}

Paragraph* StyledText::InsertNewParagraph(ParagraphsIterator& iter, const ParagraphFormat* pdefParaFmt)
{
    if (iter.IsFinished())
        return AppendNewParagraph(pdefParaFmt);

    UPInt index = UPInt(iter.GetIndex());
    UPInt nextPos = 0;
    if (index > 0)
    {
        Paragraph* ppara = Paragraphs[index - 1];
        nextPos = ppara->GetStartIndex() + ppara->GetLength();
    }

    Paragraphs.InsertAt(index, GetAllocator()->AllocateParagraph());

    Paragraph* ppara = Paragraphs[index];
    ppara->SetFormat(pTextAllocator, (pdefParaFmt == 0) ? *pDefaultParagraphFormat : *pdefParaFmt);
    ppara->SetStartIndex(nextPos);
    return ppara;
}

Paragraph* StyledText::InsertCopyOfParagraph(ParagraphsIterator& iter, const Paragraph& srcPara)
{
    if (iter.IsFinished())
        return AppendCopyOfParagraph(srcPara);

    UPInt index = UPInt(iter.GetIndex());
    UPInt nextPos = 0;
    if (index > 0)
    {
        Paragraph* ppara = Paragraphs[index - 1];
        nextPos = ppara->GetStartIndex() + ppara->GetLength();
    }

    Paragraphs.InsertAt(index, GetAllocator()->AllocateParagraph(srcPara));

    Paragraph* ppara = Paragraphs[index];
    ppara->SetStartIndex(nextPos);
    return ppara;
}

UPInt StyledText::InsertStyledText(const StyledText& text, UPInt pos, UPInt length)
{
    UPInt textLen = text.GetLength();
    if (length == ~UPInt(0) || length > textLen)
        length = textLen;
    if (length == 0 || text.Paragraphs.GetSize() == 0)
        return 0;
    OnTextInserting(pos, length, "");

    UPInt indexInPara = 0;
    ParagraphsIterator destParaIter = GetNearestParagraphByIndex(pos, &indexInPara);

    if (destParaIter.IsFinished())
    {
        AppendNewParagraph();
        destParaIter = GetParagraphIterator();
        indexInPara = 0;
    }

    UPInt nextParaStartingPos = (!destParaIter.IsFinished()) ? (*destParaIter)->GetStartIndex() : 0;
    if (text.Paragraphs.GetSize() == 1)
    {
        Paragraph* pdestPara = *destParaIter;
        const Paragraph* psrcPara = text.Paragraphs[0];
        pdestPara->Copy(pTextAllocator, *psrcPara, 0, indexInPara, psrcPara->GetLength());
        if (indexInPara == 0)
            pdestPara->SetFormat(pTextAllocator, *psrcPara->GetFormat());

        nextParaStartingPos += pdestPara->GetSize();
        ++destParaIter;
    }
    else
    {
        UPInt remainedLen = length;
        ParagraphsIterator srcParaIter = text.GetParagraphIterator();
        Paragraph* ppara = *destParaIter;
        ParagraphsIterator newParaIter = destParaIter;
        ++newParaIter;
        Paragraph& newPara = *InsertNewParagraph(newParaIter, ppara->GetFormat());

        newPara.Copy(pTextAllocator, *ppara, indexInPara, 0, ppara->GetSize() - indexInPara);

        UPInt remLen = ppara->GetSize();
        remLen -= indexInPara;

        Paragraph* psrcPara = *srcParaIter;
        ppara->Copy(pTextAllocator, *psrcPara, 0, indexInPara, psrcPara->GetLength());
        remainedLen -= psrcPara->GetLength();
        if (indexInPara == 0)
        {
            ppara->SetFormat(pTextAllocator, *psrcPara->GetFormat());
        }

        if (remLen > 0)
        {
            ppara->Shrink(remLen);
        }
        nextParaStartingPos += ppara->GetLength();

        ++destParaIter;
        ++srcParaIter;
        for (; !srcParaIter.IsFinished() && remainedLen > 0; ++srcParaIter, ++destParaIter)
        {
            const Paragraph* psrcPara = *srcParaIter;
            UPInt lenInPara = psrcPara->GetLength();

            if (lenInPara > remainedLen || (lenInPara == remainedLen && !psrcPara->HasNewLine()))
            {
                newPara.Copy(pTextAllocator, *psrcPara, 0, 0, lenInPara);
                newPara.SetFormat(pTextAllocator, *psrcPara->GetFormat());
                break;
            }
            InsertCopyOfParagraph(destParaIter, *psrcPara);
            remainedLen -= lenInPara;
            nextParaStartingPos += lenInPara;
        }
        newPara.SetStartIndex(nextParaStartingPos);
        nextParaStartingPos += newPara.GetLength();
        ++destParaIter;
    }

    for (; !destParaIter.IsFinished(); ++destParaIter)
    {
        Paragraph* ppara = *destParaIter;
        if (ppara->GetStartIndex() == nextParaStartingPos)
            break;
        ppara->SetStartIndex(nextParaStartingPos);
        nextParaStartingPos += ppara->GetSize();
    }
    EnsureTermNull();
    if (text.MayHaveUrl())
        SetMayHaveUrl();
    CheckIntegrity();
    return length;
}

}
}
}
}   // namespace f4m_14227e610

// @f4 0x14227ec90
namespace f4m_14227ec90 {
// src: PC_PDB_2019 0x14227ec90

namespace Scaleform
{
struct ArrayDefaultPolicy
{
};

template <typename T>
class Ptr
{
public:
    T* pObject;
};

namespace Render
{
namespace Text
{
class TextFormat
{
};
}
}

template <typename T>
class RangeData
{
};

template <typename T, class Policy>
class ArrayBase
{
public:
    T* pData;
    unsigned __int64 Size;
};

template <typename T, int N, class Policy>
class ArrayLH : public ArrayBase<T, Policy>
{
};

template <typename T, class Array>
class RangeDataArray : public Array
{
public:
    class Iterator
    {
    public:
        bool IsFinished() const { return Index < 0 || (unsigned __int64)Index >= pArray->Size; }

    private:
        RangeDataArray* pArray;
        __int64 Index;
    };
};

template class RangeDataArray<Ptr<Render::Text::TextFormat>,
                              ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >;
}
}   // namespace f4m_14227ec90

// @f4 0x14227ecb0
namespace f4m_14227ecb0 {
// src: PC_PDB_2019 0x14227ecb0

namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class StyledText
			{
			public:
				class ParagraphPtrWrapper
				{
				};
			};
		}
	}

	template <class T>
	class ConstructorMov
	{
	public:
		static bool IsMovable();
	};
}

template <class T>
bool Scaleform::ConstructorMov<T>::IsMovable()
{
	return true;
}

template bool Scaleform::ConstructorMov<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper>::IsMovable();
}   // namespace f4m_14227ecb0

// @f4 0x14227ecc0
namespace f4m_14227ecc0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14227ecc0()
{
    return true;
}
}   // namespace f4m_14227ecc0

// @f4 0x14227ecd0
namespace f4m_14227ecd0 {
struct UnkObject_14227ecd0 {
    uint8_t unk00[0x40];
    uint8_t flags;                  
};

uint32_t FUN_14227ecd0(const UnkObject_14227ecd0* obj)
{
    return (obj->flags >> 1) & 1;
}
}   // namespace f4m_14227ecd0

// @f4 0x14227ece0
namespace f4m_14227ece0 {
struct Object;

struct Result
{
    Object* object;
    uint64_t count;
};

struct Object
{
    uint8_t unknown000[8];
    uint64_t count;
    Result FUN_14227ece0();
};

Result Object::FUN_14227ece0()
{
    Result result;
    uint64_t count = this->count;
    result.object = this;
    result.count = count - 1;
    return result;
}
}   // namespace f4m_14227ece0

// @f4 0x14227ed00
namespace f4m_14227ed00 {
int64_t * FUN_14227ed00(int64_t argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 8);
  *argument2 = argument1;
  argument2[1] = value1 + -1;
  return argument2;
}
}   // namespace f4m_14227ed00

// @f4 0x14227ed20
namespace f4m_14227ed20 {
// src: PC_PDB_2019 0x14227ed20

namespace Scaleform
{
    // A half-open range of indices: the first index and the number of entries.
    struct Range
    {
        __int64 LastIndex() const;

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PC_PDB_2019 0x14227ed20
    __int64 Range::LastIndex() const
    {
        return Index + Length - 1;
    }
}
}   // namespace f4m_14227ed20

// @f4 0x14227ed30
namespace f4m_14227ed30 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    namespace Render
    {
        namespace Text
        {
            class Paragraph
            {
            public:
                uint8_t unknown000[0x8];
                uint64_t unknown008;
                uint8_t unknown010[0x28];
                uint64_t unknown038;
            };
        }
    }
}

int FUN_14227ed30(const Scaleform::Render::Text::Paragraph* paragraph, unsigned __int64 index)
{
    uint64_t start = paragraph->unknown038;
    int cmp;
    if (index >= start && index < start + paragraph->unknown008)
        cmp = 0;
    else
        cmp = (int)(start - index);
    return cmp < 0;
}
}   // namespace f4m_14227ed30

// @f4 0x14227ed70
namespace f4m_14227ed70 {
// src: PC_PDB_2019 0x14227ed70
long long FUN_14227ed70(void* self, long long amount) {
    long long room = *(long long*)((char*)self + 8);
    if (amount > room) amount = room;
    *(long long*)self += amount;
    *(long long*)((char*)self + 8) = room - amount;
    return *(long long*)self;
}
}   // namespace f4m_14227ed70

// @f4 0x14227ed90
namespace f4m_14227ed90 {
// src: PC_PDB_2019 0x14227ed90

namespace Scaleform
{
    // A half-open range of indices: the first index and the number of entries.
    struct Range
    {
        __int64 MoveRange(__int64 delta);

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PC_PDB_2019 0x14227ed90
    __int64 Range::MoveRange(__int64 delta)
    {
        Index += delta;
        return Index;
    }
}
}   // namespace f4m_14227ed90

// @f4 0x14227eda0
namespace f4m_14227eda0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};


int FUN_14227eda0(Object* apArg1)
{
    return ((apArg1->m40 & 2) != 0 ? 0xd : 0xa);
}
}   // namespace f4m_14227eda0

// @f4 0x14227edc0
namespace f4m_14227edc0 {
namespace Scaleform {

class Range
{
public:
    __int64 FUN_14227edc0() const;

    __int64          Index;
    unsigned __int64 Length;
};

// src: PC_PDB_2019 0x14227edc0
// Range::NextIndex: the first index past the end of the range.
__int64 Range::FUN_14227edc0() const
{
    return Index + Length;
}

}
}   // namespace f4m_14227edc0

// @f4 0x14227edd0
namespace f4m_14227edd0 {
// Empty stub: returns immediately without touching any state.
void FUN_14227edd0() {
}
}   // namespace f4m_14227edd0

// @f4 0x14227ede0
namespace f4m_14227ede0 {
// Empty stub: returns immediately without touching any state.
void FUN_14227ede0() {
}
}   // namespace f4m_14227ede0

// @f4 0x14227edf0
namespace f4m_14227edf0 {
// Empty stub: returns immediately without touching any state.
void FUN_14227edf0() {
}
}   // namespace f4m_14227edf0

// @f4 0x14227ee00
namespace f4m_14227ee00 {
// Empty stub: returns immediately without touching any state.
void FUN_14227ee00() {
}
}   // namespace f4m_14227ee00

// @f4 0x14227ee10
namespace f4m_14227ee10 {
// Empty stub: returns immediately without touching any state.
void FUN_14227ee10() {
}
}   // namespace f4m_14227ee10

// @f4 0x14227ee20
namespace f4m_14227ee20 {
// Empty stub: returns immediately without touching any state.
void FUN_14227ee20() {
}
}   // namespace f4m_14227ee20

// @f4 0x14227ee30
namespace f4m_14227ee30 {
extern void FUN_14227fe00(uint64_t, uint64_t, uint64_t);

void FUN_14227ee30(int64_t *argument1,uint64_t *argument2)
{
  uint64_t *value1;

  FUN_14227fe00((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (uint64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (uint64_t *)0x0) {
    *value1 = *argument2;
    *argument2 = 0;
  }
  return;
}
}   // namespace f4m_14227ee30

// @f4 0x14227ee80
namespace f4m_14227ee80 {
extern void FUN_14227fe00(uint64_t, uint64_t, uint64_t);

void FUN_14227ee80(int64_t *argument1,uint64_t *argument2)
{
  uint64_t *value1;

  FUN_14227fe00((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (uint64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (uint64_t *)0x0) {
    *value1 = *argument2;
    *argument2 = 0;
  }
  return;
}
}   // namespace f4m_14227ee80

// @f4 0x14227ef00
namespace f4m_14227ef00 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226e9b0(void);

void FUN_14227ef00(int64_t argument1)
{
  int *value1;

  value1 = (int *)(argument1 + 8);
  *value1 = *value1 + -1;
  if (*value1 == 0) {
    FUN_14226e9b0();
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1));
    return;
  }
  return;
}
}   // namespace f4m_14227ef00

// @f4 0x14227ef30
namespace f4m_14227ef30 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226ea00(void);

void FUN_14227ef30(int64_t argument1)
{
  int *value1;

  value1 = (int *)(argument1 + 8);
  *value1 = *value1 + -1;
  if (*value1 == 0) {
    FUN_14226ea00();
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1));
    return;
  }
  return;
}
}   // namespace f4m_14227ef30

// @f4 0x14227efb0
namespace f4m_14227efb0 {
struct TextOperation_14227efb0
{
    uint64_t unk00;              
};

struct TextBuffer_14227efb0
{
    uint16_t* text;              
    size_t length;               
    uint64_t unk10;              
    uint64_t unk18;              
    TextOperation_14227efb0 operation;  
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint32_t unk40;              
    uint16_t revision;           
};

extern "C" void FUN_14227f640(TextOperation_14227efb0* operation, size_t index, size_t count);
extern "C" void FUN_142280b50(TextBuffer_14227efb0* buffer);
extern "C" void FUN_142936d6e(void* dest, const void* src, size_t count);

void FUN_14227efb0(TextBuffer_14227efb0* buffer, size_t index, size_t count)
{
    size_t removeCount = count;
    if (count == (size_t)-1)
        removeCount |= count;
    else
    {
        removeCount = count - index;
        if (removeCount == 0)
            return;
    }

    size_t length = buffer->length;
    if (index < length)
    {
        size_t end = index + removeCount;
        if (end >= length)
            buffer->length = index;
        else
        {
            uint16_t* text = buffer->text;
            FUN_142936d6e(text + index, text + end, (length - removeCount - index) * 2);
            buffer->length -= removeCount;
        }
    }

    FUN_14227f640(&buffer->operation, index, removeCount);
    FUN_142280b50(buffer);
    ++buffer->revision;
}
}   // namespace f4m_14227efb0
