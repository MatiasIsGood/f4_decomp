// src/f4staging/f4blk_142270000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142278010
namespace f4m_142278010 {
namespace Scaleform {
    class MemoryHeap {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void Free(void* ptr);
    };
}
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
    template <class T> class Ptr {
    public:
        T* pObject;
        ~Ptr() { T* p = pObject; if (p && --p->RefCount == 0) delete p; }
    };
    template <class T> class RangeData { public: char data[24]; };
    template <class T, int Stat> struct AllocatorLH { };
    struct ArrayDefaultPolicy { unsigned long long Capacity; };

    template <class T, class A, class P>
    class ArrayDataBase {
    public:
        T* Data;
        unsigned long long Size;
        P Policy;
        ~ArrayDataBase() throw();
    };

    namespace Render { namespace Text {
        class TextFormat { public: int RefCount; };
        class ParagraphFormat {
        public:
            char pad[8];
            int RefCount;
            ~ParagraphFormat() throw();
            static void operator delete(void* p) { DAT_146577eb0->Free(p); }
        };

        class Paragraph {
        public:
            char pad[0x18];
            Ptr<ParagraphFormat> pFormat;
            ArrayDataBase<RangeData<Ptr<TextFormat> >, AllocatorLH<RangeData<Ptr<TextFormat> >, 2>, ArrayDefaultPolicy> Formats;
            static void operator delete(void* p) { DAT_146577eb0->Free(p); }
        };

        class StyledText {
        public:
            struct ParagraphPtrWrapper {
                Paragraph* pPara;
                                void* FUN_142278010(unsigned int flags);
            };
        };
    }}
}

// src: PC_PDB_2019 0x142278010
void* Scaleform::Render::Text::StyledText::ParagraphPtrWrapper::FUN_142278010(unsigned int flags)
{
    if (pPara)
        delete pPara;
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142278010

// @f4 0x1422780a0
namespace f4m_1422780a0 {
struct Object;

struct Object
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

extern Object* DAT_146577eb0;
void FUN_142276fa0(void*, int);

void* FUN_1422780a0(void* apArg1, int apArg2)
{
    FUN_142276fa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422780a0

// @f4 0x1422780e0
namespace f4m_1422780e0 {
struct Object;

struct Object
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

extern Object* DAT_146577eb0;
void FUN_14226ea00(void*, int);

void* FUN_1422780e0(void* apArg1, int apArg2)
{
    FUN_14226ea00(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422780e0

// @f4 0x1422781a0
namespace f4m_1422781a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {
namespace Text {

class Paragraph
{
public:
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint32_t index;
    uint16_t unknown044;
};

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
    virtual Paragraph* unknown050(uint32_t size, uint32_t alignment);
};

class Allocator
{
public:
    uint8_t unknown000[0x28];
    uint32_t nextIndex;
    Heap* allocator;
};

}
}
}

using namespace Scaleform::Render::Text;

Paragraph* FUN_1422781a0(Allocator* object)
{
    Paragraph* paragraph = object->allocator->unknown050(0x48, 0);
    if (paragraph != NULL)
    {
        paragraph->unknown000 = 0;
        paragraph->unknown008 = 0;
        paragraph->unknown010 = 0;
        paragraph->unknown018 = 0;
        paragraph->unknown020 = 0;
        paragraph->unknown028 = 0;
        paragraph->unknown030 = 0;
        paragraph->unknown038 = 0;
        paragraph->unknown044 = 0;
        uint32_t index = object->nextIndex;
        object->nextIndex = index + 1;
        paragraph->index = index;
        return paragraph;
    }
    return NULL;
}
}   // namespace f4m_1422781a0

// @f4 0x142278220
namespace f4m_142278220 {
// src: PC_PDB_2019 0x142278220
namespace Scaleform {

namespace Render { namespace Text {
class TextFormat
{
public:
    void* vtbl;
    int RefCount;
    void AddRef() { ++RefCount; }
};
} }

template <class C> class Ptr
{
public:
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    C* pObject;
};

class Range
{
public:
    Range(__int64 index, unsigned __int64 length) : Index(index), Length(length) {}
    __int64 Index;
    unsigned __int64 Length;
};

template <class T> class RangeData : public Range
{
public:
    RangeData(const RangeData& r) : Range(r.Index, r.Length), Data(r.Data) {}
    T Data;
};

template <class T, int SID> struct AllocatorLH
{
    static void ConstructArray(void* p, unsigned __int64 count, const T* source)
    {
        T* pdata = (T*)p;
        for (unsigned __int64 i = 0; i < count; ++i, ++source, ++pdata)
            ::new (pdata) T(*source);
    }
};
struct ArrayDefaultPolicy {};

template <class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);
};

template <class T, class Allocator, class SizePolicy> struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void Append(const T other[], unsigned __int64 count)
    {
        if (count)
        {
            unsigned __int64 size = this->Size;
            this->ResizeNoConstruct(this, size + count);
            Allocator::ConstructArray(this->Data + size, count, other);
        }
    }
};

typedef RangeData<Ptr<Render::Text::TextFormat> > RangeT_142278220;
template void ArrayData<RangeT_142278220, AllocatorLH<RangeT_142278220, 2>, ArrayDefaultPolicy>::Append(const RangeT_142278220[], unsigned __int64);

}
}   // namespace f4m_142278220

// @f4 0x142278400
namespace f4m_142278400 {
// src: PC_PDB_2019 0x142278400
// Scaleform::Render::Text::StyledText::AppendNewParagraph(ParagraphFormat const*)

namespace Scaleform {
namespace Render {
namespace Text {

class Allocator;
class Paragraph;
class ParagraphFormat;
class TextFormat;
struct ParagraphFormat_142278400;

struct TextBuffer_142278400 {
    uint16_t* pText;
    uint64_t Size;
    uint64_t Allocated;
    uint64_t GetSize() const { return Size; }
    uint16_t* GetCharPtrAt(uint64_t pos) const {
        if (!pText || pos >= Size) return 0;
        return &pText[pos];
    }
    bool HasTermNull() const {
        uint64_t l = Size;
        return (l > 0 && *GetCharPtrAt(l - 1) == 0);
    }
    uint64_t GetLength() const {
        uint64_t len = Size;
        if (len > 0 && HasTermNull()) --len;
        return len;
    }
};

struct Paragraph_142278400 {
    TextBuffer_142278400 Text;
    ParagraphFormat_142278400* pFormat;
    void* FormatInfo[3];
    uint64_t StartIndex;
    uint32_t UniqueId;
    uint16_t ModCounter;
};

struct ParagraphFormat_142278400 {
    void* pAllocator;
    uint32_t RefCount;
};

struct Allocator_142278400 {
    void* pad00[6];
    uint32_t NextId;
};

struct StyledText_142278400 {
    void* pad00[2];
    void* pTextAllocator;
    void* ParagraphData;
    uint64_t ParagraphCount;
    void* ParagraphCapacity;
    void* pDefaultParagraphFormat;
    void* pDefaultTextFormat;
    unsigned char RTFlags;
};

struct RecycleContext_142278400 { void** vtable; };
struct RecycleVTable_142278400 { void* pad00[0x60 / 8]; void (*recycle)(void*, void*); };

} } }

extern "C" {
    Scaleform::Render::Text::Allocator_142278400* FUN_14227a8c0(void* styledText);
    void FUN_14227fe00(void* self, void* other, uint64_t newCount);
    void FUN_142276bf0(void* obj);
    void FUN_14226e9b0(void* format);
    void FUN_142280220(void* paragraph, void* allocator, const void* format);
    extern Scaleform::Render::Text::RecycleContext_142278400* DAT_146577eb0;
}

struct ParagraphPtrWrapper { Scaleform::Render::Text::Paragraph_142278400* ptr; };

// src: PC_PDB_2019 0x142278400
Scaleform::Render::Text::Paragraph_142278400* STyledText_AppendNewParagraph_142278400(
    Scaleform::Render::Text::StyledText_142278400* self,
    const Scaleform::Render::Text::ParagraphFormat_142278400* pdefParaFmt)
{
    using namespace Scaleform::Render::Text;
    uint64_t sz = self->ParagraphCount;
    uint64_t nextPos = 0;
    if (sz > 0)
    {
        Paragraph_142278400* ppara = ((ParagraphPtrWrapper*)self->ParagraphData)[sz - 1].ptr;
        uint64_t start = ppara->StartIndex;
        uint64_t len = ppara->Text.GetLength();
        nextPos = start + len;
    }

    Allocator_142278400* allocator = FUN_14227a8c0(self);
    void* heap = *(void**)((uint8_t*)allocator + 0x30);
    void** heapVtable = *(void***)heap;
    Paragraph_142278400* newParagraph = (Paragraph_142278400*)
        ((void* (*)(void*, uint32_t, uint32_t))heapVtable[0x50 / 8])(heap, 0x48, 0);
    Paragraph_142278400* allocated = newParagraph;
    if (allocated)
    {
        newParagraph = allocated;
        *(uint64_t*)newParagraph = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 8) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x10) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x18) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x20) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x28) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x30) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x38) = 0;
        *(uint16_t*)((uint8_t*)newParagraph + 0x44) = 0;
        uint32_t id = *(uint32_t*)((uint8_t*)allocator + 0x28);
        *(uint32_t*)((uint8_t*)allocator + 0x28) = id + 1;
        *(uint32_t*)((uint8_t*)newParagraph + 0x40) = id;
    }
    else
    {
        newParagraph = 0;
    }

    uint64_t newCount = self->ParagraphCount + 1;
    FUN_14227fe00(&self->ParagraphData, &self->ParagraphData, newCount);
    ParagraphPtrWrapper* slot = &((ParagraphPtrWrapper*)self->ParagraphData)[self->ParagraphCount - 1];
    if (slot)
    {
        slot->ptr = newParagraph;
    }
    else if (newParagraph)
    {
        FUN_142276bf0((uint8_t*)newParagraph + 0x20);
        ParagraphFormat_142278400* fmt = newParagraph->pFormat;
        if (fmt)
        {
            if (--fmt->RefCount == 0)
            {
                FUN_14226e9b0(fmt);
                ((RecycleVTable_142278400*)DAT_146577eb0->vtable)->recycle(DAT_146577eb0, fmt);
            }
        }
        ((RecycleVTable_142278400*)DAT_146577eb0->vtable)->recycle(DAT_146577eb0, newParagraph);
    }

    Paragraph_142278400* result = ((ParagraphPtrWrapper*)self->ParagraphData)[self->ParagraphCount - 1].ptr;
    const ParagraphFormat_142278400* format = pdefParaFmt;
    if (!format) format = (const ParagraphFormat_142278400*)self->pDefaultParagraphFormat;
    FUN_142280220(result, self->pTextAllocator, format);
    result->StartIndex = nextPos;
    return result;
}
}   // namespace f4m_142278400

// @f4 0x142278580
namespace f4m_142278580 {
// src: PC_PDB_2019 0x142278580
// Scaleform::Render::Text::Paragraph::AppendPlainText(Allocator*, char const*, UPInt)
// Recovered from upstream: Scaleform/Render/Text/Text_StyledText.cpp

namespace Scaleform {

template<class T> class Ptr { void* p; };
template<class T> class RangeData {};
struct ArrayDefaultPolicy {};
template<class T, unsigned N, class P> class ArrayLH {};
template<class T, class A> class RangeDataArray {
    unsigned char storage[24];
public:
    void ExpandRange(long long, unsigned long long);
};

namespace UTF8Util {
    long long GetLength(char const*, long long);
    unsigned long long DecodeString(wchar_t*, char const*, long long);
}

namespace Render { namespace Text {

class Allocator;
class TextFormat;

class Paragraph {
    class TextBuffer {
    public:
        wchar_t* pText;
        unsigned long long Size;
        unsigned long long Allocated;
        wchar_t* CreatePosition(Allocator*, unsigned long long, unsigned long long);

        unsigned long long GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(unsigned long long pos) const
        {
            if (!pText || pos >= Size) return 0;
            return &pText[pos];
        }
    };
    TextBuffer Text;
    unsigned long long pFormat;
    RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> >, 2, ArrayDefaultPolicy> > FormatInfo;
    unsigned long long StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;

    bool HasTermNull() const
    {
        unsigned long long l = Text.GetSize();
        return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
    }
    unsigned long long GetSize() const { return Text.GetSize(); }
    unsigned long long GetLength() const
    {
        unsigned long long len = GetSize();
        if (len > 0 && HasTermNull())
            --len;
        return len;
    }
    wchar_t* CreatePosition(Allocator* pallocator, unsigned long long pos, unsigned long long length)
    {
        if (length == 0) return 0;
        wchar_t* p = Text.CreatePosition(pallocator, pos, length);
        FormatInfo.ExpandRange((long long)pos, length);
        ++ModCounter;
        return p;
    }

public:
    void AppendPlainText(Allocator*, char const*, unsigned long long);
};

void Paragraph::AppendPlainText(Allocator* pallocator, char const* putf8str, unsigned long long utf8StrSize)
{
    if (utf8StrSize > 0)
    {
        unsigned long long length;
        if (utf8StrSize == (unsigned long long)-1)
            length = (unsigned long long)UTF8Util::GetLength(putf8str, -1);
        else
            length = (unsigned long long)UTF8Util::GetLength(putf8str, (long long)utf8StrSize);

        wchar_t* p = CreatePosition(pallocator, GetLength(), length);
        if (p)
        {
            UTF8Util::DecodeString(p, putf8str, (long long)utf8StrSize);
            ++ModCounter;
        }
    }
}

} } } // Render::Text::Scaleform
}   // namespace f4m_142278580

// @f4 0x142278650
namespace f4m_142278650 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142278650
typedef __int64 ptrdiff_t;
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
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
struct AllocInfo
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
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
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
    void ExpandRange(SPInt startPos, UPInt length);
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
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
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
        wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length);
        static UPInt StrLen(const wchar_t* ptext);
    };
public:
    bool HasTermNull() const;
public:
    UPInt GetLength() const;
    UPInt GetSize() const       { return Text.GetSize(); }
    wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length = 1);
    void AppendPlainText(Allocator* pallocator, const wchar_t* pstr, UPInt length = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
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
UPInt Paragraph::TextBuffer::StrLen(const wchar_t* ptext)
{
    UPInt i = 0;
    while (ptext[i] != 0)
        ++i;
    return i;
}
// @f4-second-body 0x14227a2d0
wchar_t* Paragraph::CreatePosition(Allocator* pallocator, UPInt pos, UPInt length)
{
    if (length == 0)
        return 0;
    wchar_t* p = Text.CreatePosition(pallocator, pos, length);
    FormatInfo.ExpandRange(pos, length);
    ++ModCounter;
    return p;
}
void Paragraph::AppendPlainText(Allocator* pallocator, const wchar_t* pstr, UPInt length)
{
    if (length > 0)
    {
        if (length == Scaleform::UInt64(0xFFFFFFFFFFFFFFFF))
            length = TextBuffer::StrLen(pstr);
        wchar_t* p = CreatePosition(pallocator, GetLength(), length);
        if (p)
        {
            memcpy(p, pstr, length * sizeof(wchar_t));
            ++ModCounter;
        }
    }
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
}}}
}   // namespace f4m_142278650

// @f4 0x142278730
namespace f4m_142278730 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
namespace Text {

class TextFormat;
class ParagraphFormat;

class StyledText {
public:
    enum NewLinePolicy {
        NewLinePolicy_None
    };

    uint8_t unknown000[0x30];
    const ParagraphFormat* pDefaultParagraphFormat;
    const TextFormat* pDefaultTextFormat;
    uint8_t unknown040[0x8];

    uint64_t AppendString(const char* putf8String, uint64_t stringSize, NewLinePolicy newLinePolicy, const TextFormat* pTextFormat, const ParagraphFormat* pParagraphFormat);
};

}
}
}

using Scaleform::Render::Text::StyledText;

uint64_t FUN_142278730(StyledText* object, const char* putf8String, uint64_t stringSize, StyledText::NewLinePolicy newLinePolicy)
{
    const Scaleform::Render::Text::ParagraphFormat* paragraphFormat = object->pDefaultParagraphFormat;
    const Scaleform::Render::Text::TextFormat* textFormat = object->pDefaultTextFormat;
    return object->AppendString(putf8String, stringSize, newLinePolicy, textFormat, paragraphFormat);
}
}   // namespace f4m_142278730

// @f4 0x142278750
namespace f4m_142278750 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142278750
typedef __int64 ptrdiff_t;
extern "C" void* memmove(void* dst, const void* src, size_t count);
extern "C" size_t strlen(const char* str);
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
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void* __stdcall Realloc(void *p, UPInt newSize)         { return DAT_146577eb0->Realloc(p, newSize); }
};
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
class ConstructorPOD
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
    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;
    public:
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        ValueType* operator->() const   { ((void)0); return &(*pArray)[CurIndex]; }
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
    Iterator Last()  { return Iterator(this, (SPInt)GetSize() - 1); }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
inline UPInt __cdecl SFstrlen(const char* str)
{
    return strlen(str);
}
}
namespace Scaleform {
namespace UTF8Util {
    UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);
    inline UInt32 DecodeNextChar(const char** putf8Buffer)
    {
        UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
        if (ch == 0)
            (*putf8Buffer)--;
        return ch;
    }
}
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
public:
     virtual ~RefCountNTSImplCore();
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
    void ExpandRange(SPInt startPos, UPInt length);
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
private:
    struct TableType
    {
    };
    TableType*  pTable;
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
public:
    struct HashFunctor
    {
    };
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
public:
    struct HashFunctor
    {
    };
};
template <class T>
class PtrCompare
{
};
class Allocator : public RefCountBaseNTS<Allocator, StatRender_Text_Mem>
{
protected:
    typedef HashSetLH<PtrCompare<TextFormat*>, TextFormat::HashFunctor,
                       TextFormat::HashFunctor, StatRender_Text_Mem> TextFormatStorageType;
    typedef HashSetLH<PtrCompare<ParagraphFormat*>, ParagraphFormat::HashFunctor,
                       ParagraphFormat::HashFunctor, StatRender_Text_Mem> ParagraphFormatStorageType;
    TextFormatStorageType       TextFormatStorage;
    ParagraphFormatStorageType  ParagraphFormatStorage;
    unsigned                    TextFormatStorageCap;
    unsigned                    ParagraphFormatStorageCap;
    UInt32                      NewParagraphId;
    MemoryHeap*                 pHeap;
public:
    wchar_t* AllocText(UPInt numChar)
    {
        return (wchar_t*)Scaleform::Memory::AllocInHeap((pHeap),(numChar * sizeof(wchar_t)));
    }
    wchar_t* ReallocText(wchar_t* pstr, UPInt oldLength, UPInt newLength)
    {
        (oldLength);
        if (!pstr) return AllocText(newLength);
        return (wchar_t*)Scaleform::Memory::Realloc((pstr),(newLength*sizeof(wchar_t)));
    }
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
        wchar_t* ToWStr() const
        {
            return pText;
        }
        UPInt GetSize() const { return Size; }
        inline const wchar_t* GetCharPtrAt(UPInt pos) const { if (!pText || pos >= Size) return 0; return &pText[pos]; }
        wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length);
    };
public:
    void SetStartIndex(UPInt i) { StartIndex = i; }
    void AppendTermNull(Allocator* pallocator, const TextFormat* pdefTextFmt);
    void RemoveTermNull();
    inline bool HasTermNull() const { UPInt l = Text.GetSize(); return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0'); }
public:
    UPInt GetStartIndex() const { return StartIndex; }
    // src: Scaleform GFx 4.3.28 Src/Render/Text/Text_StyledText.cpp (inlined in game listing; no call)
    inline UPInt GetLength() const { UPInt len = GetSize(); if (len > 0 && HasTermNull()) --len; return len; }
    UPInt GetSize() const       { return Text.GetSize(); }
    wchar_t*       GetText()        { return Text.ToWStr(); }
    // src: Scaleform GFx 4.3.28 Src/Render/Text/Text_StyledText.cpp (inlined in game listing; no call)
    inline wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length = 1) { if (length == 0) return 0; wchar_t* p = Text.CreatePosition(pallocator, pos, length); FormatInfo.ExpandRange(pos, length); ++ModCounter; return p; }
    void SetTextFormat(Allocator* pallocator, const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        Paragraph* GetPtr() { return pPara; }
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;
public:
    enum NewLinePolicy
    {
        NLP_CompressCRLF,
        NLP_ReplaceCRLF,
        NLP_IgnoreCRLF
    };
    UPInt AppendString(const char* putf8String, UPInt stringSize,
        NewLinePolicy newLinePolicy,
        const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);
    bool IsNewLine0D() const   { return (RTFlags & (RTFlags_NewLine0D)) != 0; }
    unsigned char NewLineChar() const { return IsNewLine0D() ? '\r' : '\n'; }
    void CheckIntegrity() const {}
protected:
    void SetMayHaveUrl()        { RTFlags |= RTFlags_MayHaveUrl; }
    Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);
    inline Paragraph* GetLastParagraph() { ParagraphsIterator paraIter = Paragraphs.Last(); if (!paraIter.IsFinished()) return paraIter->GetPtr(); return 0; }
    virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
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

UPInt StyledText::AppendString(const char* putf8String, UPInt stringSize,
                                  NewLinePolicy newLinePolicy,
                                  const TextFormat* pdefTextFmt,
                                  const ParagraphFormat* pdefParaFmt)
{
    const char* pbegin = putf8String;
    if (stringSize == Scaleform::UInt64(0xFFFFFFFFFFFFFFFF))
        stringSize = SFstrlen(putf8String);
    const char* pend = pbegin + stringSize;
    UInt32 uniChar = 0;
    UPInt totalAppenededLen = 0;
    UPInt curOffset;
    Paragraph* ppara = GetLastParagraph();
    if (!ppara)
        curOffset = 0;
    else
        curOffset = ppara->GetStartIndex();
    OnTextInserting(curOffset, stringSize, putf8String);
    unsigned i = 0;
    do
    {
        UPInt posInPara;
        UPInt startOffset = curOffset;
        if (i++ > 0 || ppara == 0)
        {
            ppara = AppendNewParagraph(pdefParaFmt);
            posInPara = 0;
            ppara->SetStartIndex(startOffset);
        }
        else
        {
            ppara->RemoveTermNull();
            posInPara = ppara->GetLength();
        }
        UPInt paraLength = 0;
        const char* pstr = pbegin;
        UInt32 prevUniChar = uniChar;
        for (uniChar = ~0u; pstr < pend && uniChar != 0; )
        {
            UInt32 newUniChar = UTF8Util::DecodeNextChar(&pstr);
            if (newLinePolicy == NLP_CompressCRLF && prevUniChar == '\r' && paraLength == 0)
            {
                prevUniChar = ~0u;
                if (newUniChar == '\n')
                {
                    ++pbegin;
                    continue;
                }
            }
            uniChar = newUniChar;
            if (uniChar == '\n' || uniChar == '\r')
                break;
            ++paraLength;
        }
        if (uniChar == '\n' || uniChar == '\r')
            ++paraLength;
        if (paraLength > 0)
        {
            wchar_t* pwstr = ppara->CreatePosition(pTextAllocator, posInPara, paraLength);
            pstr = pbegin;
            for (uniChar = ~0u; pstr < pend && uniChar != 0; )
            {
                uniChar = UTF8Util::DecodeNextChar(&pstr);
                if (uniChar == '\r' || uniChar == '\n')
                    uniChar = NewLineChar();
                *pwstr++ = (wchar_t)uniChar;
                if (uniChar == NewLineChar())
                    break;
            }
            ppara->SetTextFormat(pTextAllocator, *pdefTextFmt, posInPara, Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
            pbegin = pstr;
            curOffset += paraLength + posInPara;
            totalAppenededLen += paraLength;
        }
    } while(pbegin < pend && uniChar != 0);
    if (uniChar == NewLineChar())
        ppara = AppendNewParagraph(pdefParaFmt);
    ppara->AppendTermNull(pTextAllocator, pdefTextFmt);
    if (pdefTextFmt->IsUrlSet())
        SetMayHaveUrl();
    CheckIntegrity();
    return totalAppenededLen;
}
}}}
}   // namespace f4m_142278750

// @f4 0x142278a80
namespace f4m_142278a80 {
namespace Scaleform { namespace Render { namespace Text {

class TextFormat;
class ParagraphFormat;

class StyledText
{
public:
    enum NewLinePolicy
    {
        NewLine_None,
        NewLine_Default
    };

    unsigned __int64 AppendString(wchar_t const* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy,
                                  TextFormat const* pTextFormat, ParagraphFormat const* pParagraphFormat);
    unsigned __int64 AppendString(wchar_t const* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy);

    void* unk00;
    void* unk08;
    void* pTextAllocator;
    void* unk18;
    void* unk20;
    void* unk28;
    ParagraphFormat* pDefaultParagraphFormat;
    TextFormat* pDefaultTextFormat;
    unsigned char RTFlags;
};

} } }

// src: PC_PDB_2019 0x142278a80
unsigned __int64 Scaleform::Render::Text::StyledText::AppendString(wchar_t const* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy)
{
    ParagraphFormat const* pParagraphFormat = pDefaultParagraphFormat;
    TextFormat const* pTextFormat = pDefaultTextFormat;
    return AppendString(pstr, length, newLinePolicy, pTextFormat, pParagraphFormat);
}
}   // namespace f4m_142278a80

// @f4 0x142278aa0
namespace f4m_142278aa0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142278aa0
typedef __int64 ptrdiff_t;
extern "C" void* memmove(void* dst, const void* src, size_t count);
extern "C" void* memcpy(void* dst, const void* src, size_t count);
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
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void* __stdcall Realloc(void *p, UPInt newSize)         { return DAT_146577eb0->Realloc(p, newSize); }
};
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
class ConstructorPOD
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
    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;
    public:
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        ValueType* operator->() const   { ((void)0); return &(*pArray)[CurIndex]; }
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
    Iterator Last()  { return Iterator(this, (SPInt)GetSize() - 1); }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
UPInt    __cdecl SFwcslen(const wchar_t* str);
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
public:
     virtual ~RefCountNTSImplCore();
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
    void ExpandRange(SPInt startPos, UPInt length);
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
private:
    struct TableType
    {
    };
    TableType*  pTable;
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
public:
    struct HashFunctor
    {
    };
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
public:
    struct HashFunctor
    {
    };
};
template <class T>
class PtrCompare
{
};
class Allocator : public RefCountBaseNTS<Allocator, StatRender_Text_Mem>
{
protected:
    typedef HashSetLH<PtrCompare<TextFormat*>, TextFormat::HashFunctor,
                       TextFormat::HashFunctor, StatRender_Text_Mem> TextFormatStorageType;
    typedef HashSetLH<PtrCompare<ParagraphFormat*>, ParagraphFormat::HashFunctor,
                       ParagraphFormat::HashFunctor, StatRender_Text_Mem> ParagraphFormatStorageType;
    TextFormatStorageType       TextFormatStorage;
    ParagraphFormatStorageType  ParagraphFormatStorage;
    unsigned                    TextFormatStorageCap;
    unsigned                    ParagraphFormatStorageCap;
    UInt32                      NewParagraphId;
    MemoryHeap*                 pHeap;
public:
    wchar_t* AllocText(UPInt numChar)
    {
        return (wchar_t*)Scaleform::Memory::AllocInHeap((pHeap),(numChar * sizeof(wchar_t)));
    }
    wchar_t* ReallocText(wchar_t* pstr, UPInt oldLength, UPInt newLength)
    {
        (oldLength);
        if (!pstr) return AllocText(newLength);
        return (wchar_t*)Scaleform::Memory::Realloc((pstr),(newLength*sizeof(wchar_t)));
    }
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
        wchar_t* ToWStr() const
        {
            return pText;
        }
        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const;
        wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length);
    };
public:
    void SetStartIndex(UPInt i) { StartIndex = i; }
    void AppendTermNull(Allocator* pallocator, const TextFormat* pdefTextFmt);
    void RemoveTermNull();
    bool HasTermNull() const;
public:
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetLength() const;
    UPInt GetSize() const       { return Text.GetSize(); }
    wchar_t*       GetText()        { return Text.ToWStr(); }
    wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length = 1);
    void SetTextFormat(Allocator* pallocator, const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
    void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        Paragraph* GetPtr() { return pPara; }
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;
public:
    enum NewLinePolicy
    {
        NLP_CompressCRLF,
        NLP_ReplaceCRLF,
        NLP_IgnoreCRLF
    };
    UPInt AppendString(const wchar_t* pstr, UPInt length,
        NewLinePolicy newLinePolicy,
        const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);
    bool IsNewLine0D() const   { return (RTFlags & (RTFlags_NewLine0D)) != 0; }
    unsigned char NewLineChar() const { return IsNewLine0D() ? '\r' : '\n'; }
    void CheckIntegrity() const {}
protected:
    void SetMayHaveUrl()        { RTFlags |= RTFlags_MayHaveUrl; }
    Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);
    Paragraph*       GetLastParagraph();
    virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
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
// @f4-second-body 0x14227a350
wchar_t* Paragraph::TextBuffer::CreatePosition
(Allocator* pallocator, UPInt pos, UPInt length)
{
    if (Allocated < Size + length)
    {
        pText = pallocator->ReallocText(pText, Allocated, Size + length);
        Allocated = Size + length;
    }
    if (Size - pos > 0)
    {
        memmove(pText + pos + length, pText + pos, (Size - pos)*sizeof(wchar_t));
    }
    Size += length;
    return pText + pos;
}
// @f4-second-body 0x14227a2d0
wchar_t* Paragraph::CreatePosition(Allocator* pallocator, UPInt pos, UPInt length)
{
    if (length == 0)
        return 0;
    wchar_t* p = Text.CreatePosition(pallocator, pos, length);
    FormatInfo.ExpandRange(pos, length);
    ++ModCounter;
    return p;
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
Paragraph* StyledText::GetLastParagraph()
{
    ParagraphsIterator paraIter = Paragraphs.Last();
    if (!paraIter.IsFinished())
    {
        return paraIter->GetPtr();
    }
    return 0;
}
UPInt StyledText::AppendString(const wchar_t* pstr, UPInt length,
                                  NewLinePolicy newLinePolicy,
                                  const TextFormat* pdefTextFmt,
                                  const ParagraphFormat* pdefParaFmt)
{
    UInt32 uniChar = 0;
    if (length == Scaleform::UInt64(0xFFFFFFFFFFFFFFFF))
        length = SFwcslen(pstr);
    const wchar_t* pend = pstr + length;
    UPInt curOffset;
    Paragraph* ppara = GetLastParagraph();
    if (!ppara)
        curOffset = 0;
    else
        curOffset = ppara->GetStartIndex();
    OnTextInserting(curOffset, length, pstr);
    UPInt totalAppenededLen = 0;
    unsigned i = 0;
    do
    {
        UPInt posInPara;
        UPInt startOffset = curOffset;
        if (i++ > 0 || ppara == 0)
        {
            ppara = AppendNewParagraph(pdefParaFmt);
            posInPara = 0;
            ppara->SetStartIndex(startOffset);
        }
        else
        {
            ppara->RemoveTermNull();
            posInPara = ppara->GetLength();
            if (posInPara == 0 && pdefParaFmt)
            {
                ppara->SetFormat(pTextAllocator, *pdefParaFmt);
            }
        }
        UPInt paraLength = 0;
        if (newLinePolicy == NLP_CompressCRLF && uniChar == '\r' && pstr[0] == '\n')
        {
            ++pstr;
            --length;
            if (length == 0)
                break;
        }
        for(; paraLength < length; ++paraLength)
        {
            uniChar = pstr[paraLength];
            if (uniChar == '\n' || uniChar == '\r' || uniChar == '\0')
                break;
        }
        if (uniChar == '\n' || uniChar == '\r')
            ++paraLength;
        wchar_t* pwstr = ppara->CreatePosition(pTextAllocator, posInPara, paraLength);
        memcpy(pwstr, pstr, paraLength * sizeof(wchar_t));
        pstr += paraLength;
        length -= paraLength;
        if ((uniChar == '\n' || uniChar == '\r') && uniChar != NewLineChar())
        {
            UPInt l = ppara->GetLength();
            if (l > 0)
            {
                wchar_t* p = ppara->GetText();
                p[l - 1] = NewLineChar();
            }
            uniChar = NewLineChar();
        }
        ppara->SetTextFormat(pTextAllocator, *pdefTextFmt, posInPara, Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
        curOffset += paraLength + posInPara;
        totalAppenededLen += paraLength;
    } while(pstr < pend && uniChar != '\0');
    if (uniChar == NewLineChar())
        ppara = AppendNewParagraph(pdefParaFmt);
    ppara->AppendTermNull(pTextAllocator, pdefTextFmt);
    if (pdefTextFmt->IsUrlSet())
        SetMayHaveUrl();
    CheckIntegrity();
    return totalAppenededLen;
}
}}}
}   // namespace f4m_142278aa0

// @f4 0x142278e60
namespace f4m_142278e60 {
// src: PC_PDB_2019 0x142278e60
// Scaleform::Render::Text::Paragraph::AppendTermNull(Allocator*, const TextFormat*)
// Recovered from upstream Scaleform/Render/Text/Text_StyledText.cpp

namespace Scaleform {
namespace Render {
namespace Text {

class Allocator;
class TextFormat;

class TextFormat
{
public:
    void* unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
};

struct FormatAllocator_142278e60
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void deallocate(TextFormat* format);
};

extern FormatAllocator_142278e60* DAT_146577eb0;

void FUN_14226ea00(TextFormat* format);

struct RangeData_142278e60
{
    uint64_t start;
    uint64_t count;
    TextFormat* format;
};

struct RangeDataArray_142278e60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t Count() const { return unk08; }
};

class Paragraph
{
    wchar_t* pText;
    uint64_t Size;
    uint64_t Allocated;
    uint64_t pFormat;
    RangeDataArray_142278e60 FormatInfo;
    uint64_t StartIndex;
    uint32_t UniqueId;
    uint16_t ModCounter;

    uint64_t GetSize() const { return Size; }
    const wchar_t* GetCharPtrAt(uint64_t pos) const
    {
        if (!pText || pos >= Size) return 0;
        return &pText[pos];
    }
    bool HasTermNull() const
    {
        uint64_t l = GetSize();
        return (l > 0 && *GetCharPtrAt(l - 1) == 0);
    }
    uint64_t GetLength() const
    {
        uint64_t len = GetSize();
        if (len > 0 && HasTermNull())
            --len;
        return len;
    }
public:
    void AppendTermNull(Allocator* allocator, const TextFormat* format);
};

wchar_t* FUN_14227a350(Paragraph* paragraph, Allocator* allocator, uint64_t position, uint64_t count);
void FUN_14227a620(RangeDataArray_142278e60* ranges, int64_t start, uint64_t count);
void FUN_1422804d0(RangeDataArray_142278e60* ranges, const RangeData_142278e60* range);
TextFormat* FUN_14226ef60(Allocator* allocator, const TextFormat* format);

void Paragraph::AppendTermNull(Allocator* allocator, const TextFormat* format)
{
    if (!HasTermNull())
    {
        uint64_t pos = GetLength();
        wchar_t* p = FUN_14227a350(this, allocator, pos, 1);
        FUN_14227a620(&FormatInfo, (int64_t)pos, 1);
        ++ModCounter;
        if (p)
        {
            *p = 0;
            if (FormatInfo.Count() == 0 && format)
            {
                TextFormat* newFormat = FUN_14226ef60(allocator, format);
                RangeData_142278e60 range;
                range.start = pos;
                range.count = 1;
                TextFormat* kept = newFormat;
                if (kept) ++kept->refCount;
                range.format = kept;
                FUN_1422804d0(&FormatInfo, &range);
                TextFormat* released = range.format;
                if (released)
                {
                    if (--released->refCount == 0)
                    {
                        FUN_14226ea00(released);
                        DAT_146577eb0->deallocate(released);
                    }
                }
                if (kept)
                {
                    if (--kept->refCount == 0)
                    {
                        FUN_14226ea00(kept);
                        DAT_146577eb0->deallocate(kept);
                    }
                }
            }
        }
    }
}

} } }
}   // namespace f4m_142278e60

// @f4 0x142278fc0
namespace f4m_142278fc0 {
namespace Scaleform { namespace Render { namespace Text {

class Allocator;

class Paragraph
{
public:
    class TextBuffer
    {
    public:
        wchar_t* CreatePosition(Allocator* pallocator, unsigned __int64 pos, unsigned __int64 length);
        void AppendTrailingNull(Allocator* pallocator);

        wchar_t* pText;                 // 0x00
        unsigned __int64 Size;          // 0x08
        unsigned __int64 Allocated;     // 0x10
    };
};

// src: PC_PDB_2019 0x142278fc0
void Paragraph::TextBuffer::AppendTrailingNull(Allocator* pallocator)
{
    if (Size != 0 && Size < Allocated)
    {
        pText[Size] = 0;
        ++Size;
    }
    else
    {
        wchar_t* p = CreatePosition(pallocator, Size, 1);
        if (p)
            *p = 0;
    }
}

}}}
}   // namespace f4m_142278fc0
