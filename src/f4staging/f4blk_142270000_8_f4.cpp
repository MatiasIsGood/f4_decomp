// src/f4staging/f4blk_142270000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142278150
namespace f4m_142278150 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {
namespace Text {

class Paragraph;
class Allocator;

class Heap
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
    virtual void* unknown050(uint64_t size, uint32_t flags);
};

class Allocator
{
public:
    uint8_t unknown000[0x30];
    Heap* heap;
};

class Paragraph
{
public:
    Paragraph(const Paragraph& source, Allocator* allocator);
};

}
}
}

Scaleform::Render::Text::Paragraph* FUN_142278150(Scaleform::Render::Text::Allocator* allocator, const Scaleform::Render::Text::Paragraph& source)
{
    Scaleform::Render::Text::Heap* heap = allocator->heap;
    void* memory = heap->unknown050(0x48, 0);
    if (memory != NULL)
        return new (memory) Scaleform::Render::Text::Paragraph(source, allocator);
    return NULL;
}
}   // namespace f4m_142278150

// @f4 0x1422782c0
namespace f4m_1422782c0 {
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
    class ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
    public:
        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            T* p = this->Data + this->Size - 1;
            if (p)
                ::new (p) T(val);
        }
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        typedef ArrayData<T, AllocatorLH<T, SID>, SizePolicy> DataType;

        UPInt GetSize() const { return Data.Size; }
        T& operator[](UPInt index) { return Data.Data[index]; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        void PushBack(const T& val) { Data.PushBack(val); }

        DataType Data;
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

                Paragraph* AppendCopyOfParagraph(const Paragraph& srcPara);

            protected:
                Allocator* GetAllocator() const;

            public:
                void* pTextAllocator;
                ArrayLH<ParagraphPtrWrapper> Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x1422782c0
            Paragraph* StyledText::AppendCopyOfParagraph(const Paragraph& srcPara)
            {
                UPInt newStartIndex = 0;
                if (Paragraphs.GetSize() > 0)
                {
                    Paragraph* plastPara = Paragraphs[Paragraphs.GetSize() - 1];
                    newStartIndex = plastPara->GetStartIndex() + plastPara->GetLength();
                }
                Allocator* pallocator = GetAllocator();
                Paragraph* ppara = pallocator->AllocateParagraph(srcPara);
                Paragraphs.PushBack(ppara);
                ppara = Paragraphs[Paragraphs.GetSize() - 1];
                ppara->SetStartIndex(newStartIndex);
                return ppara;
            }
        }
    }
}
}   // namespace f4m_1422782c0
