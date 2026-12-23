// src/f4staging/f4blk_142310000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423150b0
namespace f4m_1423150b0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, PlaceObject3Tag::AddToTimelineSnapshot
// src: PC_PDB_2019 0x1423150b0
// Note: SourceTags::Assign/Union use __forceinline, which is what the library's SF_INLINE expands to on MSVC (Kernel/SF_Types.h:388).

extern "C" const char DAT_142c55330[];

namespace Scaleform {

typedef unsigned char  UInt8;
typedef unsigned char  UByte;
typedef unsigned short UInt16;
typedef size_t         UPInt;
typedef ptrdiff_t      SPInt;

template<class T>
class ListNode
{
public:
    T* pPrev;
    T* pNext;
};

namespace GFx {

struct CharPosInfoFlags
{
    enum
    {
        Flags_HasDepth          = 0x001,
        Flags_HasCharacterId    = 0x002,
        Flags_HasMatrix         = 0x004,
        Flags_HasCxform         = 0x008,
        Flags_HasRatio          = 0x010,
        Flags_HasFilters        = 0x020,
        Flags_HasClipDepth      = 0x040,
        Flags_HasBlendMode      = 0x080,
        Flags_HasClassName      = 0x100
    };

    UInt16 Flags;

    CharPosInfoFlags() : Flags(0) {}
    CharPosInfoFlags(UInt16 flags) : Flags(flags) {}

    bool HasMatrix() const      { return (Flags & Flags_HasMatrix) != 0; }
    bool HasCxform() const      { return (Flags & Flags_HasCxform) != 0; }
    bool HasBlendMode() const   { return (Flags & Flags_HasBlendMode) != 0; }
    bool HasFilters() const     { return (Flags & Flags_HasFilters) != 0; }
    bool HasDepth() const       { return (Flags & Flags_HasDepth) != 0; }
    bool HasClipDepth() const   { return (Flags & Flags_HasClipDepth) != 0; }
    bool HasRatio() const       { return (Flags & Flags_HasRatio) != 0; }
    bool HasCharacterId() const { return (Flags & Flags_HasCharacterId) != 0; }
    bool HasClassName() const   { return (Flags & Flags_HasClassName) != 0; }
};

class TimelineSnapshot;

class ExecuteTag
{
public:
    virtual ~ExecuteTag();
    virtual void ex1(); virtual void ex2(); virtual void ex3();
    virtual void ex4(); virtual void ex5();
    virtual void AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned frame);
};

class GFxPlaceObjectBase : public ExecuteTag
{
public:
    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02
    };

    virtual void             Trace(const char* str) = 0;
    virtual void             pb1(); virtual void pb2();
    virtual CharPosInfoFlags GetFlags() const = 0;
};

class StreamContext
{
public:
    const UByte* pData;
    UPInt        DataSize;
    UPInt        CurByteIndex;
    UByte        CurBitIndex;

    StreamContext(const UByte* pdata, UPInt sz = ~(UPInt)0) :
        pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0) {}

    UInt16 ReadU16()
    {
        Align();
        UInt16 v = (UInt16((pData[CurByteIndex]) | (unsigned(pData[CurByteIndex+1])<<8)));
        CurByteIndex += sizeof(UInt16);
        return v;
    }
    UInt8 ReadU8()
    {
        Align();
        return pData[CurByteIndex++];
    }
    void Skip(unsigned d)
    {
        Align();
        CurByteIndex += d;
    }
    void Align()
    {
        if (CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
    }
};

class TimelineSnapshot
{
public:
    enum PlaceType
    {
        Place_Add       = 0,
        Place_Move      = 1,
        Place_Replace   = 2,
        Place_Remove,
        Place_RemoveAndAdd,
        Place_Unknown = 255
    };
    enum FlagsType
    {
        Flags_NoReplaceAllowed = 0x1,
        Flags_DeadOnArrival    = 0x2
    };
    struct SourceTags
    {
        GFxPlaceObjectBase*         pMainTag;
        GFxPlaceObjectBase*         pMatrixTag;
        GFxPlaceObjectBase*         pCxFormTag;
        GFxPlaceObjectBase*         pFiltersTag;
        GFxPlaceObjectBase*         pBlendModeTag;
        GFxPlaceObjectBase*         pDepthTag;
        GFxPlaceObjectBase*         pClipDepthTag;
        GFxPlaceObjectBase*         pRatioTag;
        GFxPlaceObjectBase*         pCharIdTag;
        GFxPlaceObjectBase*         pClassNameTag;
        __forceinline void Assign(GFxPlaceObjectBase* ptag)
        {
            pMainTag = pMatrixTag = pCxFormTag = pFiltersTag =
                pBlendModeTag = pDepthTag = pClipDepthTag = pRatioTag =
                pCharIdTag = pClassNameTag = ptag;
        }
        __forceinline void Union(GFxPlaceObjectBase* ptag)
        {
            CharPosInfoFlags flags = ptag->GetFlags();
            if (flags.HasMatrix())      pMatrixTag = ptag;
            if (flags.HasCxform())      pCxFormTag = ptag;
            if (flags.HasFilters())     pFiltersTag = ptag;
            if (flags.HasBlendMode())   pBlendModeTag = ptag;
            if (flags.HasDepth())       pDepthTag = ptag;
            if (flags.HasClipDepth())   pClipDepthTag = ptag;
            if (flags.HasRatio())       pRatioTag = ptag;
            if (flags.HasCharacterId()) pCharIdTag = ptag;
            if (flags.HasClassName())   pClassNameTag = ptag;
        }
    };
    struct SnapshotElement : public ListNode<SnapshotElement>
    {
        unsigned                    CreateFrame;
        int                         Depth;
        SourceTags                  Tags;
        UInt8                       PlaceType;
        UInt8                       Flags;
    };

    char                       pad0[40];
    struct SortedArray
    {
        SnapshotElement** Data;
        UPInt             Size;
        UPInt             Policy;
        UPInt GetSize() const { return Size; }
        SnapshotElement* const& operator[](UPInt i) const { return Data[i]; }
    } SnapshotSortedArray;

    SnapshotElement* FindDepth(int depth, UPInt* pidx = 0)
    {
        UPInt i = UpperBound(SnapshotSortedArray, depth);
        if (i != 0)
        {
            --i;
            if (SnapshotSortedArray[UPInt(i)]->Depth == depth)
            {
                if (pidx)
                    *pidx = i;
                return SnapshotSortedArray[UPInt(i)];
            }
        }
        return 0;
    }
    SnapshotElement* Add(int depth);

private:
    static int DepthLess(int depth, const SnapshotElement* pse)
    {
        return (depth < pse->Depth);
    }
    template<class Array, class Value>
    static UPInt UpperBound(const Array& arr, const Value& val)
    {
        SPInt first = 0;
        SPInt len   = (SPInt)arr.GetSize();
        SPInt half;
        SPInt middle;
        while(len > 0)
        {
            half = len >> 1;
            middle = first + half;
            if(DepthLess(val, arr[middle]))
            {
                len = half;
            }
            else
            {
                first = middle + 1;
                len   = len - half - 1;
            }
        }
        return (UPInt)first;
    }
};

class PlaceObject3Tag : public GFxPlaceObjectBase
{
public:
    UByte pData[1];

    virtual void             Trace(const char* str);
    virtual CharPosInfoFlags GetFlags() const;
    virtual void             AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned frame);

protected:
    UInt16          GetDepth() const;
    PlaceActionType GetPlaceType() const;
};

inline UInt16 PlaceObject3Tag::GetDepth() const
{
    StreamContext sc(pData);
    UByte po2Flags = sc.ReadU8();
    if (po2Flags & 0x80)
        sc.Skip(sizeof(void*));
    sc.Skip(1);
    return (sc.ReadU16());
}

inline GFxPlaceObjectBase::PlaceActionType PlaceObject3Tag::GetPlaceType() const
{
    StreamContext sc(pData);
    UByte po2Flags = sc.ReadU8();
    bool hasChar  = (po2Flags & 0x02) != 0;
    bool flagMove = (po2Flags & 0x01) != 0;
    if (hasChar && flagMove)
        return Place_Replace;
    else if (!hasChar && flagMove)
        return Place_Move;
    return Place_Add;
}

void PlaceObject3Tag::AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned frame)
{
    Trace(DAT_142c55330);
    UInt16 depth = GetDepth();
    UInt8 placeType = (UInt8)GetPlaceType();
    TimelineSnapshot::SnapshotElement* pse = psnapshot->FindDepth(depth);
    if (pse && pse->Flags & TimelineSnapshot::Flags_DeadOnArrival)
        pse = 0;
    if (!pse)
    {
        pse = psnapshot->Add(depth);
        pse->PlaceType   = placeType;
        pse->Tags.Assign(this);
        pse->CreateFrame = frame;
    }
    else
    {
        switch(placeType)
        {
        case Place_Move:
            pse->Tags.Union(this);
            break;
        case Place_Replace:
            if (pse->PlaceType != TimelineSnapshot::Place_Add)
                pse->PlaceType = Place_Replace;
            pse->Tags.Union(this);
            pse->CreateFrame = frame;
            break;
        default:
            pse->Tags.Assign(this);
            pse->CreateFrame = frame;
        }
    }
}

}}
}   // namespace f4m_1423150b0

// @f4 0x142315360
namespace f4m_142315360 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142315360
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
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
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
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
class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >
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
class RefCountVImpl : public RefCountImplCore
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
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
}
namespace Scaleform { namespace Alg {
template<class Array, class Value, class Less>
UPInt UpperBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;
    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(val, arr[middle]))
        {
            len = half;
        }
        else
        {
            first = middle + 1;
            len   = len - half - 1;
        }
    }
    return (UPInt)first;
}
template<class Array, class Value, class Less>
UPInt UpperBound(const Array& arr, const Value& val, Less less)
{
    return UpperBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace GFx {
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
private:
    struct PageType
    {
    };
    struct NodeType
    {
    };
private:
    PageType*   FirstPage;
    PageType*   LastPage;
    unsigned    NumElementsInPage;
    NodeType*   FirstEmptySlot;
    void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocDH :
    public ListAllocBase<T, PageSize, AllocatorDH<T, SID> >
{
};
}
namespace Scaleform { namespace GFx {
struct StreamContext
{
    const UByte*    pData;
    UPInt           DataSize;
    UPInt           CurByteIndex;
    unsigned        CurBitIndex;
    StreamContext(const UByte* pdata, UPInt sz = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF)) :
    pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0) {}
    UInt16      ReadU16();
    void        Align();
    void        Skip(UInt32 d);
};
inline void StreamContext::Align()
{
    if (CurBitIndex != 0)
        ++CurByteIndex;
    CurBitIndex = 0;
}
inline UInt16 StreamContext::ReadU16()
{
    Align();
    UInt16 v = (UInt16((pData[CurByteIndex]) | (UInt32(pData[CurByteIndex+1])<<8)));
    CurByteIndex += sizeof(UInt16);
    return v;
}
inline void StreamContext::Skip(UInt32 d)
{
    Align();
    CurByteIndex += d;
}
}}
namespace Scaleform {
namespace GFx {
class DisplayObjContainer;
class TimelineSnapshot;
class ActionPriority
{
public:
    enum Priority
    {
        AP_Highest      = 0,
        AP_Initialize      ,
        AP_InitClip        ,
        AP_Construct       ,
        AP_Frame           ,
        AP_Normal = AP_Frame,
        AP_Load            ,
        AP_Count
    };
};
class ExecuteTag
{
public:
    virtual ~ExecuteTag() ;
    virtual void    Execute(DisplayObjContainer* m)                           ;
    virtual void    ExecuteWithPriority(DisplayObjContainer* m, ActionPriority::Priority prio) ;
    virtual bool    IsRemoveTag() const ;
    virtual bool    IsActionTag() const ;
    virtual bool    IsInitImportActionsTag() const ;
    virtual void AddToTimelineSnapshot(TimelineSnapshot*, unsigned) ;
    virtual void Trace(const char*) ;
};
class GFxPlaceObjectBase : public ExecuteTag
{
public:
    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02,
    };
};
class PlaceObjectTag : public GFxPlaceObjectBase
{
public:
    bool            HasCxForm;
    UByte           pData[1];
    void            AddToTimelineSnapshot(TimelineSnapshot*, unsigned frame);
protected:
    UInt16          GetDepth() const;
};
}}
namespace Scaleform { namespace GFx {
class TimelineSnapshot
{
public:
    enum FlagsType
    {
        Flags_NoReplaceAllowed = 0x1,
        Flags_DeadOnArrival    = 0x2
    };
    struct SourceTags
    {
        GFxPlaceObjectBase*         pMainTag;
        GFxPlaceObjectBase*         pMatrixTag;
        GFxPlaceObjectBase*         pCxFormTag;
        GFxPlaceObjectBase*         pFiltersTag;
        GFxPlaceObjectBase*         pBlendModeTag;
        GFxPlaceObjectBase*         pDepthTag;
        GFxPlaceObjectBase*         pClipDepthTag;
        GFxPlaceObjectBase*         pRatioTag;
        GFxPlaceObjectBase*         pCharIdTag;
        GFxPlaceObjectBase*         pClassNameTag;
        inline void Assign(GFxPlaceObjectBase* ptag)
        {
            pMainTag = pMatrixTag = pCxFormTag = pFiltersTag =
                pBlendModeTag = pDepthTag = pClipDepthTag = pRatioTag =
                pCharIdTag = pClassNameTag = ptag;
        }
    };
    struct SnapshotElement : public ListNode<SnapshotElement>
    {
        unsigned                    CreateFrame;
        int                         Depth;
        SourceTags                  Tags;
        UInt8                       PlaceType;
        UInt8                       Flags;
    };
    ListAllocDH<SnapshotElement, 50>    SnapshotHeap;
    ArrayDH_POD<SnapshotElement*>       SnapshotSortedArray;
    SnapshotElement* FindDepth(int depth, UPInt* pidx = 0)
    {
        UPInt i = Alg::UpperBound(SnapshotSortedArray, depth, DepthLess);
        if (i != 0)
        {
            --i;
            if (SnapshotSortedArray[UPInt(i)]->Depth == depth)
            {
                if (pidx)
                    *pidx = i;
                return SnapshotSortedArray[UPInt(i)];
            }
        }
        return 0;
    }
private:
    static int DepthLess(int depth, const SnapshotElement* pse)
    {
        return (depth < pse->Depth);
    }
public:
    SnapshotElement* Add(int depth);
};
}}
namespace Scaleform { namespace GFx {
void PlaceObjectTag::AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned frame)
{
    Trace("\n");
    UInt16 depth = GetDepth();
    TimelineSnapshot::SnapshotElement* pse = psnapshot->FindDepth(depth);
    if (pse && pse->Flags & TimelineSnapshot::Flags_DeadOnArrival)
        pse = 0;
    if (!pse)
    {
        pse = psnapshot->Add(depth);
        pse->PlaceType   = (UInt8)PlaceObjectTag::Place_Add;
        pse->Tags.Assign(this);
        pse->CreateFrame = frame;
    }
    else
    {
        pse->Tags.Assign(this);
        pse->CreateFrame = frame;
    }
    pse->Flags |= TimelineSnapshot::Flags_NoReplaceAllowed;
}
UInt16 PlaceObjectTag::GetDepth() const
{
    StreamContext    sc(pData);
    sc.Skip(2);
    return (sc.ReadU16());
}
}}
}   // namespace f4m_142315360

// @f4 0x142315490
namespace f4m_142315490 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, RemoveObject2Tag::AddToTimelineSnapshot;
//      Src/GFx/GFx_SpriteDef.h (TimelineSnapshot), Kernel/SF_Alg.h (UpperBound), Kernel/SF_ListAlloc.h, Kernel/SF_List.h
// src: PC_PDB_2019 0x142315490
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;

namespace Scaleform {

namespace Alg {

template<class Array, class Value, class Less>
UPInt UpperBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(val, arr[middle]))
        {
            len = half;
        }
        else
        {
            first = middle + 1;
            len   = len - half - 1;
        }
    }
    return (UPInt)first;
}

template<class Array, class Value, class Less>
UPInt UpperBound(const Array& arr, const Value& val, Less less)
{
    return UpperBoundSliced(arr, 0, arr.GetSize(), val, less);
}

}

template<class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

struct ArrayDefaultPolicy { UPInt Capacity; };
template<class T, int SID> struct AllocatorDH_POD { void* pHeap; };

template<class T, class Allocator, class SizePolicy>
struct ArrayDataDH
{
    typedef T value_type;
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void* pHeap;
};

template<class ArrayData>
class ArrayBase
{
public:
    ArrayData Data;
    UPInt GetSize() const { return Data.Size; }
    const typename ArrayData::value_type& operator[](UPInt index) const { return Data.Data[index]; }
    void RemoveAt(UPInt index);
};

template<class T, int SID>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, ArrayDefaultPolicy> >
{
};

namespace GFx {

class GFxPlaceObjectBase {
public:
    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02,
        Place_Remove    = 0x03
    };
    typedef void* EventArrayType;

    virtual ~GFxPlaceObjectBase();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual EventArrayType* UnpackEventHandlers() const;
};

class ExecuteTag
{
public:
    typedef GFxPlaceObjectBase::EventArrayType EventArrayType;
    virtual ~ExecuteTag();
    virtual void e1();
    virtual void e2();
    virtual void e3();
    virtual void e4();
    virtual void e5();
    virtual void e6();
    virtual void Trace(const char* str);
    virtual void e8();
    virtual void CheckEventHandlers(void** ppse, EventArrayType* pEventHandlers);
};

class TimelineSnapshot {
public:
    enum PlaceType
    {
        Place_Add       = GFxPlaceObjectBase::Place_Add,
        Place_Move      = GFxPlaceObjectBase::Place_Move,
        Place_Replace   = GFxPlaceObjectBase::Place_Replace,
        Place_Remove    = GFxPlaceObjectBase::Place_Remove
    };
    enum FlagsType
    {
        Flags_NoReplaceAllowed = 0x1,
        Flags_DeadOnArrival    = 0x2
    };
    struct SourceTags
    {
        GFxPlaceObjectBase*         pMainTag;
        GFxPlaceObjectBase*         pMatrixTag;
        GFxPlaceObjectBase*         pCxFormTag;
        GFxPlaceObjectBase*         pFiltersTag;
        GFxPlaceObjectBase*         pBlendModeTag;
        GFxPlaceObjectBase*         pDepthTag;
        GFxPlaceObjectBase*         pClipDepthTag;
        GFxPlaceObjectBase*         pRatioTag;
        GFxPlaceObjectBase*         pCharIdTag;
        GFxPlaceObjectBase*         pClassNameTag;
        bool HasMainTag() const { return pMainTag != 0; }
    };
    struct SnapshotElement : public ListNode<SnapshotElement>
    {
        unsigned                    CreateFrame;
        int                         Depth;
        SourceTags                  Tags;
        UInt8                       PlaceType;
        UInt8                       Flags;
    };

    struct ListAllocDH
    {
        struct NodeType { NodeType* pNext; };
        void* FirstPage;
        void* LastPage;
        UPInt NumElementsInPage;
        NodeType* FirstEmptySlot;
        void* pHeapOrPtr;
        void Free(SnapshotElement* ptr)
        {
            NodeType* p = (NodeType*)ptr;
            p->pNext = FirstEmptySlot;
            FirstEmptySlot = p;
        }
    };
    struct SnapshotList_ : ListNode<SnapshotElement>
    {
        void Remove(SnapshotElement* pnode)
        {
            pnode->pPrev->pNext = pnode->pNext;
            pnode->pNext->pPrev = pnode->pPrev;
        }
    };

    ListAllocDH                         SnapshotHeap;
    ArrayDH_POD<SnapshotElement*, 2>    SnapshotSortedArray;
    SnapshotList_                       SnapshotList;
    void*                               pOwnerSprite;
    enum DirectionType
    {
        Direction_Forward,
        Direction_Backward
    } Direction;

    SnapshotElement* FindDepth(int depth, UPInt* pidx = 0)
    {
        UPInt i = Alg::UpperBound(SnapshotSortedArray, depth, DepthLess);
        if (i != 0)
        {
            --i;
            if (SnapshotSortedArray[UPInt(i)]->Depth == depth)
            {
                if (pidx)
                    *pidx = i;
                return SnapshotSortedArray[UPInt(i)];
            }
        }
        return 0;
    }
private:
    static int DepthLess(int depth, const SnapshotElement* pse)
    {
        return (depth < pse->Depth);
    }
public:
    SnapshotElement* Add(int depth);

    void RemoveAtIndex(UPInt idx)
    {
        SnapshotElement* pe = SnapshotSortedArray[idx];
        SnapshotList.Remove(pe);
        SnapshotSortedArray.RemoveAt(idx);
        SnapshotHeap.Free(pe);
    }
};

class RemoveObject2Tag : public ExecuteTag
{
public:
    UInt16 Depth;
    void AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned);
};

void RemoveObject2Tag::AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned)
{
    Trace("\n");
    UPInt index;
    TimelineSnapshot::SnapshotElement* pse = psnapshot->FindDepth(Depth, &index);
    if (pse && pse->PlaceType != TimelineSnapshot::Place_Add)
    {
        psnapshot->RemoveAtIndex(index);
        pse = 0;
    }
    if (pse)
    {
        if (pse->Tags.HasMainTag() && psnapshot->Direction == TimelineSnapshot::Direction_Forward)
        {
            GFxPlaceObjectBase::EventArrayType* pEventHandlers =
                pse->Tags.pMainTag->UnpackEventHandlers();

            if (pEventHandlers)
            {
                CheckEventHandlers((void**)&pse, pEventHandlers);
            }
        }
        if (pse)
            psnapshot->RemoveAtIndex(index);
    }
    if (!pse)
    {
        if (psnapshot->Direction == TimelineSnapshot::Direction_Forward)
        {
            pse = psnapshot->Add(Depth);
            pse->Depth  = Depth;
            pse->PlaceType  = TimelineSnapshot::Place_Remove;
            pse->Flags |= TimelineSnapshot::Flags_DeadOnArrival;
        }
    }
}

}}
}   // namespace f4m_142315490

// @f4 0x142315630
namespace f4m_142315630 {
struct ShaderSlot {
    uint8_t unk00[0x10];
    uint32_t id;
    uint32_t pad14;
    uint64_t values[10];
    uint8_t index;
    uint8_t flags;
};

ShaderSlot* FUN_1423185f0();

// Allocates and resets a slot.
ShaderSlot* FUN_142315630() {
    ShaderSlot* slot = FUN_1423185f0();
    if (slot) {
        slot->id = 0xffffffff;
        for (int i = 0; i < 10; ++i) {
            slot->values[i] = 0;
        }
        slot->index = 0xff;
        slot->flags = 0;
    }
    return slot;
}
}   // namespace f4m_142315630

// @f4 0x142315750
namespace f4m_142315750 {
struct Manager
{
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
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_142315750(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_142315750

// @f4 0x1423157b0
namespace f4m_1423157b0 {
struct Object
{
    uint8_t unknown000[0x4c];
    uint32_t field04c;
    uint32_t field050;
    uint32_t field054;
};

int32_t FUN_1422fa170();

int64_t FUN_1423157b0(Object* object)
{
    int32_t value = object->field054 - object->field050 + object->field04c;
    return FUN_1422fa170() - value;
}
}   // namespace f4m_1423157b0

// @f4 0x1423157d0
namespace f4m_1423157d0 {
struct Object
{
    uint8_t unknown000[0x4c];
    uint32_t field04c;
    uint32_t field050;
    uint32_t field054;
};

int32_t FUN_1422fa170();

int64_t FUN_1423157d0(Object* object)
{
    int32_t value = object->field054 - object->field050 + object->field04c;
    return FUN_1422fa170() - value;
}
}   // namespace f4m_1423157d0

// @f4 0x1423157f0
namespace f4m_1423157f0 {
struct Object
{
    uint8_t unknown000[0x4c];
    uint32_t field04c;
    uint32_t field050;
    uint32_t field054;
};

int32_t FUN_1422fa170();

int64_t FUN_1423157f0(Object* object)
{
    int32_t value = object->field054 - object->field050 + object->field04c;
    return FUN_1422fa170() - value;
}
}   // namespace f4m_1423157f0

// @f4 0x142315890
namespace f4m_142315890 {
// Always false (a trivial override).
bool FUN_142315890()
{
    return false;
}
}   // namespace f4m_142315890

// @f4 0x1423158a0
namespace f4m_1423158a0 {
struct Obj_1423158a0 {
    char pad[0x14];
    int value;
};

int FUN_1423158a0(int x, const Obj_1423158a0* o) {
    return x < o->value;
}
}   // namespace f4m_1423158a0

// @f4 0x1423158b0
namespace f4m_1423158b0 {
// Does nothing (an empty override or callback).
void FUN_1423158b0()
{
}
}   // namespace f4m_1423158b0

// @f4 0x1423158c0
namespace f4m_1423158c0 {
struct Object;

struct Object
{
	char pad00[0x3b8];
	unsigned int u3b8;
	char pad3bc[0x4];
	unsigned __int64 u3c0;
};



void FUN_1423158c0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u3b8 = 1;
	apThis->u3c0 = auiArg1;
}
}   // namespace f4m_1423158c0

// @f4 0x1423158e0
namespace f4m_1423158e0 {
struct Part {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Part part;
};

class Target {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Dispatch(void* a, Part** held, uint64_t b, uint64_t c, int32_t d, int32_t e, uint64_t f, uint64_t g);
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

Owner* FUN_142204680(Target* obj);
void FUN_1421aca00(Part* c);

void FUN_1423158e0(Holder* self, Target* obj)
{
    Part* held = &FUN_142204680(obj)->part;
    ++held->refCount;
    obj->Dispatch(&self->unk10, &held, 0, 0, -1, 4, 0, 0);
    Part* part = held;
    if (--part->refCount == 0)
        FUN_1421aca00(part);
}
}   // namespace f4m_1423158e0

// @f4 0x142315d00
namespace f4m_142315d00 {
uint64_t FUN_14220a6a0(uint64_t, uint32_t, uint64_t);

uint64_t FUN_142315d00(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x8);
    outputValue1 = 0x40000;
    const uint64_t callResult1 = FUN_14220a6a0(arg2, static_cast<uint32_t>(value1), reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_142315d00

// @f4 0x142315d30
namespace f4m_142315d30 {
struct Object
{
    uint8_t unknown000[8];
    uint16_t unknown008;
    uint8_t unknown00a[6];
    uint16_t unknown010;
};

void FUN_14220a6a0(uint64_t object, uint16_t first, uint32_t* out);

void FUN_142315d30(Object* object, uint64_t value)
{
    uint32_t result = object->unknown010;
    FUN_14220a6a0(value, object->unknown008, &result);
}
}   // namespace f4m_142315d30

// @f4 0x142315d60
namespace f4m_142315d60 {
struct Target_142315d60
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100(uint32_t* value) = 0;
    virtual void unk108() = 0;
    virtual float unk110() = 0;
    uint8_t unk08Data[0x2f78];   
    uint32_t flags;              
};

union Color_142315d60
{
    uint32_t value;              
    uint8_t bytes[4];            
};

struct Output_142315d60
{
    uint64_t unk00;              
    Color_142315d60 color;       
};

struct Holder_142315d60
{
    uint8_t unk00[0x10];         
    Target_142315d60* target;    
};

struct Context_142315d60
{
    uint8_t unk00[0x20];         
    Holder_142315d60* holder;    
};

void FUN_142315d60(Output_142315d60* output, Context_142315d60* context)
{
    Target_142315d60* target = context->holder->target;
    if ((uint8_t)(target->flags >> 17) & 1)
        return;

    float scaled = target->unk110() * 255.0f;
    double adjusted;
    if (scaled > 0.0f)
        adjusted = scaled + 0.5;
    else
        adjusted = scaled - 0.5;
    int rounded = (int)adjusted;

    output->color.bytes[3] = (uint8_t)rounded;
    uint32_t packed = output->color.value;
    target->unk100(&packed);
    target->flags |= 0x20000;
}
}   // namespace f4m_142315d60
