// src/f4staging/f4blk_142320000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142323600
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142323600 {
#define SF_NOVTABLE __declspec(novtable)

// Render::ContextImpl::RenderNotify vftable
extern const void* const DAT_142ebb5f8[];
// Render::ContextImpl::RenderNotify::ServiceCommand vftable
extern const void* const DAT_142eead38[];
// Render::Renderer2DImpl vftables (RenderNotify part, HALNotify part)
extern const void* const DAT_142eeaef0[];
extern const void* const DAT_142eeaf28[];
// Render::PrimitiveFillManager vftable
extern const void* const DAT_142eead50[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void vf70();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    namespace Memory
    {
        inline MemoryHeap* GetHeapByAddress(const void* p) { return DAT_146577eb0->GetAllocHeap(p); }
    }

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
        void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
        void operator delete(void* p);
        void operator delete(void* p, MemoryHeap* pheap);
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <int StatType>
    class NewOverrideBase
    {
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        void PushBack(T* p)
        {
            p->pPrev = Root.pPrev;
            p->pNext = (T*)&Root;
            Root.pPrev->pNext = p;
            Root.pPrev = p;
        }

        ListNode<B> Root;
    };

    template <class T>
    class HashSetLH
    {
    public:
        HashSetLH() : pTable(0) {}

        void* pTable;
    };

    namespace Render
    {
        class ThreadCommandQueue;
        class HAL;

        class SF_NOVTABLE ThreadCommand : public RefCountBase<ThreadCommand, 2>
        {
        public:
            virtual void Execute() = 0;
        };

        // stand-in without virtuals: the game's vftables here have no symbol-map names
        struct HALNotifyVfptr
        {
            const void* const* vfptr;
        };

        class HALNotify : public HALNotifyVfptr, public ListNode<HALNotify>
        {
        public:
            HALNotify() { pPrev = pNext = 0; }
        };

        class HAL : public RefCountBase<HAL, 2>
        {
        public:
            void AddNotify(HALNotify* notify) { NotifyList.PushBack(notify); }

            void* Pad10;
            List<HALNotify> NotifyList;
            char Pad28[80];
            ThreadCommandQueue* pRTCommandQueue;
        };

        namespace ContextImpl
        {
            // stand-in without virtuals: the game's vftables here have no symbol-map names
            class RenderNotify
            {
            public:
                class SF_NOVTABLE ServiceCommand : public ThreadCommand
                {
                public:
                    ServiceCommand(RenderNotify* notify) : pNotify((*reinterpret_cast<const void* const**>(this) = DAT_142eead38, notify)) {}
                    virtual void Execute();

                    RenderNotify* pNotify;
                };

                struct ContextNode;

                RenderNotify(ThreadCommandQueue* queue) : vfptr(DAT_142ebb5f8), pRTCommandQueue(queue), ServiceCommandInstance(this)
                {
                }

                const void* const* vfptr;
                List<ContextNode> ActiveContextSet;
                ThreadCommandQueue* pRTCommandQueue;
                ServiceCommand ServiceCommandInstance;
            };
        }

        class MeshGenerator
        {
        public:
            MeshGenerator(MemoryHeap* pheap);

            char Data[2728];
        };

        class StrokeGenerator
        {
        public:
            StrokeGenerator(MemoryHeap* pheap);

            char Data[472];
        };

        struct ToleranceParams
        {
            ToleranceParams()
                : Epsilon(1e-05f), CurveTolerance(1.0f), CollinearityTolerance(1.0f), IntersectionEpsilon(0.001f),
                  FillLowerScale(0.7071f), FillUpperScale(1.4142f), FillAliasedLowerScale(0.5f), FillAliasedUpperScale(2.0f),
                  StrokeLowerScale(0.99f), StrokeUpperScale(1.01f), HintedStrokeLowerScale(0.999f), HintedStrokeUpperScale(1.001f),
                  Scale9LowerScale(0.995f), Scale9UpperScale(1.005f), EdgeAAScale(0.95f), MorphTolerance(0.0001f),
                  MinDet3D(0.001f), MinScale3D(0.05f)
            {
            }

            float Epsilon;
            float CurveTolerance;
            float CollinearityTolerance;
            float IntersectionEpsilon;
            float FillLowerScale;
            float FillUpperScale;
            float FillAliasedLowerScale;
            float FillAliasedUpperScale;
            float StrokeLowerScale;
            float StrokeUpperScale;
            float HintedStrokeLowerScale;
            float HintedStrokeUpperScale;
            float Scale9LowerScale;
            float Scale9UpperScale;
            float EdgeAAScale;
            float MorphTolerance;
            float MinDet3D;
            float MinScale3D;
        };

        class SF_NOVTABLE PrimitiveFillManager : public RefCountBase<PrimitiveFillManager, 71>
        {
        public:
            PrimitiveFillManager(HAL* phal) : pHAL((*reinterpret_cast<const void* const**>(this) = DAT_142eead50, phal))
            {
            }

            HAL* pHAL;
            HashSetLH<void*> FillSet;
            HashSetLH<void*> Gradients;
        };

        namespace MatrixPoolImpl
        {
            class MatrixPool
            {
            public:
                MatrixPool(MemoryHeap* pheap);

                char Data[136];
            };
        }

        class MeshKeyManager : public RefCountBase<MeshKeyManager, 2>
        {
        public:
            MeshKeyManager(MemoryHeap* pheap);

            char Data[80];
        };

        class GlyphCache : public RefCountBase<GlyphCache, 2>
        {
        public:
            GlyphCache(MemoryHeap* pheap);
            void Initialize(HAL* phal, PrimitiveFillManager* pfillMgr);

            char Data[7304];
        };

        struct GlyphCacheParams
        {
            GlyphCacheParams()
                : TextureWidth(1024), TextureHeight(1024), NumTextures(1), MaxSlotHeight(48), SlotPadding(2),
                  TexUpdWidth(256), TexUpdHeight(512), MaxRasterScale(1.0f), MaxVectorCacheSize(500),
                  FauxItalicAngle(0.25f), FauxBoldRatio(0.045f), OutlineRatio(0.01f), ShadowQuality(1.0f),
                  UseAutoFit(true), UseVectorOnFullCache(true), FenceWaitOnFullCache(true)
            {
            }

            unsigned TextureWidth;
            unsigned TextureHeight;
            unsigned NumTextures;
            unsigned MaxSlotHeight;
            unsigned SlotPadding;
            unsigned TexUpdWidth;
            unsigned TexUpdHeight;
            float MaxRasterScale;
            unsigned MaxVectorCacheSize;
            float FauxItalicAngle;
            float FauxBoldRatio;
            float OutlineRatio;
            float ShadowQuality;
            bool UseAutoFit;
            bool UseVectorOnFullCache;
            bool FenceWaitOnFullCache;
        };

        class ComplexMesh
        {
        public:
            struct UpdateNode : public ListNode<UpdateNode>
            {
            };
        };

        class TreeCacheNode;

        class Viewport
        {
        public:
            Viewport() : BufferWidth(0), BufferHeight(0), Left(0), Top(0)
            {
                Width = Height = 1;
                ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
                Flags = 0;
            }

            int BufferWidth, BufferHeight;
            int Left, Top;
            int Width, Height;
            int ScissorLeft, ScissorTop;
            int ScissorWidth, ScissorHeight;
            unsigned Flags;
        };

        class TreeCacheNode : public ListNode<TreeCacheNode>
        {
        public:
            virtual ~TreeCacheNode();
        };

        class SF_NOVTABLE Renderer2DImpl : public ContextImpl::RenderNotify, public HALNotify, public NewOverrideBase<65>
        {
        public:
            Renderer2DImpl(HAL* hal);

            Ptr<HAL> pHal;
            MeshGenerator MeshGen;
            StrokeGenerator StrokeGen;
            ToleranceParams Tolerances;
            PrimitiveFillManager FillManager;
            MatrixPoolImpl::MatrixPool MPool;
            Ptr<MeshKeyManager> pMeshKeyManager;
            Ptr<GlyphCache> pGlyphCache;
            GlyphCacheParams mGlyphCacheParam;
            List<ComplexMesh::UpdateNode> mComplexMeshUpdateList;
            Viewport VP;
            List<TreeCacheNode> RenderRoots;
        };

        // src: PC_PDB_2019 0x142323600
        Renderer2DImpl::Renderer2DImpl(HAL* hal)
            : RenderNotify(hal->pRTCommandQueue),
              pHal((RenderNotify::vfptr = DAT_142eeaef0, HALNotify::vfptr = DAT_142eeaf28, hal)),
              MeshGen(Memory::GetHeapByAddress(this)), StrokeGen(Memory::GetHeapByAddress(this)), FillManager(hal), MPool(Memory::GetHeapByAddress(this))
        {
            hal->AddNotify(this);
            MemoryHeap* pheap = Memory::GetHeapByAddress(this);
            pMeshKeyManager = *new MeshKeyManager(pheap);
            pGlyphCache = *new (pheap) GlyphCache(pheap);
            pGlyphCache->Initialize(hal, &FillManager);
        }
    }
}
}   // namespace f4m_142323600
#pragma pop_macro("SF_NOVTABLE")
