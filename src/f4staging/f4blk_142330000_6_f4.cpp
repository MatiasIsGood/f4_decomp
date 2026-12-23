// src/f4staging/f4blk_142330000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <d3d11_1.h>

// @f4 0x1423361c0
namespace f4m_1423361c0 {
// src: PC_PDB_2019 0x1423361c0 (function name)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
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
        virtual void unknown050() = 0;
        virtual void* unknown058(void* p, size_t newSize) = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (class String: the constructor from a C string and the copy constructor stay in the library; DataDesc with RefCount, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    DAT_146577eb0->unknown060(this);
            }
        };

        String(const char* data);
        String(const String& src);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum EventType, the positions of the events)
        enum EventType
        {
            Event_InitHAL,
            Event_Frame,
            Event_Scene,
            Event_BeginScene,
            Event_Display,
            Event_Clear,
            Event_Mask,
            Event_PopMask
        };

        // src: PDB 1.10.155 (class RenderEvent, virtual End at +0x18)
        class RenderEvent
        {
        public:
            virtual ~RenderEvent();
            virtual int unknown008() const;
            virtual void Begin(String eventName);
            virtual void End();
        };

        // src: PDB 1.10.155 (class ScopedRenderEvent, the event name travels as a String: it ends its event when the scope ends)
        class ScopedRenderEvent
        {
        public:
            ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
            {
                if (trigger)
                    EventObj.Begin(eventName);
            }
            ~ScopedRenderEvent() { EventObj.End(); }

        private:
            RenderEvent& EventObj;
        };

        // src: PDB 1.10.155 (class TextureManager, EndScene at slot 12; the other slots are named by their offset)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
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
            virtual void unknown060();
        };

        // src: PDB 1.10.155 (class RefCountImplCore, vptr and RefCount)
        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        // src: PDB 1.10.155 (class HAL: HALState at +0x10; the virtual slots are named by the library's names where used here, the others by their offset)
        class HAL : public RefCountImplCore
        {
        public:
            enum HALStateFlags
            {
                HS_InFrame = 0x00002,
                HS_InScene = 0x00004,
                HS_InDisplay = 0x00008,
                HS_DrawingMask = 0x00040,
                HS_SceneInDisplay = 0x00400
            };


            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual bool EndScene();
            virtual void beginDisplay();
            virtual void endDisplay();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual RenderEvent& GetEvent(EventType type);
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void endMaskDisplay();


            unsigned HALState;
        };
    }

    void Render::HAL::endDisplay()
    {
        if (!(HALState & HS_InDisplay))
            return;

        ScopedRenderEvent GPUEvent(GetEvent(Event_Display), 0, false);
        endMaskDisplay();
        if (HALState & HS_SceneInDisplay)
        {
            EndScene();
            HALState &= ~HS_SceneInDisplay;
        }
        HALState &= ~HS_InDisplay;
    }
}
}   // namespace f4m_1423361c0

// @f4 0x142336d10
namespace f4m_142336d10 {
// src: Scaleform GFx 4.3.28, Src/Render/D3D1x/D3D1x_MeshCache.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142336d10

namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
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
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
private:
    ListNode<B> Root;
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
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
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
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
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
template<class T, class Accessor> class RadixTree
{
public:
    T*  Root;
};
template<class T, class Accessor> class RadixTreeMulti
{
};
}
namespace Scaleform {
struct AllocAddrNode : ListNode<AllocAddrNode>
{
};
class AllocAddr
{
    typedef AllocAddrNode FreeNode;
public:
    struct SizeAccessor
    {
    };
    struct AddrAccessor
    {
    };
public:
    AllocAddr(MemoryHeap* nodeHeap);
private:
    typedef RadixTreeMulti<FreeNode, SizeAccessor>   SizeTreeType;
    typedef RadixTree     <FreeNode, AddrAccessor>   AddrTreeType;
    MemoryHeap*     pNodeHeap;
    SizeTreeType    SizeTree;
    AddrTreeType    AddrTree;
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
}}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class Mesh : public MeshBase
{
};
class CacheBase
{
public:
    virtual ~CacheBase() ;
};
class RQCacheInterface
{
};
class MeshCache;
class RenderQueueItem
{
};
}}
namespace Scaleform { namespace Render {
struct MeshCacheParams
{
    UPInt    MemReserve;
    UPInt    MemLimit;
    UPInt    MemGranularity;
    UPInt    LRUTailSize;
    UPInt    StagingBufferSize;
    UPInt    VBLockEvictSizeLimit;
    unsigned MaxBatchInstances;
    unsigned InstancingThreshold;
    unsigned NoBatchVerticesSizeThreshold;
    unsigned MaxVerticesSizeInBatch;
    unsigned MaxIndicesInBatch;
};
class MeshCacheConfig
{
public:
    virtual const MeshCacheParams& GetParams() const = 0;
};
}}
namespace Scaleform { namespace Render {
enum MeshCacheListType
{
    MCL_Uncached,
    MCL_InFlight,
    MCL_ThisFrame,
    MCL_PrevFrame,
    MCL_LRUTail,
    MCL_PendingFree,
    MCL_ItemCount
};
class MeshCacheItem : public ListNode<MeshCacheItem>
{
public:
    class HashFunctor
    {
    };
};
class  MeshCacheListSet
{
public:
    struct ListSlot : public List<MeshCacheItem>
    {
        UPInt Size;
        ListSlot() : Size(0) { }
    };
private:
    MeshCache*   pCache;
    ListSlot     Slots[MCL_ItemCount];
public:
    MeshCacheListSet(MeshCache* pcache) : pCache(pcache) { }
};
class MeshStagingBuffer
{
    UByte*  pBuffer;
    UPInt   BufferSize;
    UPInt   TotalPinnedSize;
    UPInt   PinSizeLimit;
    List<MeshStagingNode>  MeshList;
};
class MeshBuffer : public ListNode<MeshBuffer>, public NewOverrideBase<Stat_Default_Mem>
{
public:
    enum AllocType
    {
        AT_None,
        AT_Reserve,
        AT_Chunk,
        AT_Direct
    };
    virtual ~MeshBuffer() ;
};
class MeshCache : public CacheBase, public MeshCacheConfig
{
public:
    typedef HashSetLH<MeshCacheItem*,
                      MeshCacheItem::HashFunctor> CacheItemHashType;
    MemoryHeap*         pHeap;
    RQCacheInterface*   pRQCaches;
    MeshCacheParams     Params;
    MeshStagingBuffer   StagingBuffer;
    CacheItemHashType   BatchCacheItemHash;
    MeshCache(MemoryHeap* pheap,
              const MeshCacheParams& params);
};
}}
namespace Scaleform { namespace Render { namespace D3D1x {
class VertexBuffer;
class IndexBuffer;
class ShaderManager;
class MeshBuffer : public Render::MeshBuffer
{
public:
    struct LockList
    {
        MeshBuffer *pFirst;
        LockList() : pFirst(0) { }
    };
};
class MeshBufferSet
{
public:
    typedef MeshBuffer::AllocType AllocType;
    ArrayLH<MeshBuffer*>  Buffers;
    AllocAddr             Allocator;
    UPInt                 Granularity;
    UPInt                 TotalSize;
    MeshBufferSet(MemoryHeap* pheap, UPInt granularity)
        : Allocator(pheap), Granularity(granularity),  TotalSize(0)
    { }
    inline UPInt        GetGranularity() const  { return Granularity; }
    virtual MeshBuffer* CreateBuffer(UPInt size, AllocType type, unsigned arena,
                                     MemoryHeap* pheap, ID3D11Device* pdevice) = 0;
};
template<class Buffer>
class MeshBufferSetImpl : public MeshBufferSet
{
public:
    MeshBufferSetImpl(MemoryHeap* pheap, UPInt granularity)
        : MeshBufferSet(pheap, granularity)
    { }
    virtual MeshBuffer* CreateBuffer(UPInt size, AllocType type, unsigned arena,
                                     MemoryHeap* pheap, ID3D11Device* pdevice);
};
typedef MeshBufferSetImpl<VertexBuffer> VertexBufferSet;
typedef MeshBufferSetImpl<IndexBuffer>  IndexBufferSet;
class MeshCache : public Render::MeshCache
{
    Ptr<ID3D11Device>         pDevice;
    Ptr<ID3D11DeviceContext>  pDeviceContext;
    ShaderManager*              pShaderManager;
    MeshCacheListSet            CacheList;
    VertexBufferSet             VertexBuffers;
    IndexBufferSet              IndexBuffers;
    bool                        Locked;
    UPInt                       VBSizeEvictedInLock;
    MeshBuffer::LockList        LockedBuffers;
    List<Render::MeshBuffer>    ChunkBuffers;
    List<Render::MeshBuffer>    PendingDestructionBuffers;
    Ptr<ID3D11Buffer> pMaskEraseBatchVertexBuffer;
    inline MeshCache* getThis() { return this; }
public:
    MeshCache(MemoryHeap* pheap,
              const MeshCacheParams& params);
};
}}}
namespace Scaleform { namespace Render { namespace D3D1x {
inline UPInt calcVBGranularity(UPInt granularity)
{
    return (((granularity >> 4) * 5) / 9) << 4;
}
inline UPInt calcIBGranularity(UPInt granularity, UPInt vbGranularity)
{
    return (((granularity >> 4) - (vbGranularity >> 4)) << 4);
}
MeshCache::MeshCache(MemoryHeap* pheap,
                     const MeshCacheParams& params)
 : Render::MeshCache(pheap, params),
   pDevice(0), CacheList(getThis()),
   VertexBuffers(pheap, calcVBGranularity(params.MemGranularity)),
   IndexBuffers(pheap, calcIBGranularity(params.MemGranularity,
                                         VertexBuffers.GetGranularity())),
   Locked(false), VBSizeEvictedInLock(0)
{
}
}}}
}   // namespace f4m_142336d10
