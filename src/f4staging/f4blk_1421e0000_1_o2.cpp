// src/f4staging/f4blk_1421e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x1421e1050
namespace f4m_1421e1050 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1421e1050();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1421e1050()
{
    return form;
}
}   // namespace f4m_1421e1050

// @f4 0x1421e1060
namespace f4m_1421e1060 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_1421e1060();
};

// FUN_1421e1060: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_1421e1060()
{
    return this->unk20;
}
}   // namespace f4m_1421e1060

// @f4 0x1421e1070
namespace f4m_1421e1070 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_1421e1070();
};

// FUN_1421e1070: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_1421e1070()
{
    return this->unk20;
}
}   // namespace f4m_1421e1070

// @f4 0x1421e1080
namespace f4m_1421e1080 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_1421e1080();
};

// FUN_1421e1080: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_1421e1080()
{
    return this->unk20;
}
}   // namespace f4m_1421e1080

// @f4 0x1421e1090
namespace f4m_1421e1090 {
uint64_t FUN_1421e1090(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x20) & 0xfffffffffffff000;
  return *(uint64_t *)
          (*(int64_t *)(value1 + 0x28) + 0x28 +
          ((int64_t)((*(uint64_t *)(argument1 + 0x20) - value1) + -0x38) / 0x38 & 0xffffffffU) * 8) &
         0xfffffffffffffffe;
}
}   // namespace f4m_1421e1090

// @f4 0x1421e10d0
namespace f4m_1421e10d0 {
uint64_t FUN_1421e10d0(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x20) & 0xfffffffffffff000;
  return *(uint64_t *)
          (*(int64_t *)(value1 + 0x28) + 0x28 +
          ((int64_t)((*(uint64_t *)(argument1 + 0x20) - value1) + -0x38) / 0x38 & 0xffffffffU) * 8) &
         0xfffffffffffffffe;
}
}   // namespace f4m_1421e10d0

// @f4 0x1421e1110
namespace f4m_1421e1110 {
uint64_t FUN_1421e1110(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x20) & 0xfffffffffffff000;
  return *(uint64_t *)
          (*(int64_t *)(value1 + 0x28) + 0x28 +
          ((int64_t)((*(uint64_t *)(argument1 + 0x20) - value1) + -0x38) / 0x38 & 0xffffffffU) * 8) &
         0xfffffffffffffffe;
}
}   // namespace f4m_1421e1110

// @f4 0x1421e1150
namespace f4m_1421e1150 {
struct TargetObject {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
};

void* FUN_1421e1150(TargetObject* self) { return self->field30; }
}   // namespace f4m_1421e1150

// @f4 0x1421e1160
namespace f4m_1421e1160 {
struct Object;

struct Object
{
    uint8_t pad0[0xd20];
    unsigned char md20; // +0xd20
};


void* FUN_1421e1160(Object* apArg1)
{
    return &apArg1->md20;
}
}   // namespace f4m_1421e1160

// @f4 0x1421e1170
namespace f4m_1421e1170 {
struct Obj_1421e1170
{
    void* f;
    void* FUN_1421e1170();
};

void* Obj_1421e1170::FUN_1421e1170()
{
    return f;
}
}   // namespace f4m_1421e1170

// @f4 0x1421e1180
namespace f4m_1421e1180 {
struct Obj_1421e1180
{
    void* f;
    void* FUN_1421e1180();
};

void* Obj_1421e1180::FUN_1421e1180()
{
    return f;
}
}   // namespace f4m_1421e1180

// @f4 0x1421e1190
namespace f4m_1421e1190 {
struct Obj_1421e1190
{
    void* f;
    void* FUN_1421e1190();
};

void* Obj_1421e1190::FUN_1421e1190()
{
    return f;
}
}   // namespace f4m_1421e1190

// @f4 0x1421e11a0
namespace f4m_1421e11a0 {
uint64_t FUN_1421e11a0(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x20);
  if (value1 == 0) {
    value1 = *(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x20);
  }
  return *(uint64_t *)
          (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x28) + 0x28 +
          ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8) &
         0xfffffffffffffffe;
}
}   // namespace f4m_1421e11a0

// @f4 0x1421e11f0
namespace f4m_1421e11f0 {
// src: PC_PDB_2019 0x1421e11f0
// SortKey::GetType: read the interface pointer stored at offset 0 of the key,
// then return the 32-bit SortKeyType value kept at offset 8 of that interface.
extern "C" int FUN_1421e11f0(void* pThis)
{
    void* pImpl = *(void**)pThis;
    return *(const int*)((const char*)pImpl + 8);
}
}   // namespace f4m_1421e11f0

// @f4 0x1421e1200
namespace f4m_1421e1200 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int FUN_1421e1200()
{
    return 8;
}
}   // namespace f4m_1421e1200

// @f4 0x1421e1400
namespace f4m_1421e1400 {
namespace Scaleform {
template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template <class T>
class List {
    ListNode<T> Root;

public:
    T* GetFirst() const { return Root.pNext; }
    bool IsNull(const T* node) const { return node == static_cast<const T*>(&Root); }
};

namespace Render {
class TreeCacheNode;

enum EdgeAAMode { EdgeAA_Inherit = 0, EdgeAA_On = 4, EdgeAA_Off = 8, EdgeAA_Disable = 12 };

class ShapeMeshProvider {
    char ProviderState[0x80];
    bool HasGradientMorph;

public:
    bool GetHasGradientMorph() const { return HasGradientMorph; }
};

namespace ContextImpl {
class EntryData {
    char DataState[0xa];
    unsigned short Flags;

public:
    EdgeAAMode GetEdgeAA(EdgeAAMode inherited) const
    {
        const EdgeAAMode mode = static_cast<EdgeAAMode>(Flags & EdgeAA_Disable);
        return mode == EdgeAA_Inherit ? inherited : mode;
    }
};

struct EntryPage;
class Entry {
    char EntryState[0x38];

public:
    const EntryData* GetDisplayData() const;
    const EntryPage* GetPage() const;
    unsigned GetIndex(const EntryPage* page) const;
};

struct EntryDataPage {
    char PageState[0x28];
    uintptr_t Entries[1];

    const EntryData* GetEntry(unsigned index) const
    {
        return reinterpret_cast<const EntryData*>(Entries[index] & ~uintptr_t(1));
    }
};

struct EntryPage {
    char PageState[0x28];
    EntryDataPage* pDisplayPage;
    char PageEnd[8];
    Entry Entries[1];
};

inline const EntryPage* Entry::GetPage() const
{
    return reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
}

inline unsigned Entry::GetIndex(const EntryPage* page) const
{
    return static_cast<unsigned>(
        (reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(page->Entries)) / ptrdiff_t(sizeof(Entry)));
}

inline const EntryData* Entry::GetDisplayData() const
{
    const EntryPage* page = GetPage();
    return page->pDisplayPage->GetEntry(GetIndex(page));
}

} // namespace ContextImpl

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData : public ContextImpl::EntryData {};
};

class TreeShape : public TreeNode {
public:
    class NodeData : public TreeNode::NodeData {
        char NodeState[0x84];

    public:
        ShapeMeshProvider* pMeshProvider;
    };
};

class TreeCacheNode;
class TreeCacheRoot {
public:
    void AddToUpdate(TreeCacheNode* node, unsigned flags);
};

struct TransformArgs;
enum TransformFlags : int;

class TreeCacheNode : public ListNode<TreeCacheNode> {
public:
    virtual ~TreeCacheNode();
    virtual void HandleChanges(unsigned changes);
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short flags);
    virtual void RemoveChild(TreeCacheNode* child);
    virtual void UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args, TransformFlags flags);
    virtual void propagateMaskFlag(unsigned flags);
    virtual void propagateScale9Flag(unsigned flags);
    virtual void propagateEdgeAA(EdgeAAMode mode);

    EdgeAAMode GetEdgeAA() const { return static_cast<EdgeAAMode>(Flags & EdgeAA_Disable); }

protected:
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    void* pRenderer;
    TreeCacheNode* pParent;
    char CacheState[0x12];
    unsigned short Flags;
    char CacheEnd[0x24];

public:
    const TreeNode* GetNode() const { return pNode; }
};

class TreeCacheShapeLayer : public TreeCacheNode {
public:
    const TreeShape::NodeData* GetShapeData() const
    {
        const TreeNode* node = pNode ? pNode : pParent->GetNode();
        return static_cast<const TreeShape::NodeData*>(node->GetDisplayData());
    }
    void updateSortKey();
};

class TreeCacheShape : public TreeCacheNode {
    enum { Change_MorphRatio = 0x10, Change_EdgeAA = 0x20, Update_Matrix = 1 };
    List<TreeCacheNode> Children;

public:
    virtual void HandleChanges(unsigned changes);
};

// src: PC_PDB_2019 0x1421e1400
void TreeCacheShape::HandleChanges(unsigned changes)
{
    if (changes & Change_EdgeAA) {
        const TreeCacheNode* parent = pParent;
        const TreeNode* node = pNode;
        const ContextImpl::EntryPage* page = node->GetPage();
        const unsigned index = node->GetIndex(page);
        EdgeAAMode inherited;
        EdgeAAMode mode;
        if (parent) {
            inherited = parent->GetEdgeAA();
            if (inherited == EdgeAA_Disable) {
                mode = inherited;
                goto propagate;
            }
        } else {
            inherited = EdgeAA_On;
        }
        mode = page->pDisplayPage->GetEntry(index)->GetEdgeAA(inherited);
    propagate:
        propagateEdgeAA(mode);
    }

    if ((changes & Change_MorphRatio) && pRoot) {
        pRoot->AddToUpdate(this, Update_Matrix);
        for (TreeCacheNode* child = Children.GetFirst(); !Children.IsNull(child); child = child->pNext) {
            TreeCacheShapeLayer* layer = static_cast<TreeCacheShapeLayer*>(child);
            if (layer->GetShapeData()->pMeshProvider->GetHasGradientMorph())
                layer->updateSortKey();
        }
    }
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421e1400

// @f4 0x1421e1550
namespace f4m_1421e1550 {
struct Element_1421e1550
{
    uint64_t unk00;                  
    uint16_t unk08;                  
    uint16_t value;                  
};

struct BucketArray_1421e1550
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    Element_1421e1550* first;        
};

struct PageHeader_1421e1550
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    BucketArray_1421e1550* buckets;  
};

struct OtherObject_1421e1550
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
    uint16_t unk48;                  
    uint16_t flags;                  
};

struct Object_1421e1550
{
    virtual void unk00();                    
    virtual void unk08();                    
    virtual void unk10();                    
    virtual void unk18();                    
    virtual void unk20();                    
    virtual void unk28();                    
    virtual void unk30();                    
    virtual void unk38(uint32_t value);      

    uint64_t unk08Data;                      
    uint64_t unk10Data;                      
    void* ptr18;                             
    void* ptr20;                             
    uint64_t unk28Data;                      
    OtherObject_1421e1550* other;            
};

void FUN_14235f9a0(void* target, Object_1421e1550* obj, uint32_t value);
void FUN_1421e3230(Object_1421e1550* obj);

void FUN_1421e1550(Object_1421e1550* obj, uint32_t flags)
{
    if (flags & 0x20)
    {
        OtherObject_1421e1550* other = obj->other;
        uintptr_t raw = reinterpret_cast<uintptr_t>(obj->ptr20);
        uintptr_t pageAddr = raw & ~static_cast<uintptr_t>(0xfff);
        uint64_t delta = raw - pageAddr - 0x38;
        uint32_t index = static_cast<uint32_t>(static_cast<int64_t>(delta) / 56);

        uint32_t value;
        uint32_t fallback;
        bool direct = false;

        if (other != 0)
        {
            fallback = other->flags & 0xc;
            if (fallback == 0xc)
            {
                value = fallback;
                direct = true;
            }
        }
        else
        {
            fallback = 4;
        }

        if (!direct)
        {
            PageHeader_1421e1550* page = reinterpret_cast<PageHeader_1421e1550*>(pageAddr);
            BucketArray_1421e1550* buckets = page->buckets;
            Element_1421e1550* tagged = (&buckets->first)[index];
            Element_1421e1550* element = reinterpret_cast<Element_1421e1550*>(reinterpret_cast<uintptr_t>(tagged) & ~static_cast<uintptr_t>(1));
            value = element->value & 0xc;
            if (value == 0)
                value = fallback;
        }

        obj->unk38(value);
    }

    if (flags & 0x10)
    {
        void* target = obj->ptr18;
        if (target != 0)
        {
            FUN_14235f9a0(target, obj, 1);
            FUN_1421e3230(obj);
        }
    }
}
}   // namespace f4m_1421e1550

// @f4 0x1421e1610
namespace f4m_1421e1610 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
};

void FUN_142361b40(void*);

void FUN_1421e1610(Object* apArg1)
{
    FUN_142361b40(apArg1);
    apArg1->ma0 = 1;
}
}   // namespace f4m_1421e1610

// @f4 0x1421e1690
namespace f4m_1421e1690 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421e1690()
{
    return true;
}
}   // namespace f4m_1421e1690

// @f4 0x1421e16a0
namespace f4m_1421e16a0 {
// src: PC_PDB_2019 0x1421e16a0

namespace Scaleform
{
namespace Render
{

// Moves the tree-shape mask-node flag into its "part of mask" bit.
unsigned int NF_MaskNode_MapTo_PartOfMask(unsigned int flags)
{
    return (flags & 0x20) * 2;
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace f4m_1421e16a0

// @f4 0x1421e18c0
namespace f4m_1421e18c0 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};

void FUN_14236e970(void*);

void FUN_1421e18c0(Object* apArg1)
{
    if (apArg1->mb8 != 0)
    {
        FUN_14236e970(apArg1->mb8);
    }
    apArg1->mb8 = 0;
}
}   // namespace f4m_1421e18c0

// @f4 0x1421e19b0
namespace f4m_1421e19b0 {
struct Holder_1421e19b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* ptr;
};

void FUN_14210ebf0(void* pointer);
void FUN_14210ec90(void* pointer);

void FUN_1421e19b0(Holder_1421e19b0* holder, void* pointer) {
    if (pointer != 0)
        FUN_14210ebf0(pointer);

    void* previous = holder->ptr;
    if (previous != 0)
        FUN_14210ec90(previous);

    holder->ptr = pointer;
}
}   // namespace f4m_1421e19b0

// @f4 0x1421e1a00
namespace f4m_1421e1a00 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeShape.cpp, TreeCacheShape::UpdateChildSubtree
// src: PC_PDB_2019 0x1421e1a00

namespace Scaleform { namespace Render {

typedef size_t UPInt;
typedef unsigned short UInt16;

enum { NF_Visible = 0x0001, NF_EdgeAA_Mask = 0x000C };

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
    ListNode<B> Root;
    const T* GetFirst() const { return (const T*)Root.pNext; }
    T* GetFirst() { return (T*)Root.pNext; }
    bool IsEmpty() const { return Root.pVoidNext == (const T*)(const B*)&Root; }
    bool IsNull(const T* p) const { return p == (const T*)(const B*)&Root; }
    inline static T* GetNext(T* p) { return (T*)p->pNext; }
};

struct EntryData
{
    virtual ~EntryData();
    unsigned short Type;
    unsigned short Flags;
    char pad[4];
};

struct NodeData : public EntryData
{
    char body[0x80];
};

class MeshProvider
{
public:
    virtual ~MeshProvider();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual unsigned GetLayerCount() const;
};

class RefBase { public: virtual ~RefBase(); void* RefCount; };

class ShapeMeshProvider : public RefBase, public MeshProvider
{
};

struct ShapeNodeData2 : public NodeData
{
    ShapeMeshProvider* pMeshProvider;
    float MorphRatio;
};

struct Entry { char pad[56]; };

struct SnapshotPage
{
    char hdr[0x28];
    EntryData* pData[1];
    EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};

struct EntryPage
{
    char hdr[0x28];
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[1];
};

struct EntryRef
{
    EntryPage* pPage;
    unsigned Index;
    EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }
};

struct TreeShape : public Entry
{
    typedef ShapeNodeData2 NodeData;
    const NodeData* GetDisplayData() const { return (const NodeData*)EntryRef(this).GetDisplayData(); }
};

class TreeCacheRoot;
class TreeCacheContainer;
class Renderer2DImpl;
class TreeNode;

class TreeCacheNode : public ListNode<TreeCacheNode>
{
public:
    virtual ~TreeCacheNode();
    TreeCacheRoot*  pRoot;
    TreeNode*       pNode;
    Renderer2DImpl* pRenderer2D;
    TreeCacheNode*  pParent;
    void*           Effects;
private:
    TreeCacheNode*  pMask;
public:
    UInt16          Depth;
private:
    UInt16          Flags;
public:
    unsigned        GetFlags() const { return Flags; }
    char            pad[0x70 - 0x4c];
    void FUN_142362760(const NodeData* pdata, UInt16 depth);
    void FUN_142362800(TreeCacheNode* pparent, TreeCacheNode* pinsert, TreeShape* pnode, UInt16 depth);
};

class TreeCacheContainer : public TreeCacheNode
{
public:
    List<TreeCacheNode> Children;
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
};

class TreeCacheShapeLayer : public TreeCacheNode
{
public:
    inline void UpdateCache(TreeCacheContainer* pparent, UInt16 depth);
    static TreeCacheNode* FUN_1421e0810(TreeCacheNode* pparent, ShapeMeshProvider* provider,
                                        unsigned drawLayer, unsigned flags, TreeShape* shapeNode,
                                        float morphRatio);
};

inline void TreeCacheShapeLayer::UpdateCache(TreeCacheContainer* pparent, UInt16 depth)
{
    Depth = depth;
    pRoot = pparent->pRoot;
}

class TreeCacheShape : public TreeCacheContainer
{
public:
    typedef TreeShape::NodeData NodeData;
    inline TreeShape* GetNode() const { return (TreeShape*)pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    inline float GetMorphRatio() const { return GetNodeData()->MorphRatio; }
    virtual void FUN_1421e1a00(const NodeData* pdata, UInt16 depth);
};

void TreeCacheShape::FUN_1421e1a00(const NodeData* pdata, UInt16 depth)
{
    TreeCacheNode::FUN_142362760(pdata, depth);

    ShapeMeshProvider* meshProvider = static_cast<const NodeData*>(pdata)->pMeshProvider;
    unsigned layerCount = meshProvider->GetLayerCount();
    unsigned drawLayer  = 0;

    if (Children.IsEmpty())
    {
        TreeCacheNode* pnewInsert = Children.GetFirst()->pPrev;

        for (drawLayer = 0; drawLayer < layerCount; ++drawLayer)
        {
            unsigned flags = (GetFlags() & NF_EdgeAA_Mask) | NF_Visible;
            TreeCacheNode* cache =
                TreeCacheShapeLayer::FUN_1421e0810(this, meshProvider, drawLayer, flags, 0, GetMorphRatio());
            if (cache)
            {
                cache->FUN_142362800(this, pnewInsert, 0, depth);
                pnewInsert = cache;
            }
        }
    }
    else
    {
        TreeCacheNode* p = Children.GetFirst();
        while (!Children.IsNull(p))
        {
            ((TreeCacheShapeLayer*)p)->UpdateCache(this, depth);
            p = p->pNext;
        }
    }
}

}}
}   // namespace f4m_1421e1a00

// @f4 0x1421e1b70
namespace f4m_1421e1b70 {
namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x1421cb880
class State;
enum StateType
{
    State_Scale9 = 2 // src: reasoned from the inherited scale-nine flag
};

class StateBag
{
public:
    const State* GetState(StateType type) const;
};

// src: PC_PDB_2019 0x1421e1b70
class ContextImpl
{
public:
    class EntryData
    {
    public:
        virtual ~EntryData();

        uint16_t Unknown08;
        uint16_t Flags; // src: reasoned from the node data flag test
        uint32_t Unknown0C;
    };
};

template <class T>
class Matrix3x4
{
public:
    T M[3][4]; // src: reasoned from the matrix dimensions
};

// src: PC_PDB_2019 0x1421e1b70
class TreeNode
{
public:
    class NodeData : public ContextImpl::EntryData
    {
    public:
        Matrix3x4<float> M34;
        StateBag States;
    };
};

// src: PC_PDB_2019 0x1423658c0
class TreeCacheNode
{
public:
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short depth);
    void updateMaskCache(const TreeNode::NodeData* data, unsigned short depth, bool updateParent);

    // Unknown fields are named by their offsets pending layout identification.
    uint64_t Unknown08;
    uint64_t Unknown10;
    uint64_t Unknown18;
    uint64_t Unknown20;
    uint64_t Unknown28;
    TreeCacheNode* pParent; // src: reasoned from inheritance of the cached flags
    uint64_t Unknown38;
    uint64_t Unknown40;
    uint16_t Unknown48;
    uint16_t Flags; // src: reasoned from the sort key update
};

// src: PC_PDB_2019 0x1421e1b70
class TreeCacheMeshBase : public TreeCacheNode
{};

class TreeCacheShapeLayer : public TreeCacheMeshBase
{
public:
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short depth);
    void updateSortKey(); // src: PC_PDB_2019 0x1421e3040
};

// src: reasoned from mask, scale-nine and transform propagation
enum
{
    NF_MaskNode = 0x20,
    NF_PartOfMask = 0x40,
    NF_PartOfScale9 = 0x80,
    NF_Is3D = 0x200
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421e1b70
void Scaleform::Render::TreeCacheShapeLayer::UpdateChildSubtree(const TreeNode::NodeData* data,
                                                              unsigned short depth)
{
    TreeCacheNode* parent = pParent;
    unsigned int flags = Flags;
    unsigned int inheritedFlags = parent->Flags;
    inheritedFlags |= (flags & NF_MaskNode) << 1;
    inheritedFlags &= NF_PartOfMask | NF_PartOfScale9;
    inheritedFlags |= flags & ~NF_PartOfMask;

    if (data)
    {
        if (data->States.GetState(State_Scale9))
            inheritedFlags |= NF_PartOfScale9;
        const uint8_t transformFlags = static_cast<uint8_t>(data->Flags >> 9);
        if (transformFlags & 1)
            inheritedFlags |= NF_Is3D;
    }

    if (inheritedFlags != Flags)
    {
        Flags = static_cast<unsigned short>(inheritedFlags);
        updateSortKey();
    }

    if (data)
        updateMaskCache(data, depth, true);
}
}   // namespace f4m_1421e1b70
