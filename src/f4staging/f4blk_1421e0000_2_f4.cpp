// src/f4staging/f4blk_1421e0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421e2560
namespace f4m_1421e2560 {
// src: PC_PDB_2019 0x1421e2560

namespace Scaleform {

class RefCountNTSImpl {
public:
    void* vfptr;
    volatile int32_t RefCount;

    void Release() const;
};

template <class C>
class Ptr {
public:
    C* pObject;

    Ptr() : pObject(0) {}
    Ptr(C* p) {
        if (p)
            p->AddRef();
        pObject = p;
    }
    Ptr(const Ptr<C>& src) {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    Ptr<C>& operator=(const Ptr<C>& other) {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
    Ptr<C>& operator=(C* p) {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    void Clear() {
        if (pObject)
            pObject->Release();
        pObject = 0;
    }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    bool operator==(const Ptr<C>& other) const { return pObject == other.pObject; }
    bool operator!=(const Ptr<C>& other) const { return pObject != other.pObject; }
    bool operator==(C* p) const { return pObject == p; }
    bool operator!=(C* p) const { return pObject != p; }
};

namespace Render {

class Image;
class ShapeMeshProvider;
class TreeCacheNode;
class BundleEntry;

class MeshKey {
public:
    char pad[0x24];
    uint32_t RefCount;
    void AddRef() { ++RefCount; }
    void Release();
};

class Bundle : public RefCountNTSImpl {
public:
    void AddRef() const { ++const_cast<Bundle*>(this)->RefCount; }
    void RemoveEntry(BundleEntry* entry);
};

class SortKeyInterface {
public:
    virtual void Unused() = 0;
    virtual void AddRef(void* data) = 0;
    virtual void Release(void* data) = 0;
    unsigned int Type;
};

class SortKey {
public:
    SortKeyInterface* pImpl;
    void* Data;

    ~SortKey() {
        pImpl->Release(Data);
    }

    SortKey& operator=(const SortKey& other) {
        other.pImpl->AddRef(other.Data);
        pImpl->Release(Data);
        pImpl = other.pImpl;
        Data = other.Data;
        return *this;
    }

    bool operator==(const SortKey& other) const {
        return pImpl == other.pImpl && Data == other.Data;
    }

    unsigned int GetType() const {
        return pImpl->Type;
    }
};

class BundleEntry {
public:
    void* pPrev;          // 0x00
    void* pNext;          // 0x08
    uint16_t Index;       // 0x10
    uint16_t Chain;       // 0x12
    uint32_t pad14;       // 0x14
    SortKey Key;          // 0x18
    Ptr<Bundle> pBundle;  // 0x28
    char pad30[0x18];     // 0x30 - 0x48

    void ClearBundle() {
        if (pBundle) {
            Ptr<Bundle> bundle = pBundle;
            bundle->RemoveEntry(this);
        }
        clearBundlePtr();
    }

    void clearBundlePtr() {
        pBundle = 0;
        Chain = 0;
    }
};

namespace TreeShape {
    struct NodeData {
        char pad[0x90];
        ShapeMeshProvider* pMeshProvider; // 0x90
        float MorphRatio;                 // 0x98
    };
}

class TreeNode;
class TreeCacheRoot {
public:
    void AddToUpdate(TreeCacheNode* node, unsigned int flags);
};

class TreeCacheNode {
public:
    virtual ~TreeCacheNode();
    void* pad08;                 // 0x08
    void* pad10;                 // 0x10
    TreeCacheRoot* pRoot;        // 0x18
    TreeNode* pNode;             // 0x20
    void* pRenderer2D;           // 0x28
    TreeCacheNode* pParent;      // 0x30
    void* pad38;                 // 0x38
    void* pad40;                 // 0x40
    uint16_t pad48;              // 0x48
    uint16_t Depth;              // 0x4a
    char pad4c[0x70 - 0x4c];     // 0x4c - 0x70
};

class TreeCacheMeshBase : public TreeCacheNode {
public:
    BundleEntry SorterShapeNode; // 0x70 - 0xb8
};

struct SnapshotPage {
    char pad[0x28];
    void* pData[1];
};

struct EntryPage {
    char pad[0x28];
    SnapshotPage* pSnapshotPage;
};

class TreeCacheShapeLayer : public TreeCacheMeshBase {
public:
    Ptr<MeshKey> pMeshKey;       // 0xb8
    Ptr<Image> pGradient;        // 0xc0
    bool ComplexShape;           // 0xc8
    char padC9[3];               // 0xc9
    unsigned int Layer;          // 0xcc

    static SortKey CreateSortKey(TreeCacheNode* pnode, ShapeMeshProvider* pprovider, unsigned int layer, unsigned int depth, Ptr<Image>* pgradient, float morphRatio);

    const TreeShape::NodeData* GetShapeNodeData() const {
        TreeNode* node = !pNode ? pParent->pNode : pNode;
        EntryPage* page = (EntryPage*)((unsigned __int64)node & ~0xFFFULL);
        unsigned int index = (unsigned int)(((int64_t)node - (int64_t)page - 0x38) / 56);
        return (const TreeShape::NodeData*)((unsigned __int64)page->pSnapshotPage->pData[index] & ~1ULL);
    }

    ShapeMeshProvider* GetMeshProvider() const {
        return GetShapeNodeData()->pMeshProvider;
    }

    float GetMorphRatio() const {
        return GetShapeNodeData()->MorphRatio;
    }

    virtual void forceUpdateImages();

private:
    void updateTexture0Matrix();
};

void TreeCacheShapeLayer::forceUpdateImages()
{
    ShapeMeshProvider* provider = GetMeshProvider();
    SortKey sk = CreateSortKey(this, provider, Layer, Depth, &pGradient, GetMorphRatio());
    if (sk == SorterShapeNode.Key)
    {
        if (pMeshKey)
            updateTexture0Matrix();
    }
    else
    {
        SorterShapeNode.ClearBundle();
        SorterShapeNode.Key = sk;
        ComplexShape = (SorterShapeNode.Key.GetType() == 2);
        pMeshKey = 0;
        if (pRoot && pParent)
            pRoot->AddToUpdate(pParent, 0x1000401);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421e2560

// @f4 0x1421e2b90
namespace f4m_1421e2b90 {
// src: PC_PDB_2019 0x1421e2b90 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class MemAddressStub;
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char* file, unsigned int line) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    template <int> class NewOverrideBase;

    // src: PDB 1.10.155 (operator new and delete by address)
    template <>
    class NewOverrideBase<71>
    {
    public:
        static void* operator new(unsigned __int64 size, MemAddressStub* address)
        {
            AllocInfo info(71, 0, 0);
            return DAT_146577eb0->AllocAutoHeap(address, size, &info);
        }

        static void operator delete(void* memory, MemAddressStub* address)
        {
            DAT_146577eb0->Free(memory);
        }
    };

    // src: PDB 1.10.155 (member, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (vtable and reference count; the count is a gap here)
    template <class T, int Id>
    class RefCountBase
    {
    public:
        virtual ~RefCountBase();

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (members)
    template <class Item>
    struct ListNode
    {
        Item* pPrev;
        Item* pNext;
    };

    namespace Render
    {
        class TreeCacheNode;
        class TreeCacheRoot;
        class Renderer2DImpl;
        class LinearHeap;
        class TreeShape;
        class MeshBase;
        class VertexOutput;
        class StrokeGenerator;
        struct ToleranceParams;
        template <class T> class Rect;
        template <class T> class Matrix2x4;
        class State;

        // src: PDB 1.10.155 (enum values)
        enum StateType
        {
            State_None = 0,
            State_BlendMode = 1,
            State_Scale9 = 2
        };

        // src: PDB 1.10.155 (size, GetState)
        class StateBag
        {
        public:
            const State* GetState(StateType type) const;

            uint8_t unknown000[0x10];
        };

        namespace ContextImpl
        {
            class Entry;
            class Context;
            struct EntryPage;

            // src: PDB 1.10.155 (slots, members)
            class EntryData
            {
            public:
                virtual ~EntryData();
                virtual EntryData* ConstructCopy(LinearHeap& heap) const;
                virtual void CopyTo(void* data) const;
                virtual void ReleaseNodes() const;
                virtual void Destroy();
                virtual bool PropagateUp(Entry* entry) const;

                unsigned short Type;
                unsigned short Flags;
            };

            // src: PDB 1.10.155 (members, pointer view of the snapshot data)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                EntryPage* pEntryPage;
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];

                // the low bit of a data pointer is a mark, not part of the address
                EntryData* GetCleanData(unsigned int index)
                {
                    return (EntryData*)((unsigned __int64)pData[index] & ~(unsigned __int64)1);
                }
            };

            // src: PDB 1.10.155 (members, helpers)
            class Entry
            {
            public:
                uint8_t unknown000[0x10];
                EntryData* pNative;
                TreeCacheNode* pRenderer;
                Entry* pParent;
                uint8_t unknown028[0x10];

                inline const EntryData* GetDisplayDataBase() const;
                TreeCacheNode* GetRenderData() const { return pRenderer; }
                void SetRenderData(TreeCacheNode* cache) { pRenderer = cache; }
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPageBase : public ListNode<EntryPageBase>
            {
                unsigned int UseCount;
                void* pSnapshot;
                SnapshotPage* pSnapshotPage;
                SnapshotPage* pDisplaySnapshotPage;
                SnapshotPage* pTempPage;
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetDisplayData)
            class EntryRef
            {
            public:
                EntryRef(const Entry* entry)
                {
                    // entries live in pages aligned to 4 KB
                    pPage = (EntryPage*)((unsigned __int64)entry & ~(unsigned __int64)0xfff);
                    Index = unsigned(entry - &pPage->Entries[0]);
                }

                EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }

                EntryPage* pPage;
                unsigned int Index;
            };

            const EntryData* Entry::GetDisplayDataBase() const
            {
                return EntryRef(this).GetDisplayData();
            }
        }

        // src: PDB 1.10.155 (base, nested data, helpers)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            // src: PDB 1.10.155 (base, slots, Is3D)
            class NodeData : public ContextImpl::EntryData
            {
            public:
                virtual TreeCacheNode* updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                                   TreeNode* pnode, unsigned short depth) const;
                virtual void CopyGeomData(TreeNode* node, const TreeNode& source);
                virtual TreeNode* CloneCreate(ContextImpl::Context* context) const;
                virtual bool CloneInit(TreeNode* node, ContextImpl::Context* context) const;

                uint8_t unknown010[0x30];
                StateBag States;
                uint8_t unknown050[0x40];
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)GetDisplayDataBase(); }
        };

        // src: PDB 1.10.155 (bases, members, helpers)
        class TreeCacheNode : public ListNode<TreeCacheNode>, public NewOverrideBase<71>
        {
        public:
            virtual ~TreeCacheNode();

            TreeCacheRoot* pRoot;
            TreeNode* pNode;
            Renderer2DImpl* pRenderer2D;
            TreeCacheNode* pParent;
            uint8_t unknown038[0x10];
            unsigned short Depth;
            unsigned short Flags;
            uint8_t unknown04c[0x24];

            unsigned int GetFlags() const { return Flags; }

            // a disabled parent wins; a node that inherits takes its parent's mode (bits 0x4 and 0x8)
            static unsigned int CalcEdgeAAMode(const TreeNode::NodeData* node, TreeCacheNode* parent)
            {
                unsigned int parentMode = parent ? (parent->GetFlags() & 0xc) : 0x4;
                if (parentMode == 0xc)
                {
                    return 0xc;
                }
                unsigned int nodeMode = node->Flags & 0xc;
                return nodeMode == 0 ? parentMode : nodeMode;
            }

            void UpdateInsertIntoParent(TreeCacheNode*, TreeCacheNode*, const TreeNode::NodeData*, unsigned short);
        };

        // src: PDB 1.10.155 (base, size; its own members are not used here)
        class TreeCacheContainer : public TreeCacheNode
        {
        public:
            uint8_t unknown070[0x30];
        };

        // src: PDB 1.10.155 (base, constructor)
        class TreeCacheShape : public TreeCacheContainer
        {
        public:
            TreeCacheShape(TreeShape* node, Renderer2DImpl* renderer2D, unsigned int flags);
        };

        // src: PDB 1.10.155 (slots up to GetLayerCount)
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
            virtual void AddRef();
            virtual void Release();
            virtual bool GetData(MeshBase* mesh, VertexOutput* out, unsigned int meshGenFlags) = 0;
            virtual void OnEvict(MeshBase* mesh);
            virtual Rect<float> GetIdentityBounds() const;
            virtual Rect<float> GetBounds(const Matrix2x4<float>& m) const;
            virtual Rect<float> GetCorrectBounds(const Matrix2x4<float>& m, float morphRatio, StrokeGenerator* gen,
                                                 const ToleranceParams* tol) const;
            virtual bool HitTestShape(const Matrix2x4<float>& m, float x, float y, float morphRatio,
                                      StrokeGenerator* gen, const ToleranceParams* tol) const;
            virtual unsigned int GetLayerCount() const;
        };

        // src: PDB 1.10.155 (bases)
        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        };

        // src: PDB 1.10.155 (base; the key set handle is a gap)
        class MeshProvider_KeySupport : public MeshProvider_RCImpl
        {
        public:
            uint8_t unknown018[0x8];
        };

        // src: PDB 1.10.155 (base)
        class ShapeMeshProvider : public MeshProvider_KeySupport
        {
        };

        // src: PDB 1.10.155 (base, nested data, GetDisplayData)
        class TreeShape : public TreeNode
        {
        public:
            // src: PDB 1.10.155 (base, members, updateCache)
            class NodeData : public TreeNode::NodeData
            {
            public:
                TreeCacheNode* updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                           TreeNode* pnode, unsigned short depth) const override;

                Ptr<ShapeMeshProvider> pMeshProvider;
                float MorphRatio;
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)GetDisplayDataBase(); }
        };

        // src: PDB 1.10.155 (Create)
        class TreeCacheShapeLayer
        {
        public:
            static TreeCacheNode* Create(TreeCacheNode* pparent, ShapeMeshProvider* provider, unsigned int drawLayer,
                                         unsigned int flags, TreeShape* node, float morphRatio);
        };

        TreeCacheNode* TreeShape::NodeData::updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                                        TreeNode* pnode, unsigned short depth) const
        {
            TreeShape* shape = (TreeShape*)pnode;
            TreeCacheNode* cache = pnode->GetRenderData();
            if (!cache)
            {
                ShapeMeshProvider* provider = shape->GetDisplayData()->pMeshProvider.GetPtr();
                unsigned int layerCount = provider->GetLayerCount();

                // visible (0x1) and mask-node (0x20) bits, a mask node is also part of a mask (0x40),
                // plus the edge antialiasing mode
                unsigned int nodeFlags = (Flags & 0x21) | ((Flags & 0x20) << 1) |
                                         TreeCacheNode::CalcEdgeAAMode(this, pparent);
                // the parent's part-of-mask and scale-9 bits (0x40, 0x80), and the node's 3D bit (0x200)
                nodeFlags |= pparent->GetFlags() & 0xc0;
                nodeFlags |= Flags & 0x200;
                if (States.GetState(State_Scale9))
                {
                    nodeFlags |= 0x80;
                }

                // one layer is cached directly; any other count gets a container for the layers
                if (layerCount != 1)
                {
                    cache = new ((MemAddressStub*)pparent) TreeCacheShape(shape, pparent->pRenderer2D, nodeFlags);
                }
                else
                {
                    cache = TreeCacheShapeLayer::Create(pparent, provider, 0, nodeFlags, shape, MorphRatio);
                }

                if (!cache)
                {
                    return 0;
                }
                pnode->SetRenderData(cache);
            }

            cache->UpdateInsertIntoParent(pparent, pinsert, this, depth);
            return cache;
        }
    }
}
}   // namespace f4m_1421e2b90
