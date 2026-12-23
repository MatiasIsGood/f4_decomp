// src/f4staging/f4blk_1421e0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421e06b0
namespace f4m_1421e06b0 {
namespace Scaleform {

class RefCountNTSImpl
{
public:
    void Release() const throw();
    virtual ~RefCountNTSImpl();
    mutable int RefCount;       // 0x08
};

template <class T>
class Ptr
{
public:
    Ptr(const Ptr& src) throw() { if (src.pObject) ++src.pObject->RefCount; pObject = src.pObject; }
    ~Ptr() throw() { if (pObject) pObject->Release(); }
    Ptr& operator=(T* p) throw()
    {
        if (p)
            ++p->RefCount;
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

namespace Render {

class BundleEntry;

class Bundle : public RefCountNTSImpl
{
public:
    void RemoveEntry(BundleEntry* pentry);
};

class BundleEntry
{
public:
    void ClearBundle();

    BundleEntry* pNextPattern;      // 0x00
    BundleEntry* pChain;            // 0x08
    uint16_t ChainHeight;           // 0x10
    uint16_t IndexHint;             // 0x12
    char pad14[0x28 - 0x14];
    Ptr<Bundle> pBundle;            // 0x28
    bool Removed;                   // 0x30
};

// src: PC_PDB_2019 0x1421e06b0
void BundleEntry::ClearBundle()
{
    if (pBundle)
    {
        Ptr<Bundle> bundle = pBundle;
        pBundle->RemoveEntry(this);
    }
    pBundle = 0;
    IndexHint = 0;
}

}}
}   // namespace f4m_1421e06b0

// @f4 0x1421e0710
namespace f4m_1421e0710 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void vfunc00() = 0;
    virtual void vfunc01() = 0;
    virtual void vfunc02() = 0;
    virtual void vfunc03() = 0;
    virtual void vfunc04() = 0;
    virtual void vfunc05() = 0;
    virtual void vfunc06() = 0;
    virtual void vfunc07() = 0;
    virtual void vfunc08() = 0;
    virtual void vfunc09() = 0;
    virtual void* Alloc(size_t size, const void* info) = 0;
};

namespace Render
{
namespace TreeShape
{
class NodeData;
}

namespace ContextImpl
{
class EntryData
{
public:
    virtual ~EntryData() {}
};

class Entry
{
};

template <class T>
struct NonlocalCloneArg
{
    const T* p;
    NonlocalCloneArg(const T* ptr) : p(ptr) {}
    NonlocalCloneArg(const NonlocalCloneArg& other) : p(other.p) {}
};

template <class Derived, class Base>
class ContextData_ImplMixin : public Base
{
};

class Context
{
public:
    MemoryHeap* pHeap;

private:
    Entry* createEntryHelper(EntryData* data);

    friend class Render::TreeShape::NodeData;
};
} // namespace ContextImpl

class TreeNode : public ContextImpl::Entry
{
public:
    class NodeData : public ContextImpl::EntryData
    {
    };
};

namespace TreeShape
{
class NodeData : public ContextImpl::ContextData_ImplMixin<NodeData, TreeNode::NodeData>
{
public:
    virtual ~NodeData();
    virtual TreeNode* CloneCreate(ContextImpl::Context* context) const;

    NodeData(ContextImpl::NonlocalCloneArg<NodeData> src);

    uint8_t pad08[144 - 8];
    void* pMeshProvider;
    float MorphRatio;
};
} // namespace TreeShape
} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421e0710
Scaleform::Render::TreeNode* Scaleform::Render::TreeShape::NodeData::CloneCreate(Scaleform::Render::ContextImpl::Context* context) const
{
    ContextImpl::NonlocalCloneArg<NodeData> arg(this);
    NodeData* data = static_cast<NodeData*>(context->pHeap->Alloc(sizeof(NodeData), 0));
    if (data)
    {
        new (data) NodeData(arg);
    }
    return static_cast<TreeNode*>(context->createEntryHelper(data));
}
}   // namespace f4m_1421e0710

// @f4 0x1421e0810
namespace f4m_1421e0810 {
namespace Scaleform {
extern "C" const void* const DAT_142ec9a20[];

struct AllocInfo {
    unsigned StatId;
    explicit AllocInfo(unsigned statId) : StatId(statId) {}
};
class MemoryHeap {
    virtual ~MemoryHeap();
    virtual void HeapSlot01();
    virtual void HeapSlot02();
    virtual void HeapSlot03();
    virtual void HeapSlot04();
    virtual void HeapSlot05();
    virtual void HeapSlot06();
    virtual void HeapSlot07();
    virtual void HeapSlot08();
    virtual void HeapSlot09();
    virtual void HeapSlot10();
    virtual void HeapSlot11();
public:
    virtual void Free(void*);
private:
    virtual void HeapSlot13();

public:
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*);
};
extern "C" MemoryHeap* DAT_146577eb0;

template <class T> class Ptr {
    T* pObject;

public:
    Ptr() : pObject(nullptr) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
};

namespace Render {
class Image {
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};
class SortKeyInterface {
public:
    enum KeyType { Key_Image = 2 };
    virtual ~SortKeyInterface();
    virtual void AddRef(void*) const;
    virtual void Release(void*) const;
    KeyType Type;
};
class SortKey {
    const SortKeyInterface* pInterface;
    void* pData;

public:
    ~SortKey() { pInterface->Release(pData); }
    bool IsImage() const { return pInterface->Type == SortKeyInterface::Key_Image; }
};

class Renderer2DImpl;
class ShapeMeshProvider;
class MeshKey {
public:
    void AddRef();
    void Release();
};
class TreeNode {
public:
    class NodeData;
};
class TreeShape : public TreeNode {};

class TreeCacheNode {
protected:
    const void* vftable;
    char unidentifiedNodeState[0x20];
    Renderer2DImpl* pRenderer;
    char unidentifiedCachedState[0x60];

public:
    Renderer2DImpl* GetRenderer() const { return pRenderer; }
};
class TreeCacheMeshBase : public TreeCacheNode {
    char unidentifiedMeshState[0x28];

public:
    TreeCacheMeshBase(TreeNode*, const SortKey&, Renderer2DImpl*, unsigned);
};

class TreeCacheShapeLayerBase : public TreeCacheMeshBase {
public:
    TreeCacheShapeLayerBase(TreeNode* shape, const SortKey& key, Renderer2DImpl* renderer, unsigned flags)
        : TreeCacheMeshBase(shape, key, renderer, flags)
    {
        vftable = DAT_142ec9a20;
    }
};

class TreeCacheShapeLayer : public TreeCacheShapeLayerBase {
    Ptr<MeshKey> pMeshKey;
    Ptr<Image> pImage;
    bool ImageKey;
    unsigned Layer;

public:
    TreeCacheShapeLayer(TreeShape* shape, const SortKey& key, unsigned layer,
                        Renderer2DImpl* renderer, unsigned flags)
        : TreeCacheShapeLayerBase(shape, key, renderer, flags), ImageKey(key.IsImage()), Layer(layer)
    {}
    void* operator new(size_t size, const TreeCacheNode* parent, unsigned statId)
    {
        const AllocInfo info(statId);
        return DAT_146577eb0->AllocAutoHeap(parent, size, &info);
    }
    void operator delete(void* storage) { DAT_146577eb0->Free(storage); }
    void operator delete(void* storage, const TreeCacheNode*, unsigned)
    {
        DAT_146577eb0->Free(storage);
    }

    static SortKey CreateSortKey(TreeCacheNode* parent, ShapeMeshProvider* provider, unsigned layer,
                                 unsigned flags, Ptr<Image>* image, float morphRatio);
    static TreeCacheNode* Create(TreeCacheNode* parent, ShapeMeshProvider* provider, unsigned layer,
                                 unsigned flags, TreeShape* shape, float morphRatio);
};

// src: PC_PDB_2019 0x1421e0810
TreeCacheNode* TreeCacheShapeLayer::Create(TreeCacheNode* parent, ShapeMeshProvider* provider, unsigned layer,
                                          unsigned flags, TreeShape* shape, float morphRatio)
{
    Ptr<Image> image;
    SortKey key = CreateSortKey(parent, provider, layer, flags, &image, morphRatio);
    TreeCacheShapeLayer* cache = new (parent, 0x47) TreeCacheShapeLayer(shape, key, layer, parent->GetRenderer(), flags);
    if (cache)
        cache->pImage = image;
    return cache;
}
}
}
}   // namespace f4m_1421e0810

// @f4 0x1421e0960
namespace f4m_1421e0960 {
namespace Scaleform {
class RefCountNTSImpl {
    mutable unsigned RefCount;
public:
    virtual ~RefCountNTSImpl();
    void Release() const;
};

template <class T> class Ptr {
    T* pObject;

public:
    enum PickType { Pick };
    Ptr(T* object, PickType) : pObject(object) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* GetPtr() const { return pObject; }
};

namespace Render {
class Image;
class GradientData;
class TextureManager;
struct VertexFormat;
enum FillType { Fill_VColor = 3 };
enum PrimitiveFillType : int;
struct ImageFillMode { unsigned char Mode; };

class FillData {
    FillType Type;
    union {
        unsigned Color;
        Image* pImage;
        GradientData* pGradient;
    };
    PrimitiveFillType PrimFill;
    ImageFillMode FillMode;
    const VertexFormat* pFormat;

public:
    explicit FillData(FillType type);
};

class PrimitiveFill : public RefCountNTSImpl {};
class PrimitiveFillManager {
public:
    PrimitiveFill* CreateFill(const FillData& data, Ptr<Image>* gradientImage,
                              TextureManager* textures, float morphRatio);
};

class MeshProvider {
    char ProviderState[0x10];
public:
    virtual ~MeshProvider();
    virtual void AddRef();
    virtual void Release();
    virtual void GetData();
    virtual void OnEvict();
    virtual void GetIdentityBounds();
    virtual void GetBounds();
    virtual void GetCorrectBounds();
    virtual bool HitTestShape();
    virtual unsigned GetLayerCount() const;
    virtual unsigned GetFillCount(unsigned layer, unsigned flags) const;
    virtual void GetFillData(FillData* data, unsigned layer, unsigned fill, unsigned flags);
};

class RefCountVImpl {
    unsigned RefCount;
public:
    virtual ~RefCountVImpl();
};
class ShapeMeshProvider : public RefCountVImpl, public MeshProvider {};

class TreeCacheNode;
class SortKeyInterface {
public:
    virtual void UpdateBundle();
    virtual void AddRef(uintptr_t data) const;
    virtual void Release(uintptr_t data) const;
};
class SortKey {
    const SortKeyInterface* pInterface;
    uintptr_t Data;

public:
    SortKey(MeshProvider* provider, bool has3D);
    SortKey(PrimitiveFill* fill, bool has3D);
    ~SortKey() { pInterface->Release(Data); }
};

class HAL {
    struct VTable {
        void* PrecedingMethods[61];
        TextureManager* (*GetTextureManager)(const HAL*);
    };
    const VTable* pVTable;

public:
    TextureManager* GetTextureManager() const { return pVTable->GetTextureManager(this); }
};

class TreeCacheNode {
    char CacheState[0x30];
    TreeCacheNode* pParent;
    char ParentState[0x12];
    unsigned short Flags;

public:
    enum {
        CF_EdgeAA_Mask = 0xc, CF_EdgeAA_On = 4,
        CF_PartOfMask = 0x40, CF_PartOfScale9 = 0x80, CF_3D = 0x200
    };

    HAL* GetHAL() const;
    PrimitiveFillManager& GetPrimitiveFillManager() const;
    const TreeCacheNode* GetParent() const { return pParent; }
    bool Is3D() const { return (Flags & CF_3D) != 0; }
};

class TreeCacheShapeLayer : public TreeCacheNode {
public:
    static SortKey CreateSortKey(TreeCacheNode* parent, ShapeMeshProvider* provider, unsigned layer,
                                 unsigned flags, Ptr<Image>* gradientImage, float morphRatio);
};

// src: PC_PDB_2019 0x1421e0960
SortKey TreeCacheShapeLayer::CreateSortKey(TreeCacheNode* parent, ShapeMeshProvider* provider,
                                           unsigned layer, unsigned flags, Ptr<Image>* gradientImage,
                                           float morphRatio)
{
    enum { MeshGen_EdgeAA = 1, MeshGen_Mask = 2, MeshGen_Scale9 = 8 };
    unsigned meshFlags = 0;
    const unsigned char edgeAA = static_cast<unsigned char>(flags) & CF_EdgeAA_Mask;
    if (edgeAA == CF_EdgeAA_On)
        meshFlags = MeshGen_EdgeAA;
    if (flags & CF_PartOfMask)
        meshFlags = MeshGen_Mask;
    if (flags & CF_PartOfScale9)
        meshFlags |= MeshGen_Scale9;

    const TreeCacheNode* node = parent;
    bool has3D = (flags & CF_3D) != 0;
    do {
        has3D |= node->Is3D();
        node = node->GetParent();
    } while (node && !has3D);

    if (provider->GetFillCount(layer, meshFlags) > 1)
        return SortKey(provider, has3D);

    TextureManager* textures = parent->GetHAL()->GetTextureManager();
    PrimitiveFillManager& manager = parent->GetPrimitiveFillManager();
    FillData data(Fill_VColor);
    provider->GetFillData(&data, layer, 0, meshFlags);
    Ptr<PrimitiveFill> fill(manager.CreateFill(data, gradientImage, textures, morphRatio),
                            Ptr<PrimitiveFill>::Pick);
    return SortKey(fill.GetPtr(), has3D);
}
}
}
}   // namespace f4m_1421e0960
