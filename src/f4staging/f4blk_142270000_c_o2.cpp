// src/f4staging/f4blk_142270000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14227c720
namespace f4m_14227c720 {
namespace Scaleform
{
namespace Render
{
namespace Text
{
class Paragraph
{
public:
    class StyledTextRun
    {
    public:
        StyledTextRun() : m_a(0), m_b(0), m_c(0), m_d(0)
        {
        }

        unsigned __int64 m_a;                               // +0x00
        unsigned __int64 m_b;                               // +0x08
        unsigned __int64 m_c;                               // +0x10
        unsigned __int64 m_d;                               // +0x18
    };

    class RangeDataArrayConstIterator
    {
    public:
        explicit RangeDataArrayConstIterator(void const* pArray) : m_pArray(pArray), m_uiIndex(0)
        {
        }

        void const* m_pArray;                               // +0x00
        unsigned __int64 m_uiIndex;                         // +0x08
    };

    class FormatRunIterator
    {
    public:
        explicit FormatRunIterator(Paragraph const& rParagraph)
            : PlaceHolder()
            , pFormatInfo(rParagraph.FormatInfo)
            , FormatIterator(rParagraph.FormatInfo)
            , pText(rParagraph.m_pad_0000)
            , CurTextIndex(0)
        {
        }

        StyledTextRun PlaceHolder;                          // +0x00
        void const* pFormatInfo;                            // +0x20
        RangeDataArrayConstIterator FormatIterator;         // +0x28
        void const* pText;                                  // +0x38
        unsigned __int64 CurTextIndex;                      // +0x40
    };

    FormatRunIterator GetIterator() const;

    unsigned char m_pad_0000[0x20];                         // +0x00 Text + pFormat
    unsigned char FormatInfo[0x18];                         // +0x20
};
}
}
}

// src: PC_PDB_2019 0x14227c720
Scaleform::Render::Text::Paragraph::FormatRunIterator Scaleform::Render::Text::Paragraph::GetIterator() const
{
    return FormatRunIterator(*this);
}
}   // namespace f4m_14227c720

// @f4 0x14227c750
namespace f4m_14227c750 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1422764a0(void*, void*, Object*, void*);

void* FUN_14227c750(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1422764a0(apArg2, &apArg1->m20, apArg1, apArg3);
    return apArg2;
}
}   // namespace f4m_14227c750

// @f4 0x14227c780
namespace f4m_14227c780 {
// src: PC_PDB_2019 0x14227c780 (declaration types; members are read and written at byte offsets)

uint64_t FUN_14227a700(uint8_t*, int64_t);

uint8_t* FUN_14227c780(uint8_t* self, uint8_t* a1, int64_t a2)
{
    uint64_t r0;
    r0 = FUN_14227a700(self, a2);
    *(uint64_t*)(a1) = (uint64_t)self;
    *(uint64_t*)(a1 + 0x8) = (uint64_t)0;
    if (((int64_t)r0 >= (int64_t)0)) {
        if ((r0 >= *(uint64_t*)(self + 0x8))) {
            *(uint64_t*)(a1 + 0x8) = (*(uint64_t*)(self + 0x8) - (uint64_t)1);
            return a1;
        } else {
            *(uint64_t*)(a1 + 0x8) = r0;
            return a1;
        }
    } else {
        *(uint64_t*)(a1 + 0x8) = (uint64_t)0;
        return a1;
    }
}
}   // namespace f4m_14227c780

// @f4 0x14227c7e0
namespace f4m_14227c7e0 {
// src: PC_PDB_2019 0x14227c7e0 (declaration types; members are read and written at byte offsets)

uint64_t FUN_14227a700(uint8_t*, int64_t);

uint8_t* FUN_14227c7e0(uint8_t* self, uint8_t* a1, int64_t a2)
{
    uint64_t r0;
    r0 = FUN_14227a700(self, a2);
    *(uint64_t*)(a1) = (uint64_t)self;
    *(uint64_t*)(a1 + 0x8) = (uint64_t)0;
    if (((int64_t)r0 >= (int64_t)0)) {
        if ((r0 >= *(uint64_t*)(self + 0x8))) {
            *(uint64_t*)(a1 + 0x8) = (*(uint64_t*)(self + 0x8) - (uint64_t)1);
            return a1;
        } else {
            *(uint64_t*)(a1 + 0x8) = r0;
            return a1;
        }
    } else {
        *(uint64_t*)(a1 + 0x8) = (uint64_t)0;
        return a1;
    }
}
}   // namespace f4m_14227c7e0

// @f4 0x14227c840
namespace f4m_14227c840 {
struct FUN_14227c840_Entry
{
    uint64_t value;
};

struct FUN_14227c840_Array
{
    FUN_14227c840_Entry* entries;
    int64_t count;
};

struct FUN_14227c840_Object
{
    uint8_t unknown000[0x18];
    FUN_14227c840_Array array;
};

uint64_t FUN_14227c840(FUN_14227c840_Object* object)
{
    int64_t index = object->array.count - 1;
    FUN_14227c840_Array* array = &object->array;
    if (array != nullptr && index >= 0 && index < (int32_t)array->count)
        return array->entries[index].value;
    return 0;
}
}   // namespace f4m_14227c840

// @f4 0x14227c870
namespace f4m_14227c870 {
struct FUN_14227c840_Entry
{
    uint64_t value;
};

struct FUN_14227c840_Array
{
    FUN_14227c840_Entry* entries;
    int64_t count;
};

struct FUN_14227c840_Object
{
    uint8_t unknown000[0x18];
    FUN_14227c840_Array array;
};

uint64_t FUN_14227c870(FUN_14227c840_Object* object)
{
    int64_t index = object->array.count - 1;
    FUN_14227c840_Array* array = &object->array;
    if (array != nullptr && index >= 0 && index < (int32_t)array->count)
        return array->entries[index].value;
    return 0;
}
}   // namespace f4m_14227c870

// @f4 0x14227c8a0
namespace f4m_14227c8a0 {
// src: PC_PDB_2019 0x14227c8a0 Scaleform::Render::Text::Paragraph::GetLength (Text_StyledText.obj)
// Q14: hand-shaped from library claim L0724 (flipped compound return); the true arm re-reads Size,
// which gives the game's separate decrement instead of reusing len - 1.
struct TextBuffer
{
    wchar_t* pText;
    uint64_t Size;

    const wchar_t* GetCharPtrAt(uint64_t pos) const
    {
        if (!pText || pos >= Size)
            return 0;
        return &pText[pos];
    }
};

uint64_t FUN_14227c8a0(const TextBuffer* self)
{
    uint64_t len = self->Size;
    if (len && *self->GetCharPtrAt(len - 1) == 0)
        return self->Size - 1;
    return len;
}
}   // namespace f4m_14227c8a0

// @f4 0x14227c8d0
namespace f4m_14227c8d0 {
namespace Scaleform { namespace Render { namespace Text {
class Paragraph {
public:
    struct TextBuffer {
        const wchar_t* GetCharPtrAt(size_t pos) const { return (pText && pos < Size) ? pText + pos : 0; }
        size_t GetSize() const { return Size; }
        wchar_t* pText;   // 00
        size_t Size;      // 08
    };
    size_t GetLength() const {
        size_t len = Text.GetSize();
        if (HasTermNull())
            --len;
        return len;
    }
    bool HasTermNull() const {
        size_t sz = Text.GetSize();
        return sz > 0 && *Text.GetCharPtrAt(sz - 1) == 0;
    }
    TextBuffer Text;
};
template <class T>
struct ArrayLHView {
    struct ConstIterator {
        ConstIterator(const ArrayLHView* p, intptr_t i) : pArray(p), CurIndex(i) {}
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->Size; }
        void operator++() {
            if (pArray) {
                if (CurIndex < (intptr_t)pArray->Size)
                    ++CurIndex;
            }
        }
        const T& operator*() const { return pArray->Data[CurIndex]; }
        const ArrayLHView* pArray;
        intptr_t CurIndex;
    };
    ConstIterator Begin() const { return ConstIterator(this, 0); }
    T* Data;
    size_t Size;
    size_t Capacity;
};
class StyledText {
public:
    size_t GetLength() const;
    uint64_t unk00, unk08, unk10;
    ArrayLHView<Paragraph*> Paragraphs;   // 18
};
}}}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x14227c8d0
size_t StyledText::GetLength() const {
    size_t length = 0;
    ArrayLHView<Paragraph*>::ConstIterator it = Paragraphs.Begin();
    for (; !it.IsFinished(); ++it) {
        const Paragraph* ppara = *it;
        length += ppara->GetLength();
    }
    return length;
}
}   // namespace f4m_14227c8d0

// @f4 0x14227c940
namespace f4m_14227c940 {
namespace Scaleform {
namespace Render {
namespace Text {

struct Paragraph
{
    struct TextBuffer
    {
        wchar_t* pText;
        unsigned __int64 Size;
        unsigned __int64 Allocated;

        unsigned __int64 GetLength() const;
    };
};

// src: PC_PDB_2019 0x14227c940
unsigned __int64 Paragraph::TextBuffer::GetLength() const
{
    int n = (int)Size;
    if (n > 0 && pText[n - 1] == 0)
        return Size - 1;
    return Size;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14227c940

// @f4 0x14227c970
namespace f4m_14227c970 {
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

                TextBuffer Text;
                void* pFormat;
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

                void GetText(WStringBuffer* pBuffer, UPInt startPos, UPInt endPos) const;
                ParagraphsIterator GetNearestParagraphByIndex(UPInt index, UPInt* pindexInParagraph);

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227c970
            StyledText::ParagraphsIterator StyledText::GetNearestParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
            {
                UPInt size = Paragraphs.GetSize();
                if (size > 0)
                {
                    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                    if (i == size)
                        --i;
                    ParagraphsIterator it = Paragraphs.Begin() + (int)i;
                    if (pindexInParagraph)
                        *pindexInParagraph = index - (*it)->GetStartIndex();
                    return it;
                }
                return ParagraphsIterator();
            }
        }
    }
}
}   // namespace f4m_14227c970

// @f4 0x14227ca50
namespace f4m_14227ca50 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp, StyledText::GetParagraphByIndex
// src: PC_PDB_2019 0x14227ca50
namespace Scaleform {

typedef unsigned long long UPInt;
typedef long long           SPInt;

namespace Alg {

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

namespace Render {
namespace Text {

class Paragraph
{
public:
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetSize() const       { return Text.Size; }

private:
    struct TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    } Text;
    char pad1[32];
    UPInt StartIndex;
};

template<class T> class ArrayLH
{
public:
    class Iterator
    {
        ArrayLH* pArray;
        SPInt    CurIndex;
    public:
        Iterator() : pArray(0), CurIndex(-1) {}
        Iterator(ArrayLH* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        Iterator operator+(int n) const { return Iterator(pArray, CurIndex + n); }
        T& operator*() const { return (*pArray)[CurIndex]; }
        T* operator->() const { return &(*pArray)[CurIndex]; }
    };

    T*      pData;
    UPInt   Size;
    UPInt   Capacity;

    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) { return pData[i]; }
    const T& operator[](UPInt i) const { return pData[i]; }
    Iterator Begin() { return Iterator(this); }
};

class ParagraphPtrWrapper
{
    mutable Paragraph* pPara;
public:
    ParagraphPtrWrapper() : pPara(0) {}
    Paragraph* GetPtr() { return pPara; }
    const Paragraph* GetPtr() const { return pPara; }
    operator const Paragraph*() const { return pPara; }
};

class StyledText
{
public:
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

    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;

    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);

private:
    char                    pad0[16];
    void*                   pTextAllocator;
    ParagraphArrayType      Paragraphs;
};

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

}
}
}
}   // namespace f4m_14227ca50

// @f4 0x14227cb40
namespace f4m_14227cb40 {
void FUN_14227ca50(void*, void*);

void* FUN_14227cb40(void* apArg1, void* apArg2)
{
    FUN_14227ca50(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14227cb40

// @f4 0x14227cbf0
namespace f4m_14227cbf0 {
// src: reasoned (peek: the slice holds data and length; report the remainder and point past the used run.
//              lengths are the pack's declared unsigned __int64, which is why the guard is jae, not jge)

struct Slice
{
    wchar_t* m_data;     // +0x00
    uint64_t m_len;      // +0x08
};

struct Holder
{
    uint8_t  pad00[0x30];
    Slice*   m_slice;    // +0x30
    uint64_t m_count;    // +0x38
};

wchar_t const* FUN_14227cbf0(Holder const* self, uint64_t* out)
{
    if (self->m_slice == 0 || self->m_count >= self->m_slice->m_len)
    {
        *out = 0;
        return 0;
    }

    if (out)
        *out = self->m_slice->m_len - self->m_count;

    return self->m_slice->m_data + self->m_count;
}
}   // namespace f4m_14227cbf0

// @f4 0x14227cc30
namespace f4m_14227cc30 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14227cc30();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14227cc30()
{
    return form;
}
}   // namespace f4m_14227cc30

// @f4 0x14227cc40
namespace f4m_14227cc40 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14227cc40();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14227cc40()
{
    return form;
}
}   // namespace f4m_14227cc40

// @f4 0x14227cc50
namespace f4m_14227cc50 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14227cc50();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14227cc50()
{
    return form;
}
}   // namespace f4m_14227cc50

// @f4 0x14227cc60
namespace f4m_14227cc60 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14227cc60();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14227cc60()
{
    return form;
}
}   // namespace f4m_14227cc60

// @f4 0x14227cc70
namespace f4m_14227cc70 {
struct Record_14227cc70
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 value;
};
unsigned __int64 FUN_14227cc70(const Record_14227cc70* record)
{
    return record->value;
}
}   // namespace f4m_14227cc70

// @f4 0x14227cc80
namespace f4m_14227cc80 {
__int64 FUN_14227cc80(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14227cc80

// @f4 0x14227cc90
namespace f4m_14227cc90 {
// Scaleform::Render::Text::Paragraph layout from the development-build symbols.
namespace Scaleform {
namespace Render {
namespace Text {

class Paragraph {
public:
    // TextBuffer holds the paragraph's wide-character text; its first member is
    // the pointer returned by GetText().
    struct TextBuffer {
        wchar_t const* pData;
    };

    TextBuffer Text;

    wchar_t const* GetText() const;
};

// src: PC_PDB_2019 0x14227cc90
wchar_t const* Paragraph::GetText() const {
    return Text.pData;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14227cc90

// @f4 0x14227cca0
namespace f4m_14227cca0 {
void FUN_142122ec0(void*, void*);
void FUN_14227cce0(void*, void*);

void* FUN_14227cca0(void* apArg1, void* apArg2)
{
    FUN_142122ec0(apArg2, apArg2);
    FUN_14227cce0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14227cca0

// @f4 0x14227cce0
namespace f4m_14227cce0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class String
    {
    public:
        void operator=(const char* pstr);
        void AppendString(const wchar_t* pstr, SPInt len = -1);

        void* pData;
    };

    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };

    template <class T>
    class ArrayLH
    {
    public:
        class ConstIterator
        {
        public:
            ConstIterator(const ArrayLH* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

            const T& operator*() const { return (*pArray)[CurIndex]; }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            const ArrayLH* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Size; }
        const T& operator[](UPInt index) const { return Data[index]; }
        ConstIterator Begin() const { return ConstIterator(this); }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;
            class ParagraphFormat;
            class TextFormat;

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

                TextBuffer Text;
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

                String& GetText(String* retStr) const;

                Ptr<Allocator> pTextAllocator;
                ParagraphArray Paragraphs;
                Ptr<ParagraphFormat> pDefaultParagraphFormat;
                Ptr<TextFormat> pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227cce0
            String& StyledText::GetText(String* retStr) const
            {
                *retStr = "";
                ParagraphArray::ConstIterator paraIter = Paragraphs.Begin();
                for (; !paraIter.IsFinished(); ++paraIter)
                {
                    const Paragraph& para = **paraIter;
                    const wchar_t* ptext = para.GetText();
                    retStr->AppendString(ptext, para.GetLength());
                }
                return *retStr;
            }
        }
    }
}
}   // namespace f4m_14227cce0

// @f4 0x14227cd80
namespace f4m_14227cd80 {
extern "C" void* memcpy(void* dst, const void* src, size_t n);
extern "C" unsigned __int64 FUN_14227c8d0(const void* thisPtr);
extern "C" bool FUN_1422f6ba0(void* thisPtr, unsigned __int64 newSize);

namespace Scaleform {

class WStringBuffer
{
public:
    bool Resize(unsigned __int64 newSize);
    wchar_t* pText;
    unsigned __int64 Length;
};

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template<class T, int N> struct AllocatorLH {};

template<class T, class A, class P>
struct ArrayData
{
    T* Data;
    unsigned __int64 Size;
    P Policy;
};

template<class D>
class ArrayBase
{
public:
    unsigned __int64 GetSize() const { return Data.Size; }

    class Iterator
    {
    public:
        Iterator(const ArrayBase* a) : pArray(a), Index(0) {}
        bool IsFinished() const { return !pArray || Index < 0 || Index >= (__int64)(int)pArray->GetSize(); }
        void operator++() { if (Index < (__int64)pArray->GetSize()) ++Index; }
        const typename D::Type& operator*() const { return pArray->Data.Data[Index]; }
        const ArrayBase* pArray;
        __int64 Index;
    };

    D Data;
};

namespace Render { namespace Text {

class Paragraph
{
public:
    wchar_t* pText;
    unsigned __int64 Size;

    wchar_t* At(unsigned __int64 i) const
    {
        if (!pText || i >= Size)
            return 0;
        return pText + i;
    }
};

class StyledText
{
public:
    struct ParagraphPtrWrapper
    {
        Paragraph* pPara;
    };
    template<class T, class A, class P>
    struct Data2 : ArrayData<T, A, P> { typedef T Type; };
    typedef ArrayBase<Data2<ParagraphPtrWrapper, AllocatorLH<ParagraphPtrWrapper, 2>, ArrayDefaultPolicy> > ParagraphsArray;

    unsigned __int64 GetLength() const;
    void GetText(WStringBuffer* pBuffer) const;

    char pad[0x18];
    ParagraphsArray Paragraphs;
};

// src: PC_PDB_2019 0x14227cd80
void StyledText::GetText(WStringBuffer* pBuffer) const
{
    unsigned __int64 length = GetLength();
    pBuffer->Resize(length + 1);
    ParagraphsArray::Iterator it(&Paragraphs);
    unsigned __int64 position = 0;
    for (; !it.IsFinished(); ++it)
    {
        const Paragraph* paragraph = (*it).pPara;
        wchar_t* text = paragraph->pText;
        unsigned __int64 size = paragraph->Size;
        if (size)
        {
            if (*paragraph->At(size - 1) == 0)
                size = paragraph->Size - 1;
        }
        memcpy(pBuffer->pText + position, text, size * sizeof(wchar_t));
        position += size;
    }
    pBuffer->pText[position] = 0;
}

}}}
}   // namespace f4m_14227cd80

// @f4 0x14227ce50
namespace f4m_14227ce50 {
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

                TextBuffer Text;
                void* pFormat;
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

                void GetText(WStringBuffer* pBuffer, UPInt startPos, UPInt endPos) const;

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227ce50
            void StyledText::GetText(WStringBuffer* pBuffer, UPInt startPos, UPInt endPos) const
            {
                if (endPos == ~(UPInt)0)
                    endPos = GetLength();
                UPInt len = endPos - startPos;
                pBuffer->Resize(len + 1);

                UPInt indexInParagraph = 0;
                ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInParagraph);
                UPInt nextPos = 0;
                for (; !paraIter.IsFinished() && len > 0; ++paraIter)
                {
                    const Paragraph& para = **paraIter;
                    UPInt lengthToCopy = para.GetLength() - indexInParagraph;
                    if (lengthToCopy > len)
                        lengthToCopy = len;
                    memcpy(pBuffer->GetBuffer() + nextPos, para.GetText() + indexInParagraph, lengthToCopy * sizeof(wchar_t));
                    nextPos += lengthToCopy;
                    len -= lengthToCopy;
                    indexInParagraph = 0;
                }
                pBuffer->GetBuffer()[nextPos] = 0;
            }
        }
    }
}
}   // namespace f4m_14227ce50
