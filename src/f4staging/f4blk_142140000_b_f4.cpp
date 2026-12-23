// src/f4staging/f4blk_142140000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <d3d11.h>
#include <string.h>

// @f4 0x14214b320
namespace f4m_14214b320 {
// src: PC_PDB_2019 0x14214b320 (function name, parameter names, local name fillFlags)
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

    // src: PDB 1.10.155 (class String: the constructors stay in the library; DataDesc with RefCount, destructor)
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

    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: the reference count with non-virtual AddRef and Release, both kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class, no members)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; built from a pointer it takes a reference, assigned from a pointer it takes one, assigned from a reference it keeps that one)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p) : pObject(p) { if (pObject) pObject->AddRef(); }
        ~Ptr() { if (pObject) pObject->Release(); }

        Ptr& operator=(T* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct template ListNode and class template List: the intrusive doubly linked list, the node pointers first; ListNode::RemoveNode, List::GetFirst, List::PushFront)
    template <class T>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = reinterpret_cast<T*>(~(size_t)0);
            pNext = reinterpret_cast<T*>(~(size_t)0);
        }

        T* pPrev;
        T* pNext;
    };

    template <class T>
    class List
    {
    public:
        T* GetFirst() const { return Root.pNext; }
        void PushFront(T* p)
        {
            p->pNext = Root.pNext;
            p->pPrev = (T*)&Root;
            Root.pNext->pPrev = p;
            Root.pNext = p;
        }

        ListNode<T> Root;
    };

    // src: PDB 1.10.155 (struct templates ArrayData, ArrayDataBase, ArrayDefaultPolicy and class template ArrayBase: only the element access the meshes need)
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef T ValueType;

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    template <class DataT>
    class ArrayBase
    {
    public:
        typedef typename DataT::ValueType ValueType;

        size_t GetSize() const { return Data.Size; }
        ValueType& operator[](size_t index) { return Data.Data[index]; }

        DataT Data;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum EventType, the one event used here)
        enum EventType
        {
            Event_DrawPrimitive = 9
        };

        // src: PDB 1.10.155 (class RenderEvent: Begin at slot 2, the event name travels as a String)
        class RenderEvent
        {
        public:
            virtual ~RenderEvent();
            virtual int unknown008() const;
            virtual void Begin(String eventName);
            virtual void End();
        };

        // src: PDB 1.10.155 (class ScopedRenderEvent: begins an event for the lifetime of the object, written after the Scaleform GFx 4.3 source)
        class ScopedRenderEvent
        {
        public:
            ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
            {
                if (trigger)
                    EventObj.Begin(eventName);
            }
            ~ScopedRenderEvent()
            {
                EventObj.End();
            }

        private:
            RenderEvent& EventObj;
        };

        // src: PDB 1.10.155 (class template Matrix2x4: only the type is named here)
        template <class T>
        class Matrix2x4;

        // src: PDB 1.10.155 (class Color: the raw value; the copy constructor is user-declared)
        class Color
        {
        public:
            Color() : Raw(0) {}
            Color(unsigned long c) : Raw(c) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned long Raw;
        };

        class Primitive;
        class PrimitiveBatch;
        class PrimitiveFill;
        class HAL;
        class Texture;
        struct VertexFormat;

        // src: PDB 1.10.155 (class Fence: the reference count is a 16-bit field; Release stays in the library)
        class Fence
        {
        public:
            void AddRef() { RefCount++; }
            void Release();

            void* Data;
            unsigned short RefCount;
            unsigned char HasData;
        };

        // src: PDB 1.10.155 (class RenderSync: InsertFence)
        class RenderSync
        {
        public:
            Fence* InsertFence();
        };

        // src: PDB 1.10.155 (class RenderQueueItem::Interface: the polymorphic interface a queued primitive offers; only its vptr matters here)
        class RenderQueueItem
        {
        public:
            class Interface
            {
            public:
                virtual ~Interface();
            };
        };

        // src: PDB 1.10.155 (class MatrixState: only named)
        class MatrixState : public RefCountBase<MatrixState, 65>
        {
        public:
            virtual void unknown008();
        };

        // src: PDB 1.10.155 (struct MatrixPoolImpl::DataHeader, EntryHandle and HMatrix: the format bits sit in the header's last byte)
        namespace MatrixPoolImpl
        {
            struct DataHeader
            {
                void* pHandle;
                unsigned long RefCount;
                short DataPageOffset;
                unsigned char UnitSize;
                unsigned char Format;
            };

            struct EntryHandle
            {
                DataHeader* pHeader;
            };

            class HMatrix
            {
            public:
                bool Has3D() const { return (pHandle->pHeader->Format & 0x10) != 0; }

                EntryHandle* pHandle;
            };
        }

        // src: PDB 1.10.155 (enum MeshCacheListType)
        enum MeshCacheListType
        {
            MCL_Uncached = 0,
            MCL_InFlight = 1,
            MCL_ThisFrame = 2,
            MCL_PrevFrame = 3,
            MCL_LRUTail = 4,
            MCL_PendingFree = 5,
            MCL_ItemCount = 6
        };

        class MeshCacheItem;

        // src: PDB 1.10.155 (class MeshCacheListSet: the six cache lists with the byte size each holds)
        class MeshCacheListSet
        {
        public:
            struct ListSlot : public List<MeshCacheItem>
            {
                unsigned __int64 Size;
            };

            void PushFront(MeshCacheListType type, MeshCacheItem* p);
            void RemoveNode(MeshCacheItem* p);

            void* pCache;
            ListSlot Slots[6];
        };

        // src: PDB 1.10.155 (class MeshCacheItem: the base the D3D1x item derives from)
        class MeshCacheItem : public ListNode<MeshCacheItem>
        {
        public:
            void MoveToCacheListFront(MeshCacheListType list)
            {
                pCacheList->RemoveNode(this);
                pCacheList->PushFront(list, this);
            }

            MeshCacheListSet* pCacheList;               // +0x10
            MeshCacheListType ListType;                 // +0x18
            unsigned char unknown01c[0x18];
            unsigned MeshCount;                         // +0x34
            unsigned char unknown038[8];
            unsigned __int64 AllocSize;                 // +0x40
            unsigned VertexCount;                       // +0x48
            unsigned IndexCount;                        // +0x4c
            Ptr<Fence> GPUFence;                        // +0x50
        };

        inline void MeshCacheListSet::PushFront(MeshCacheListType type, MeshCacheItem* p)
        {
            p->ListType = type;
            Slots[type].PushFront(p);
            Slots[type].Size += p->AllocSize;
        }

        inline void MeshCacheListSet::RemoveNode(MeshCacheItem* p)
        {
            p->RemoveNode();
            Slots[p->ListType].Size -= p->AllocSize;
        }

        // src: PDB 1.10.155 (struct MeshCacheItemUseNode: the batch's link to its cache item)
        struct MeshCacheItemUseNode : public ListNode<MeshCacheItemUseNode>
        {
            MeshCacheItem* pMeshItem;
        };

        // src: PDB 1.10.155 (class PrimitiveBatch: a list node with the batch type, vertex format and the mesh range)
        class PrimitiveBatch : public ListNode<PrimitiveBatch>
        {
        public:
            enum BatchType
            {
                DP_Single = 0,
                DP_Batch = 1,
                DP_Instanced = 2
            };

            unsigned GetMeshIndex() const { return MeshIndex; }
            unsigned GetMeshCount() const { return MeshCount; }
            MeshCacheItem* GetCacheItem() const { return MeshNode.pMeshItem; }
            PrimitiveBatch* GetNext() { return pNext; }

            MeshCacheItemUseNode MeshNode;              // +0x10
            BatchType Type;                             // +0x28
            const VertexFormat* pFormat;                // +0x30
            bool LargeMesh;
            Primitive* pPrimitive;                      // +0x40
            unsigned MeshCount;                         // +0x48
            unsigned MeshIndex;                         // +0x4c
        };

        // src: PDB 1.10.155 (class Primitive: the fill, the batch list and the mesh entries)
        class Primitive : public RefCountBase<Primitive, 67>, public RenderQueueItem::Interface
        {
        public:
            struct MeshEntry
            {
                MatrixPoolImpl::HMatrix M;
                void* pMesh;
            };

            unsigned GetMeshCount() const { return (unsigned)Meshes.Data.Size; }

            HAL* pHAL;                                  // +0x18
            Ptr<PrimitiveFill> pFill;                   // +0x20
            List<PrimitiveBatch> Batches;               // +0x28
            const unsigned char MatricesPerMesh;        // +0x38
            ArrayBase<ArrayDataBase<MeshEntry, AllocatorLH<MeshEntry, 2>, ArrayDefaultPolicy> > Meshes;   // +0x40
            unsigned ModifyIndex;                       // +0x58
        };

        // src: PDB 1.10.155 (class ProfileViews: the profiler; SetBatch is the slot at +0x78, the others by their offset)
        class ProfileViews
        {
        public:
            virtual ~ProfileViews();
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
            virtual void unknown068();
            virtual void unknown070();
            virtual void SetBatch(HAL* phal, Primitive* pprimitive, unsigned batchIndex);

            unsigned char unknown008x[0x28];
        };

        // src: PDB 1.10.155 (struct MatrixPoolImpl element size table is not touched here)

        namespace D3D1x
        {
            class Texture;
            struct Uniform;
            struct ShaderDesc;
            struct VertexShaderDesc;
            struct FragShaderDesc;

            // src: PDB 1.10.155 (struct VertexShader and FragShader: the description and the program)
            struct VertexShader
            {
                const VertexShaderDesc* pDesc;
                Ptr<ID3D11VertexShader> pProg;
            };

            struct FragShader
            {
                const FragShaderDesc* pDesc;
                Ptr<ID3D11PixelShader> pProg;
            };

            // src: PDB 1.10.155 (struct ShaderPair, written after the Scaleform GFx 4.3 source: the pair of current shaders, true when both programs and the vertex format are set)
            struct ShaderPair
            {
                const VertexShader* pVS;
                const VertexShaderDesc* pVDesc;
                const FragShader* pFS;
                const FragShaderDesc* pFDesc;
                const VertexFormat* pVFormat;

                operator bool() const { return pVS && pFS && pVS->pProg && pFS->pProg && pVFormat; }
            };
        }

        // src: PDB 1.10.155 (class template ShaderInterfaceBase: the uniform and texture bookkeeping)
        template <class UniformT, class ShaderPairT>
        class ShaderInterfaceBase
        {
        public:
            void BeginPrimitive()
            {
                if (PrimitiveOpen)
                    return;
                PrimitiveOpen = true;
                memset(UniformSet, 0, sizeof(UniformSet));
                memset(Textures, 0, sizeof(Textures));
            }

            float UniformData[0x440];           // +0x0
            unsigned char UniformSet[0x19];     // +0x1100
            Render::Texture* Textures[4];       // +0x1120
            bool PrimitiveOpen;                 // +0x1140
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class)
            class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
            {
            public:
                void Finish(unsigned meshCount);

                void* pHal;                     // +0x1148
                ShaderPair CurShaders;          // +0x1150
                unsigned char unknown1178[0x18];
            };
        }

        // src: PDB 1.10.155 (class template StaticShaderManager: the shader tables and the fill setup)
        template <class ShaderDescT, class VShaderDescT, class UniformT, class SInterfaceT, class TextureT>
        class StaticShaderManager
        {
        public:
            const D3D1x::ShaderPair& SetPrimitiveFill(PrimitiveFill* pfill, unsigned& fillFlags, unsigned batchType,
                const VertexFormat* pvf, unsigned batchMeshCount, const MatrixState* pmatrices,
                const Primitive::MeshEntry* pmeshes, SInterfaceT* psi);

            unsigned char unknown000[0x38];
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class ShaderManager: the static shader tables follow the base)
            class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture>
            {
            public:
                unsigned char unknown038[0x37138];
            };
        }

        // src: PDB 1.10.155 (class HAL: the virtual slots are named by the library's names where used here, the others by their offset)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
            enum HALStateFlags
            {
                HS_InDisplay = 0x00008,
                HS_ViewValid = 0x00020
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
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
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
            virtual void DrawProcessedPrimitive(Primitive* pprimitive, PrimitiveBatch* pstart, PrimitiveBatch* pend);
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void applyBlendModeEnable(bool enable);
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
            virtual RenderSync* GetRenderSync();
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
            virtual void unknown298();
            virtual void unknown2a0();

            // src: PDB 1.10.155 (HAL::checkState_EmitWarnings; the shared map has no name at this address)
            void FUN_142336020(unsigned stateFlags, const char* funcName);

            bool checkState(unsigned stateFlags, const char* funcName)
            {
                if ((HALState & stateFlags) != stateFlags)
                {
                    FUN_142336020(stateFlags, funcName);
                    return false;
                }
                return true;
            }

            unsigned HALState;                          // +0x10
            unsigned char gap014[0x14];
            Ptr<MatrixState> Matrices;                  // +0x28
            ProfileViews Profiler;                      // +0x30
            unsigned char gap060[4];
            unsigned long FillFlags;                    // +0x64
            unsigned char gap068[0x2c8];
        };

        // src: PDB 1.10.155 (class template ShaderHAL: the shader state; the stream and draw entry points sit in the virtual table)
        template <class SManagerT, class SInterfaceT>
        class ShaderHAL : public HAL
        {
        public:
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual unsigned __int64 setVertexArray(PrimitiveBatch* pbatch, MeshCacheItem* pmesh);
            virtual void setLinearStreamSource(PrimitiveBatch::BatchType type);
            virtual void setInstancedStreamSource(unsigned __int64 meshCount, unsigned __int64 indexCount);
            virtual void unknown2e8();
            virtual void drawIndexedPrimitive(unsigned indexCount, unsigned vertexCount, unsigned meshCount, unsigned __int64 indexOffset, unsigned __int64 baseVertex);
            virtual void drawIndexedInstanced(unsigned indexCount, unsigned vertexCount, unsigned instanceCount, unsigned __int64 indexOffset, unsigned __int64 baseVertex);

        public:
            virtual void DrawProcessedPrimitive(Primitive* pprimitive, PrimitiveBatch* pstart, PrimitiveBatch* pend);

            unsigned char unknown330[0x28];
            SManagerT SManager;                         // +0x358
            SInterfaceT ShaderData;                     // +0x374c8
        };

        // src: PC_PDB_2019 0x14214b320 (function name, parameter names)
        template <>
        void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawProcessedPrimitive(Primitive* pprimitive, PrimitiveBatch* pstart, PrimitiveBatch* pend)
        {
            if (!checkState(HS_InDisplay, "HAL::DrawProcessedPrimitive") || !pprimitive->GetMeshCount())
                return;

            ScopedRenderEvent GPUEvent(GetEvent(Event_DrawPrimitive), "HAL::DrawProcessedPrimitive");

            PrimitiveBatch* pbatch = pstart ? pstart : pprimitive->Batches.GetFirst();

            unsigned bidx = 0;
            while (pbatch != pend)
            {
                MeshCacheItem* pmesh = pbatch->GetCacheItem();
                unsigned meshIndex = pbatch->GetMeshIndex();
                unsigned batchMeshCount = pbatch->GetMeshCount();

                if (pmesh)
                {
                    unsigned fillFlags = FillFlags;
                    if (batchMeshCount > 0)
                        fillFlags |= pprimitive->Meshes[0].M.Has3D() ? 0x10 : 0;   // the library's FF_3DProjection

                    ShaderData.BeginPrimitive();

                    Profiler.SetBatch(this, pprimitive, bidx);

                    const D3D1x::ShaderPair& pShader = SManager.SetPrimitiveFill(pprimitive->pFill, fillFlags, pbatch->Type,
                        pbatch->pFormat, batchMeshCount, Matrices, &pprimitive->Meshes[meshIndex], &ShaderData);

                    if (pbatch->Type != PrimitiveBatch::DP_Instanced)
                        setLinearStreamSource(pbatch->Type);
                    else
                        setInstancedStreamSource(pbatch->GetMeshCount(), pmesh->IndexCount);

                    ShaderData.Finish(batchMeshCount);

                    if ((HALState & HS_ViewValid) && pShader)
                    {
                        bool blend = (fillFlags & 0x20) != 0;   // the library's FF_Blending
                        applyBlendModeEnable(blend);

                        unsigned __int64 indexOffset = setVertexArray(pbatch, pmesh);

                        if (pbatch->Type != PrimitiveBatch::DP_Instanced)
                            drawIndexedPrimitive(pmesh->IndexCount, pmesh->VertexCount, pmesh->MeshCount, indexOffset, 0);
                        else
                            drawIndexedInstanced(pmesh->IndexCount, pmesh->VertexCount, pbatch->GetMeshCount(), indexOffset, 0);
                    }

                    if (GetRenderSync())
                        pmesh->GPUFence = GetRenderSync()->InsertFence();
                    pmesh->MoveToCacheListFront(MCL_ThisFrame);
                }

                pbatch = pbatch->GetNext();
                bidx++;
            }
        }
    }
}
}   // namespace f4m_14214b320

// @f4 0x14214b6f0
namespace f4m_14214b6f0 {
// ---------------------------------------------------------------------------
// Engine types this function touches (stand-ins for the Scaleform headers that
// are not part of the shared set).
// ---------------------------------------------------------------------------

namespace Scaleform
{

// The global heap pointer: pGlobalHeap->Free releases a string buffer.
class MemoryHeap
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void Free(void* pValue);
};

extern MemoryHeap* DAT_146577eb0;

extern "C" long _InterlockedDecrement(long volatile* pAddend);

// A reference-counted text string: the pointer carries two low flag bits and the
// buffer it leads to keeps its use count 8 bytes in.
class String
{
public:
    String(const char* pszText);
    String(const String& src);
    ~String();

private:
    struct Buffer
    {
        char pad00[8];
        long RefCount;                 // 08
    };

    const char* pData;                 // 00
};

inline String::~String()
{
    Buffer* pBuffer = (Buffer*)((uintptr_t)pData & ~(uintptr_t)3);
    if (_InterlockedDecrement(&pBuffer->RefCount) == 0)
        DAT_146577eb0->Free(pBuffer);
}

} // namespace Scaleform


namespace Scaleform
{
namespace Render
{

// The rendering events the GPU capture tools bracket.
enum EventType
{
    Event_InitHAL,
    Event_Frame,
    Event_Scene,
    Event_BeginScene,
    Event_Display,
    Event_Clear,
    Event_Mask,
    Event_PopMask,
    Event_MaskClear,
    Event_DrawPrimitive,
    Event_DrawComplex,
    Event_RenderTarget,
    Event_Filter,
    Event_ApplyBlend,
    Event_ApplyDepthStencil,
    Event_DrawableImage,
    Event_DICxform,
    Event_DICompare,
    Event_DICopyPixels,
    Event_DIMerge,
    Event_DIPaletteMap,
    Event_DIThreshold,
    Event_DICopyback,
    Event_Count
};

class RenderEvent
{
public:
    virtual ~RenderEvent() { }
    virtual bool GetListenerStatus() const { return 0; }
    virtual void Begin(String eventName) { (void)eventName; }
    virtual void End() { }
};

// Helper class for scoped GPU events: brackets a range with Begin and End.
class ScopedRenderEvent
{
public:
    ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
    {
        if (trigger)
            EventObj.Begin(eventName);
    }
    ~ScopedRenderEvent()
    {
        EventObj.End();
    }

    ScopedRenderEvent& operator=(const ScopedRenderEvent&) { return *this; }

private:
    RenderEvent& EventObj;
};

class Texture;
struct VertexFormat;

template<class T>
class Matrix2x4
{
public:
    T m[8];
};

template<class T>
class Size
{
public:
    Size() {}
    Size(T width, T height) : Width(width), Height(height) {}
    Size(const Size& src) : Width(src.Width), Height(src.Height) {}

    T Width;
    T Height;
};

template<class T>
class Rect
{
public:
    T x1, y1, x2, y2;

    T Width() const  { return x2 - x1; }
    T Height() const { return y2 - y1; }
};

typedef Size<int> ImageSize;

class RenderTarget
{
public:
    char pad00[0x30];
    Rect<int> ViewRect;                // 30

    ImageSize GetSize() const
    {
        ImageSize sz;
        sz.Width = ViewRect.Width();
        sz.Height = ViewRect.Height();
        return sz;
    }
};

// One entry of the render target stack, 0x310 bytes each.
class RenderTargetEntry
{
public:
    RenderTarget* pRenderTarget;       // 00
    char pad08[0x308];
};

// The stack itself: the storage and its element count.
template<class T>
class ArrayLH
{
public:
    T& Back() { return pData[Size - 1]; }

    T* pData;                          // 00
    uintptr_t Size;                    // 08
};

class PrimitiveBatch
{
public:
    enum BatchType
    {
        DP_Single,
        DP_Batch,
        DP_Instanced,
        DP_DrawableCount = DP_Instanced + 1
    };
};

// HAL's virtual interface: this function reaches the render event lookup at
// 0x1e0 and the screen quad draw at 0x258.
class HAL
{
public:
    virtual void vf000(); virtual void vf001(); virtual void vf002(); virtual void vf003();
    virtual void vf004(); virtual void vf005(); virtual void vf006(); virtual void vf007();
    virtual void vf008(); virtual void vf009(); virtual void vf010(); virtual void vf011();
    virtual void vf012(); virtual void vf013(); virtual void vf014(); virtual void vf015();
    virtual void vf016(); virtual void vf017(); virtual void vf018(); virtual void vf019();
    virtual void vf020(); virtual void vf021(); virtual void vf022(); virtual void vf023();
    virtual void vf024(); virtual void vf025(); virtual void vf026(); virtual void vf027();
    virtual void vf028(); virtual void vf029(); virtual void vf030(); virtual void vf031();
    virtual void vf032(); virtual void vf033(); virtual void vf034(); virtual void vf035();
    virtual void vf036(); virtual void vf037(); virtual void vf038(); virtual void vf039();
    virtual void vf040(); virtual void vf041(); virtual void vf042(); virtual void vf043();
    virtual void vf044(); virtual void vf045(); virtual void vf046(); virtual void vf047();
    virtual void vf048(); virtual void vf049(); virtual void vf050(); virtual void vf051();
    virtual void vf052(); virtual void vf053(); virtual void vf054(); virtual void vf055();
    virtual void vf056(); virtual void vf057(); virtual void vf058(); virtual void vf059();
    virtual RenderEvent& GetEvent(EventType eventType);          // 1e0
    virtual void vf061(); virtual void vf062(); virtual void vf063(); virtual void vf064();
    virtual void vf065(); virtual void vf066(); virtual void vf067(); virtual void vf068();
    virtual void vf069(); virtual void vf070(); virtual void vf071(); virtual void vf072();
    virtual void vf073(); virtual void vf074();
    virtual void drawScreenQuad();                              // 258
};

namespace D3D1x
{
struct ShaderDesc;
struct VertexShaderDesc;
struct Uniform;
class Texture;
class ShaderInterface;
}

template<class ShaderDescT, class VertexShaderDescT, class UniformT, class ShaderInterfaceT, class TextureT>
class StaticShaderManager
{
public:
    bool SetDrawableCompare(Texture** ptex, const Matrix2x4<float>* texgen, Size<int> size,
                            const VertexFormat* pVertexFormat, D3D1x::ShaderInterface* pShaderInterface,
                            unsigned flags);
};

namespace D3D1x
{

class ShaderInterface
{
public:
    char unk000[0x1190];
};

class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture>
{
public:
    static unsigned GetDrawableImageFlags() { return 0; }

    char unk000[0x37170];
};

} // namespace D3D1x

template<class ShaderManagerType, class ShaderInterfaceType>
class ShaderHAL : public HAL
{
public:
    char unk008[0x270];                                                    // 008
    ArrayLH<RenderTargetEntry> RenderTargetStack;                          // 278
    char unk288[0xD0];                                                     // 288
    ShaderManagerType SManager;                                            // 358
    ShaderInterfaceType ShaderData;                                        // 374C8
    VertexFormat* MappedXY16iAlphaTexture[PrimitiveBatch::DP_DrawableCount];  // 38658
    VertexFormat* MappedXY16iAlphaSolid[PrimitiveBatch::DP_DrawableCount];    // 38670

    virtual void DrawableCompare(Texture** tex, const Matrix2x4<float>* texgen);
};

// src: PC_PDB_2019 0x14214b6f0
// Performs a DrawableImage compare on the GPU: brackets it as a render event,
// hands the textures, their generation matrices and the render target extent to
// the shader manager, and draws the screen quad.
template<class ShaderManagerType, class ShaderInterfaceType>
void ShaderHAL<ShaderManagerType, ShaderInterfaceType>::DrawableCompare(Texture** tex, const Matrix2x4<float>* texgen)
{
    ScopedRenderEvent GPUEvent(GetEvent(Event_DICompare), "HAL::DrawableCompare");
    SManager.SetDrawableCompare(tex, texgen, RenderTargetStack.Back().pRenderTarget->GetSize(),
        MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData, ShaderManagerType::GetDrawableImageFlags());
    drawScreenQuad();
}

template class ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>;

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14214b6f0

// @f4 0x14214b820
namespace f4m_14214b820 {
namespace Scaleform {
class MemoryHeap;
struct HeapVTable { void* reserved[12]; void (*Free)(MemoryHeap*,void*); };
class MemoryHeap { public: HeapVTable* vtable; };
}
extern Scaleform::MemoryHeap* DAT_146577eb0;
namespace Scaleform {
class String {
public:
 uintptr_t data;
 String(const char*);
 String(const String&);
 inline ~String() {
  unsigned char* buffer=reinterpret_cast<unsigned char*>(data&~uintptr_t(3));
  if(_InterlockedDecrement(reinterpret_cast<long*>(buffer+8))==0)
   DAT_146577eb0->vtable->Free(DAT_146577eb0,buffer);
 }
};
namespace Render {
class Texture;
struct VertexFormat;
template<class T> class Matrix2x4 { public: T M[2][4]; };
template<class T> class Size {
public: T Width,Height;
 inline Size() {}
 inline Size(T width,T height):Width(width),Height(height){}
 inline Size(const Size& other):Width(other.Width),Height(other.Height){}
};
class ProfileEvent;
struct ProfileEventVTable {
 void* reserved[2];
 void (*Begin)(ProfileEvent*,String);
 void (*End)(ProfileEvent*);
};
class ProfileEvent { public: ProfileEventVTable* vtable; };
class ProfileEventScope {
 ProfileEvent* event;
public:
 inline ProfileEventScope(void* hal,unsigned int type,String name);
 inline ~ProfileEventScope() { event->vtable->End(event); }
};
struct HALVTable {
 void* reserved0[60];
 ProfileEvent* (*GetEvent)(void*,unsigned int);
 void* reserved1[14];
 void (*DrawScreenQuad)(void*);
};
inline ProfileEventScope::ProfileEventScope(void* hal,unsigned int type,String name) {
 event=(*static_cast<HALVTable**>(hal))->GetEvent(hal,type);
 event->vtable->Begin(event,name);
}
namespace D3D1x {
 struct ShaderDesc;
 struct VertexShaderDesc;
 struct Uniform;
 class ShaderInterface;
 class Texture;
}
template<class S,class V,class U,class I,class T> class StaticShaderManager {
public:
 bool SetDrawableCopyPixelsFill(Texture**,const Matrix2x4<float>*,Size<int>,const Matrix2x4<float>&,bool,bool,const VertexFormat*,I*,unsigned int);
};
namespace D3D1x {
 class ShaderManager:public StaticShaderManager<ShaderDesc,VertexShaderDesc,Uniform,ShaderInterface,Texture> {};
 class ShaderInterface {};
}
class RenderTarget {
public: unsigned char inherited[0x30];
 int x1,y1,x2,y2;
 inline Size<int> GetSize() const { Size<int> size; size.Width=x2-x1; size.Height=y2-y1; return size; }
};
struct RenderTargetEntry {
 RenderTarget* target;
 unsigned char state[0x310-sizeof(RenderTarget*)];
};
template<class M,class I> class ShaderHAL {
public:
 virtual void DrawableCopyPixels(Texture**,const Matrix2x4<float>*,const Matrix2x4<float>&,bool,bool);
};
// src: PC_PDB_2019 0x14214b820
template<> void ShaderHAL<D3D1x::ShaderManager,D3D1x::ShaderInterface>::DrawableCopyPixels(Texture** textures,const Matrix2x4<float>* texgen,const Matrix2x4<float>& mvp,bool mergeAlpha,bool destAlpha)
{
 ProfileEventScope event(this,18,String("HAL::DrawableCopyPixels"));
 unsigned char* bytes=reinterpret_cast<unsigned char*>(this);
 RenderTargetEntry* stack=*reinterpret_cast<RenderTargetEntry**>(bytes+0x278);
 size_t count=*reinterpret_cast<size_t*>(bytes+0x280);
 RenderTarget* target=stack[count-1].target;

 D3D1x::ShaderManager* manager=reinterpret_cast<D3D1x::ShaderManager*>(bytes+0x358);
 D3D1x::ShaderInterface* shader=reinterpret_cast<D3D1x::ShaderInterface*>(bytes+0x374c8);
 const VertexFormat* format=*reinterpret_cast<VertexFormat**>(bytes+0x38660);
 manager->SetDrawableCopyPixelsFill(textures,texgen,target->GetSize(),mvp,mergeAlpha,destAlpha,format,shader,0);
 (*reinterpret_cast<HALVTable**>(this))->DrawScreenQuad(this);
}
}
}
}   // namespace f4m_14214b820

// @f4 0x14214bbb0
namespace f4m_14214bbb0 {
namespace Scaleform {

class MemoryHeap {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;

public:
    virtual void Free(void* buffer) = 0;
};

extern MemoryHeap* DAT_146577eb0;

class String {
public:
    String(const char* text);
    String(const String& text);

    ~String()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(HeapTaggedData & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->RefCount) == 0)
            DAT_146577eb0->Free(data);
    }

private:
    struct DataDesc {
        size_t Size;
        long RefCount;
    };

    uintptr_t HeapTaggedData;
};

namespace Render {

class Texture;
class Cxform;
struct VertexFormat;
template <class T> class Matrix2x4;
template <class T> class Matrix4x4;

template <class T> class Size {
public:
    Size() {}
    Size(const Size& size) : Width(size.Width), Height(size.Height) {}

    T Width;
    T Height;
};

struct RectI {
    int x1, y1, x2, y2;

    Size<int> GetSize() const
    {
        Size<int> size;
        size.Width = x2 - x1;
        size.Height = y2 - y1;
        return size;
    }
};

class RenderTarget {
    char unknownBufferState[0x30];

public:
    RectI ViewRect;
};

enum EventType { Event_DrawableCxform = 16, Event_DrawableMerge = 19 };

class RenderEvent {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;

public:
    virtual void Begin(String name) = 0;
    virtual void End() = 0;
};

class ScopedRenderEvent {
public:
    ScopedRenderEvent(RenderEvent& event, String name) : Event(event) { Event.Begin(name); }
    ~ScopedRenderEvent() { Event.End(); }

private:
    RenderEvent& Event;
};

class HAL {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void Reserved23() = 0;
    virtual void Reserved24() = 0;
    virtual void Reserved25() = 0;
    virtual void Reserved26() = 0;
    virtual void Reserved27() = 0;
    virtual void Reserved28() = 0;
    virtual void Reserved29() = 0;
    virtual void Reserved30() = 0;
    virtual void Reserved31() = 0;
    virtual void Reserved32() = 0;
    virtual void Reserved33() = 0;
    virtual void Reserved34() = 0;
    virtual void Reserved35() = 0;
    virtual void Reserved36() = 0;
    virtual void Reserved37() = 0;
    virtual void Reserved38() = 0;
    virtual void Reserved39() = 0;
    virtual void Reserved40() = 0;
    virtual void Reserved41() = 0;
    virtual void Reserved42() = 0;
    virtual void Reserved43() = 0;
    virtual void Reserved44() = 0;
    virtual void Reserved45() = 0;
    virtual void Reserved46() = 0;
    virtual void Reserved47() = 0;
    virtual void Reserved48() = 0;
    virtual void Reserved49() = 0;
    virtual void Reserved50() = 0;
    virtual void Reserved51() = 0;

public:
    virtual void DrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, const Cxform* cx) = 0;

private:
    virtual void Reserved53() = 0;
    virtual void Reserved54() = 0;

public:
    virtual void DrawableMerge(Texture** tex, const Matrix2x4<float>* texgen, const Matrix4x4<float>* matrix) = 0;

private:
    virtual void Reserved56() = 0;
    virtual void Reserved57() = 0;
    virtual void Reserved58() = 0;
    virtual void Reserved59() = 0;

public:
    virtual RenderEvent& GetEvent(EventType type) = 0;

private:
    virtual void Reserved61() = 0;
    virtual void Reserved62() = 0;
    virtual void Reserved63() = 0;
    virtual void Reserved64() = 0;
    virtual void Reserved65() = 0;
    virtual void Reserved66() = 0;
    virtual void Reserved67() = 0;
    virtual void Reserved68() = 0;
    virtual void Reserved69() = 0;
    virtual void Reserved70() = 0;
    virtual void Reserved71() = 0;
    virtual void Reserved72() = 0;
    virtual void Reserved73() = 0;
    virtual void Reserved74() = 0;

protected:
    virtual void drawScreenQuad() = 0;

    struct RenderTargetEntry {
        RenderTarget* pRenderTarget;
        char unknownSavedState[0x308];
    };

    struct RenderTargetArray {
        RenderTargetEntry* Data;
        size_t Count;
        size_t Capacity;

        const RenderTargetEntry& Back() const { return Data[Count - 1]; }
    };

    char unknownHALState[0x270];
    RenderTargetArray RenderTargetStack;
    char remainingHALState[0xa0];
};

template <class Desc, class VertexDesc, class Uniform, class Interface, class BackendTexture>
class StaticShaderManager {
public:
    bool SetDrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, Size<int> size, const Cxform* cx,
                           const VertexFormat* format, Interface* shaderData, unsigned flags);
    bool SetDrawableMergeFill(Texture** tex, const Matrix2x4<float>* texgen, Size<int> size,
                              const Matrix4x4<float>* matrix, const VertexFormat* format, Interface* shaderData,
                              unsigned flags);
};

namespace D3D1x {
struct ShaderDesc;
struct VertexShaderDesc;
struct Uniform;
class Texture;

class ShaderInterface {
    char unknownShaderState[0x1190];
};

class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture> {
    char unknownManagerState[0x37170];
};
}

template <class Manager, class Interface> class ShaderHAL : public HAL {
public:
    virtual void DrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, const Cxform* cx);
    virtual void DrawableMerge(Texture** tex, const Matrix2x4<float>* texgen, const Matrix4x4<float>* matrix);

private:
    char Shader[0x28];
    Manager SManager;
    Interface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];
    VertexFormat* MappedXY16iAlphaSolid[3];
};

// src: PC_PDB_2019 0x14214bbb0
template <>
void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawableCxform(Texture** tex,
                                                                        const Matrix2x4<float>* texgen,
                                                                        const Cxform* cx)
{
    ScopedRenderEvent event(GetEvent(Event_DrawableCxform), "HAL::DrawableCxform");
    SManager.SetDrawableCxform(tex, texgen, RenderTargetStack.Back().pRenderTarget->ViewRect.GetSize(), cx,
                               MappedXY16iAlphaTexture[1], &ShaderData, 0);
    drawScreenQuad();
}

}
}
}   // namespace f4m_14214bbb0

// @f4 0x14214bfc0
namespace f4m_14214bfc0 {
namespace Scaleform {

class MemoryHeap {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;

public:
    virtual void Free(void* buffer) = 0;
};

extern MemoryHeap* DAT_146577eb0;

class String {
public:
    String(const char* text);
    String(const String& text);

    ~String()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(HeapTaggedData & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->RefCount) == 0)
            DAT_146577eb0->Free(data);
    }

private:
    struct DataDesc {
        size_t Size;
        long RefCount;
    };

    uintptr_t HeapTaggedData;
};

namespace Render {

class Texture;
class Cxform;
struct VertexFormat;
template <class T> class Matrix2x4;
template <class T> class Matrix4x4;

template <class T> class Size {
public:
    Size() {}
    Size(const Size& size) : Width(size.Width), Height(size.Height) {}

    T Width;
    T Height;
};

struct RectI {
    int x1, y1, x2, y2;

    Size<int> GetSize() const
    {
        Size<int> size;
        size.Width = x2 - x1;
        size.Height = y2 - y1;
        return size;
    }
};

class RenderTarget {
    char unknownBufferState[0x30];

public:
    RectI ViewRect;
};

enum EventType { Event_DrawableCxform = 16, Event_DrawableMerge = 19 };

class RenderEvent {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;

public:
    virtual void Begin(String name) = 0;
    virtual void End() = 0;
};

class ScopedRenderEvent {
public:
    ScopedRenderEvent(RenderEvent& event, String name) : Event(event) { Event.Begin(name); }
    ~ScopedRenderEvent() { Event.End(); }

private:
    RenderEvent& Event;
};

class HAL {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void Reserved23() = 0;
    virtual void Reserved24() = 0;
    virtual void Reserved25() = 0;
    virtual void Reserved26() = 0;
    virtual void Reserved27() = 0;
    virtual void Reserved28() = 0;
    virtual void Reserved29() = 0;
    virtual void Reserved30() = 0;
    virtual void Reserved31() = 0;
    virtual void Reserved32() = 0;
    virtual void Reserved33() = 0;
    virtual void Reserved34() = 0;
    virtual void Reserved35() = 0;
    virtual void Reserved36() = 0;
    virtual void Reserved37() = 0;
    virtual void Reserved38() = 0;
    virtual void Reserved39() = 0;
    virtual void Reserved40() = 0;
    virtual void Reserved41() = 0;
    virtual void Reserved42() = 0;
    virtual void Reserved43() = 0;
    virtual void Reserved44() = 0;
    virtual void Reserved45() = 0;
    virtual void Reserved46() = 0;
    virtual void Reserved47() = 0;
    virtual void Reserved48() = 0;
    virtual void Reserved49() = 0;
    virtual void Reserved50() = 0;
    virtual void Reserved51() = 0;

public:
    virtual void DrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, const Cxform* cx) = 0;

private:
    virtual void Reserved53() = 0;
    virtual void Reserved54() = 0;

public:
    virtual void DrawableMerge(Texture** tex, const Matrix2x4<float>* texgen, const Matrix4x4<float>* matrix) = 0;

private:
    virtual void Reserved56() = 0;
    virtual void Reserved57() = 0;
    virtual void Reserved58() = 0;
    virtual void Reserved59() = 0;

public:
    virtual RenderEvent& GetEvent(EventType type) = 0;

private:
    virtual void Reserved61() = 0;
    virtual void Reserved62() = 0;
    virtual void Reserved63() = 0;
    virtual void Reserved64() = 0;
    virtual void Reserved65() = 0;
    virtual void Reserved66() = 0;
    virtual void Reserved67() = 0;
    virtual void Reserved68() = 0;
    virtual void Reserved69() = 0;
    virtual void Reserved70() = 0;
    virtual void Reserved71() = 0;
    virtual void Reserved72() = 0;
    virtual void Reserved73() = 0;
    virtual void Reserved74() = 0;

protected:
    virtual void drawScreenQuad() = 0;

    struct RenderTargetEntry {
        RenderTarget* pRenderTarget;
        char unknownSavedState[0x308];
    };

    struct RenderTargetArray {
        RenderTargetEntry* Data;
        size_t Count;
        size_t Capacity;

        const RenderTargetEntry& Back() const { return Data[Count - 1]; }
    };

    char unknownHALState[0x270];
    RenderTargetArray RenderTargetStack;
    char remainingHALState[0xa0];
};

template <class Desc, class VertexDesc, class Uniform, class Interface, class BackendTexture>
class StaticShaderManager {
public:
    bool SetDrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, Size<int> size, const Cxform* cx,
                           const VertexFormat* format, Interface* shaderData, unsigned flags);
    bool SetDrawableMergeFill(Texture** tex, const Matrix2x4<float>* texgen, Size<int> size,
                              const Matrix4x4<float>* matrix, const VertexFormat* format, Interface* shaderData,
                              unsigned flags);
};

namespace D3D1x {
struct ShaderDesc;
struct VertexShaderDesc;
struct Uniform;
class Texture;

class ShaderInterface {
    char unknownShaderState[0x1190];
};

class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture> {
    char unknownManagerState[0x37170];
};
}

template <class Manager, class Interface> class ShaderHAL : public HAL {
public:
    virtual void DrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, const Cxform* cx);
    virtual void DrawableMerge(Texture** tex, const Matrix2x4<float>* texgen, const Matrix4x4<float>* matrix);

private:
    char Shader[0x28];
    Manager SManager;
    Interface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];
    VertexFormat* MappedXY16iAlphaSolid[3];
};

// src: PC_PDB_2019 0x14214bfc0
template <>
void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawableMerge(Texture** tex,
                                                                        const Matrix2x4<float>* texgen,
                                                                        const Matrix4x4<float>* matrix)
{
    ScopedRenderEvent event(GetEvent(Event_DrawableMerge), "HAL::DrawableMerge");
    SManager.SetDrawableMergeFill(tex, texgen, RenderTargetStack.Back().pRenderTarget->ViewRect.GetSize(), matrix,
                               MappedXY16iAlphaTexture[1], &ShaderData, 0);
    drawScreenQuad();
}

}
}
}   // namespace f4m_14214bfc0
