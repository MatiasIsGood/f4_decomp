// src/f4staging/f4blk_142270000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1422761c0
namespace f4m_1422761c0 {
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

            const RangeData<T>& operator*() const { return (*pArray)[Index]; }
            bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->GetSize(); }

            const Array* pArray;
            SPInt Index;
        };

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
                    CharacterInfo& operator=(const CharacterInfo& ci);

                    Ptr<TextFormat> pFormat;
                    UPInt Index;
                    wchar_t Character;
                };

                class CharactersIterator
                {
                public:
                    CharactersIterator() : pFormatInfo(0), pText(0), CurTextIndex(0) {}
                    CharactersIterator(const Paragraph* pparagraph, UPInt index);

                    CharacterInfo PlaceHolder;
                    const TextFormatArrayType* pFormatInfo;
                    TextFormatArrayType::ConstIterator FormatIterator;
                    const TextBuffer* pText;
                    UPInt CurTextIndex;
                };

                UPInt GetSize() const { return Text.GetSize(); }
                CharactersIterator GetCharactersIterator(UPInt index) const { return CharactersIterator(this, index); }
                UPInt GetStartIndex() const { return StartIndex; }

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

            // src: PC_PDB_2019 0x1422761c0
            StyledText::CharactersIterator::CharactersIterator(StyledText* ptext, int index) : pText(ptext)
            {
                UPInt indexInPara;
                Paragraphs = ptext->GetParagraphByIndex(index, &indexInPara);
                if (!Paragraphs.IsFinished())
                {
                    Paragraph* ppara = *Paragraphs;
                    FirstCharInParagraphIndex = ppara->GetStartIndex();
                    Characters = ppara->GetCharactersIterator(indexInPara);
                }
            }
        }
    }
}
}   // namespace f4m_1422761c0

// @f4 0x142276630
namespace f4m_142276630 {
// src: PC_PDB_2019 0x142276630 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap: the virtual slot at +0x50 allocates, the one at +0x60 frees; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void* unknown050(size_t size, const void* info) = 0;
        virtual void unknown058() = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (class, the base of the library's heap-allocated classes)
    class NewOverrideBase
    {
    public:
        void operator delete(void* p) { DAT_146577eb0->unknown060(p); }
    };

    // src: PDB 1.10.155 (class template, the smart pointer: a reference is taken over without AddRef, assignment from another pointer adds one, Release on destruction)
    template <class ObjT>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(ObjT& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        const Ptr<ObjT>& operator=(const Ptr<ObjT>& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = src.pObject;
            return *this;
        }
        const Ptr<ObjT>& operator=(ObjT& src)
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = &src;
            return *this;
        }
        ObjT& operator*() const { return *pObject; }

        ObjT* pObject;
    };

    // src: PDB 1.10.155 (struct template)
    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template, a range with its value)
    template <class T>
    class RangeData
    {
    public:
        T& GetData() { return Data; }
        void SetData(const T& data) { Data = data; }

        ptrdiff_t Index;
        size_t Length;
        T Data;
    };

    // src: PDB 1.10.155 (struct template, members Data, Size, Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template: the append stays in the library)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        typedef T value_type;

        void Append(const T* const other, size_t count);
    };

    // src: PDB 1.10.155 (class template: the growable array; its copy constructor appends the other array's elements)
    template <class DataT>
    class ArrayBase
    {
    public:
        typedef typename DataT::value_type ValueType;

        ArrayBase() {}
        ArrayBase(const ArrayBase& a) { Data.Append(a.Data.Data, a.Data.Size); }

        size_t GetSize() const { return Data.Size; }
        ValueType& operator[](size_t index) { return Data.Data[index]; }

        DataT Data;
    };

    // src: PDB 1.10.155 (class template, the array of ranges with its iterator)
    template <class T, class ArrayT>
    class RangeDataArray
    {
    public:
        typedef RangeData<T> TypedRangeData;

        size_t Count() const { return Ranges.GetSize(); }
        TypedRangeData& operator[](size_t position) { return Ranges[position]; }

        class Iterator
        {
        public:
            Iterator(RangeDataArray<T, ArrayT>& arr) : pArray(&arr), Index(0) {}
            Iterator(const Iterator& it) : pArray(it.pArray), Index(it.Index) {}

            Iterator operator++(int)
            {
                Iterator it(*this);
                if (Index < (ptrdiff_t)pArray->Count())
                {
                    ++Index;
                }
                return it;
            }
            TypedRangeData& operator*() { return (*pArray)[Index]; }
            bool IsFinished() const { return Index < 0 || size_t(Index) >= pArray->Count(); }

            RangeDataArray<T, ArrayT>* pArray;
            ptrdiff_t Index;
        };

        Iterator Begin() { return Iterator(*this); }

        ArrayT Ranges;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;

            // src: PDB 1.10.155 (class TextFormat: reference count at +8; the destructor stays in the library)
            class TextFormat : public NewOverrideBase
            {
            public:
                ~TextFormat();

                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                    {
                        delete this;
                    }
                }

                unsigned char unknown000[8];
                unsigned RefCount;
            };

            // src: PDB 1.10.155 (class ParagraphFormat: reference count at +8; the destructor stays in the library)
            class ParagraphFormat : public NewOverrideBase
            {
            public:
                ~ParagraphFormat();

                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                    {
                        delete this;
                    }
                }

                unsigned char unknown000[8];
                unsigned RefCount;
            };

            // src: PDB 1.10.155 (class Allocator: the next paragraph id at +0x28 and the heap at +0x30; the two format lookups stay in the library)
            class Allocator
            {
            public:
                wchar_t* AllocText(size_t numChar)
                {
                    return (wchar_t*)pHeap->unknown050(numChar * sizeof(wchar_t), 0);
                }
                unsigned AllocateParagraphId() { return NewParagraphId++; }
                ParagraphFormat* AllocateParagraphFormat(const ParagraphFormat& srcfmt);
                TextFormat* AllocateTextFormat(const TextFormat& srcfmt);

                unsigned char unknown000[0x28];
                unsigned NewParagraphId;
                unsigned unknown02c;
                MemoryHeap* pHeap;
            };

            // src: PDB 1.10.155 (class Paragraph, 0x48 bytes)
            class Paragraph : public NewOverrideBase
            {
            public:
                Paragraph(const Paragraph& o, Allocator* ptextAllocator);

            private:
                typedef RangeDataArray<Ptr<TextFormat>, ArrayBase<ArrayData<RangeData<Ptr<TextFormat> >, AllocatorLH<RangeData<Ptr<TextFormat> >, 2>, ArrayDefaultPolicy> > > TextFormatArrayType;

                // src: PDB 1.10.155 (class TextBuffer, the text with its size and capacity)
                class TextBuffer
                {
                public:
                    TextBuffer(const TextBuffer& o, Allocator* pallocator)
                    {
                        pText = pallocator->AllocText(o.Size);
                        Allocated = Size = o.Size;
                        memcpy(pText, o.pText, sizeof(wchar_t) * o.Size);
                    }

                    wchar_t* pText;
                    size_t Size;
                    size_t Allocated;
                };

                TextBuffer Text;
                Ptr<ParagraphFormat> pFormat;
                TextFormatArrayType FormatInfo;
                size_t StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            Paragraph::Paragraph(const Paragraph& o, Allocator* ptextAllocator)
                : Text(o.Text, ptextAllocator), FormatInfo(o.FormatInfo), StartIndex(o.StartIndex), ModCounter(0)
            {
                UniqueId = ptextAllocator->AllocateParagraphId();
                pFormat = *ptextAllocator->AllocateParagraphFormat(*o.pFormat);

                TextFormatArrayType::Iterator it = FormatInfo.Begin();
                for (; !it.IsFinished(); it++)
                {
                    TextFormatArrayType::TypedRangeData& rangeData = *it;
                    Ptr<TextFormat> pfmt = *ptextAllocator->AllocateTextFormat(*rangeData.GetData());
                    rangeData.SetData(pfmt);
                }
            }
        }
    }
}
}   // namespace f4m_142276630

// @f4 0x142276890
namespace f4m_142276890 {
// src: PC_PDB_2019 0x142276890 — Scaleform::Render::Text::StyledText::StyledText

namespace Scaleform {
namespace Render {
namespace Text {

struct ParagraphFormat;
struct TextFormat;
struct Allocator;

extern char DAT_142edfe48[];

struct Heap {
    struct Vtbl {
        void* reserved[12];
        void (*Free)(void* self, void* object);
    }* vtbl;
};
extern Heap* DAT_146577eb0;

inline void deallocate_object(void* object) {
    Heap* heap = DAT_146577eb0;
    heap->vtbl->Free(heap, object);
}

ParagraphFormat* FUN_14226ede0(Allocator* allocator, const ParagraphFormat* format);
TextFormat* FUN_14226ef60(Allocator* allocator, const TextFormat* format);
void FUN_14226e9b0(ParagraphFormat* object);
void FUN_14226ea00(TextFormat* object);

struct ParagraphFormat {
    void* field0;
    uint32_t refCount;
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;

    ParagraphFormat() : field0(0), refCount(1), field10(0), field18(0), field20(0) {}
    ~ParagraphFormat() { FUN_14226e9b0(this); }
};

struct TextFormat {
    void* vfptr;
    uint32_t refCount;
    uint8_t data[68];
};

inline void release_ref(ParagraphFormat* old) {
    if (--old->refCount == 0) {
        FUN_14226e9b0(old);
        deallocate_object(old);
    }
}

inline void release_ref(TextFormat* old) {
    if (--old->refCount == 0) {
        FUN_14226ea00(old);
        deallocate_object(old);
    }
}

template <class T>
struct Ptr {
    T* pointer;

    Ptr() : pointer(0) {}
    Ptr(T* p) { if (p) ++p->refCount; pointer = p; }

    void assign(T* value) {
        T* old = pointer;
        if (old) release_ref(old);
        pointer = value;
    }
};

struct Allocator {
    void* vfptr;
    uint32_t refCount;
    uint8_t padding[0x2c];
    TextFormat EntryTextFormat;

    ParagraphFormat* AllocateParagraphFormat(const ParagraphFormat& format) {
        return FUN_14226ede0(this, &format);
    }
    TextFormat* AllocateTextFormat(const TextFormat& format) {
        return FUN_14226ef60(this, &format);
    }
};

struct ParagraphArray {
    uint64_t a, b, c;
    ParagraphArray() : a(0), b(0), c(0) {}
};

struct StyledTextBase {
    void* vfptr;
    uint32_t refCount;

    StyledTextBase() : refCount(1), vfptr(DAT_142edfe48) {}
};

struct StyledText : StyledTextBase {
    Ptr<Allocator> pTextAllocator;
    ParagraphArray Paragraphs;
    Ptr<ParagraphFormat> pDefaultParagraphFormat;
    Ptr<TextFormat> pDefaultTextFormat;
    uint8_t RTFlags;

    // src: PC_PDB_2019 0x142276890
    StyledText(Allocator* pallocator);
};

StyledText::StyledText(Allocator* pallocator)
    : pTextAllocator(pallocator), RTFlags(0)
{
    pDefaultParagraphFormat.assign(pallocator->AllocateParagraphFormat(ParagraphFormat()));
    pDefaultTextFormat.assign(pallocator->AllocateTextFormat(pallocator->EntryTextFormat));
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142276890

// @f4 0x1422769a0
namespace f4m_1422769a0 {
// src: PC_PDB_2019 0x1422769a0 (declaration types; members are read and written at byte offsets)
// Scaleform::Render::Text::StyledText::StyledText(void) (symbols file)

extern uint8_t DAT_142edfe48[];     // Scaleform::Render::Text::StyledText::`vftable'

namespace Scaleform {

// src: RTTI
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void* Alloc(uint64_t size, uint32_t flags);     // 0x50
    virtual void v58();
    virtual void Free(void* p);                             // 0x60
    virtual void v68();
    virtual void v70();
    virtual MemoryHeap* GetAllocHeap(const void* p);        // 0x78
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;    // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

namespace Render {
namespace Text {

// RefCountNTSImplCore: the reference count starts at 1.
struct RefCountNTSImplCore1422769a0
{
    const void* vt;
    int RefCount;

    RefCountNTSImplCore1422769a0() : RefCount(1) {}
};

// RefCountBaseNTS<StyledText, StatRender_Text_Mem>
struct RefCountBase1422769a0 : RefCountNTSImplCore1422769a0
{
    RefCountBase1422769a0() { vt = DAT_142edfe48; }
};

// Non-virtual reference-counted object freed from the global heap.
template<class T>
struct NTSRef1422769a0
{
    void* unk00;
    int RefCount;

    void Release()
    {
        if (--RefCount == 0) {
            ((T*)this)->~T();
            DAT_146577eb0->Free(this);
        }
    }
};

// src: RTTI
class ParagraphFormat : public NTSRef1422769a0<ParagraphFormat>
{
public:
    ParagraphFormat() { unk00 = 0; RefCount = 1; unk10 = 0; unk18 = 0; unk20 = 0; }
    ~ParagraphFormat();

    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

// src: RTTI
class TextFormat : public NTSRef1422769a0<TextFormat>
{
public:
    TextFormat(MemoryHeap* heap);
    ~TextFormat();

    uint8_t pad10[0x40];
};

template<class C>
class Ptr
{
public:
    C* pObject;

    Ptr() : pObject(0) {}

    void Adopt(C* p)
    {
        if (pObject)
            pObject->Release();
        pObject = p;
    }
};

// ArrayLH<ParagraphPtrWrapper>
struct ParagraphArray1422769a0
{
    void* Data;
    uint64_t Size;
    uint64_t Capacity;

    ParagraphArray1422769a0() : Data(0), Size(0), Capacity(0) {}
};

// src: RTTI
class StyledText : public RefCountBase1422769a0
{
public:
    StyledText();

    ParagraphArray1422769a0 Paragraphs;     // 0x10
    Ptr<void> unk28;                        // 0x28
    Ptr<ParagraphFormat> pDefaultParagraphFormat;   // 0x30
    Ptr<TextFormat> pDefaultTextFormat;     // 0x38
    bool unk40;                             // 0x40
};

StyledText::StyledText() : unk40(false)
{
    MemoryHeap* heap = DAT_146577eb0->GetAllocHeap(this);
    void* mem = heap->Alloc(sizeof(ParagraphFormat), 0);
    pDefaultParagraphFormat.Adopt(mem ? new (mem) ParagraphFormat() : 0);
    mem = heap->Alloc(sizeof(TextFormat), 0);
    pDefaultTextFormat.Adopt(mem ? new (mem) TextFormat(heap) : 0);
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422769a0
