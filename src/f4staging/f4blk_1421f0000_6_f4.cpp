// src/f4staging/f4blk_1421f0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x1421f6700
namespace f4m_1421f6700 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421f6700
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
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
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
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
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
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
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    void Set(void* pmemAddr, const CRef& key);
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    void Set(const CRef& key)
    {
        BaseType::Set(this, key);
    }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
    };
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void    Set(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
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
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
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
}}
namespace Scaleform { namespace GFx {
struct ResourceBindData
{
};
class ResourceBinding
{
    friend class MovieDefImpl;
private:
    MemoryHeap*                     pHeap;
    unsigned               ResourceCount;
    ResourceBindData* pResources;
    mutable Lock                    ResourceLock;
    bool                   Frozen;
    union {
        Resource*                   pOwnerDefRes;
        MovieDefImpl*               pOwnerDefImpl;
    };
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform { namespace Render {
class MeshProvider
{
public:
    virtual ~MeshProvider() ;
    virtual void    AddRef() ;
    virtual void    Release() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace Render
{
    class ShapeMeshProvider;
}
namespace GFx {
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
};
class MovieDefImpl : public MovieDef
{
public:
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
	    GFx::ResourceBinding        ResourceBinding;
        ArrayLH<Ptr<MovieDefImpl>, StatMD_Other_Mem>    ImportSourceMovies;
        Lock                                            ImportSourceLock;
        ArrayLH<Ptr<MovieDefImpl>, StatMD_Other_Mem>    ResourceImports;
        HashLH<Render::ShapeMeshProvider*, Ptr<Render::ShapeMeshProvider> > BoundShapeMeshProviders;
    public:
        void                AddShapeMeshProvider(Render::ShapeMeshProvider* defMeshProv,
                                                 Render::ShapeMeshProvider* resolvedMeshProv);
    };
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
class ShapeMeshProvider : public MeshProvider_KeySupport
{
};
}}
namespace Scaleform { namespace GFx {
void MovieDefImpl::BindTaskData::AddShapeMeshProvider(Render::ShapeMeshProvider* defMeshProv,
                                                      Render::ShapeMeshProvider* resolvedMeshProv)
{
    Lock::Locker loc(&ImportSourceLock);
    BoundShapeMeshProviders.Set(defMeshProv, resolvedMeshProv);
}
}}
}   // namespace f4m_1421f6700

// @f4 0x1421f6b40
namespace f4m_1421f6b40 {
// src: PC_PDB_2019 0x1421f6b40 (function name, local names loadStack, loc, bd, fonts and rbd)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;

// src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
template <class Owner>
struct ListNode
{
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class, base and its slots up to Free)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
    virtual void SetLimitHandler(LimitHandler*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (GetGlobalHeap, Alloc, Free)
class Memory
{
public:
    static MemoryHeap* GetGlobalHeap() { return DAT_146577eb0; }
    static void* Alloc(size_t amount) { return DAT_146577eb0->Alloc(amount); }
    static void Free(void* block) { DAT_146577eb0->Free(block); }
};

// src: PDB 1.10.155 (class template, the new and delete operators in the global heap)
template <int Tag>
class NewOverrideBase
{
public:
    static void* operator new(size_t amount) { return Memory::Alloc(amount); }
    static void operator delete(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class, GetGlobalLog)
class Log
{
public:
    // Log::GetGlobalLog (src: PDB 1.10.155): the shared map has no name at this address.
    static Log* FUN_1421afab0();
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the comparison, the assignments, the accessors); the library declares every member forced inline
template <class Elem>
class Ptr
{
protected:
    Elem* pObject;

public:
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(Elem& target) : pObject(&target) {}
    __forceinline Ptr(Elem* target)
    {
        if (target)
            target->AddRef();
        pObject = target;
    }
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline bool operator==(const Ptr& peer) const { return pObject == peer.pObject; }
    __forceinline const Ptr<Elem>& operator=(const Ptr<Elem>& from)
    {
        if (from)
            from->AddRef();
        if (pObject)
            pObject->Release();
        pObject = from;
        return *this;
    }
    __forceinline const Ptr<Elem>& operator=(Elem* from)
    {
        if (from)
            from->AddRef();
        if (pObject)
            pObject->Release();
        pObject = from;
        return *this;
    }
    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }
};

// src: PDB 1.10.155 (struct, member Capacity, the constructor, GetCapacity)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t GetCapacity() const { return Capacity; }

    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap array allocator and its Free)
template <int StatTag>
class AllocatorBaseGH
{
public:
    // an empty array has no storage to give back
    static void Free(void* block)
    {
        if (block)
            Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, the local-heap array allocator)
template <int StatTag>
class AllocatorBaseLH
{
};

// src: PDB 1.10.155 (class template, the copy into place and the destruction of movable elements, last to first)
template <class Elem>
class ConstructorMov
{
public:
    static void Construct(void* place, const Elem& from)
    {
        ::new (place) Elem(from);
    }
    static void DestructArray(Elem* last, size_t number)
    {
        last += number - 1;
        for (size_t done = 0; done < number; ++done, --last)
            last->~Elem();
    }
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorGH : AllocatorBaseGH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorLH : AllocatorBaseLH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the constructor, the destructor, Reserve, ResizeNoConstruct)
template <class Elem, class AllocType, class PolicyType>
struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0) {}
    ~ArrayDataBase()
    {
        AllocType::DestructArray(Data, Size);
        AllocType::Free(Data);
    }

    void Reserve(const void*, unsigned __int64);

    void ResizeNoConstruct(const void* owner, unsigned __int64 wanted)
    {
        unsigned __int64 before = Size;

        if (wanted < before)
        {
            AllocType::DestructArray(Data + wanted, before - wanted);
            if (wanted < (Policy.GetCapacity() >> 1))
            {
                Reserve(owner, wanted);
            }
        }
        else if (wanted > Policy.GetCapacity())
        {
            Reserve(owner, wanted + (wanted >> 2));
        }
        Size = wanted;
    }

    Elem* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base, the constructor, PushBack)
template <class Elem, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<Elem, AllocType, PolicyType>
{
    typedef Elem Item;

    ArrayData() : ArrayDataBase<Elem, AllocType, PolicyType>() {}

    void PushBack(const Elem& item)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        AllocType::Construct(this->Data + this->Size - 1, item);
    }
};

// src: PDB 1.10.155 (class template, member Data, the constructor, GetSize, the element access, PushBack)
template <class DataType>
class ArrayBase
{
public:
    ArrayBase() : Data() {}

    size_t GetSize() const { return Data.Size; }
    const typename DataType::Item& operator[](size_t at) const { return Data.Data[at]; }
    void PushBack(const typename DataType::Item& item) { Data.PushBack(item); }

protected:
    DataType Data;
};

// src: PDB 1.10.155 (class template, base, the constructor)
template <class Elem, int StatTag = 2, class Policy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<Elem, AllocatorGH<Elem, StatTag>, Policy> >
{
public:
    Array() : ArrayBase<ArrayData<Elem, AllocatorGH<Elem, StatTag>, Policy> >() {}
};

// src: PDB 1.10.155 (class template, base)
template <class Elem, int StatTag = 2, class Policy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<Elem, AllocatorLH<Elem, StatTag>, Policy> >
{
};

// src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef and Release, both out of line)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, bases)
template <class Owner, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};

// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};

// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};

// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;

// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word, the releasing store, the acquiring load)
template <class Elem>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(Elem)> RawOps;
    union Overlay
    {
        Elem typed;
        long raw;
    };

public:
    static Elem ExchangeAdd_NoSync(volatile Elem* target, Elem amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
    static void Store_Release(volatile Elem* target, Elem value) { *target = value; }
    static Elem Load_Acquire(const volatile Elem* source) { return *source; }
};

// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data union, the data descriptor with its size and release; the constructors, Clear, AppendString and CompareNoCase are out of line)
class String
{
protected:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
        // the size without the top flag bit
        size_t GetSize() const { return Size & ~(static_cast<size_t>(1) << 63); }
    };

    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    // the data pointer without the heap-type bits, read and masked through the class's data union
    union DataDescUnion
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    DataDesc* GetData() const
    {
        DataDescUnion bits;
        bits.pData = pData;
        bits.HeapTypeBits = bits.HeapTypeBits & ~static_cast<unsigned __int64>(3);
        return bits.pData;
    }

public:
    String(const char*);
    String(const String&);
    ~String() { GetData()->Release(); }
    const char* ToCStr() const { return GetData()->Data; }
    size_t GetSize() const { return GetData()->GetSize(); }
    void Clear();
    void AppendString(const char*, __int64 = -1);
    void operator+=(const char* text) { AppendString(text); }
    bool operator==(const char* text) const { return strcmp(GetData()->Data, text) == 0; }
    static int CompareNoCase(const char*, const char*);
};

// src: PDB 1.10.155 (class, base)
class StringLH : public String
{
};

// src: PDB 1.10.155 (class template, the atomic value, its acquiring load)
template <class Elem>
class AtomicValueBase
{
public:
    Elem Load_Acquire() const { return AtomicOps<Elem>::Load_Acquire(&Value); }

    volatile Elem Value;
};

// src: PDB 1.10.155 (class template, base)
template <class Elem>
class AtomicInt : public AtomicValueBase<Elem>
{
};

// src: PDB 1.10.155 (class template, base, the pointer access)
template <class Elem>
class AtomicPtr : public AtomicValueBase<Elem*>
{
public:
    Elem* operator->() const { return this->Load_Acquire(); }
    operator Elem*() const { return this->Load_Acquire(); }
};

class MutexImpl;
class WaitConditionImpl;

// src: PDB 1.10.155 (class, its bases and member pImpl as one gap, DoLock, Unlock, the scoped locker)
class Mutex
{
    unsigned char unknown000[0x28];

public:
    void DoLock();
    void Unlock();

    // src: PDB 1.10.155 (class, member pMutex, the constructor, the destructor)
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* target)
        {
            pMutex = target;
            pMutex->DoLock();
        }
        ~Locker() { pMutex->Unlock(); }
    };
};

// src: PDB 1.10.155 (class, member pImpl, Wait, NotifyAll)
class WaitCondition
{
    WaitConditionImpl* pImpl;

public:
    bool Wait(Mutex*, unsigned int = 0xffffffff);
    void NotifyAll();
};

namespace Render
{
template <class Coord>
class Rect;
template <class Coord>
class Point;
class Font;
}

namespace GFx
{
class ImageCreator;
class ImageFileHandlerRegistry;
class ParseControl;
class TaskManager;
class ZlibSupportBase;
class ASSupport;
class ResourceWeakLib;
class FileOpener;
class URLBuilder;
class FontPackParams;
class FontCompactorParams;
class ImagePackParamsBase;
class ResourceKey;
class ResourceLibBase;
class DisplayContext;
class DisplayObjectBase;
class MovieDefImpl;
class LoaderImpl;
class StateBagImpl;
class TempBindData;
class LoadStates;
class MovieBindProcess;

// src: PDB 1.10.155 (class template, the virtual destructor, LogError and LogWarning)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
    void LogError(const char*, ...) const;
    void LogWarning(const char*, ...) const;
};

// src: PDB 1.10.155 (class, the empty base of the file type constants)
class FileTypeConstants
{
};

// src: PDB 1.10.155 (class, base, the font library's state type, member SType)
class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_FontLib = 20
    };

protected:
    StateType SType;
};

class FontLib;

// src: PDB 1.10.155 (class, base, the first virtual slots, GetDefaultFontLibName, GetFontLib)
class StateBag : public FileTypeConstants
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(State::StateType, State*);
    virtual State* GetStateAddRef(State::StateType) const;

    inline Ptr<FontLib> GetFontLib() const;
    const char* GetDefaultFontLibName() const;
};

// src: PDB 1.10.155 (class, bases, member pLog, GetLog)
class LogState : public State, public LogBase<LogState>
{
    Ptr<Log> pLog;

public:
    Log* GetLog() const { return pLog ? pLog.GetPtr() : Log::FUN_1421afab0(); }
};

// src: PDB 1.10.155 (class, base)
class FontLib : public State
{
};

// src: PDB 1.10.155 (StateBag::GetFontLib, defined after the font library's class)
inline Ptr<FontLib> StateBag::GetFontLib() const
{
    return *(FontLib*)GetStateAddRef(State::State_FontLib);
}

class ImportVisitor;

// src: PDB 1.10.155 (class, base, members pFileOpener, pURLBulider, pImageCreator, pImageFileHandlerRegistry, pImportVisitor, pFontPackParams, pFontCompactorParams and pImagePackParams)
class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
{
public:
    Ptr<FileOpener> pFileOpener;
    Ptr<URLBuilder> pURLBulider;
    Ptr<ImageCreator> pImageCreator;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    Ptr<ImportVisitor> pImportVisitor;
    Ptr<FontPackParams> pFontPackParams;
    Ptr<FontCompactorParams> pFontCompactorParams;
    Ptr<ImagePackParamsBase> pImagePackParams;
};

// src: PDB 1.10.155 (class, base, the loader's constants)
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadWaitCompletion = 1,
        LoadDisableImports = 0x100000
    };
};

// src: PDB 1.10.155 (class, base, the uses of a file, the location of a file)
class URLBuilder : public State
{
public:
    enum FileUse
    {
        File_Regular = 0,
        File_Import = 1
    };

    struct LocationInfo
    {
        FileUse Use;
        String FileName;
        String ParentPath;

        LocationInfo(FileUse kind, const String& name = "", const String& parent = "")
            : Use(kind), FileName(name), ParentPath(parent)
        {
        }
    };
};

// src: PDB 1.10.155 (class, the identifier of a resource)
class ResourceId
{
private:
    unsigned long Id;
};

class ResourceReport;

// src: PDB 1.10.155 (class, base, its friend ResourceWeakLib, the image type and the bitmap use, members RefCount and pLib, the first virtual slots, AddRef, Release, GetResourceType, GetResourceUse)
class Resource : public NewOverrideBase<2>
{
    friend class ResourceWeakLib;

public:
    enum ResourceType
    {
        RT_Image = 1
    };
    enum ResourceUse
    {
        Use_Bitmap = 1
    };

    virtual ~Resource();
    virtual ResourceKey GetKey();
    virtual unsigned int GetResourceTypeCode() const;
    virtual ResourceReport* GetResourceReport();

    void AddRef();
    void Release();

    // the type code's second byte
    ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xff00) >> 8); }
    // the type code's low byte
    ResourceUse GetResourceUse() const { return (ResourceUse)(GetResourceTypeCode() & 0xff); }

private:
    AtomicInt<long> RefCount;
    ResourceLibBase* pLib;
};

// src: PDB 1.10.155 (class, base)
class ImageResource : public Resource
{
};

// src: PDB 1.10.155 (class, base, ResolveTextureGlyphs)
class FontResource : public Resource
{
public:
    void ResolveTextureGlyphs();
};

// src: PDB 1.10.155 (class, base, the definition type, the identifier, its virtual slots)
class CharacterDef : public Resource
{
    ResourceId Id;

public:
    enum CharacterDefType
    {
        Unknown = 0
    };

    virtual CharacterDefType GetType() const;
    virtual void Display(DisplayContext&, DisplayObjectBase*);
    virtual bool DefPointTestLocal(const Render::Point<float>&, bool, const DisplayObjectBase*) const;
    virtual Render::Rect<float> GetBoundsLocal(float) const;
    virtual Render::Rect<float> GetRectBoundsLocal(float) const;
};

// src: PDB 1.10.155 (class, base, GetVersion and GetFrameCount)
class TimelineDef : public CharacterDef
{
public:
    virtual unsigned int GetVersion() const;
    virtual unsigned int GetFrameCount() const;
};

// src: PDB 1.10.155 (class, vfptr)
class ResourceReport
{
public:
    virtual void unknown000();
};

// src: PDB 1.10.155 (class, bases, the import visitor interface, the ActionScript 3 attribute, the pure virtual slots up to GetFileAttributes)
class MovieDef : public Resource, public StateBag
{
public:
    // src: PDB 1.10.155 (struct, the virtual destructor and Visit)
    struct ImportVisitor
    {
        virtual ~ImportVisitor() {}
        virtual void Visit(MovieDef*, MovieDef*, const char*) = 0;
    };

    enum FileAttrFlags
    {
        FileAttr_UseActionScript3 = 0x8
    };

    virtual unsigned int GetVersion() const = 0;
    virtual unsigned int GetLoadingFrame() const = 0;
    virtual float GetWidth() const = 0;
    virtual float GetHeight() const = 0;
    virtual unsigned int GetFrameCount() const = 0;
    virtual float GetFrameRate() const = 0;
    virtual Render::Rect<float> GetFrameRect() const = 0;
    virtual unsigned int GetSWFFlags() const = 0;
    virtual const char* GetFileURL() const = 0;
    virtual void WaitForLoadFinish(bool) const = 0;
    virtual void WaitForFrame(unsigned int) const = 0;
    virtual unsigned int GetFileAttributesA() const = 0;
};

// src: PDB 1.10.155 (class, bases, Visit)
class ImportVisitor : public State, public MovieDef::ImportVisitor, public FileTypeConstants
{
public:
    virtual void Visit(MovieDef*, MovieDef*, const char*) = 0;
};

// src: PDB 1.10.155 (class, base, the progress information, ProgressUpdate)
class ProgressHandler : public State
{
public:
    // src: PDB 1.10.155 (struct, members FileUrl, BytesLoaded, TotalBytes, FrameLoading and TotalFrames, the constructor)
    struct Info
    {
        String FileUrl;
        unsigned int BytesLoaded;
        unsigned int TotalBytes;
        unsigned int FrameLoading;
        unsigned int TotalFrames;

        Info(const String& url, unsigned int loaded, unsigned int total, unsigned int loading, unsigned int frames)
            : FileUrl(url), BytesLoaded(loaded), TotalBytes(total), FrameLoading(loading), TotalFrames(frames)
        {
        }
    };

    virtual void ProgressUpdate(const Info&) = 0;
};

class ResourceBinding;

// src: PDB 1.10.155 (struct, members pResource and pBinding, the constructor, the assignment)
struct ResourceBindData
{
    Ptr<Resource> pResource;
    ResourceBinding* pBinding;

    ResourceBindData()
    {
        pBinding = 0;
    }
    ResourceBindData& operator=(const ResourceBindData& from)
    {
        pResource = from.pResource;
        pBinding = from.pBinding;
        return *this;
    }
};

// src: PDB 1.10.155 (class, members pHeap, ResourceCount, pResources and Frozen with the lock as a gap, its friend MovieDefImpl, SetBindData, GetResourceData_Locked, GetResourceData)
class ResourceBinding
{
    friend class MovieDefImpl;

private:
    MemoryHeap* pHeap;
    volatile unsigned int ResourceCount;
    ResourceBindData* volatile pResources;
    unsigned char unknown018[0x28];
    volatile bool Frozen;
    unsigned char unknown048[0x8];

public:
    void SetBindData(unsigned int, const ResourceBindData&);
    void GetResourceData_Locked(ResourceBindData*, unsigned int) const;
    inline void GetResourceData(ResourceBindData* into, unsigned int slot) const
    {
        if (Frozen && (slot < ResourceCount))
            *into = pResources[slot];
        else
            GetResourceData_Locked(into, slot);
    }
};

// src: PDB 1.10.155 (class, the data interface with its slots up to CreateResource, members pInterface and hData, IsValid, CreateResource)
class ResourceData
{
public:
    class DataInterface
    {
    public:
        virtual ~DataInterface() {}
        virtual void AddRef(void*);
        virtual void Release(void*);
        virtual bool CreateResource(void*, ResourceBindData*, LoadStates*, MemoryHeap*) const = 0;
    };

protected:
    DataInterface* pInterface;
    void* hData;

public:
    bool IsValid() const { return pInterface != 0; }
    bool CreateResource(ResourceBindData* into, LoadStates* states, MemoryHeap* heap) const
    {
        return pInterface ? pInterface->CreateResource(hData, into, states, heap) : 0;
    }
};

// src: PDB 1.10.155 (class, the imported symbol, members Imports, SourceUrl, Frame, ImportIndex and pNext)
class ImportData
{
public:
    struct Symbol
    {
        String SymbolName;
        int CharacterId;
        unsigned int BindIndex;
    };

    ArrayLH<Symbol> Imports;
    StringLH SourceUrl;
    unsigned int Frame;
    unsigned int ImportIndex;
    AtomicPtr<ImportData> pNext;
};

// src: PDB 1.10.155 (struct, members Data, BindIndex and pNext)
struct ResourceDataNode
{
    ResourceData Data;
    unsigned int BindIndex;
    AtomicPtr<ResourceDataNode> pNext;
};

// src: PDB 1.10.155 (struct, members Id, pFontData, BindIndex and pNext)
struct FontDataUseNode
{
    ResourceId Id;
    Ptr<Render::Font> pFontData;
    unsigned int BindIndex;
    AtomicPtr<FontDataUseNode> pNext;
};

// src: PDB 1.10.155 (struct, members Frame, BytesLoaded, FontCount, ImportCount, ResourceCount, pImportData, pFontData, pResourceData and pNextFrame)
struct FrameBindData
{
    unsigned int Frame;
    unsigned int BytesLoaded;
    unsigned int FontCount;
    unsigned int ImportCount;
    unsigned int ResourceCount;
    ImportData* pImportData;
    FontDataUseNode* pFontData;
    ResourceDataNode* pResourceData;
    AtomicPtr<FrameBindData> pNextFrame;
};

// src: PDB 1.10.155 (class, base, members mMutex, WC and LoadFinished, GetMutex, UpdateNotify, WaitForNotify, NotifyLoadFinished)
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
{
    Mutex mMutex;
    WaitCondition WC;
    bool LoadFinished;

public:
    Mutex& GetMutex() { return mMutex; }
    void UpdateNotify() { WC.NotifyAll(); }
    void WaitForNotify() { WC.Wait(&mMutex); }
    void NotifyLoadFinished()
    {
        Mutex::Locker guard(&mMutex);
        LoadFinished = true;
        WC.NotifyAll();
    }
};

// src: PDB 1.10.155 (struct, the file length; the rest of the header as one gap)
struct MovieHeaderData
{
    unsigned long FileLength;
    unsigned char unknown004[0x7c];
};

// src: PDB 1.10.155 (class, bases, the load states, the binding data, member pData, its load data, GetFileBytes, GetFileAttributes)
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieLoadState
    {
        LS_Uninitialized = 0,
        LS_LoadingFrames = 1,
        LS_LoadFinished = 2,
        LS_LoadCanceled = 3
    };

    // src: PDB 1.10.155 (struct, members pFrameData, pFrameDataLast, pImports, pImportsLast, pFonts, pFontsLast, pResourceNodes and pResourceNodesLast)
    struct DefBindingData
    {
        AtomicPtr<FrameBindData> pFrameData;
        FrameBindData* pFrameDataLast;
        AtomicPtr<ImportData> pImports;
        ImportData* pImportsLast;
        AtomicPtr<FontDataUseNode> pFonts;
        FontDataUseNode* pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode* pResourceNodesLast;
    };

    // src: PDB 1.10.155 (class, base; its members as one gap)
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
    {
    protected:
        unsigned char unknown010[0x28];
    };
    // src: PDB 1.10.155 (class, base, members FileURL, Header, FileAttributes, LoadState, pFrameUpdate and BindData with gaps, its friends, the public GetFirstFrameBindData)
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieDataDef;
        friend class LoadProcess;
        friend class MovieDefImpl;
        friend class MovieBindProcess;

        unsigned char unknown038[0x10];
        StringLH FileURL;
        MovieHeaderData Header;
        unsigned int FileAttributes;
        unsigned char unknown0d4[0x10];
        MovieLoadState LoadState;
        unsigned char unknown0e8[0x10];
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData BindData;
        unsigned char unknown140[0xd0];

    public:
        FrameBindData* GetFirstFrameBindData() const { return BindData.pFrameData; }
    };

    unsigned long GetFileBytes() const { return pData->Header.FileLength; }
    unsigned int GetFileAttributesA() const { return pData->FileAttributes; }

    unsigned char unknown028[0x18];
    Ptr<LoadTaskData> pData;
};

// src: PDB 1.10.155 (class, base, the bind states, members pStateBag, pLoaderImpl, pBindStates and pBindData, the binding data)
class MovieDefImpl : public MovieDef
{
public:
    enum BindStateType
    {
        BS_NotStarted = 0,
        BS_InProgress = 1,
        BS_Finished = 2,
        BS_Canceled = 3,
        BS_Error = 4,
        BS_StateMask = 0xf,
        BSF_Frame1Loaded = 0x100,
        BSF_LastFrameLoaded = 0x200
    };

    // src: PDB 1.10.155 (class, base, its friends, members pHeap, pDataDef, pDefImpl_Unsafe, LoadFlags, ResourceBinding, BindState, pBindUpdate, BindingFrame, BytesLoaded and BindingCanceled with the import tables as one gap, the accessors, GetMovieDefImplAddRef, SetBindState, ResolveImport, ResolveImportThroughFontLib)
    class BindTaskData : public RefCountBase<BindTaskData, 2>
    {
        friend class MovieDefImpl;
        friend class MovieBindProcess;

        MemoryHeap* pHeap;
        Ptr<MovieDataDef> pDataDef;
        MovieDefImpl* pDefImpl_Unsafe;
        unsigned int LoadFlags;
        GFx::ResourceBinding ResourceBinding;
        unsigned char unknown080[0x60];
        volatile unsigned int BindState;
        Ptr<LoadUpdateSync> pBindUpdate;
        volatile unsigned int BindingFrame;
        volatile unsigned long BytesLoaded;
        volatile bool BindingCanceled;

    public:
        MemoryHeap* GetBindDataHeap() const { return pHeap; }
        MovieDataDef* GetDataDef() const { return pDataDef; }
        MovieDefImpl* GetMovieDefImplAddRef();
        void SetBindState(unsigned int);
        unsigned int GetBindState() const { return BindState; }
        BindStateType GetBindStateType() const { return (BindStateType)(BindState & BS_StateMask); }
        unsigned int GetBindStateFlags() const { return BindState & ~BS_StateMask; }
        LoadUpdateSync* GetBindUpdateSync() const { return pBindUpdate; }
        void ResolveImport(ImportData*, MovieDefImpl*, LoadStates*, bool);
        bool ResolveImportThroughFontLib(ImportData*);
    };

    Ptr<StateBagImpl> pStateBag;
    Ptr<LoaderImpl> pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<BindTaskData> pBindData;
};

// src: PDB 1.10.155 (class, base, members pBindStates, pLog, pProgressHandler, pTaskManager, RelativePath and ThreadedLoading with gaps, CloneForImport and the accessors)
class LoadStates : public RefCountBase<LoadStates, 2>
{
public:
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    Ptr<ParseControl> pParseControl;
    Ptr<ProgressHandler> pProgressHandler;
    Ptr<TaskManager> pTaskManager;
    unsigned char unknown038[0x30];
    String RelativePath;
    bool ThreadedLoading;
    unsigned char unknown078[0x18];

    LoadStates* CloneForImport() const;

    MovieDefBindStates* GetBindStates() const { return pBindStates.GetPtr(); }
    LogState* GetLogState() const { return pLog; }
    Log* GetLog() const { return pLog ? pLog->GetLog() : 0; }
    ProgressHandler* GetProgressHandler() const { return pProgressHandler; }
    FontPackParams* GetFontPackParams() const { return pBindStates->pFontPackParams; }
    const String& GetRelativePath() const { return RelativePath; }
    bool IsThreadedLoading() const { return ThreadedLoading || pTaskManager; }
};

// src: PDB 1.10.155 (class, bases, the load stack item, CreateMovie_LoadState)
class LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
{
public:
    // src: PDB 1.10.155 (struct, members pDefImpl and pNext, the constructor)
    struct LoadStackItem
    {
        LoadStackItem(MovieDefImpl* owner) : pDefImpl(owner), pNext(NULL) {}
        MovieDefImpl* pDefImpl;
        LoadStackItem* pNext;
    };

    static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const URLBuilder::LocationInfo&, unsigned int, LoadStackItem* = 0,
                                               size_t = 0);
};

// src: PDB 1.10.155 (class, base, the virtual destructor and Execute; the task id and state as one gap)
class Task : public RefCountBase<Task, 2>
{
public:
    virtual ~Task();
    virtual void Execute() = 0;

protected:
    unsigned char unknown010[0x8];
};

// src: PDB 1.10.155 (class, base, member pLoadStates)
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates> pLoadStates;
};

// src: PDB 1.10.155 (class, its virtual slots up to AddResource; its reference-count base is not written, the function never counts it)
class ImagePacker
{
public:
    virtual ~ImagePacker();
    virtual void SetBindData(MovieDefImpl::BindTaskData*) = 0;
    virtual void AddImageFromResource(ImageResource*, const char*) = 0;
    virtual void AddResource(ResourceDataNode*, ImageResource*) = 0;
};

// src: PDB 1.10.155 (class, base, members pFrameBindData, GlyphTextureIdGen, pImagePacker, pBindData, pDataDef, Stripped, pLoadStack and pTempBindData, BindNextFrame, the bind state accessors, GetNextFrameBindData, FinishBinding)
class MovieBindProcess : public LoaderTask
{
    FrameBindData* pFrameBindData;
    ResourceId GlyphTextureIdGen;
    Ptr<ImagePacker> pImagePacker;
    Ptr<MovieDefImpl::BindTaskData> pBindData;
    MovieDataDef* pDataDef;
    bool Stripped;
    LoaderImpl::LoadStackItem* pLoadStack;
    TempBindData* pTempBindData;

public:
    MovieDefImpl::BindStateType BindNextFrame();

    void SetBindState(unsigned int state)
    {
        if (pBindData)
            pBindData->SetBindState(state);
    }
    unsigned int GetBindState() const { return pBindData->GetBindState(); }
    MovieDefImpl::BindStateType GetBindStateType() const { return pBindData->GetBindStateType(); }
    unsigned int GetBindStateFlags() const { return pBindData->GetBindStateFlags(); }

    FrameBindData* GetNextFrameBindData()
    {
        if (pFrameBindData)
            return pFrameBindData->pNextFrame;
        return pDataDef->pData->GetFirstFrameBindData();
    }

    void FinishBinding();
};

void GFx_GenerateFontBitmaps(FontPackParams*, const Array<FontResource*, 2, ArrayDefaultPolicy>&, ImageCreator*, Log*, ResourceId*,
                             MemoryHeap*, bool);

// MatchFileNames (src: PDB 1.10.155): the shared map's only name at this address is a placeholder-kind name, not the
// function's own.
bool FUN_1421fc110(const String&, const String&);

// src: PC_PDB_2019 0x1421f6b40
MovieDefImpl::BindStateType MovieBindProcess::BindNextFrame()
{
    // after a cancel the bind data may already be gone
    if (!pBindData)
        return MovieDefImpl::BS_Canceled;

    MovieDefImpl::BindStateType first = GetBindStateType();

    if (first != MovieDefImpl::BS_InProgress)
    {
        if (first == MovieDefImpl::BS_NotStarted)
        {
            SetBindState(MovieDefImpl::BS_InProgress | GetBindStateFlags());
        }
        else
        {
            return first;
        }
    }

    // the next frame's data, waiting for the loader when it is not there yet
    FrameBindData* frame = GetNextFrameBindData();

    if (!frame)
    {
        MovieDataDef::LoadTaskData* loading = pDataDef->pData;

        Mutex::Locker guard(&loading->pFrameUpdate->GetMutex());
        frame = GetNextFrameBindData();
        while ((frame == 0) &&
               (loading->LoadState == MovieDataDef::LS_LoadingFrames) &&
               !pBindData->BindingCanceled)
        {
            loading->pFrameUpdate->WaitForNotify();
            frame = GetNextFrameBindData();
        }
        if (loading->LoadState == MovieDataDef::LS_LoadCanceled)
            pBindData->BindingCanceled = true;
    }

    if (!frame || pBindData->BindingCanceled)
    {
        // a failed load ends the binding too
        FinishBinding();
        MovieDefImpl::BindStateType ending = pBindData->BindingCanceled ?
                        MovieDefImpl::BS_Canceled : MovieDefImpl::BS_Error;
        SetBindState(ending | GetBindStateFlags());
        Ptr<LoadUpdateSync> sync = pBindData->GetBindUpdateSync();
        pBindData = 0;
        sync->NotifyLoadFinished();
        return ending;
    }

    pFrameBindData = frame;

    LoadStates* states = pLoadStates;
    unsigned int flags = pBindData->LoadFlags;

    // the frame's imports
    if (!(flags & Loader::LoadDisableImports))
    {
        unsigned int index;
        ImportData* import = frame->pImportData;

        Ptr<FontLib> fontLib;
        Ptr<MovieDefImpl> self = *pBindData->GetMovieDefImplAddRef();
        if (self)
        {
            fontLib = self->GetFontLib();
        }

        for (index = 0; index < frame->ImportCount;
                        index++, import = import->pNext)
        {
            const String& url = import->SourceUrl;

            // the IME candidate list font, or a font library file, is taken from the font library
            if ((import->Imports.GetSize() > 0 && import->Imports[0].SymbolName == "$IMECandidateListFont") ||
                (fontLib && ((self && FUN_1421fc110(url, self->GetDefaultFontLibName())) ||
                             FUN_1421fc110(url, String("gfxfontlib.swf")))))
            {
                pBindData->ResolveImportThroughFontLib(import);
                continue;
            }

            MovieDefImpl* imported = 0;

            Ptr<LoadStates> importStates = *states->CloneForImport();
            unsigned int importFlags = flags | Loader::LoadWaitCompletion;

            // this file joins the load stack while its import loads
            LoaderImpl::LoadStackItem loadStack(pBindData->pDefImpl_Unsafe);
            if (!pLoadStack)
                pLoadStack = &loadStack;
            else
            {
                LoaderImpl::LoadStackItem* last = pLoadStack;
                while (last->pNext)
                    last = last->pNext;
                last->pNext = &loadStack;
            }

            // a stripped file tries the import's .gfx file first
            if (Stripped && (url.GetSize() > 4) &&
                    (String::CompareNoCase(url.ToCStr() +
                    (url.GetSize() - 4), ".swf") == 0))
            {
                URLBuilder::LocationInfo loc(URLBuilder::File_Import,
                                             url, states->GetRelativePath());
                loc.FileName.Clear();
                loc.FileName.AppendString(url.ToCStr(), url.GetSize() - 4);
                loc.FileName += ".gfx";

                imported = LoaderImpl::CreateMovie_LoadState(importStates,
                                                             loc, importFlags, pLoadStack);
            }

            if (!imported)
            {
                URLBuilder::LocationInfo loc(URLBuilder::File_Import,
                                             url, states->GetRelativePath());
                imported = LoaderImpl::CreateMovie_LoadState(importStates,
                                                             loc, importFlags, pLoadStack);
            }

            // and leaves it again
            if (pLoadStack == &loadStack)
                pLoadStack = NULL;
            else
            {
                LoaderImpl::LoadStackItem* last = pLoadStack;
                while (last->pNext)
                {
                    if (last->pNext == &loadStack)
                    {
                        last->pNext = last->pNext->pNext;
                        break;
                    }
                    last = last->pNext;
                }
            }

            // an import must use the same ActionScript version as this file
            if (imported &&
                ((imported->GetFileAttributesA() & MovieDef::FileAttr_UseActionScript3) !=
                 (pDataDef->GetFileAttributesA() & MovieDef::FileAttr_UseActionScript3)))
            {
                imported->Release();
                imported = NULL;
                if (states->GetLogState())
                    states->GetLogState()->LogError("ActionScript version mismatched between main and import '%s' files",
                        url.ToCStr());
            }

            if (!imported)
            {
                FinishBinding();
                SetBindState(MovieDefImpl::BS_Error | GetBindStateFlags());
                return MovieDefImpl::BS_Error;
            }
            else
            {
                bool itself = (imported->pBindData == pBindData);
                if (itself && states->GetLogState())
                    states->GetLogState()->LogWarning("Self recursive import detected in '%s'",
                                                      url.ToCStr());

                pBindData->ResolveImport(import, imported, states, itself);

                // the import visitor hears of each resolved import
                ImportVisitor* visitor = states->GetBindStates()->pImportVisitor;
                if (visitor)
                {
                    Ptr<MovieDefImpl> owner = *pBindData->GetMovieDefImplAddRef();
                    if (owner)
                        visitor->Visit(owner, imported, url.ToCStr());
                }

                imported->Release();
            }
        }
    }

    // the frame's resources
    ResourceDataNode* node = frame->pResourceData;
    unsigned int made;
    ResourceBinding& binding = pBindData->ResourceBinding;
    MemoryHeap* heap = pBindData->GetBindDataHeap();

    for (made = 0; made < frame->ResourceCount; made++, node = node->pNext)
    {
        // a node without data keeps its slot empty
        if (node->Data.IsValid())
        {
            ResourceBindData bd;
            bd.pBinding = &binding;
            bd.pResource = 0;

            if (!pBindData->BindingCanceled && node->Data.CreateResource(&bd, states, heap))
            {
                if (pImagePacker && bd.pResource->GetResourceType() == Resource::RT_Image)
                {
                    if (bd.pResource->GetResourceUse() == Resource::Use_Bitmap)
                    {
                        ImageResource* image = (ImageResource*)(Resource*)bd.pResource;
                        pImagePacker->AddResource(node, image);
                    }
                }

                binding.SetBindData(node->BindIndex, bd);
            }
            else
            {
                if (pBindData->BindingCanceled)
                {
                    FinishBinding();
                    SetBindState(MovieDefImpl::BS_Canceled | GetBindStateFlags());
                    Ptr<LoadUpdateSync> sync = pBindData->GetBindUpdateSync();
                    pBindData = 0;
                    sync->NotifyLoadFinished();
                    return MovieDefImpl::BS_Canceled;
                }

                binding.SetBindData(node->BindIndex, bd);
            }
        }
    }

    // the fonts of this frame
    if (frame->FontCount)
    {
        Array<FontResource*> fonts;

        FontDataUseNode* use = frame->pFontData;
        unsigned int seen;

        for (seen = 0; seen < frame->FontCount;
                       seen++, use = use->pNext)
        {
            ResourceBindData rbd;
            binding.GetResourceData(&rbd, use->BindIndex);

            if (rbd.pResource)
            {
                FontResource* font = (FontResource*)rbd.pResource.GetPtr();
                font->ResolveTextureGlyphs();
                fonts.PushBack(font);
            }
        }

        if (fonts.GetSize())
        {
            if (states->GetFontPackParams() != 0)
            {
                GFx_GenerateFontBitmaps(states->GetFontPackParams(), fonts,
                    states->GetBindStates()->pImageCreator,
                    states->GetLog(),
                    &GlyphTextureIdGen,
                    heap,
                    states->IsThreadedLoading());
            }
        }
    }

    // the frame is bound: advance
    pBindData->BytesLoaded = frame->BytesLoaded;

    AtomicOps<unsigned int>::Store_Release(&pBindData->BindingFrame, pBindData->BindingFrame + 1);

    if (pBindData->BindingFrame == 1)
    {
        SetBindState(GetBindState() | MovieDefImpl::BSF_Frame1Loaded);
    }

    if (pBindData->BindingFrame == pDataDef->GetFrameCount())
    {
        // the last frame counts the whole file
        pBindData->BytesLoaded = pDataDef->GetFileBytes();

        FinishBinding();
        SetBindState(MovieDefImpl::BS_Finished |
                     GetBindStateFlags() | MovieDefImpl::BSF_LastFrameLoaded);
    }

    ProgressHandler* progress = states->GetProgressHandler();
    if (progress)
    {
        progress->ProgressUpdate(ProgressHandler::Info(pBindData->GetDataDef()->pData->FileURL,
            pBindData->BytesLoaded, pBindData->GetDataDef()->GetFileBytes(),
            pBindData->BindingFrame, pBindData->GetDataDef()->GetFrameCount()));
    }

    return GetBindStateType();
}

// @f4-second-body 0x1421fddf0
// src: PC_PDB_2019 0x1421fddf0
void MovieDefImpl::BindTaskData::SetBindState(unsigned int state)
{
    if (pBindUpdate)
    {
        Mutex::Locker guard(&pBindUpdate->GetMutex());
        BindState = state;
        pBindUpdate->UpdateNotify();
    }
    else
        BindState = state;
}
}
}
}   // namespace f4m_1421f6b40
