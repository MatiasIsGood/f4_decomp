// src/f4staging/f4blk_142270000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142276090
namespace f4m_142276090 {
// src: PC_PDB_2019 0x142276090
// Scaleform::Render::Text::StyledText::CharactersIterator::CharactersIterator(StyledText* ptext)

namespace Scaleform {

struct ScaleformAllocator { void** vtbl; };
typedef void (*AllocatorFreeFn)(ScaleformAllocator*, void*) throw();
extern "C" ScaleformAllocator* DAT_146577eb0;

template <class T> class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* q) throw() { if (q) ++q->RefCount; pObject = q; }
    Ptr& operator=(T* q) throw() { if (q) ++q->RefCount; pObject = q; return *this; }
    ~Ptr() throw() {}
};

namespace Render {
namespace Text {

class TextFormat {
public:
    void** vtbl;
    long RefCount;
    ~TextFormat() throw();
};

class Paragraph {
public:
    struct CharacterInfo {
        Ptr<TextFormat> pFormat;
        unsigned __int64 Index;
        wchar_t Character;
        CharacterInfo() throw() : Index(0), Character(0) {}
        ~CharacterInfo() throw() {
            TextFormat* q = pFormat.pObject;
            if (q && --q->RefCount == 0) {
                q->~TextFormat();
                ((AllocatorFreeFn)DAT_146577eb0->vtbl[12])(DAT_146577eb0, q);
            }
        }
        CharacterInfo& operator=(const CharacterInfo& o) throw();
    };

    struct ConstIt {
        const void* pArray;
        long long Index;
        ConstIt() throw() : pArray(0), Index(-1) {}
        ConstIt(const void* a, long long i) throw() : pArray(a), Index(i) {}
        ConstIt& operator=(const ConstIt& o) throw() { pArray = o.pArray; Index = o.Index; return *this; }
    };
    struct TextBuffer { wchar_t* Data; unsigned __int64 Size; };

    class CharactersIterator {
    public:
        CharacterInfo PlaceHolder;
        const void* pFormatInfo;
        ConstIt FormatIterator;
        const TextBuffer* pText;
        unsigned __int64 CurTextIndex;

        CharactersIterator() throw() : pFormatInfo(0), pText(0), CurTextIndex(0) {}
        CharactersIterator(const Paragraph* p) throw()
            : PlaceHolder(), pFormatInfo(&p->FormatInfo),
              FormatIterator(&p->FormatInfo, 0), pText((const TextBuffer*)p)
        {
            CurTextIndex = 0;
        }
        ~CharactersIterator() throw() {}
    };

    char pad0[0x20];
    void* FormatInfo;
    char pad28[0x10];
    unsigned __int64 StartIndex;

    unsigned __int64 GetStartIndex() const throw() { return StartIndex; }
    CharactersIterator GetCharactersIterator() const throw() { return CharactersIterator(this); }
};

struct ParaArray {
    void* Data;
    int Size;
    char pad[0x10];
};

struct ParaIt {
    ParaArray* pArray;
    long long Index;
    bool IsFinished() const throw() {
        return !pArray || Index < 0 || Index >= (long long)pArray->Size;
    }
    Paragraph* operator*() const throw() {
        return ((Paragraph**)pArray->Data)[Index];
    }
};

class StyledText {
public:
    void* vt;
    long RefCount;
    int padC;
    char pad10[8];
    ParaArray Paragraphs;

    ParaIt GetParagraphIterator() throw() { ParaIt r = { &Paragraphs, 0 }; return r; }

    struct CharInfo {
        Ptr<TextFormat> pOriginalFormat;
        Paragraph* pParagraph;
        unsigned __int64 Index;
        wchar_t Character;
        CharInfo() throw() : Index(0), Character(0) {}
    };

    class CharactersIterator {
        ParaIt Paragraphs;
        Paragraph::CharactersIterator Characters;
        Ptr<StyledText> pText;
        unsigned __int64 FirstCharInParagraphIndex;
        CharInfo CharInfoPlaceHolder;
    public:
        CharactersIterator(StyledText* ptext) throw();
    };
};

StyledText::CharactersIterator::CharactersIterator(StyledText* ptext) throw()
    : Paragraphs(ptext->GetParagraphIterator()), pText(ptext), FirstCharInParagraphIndex(0)
{
    if (!Paragraphs.IsFinished()) {
        Paragraph* ppara = *Paragraphs;
        FirstCharInParagraphIndex = ppara->GetStartIndex();
        Characters = Paragraph::CharactersIterator(ppara);
    }
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142276090

// @f4 0x1422764a0
namespace f4m_1422764a0 {
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

struct SfPtr
{
    void* p;
    SfPtr() : p(0) {}
};

struct SfArrayLH
{
    struct SfRangeData* Data;
    UPInt Size;
    UPInt Allocated;
};

struct SfRangeData
{
    SPInt Index;
    UPInt Length;
    SfPtr Data;

    bool Contains(SPInt pos) const { return pos >= Index && pos <= Index + (SPInt)Length - 1; }
};

struct SfRangeDataArray
{
    SfArrayLH Ranges;

    UPInt Count() const { return Ranges.Size; }

    class ConstIterator
    {
        friend struct SfRangeDataArray;
        const SfRangeDataArray* pArray;
        SPInt Index;

        explicit ConstIterator(const SfRangeDataArray& arr) : pArray(&arr), Index(0) {}

    public:
        ConstIterator() : pArray(0), Index(-1) {}
        ConstIterator(const ConstIterator& it) : pArray(it.pArray), Index(it.Index) {}

        ConstIterator operator+(SPInt delta) const
        {
            ConstIterator it(*this);
            if (Index + delta < 0)
                it.Index = 0;
            else if (UPInt(Index + delta) >= pArray->Count())
                it.Index = (SPInt)pArray->Count() - 1;
            else
                it.Index += delta;
            return it;
        }

        const SfRangeData& operator*() const { return (*pArray)[Index]; }
        const SfRangeData* operator->() const { return &(*pArray)[Index]; }

        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }

        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
    };

    const SfRangeData& operator[](UPInt position) const { return Ranges.Data[position]; }
    ConstIterator Begin() const { return ConstIterator(*this); }
    ConstIterator GetIteratorByNearestIndex(SPInt index) const;
};

struct SfTextBuffer
{
    const wchar_t* pText;
    UPInt Size;
    UPInt Allocated;
};

struct SfStyledTextRun
{
    const wchar_t* pText;
    SPInt Index;
    UPInt Length;
    SfPtr pFormat;

    SfStyledTextRun() : pText(0), Index(0), Length(0) {}
};

class SfFormatRunIterator
{
    SfStyledTextRun PlaceHolder;
    const SfRangeDataArray* pFormatInfo;
    SfRangeDataArray::ConstIterator FormatIterator;
    const SfTextBuffer* pText;

    UPInt CurTextIndex;

public:
    SfFormatRunIterator(const SfRangeDataArray& fmts, const SfTextBuffer& textHandle, UPInt index);
};

extern "C" UPInt FUN_14227a700(const SfRangeDataArray* fmts, SPInt index);

SfRangeDataArray::ConstIterator SfRangeDataArray::GetIteratorByNearestIndex(SPInt index) const
{
    return Begin() + (SPInt)FUN_14227a700(this, index);
}

// src: PC_PDB_2019 0x1422764a0
SfFormatRunIterator::SfFormatRunIterator(const SfRangeDataArray& fmts, const SfTextBuffer& textHandle, UPInt index)
    : pFormatInfo(&fmts), FormatIterator(pFormatInfo->GetIteratorByNearestIndex((SPInt)index)),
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
}   // namespace f4m_1422764a0

// @f4 0x1422767d0
namespace f4m_1422767d0 {
namespace Scaleform {
namespace Render {
namespace Text {
class ParagraphFormat;
class TextFormat;
class TextFormatSet;
class Allocator;
class ParagraphFormatSet;
}

class Text::Allocator {
public:
    unsigned long AllocateParagraphId() { return NewParagraphId++; }

private:
    void* virtualTable;
    long refCount;
    TextFormatSet* TextFormatStorage;
    ParagraphFormatSet* ParagraphFormatStorage;
    unsigned int TextFormatStorageCap;
    unsigned int ParagraphFormatStorageCap;
    unsigned long NewParagraphId;
};

namespace Text {

class Paragraph {
public:
    explicit Paragraph(Allocator* ptextAllocator);

private:
    struct TextBuffer {
        TextBuffer() : pText(0), Size(0), Allocated(0) {}

        wchar_t* pText;
        size_t Size;
        size_t Allocated;
    };

    struct FormatArray {
        FormatArray() : Data(0), Size(0), Capacity(0) {}

        struct Range;
        Range* Data;
        size_t Size;
        size_t Capacity;
    };

    TextBuffer Text;
    ParagraphFormat* pFormat;
    FormatArray FormatInfo;
    size_t StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;
};

// src: PC_PDB_2019 0x1422767d0
Paragraph::Paragraph(Allocator* ptextAllocator)
    : pFormat(0), StartIndex(0), ModCounter(0)
{
    UniqueId = ptextAllocator->AllocateParagraphId();
}
}
}
}
}   // namespace f4m_1422767d0

// @f4 0x142276810
namespace f4m_142276810 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};


Object2* FUN_142276810(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg2->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142276810

// @f4 0x142276830
namespace f4m_142276830 {
// src: PC_PDB_2019 0x142276830

namespace Scaleform
{
namespace Render
{
namespace Text
{

class Paragraph;

class StyledText
{
public:
    class ParagraphPtrWrapper
    {
    public:
        ParagraphPtrWrapper(Paragraph *ptr);

        Paragraph *pPara;   // 0x00
    };
};

StyledText::ParagraphPtrWrapper::ParagraphPtrWrapper(Paragraph *ptr)
    : pPara(ptr)
{
}

}   // namespace Text
}   // namespace Render
}   // namespace Scaleform
}   // namespace f4m_142276830

// @f4 0x142276840
namespace f4m_142276840 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_142276840(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142276840

// @f4 0x142276850
namespace f4m_142276850 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* FUN_142276850(Object2* apArg1, Object* apArg2)
{
    void* value = apArg2->m8;
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = value;
    return apArg1;
}
}   // namespace f4m_142276850

// @f4 0x142276870
namespace f4m_142276870 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_142276870(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_142276870

// @f4 0x142276880
namespace f4m_142276880 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_142276880(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace f4m_142276880

// @f4 0x142276af0
namespace f4m_142276af0 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_142276af0(uint64_t *argument1,uint64_t *argument2,int64_t argument3)
{
  uint64_t value1;
  uint64_t value2;

  value2 = ((Callback3R)(*(uint64_t *)(**(int64_t **)(argument3 + 0x30) + 0x50)))((uint64_t)(*(int64_t **)(argument3 + 0x30)), (uint64_t)(argument2[1] * 2), (uint64_t)(0));
  *argument1 = value2;
  value1 = argument2[1];
  argument1[1] = value1;
  argument1[2] = value1;
  memcpy((void *)(value2), (const void *)(*argument2), (size_t)(argument2[1] * 2));
  return argument1;
}
}   // namespace f4m_142276af0

// @f4 0x142276b80
namespace f4m_142276b80 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_14227a500(void*, void*);

void FUN_142276b80(Object* apArg1)
{
    FUN_14227a500(apArg1->m0, apArg1->m8);
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_142276b80

// @f4 0x142276bc0
namespace f4m_142276bc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_14227a500(void*, void*);

void FUN_142276bc0(Object* apArg1)
{
    FUN_14227a500(apArg1->m0, apArg1->m8);
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_142276bc0

// @f4 0x142276bf0
namespace f4m_142276bf0 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap
namespace Scaleform {
template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};
namespace Render { namespace Text {
class TextFormat {
public:
    ~TextFormat();
    void Release() { if (--RefCount == 0) { this->~TextFormat(); DAT_146577eb0->Free(this); } }
    uint64_t unk00;
    int RefCount;   // 08
};
}}
template <class T> struct RangeData { intptr_t Index; size_t Length; T Data; };
struct ArrayDefaultPolicy { size_t Capacity; };
template <class T, int SID>
struct AllocatorLH {
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void DestructArray(T* p, size_t count) {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~T();
    }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    ~ArrayDataBase();
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
}

using namespace Scaleform;
typedef RangeData<Ptr<Render::Text::TextFormat> > TFRange;

// src: PC_PDB_2019 0x142276bf0
template <>
ArrayDataBase<TFRange, AllocatorLH<TFRange, 2>, ArrayDefaultPolicy>::~ArrayDataBase() {
    AllocatorLH<TFRange, 2>::DestructArray(Data, Size);
    AllocatorLH<TFRange, 2>::Free(Data);
}
}   // namespace f4m_142276bf0

// @f4 0x142276c80
namespace f4m_142276c80 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_14227a500(void*, void*);

void FUN_142276c80(Object* apArg1)
{
    FUN_14227a500(apArg1->m0, apArg1->m8);
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_142276c80

// @f4 0x142276cc0
namespace f4m_142276cc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_14227a500(void*, void*);

void FUN_142276cc0(Object* apArg1)
{
    FUN_14227a500(apArg1->m0, apArg1->m8);
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_142276cc0

// @f4 0x142276d00
namespace f4m_142276d00 {
struct MemoryManagerVtbl_142276d00;

struct MemoryManager_142276d00
{
    MemoryManagerVtbl_142276d00* vtbl;
};

struct MemoryManagerVtbl_142276d00
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager_142276d00* self, void* block);
};

struct RefCountedBlock_142276d00
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t refCount;
};

struct SharedHandle_142276d00
{
    RefCountedBlock_142276d00* block;
};

extern MemoryManager_142276d00* DAT_146577eb0;

void FUN_14226e9b0(RefCountedBlock_142276d00* block);

void FUN_142276d00(SharedHandle_142276d00* handle)
{
    RefCountedBlock_142276d00* block = handle->block;
    if (block != 0 && --block->refCount == 0)
    {
        FUN_14226e9b0(block);
        MemoryManager_142276d00* manager = DAT_146577eb0;
        manager->vtbl->unk60(manager, block);
    }
}
}   // namespace f4m_142276d00

// @f4 0x142276d50
namespace f4m_142276d50 {
// addr: 0x142276d50
// src: Fallout shared handle release

struct MemoryManagerVtbl_142276d50;

struct MemoryManager_142276d50
{
    MemoryManagerVtbl_142276d50* vtbl;
};

struct MemoryManagerVtbl_142276d50
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager_142276d50* self, void* block);
};

struct RefCountedBlock_142276d50
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t refCount;
};

struct SharedHandle_142276d50
{
    RefCountedBlock_142276d50* block;
};

extern MemoryManager_142276d50* DAT_146577eb0;

void FUN_14226ea00(RefCountedBlock_142276d50* block);

void FUN_142276d50(SharedHandle_142276d50* handle)
{
    RefCountedBlock_142276d50* block = handle->block;
    if (block != 0 && --block->refCount == 0)
    {
        FUN_14226ea00(block);
        MemoryManager_142276d50* manager = DAT_146577eb0;
        manager->vtbl->unk60(manager, block);
    }
}
}   // namespace f4m_142276d50

// @f4 0x142276d90
namespace f4m_142276d90 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226ea00(uint64_t);

void FUN_142276d90(int64_t argument1)
{
  int *value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1 + 0x10);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226ea00((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace f4m_142276d90

// @f4 0x142276df0
namespace f4m_142276df0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226ea00(uint64_t);

void FUN_142276df0(int64_t *argument1)
{
  int *value1;
  int64_t value2;

  value2 = *argument1;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226ea00((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace f4m_142276df0

// @f4 0x142276e30
namespace f4m_142276e30 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226ea00(uint64_t);

void FUN_142276e30(int64_t *argument1)
{
  int *value1;
  int64_t value2;

  value2 = *argument1;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226ea00((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace f4m_142276e30

// @f4 0x142276e70
namespace f4m_142276e70 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226ea00(uint64_t);

void FUN_142276e70(int64_t *argument1)
{
  int *value1;
  int64_t value2;

  value2 = *argument1;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226ea00((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace f4m_142276e70

// @f4 0x142276eb0
namespace f4m_142276eb0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226ea00(uint64_t);

void FUN_142276eb0(int64_t argument1)
{
  int *value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1 + 0x18);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226ea00((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace f4m_142276eb0

// @f4 0x142276ef0
namespace f4m_142276ef0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226e9b0(uint64_t);
extern void FUN_142276bf0(uint64_t);

void FUN_142276ef0(int64_t argument1)
{
  int *value1;
  int64_t value2;

  FUN_142276bf0((uint64_t)(argument1 + 0x20));
  value2 = *(int64_t *)(argument1 + 0x18);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226e9b0((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace f4m_142276ef0

// @f4 0x142276f40
namespace f4m_142276f40 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226e9b0(uint64_t);
extern void FUN_142276bf0(uint64_t);

void FUN_142276f40(int64_t *argument1)
{
  int *value1;
  int64_t value2;
  int64_t value3;

  value2 = *argument1;
  if (value2 != 0) {
    FUN_142276bf0((uint64_t)(value2 + 0x20));
    value3 = *(int64_t *)(value2 + 0x18);
    if (value3 != 0) {
      value1 = (int *)(value3 + 8);
      *value1 = *value1 + -1;
      if (*value1 == 0) {
        FUN_14226e9b0((uint64_t)(value3));
        ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value3));
      }
    }
    ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
  }
  return;
}
}   // namespace f4m_142276f40

// @f4 0x142276fa0
namespace f4m_142276fa0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    Object4* m30; // +0x30
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142edfe48[];
void FUN_14210eae0(void*);
void FUN_14210ecb0(void*);
void FUN_14226e9b0(void*);
void FUN_14226ea00(void*);
void FUN_1422790a0(Object*);
void FUN_14227a500(void*, void*);

void FUN_142276fa0(Object* apArg1)
{
    apArg1->m0 = DAT_142edfe48;
    FUN_1422790a0(apArg1);
    void* value5 = apArg1->m38;
    if (apArg1->m38 != 0)
    {
        void* value2 = apArg1->m38;
        if (--apArg1->m38->m8 == 0)
        {
            FUN_14226ea00(value2);
            DAT_146577eb0->vf12(value2);
        }
        value5 = value2;
    }
    void* value9 = apArg1->m30;
    if (apArg1->m30 != 0)
    {
        void* value6 = apArg1->m30;
        if (--apArg1->m30->m8 == 0)
        {
            FUN_14226e9b0(value6);
            DAT_146577eb0->vf12(value6);
        }
        value9 = value6;
    }
    FUN_14227a500(apArg1->m18, apArg1->m20);
    DAT_146577eb0->vf12(apArg1->m18);
    if (apArg1->m10 != 0)
    {
        FUN_14210ecb0(apArg1->m10);
    }
    FUN_14210eae0(apArg1);
}
}   // namespace f4m_142276fa0
