// src/f4staging/f4blk_142270000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142277b20
namespace f4m_142277b20 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // stand-in: only the free slot (0x60) is reached here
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
        virtual void vf50();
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
        void operator delete(void* p) { DAT_146577eb0->Free(p); }
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Ptr<C>& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        operator C*() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template <class T>
    class RangeData
    {
    public:
        T& GetData() { return Data; }
        const T& GetData() const { return Data; }

        SPInt NextIndex() const { return Index + Length; }

        SPInt Index;
        UPInt Length;
        T Data;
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
            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            SelfType* pArray;
            SPInt CurIndex;
        };

        Iterator Begin() { return Iterator(this); }
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    template <class T, class Array>
    class RangeDataArray
    {
    public:
        class ConstIterator
        {
        public:
            ConstIterator() : pArray(0), Index(-1) {}
            ConstIterator(const Array* parr, SPInt idx = 0) : pArray(parr), Index(idx) {}

            void operator++()
            {
                if (Index < (SPInt)pArray->GetSize())
                    ++Index;
            }

            const RangeData<T>& operator*() const { return (*pArray)[Index]; }
            bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->GetSize(); }

            const Array* pArray;
            SPInt Index;
        };

        ConstIterator Begin() const { return ConstIterator(&Ranges); }

        Array Ranges;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;
            class ParagraphFormat;

            class TextFormat : public NewOverrideBase<74>
            {
            public:
                ~TextFormat();

                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                        delete this;
                }

                Allocator* pAllocator;
                unsigned RefCount;
            };

            class Paragraph
            {
            public:
                typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;

                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                struct CharacterInfo
                {
                    CharacterInfo() : Index(0), Character(0) {}
                    __declspec(noalias) CharacterInfo& operator=(const CharacterInfo& ci);

                    Ptr<TextFormat> pFormat;
                    UPInt Index;
                    wchar_t Character;
                };

                class CharactersIterator
                {
                public:
                    CharactersIterator() : pFormatInfo(0), pText(0), CurTextIndex(0) {}
                    CharactersIterator(const Paragraph* pparagraph)
                        : pFormatInfo(&pparagraph->FormatInfo), FormatIterator(pparagraph->FormatInfo.Begin()), pText(&pparagraph->Text),
                          CurTextIndex(0)
                    {
                    }
                    CharactersIterator(const Paragraph* pparagraph, UPInt index);

                    bool IsFinished() const { return !pText || CurTextIndex >= pText->GetSize(); }
                    void operator++()
                    {
                        if (!IsFinished())
                        {
                            ++CurTextIndex;
                            if (!FormatIterator.IsFinished())
                            {
                                if (CurTextIndex >= UPInt((*FormatIterator).NextIndex()))
                                    ++FormatIterator;
                            }
                        }
                        else
                            CurTextIndex = pText->GetSize();
                    }

                    CharacterInfo PlaceHolder;
                    const TextFormatArrayType* pFormatInfo;
                    TextFormatArrayType::ConstIterator FormatIterator;
                    const TextBuffer* pText;
                    UPInt CurTextIndex;
                };

                UPInt GetSize() const { return Text.GetSize(); }
                CharactersIterator GetCharactersIterator() const { return CharactersIterator(this); }
                UPInt GetStartIndex() const { return StartIndex; }

                TextBuffer Text;
                void* pFormat;
                TextFormatArrayType FormatInfo;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();
                void AddRef() { ++RefCount; }
                void Release();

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

                class CharacterInfo
                {
                public:
                    CharacterInfo() : pParagraph(0), Character(0) {}

                    Ptr<TextFormat> pOriginalFormat;
                    UPInt Index;
                    Paragraph* pParagraph;
                    wchar_t Character;
                };

                class CharactersIterator
                {
                public:
                    CharactersIterator(StyledText* ptext, int index);

                    void operator++();

                    ParagraphsIterator Paragraphs;
                    Paragraph::CharactersIterator Characters;
                    Ptr<StyledText> pText;
                    UPInt FirstCharInParagraphIndex;
                    CharacterInfo CharInfoPlaceHolder;
                };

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

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x142277b20
            void StyledText::CharactersIterator::operator++()
            {
                ++Characters;
                if (Characters.IsFinished())
                {
                    ++Paragraphs;
                    if (!Paragraphs.IsFinished())
                    {
                        Paragraph* ppara = *Paragraphs;
                        FirstCharInParagraphIndex = ppara->GetStartIndex();
                        Characters = ppara->GetCharactersIterator();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142277b20
