// src/f4staging/f4blk_142270000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142279070
namespace f4m_142279070 {
extern void FUN_14227fd60(uint64_t, uint64_t, uint64_t);

void FUN_142279070(int64_t argument1)
{
  *(uint64_t *)(argument1 + 8) = 0;
  FUN_14227fd60((uint64_t)(argument1 + 0x20), (uint64_t)(argument1 + 0x20), (uint64_t)(0));
  *(short *)(argument1 + 0x44) = *(short *)(argument1 + 0x44) + 1;
  return;
}
}   // namespace f4m_142279070

// @f4 0x1422790a0
namespace f4m_1422790a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual __int64 s15(__int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};
struct vc2 {
    virtual void t0();
    virtual void t1();
    virtual void t2();
    virtual void t3();
    virtual void t4();
    virtual void t5();
    virtual void t6();
    virtual void t7();
    virtual void t8();
    virtual void t9();
    virtual __int64 alloc(int, int);
};
struct vc3 {
    volatile __int64 m0; // +0x0
    volatile int m8; // +0x8
    volatile __int64 m10; // +0x10
    volatile __int64 m18; // +0x18
};

extern unsigned char DAT_142eb0d80[];
extern unsigned char DAT_146577eb0[];
void FUN_14210ecb0(__int64);
void FUN_14226e920(__int64, __int64);
void FUN_14227fe00(__int64, __int64, int);

void FUN_1422790a0(__int64 a0)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1021;
    __int64 v1039;
    __int64 v1048;
    __int64 v1064;
    __int64 v1078;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1099;
    unsigned int v1100;
    __int64 v1101;
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)((__int64)(a0));
    v1012 = (unsigned int)((unsigned int)(v1010));
    if (v1009 != (__int64)0) {
        v1013 = (__int64)((__int64)DAT_142eb0d80);
        do {
            if ((__int64)*(__int64*)((char*)(v1011) + 16) == v1010) {
                v1014 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
                v1015 = (__int64)(v1011);
                v1016 = (__int64)(*(__int64*)((char*)(v1014)));
                v1021 = (__int64)((vc0*)(v1014))->s15((__int64)(v1015));
                v1039 = ((vc2*)v1021)->alloc(144, 0);
                v1048 = (__int64)(v1039);
                if (v1039 != (__int64)0) {
                    vc3* fmt = (vc3*)v1039;
                    fmt->m8 = 1;
                    fmt->m0 = v1013;
                    fmt->m10 = v1010;
                    (&fmt->m18)[0] = v1010;
                    *(int*)((char*)(v1039) + 32) = (int)((int)100);
                    *(int*)((char*)(v1039) + 36) = (int)((int)100);
                    *(int*)((char*)(v1039) + 40) = (int)((int)1);
                    *(__int64*)((char*)(v1039) + 48) = (__int64)(v1021);
                    FUN_14226e920((__int64)(v1039 + (__int64)56), (__int64)(v1021));
                    *(unsigned char*)((char*)(v1048) + 136) = (unsigned char)((unsigned char)(v1010));
                } else {
                    v1048 = (__int64)(v1010);
                }
                v1064 = (__int64)(*(__int64*)((char*)(v1011) + 16));
                if (v1064 != (__int64)0) {
                    FUN_14210ecb0((__int64)(v1064));
                }
                *(__int64*)((char*)(v1011) + 16) = (__int64)(v1048);
            }
            v1078 = (__int64)(*(__int64*)((char*)(v1011) + 24));
            v1079 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
            v1080 = (__int64)(*(__int64*)((char*)(v1078) + (v1012)*8));
            v1081 = (__int64)(*(__int64*)((char*)(v1079)));
            v1082 = (__int64)(*(__int64*)((char*)(v1080)));
            ((vc1*)(v1079))->s12((__int64)(v1082));
            v1012 = (__int64)(v1012 + (__int64)1);
            *(__int64*)((char*)(v1080)) = (__int64)(v1010);
            *(__int64*)((char*)(v1080) + 16) = (__int64)(v1010);
            *(__int64*)((char*)(v1080) + 8) = (__int64)(v1010);
        } while ((unsigned __int64)(v1012) < (unsigned __int64)(v1009));
    }
    v1099 = (__int64)(v1011 + (__int64)24);
    v1100 = (unsigned int)((unsigned int)0);
    v1101 = (__int64)(v1099);
    FUN_14227fe00((__int64)(v1099), (__int64)(v1101), (int)((int)(v1100)));
    *(unsigned char*)((char*)(v1011) + 64) &= (unsigned char)254;
    return;
}
}   // namespace f4m_1422790a0

// @f4 0x142279830
namespace f4m_142279830 {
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
                void ClearTextFormat(UPInt startPos, UPInt endPos);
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
                    operator Paragraph*() const { return pPara; }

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

                void ClearTextFormat(UPInt startPos, UPInt endPos);

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x142279830
            void StyledText::ClearTextFormat(UPInt startPos, UPInt endPos)
            {
                UPInt indexInPara;
                ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInPara);
                UPInt runLen = endPos - startPos;
                for (; !paraIter.IsFinished(); ++paraIter)
                {
                    Paragraph* ppara = *paraIter;
                    UPInt paraLength = ppara->GetLength();
                    UPInt endIndexInPara = indexInPara + runLen;
                    if (endIndexInPara > paraLength)
                        endIndexInPara = paraLength;
                    if (endIndexInPara == paraLength)
                    {
                        if (ppara->HasTermNull())
                        {
                            ++endIndexInPara;
                            if (runLen != ~(UPInt)0)
                                ++runLen;
                        }
                    }
                    ppara->ClearTextFormat(indexInPara, endIndexInPara);
                    runLen -= endIndexInPara - indexInPara;
                    indexInPara = 0;
                }
            }
        }
    }
}
}   // namespace f4m_142279830

// @f4 0x142279f20
namespace f4m_142279f20 {
// Minimal stand-ins for the allocator and styled-text objects used here.
class AllocatorHeap;
class StyledText;

class AllocatorHeap {
public:
    virtual void* slot0();
    virtual void* slot1();
    virtual void* slot2();
    virtual void* slot3();
    virtual void* slot4();
    virtual void* slot5();
    virtual void* slot6();
    virtual void* slot7();
    virtual void* slot8();
    virtual void* slot9();
    virtual void* Alloc(uint32_t size, uint32_t align);
};

class Allocator {
    char reserved[0x30];
public:
    AllocatorHeap* heap;
};

class StyledText {
    char reserved[72];
};

extern "C" {
Allocator* FUN_14227a8c0(const StyledText* self);
void* FUN_142276890(void* memory, Allocator* allocator);
void FUN_142279fa0(const StyledText* self, StyledText* copy, uint64_t startPos, uint64_t endPos);
}

StyledText* FUN_142279f20(const StyledText* self, uint64_t startPos, uint64_t endPos)
{
    Allocator* allocator = FUN_14227a8c0(self);
    void* memory = allocator->heap->Alloc(0x48, 0);
    StyledText* copy = memory ? static_cast<StyledText*>(FUN_142276890(memory, allocator)) : 0;
    FUN_142279fa0(self, copy, startPos, endPos);
    return copy;
}
}   // namespace f4m_142279f20

// @f4 0x142279fa0
namespace f4m_142279fa0 {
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
        template <class T>
        inline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }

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
        Iterator Last() { return Iterator(this, (SPInt)GetSize() - 1); }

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

            class Paragraph
            {
            public:
                void Copy(Allocator* pallocator, const Paragraph& psrcPara, UPInt startSrcIndex, UPInt startDestIndex, UPInt len);
                ParagraphFormat* GetFormat() const { return pFormat; }
                bool HasNewLine() const
                {
                    UPInt l = Text.GetSize();
                    if (l > 0)
                    {
                        wchar_t c = *Text.GetCharPtrAt(l - 1);
                        return c == '\n' || c == '\r';
                    }
                    return false;
                }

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
                    operator Paragraph*() const { return pPara; }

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

                enum
                {
                    RTFlags_HasUrl = 1
                };

                void Clear();
                void CopyStyledText(StyledText* pdest, UPInt startPos, UPInt endPos) const;

            protected:
                virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
                virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt);
                virtual void OnTextInserted(UPInt startPos, UPInt length, const wchar_t* ptxt);

                Allocator* GetAllocator() const;
                Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);
                Paragraph* AppendCopyOfParagraph(const Paragraph& srcPara);

            private:
                void EnsureTermNull();

            public:

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x142279fa0
            void StyledText::CopyStyledText(StyledText* pdest, UPInt startPos, UPInt endPos) const
            {
                if (endPos == ~(UPInt)0)
                    endPos = GetLength();
                UPInt len = endPos - startPos;
                pdest->Clear();
                pdest->OnTextInserting(startPos, len, "");

                UPInt indexInPara;
                ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInPara);
                if (!paraIter.IsFinished())
                {
                    if (indexInPara != 0)
                    {
                        const Paragraph* psrcPara = *paraIter;
                        Paragraph* pdestPara = pdest->AppendNewParagraph(psrcPara->GetFormat());
                        UPInt lenToCopy = Alg::Min(psrcPara->GetLength() - indexInPara, len);
                        pdestPara->Copy(pdest->GetAllocator(), *psrcPara, indexInPara, 0, lenToCopy);
                        len -= lenToCopy;
                        ++paraIter;
                    }
                    for (; !paraIter.IsFinished() && len > 0; ++paraIter)
                    {
                        UPInt paraLen = (*paraIter)->GetLength();
                        if (paraLen > len)
                        {
                            const Paragraph* psrcPara = *paraIter;
                            Paragraph* pdestPara = pdest->AppendNewParagraph(psrcPara->GetFormat());
                            pdestPara->Copy(pdest->GetAllocator(), *psrcPara, 0, 0, len);
                            break;
                        }
                        pdest->AppendCopyOfParagraph(**paraIter);
                        len -= paraLen;
                    }
                }

                ParagraphsIterator lastParaIt = pdest->Paragraphs.Last();
                if (!lastParaIt.IsFinished())
                {
                    Paragraph* plastPara = *lastParaIt;
                    if (plastPara && plastPara->HasNewLine())
                        pdest->AppendNewParagraph(plastPara->GetFormat());
                }
                pdest->EnsureTermNull();
                if (RTFlags & RTFlags_HasUrl)
                    pdest->RTFlags |= RTFlags_HasUrl;
            }
        }
    }
}
}   // namespace f4m_142279fa0
