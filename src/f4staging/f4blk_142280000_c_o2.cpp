// src/f4staging/f4blk_142280000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14228c080
namespace f4m_14228c080 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual bool unknown010() = 0;
};

struct DocView
{
    uint8_t unknown000[0xd8];
    Interface* unknown0d8;
};

bool FUN_14228c080(const DocView* object)
{
    Interface* iface = object->unknown0d8;
    if (iface != NULL && !iface->unknown010())
        return false;
    return true;
}
}   // namespace f4m_14228c080

// @f4 0x14228c6b0
namespace f4m_14228c6b0 {
struct FixedWStr {
    unsigned short Data[24]; // +0x00
    unsigned char Len;       // +0x30
};

struct WStrRef {
    const unsigned short* pStr; // +0x00
    unsigned __int64 Len;       // +0x08
};

static inline int CompareWStr2(const unsigned short* s1, unsigned __int64 len1, const unsigned short* s2, unsigned __int64 len2) {
    if (len1) {
        int ilen2 = static_cast<int>(len2);
        int ilen1 = static_cast<int>(len1);
        unsigned int c1, c2;
        do {
            c1 = *s1++;
            c2 = *s2++;
            --len1;
        } while (len1 && c1 && c1 == c2 && --len2);
        if (c1 == c2 && len2)
            return ilen1 - ilen2;
        return static_cast<int>(c1) - static_cast<int>(c2);
    }
    return -static_cast<int>(len2);
}

int LessWStr_14228c6b0(const FixedWStr& a, const WStrRef& b) {
    return (-CompareWStr2(b.pStr, b.Len, a.Data, a.Len)) < 0;
}
}   // namespace f4m_14228c6b0

// @f4 0x14228c7d0
namespace f4m_14228c7d0 {
namespace Scaleform
{
namespace Render
{
namespace Text
{

// Layout per the 2019-10-20 PC development build symbols.
class DocView
{
public:
    // 0x00: RefCountBase<DocView,74>
    void *unk00;
    void *unk08;
    // 0x10: Ptr<DocView::DocumentText>
    void *pDocument;
    // 0x18: Ptr<FontManagerBase>
    void *pFontManager;
    // 0x20: Ptr<DocView::DocumentListener>
    void *pDocumentListener;
    // 0x28: DocView::HighlightDescLoc *
    void *pHighlight;
    // 0x30: DocView::ImageSubstitutor *
    void *pImageSubstitutor;
    unsigned __int64 BeginSelection;
    unsigned __int64 EndSelection;
    // 0x50: LineBuffer (96 bytes)
    unsigned __int64 mLineBuffer00;
    unsigned __int64 mLineBuffer08;
    unsigned __int64 mLineBuffer10;
    unsigned __int64 mLineBuffer18;
    unsigned __int64 mLineBuffer20;
    unsigned __int64 mLineBuffer28;
    unsigned __int64 mLineBuffer30;
    unsigned __int64 mLineBuffer38;
    unsigned __int64 mLineBuffer40;
    unsigned __int64 mLineBuffer48;
    unsigned __int64 mLineBuffer50;
    unsigned __int64 mLineBuffer58;
    // 0xA0: Rect<float> ViewRect
    float ViewRect00;
    float ViewRect04;
    float ViewRect08;
    float ViewRect0C;
    unsigned int TextWidth;
    unsigned int TextHeight;
    unsigned int MaxLength;
    // 0xCC: CachedPrimValue<unsigned int> MaxVScroll (12 bytes)
    unsigned int MaxVScroll00;
    unsigned int MaxVScroll04;
    unsigned int MaxVScroll08;
    // 0xD8: Ptr<EditorKitBase>
    void *pEditorKit;
    // 0xE0: TextFilter Filter (80 bytes)
    unsigned __int64 Filter00;
    unsigned __int64 Filter08;
    unsigned __int64 Filter10;
    unsigned __int64 Filter18;
    unsigned __int64 Filter20;
    unsigned __int64 Filter28;
    unsigned __int64 Filter30;
    unsigned __int64 Filter38;
    unsigned __int64 Filter40;
    unsigned __int64 Filter48;
    // 0x130: Ptr<Scaleform::Log>
    void *pLog;
    unsigned long BorderColor;
    unsigned long BackgroundColor;
    unsigned short FormatCounter;
    unsigned short FontScaleFactor;
    float Outline;
    unsigned char Flags;
    unsigned char AlignProps;
    unsigned char FlagsEx;
    unsigned char RTFlags;

    virtual void OnDocumentChanged(unsigned int notifyMask);
};

static_assert(offsetof(DocView, RTFlags) == 0x14b, "");
static_assert(sizeof(DocView) == 336, "");

// src: PC_PDB_2019 0x14228c7d0
void DocView::OnDocumentChanged(unsigned int notifyMask)
{
    if (notifyMask & (1 << 8))
        RTFlags |= 2;
    else
        RTFlags |= 1;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14228c7d0

// @f4 0x14228c7f0
namespace f4m_14228c7f0 {
namespace Scaleform { namespace Render { namespace Text {

struct Paragraph
{
    char pad[0x40];
    uint32_t UniqueId;
};

struct Line
{
    uint32_t Flags;
    uint32_t ParagraphId;
    uint32_t Invalid;
    char pad[0x10];
    uint32_t ParaId2;
    bool IsData() const { return (Flags >> 31) & 1; }
    uint32_t GetParagraphId() const { return IsData() ? ParagraphId : ParaId2; }
    void Invalidate() { if (IsData()) Invalid |= 0xffffff; else Invalid = 0xffffffff; }
};

struct LineBuffer
{
    Line** Lines;
    uint64_t Size;
    struct Iterator
    {
        LineBuffer* pBuf;
        unsigned Index;
        Iterator(LineBuffer* b) : pBuf(b), Index(0) {}
        bool IsFinished() const { return !pBuf || (uint64_t)Index >= pBuf->Size || (int)Index < 0; }
        Line* GetLine() const { return pBuf->Lines[Index]; }
        void Next() { if ((uint64_t)Index < pBuf->Size) ++Index; }
    };
};

class DocView
{
public:
    char pad[0x48];
    LineBuffer mLineBuffer;
    char pad2[0x14b - 0x60];
    uint8_t RTFlags;
    virtual void OnDocumentParagraphRemoving(const Paragraph& para);
};

// src: PC_PDB_2019 0x14228c7f0
void DocView::OnDocumentParagraphRemoving(const Paragraph& para)
{
    LineBuffer::Iterator it(&mLineBuffer);
    bool found = false;
    while (!it.IsFinished())
    {
        Line* line = it.GetLine();
        if (para.UniqueId == line->GetParagraphId())
        {
            found = true;
            line->Invalidate();
        }
        else if (found)
            break;
        it.Next();
    }
    RTFlags |= 1;
}

}}}
}   // namespace f4m_14228c7f0

// @f4 0x14228c880
namespace f4m_14228c880 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void FUN_14228c880(Object* apArg1)
{
    apArg1->m48->vf2();
}
}   // namespace f4m_14228c880

// @f4 0x14228c890
namespace f4m_14228c890 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
};


void FUN_14228c890(Object* apArg1)
{
    apArg1->m48->vf1(2);
}
}   // namespace f4m_14228c890

// @f4 0x14228c8a0
namespace f4m_14228c8a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
};


void FUN_14228c8a0(Object* apArg1)
{
    apArg1->m48->vf1(2);
}
}   // namespace f4m_14228c8a0

// @f4 0x14228c8b0
namespace f4m_14228c8b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
};


void FUN_14228c8b0(Object* apArg1)
{
    apArg1->m48->vf1(2);
}
}   // namespace f4m_14228c8b0

// @f4 0x14228ca70
namespace f4m_14228ca70 {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array (SF_Array.h): removing one element; removing the last one clears the array.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace Render { namespace Text {
class DocView
{
public:
    class ImageSubstitutor
    {
    public:
        struct Element
        {
            char Unk00[0x28];   // field names not known
            Ptr<RefCountNTSImpl> pImageDesc;
            UPInt Unk30;
        };
    };
};
} }

// src: PC_PDB_2019 0x14228ca70
template void ArrayBase<ArrayData<Render::Text::DocView::ImageSubstitutor::Element, AllocatorLH<Render::Text::DocView::ImageSubstitutor::Element, 2>, ArrayDefaultPolicy> >::RemoveAt(UPInt index);

}
}   // namespace f4m_14228ca70

// @f4 0x14228cb00
namespace f4m_14228cb00 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14228cb00
extern "C" void* memmove(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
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
public:
     void    Release() const;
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
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline bool operator == (C *pother) const              { return pObject == pother; }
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
public:
    static void ConstructArray(void* p, UPInt count);
    static void Destruct(T* p)
    {
        p->~T();
        (p);
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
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
    typedef Allocator                                   AllocatorType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef typename ArrayData::AllocatorType   AllocatorType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void    RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            AllocatorType::Destruct(Data.Data + index);
            AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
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
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    struct ImageSubstitutor : public NewOverrideBase<StatRender_Text_Mem>
    {
        struct Element
        {
            wchar_t                 SubString[20];
            Ptr<ImageDesc>  pImageDesc;
            UByte                   SubStringLen;
        };
        ArrayLH<Element>           Elements;
        void RemoveImageDesc(ImageDesc*);
    };
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
void DocView::ImageSubstitutor::RemoveImageDesc(ImageDesc* pimgDesc)
{
    for(UPInt i = 0; i < Elements.GetSize();)
    {
        if (Elements[i].pImageDesc == pimgDesc)
            Elements.RemoveAt(i);
        else
            ++i;
    }
}
}}}
}   // namespace f4m_14228cb00

// @f4 0x14228cbc0
namespace f4m_14228cbc0 {
struct BufferOwner_14228cbc0 {
    uint64_t unk00;      
    uint64_t unk08;      
    char* buffer;        
};

void FUN_14227f040(char* buffer, const char* begin, size_t length);
void* FUN_14227df20(char* buffer, const char* arg2, const char* begin, void* arg5, uint32_t flag);

void* FUN_14228cbc0(BufferOwner_14228cbc0* owner, const char* arg2, const char* begin, const char* end, void* arg5)
{
    size_t length = end >= begin ? (size_t)(end - begin) : 0;
    FUN_14227f040(owner->buffer, begin, length);
    return FUN_14227df20(owner->buffer, arg2, begin, arg5, 1);
}
}   // namespace f4m_14228cbc0

// @f4 0x14228cc20
namespace f4m_14228cc20 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc;
}
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
namespace Render {
namespace Text {
class DocView
{
public:
    struct ImageSubstitutor
    {
    public:
        struct Element
        {
            wchar_t SubString[20];
            Scaleform::Ptr<Scaleform::Render::Text::ImageDesc> pImageDesc;
            unsigned char SubStringLen;
        };
    };
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14228cc20
template <>
void ArrayDataBase<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, AllocatorLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::Text::DocView::ImageSubstitutor::Element*)Allocator::Realloc(Data, sizeof(Scaleform::Render::Text::DocView::ImageSubstitutor::Element) * newCapacity);
        } else {
            Data = (Scaleform::Render::Text::DocView::ImageSubstitutor::Element*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Text::DocView::ImageSubstitutor::Element) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14228cc20

// @f4 0x14228cd10
namespace f4m_14228cd10 {
struct Element_14228cd10 {
    uint8_t unk00[0x28];   
    uint64_t unk28;        
    uint64_t unk30;        
};

struct Object_14228cd10 {
    Element_14228cd10* elements;   
    uint64_t count;                
};

void FUN_14228cd80(Object_14228cd10* collection, Object_14228cd10* other, uint64_t newCount);

void FUN_14228cd10(Object_14228cd10* collection, uint64_t newCount)
{
    uint64_t oldCount = collection->count;
    FUN_14228cd80(collection, collection, newCount);
    if (newCount > oldCount) {
        Element_14228cd10* element = collection->elements + oldCount;
        uint64_t remaining = newCount - oldCount;
        while (remaining != 0) {
            if (element)
                element->unk28 = 0;
            ++element;
            --remaining;
        }
    }
}
}   // namespace f4m_14228cd10

// @f4 0x14228cd80
namespace f4m_14228cd80 {
// src: PDB 1.10.155

extern "C" void FUN_14210ecb0(void* p);
extern "C" void FUN_14228cc20(void* self, const void* heap, size_t newCap);

struct Elem_14228cd80 {
    uint8_t unk00[0x28];
    void* pRef;
    uint64_t f30;
    ~Elem_14228cd80() {
        if (pRef) FUN_14210ecb0(pRef);
    }
};

struct ArrBase_14228cd80 {
    Elem_14228cd80* Data;
    size_t Size;
    size_t Capacity;

    void ResizeNoConstruct_14228cd80(const void* pheapAddr, size_t newSize);
};

void ArrBase_14228cd80::ResizeNoConstruct_14228cd80(const void* pheapAddr, size_t newSize) {
    size_t oldSize = Size;
    if (newSize < oldSize) {
        size_t count = oldSize - newSize;
        Elem_14228cd80* p = Data + newSize + count - 1;
        for (size_t i = 0; i < count; ++i, --p) {
            p->~Elem_14228cd80();
        }
        if (newSize < (Capacity >> 1)) {
            FUN_14228cc20(this, pheapAddr, newSize);
        }
    } else if (newSize > Capacity) {
        FUN_14228cc20(this, pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}   // namespace f4m_14228cd80

// @f4 0x14228ce90
namespace f4m_14228ce90 {
// src: PC_PDB_2019 0x14228ce90 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct templates, the allocator arguments)
    template <class T, int StatTag>
    struct AllocatorDH
    {
    };

    template <class T>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (class, member RefCount after the head; AddRef and Release stay in the library)
    class RefCountImpl
    {
    public:
        void AddRef();
        void Release();

        int RefCount;
    };

    // src: PDB 1.10.155 (class template, member pObject; assignment adds the new reference before dropping the old)
    template <class ObjT>
    class Ptr
    {
    public:
        Ptr(const Ptr<ObjT>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }

        void operator=(const Ptr<ObjT>& other)
        {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = other.pObject;
        }

        ObjT* pObject;
    };

    // src: PDB 1.10.155 (class template, the key is its own hash)
    template <class KeyT>
    class IdentityHash
    {
    public:
        size_t operator()(const KeyT& data) const { return (size_t)data; }
    };

    // src: PDB 1.10.155 (struct template, members First and Second, the NodeRef used to pass a pair without a temporary)
    template <class KeyT, class MappedT, class HasherT>
    struct HashNode
    {
        KeyT First;
        MappedT Second;

        struct NodeRef
        {
            const KeyT* pFirst;
            const MappedT* pSecond;

            NodeRef(const KeyT& f, const MappedT& s) : pFirst(&f), pSecond(&s) {}

            size_t GetHash() const { return HasherT()(*pFirst); }
            operator const KeyT&() const { return *pFirst; }
        };

        HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
        HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        template <class ProbeT>
        bool operator==(const ProbeT& src) const { return First == src; }

        size_t GetHash() const { return HasherT()(First); }

        struct NodeHashF
        {
            template <class ProbeT>
            size_t operator()(const ProbeT& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class ProbeT>
            size_t operator()(const ProbeT& data) const { return HasherT()(data); }
        };
    };

    // src: PDB 1.10.155 (class template, members NextInChain and Value; the hash is recomputed from the value)
    template <class KeyT, class HasherT>
    class HashsetNodeEntry
    {
    public:
        HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
        HashsetNodeEntry(const typename KeyT::NodeRef& keyRef, ptrdiff_t next) : NextInChain(next), Value(keyRef) {}

        bool IsEmpty() const { return NextInChain == -2; }
        size_t GetCachedHash(size_t maskValue) const { return HasherT()(Value) & maskValue; }
        void SetCachedHash(size_t) {}

        ptrdiff_t NextInChain;
        KeyT Value;
    };

    // src: PDB 1.10.155 (class template, member pTable, the table header)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            size_t EntryCount;
            size_t SizeMask;
        };

        template <class RefT>
        void Set(void* pmemAddr, const RefT& key)
        {
            size_t hashValue = HashT()(key);
            ptrdiff_t index = -1;

            if (pTable != 0)
                index = findIndexCore(key, hashValue & pTable->SizeMask);

            if (index >= 0)
                E(index).Value = key;
            else
                add(pmemAddr, key, hashValue);
        }

        TableType* pTable;

    private:
        template <class ProbeT>
        ptrdiff_t findIndexCore(const ProbeT& key, size_t hashValue) const
        {
            size_t index = hashValue;
            const EntryT* e = &E(index);

            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;

            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;

                index = e->NextInChain;
                if (index == (size_t)-1)
                    break;

                e = &E(index);
            }
            return -1;
        }

        void CheckExpand(void* pmemAddr);

        template <class RefT>
        void add(void* pmemAddr, const RefT& key, size_t hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            ptrdiff_t index = hashValue;
            EntryT* naturalEntry = &E(index);

            if (naturalEntry->IsEmpty())
            {
                new (naturalEntry) EntryT(key, -1);
            }
            else
            {
                ptrdiff_t blankIndex = index;
                do
                {
                    blankIndex = (blankIndex + 1) & pTable->SizeMask;
                } while (!E(blankIndex).IsEmpty());

                EntryT* blankEntry = &E(blankIndex);

                if (naturalEntry->GetCachedHash(pTable->SizeMask) == (size_t)index)
                {
                    new (blankEntry) EntryT(*naturalEntry);

                    naturalEntry->Value = key;
                    naturalEntry->NextInChain = blankIndex;
                }
                else
                {
                    ptrdiff_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryT* cell = &E(collidedIndex);
                        if (cell->NextInChain == index)
                        {
                            new (blankEntry) EntryT(*naturalEntry);
                            cell->NextInChain = blankIndex;
                            break;
                        }
                        collidedIndex = cell->NextInChain;
                    }

                    naturalEntry->Value = key;
                    naturalEntry->NextInChain = -1;
                }
            }
            naturalEntry->SetCachedHash(hashValue);
        }

        EntryT& E(size_t index) { return *(((EntryT*)(pTable + 1)) + index); }
        const EntryT& E(size_t index) const { return *(((const EntryT*)(pTable + 1)) + index); }
    };

    // src: PDB 1.10.155 (class template, the base set plus the heap pointer at +8)
    template <class KeyT, class HasherT, class AltHashF, int StatTag, class Entry>
    class HashSetDH : public HashSetBase<KeyT, HasherT, AltHashF, AllocatorDH<KeyT, StatTag>, Entry>
    {
    public:
        typedef HashSetBase<KeyT, HasherT, AltHashF, AllocatorDH<KeyT, StatTag>, Entry> BaseType;

        template <class RefT>
        void Set(const RefT& key)
        {
            BaseType::Set(pHeap, key);
        }

        void* pHeap;
    };

    // src: PDB 1.10.155 (class template, the hash table wrapper holding one set)
    template <class KeyT, class MappedT, class HasherT, class AllocT, class NodeT, class Entry, class Container>
    class Hash
    {
    public:
        void Set(const KeyT& key, const MappedT& value);

        Container mHash;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (classes, referred to through pointers and the counted pointer only)
            class TextFormat;

            class FontHandle : public RefCountImpl
            {
            };
        }
    }

    typedef HashNode<const Render::Text::TextFormat*, Ptr<Render::Text::FontHandle>,
        IdentityHash<const Render::Text::TextFormat*> > FormatNode;
    typedef HashsetNodeEntry<FormatNode, FormatNode::NodeHashF> FormatEntry;

    template <>
    void Hash<const Render::Text::TextFormat*, Ptr<Render::Text::FontHandle>,
        IdentityHash<const Render::Text::TextFormat*>, AllocatorDH<const Render::Text::TextFormat*, 74>,
        FormatNode, FormatEntry,
        HashSetDH<FormatNode, FormatNode::NodeHashF, FormatNode::NodeAltHashF, 74, FormatEntry> >::
        Set(const Render::Text::TextFormat* const& key, const Ptr<Render::Text::FontHandle>& value)
    {
        FormatNode::NodeRef e(key, value);
        mHash.Set(e);
    }
}
}   // namespace f4m_14228ce90
