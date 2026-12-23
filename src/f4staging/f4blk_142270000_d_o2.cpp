// src/f4staging/f4blk_142270000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x14227d320
namespace f4m_14227d320 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class WStringBuffer
    {
    public:
        bool Resize(UPInt size);
        wchar_t* GetBuffer() const { return pText; }

        wchar_t* pText;
        UPInt Length;
        UPInt Reserved;
    };

    namespace Alg
    {
        template <class Array, class Value, class Less>
        UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
        {
            SPInt first = (SPInt)start;
            SPInt len = (SPInt)(end - start);
            SPInt half;
            SPInt middle;
            while (len > 0)
            {
                half = len >> 1;
                middle = first + half;
                if (less(arr[middle], val))
                {
                    first = middle + 1;
                    len = len - half - 1;
                }
                else
                    len = half;
            }
            return (UPInt)first;
        }

        template <class Array, class Value, class Less>
        UPInt LowerBound(const Array& arr, const Value& val, Less less)
        {
            return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
        }
    }

    template <class T>
    class ArrayLH
    {
    public:
        typedef ArrayLH<T> SelfType;

        class Iterator
        {
        public:
            Iterator() : pArray(0), CurIndex(-1) {}
            Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

            T& operator*() const { return (*pArray)[CurIndex]; }
            T* operator->() const { return &(*pArray)[CurIndex]; }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }
        Iterator Begin() { return Iterator(this); }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    namespace Render
    {
        namespace Text
        {
            class TextFormat;
            class ParagraphFormat;

            class Paragraph
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* ToWStr() const { return pText; }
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

                const wchar_t* GetText() const { return Text.ToWStr(); }
                UPInt GetSize() const { return Text.GetSize(); }
                UPInt GetStartIndex() const { return StartIndex; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    UPInt len = Text.GetSize();
                    if (HasTermNull())
                        --len;
                    return len;
                }

                TextFormat* GetTextFormatPtr(UPInt pos) const;
                ParagraphFormat* GetFormat() const { return pFormat; }

                TextBuffer Text;
                ParagraphFormat* pFormat;
                void* unk20;
                void* unk28;
                void* unk30;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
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
                struct ParagraphPtrWrapper
                {
                    Paragraph* operator->() const { return pPara; }
                    Paragraph& operator*() const { return *pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

                struct ParagraphComparator
                {
                    static int Compare(const ParagraphPtrWrapper& p, UPInt index)
                    {
                        const Paragraph* ppara = p.operator->();
                        UPInt startIndex = ppara->GetStartIndex();
                        if (index >= startIndex && index < startIndex + ppara->GetSize())
                            return 0;
                        return int(startIndex - index);
                    }
                    static bool Less(const ParagraphPtrWrapper& p, UPInt index) { return Compare(p, index) < 0; }
                };

                UPInt GetLength() const;

                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
                {
                    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
                    {
                        ParagraphsIterator it = Paragraphs.Begin() + (int)i;
                        if (pindexInParagraph)
                            *pindexInParagraph = index - (*it)->GetStartIndex();
                        return it;
                    }
                    return ParagraphsIterator();
                }
                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph) const
                {
                    return const_cast<StyledText*>(this)->GetParagraphByIndex(index, pindexInParagraph);
                }

                bool GetTextAndParagraphFormat(const TextFormat** ppdestTextFmt, const ParagraphFormat** ppdestParaFmt, UPInt index);
                const ParagraphFormat* GetDefaultParagraphFormat() const { return pDefaultParagraphFormat; }
                const TextFormat* GetDefaultTextFormat() const { return pDefaultTextFormat; }

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                ParagraphFormat* pDefaultParagraphFormat;
                TextFormat* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227d320
            bool StyledText::GetTextAndParagraphFormat(const TextFormat** ppdestTextFmt, const ParagraphFormat** ppdestParaFmt, UPInt index)
            {
                UPInt indexInPara;
                ParagraphsIterator paraIter = GetParagraphByIndex(index, &indexInPara);
                const TextFormat* ptextfmt = 0;
                const ParagraphFormat* pparafmt = 0;
                bool rv = false;
                if (!paraIter.IsFinished())
                {
                    Paragraph* ppara = paraIter->operator->();
                    ptextfmt = ppara->GetTextFormatPtr(indexInPara);
                    pparafmt = ppara->GetFormat();
                    rv = true;
                }
                if (!ptextfmt)
                    ptextfmt = GetDefaultTextFormat();
                if (!pparafmt)
                    pparafmt = GetDefaultParagraphFormat();
                if (ppdestTextFmt)
                    *ppdestTextFmt = ptextfmt;
                if (ppdestParaFmt)
                    *ppdestParaFmt = pparafmt;
                return rv;
            }
        }
    }
}
}   // namespace f4m_14227d320

// @f4 0x14227d8f0
namespace f4m_14227d8f0 {
// src: PC_PDB_2019 0x14227d8f0

extern "C" void* FUN_142936d6e(void* pDest, const void* pSrc, unsigned long long auiCount);

namespace Scaleform
{
    namespace Render
    {
        namespace Text
        {
            class TextFormat
            {
            public:
                void AddRef()
                {
                    ++RefCount;
                }

                unsigned int Padding[2];
                long RefCount;
            };
        }
    }

    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }

        Ptr& operator=(const Ptr& src);

        T* pObject;
    };

    class Range
    {
    public:
        Range() : Start(0), End(0) {}
        Range(unsigned long long auiStart, unsigned long long auiEnd) : Start(auiStart), End(auiEnd) {}

        unsigned long long Start;
        unsigned long long End;
    };

    template <class T>
    class RangeData : public Range
    {
    public:
        RangeData()
        {
        }

        RangeData(const RangeData& src) : Range(src.Start, src.End), Data(src.Data)
        {
        }

        T Data;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        unsigned long long GetCapacity() const
        {
            return Capacity;
        }

        unsigned long long Capacity;
    };

    template <class T, int kStaticCount>
    struct AllocatorLH
    {
        typedef T ValueType;

        static void Construct(T* pAddress, const T& aValue)
        {
            new (pAddress) T(aValue);
        }

        static void ConstructArray(unsigned long long auiCount, T* pAddress)
        {
            for (; auiCount; --auiCount, ++pAddress)
                new (pAddress) T;
        }

        static void CopyArrayBackward(T* pDest, const T* pSource, unsigned long long auiCount)
        {
            FUN_142936d6e(pDest, pSource, auiCount * sizeof(T));
        }
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;
        typedef Allocator AllocatorType;
        typedef SizePolicy SizePolicyType;

        void ResizeNoConstruct(const void* pHeapAddr, unsigned long long auiNewSize);

        ValueType* Data;
        unsigned long long Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef T ValueType;
        typedef Allocator AllocatorType;
        typedef SizePolicy SizePolicyType;
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        void Resize(unsigned long long auiNewSize)
        {
            unsigned long long oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, auiNewSize);
            if (auiNewSize > oldSize)
                Allocator::ConstructArray(auiNewSize - oldSize, this->Data + oldSize);
        }
    };

    template <class Data>
    class ArrayBase
    {
    public:
        typedef typename Data::ValueType ValueType;
        typedef typename Data::AllocatorType AllocatorType;

        void InsertAt(unsigned long long index, ValueType const& val);

    protected:
        Data Data;
    };
}

void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, Scaleform::AllocatorLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2>, Scaleform::ArrayDefaultPolicy> >::InsertAt(unsigned long long index, Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> > const& val)
{
    Data.Resize(Data.Size + 1);

    if (index < Data.Size - 1)
        AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);

    AllocatorType::Construct(Data.Data + index, val);
}
}   // namespace f4m_14227d8f0

// @f4 0x14227d9e0
namespace f4m_14227d9e0 {
void* FUN_142936d6e(void* dst, const void* src, size_t count);   // memmove (statically linked)

namespace Scaleform {
struct ArrayDefaultPolicy {
};
template <class T, int SID>
struct AllocatorLH {
    static void Construct(T* p) { ::new (p) T(); }
    static void Construct(T* p, const T& src) { ::new (p) T(src); }
    static void ConstructArray(T* p, size_t count) {
        for (size_t i = 0; i < count; ++i, ++p)
            Construct(p);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    T* Data;          // 00
    size_t Size;      // 08
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(size_t newSize) {
        size_t oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};

template <class ArrayDataT>
class ArrayBase {
public:
    typedef typename ArrayDataT::ValueType ValueType;
    void InsertAt(size_t index, const ValueType& val);
    ArrayDataT Data;
};

namespace Render { namespace Text {
class Paragraph;
class StyledText {
public:
    class ParagraphPtrWrapper {
    public:
        ParagraphPtrWrapper() : pPara(0) {}
        ParagraphPtrWrapper(const ParagraphPtrWrapper& o) : pPara(o.pPara) { const_cast<ParagraphPtrWrapper&>(o).pPara = 0; }
        Paragraph* pPara;
    };
};
}}
}

typedef Scaleform::Render::Text::StyledText::ParagraphPtrWrapper ParaPtr;
typedef Scaleform::AllocatorLH<ParaPtr, 2> ParaAllocator;

namespace Scaleform {
template <>
struct ArrayData<ParaPtr, ParaAllocator, ArrayDefaultPolicy> : ArrayDataBase<ParaPtr, ParaAllocator, ArrayDefaultPolicy> {
    typedef ParaPtr ValueType;
    void Resize(size_t newSize) {
        size_t oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            ParaAllocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
}

typedef Scaleform::ArrayData<ParaPtr, ParaAllocator, Scaleform::ArrayDefaultPolicy> ParaArrayData;

// src: PC_PDB_2019 0x14227d9e0
template <>
void Scaleform::ArrayBase<ParaArrayData>::InsertAt(size_t index, const ParaPtr& val) {
    Data.Resize(Data.Size + 1);
    if (index < Data.Size - 1)
        FUN_142936d6e(Data.Data + index + 1, Data.Data + index, (Data.Size - 1 - index) * sizeof(ParaPtr));
    ParaAllocator::Construct(Data.Data + index, val);
}
}   // namespace f4m_14227d9e0

// @f4 0x14227dd40
namespace f4m_14227dd40 {
struct TextBuffer_14227efb0;

struct StringTable_14227dd40
{
    uint8_t unk00[0x20];       
    uint8_t unk20[0x24];       
    uint16_t count;            
};

wchar_t* FUN_14227a350(void* table, void* context, const wchar_t* name, int64_t length);
void FUN_14227a620(void* entries, const wchar_t* name, int64_t length);
extern "C" void FUN_142280b50(TextBuffer_14227efb0*);

void FUN_14227dd40(StringTable_14227dd40* table, void* context, const wchar_t* text, const wchar_t* name, int64_t length)
{
    if (length == 0)
        return;

    if (length == -1)
    {
        int64_t index = 0;
        while (text[index] != 0)
            ++index;
        length = index;
    }

    if (length == 0)
        return;

    wchar_t* buffer = FUN_14227a350(table, context, name, length);
    FUN_14227a620(table->unk20, name, length);
    ++table->count;

    if (buffer != 0)
    {
        memcpy(buffer, text, (size_t)(length * 2));
        FUN_142280b50(reinterpret_cast<TextBuffer_14227efb0*>(table));
        ++table->count;
    }
}
}   // namespace f4m_14227dd40

// @f4 0x14227de00
namespace f4m_14227de00 {
// src: PC_PDB_2019 0x14227de00

namespace Scaleform {

template<class T> class Ptr { public: T* pObject; };
template<class T> class RangeData {
public:
    unsigned __int64 StartIndex;
    unsigned __int64 Length;
    T Value;
};
struct ArrayDefaultPolicy {};
template<class T, unsigned N, class P> class ArrayLH {};
template<class T, class A> class RangeDataArray {
    unsigned char storage[24];
public:
    void ExpandRange(long long, unsigned __int64);
    void SetRange(RangeData<T> const&);
};

namespace Render { namespace Text {

class Allocator;

class TextFormat {
public:
    Allocator* pAllocator;
    unsigned int RefCount;
    unsigned char pad10[32];
    void* pImageDesc;
    void* pFontHandle;
    unsigned long ColorV;
    short LetterSpacing;
    unsigned short FontSize;
    unsigned char FormatFlags;
    unsigned short PresentMask;
    ~TextFormat();
};

class Paragraph {
    class TextBuffer {
    public:
        wchar_t* pText;
        unsigned __int64 Size;
        unsigned __int64 Allocated;
        wchar_t* CreatePosition(Allocator*, unsigned __int64, unsigned __int64);
    };
    TextBuffer Text;
    void* pFormat;
    RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> >, 2, ArrayDefaultPolicy> > FormatInfo;
    unsigned __int64 StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;
public:
    void SetTermNullFormat();
    void InsertString(Allocator*, wchar_t const*, unsigned __int64, unsigned __int64, TextFormat const*);
};

extern "C" void* const DAT_146577eb0;

void Paragraph::InsertString(Allocator* pallocator, wchar_t const* pstr,
                             unsigned __int64 pos, unsigned __int64 length,
                             TextFormat const* pnewFmt)
{
    if (length == 0)
        return;

    if (length == (unsigned __int64)-1)
    {
        unsigned __int64 len = 0;
        while (pstr[len])
            ++len;
        length = len;
    }

    if (length == 0)
        return;

    wchar_t* p = Text.CreatePosition(pallocator, pos, length);
    FormatInfo.ExpandRange((long long)pos, length);
    ++ModCounter;
    if (p == 0)
        return;

    memcpy(p, pstr, length + length);
    if (pnewFmt)
    {
        ++((TextFormat*)pnewFmt)->RefCount;
        ++((TextFormat*)pnewFmt)->RefCount;
        RangeData<Ptr<TextFormat> > range;
        range.StartIndex = pos;
        range.Length = length;
        range.Value.pObject = (TextFormat*)pnewFmt;
        FormatInfo.SetRange(range);

        TextFormat* pRangeFmt = range.Value.pObject;
        if (pRangeFmt != 0)
        {
            if (--pRangeFmt->RefCount == 0)
            {
                pRangeFmt->~TextFormat();
                void* alloc = DAT_146577eb0;
                void** vtable = *(void***)alloc;
                ((void (*)(void*, void*))vtable[0xc])(alloc, pRangeFmt);
            }
        }
        if (--((TextFormat*)pnewFmt)->RefCount == 0)
        {
            ((TextFormat*)pnewFmt)->~TextFormat();
            void* alloc = DAT_146577eb0;
            void** vtable = *(void***)alloc;
            ((void (*)(void*, void*))vtable[0xc])(alloc, (TextFormat*)pnewFmt);
        }
    }
    SetTermNullFormat();
    ++ModCounter;
}

} // Text
} // Render
} // Scaleform
}   // namespace f4m_14227de00

// @f4 0x14227df20
namespace f4m_14227df20 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template<class T>
    struct ArrayLHStandIn
    {
        T*    Data;
        UPInt Size;
        UPInt Capacity;
    };

    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    namespace Render { namespace Text
    {
        class Allocator;
        class TextFormat;
        class ParagraphFormat;

        class StyledText : public RefCountNTSImplCore
        {
        public:
            enum NewLinePolicy
            {
                NLP_ReplaceCRLF,
                NLP_IgnoreCRLF,
                NLP_CompressCRLF
            };

            class ParagraphPtrWrapper;

            UPInt InsertString(const wchar_t* pstr, UPInt pos, UPInt length, NewLinePolicy newLinePolicy);
            UPInt InsertString(const wchar_t* pstr, UPInt pos, UPInt length, NewLinePolicy newLinePolicy,
                               const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);

            Ptr<Allocator>                      pTextAllocator;
            ArrayLHStandIn<ParagraphPtrWrapper> Paragraphs;
            Ptr<ParagraphFormat>                pDefaultParagraphFormat;
            Ptr<TextFormat>                     pDefaultTextFormat;
            uint8_t                             RTFlags;
        };

        // Inserts with the default text and paragraph formats.
        // src: PC_PDB_2019 0x14227df20
        UPInt StyledText::InsertString(const wchar_t* pstr, UPInt pos, UPInt length, NewLinePolicy newLinePolicy)
        {
            return InsertString(pstr, pos, length, newLinePolicy, pDefaultTextFormat.GetPtr(), pDefaultParagraphFormat.GetPtr());
        }
    } }
}
}   // namespace f4m_14227df20
