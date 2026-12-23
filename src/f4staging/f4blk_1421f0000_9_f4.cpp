// src/f4staging/f4blk_1421f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1421f9400
namespace f4m_1421f9400 {
namespace Scaleform {

class MemoryHeap;

// src: PC_PDB_2019 0x14210ebf0
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release(); // src: PC_PDB_2019 0x14210ec90

private:
    int RefCount; // src: reasoned name for the intrusive reference count
};

// src: PC_PDB_2019 0x1421f9400
template <class T>
class Ptr {
public:
    Ptr(T* object)
    {
        if (object) {
            object->AddRef();
            pObject = object;
        } else {
            pObject = nullptr;
        }
    }

    Ptr(const Ptr& other) : Ptr(other.pObject) {}

    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

namespace GFx {

class ResourceLibBase;
class LoadUpdateSync;
class StateBagImpl;
class LoaderImpl;
class MovieDefBindStates;
class ExecuteTag;
struct FrameBindData; // src: PC_PDB_2019 0x1421f9e10

// src: PC_PDB_2019 0x1421281b0
class Resource {
public:
    virtual ~Resource();

private:
    int RefCount;           // src: reasoned name for the resource reference count
    ResourceLibBase* pLib; // src: reasoned name for the owning resource library
};

// src: PC_PDB_2019 0x1421016c0
class State : public RefCountVImpl {
public:
    enum StateType {
        State_AS2Support = 0x26,
        State_AS3Support = 0x27,
    };
};

class ASSupport : public State {}; // src: PC_PDB_2019 0x142113870

// src: PC_PDB_2019 0x1421fb8f0
class StateBag {
public:
    virtual ~StateBag();
    virtual StateBag* GetStateBagImpl() const;
    virtual void SetState(State::StateType type, State* state);
    virtual State* GetStateAddRef(State::StateType type) const;

    // src: reasoned name for selecting the ActionScript support state
    State* GetASSupportAddRef(int version) const
    {
        if (version <= 2)
            return GetStateAddRef(State::State_AS2Support);
        return GetStateAddRef(State::State_AS3Support);
    }
};

// src: PC_PDB_2019 0x142113000
class MovieDef : public Resource, public StateBag {};

// src: PC_PDB_2019 0x142137170
class CharacterDef : public Resource {
    unsigned int Id;
};

// src: PC_PDB_2019 0x14239d820
class TimelineDef : public CharacterDef {
protected:
    struct Frame {
        ExecuteTag** pTags;
        unsigned int TagCount;
    };
};

// src: PC_PDB_2019 0x1421f6b10
struct MovieHeaderData {
    float FrameRectLeft;
    float FrameRectTop;
    float FrameRectRight;
    float FrameRectBottom;
    float FrameRate;
    unsigned int FrameCount;
    unsigned int Version;
    unsigned int SWFFlags;
    unsigned int FileLength;
    unsigned int TagStart;
};

// src: PC_PDB_2019 0x1421fb6b0
class MovieDataDef : public TimelineDef {
public:
    // src: PC_PDB_2019 0x1421f3d20
    class LoadTaskDataBase : public RefCountVImpl {
    protected:
        // src: reasoned names for the frame lists and their storage
        struct FrameArray {
            Frame* Data;
            size_t Size;
            size_t Capacity;
        };

        FrameArray Playlist;
        FrameArray InitActions;
    };

    // src: PC_PDB_2019 0x142135fe0
    struct SceneInfo; // src: PC_PDB_2019 0x1421f65b0

    class LoadTaskData : public LoadTaskDataBase {
    public:
        unsigned int GetFileAttributesA() const { return FileAttributes; }

    private:
        // src: reasoned names for the loading resources and frame data
        MovieDataDef* pMovieDataDef;
        MemoryHeap* pHeap;
        Ptr<LoadUpdateSync> pFrameUpdateSync;
        const char* pFileURL;
        void* pResources;
        void* pExportedResources;
        void* pFrameLabels;
        SceneInfo* pSceneInfo;
        FrameBindData* pFirstFrameBindData;
        FrameBindData* pLastFrameBindData;
        char* pMetadata;
        unsigned int MetadataSize;
        unsigned int LoadingFrame;
        unsigned int LoadState;
        unsigned int ResourceCount;
        MovieHeaderData Header;
        unsigned int FileAttributes;
    };

    const LoadTaskData* GetLoadTaskData() const { return pData.GetPtr(); }

private:
    // src: reasoned names for the resource key and load task
    struct ResourceKey {
        const void* pInterface;
        void* pHandle;
    };
    ResourceKey Key;
    MemoryHeap* pHeap;
    Ptr<LoadUpdateSync> pFrameUpdateSync;
    Ptr<LoadTaskData> pData;
};

// src: PC_PDB_2019 0x1421f9400
class MovieDefImpl : public MovieDef {
public:
    Ptr<ASSupport> GetASSupport() const;

private:
    // src: PC_PDB_2019 0x1421fafe0
    class BindTaskData : public RefCountVImpl {
    public:
        MovieDefImpl* pMovieDef;
        Ptr<MovieDataDef> pDataDef;
    };

    Ptr<StateBagImpl> pStateBag;
    Ptr<LoaderImpl> pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<BindTaskData> pBindData;
};

// src: PC_PDB_2019 0x1421f9400
Ptr<ASSupport> MovieDefImpl::GetASSupport() const
{
    const unsigned int attributes =
        pBindData->pDataDef->GetLoadTaskData()->GetFileAttributesA();
    const int version = ((attributes & 8) | 0x10) >> 3;
    State* support = GetASSupportAddRef(version);
    if (support) {
        support->Release();
        return static_cast<ASSupport*>(support);
    }
    return nullptr;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421f9400

// @f4 0x1421f9770
namespace f4m_1421f9770 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ResourceCount (GFx/GFx_ResourceHandle.h:222), pResources (GFx/GFx_ResourceHandle.h:223), Frozen (GFx/GFx_ResourceHandle.h:232).
// src: PC_PDB_2019 0x1421f9770
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
{
};
template<class T>
class AtomicValueBase
{
public:
    T  Value;
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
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
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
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
namespace Scaleform { namespace Render {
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
}}
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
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
    struct ConstIterator
    {
        const C*    operator -> () const;
        bool    operator != (const ConstIterator& it) const;
    };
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
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    U   Second;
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
    typedef typename Container::ConstIterator   ConstIterator;
    inline ConstIterator   End() const          ;
    ConstIterator   Find(const C& key) const    ;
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
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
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
class ResourceId
{
    UInt32    Id;
public:
    inline ResourceId(const ResourceId &src)               { Id = src.Id; }
    class HashOp
    {
    };
};
class FileTypeConstants
{
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    void        AddRef();
    void        Release();
    virtual ~Resource();
    enum ResourceType
    {
        RT_CharacterDef_Bit = 0x0080,
        RT_None             = 0,
        RT_Image,
        RT_Font,
        RT_MovieDef,
        RT_SoundSample,
        RT_MovieDataDef     = RT_CharacterDef_Bit | 0,
        RT_ButtonDef,
        RT_TextDef,
        RT_EditTextDef,
        RT_SpriteDef,
        RT_ShapeDef,
        RT_VideoDef,
        RT_TypeCode_Mask    = 0xFF00,
        RT_TypeCode_Shift   = 8
    };
    virtual ResourceKey  GetKey()                        ;
    virtual unsigned        GetResourceTypeCode() const  ;
    inline ResourceType    GetResourceType() const
    {
        return (ResourceType)
            ((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
    }
};
class ResourceReport
{
public:
    virtual ~ResourceReport() ;
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceBinding;
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };
protected:
    HandleType  HType;
    union
    {
        unsigned    BindIndex;
        Resource*   pResource;
    };
public:
    ResourceHandle()
    {
        HType       = RH_Pointer;
        pResource   = 0;
    }
    ~ResourceHandle()
    {
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
    }
    ResourceHandle& operator = (const ResourceHandle& src)
    {
        if ((src.HType == RH_Pointer) && src.pResource)
            src.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType       = src.HType;
        pResource   = src.pResource;
        return *this;
    }
    inline Resource*    GetResourceAndBinding(ResourceBinding* pbindings, ResourceBinding** presBinding) const;
};
struct ResourceBindData
{
    Ptr<Resource>       pResource;
    ResourceBinding*    pBinding;
    ResourceBindData()
    {
        pBinding = 0;
    }
};
class ResourceBinding
{
    friend class MovieDefImpl;
private:
    MemoryHeap*                     pHeap;
    volatile unsigned               ResourceCount;
    ResourceBindData* volatile      pResources;
    mutable Lock                    ResourceLock;
    volatile bool                   Frozen;
    union {
        Resource*                   pOwnerDefRes;
        MovieDefImpl*               pOwnerDefImpl;
    };
public:
    class MovieDefImpl* GetOwnerDefImpl() const { return pOwnerDefImpl; }
    void            GetResourceData_Locked(ResourceBindData *pdata, unsigned index) const;
    inline void     GetResourceData(ResourceBindData *pdata, unsigned index) const
    {
        if (Frozen && (index < ResourceCount))
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }
};
inline Resource* ResourceHandle::GetResourceAndBinding(ResourceBinding* pbinding,
                                                       ResourceBinding** presBinding) const
{
    if (HType == RH_Pointer)
    {
        *presBinding = pbinding;
        return pResource;
    }
    ResourceBindData rbd;
    pbinding->GetResourceData(&rbd, BindIndex);
    *presBinding = rbd.pBinding;
    return  rbd.pResource;
}
}}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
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
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
};
class DataAllocator
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    };
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        ResourceHash        Resources;
    public:
        bool                GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
        struct ResourceLocker
        {
            ResourceLocker(const LoadTaskData* ploadData);
        };
    };
    Ptr<LoadTaskData>  pData;
    bool                GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
    {
        return pData->GetResourceHandle(phandle, rid);
    }
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
struct CharacterCreateInfo
{
    CharacterDef* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource*     pResource;
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        friend class MovieDefImpl;
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
	    GFx::ResourceBinding        ResourceBinding;
    public:
        MovieDataDef*       GetDataDef() const { return pDataDef; }
    };
    Ptr<BindTaskData>  pBindData;
    MovieDataDef*       GetDataDef() const          { return pBindData->GetDataDef(); }
    CharacterCreateInfo GetCharacterCreateInfo(ResourceId rid);
};
}}
namespace Scaleform { namespace GFx {
// @f4-second-body 0x1421fb4e0
bool    MovieDataDef::LoadTaskData::GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
{
    ResourceLocker lock(this);
    ResourceHash::ConstIterator ir = Resources.Find(rid);
    if (ir != Resources.End())
    {
        *phandle = ir->Second;
        return 1;
    }
    return 0;
}
CharacterCreateInfo     MovieDefImpl::GetCharacterCreateInfo(ResourceId rid)
{
    ResourceHandle      rh;
    CharacterCreateInfo ccinfo;
    ccinfo.pCharDef     = 0;
    ccinfo.pBindDefImpl = 0;
    ccinfo.pResource    = 0;
    if (GetDataDef()->GetResourceHandle(&rh, rid))
    {
        ResourceBinding* pbinding;
        Resource*        pres =
            rh.GetResourceAndBinding(&pBindData->ResourceBinding, &pbinding);
        if (pres)
        {
            ccinfo.pResource = pres;
            if (pres->GetResourceType() & Resource::RT_CharacterDef_Bit)
            {
                ccinfo.pBindDefImpl = pbinding->GetOwnerDefImpl();
                ccinfo.pCharDef     = (CharacterDef*) pres;
            }
        }
    }
    return ccinfo;
}
}}
}   // namespace f4m_1421f9770

// @f4 0x1421f9eb0
namespace f4m_1421f9eb0 {
// src: PC_PDB_2019 0x1421f9eb0 (function name, parameter names, the locals rbd and rh, the static fontlibKey)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; gaps and unnamed virtual slots are named by offset)
struct _RTL_CRITICAL_SECTION
{
    uint8_t unknown000[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;

    // src: PDB 1.10.155 (class Lock and its scoped Locker)
    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        _RTL_CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (class template AtomicValueBase and AtomicPtr: the volatile word behind a chained pointer)
    template <class ValueT>
    class AtomicValueBase
    {
    public:
        operator ValueT() const { return Value; }

        ValueT volatile Value;
    };

    template <class Obj>
    class AtomicPtr : public AtomicValueBase<Obj*>
    {
    public:
        Obj* operator->() const { return this->Value; }
    };

    // src: PDB 1.10.155 (class template Ptr: the reference counted pointer)
    template <class Obj>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Obj* operator->() const { return pObject; }
        operator Obj*() const { return pObject; }
        Obj* GetPtr() const { return pObject; }

        Ptr<Obj>& operator=(Obj* obj)
        {
            if (obj)
                obj->AddRef();
            if (pObject)
                pObject->Release();
            pObject = obj;
            return *this;
        }
        Ptr<Obj>& operator=(const Ptr<Obj>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }

        Obj* pObject;
    };

    // src: PDB 1.10.155 (class String: the shared data block behind a tagged pointer; the out-of-line members are declared only)
    class String
    {
    public:
        struct NoCaseHashFunctor
        {
        };

        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;
            char Data[1];

            static UPInt GetLengthFlagBit() { return UPInt(1) << 63; }
            UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        };

        // the data pointer's low bits hold the heap type
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        typedef union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
            return u.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        void operator=(const String& src);
        int CompareNoCase(const char* str) const { return CompareNoCase(GetData()->Data, str); }
        static int CompareNoCase(const char* a, const char* b);

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    // src: PDB 1.10.155 (class templates of the case-insensitive string set: Set is an out-of-line member template)
    template <class Elem, int Tag>
    struct AllocatorGH
    {
    };

    template <class Elem, int Tag>
    struct AllocatorLH
    {
    };

    template <class Elem, class HashFn>
    class HashsetCachedEntry
    {
    public:
        __int64 NextInChain;
        UPInt HashValue;
        Elem Value;
    };

    template <class Elem, class HashFn, class AltHashFn, class Alloc, class Entry>
    class HashSetBase
    {
    public:
        typedef HashSetBase<Elem, HashFn, AltHashFn, Alloc, Entry> SelfType;

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        class ConstIterator
        {
        public:
            ConstIterator() : pHash(0), Index(0) {}
            ConstIterator(const SelfType* phash, __int64 index) : pHash(phash), Index(index) {}

            bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (__int64)pHash->pTable->SizeMask); }

            bool operator==(const ConstIterator& it) const
            {
                if (IsEnd() && it.IsEnd())
                    return true;
                return (pHash == it.pHash) && (Index == it.Index);
            }
            bool operator!=(const ConstIterator& it) const { return !(*this == it); }

            const Elem* operator->() const { return &pHash->E(Index).Value; }

            const SelfType* pHash;
            __int64 Index;
        };

        template <class QueryT>
        void Set(void* pmemAddr, const QueryT& key);


        struct Iterator : public ConstIterator
        {
            Iterator() : ConstIterator(0, 0) {}
            Iterator(const SelfType* phash, __int64 index) : ConstIterator(phash, index) {}
        };

        Iterator End() { return Iterator(0, 0); }
        ConstIterator End() const { return const_cast<SelfType*>(this)->End(); }

        template <class QueryT>
        Iterator FindAlt(const QueryT& key)
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
                return Iterator(this, index);
            return Iterator(0, 0);
        }

        template <class QueryT>
        ConstIterator FindAlt(const QueryT& key) const
        {
            return const_cast<SelfType*>(this)->FindAlt(key);
        }

        const Entry& E(UPInt index) const { return *(((const Entry*)(pTable + 1)) + index); }

        TableType* pTable;

    private:
        template <class QueryT>
        __int64 findIndexAlt(const QueryT& key) const
        {
            if (pTable == 0)
                return -1;

            UPInt hashValue = AltHashFn()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class QueryT>
        __int64 findIndexCore(const QueryT& key, UPInt hashValue) const;
    };

    template <class Elem, class HashFn, class AltHashFn, class Alloc, class Entry>
    class HashSet : public HashSetBase<Elem, HashFn, AltHashFn, Alloc, Entry>
    {
    public:
        typedef HashSetBase<Elem, HashFn, AltHashFn, Alloc, Entry> BaseType;

        template <class QueryT>
        void Set(const QueryT& key)
        {
            BaseType::Set(this, key);
        }
    };

    // src: PDB 1.10.155 (class templates of the resource table: a hash of nodes that hold the key and the value)
    template <class KeyT, class ValT, class HashFn>
    struct HashNode
    {
        struct NodeHashF
        {
            UPInt operator()(const HashNode& node) const { return HashFn()(node.First); }
        };

        struct NodeAltHashF
        {
            UPInt operator()(const KeyT& data) const { return HashFn()(data); }
        };

        KeyT First;
        ValT Second;
    };

    template <class Elem, class HashFn>
    class HashsetNodeEntry
    {
    public:
        __int64 NextInChain;
        Elem Value;
    };

    template <class KeyT, class ValT, class HashFn, class Alloc, class NodeT, class Entry, class SetType>
    class Hash
    {
    public:
        typedef typename SetType::ConstIterator ConstIterator;

        ConstIterator End() const { return mHash.End(); }
        ConstIterator Find(const KeyT& key) const { return mHash.FindAlt(key); }

        SetType mHash;
    };

    template <class KeyT, class ValT, class HashFn, int Tag, class NodeT, class Entry>
    class HashLH : public Hash<KeyT, ValT, HashFn, AllocatorLH<KeyT, Tag>, NodeT, Entry,
        HashSet<NodeT, typename NodeT::NodeHashF, typename NodeT::NodeAltHashF, AllocatorLH<KeyT, Tag>, Entry> >
    {
    };

    template <class KeyT, class ValT, class HashFn, int Tag>
    class HashUncachedLH : public HashLH<KeyT, ValT, HashFn, Tag, HashNode<KeyT, ValT, HashFn>,
        HashsetNodeEntry<HashNode<KeyT, ValT, HashFn>, typename HashNode<KeyT, ValT, HashFn>::NodeHashF> >
    {
    };

    // src: PDB 1.10.155 (class template ArrayLH over the array base: data pointer, size and policy)
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class Elem, class Alloc, class Policy>
    struct ArrayDataBase
    {
        typedef Elem ValueType;

        Elem* Data;
        UPInt Size;
        Policy SizePolicy;
    };

    template <class Elem, class Alloc, class Policy>
    struct ArrayData : public ArrayDataBase<Elem, Alloc, Policy>
    {
    };

    template <class Store>
    class ArrayBase
    {
    public:
        typedef typename Store::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }

        Store Data;
    };

    template <class Elem, int Tag, class Policy>
    class ArrayLH : public ArrayBase<ArrayData<Elem, AllocatorLH<Elem, Tag>, Policy> >
    {
    };

    namespace Render
    {
        template <class Num>
        struct Rect;
        class TextureGlyph;
        class ShapeDataInterface;
        class GlyphShape;
        class GlyphRaster;

        // src: PDB 1.10.155 (class RefCountBase of the font: the virtual destructor, then the count)
        class Font
        {
        public:
            enum FontFlags
            {
                FF_Italic = 1,
                FF_Bold = 2,
                FF_BoldItalic = 3,
                FF_Style_Mask = 3,
                FF_DeviceFont = 0x10,
                FF_NotResolved = 0x40,
                FF_CodePage_Mask = 0x300
            };

            virtual ~Font();
            virtual const char* GetName() const = 0;
            virtual int GetGlyphIndex(unsigned short code) = 0;
            virtual float GetAdvance(unsigned int glyphIndex) const = 0;
            virtual float GetKerningAdjustment(unsigned int lastCode, unsigned int thisCode) const = 0;
            virtual float GetGlyphWidth(unsigned int glyphIndex) const = 0;
            virtual float GetGlyphHeight(unsigned int glyphIndex) const = 0;
            virtual Rect<float>& GetGlyphBounds(unsigned int glyphIndex, Rect<float>* prect) const = 0;
            virtual bool IsHintedVectorGlyph(unsigned int glyphIndex, unsigned int hintedSize) const;
            virtual bool IsHintedRasterGlyph(unsigned int glyphIndex, unsigned int hintedSize) const;
            virtual const TextureGlyph* GetTextureGlyph(unsigned int glyphIndex) const;
            virtual void* GetTextureGlyphData() const;
            virtual void SetTextureGlyphData(void* data);
            virtual float GetTextureGlyphHeight() const;
            virtual const ShapeDataInterface* GetPermanentGlyphShape(unsigned int glyphIndex) const = 0;
            virtual bool GetTemporaryGlyphShape(unsigned int glyphIndex, unsigned int hintedSize, GlyphShape* shape);
            virtual bool GetGlyphRaster(unsigned int glyphIndex, unsigned int hintedSize, GlyphRaster* raster);
            virtual int GetCharValue(unsigned int glyphIndex) const;
            virtual unsigned int GetGlyphShapeCount() const;
            virtual bool HasVectorOrRasterGlyphs() const;
            virtual String GetCharRanges() const;
            virtual float GetNominalGlyphWidth() const;
            virtual float GetNominalGlyphHeight() const;

            unsigned int GetFontFlags() const { return Flags; }
            bool IsResolved() const { return (Flags & FF_NotResolved) == 0; }

            // The game's flag rule: the device flag and the code page are compared only when the query asks for them.
            static bool MatchFontFlags_Static(unsigned int fontFlags, unsigned int matchFlags)
            {
                unsigned int matchMask = (matchFlags & FF_DeviceFont) | ((matchFlags & FF_CodePage_Mask) ? FF_CodePage_Mask : 0);
                unsigned int ourFlags = fontFlags & (FF_Style_Mask | matchMask);
                unsigned int flags = matchFlags & (FF_Style_Mask | FF_DeviceFont | FF_CodePage_Mask);
                return ourFlags == flags;
            }

            bool MatchFontFlags(unsigned int matchFlags) const { return MatchFontFlags_Static(GetFontFlags(), matchFlags); }

            bool MatchFont(const char* name, unsigned int matchFlags) const
            {
                return MatchFontFlags(matchFlags) && !String::CompareNoCase(GetName(), name);
            }

            volatile int RefCount;
            unsigned char unknown00c[0x4];
            float Ascent;
            float Descent;
            float Leading;
            unsigned int Flags;
            unsigned char unknown020[0x18];
        };
    }

    namespace GFx
    {
        class ResourceBinding;
        class ResourceId;
        class MovieDefImpl;
        class LoadStates;
        class MemoryContext;
        class MemoryParams;
        class ActionControl;
        class ExporterInfo;
        class ResourceReport;
        class Movie;
        class StateBagImpl;
        class LoaderImpl;
        class MovieDefBindStates;
        class FontResource;
        class FrameBindData;
        class ResourceDataNode;

        // src: PDB 1.10.155 (struct ResourceKey)
        struct ResourceKey
        {
            struct KeyInterface;

            KeyInterface* pKeyInterface;
            void* hKeyData;
        };

        // src: PDB 1.10.155 (class Resource: AddRef and Release are out of line in the game)
        class Resource
        {
        public:
            enum ResourceType
            {
                RT_Font = 2
            };

            virtual ~Resource();
            virtual ResourceKey GetKey();
            virtual unsigned int GetResourceTypeCode() const;
            virtual ResourceReport* GetResourceReport();

            void AddRef();
            void Release();

            ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xff00) >> 8); }

            volatile long RefCount;
            unsigned char unknown00c[0x4];
            void* pLib;
        };

        // src: PDB 1.10.155 (class FontResource: the font behind the resource)
        class FontResource : public Resource
        {
        public:
            Render::Font* GetFont() const { return pFont; }
            const char* GetName() const { return pFont->GetName(); }

            Ptr<Render::Font> pFont;
            ResourceBinding* pBinding;
            ResourceKey FontKey;
            short LowerCaseTop;
            short UpperCaseTop;
        };

        // src: PDB 1.10.155 (class ResourceId: the copy constructor makes it travel by reference)
        class ResourceId
        {
        public:
            ResourceId() : Id(0) {}
            ResourceId(unsigned long id) : Id(id) {}
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            ResourceId operator=(const ResourceId& src)
            {
                Id = src.Id;
                return *this;
            }

            class HashOp
            {
            public:
                UPInt operator()(const ResourceId& rid)
                {
                    UPInt id = rid.Id;
                    return id ^ (id >> 8);
                }
            };

            unsigned long Id;
        };

        // src: PDB 1.10.155 (class ResourceHandle: either a pointer or a binding index)
        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer = 0,
                RH_Index = 1
            };

            ResourceHandle() : HType(RH_Pointer), pResource(0) {}
            ~ResourceHandle()
            {
                if ((HType == RH_Pointer) && pResource)
                    pResource->Release();
            }

            ResourceHandle& operator=(const ResourceHandle& src)
            {
                if ((src.HType == RH_Pointer) && src.pResource)
                    src.pResource->AddRef();
                if ((HType == RH_Pointer) && pResource)
                    pResource->Release();
                HType = src.HType;
                pResource = src.pResource;
                return *this;
            }

            Resource* GetResource(const ResourceBinding* pbinding) const;

            HandleType HType;
            union
            {
                unsigned int BindIndex;
                Resource* pResource;
            };
        };

        // src: PDB 1.10.155 (struct ResourceBindData)
        struct ResourceBindData
        {
            ResourceBindData() : pBinding(0) {}
            ResourceBindData(const ResourceBindData& src)
            {
                pResource = src.pResource;
                pBinding = src.pBinding;
            }

            ResourceBindData& operator=(const ResourceBindData& src)
            {
                pResource = src.pResource;
                pBinding = src.pBinding;
                return *this;
            }

            Ptr<Resource> pResource;
            ResourceBinding* pBinding;
        };

        // src: PDB 1.10.155 (class ResourceBinding: the locked slow path is out of line; frozen tables are read in line)
        class ResourceBinding
        {
        public:
            void GetResourceData_Locked(ResourceBindData* pdata, unsigned int index) const;

            inline void GetResourceData(ResourceBindData* pdata, unsigned int index) const
            {
                if (Frozen && (index < ResourceCount))
                    *pdata = pResources[index];
                else
                    GetResourceData_Locked(pdata, index);
            }

            MemoryHeap* pHeap;
            volatile unsigned int ResourceCount;
            ResourceBindData* volatile pResources;
            Lock ResourceLock;
            volatile bool Frozen;
            Resource* pOwnerDefRes;
        };

        inline Resource* ResourceHandle::GetResource(const ResourceBinding* pbinding) const
        {
            if (HType == RH_Pointer)
                return pResource;

            ResourceBindData rbd;
            pbinding->GetResourceData(&rbd, BindIndex);
            return rbd.pResource;
        }

        // src: PDB 1.10.155 (struct FontDataUseNode)
        struct FontDataUseNode
        {
            ResourceId Id;
            Ptr<Render::Font> pFontData;
            unsigned int BindIndex;
            AtomicPtr<FontDataUseNode> pNext;
        };

        // src: PDB 1.10.155 (class ImportData and its Symbol)
        class ImportData
        {
        public:
            struct Symbol
            {
                String SymbolName;
                int CharacterId;
                unsigned int BindIndex;
            };

            ArrayLH<Symbol, 2, ArrayDefaultPolicy> Imports;
            StringLH SourceUrl;
            unsigned int Frame;
            unsigned int ImportIndex;
            AtomicPtr<ImportData> pNext;
        };

        // src: PDB 1.10.155 (struct DefBindingData of the loaded movie data)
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

        // src: PDB 1.10.155 (class MovieDataDef: the timeline and report bases, the resource key, then the loaded data;
        // its nested LoadTaskData holds the header, the playlists and the tables, shown here as gaps)
        class MovieDataDef
        {
        public:
            class LoadTaskData
            {
            public:
                enum FileAttrType
                {
                    FileAttr_UseActionScript3 = 8
                };

                enum MovieLoadState
                {
                    LS_Uninitialized = 0,
                    LS_LoadingFrames = 1,
                    LS_LoadFinished = 2,
                    LS_LoadCanceled = 3,
                    LS_LoadError = 4
                };

                typedef HashUncachedLH<ResourceId, ResourceHandle, ResourceId::HashOp, 2> ResourceHash;

                struct ResourceLocker
                {
                    const LoadTaskData* pLoadData;

                    ResourceLocker(const LoadTaskData* ploadData)
                    {
                        pLoadData = 0;
                        if (ploadData->LoadState < LS_LoadFinished)
                        {
                            pLoadData = ploadData;
                            pLoadData->ResourceLock.DoLock();
                        }
                    }
                    ~ResourceLocker()
                    {
                        if (pLoadData)
                            pLoadData->ResourceLock.Unlock();
                    }
                };

                bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;

                FontDataUseNode* GetFirstFont() const { return BindData.pFonts; }
                ImportData* GetFirstImport() const { return BindData.pImports; }

                unsigned char unknown000[0xd0];
                unsigned int FileAttributes;
                unsigned char unknown0d4[0x10];
                MovieLoadState LoadState;
                unsigned char unknown0e8[0x18];
                DefBindingData BindData;
                unsigned char unknown140[0x8];
                mutable Lock ResourceLock;
                unsigned char unknown170[0x8];
                ResourceHash Resources;
                unsigned char unknown180[0x90];
            };

            FontDataUseNode* GetFirstFont() const { return pData->GetFirstFont(); }
            ImportData* GetFirstImport() const { return pData->GetFirstImport(); }
            int GetASVersion() const { return (pData->FileAttributes & LoadTaskData::FileAttr_UseActionScript3) ? 3 : 2; }
            bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const { return pData->GetResourceHandle(phandle, rid); }

            unsigned char unknown000[0x38];
            int MovieType;
            unsigned char unknown03c[0x4];
            Ptr<LoadTaskData> pData;
        };

        // src: PDB 1.10.155 (class StateBag: the second base of the movie definition)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
        };

        // src: PDB 1.10.155 (class MovieDef: the pure virtual slots 4 to 27, declared where the PDB declares them)
        class MovieDef : public Resource, public StateBag
        {
        public:
            class ImportVisitor;
            class ResourceVisitor;

            virtual unsigned int GetVersion() const = 0;
            virtual unsigned int GetLoadingFrame() const = 0;
            virtual float GetWidth() const = 0;
            virtual float GetHeight() const = 0;
            virtual unsigned int GetFrameCount() const = 0;
            virtual float GetFrameRate() const = 0;
            virtual Render::Rect<float> GetFrameRect() const = 0;
            virtual unsigned int GetSWFFlags() const = 0;
            virtual const char* GetFileURL() const = 0;
            virtual void WaitForLoadFinish(bool cancel) const = 0;
            virtual void WaitForFrame(unsigned int frame) const = 0;
            virtual unsigned int GetFileAttributesA() const = 0;
            virtual unsigned int GetMetadata(char* pbuff, unsigned int buffSize) const = 0;
            virtual MemoryHeap* GetLoadDataHeap() const = 0;
            virtual MemoryHeap* GetBindDataHeap() const = 0;
            virtual MemoryHeap* GetImageHeap() const = 0;
            virtual Resource* GetMovieDataResource() const = 0;
            virtual const ExporterInfo* GetExporterInfo() const = 0;
            virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams, bool debugHeap) = 0;
            virtual Movie* CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, void* queue) = 0;
            virtual Movie* CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* actionControl, void* queue) = 0;
            virtual void VisitImportedMovies(ImportVisitor* visitor) = 0;
            virtual void VisitResources(ResourceVisitor* visitor, unsigned int visitMask) = 0;
            virtual Resource* GetResource(const char* pexportName) const = 0;
        };

        // src: PDB 1.10.155 (class MovieDefImpl: the bind data holds the resource binding, the data definition and the import movies)
        class MovieDefImpl : public MovieDef
        {
        public:
            struct SearchInfo
            {
                enum SearchStatus
                {
                    NotFound = 0,
                    FoundInResources = 1,
                    FoundInResourcesNoGlyphs = 2,
                    FoundInResourcesNeedFaux = 3,
                    FoundInImports = 4,
                    FoundInImportsFontLib = 5,
                    FoundInExports = 6
                };

                SearchStatus Status;
                HashSet<String, String::NoCaseHashFunctor, String::NoCaseHashFunctor, AllocatorGH<String, 2>,
                    HashsetCachedEntry<String, String::NoCaseHashFunctor> > ImportSearchUrls;
                String ImportFoundUrl;
            };

            class BindTaskData
            {
            public:
                MovieDataDef* GetDataDef() const { return pDataDef; }

                unsigned char unknown000[0x10];
                unsigned char unknown010[0x8];
                Ptr<MovieDataDef> pDataDef;
                unsigned char unknown020[0x10];
                ResourceBinding ResourceBinding;
                ArrayLH<Ptr<MovieDefImpl>, 264, ArrayDefaultPolicy> ImportSourceMovies;
                Lock ImportSourceLock;
                unsigned char unknown0c0[0x40];
            };

            virtual FontResource* GetFontResource(const char* pfontName, unsigned int styleFlags, SearchInfo* psearchInfo);

            MovieDataDef* GetDataDef() const { return pBindData->GetDataDef(); }

            Ptr<StateBagImpl> pStateBag;
            Ptr<LoaderImpl> pLoaderImpl;
            Ptr<MovieDefBindStates> pBindStates;
            Ptr<BindTaskData> pBindData;
        };

        // @f4-second-body 0x1421fb4e0
        // src: PC_PDB_2019 0x1421fb4e0
        bool MovieDataDef::LoadTaskData::GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
        {
            ResourceLocker lock(this);

            ResourceHash::ConstIterator ir = Resources.Find(rid);
            if (ir != Resources.End())
            {
                *phandle = ir->Second;
                return 1;
            }
            return 0;
        }

        FontResource* MovieDefImpl::GetFontResource(const char* pfontName, unsigned int styleFlags, SearchInfo* psearchInfo)
        {
            MovieDataDef* pdataDef = GetDataDef();

            for (FontDataUseNode* pfont = pdataDef->GetFirstFont(); pfont != 0; pfont = pfont->pNext)
            {
                if (pfont->pFontData->MatchFont(pfontName, styleFlags))
                {
                    ResourceBindData rbd;
                    pBindData->ResourceBinding.GetResourceData(&rbd, pfont->BindIndex);
                    if (rbd.pResource)
                    {
                        FontResource* pfontRes = (FontResource*)rbd.pResource.GetPtr();
                        if (psearchInfo)
                        {
                            if (!pfontRes->GetFont()->IsResolved())
                                psearchInfo->Status = SearchInfo::FoundInResourcesNoGlyphs;
                            else if ((styleFlags & Render::Font::FF_BoldItalic) && !pfontRes->GetFont()->HasVectorOrRasterGlyphs())
                                psearchInfo->Status = SearchInfo::FoundInResourcesNeedFaux;
                            else
                                psearchInfo->Status = SearchInfo::FoundInResources;
                        }
                        return pfontRes;
                    }
                }
            }

            // Imported names also count as font names, so an imported shared font is found by its import name or its real name.
            ImportData* pimport = pdataDef->GetFirstImport();

            for (; pimport != 0; pimport = pimport->pNext)
            {
                for (unsigned int j = 0; j < pimport->Imports.GetSize(); j++)
                {
                    if (psearchInfo)
                        psearchInfo->ImportSearchUrls.Set(pimport->SourceUrl);

                    ResourceHandle rh;
                    if (pdataDef->GetResourceHandle(&rh, ResourceId(pimport->Imports[j].CharacterId)))
                    {
                        Resource* pres = rh.GetResource(&pBindData->ResourceBinding);
                        if (pres && (pres->GetResourceType() == Resource::RT_Font))
                        {
                            FontResource* pfontRes = (FontResource*)pres;
                            if (pfontRes->GetFont()->MatchFontFlags(styleFlags))
                            {
                                if (!pimport->Imports[j].SymbolName.CompareNoCase(pfontName) ||
                                    !String::CompareNoCase(pfontRes->GetName(), pfontName))
                                {
                                    if (psearchInfo)
                                    {
                                        const UPInt fontlibKeySize = sizeof("gfxfontlib.swf") - 1;

                                        if ((pimport->SourceUrl.GetSize() >= fontlibKeySize) &&
                                            (String::CompareNoCase(pimport->SourceUrl.ToCStr() + (pimport->SourceUrl.GetSize() - fontlibKeySize), "gfxfontlib.swf") == 0))
                                            psearchInfo->Status = SearchInfo::FoundInImportsFontLib;
                                        else
                                            psearchInfo->Status = SearchInfo::FoundInImports;
                                        psearchInfo->ImportFoundUrl = pimport->SourceUrl;
                                    }
                                    return pfontRes;
                                }
                            }
                        }
                    }
                }
            }

            // Exported fonts are looked up by name as well.
            Resource* pres = GetResource(pfontName);
            if (pres && (pres->GetResourceType() == Resource::RT_Font))
            {
                FontResource* pfontRes = (FontResource*)pres;
                if (pfontRes->GetFont()->MatchFontFlags(styleFlags))
                {
                    if (psearchInfo)
                        psearchInfo->Status = SearchInfo::FoundInExports;
                    return pfontRes;
                }
            }

            if (!pres && pdataDef->GetASVersion() >= 3 && pdataDef->GetFirstImport())
            {
                // An AS3 movie also searches every imported source movie for the font by its name.
                Lock::Locker loc(&pBindData->ImportSourceLock);
                for (UPInt i = 0; i < pBindData->ImportSourceMovies.GetSize(); i++)
                {
                    MovieDefImpl* pdef = pBindData->ImportSourceMovies[i];
                    if (pdef)
                    {
                        FontResource* rv = pdef->GetFontResource(pfontName, styleFlags, psearchInfo);
                        if (rv)
                            return rv;
                    }
                }
            }

            if (psearchInfo)
                psearchInfo->Status = SearchInfo::NotFound;
            return 0;
        }
    }
}
}   // namespace f4m_1421f9eb0
