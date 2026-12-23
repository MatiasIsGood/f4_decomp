// src/f4staging/f4blk_142270000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142277050
namespace f4m_142277050 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226ea00(uint64_t);

void FUN_142277050(int64_t argument1)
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
}   // namespace f4m_142277050

// @f4 0x142277090
namespace f4m_142277090 {
// Empty stub: returns immediately without touching any state.
void FUN_142277090() {
}
}   // namespace f4m_142277090

// @f4 0x1422770a0
namespace f4m_1422770a0 {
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

void FUN_1422770a0(void* apArg1)
{
    DAT_146577eb0->vf12(apArg1);
}
}   // namespace f4m_1422770a0

// @f4 0x1422770c0
namespace f4m_1422770c0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_1422770c0(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1422770c0

// @f4 0x142277100
namespace f4m_142277100 {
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

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142277100(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142277100

// @f4 0x142277140
namespace f4m_142277140 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226e9b0(uint64_t);

int64_t * FUN_142277140(int64_t *argument1,int64_t argument2)
{
  int *value1;
  int64_t value2;

  value2 = *argument1;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226e9b0((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
      *argument1 = argument2;
      return argument1;
    }
  }
  *argument1 = argument2;
  return argument1;
}
}   // namespace f4m_142277140

// @f4 0x1422771b0
namespace f4m_1422771b0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226e9b0(uint64_t);

int64_t * FUN_1422771b0(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;

  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    *value1 = *value1 + 1;
  }
  value2 = *argument1;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226e9b0((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
    }
  }
  *argument1 = *argument2;
  return argument1;
}
}   // namespace f4m_1422771b0

// @f4 0x142277210
namespace f4m_142277210 {
struct MemoryManager_142276d00;
struct RefCountedBlock_142276d00;

struct MemoryManagerVtbl_142277210;

struct MemoryManager_142277210
{
    MemoryManagerVtbl_142277210* vtbl;
};

struct MemoryManagerVtbl_142277210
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
    void (*unk60)(MemoryManager_142277210* self, void* block);
};

struct RefCounted_142277210
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t refCount;
};

struct Handle_142277210
{
    RefCounted_142277210* ptr;
};

extern MemoryManager_142276d00* DAT_146577eb0;
void FUN_14226e9b0(RefCountedBlock_142276d00*);

Handle_142277210* FUN_142277210(Handle_142277210* handle, RefCounted_142277210* incoming)
{
    if (incoming != 0)
        ++incoming->refCount;

    RefCounted_142277210* previous = handle->ptr;
    if (previous != 0 && --previous->refCount == 0)
    {
        FUN_14226e9b0(reinterpret_cast<RefCountedBlock_142276d00*>(previous));
        (*reinterpret_cast<MemoryManager_142277210**>(&DAT_146577eb0))->vtbl->unk60((*reinterpret_cast<MemoryManager_142277210**>(&DAT_146577eb0)), previous);
    }

    handle->ptr = incoming;
    return handle;
}
}   // namespace f4m_142277210

// @f4 0x142277280
namespace f4m_142277280 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226ea00(uint64_t);

int64_t * FUN_142277280(int64_t *argument1,int64_t argument2)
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
      *argument1 = argument2;
      return argument1;
    }
  }
  *argument1 = argument2;
  return argument1;
}
}   // namespace f4m_142277280

// @f4 0x1422772f0
namespace f4m_1422772f0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226ea00(uint64_t);

int64_t * FUN_1422772f0(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;

  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    *value1 = *value1 + 1;
  }
  value2 = *argument1;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226ea00((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
    }
  }
  *argument1 = *argument2;
  return argument1;
}
}   // namespace f4m_1422772f0

// @f4 0x142277350
namespace f4m_142277350 {
struct MemoryManager_142276d00;
struct RefCountedBlock_142276d00;

struct MemoryManagerVtbl_142277350;

struct MemoryManager_142277350
{
    MemoryManagerVtbl_142277350* vtbl;
};

struct MemoryManagerVtbl_142277350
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
    void (*unk60)(MemoryManager_142277350* self, void* block);
};

struct RefCounted_142277350
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t refCount;
};

struct Handle_142277350
{
    RefCounted_142277350* ptr;
};

extern MemoryManager_142276d00* DAT_146577eb0;
void FUN_14226ea00(RefCountedBlock_142276d00*);

Handle_142277350* FUN_142277350(Handle_142277350* handle, RefCounted_142277350* incoming)
{
    if (incoming != 0)
        ++incoming->refCount;

    RefCounted_142277350* previous = handle->ptr;
    if (previous != 0 && --previous->refCount == 0)
    {
        FUN_14226ea00(reinterpret_cast<RefCountedBlock_142276d00*>(previous));
        (*reinterpret_cast<MemoryManager_142277350**>(&DAT_146577eb0))->vtbl->unk60((*reinterpret_cast<MemoryManager_142277350**>(&DAT_146577eb0)), previous);
    }

    handle->ptr = incoming;
    return handle;
}
}   // namespace f4m_142277350

// @f4 0x1422773c0
namespace f4m_1422773c0 {
namespace Scaleform {

typedef int64_t SPInt;
typedef uint64_t UPInt;

// The engine's global heap; Free is the thirteenth virtual function.
class MemoryHeap {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void Free(void* p) = 0;
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

// A non-thread-safe reference count; the last Release deletes the object.
template <class C>
class RefCountBaseNTS {
public:
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) delete static_cast<C*>(this); }

    void* pVtableOrPad;
    int RefCount;
};

namespace Render { namespace Text {

class TextFormat : public RefCountBaseNTS<TextFormat> {
public:
    ~TextFormat();
    static void operator delete(void* p) { DAT_146577eb0->Free(p); }
};

} }   // namespace Render::Text

// A counted pointer: the new object gains a reference before the old one loses its own.
template <class C>
class Ptr {
public:
    const Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

// A half-open span of positions.  src: PC_PDB_2019
class Range {
public:
    SPInt Index;
    UPInt Length;
};

// A span of positions carrying a value.  src: PC_PDB_2019
template <class T>
class RangeData : public Range {
public:
    RangeData& operator=(const RangeData& __that)
    {
        Index = __that.Index;
        Length = __that.Length;
        Data = __that.Data;
        return *this;
    }

    T Data;
};

// src: PC_PDB_2019 0x1422773c0
template RangeData<Ptr<Render::Text::TextFormat> >& RangeData<Ptr<Render::Text::TextFormat> >::operator=(const RangeData<Ptr<Render::Text::TextFormat> >&);

}   // namespace Scaleform
}   // namespace f4m_1422773c0

// @f4 0x142277430
namespace f4m_142277430 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226ea00(uint64_t);

int64_t * FUN_142277430(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;

  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    *value1 = *value1 + 1;
  }
  value2 = *argument1;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226ea00((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
    }
  }
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  *(short *)(argument1 + 2) = (short)argument2[2];
  return argument1;
}
}   // namespace f4m_142277430

// @f4 0x1422774a0
namespace f4m_1422774a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
};

void FUN_142277430(void*, void*);

void* FUN_1422774a0(Object2* apArg1, Object* apArg2)
{
    FUN_142277430(apArg1, apArg2);
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    apArg1->m28 = apArg2->m28;
    apArg1->m30 = apArg2->m30;
    apArg1->m38 = apArg2->m38;
    return apArg1;
}
}   // namespace f4m_1422774a0

// @f4 0x142277520
namespace f4m_142277520 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_142123730(void*, void*);

void* FUN_142277520(Object2* apArg1, Object* apArg2)
{
    FUN_142123730(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_142277520

// @f4 0x142277550
namespace f4m_142277550 {
namespace Scaleform {

// src: Scaleform (String: one data pointer)
class String
{
public:
    void operator=(const String& src);

    void* pData;  // 00
};

// src: Scaleform (StringDH: String with its own heap)
class StringDH : public String
{
public:
    void* pHeap;  // 08
};

// src: Scaleform (RefCountNTSImpl: non-thread-safe reference count)
class RefCountNTSImpl
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;

    void* vfptr;            // 00
    mutable int RefCount;   // 08
};

// src: Scaleform (RefCountVImpl: thread-safe reference count)
class RefCountVImpl;

} // namespace Scaleform

// Scaleform::RefCountVImpl::AddRef / Release
void FUN_14210ebf0(Scaleform::RefCountVImpl* obj);
void FUN_14210ec90(Scaleform::RefCountVImpl* obj);

namespace Scaleform {

class RefCountVImpl
{
public:
    void AddRef() { FUN_14210ebf0(this); }
    void Release() { FUN_14210ec90(this); }
};

// src: Scaleform (Ptr<C>)
template <class C>
class Ptr
{
public:
    Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

namespace Render {
namespace Text {

class Allocator;

// src: PC_PDB_2019 (HTMLImageTagDesc : RefCountNTSImpl)
class HTMLImageTagDesc : public RefCountNTSImpl
{
};

// src: PC_PDB_2019 (FontHandle : RefCountBase)
class FontHandle : public RefCountVImpl
{
};

// src: PC_PDB_2019 0x142277550 (layout from the PDB)
class TextFormat
{
public:
    TextFormat& operator=(const TextFormat& src);

    Allocator*             pAllocator;     // 00
    unsigned int           RefCount;       // 08
    StringDH               FontList;       // 10
    StringDH               Url;            // 20
    Ptr<HTMLImageTagDesc>  pImageDesc;     // 30
    Ptr<FontHandle>        pFontHandle;    // 38
    unsigned long          ColorV;         // 40
    short                  LetterSpacing;  // 44
    unsigned short         FontSize;       // 46
    unsigned char          FormatFlags;    // 48
    unsigned short         PresentMask;    // 4A
};

// src: PC_PDB_2019 0x142277550
TextFormat& TextFormat::operator=(const TextFormat& src)
{
    pAllocator = src.pAllocator;
    RefCount = src.RefCount;
    FontList = src.FontList;
    Url = src.Url;
    pImageDesc = src.pImageDesc;
    pFontHandle = src.pFontHandle;
    ColorV = src.ColorV;
    LetterSpacing = src.LetterSpacing;
    FontSize = src.FontSize;
    FormatFlags = src.FormatFlags;
    PresentMask = src.PresentMask;
    return *this;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142277550

// @f4 0x1422777b0
namespace f4m_1422777b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:442).
// src: PC_PDB_2019 0x1422777b0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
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
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
              void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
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
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    __forceinline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class Range
{
public:
    SPInt    Index;
    UPInt    Length;
};
template <class T>
class RangeData : public Range
{
    T       Data;
public:
    const T& GetData() const               { return Data; }
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef RangeData<T>                            TypedRangeData;
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }
    class ConstIterator
    {
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
    public:
        const TypedRangeData& operator*() const  { return (*pArray)[Index]; }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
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
    mutable unsigned                RefCount;
public:
    ~TextFormat();
    void AddRef() const  { ++RefCount; }
    void Release() const { if (--RefCount == 0) delete this; }
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    typedef RangeData<Ptr<TextFormat> > TextFormatRunType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
    public:
        wchar_t* ToWStr() const
        {
            return pText;
        }
        UPInt GetSize() const { return Size; }
    };
public:
    struct CharacterInfo
    {
        Ptr<TextFormat>     pFormat;
        UPInt               Index;
        wchar_t             Character;
    };
    class CharactersIterator
    {
        CharacterInfo                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    public:
        inline bool IsFinished() const { return pText == 0 || CurTextIndex >= pText->GetSize(); }
        CharacterInfo&              operator*();
    };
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
Paragraph::CharacterInfo& Paragraph::CharactersIterator::operator*()
{
    if (!IsFinished())
    {
        PlaceHolder.Character = *(pText->ToWStr() + CurTextIndex);
        PlaceHolder.Index     = CurTextIndex;
        if (!FormatIterator.IsFinished())
        {
            const TextFormatRunType& fmtRange = *FormatIterator;
            if (CurTextIndex < (UPInt)fmtRange.Index)
            {
                PlaceHolder.pFormat = 0;
            }
            else
            {
                PlaceHolder.pFormat = fmtRange.GetData();
            }
        }
        else
            PlaceHolder.pFormat = 0;
    }
    else
    {
        PlaceHolder.Character   = 0;
        PlaceHolder.Index       = CurTextIndex;
        PlaceHolder.pFormat     = 0;
    }
    return PlaceHolder;
}
}}}
}   // namespace f4m_1422777b0

// @f4 0x1422778e0
namespace f4m_1422778e0 {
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
namespace Render {
namespace Text {

class TextFormat
{
public:
    ~TextFormat() throw();
    static void operator delete(void* p) { DAT_146577eb0->Free(p); }
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) delete this; }
    char pad00[8];
    int RefCount;       // 0x08
};

class Paragraph;

}}

template <class T>
class Ptr
{
public:
    Ptr& operator=(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
    T* pObject;
};

namespace Render {
namespace Text {

class Paragraph
{
public:
    struct CharacterInfo
    {
        Ptr<TextFormat> pFormat;    // 0x00
        uint64_t Index;             // 0x08
        wchar_t Character;          // 0x10
    };
    class CharactersIterator
    {
    public:
        CharacterInfo& operator*();
        char pad[0x40];
    };
};

class StyledText
{
public:
    struct CharacterInfo
    {
        Ptr<TextFormat> pOriginalFormat;    // 0x00
        Paragraph* pParagraph;              // 0x08
        uint64_t Index;                     // 0x10
        wchar_t Character;                  // 0x18
    };

    struct ParagraphPtrWrapper
    {
        Paragraph* pPara;
    };

    struct ParagraphArray
    {
        ParagraphPtrWrapper* Data;
    };

    class CharactersIterator
    {
    public:
        CharacterInfo& operator*();

        ParagraphArray* pParagraphs;                // 0x00
        uint64_t ParagraphIndex;                    // 0x08
        Paragraph::CharactersIterator Characters;   // 0x10
        void* pText;                                // 0x50
        uint64_t FirstCharInParagraphIndex;         // 0x58
        CharacterInfo CharInfoPlaceHolder;          // 0x60
    };
};

// src: PC_PDB_2019 0x1422778e0
StyledText::CharacterInfo& StyledText::CharactersIterator::operator*()
{
    Paragraph::CharacterInfo& info = *Characters;
    CharInfoPlaceHolder.Character = info.Character;
    CharInfoPlaceHolder.Index = FirstCharInParagraphIndex + info.Index;
    CharInfoPlaceHolder.pOriginalFormat = info.pFormat;
    CharInfoPlaceHolder.pParagraph = pParagraphs->Data[ParagraphIndex].pPara;
    return CharInfoPlaceHolder;
}

}}}
}   // namespace f4m_1422778e0

// @f4 0x1422779a0
namespace f4m_1422779a0 {
// src: PC_PDB_2019 0x1422779a0 (Scaleform/Render/Text/Text_StyledText.cpp); body as in the Scaleform SDK.

namespace Scaleform
{
    // src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
    class MemoryHeap
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Free(void* block);
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform
{
    // src: Scaleform SDK (Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    // src: Scaleform SDK (RangeData<T>)
    template <class T>
    struct RangeData
    {
        __int64 Index;     // 00
        unsigned __int64 Length;   // 08
        T Data;            // 10
    };

    namespace Render
    {
        namespace Text
        {
            // src: PC_PDB_2019 (Scaleform::Render::Text::TextFormat, reduced; RefCountBaseNTS)
            class TextFormat
            {
            public:
                ~TextFormat();

                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                    {
                        this->~TextFormat();
                        DAT_146577eb0->Free(this);
                    }
                }

                void* pAllocator;   // 00
                int RefCount;       // 08
            };

            // src: Scaleform SDK (RangeDataArray<Ptr<TextFormat>>, reduced)
            struct TextFormatArray
            {
                typedef RangeData<Ptr<TextFormat> > RangeType;

                // src: Scaleform SDK (RangeDataArray::ConstIterator)
                struct ConstIterator
                {
                    bool IsFinished() const { return Index < 0 || (unsigned __int64)Index >= pArray->Size; }
                    const RangeType& operator*() const { return pArray->Data[Index]; }

                    const TextFormatArray* pArray;   // 00
                    __int64 Index;                   // 08
                };

                RangeType* Data;          // 00
                unsigned __int64 Size;    // 08
            };

            // src: PC_PDB_2019 (Scaleform::Render::Text::Paragraph)
            class Paragraph
            {
            public:
                // src: Scaleform SDK (Paragraph::TextBuffer, reduced)
                struct TextBuffer
                {
                    const wchar_t* ToWStr() const { return pText; }
                    unsigned __int64 GetSize() const { return Size; }

                    wchar_t* pText;           // 00
                    unsigned __int64 Size;    // 08
                };

                // src: PC_PDB_2019 (Paragraph::StyledTextRun)
                struct StyledTextRun
                {
                    StyledTextRun& Set(const wchar_t* ptext, __int64 index, unsigned __int64 len, TextFormat* pfmt);
                    __forceinline StyledTextRun& Set(const wchar_t* ptext, __int64 index, unsigned __int64 len)
                    {
                        pText = ptext;
                        Index = index;
                        Length = len;
                        pFormat = 0;
                        return *this;
                    }

                    const wchar_t* pText;      // 00
                    __int64 Index;             // 08
                    unsigned __int64 Length;   // 10
                    Ptr<TextFormat> pFormat;   // 18
                };

                // src: PC_PDB_2019 (Paragraph::FormatRunIterator)
                class FormatRunIterator
                {
                public:
                    const StyledTextRun& operator*();

                    StyledTextRun PlaceHolder;                    // 00
                    const TextFormatArray* pFormatInfo;           // 20
                    TextFormatArray::ConstIterator FormatIterator;   // 28
                    const TextBuffer* pText;                      // 38
                    unsigned __int64 CurTextIndex;                // 40
                };
            };

            const Paragraph::StyledTextRun& Paragraph::FormatRunIterator::operator*()
            {
                if (!FormatIterator.IsFinished())
                {
                    const TextFormatArray::RangeType& range = *FormatIterator;
                    if (CurTextIndex < (unsigned __int64)range.Index)
                    {
                        return PlaceHolder.Set(pText->ToWStr() + CurTextIndex, CurTextIndex,
                                               range.Index - CurTextIndex);
                    }
                    return PlaceHolder.Set(pText->ToWStr() + range.Index, range.Index, range.Length,
                                           range.Data.GetPtr());
                }
                return PlaceHolder.Set(pText->ToWStr() + CurTextIndex, CurTextIndex, pText->GetSize() - CurTextIndex);
            }
        }
    }
}
}   // namespace f4m_1422779a0

// @f4 0x142277cb0
namespace f4m_142277cb0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142277cb0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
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
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform {
class Range
{
public:
    SPInt    Index;
    UPInt    Length;
};
template <class T>
class RangeData : public Range
{
    T       Data;
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef RangeData<T>                            TypedRangeData;
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }
    class ConstIterator
    {
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
    public:
        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
        const TypedRangeData& operator*() const  { return (*pArray)[Index]; }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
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
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    typedef RangeData<Ptr<TextFormat> > TextFormatRunType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
    public:
        UPInt GetSize() const { return Size; }
    };
public:
    struct StyledTextRun
    {
        const wchar_t*  pText;
        SPInt           Index;
        UPInt           Length;
        Ptr<TextFormat>  pFormat;
    };
    class FormatRunIterator
    {
        StyledTextRun                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    public:
        void operator++();
    };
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
void Paragraph::FormatRunIterator::operator++()
{
    if (!FormatIterator.IsFinished())
    {
        const TextFormatRunType& fmtRange = *FormatIterator;
        if (CurTextIndex < UPInt(fmtRange.Index))
        {
            CurTextIndex = fmtRange.Index;
        }
        else
        {
            CurTextIndex += fmtRange.Length;
            ++FormatIterator;
        }
    }
    else
        CurTextIndex = pText->GetSize();
}
}}}
}   // namespace f4m_142277cb0

// @f4 0x142277d20
namespace f4m_142277d20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x1];
    unsigned char m1; // +0x1
};


Object* FUN_142277d20(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        if ((__int64)apArg1->m8 < (__int64)apArg1->m0->m8)
        {
            apArg1->m8 = (Object3*)&apArg1->m8->m1;
        }
    }
    return apArg1;
}
}   // namespace f4m_142277d20

// @f4 0x142277d40
namespace f4m_142277d40 {
int64_t * FUN_142277d40(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;
  int64_t value2;

  value1 = *argument1;
  value2 = argument1[1];
  *argument2 = value1;
  argument2[1] = value2;
  if (value2 < *(int64_t *)(value1 + 8)) {
    argument1[1] = value2 + 1;
  }
  return argument2;
}
}   // namespace f4m_142277d40

// @f4 0x142277d60
namespace f4m_142277d60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x1];
    unsigned char m1; // +0x1
};


Object* FUN_142277d60(Object* apArg1)
{
    if ((__int64)apArg1->m8 < (__int64)apArg1->m0->m8)
    {
        apArg1->m8 = (Object3*)&apArg1->m8->m1;
    }
    return apArg1;
}
}   // namespace f4m_142277d60

// @f4 0x142277d80
namespace f4m_142277d80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Iterator
{
    uint64_t unknown000[1];
    int64_t unknown008;
};

Iterator& FUN_142277d80(Iterator* object)
{
    int64_t count = object->unknown008;
    if (count >= 0)
        object->unknown008 = count - 1;
    return *object;
}
}   // namespace f4m_142277d80

// @f4 0x142277da0
namespace f4m_142277da0 {
struct Cursor_142277da0
{
    void* owner;      
    int64_t position; 
};

struct Result_142277da0
{
    void* owner;      
    int64_t position; 
};

Result_142277da0* FUN_142277da0(Cursor_142277da0* cursor, Result_142277da0* result, int64_t delta)
{
    void* owner = cursor->owner;
    int64_t position = cursor->position;
    int64_t target = position + delta;

    result->owner = owner;
    result->position = position;

    if (target < 0)
    {
        result->position = 0;
        return result;
    }

    uint64_t limit = *(uint64_t*)((uint8_t*)owner + 8);
    if ((uint64_t)target >= limit)
    {
        result->position = limit - 1;
        return result;
    }

    result->position = target;
    return result;
}
}   // namespace f4m_142277da0

// @f4 0x142277de0
namespace f4m_142277de0 {
uint64_t * FUN_142277de0(uint64_t *argument1,uint64_t *argument2,int argument3)
{
  *argument2 = *argument1;
  argument2[1] = (int64_t)argument3 + argument1[1];
  return argument2;
}
}   // namespace f4m_142277de0

// @f4 0x142277e00
namespace f4m_142277e00 {
struct Cursor_142277e00
{
    void* owner;      
    int64_t position; 
};

struct Result_142277e00
{
    void* owner;      
    int64_t position; 
};

Result_142277e00* FUN_142277e00(Cursor_142277e00* cursor, Result_142277e00* result, int64_t delta)
{
    void* owner = cursor->owner;
    int64_t position = cursor->position;
    int64_t target = position + delta;

    result->owner = owner;
    result->position = position;

    if (target < 0)
    {
        result->position = 0;
        return result;
    }

    uint64_t limit = *(uint64_t*)((uint8_t*)owner + 8);
    if ((uint64_t)target >= limit)
    {
        result->position = limit - 1;
        return result;
    }

    result->position = target;
    return result;
}
}   // namespace f4m_142277e00

// @f4 0x142277e40
namespace f4m_142277e40 {
typedef unsigned __int64 UPInt_142277e40;
typedef __int64 SPInt_142277e40;

struct Object_142277e40
{
    SPInt_142277e40 Index;
    UPInt_142277e40 Length;
    void* pData;

    SPInt_142277e40 NextIndex() const { return Index + (SPInt_142277e40)Length; }
};

struct RangeArray_142277e40
{
    Object_142277e40* Data;
    UPInt_142277e40 Size;
};

struct RangeIterator_142277e40
{
    const RangeArray_142277e40* pArray;
    SPInt_142277e40 Index;

    bool IsFinished() const
    {
        return Index < 0 || (UPInt_142277e40)Index >= pArray->Size;
    }
    const Object_142277e40& operator*() const { return pArray->Data[Index]; }
    void operator++()
    {
        if (Index < (SPInt_142277e40)pArray->Size)
            ++Index;
    }
};

struct TextBuffer_142277e40
{
    wchar_t* pText;
    UPInt_142277e40 Size;

    UPInt_142277e40 GetSize() const { return Size; }
};

namespace Scaleform { namespace Render { namespace Text {

// src: PC_PDB_2019 Scaleform::Render::Text::Paragraph
class Paragraph
{
public:
    // src: PC_PDB_2019 Scaleform::Render::Text::Paragraph::CharactersIterator
    class CharactersIterator
    {
    public:
        void operator++()
        {
            if (pText && CurTextIndex < pText->GetSize())
            {
                ++CurTextIndex;
                if (!FormatIterator.IsFinished())
                {
                    const Object_142277e40& range = *FormatIterator;
                    if (CurTextIndex >= (UPInt_142277e40)range.NextIndex())
                        ++FormatIterator;
                }
            }
            else
            {
                CurTextIndex = pText->GetSize();
            }
        }
        void operator+=(UPInt_142277e40 n);

        unsigned char PlaceHolder[0x18];
        const void* pFormatInfo;
        RangeIterator_142277e40 FormatIterator;
        const TextBuffer_142277e40* pText;
        UPInt_142277e40 CurTextIndex;
    };
};

// src: PC_PDB_2019 0x142277e40
void Paragraph::CharactersIterator::operator+=(UPInt_142277e40 n)
{
    for (UPInt_142277e40 i = 0; i < n; ++i)
        operator++();
}

} } }
}   // namespace f4m_142277e40

// @f4 0x142277ec0
namespace f4m_142277ec0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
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

extern Object3* DAT_146577eb0;
void FUN_140003110(Object*);
void FUN_14226ea00(void*, int);

Object* FUN_142277ec0(Object* apArg1, int apArg2)
{
    void* value2 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        if (--apArg1->m10->m8 == 0)
        {
            FUN_14226ea00(value, apArg2);
            DAT_146577eb0->vf12(value);
        }
        value2 = value;
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142277ec0

// @f4 0x142277f20
namespace f4m_142277f20 {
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
void FUN_14210eae0(void*, int);

void* FUN_142277f20(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142277f20

// @f4 0x142277f60
namespace f4m_142277f60 {
struct MemoryManager_142276d00;
struct RefCountedBlock_142276d00;

struct MemoryManagerVtbl_142277f60;

struct MemoryManager_142277f60
{
    MemoryManagerVtbl_142277f60* vtbl;
};

struct MemoryManagerVtbl_142277f60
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
    void (*unk60)(MemoryManager_142277f60* self, void* block);
};

struct RefBlock_142277f60
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t refCount;
};

struct Object_142277f60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefBlock_142277f60* block;
    uint64_t unk20;
    uint64_t unk28;
};

extern MemoryManager_142276d00* DAT_146577eb0;

void FUN_142276bf0(void* sub);
void FUN_14226e9b0(RefCountedBlock_142276d00*);

Object_142277f60* FUN_142277f60(Object_142277f60* object, int flags)
{
    FUN_142276bf0(&object->unk20);

    RefBlock_142277f60* block = object->block;
    if (block != 0 && --block->refCount == 0)
    {
        FUN_14226e9b0(reinterpret_cast<RefCountedBlock_142276d00*>(block));
        (*reinterpret_cast<MemoryManager_142277f60**>(&DAT_146577eb0))->vtbl->unk60((*reinterpret_cast<MemoryManager_142277f60**>(&DAT_146577eb0)), block);
    }

    if (flags & 1)
        (*reinterpret_cast<MemoryManager_142277f60**>(&DAT_146577eb0))->vtbl->unk60((*reinterpret_cast<MemoryManager_142277f60**>(&DAT_146577eb0)), object);

    return object;
}
}   // namespace f4m_142277f60

// @f4 0x142277fd0
namespace f4m_142277fd0 {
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
void FUN_14226e9b0(void*, int);

void* FUN_142277fd0(void* apArg1, int apArg2)
{
    FUN_14226e9b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142277fd0
