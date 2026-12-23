// src/f4staging/f4blk_142360000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142362020
namespace f4m_142362020 {
struct Node_142362020
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(int arg);
    virtual void unk30(int arg);

    Node_142362020* prev;        
    Node_142362020* next;        
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    Node_142362020* owner;       
    uint64_t unk38;
    uint64_t unk40;
    uint16_t unk48;
    uint16_t flags;              
};

void FUN_142362020(Node_142362020* node)
{
    Node_142362020* prev = node->prev;
    if (prev != 0)
    {
        prev->next = node->next;
        node->next->prev = node->prev;
        node->prev = (Node_142362020*)-1;
        node->next = (Node_142362020*)-1;
    }
    else
    {
        Node_142362020* owner = node->owner;
        if (owner != 0)
        {
            owner->unk40 = 0;
            owner->flags &= 0xffef;
            node->flags &= 0xffdf;
        }
    }

    node->prev = 0;
    node->next = 0;
    node->owner = 0;
    node->unk48 = 0;

    if (node->flags & 0x40)
        node->unk28(0);
    if (node->flags & 0x80)
        node->unk30(0);

    node->unk18();
}
}   // namespace f4m_142362020

// @f4 0x142362130
namespace f4m_142362130 {
// src: PC_PDB_2019 0x142362130 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_1421cb880(uint8_t*, int32_t);

void FUN_142362130(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* r0;
    uint8_t* r1;
    if (((uint64_t)a2 != (uint64_t)0)) {
        *(uint64_t*)(self + 0x40) = *(uint64_t*)(a2 + 0x40);
        *(uint64_t*)(self + 0x48) = *(uint64_t*)(a2 + 0x48);
        *(uint8_t*)(self + 0x90) = (uint8_t)*(uint8_t*)(a2 + 0x90);
        *(uint32_t*)(self + 0x50) = *(uint32_t*)(a2 + 0x50);
        *(uint32_t*)(self + 0x54) = *(uint32_t*)(a2 + 0x54);
        *(uint32_t*)(self + 0x58) = *(uint32_t*)(a2 + 0x58);
        *(uint32_t*)(self + 0x5c) = *(uint32_t*)(a2 + 0x5c);
        *(uint32_t*)(self + 0x60) = *(uint32_t*)(a2 + 0x60);
        *(uint32_t*)(self + 0x64) = *(uint32_t*)(a2 + 0x64);
        *(uint32_t*)(self + 0x68) = *(uint32_t*)(a2 + 0x68);
        *(uint32_t*)(self + 0x6c) = *(uint32_t*)(a2 + 0x6c);
        *(uint32_t*)(self + 0x70) = *(uint32_t*)(a2 + 0x70);
        *(uint32_t*)(self + 0x74) = *(uint32_t*)(a2 + 0x74);
        *(uint32_t*)(self + 0x78) = *(uint32_t*)(a2 + 0x78);
        *(uint32_t*)(self + 0x7c) = *(uint32_t*)(a2 + 0x7c);
        *(uint32_t*)(self + 0x80) = *(uint32_t*)(a2 + 0x80);
        *(uint32_t*)(self + 0x84) = *(uint32_t*)(a2 + 0x84);
        *(uint32_t*)(self + 0x88) = *(uint32_t*)(a2 + 0x88);
        *(uint32_t*)(self + 0x8c) = *(uint32_t*)(a2 + 0x8c);
    }
    if (((uint64_t)a1 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xb) & (uint8_t)0x1) != (uint8_t)0x0)) {
            r0 = FUN_1421cb880((a1 + 0x40), (int32_t)(0 + 5));
            v0 = r0;
            v1 = r0;
        } else {
            v0 = (uint8_t*)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xb);
            v1 = 0;
        }
        if (((uint8_t)((uint8_t)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xc) & (uint8_t)0x1) != (uint8_t)0x0)) {
            r1 = FUN_1421cb880((a1 + 0x40), 6);
            v2 = r1;
            v3 = r1;
        } else {
            v2 = (uint8_t*)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xc);
            v3 = 0;
        }
        if (((uint64_t)v1 != (uint64_t)0)) {
            *(uint64_t*)(self + 0x40) = (uint64_t)v1;
            *(uint8_t*)(self + 0x90) = (uint8_t)0x1;
            v4 = v1;
        } else {
            v4 = 0;
        }
        if (((uint64_t)v3 != (uint64_t)0)) {
            *(uint64_t*)(self + 0x48) = (uint64_t)v3;
            *(uint8_t*)(self + 0x90) = (uint8_t)0x1;
            v5 = v3;
        } else {
            v5 = 0;
        }
        v6 = a1;
    } else {
        v6 = 0;
    }
}
}   // namespace f4m_142362130

// @f4 0x1423622b0
namespace f4m_1423622b0 {
extern "C" float floorf(float x);
extern "C" float ceilf(float x);


struct Rect_1423622b0
{
    void FUN_1423622b0(float amount);

    float minX;     // 0x00
    float minY;     // 0x04
    float maxX;     // 0x08
    float maxY;     // 0x0c
};

// Grows the rectangle outward by amount scaled by a constant, snapping to whole units.
void Rect_1423622b0::FUN_1423622b0(float amount)
{
    float grow = amount * 20.0f;
    minX = floorf(minX - grow);
    minY = floorf(minY - grow);
    maxX = ceilf(grow + maxX);
    maxY = ceilf(grow + maxY);
}
}   // namespace f4m_1423622b0

// @f4 0x142362450
namespace f4m_142362450 {
namespace Scaleform {
namespace Render {

class CacheEffect;
class TreeCacheNode;

class BundleEntry;

class BundleEntryRange {
public:
    BundleEntryRange() : pFirst(0), pLast(0), Length(0) {}
    explicit BundleEntryRange(uint32_t length) : pFirst(0), pLast(0), Length(length) {}

    uint32_t GetLength() const { return Length & 0x7FFFFFFF; }

    BundleEntry* pFirst;
    BundleEntry* pLast;
    uint32_t Length;
};

class CacheEffectChain {
public:
    void UpdateBundleChain(BundleEntryRange* chain, BundleEntryRange* maskChain)
    {
        if (pEffect) {
            updateBundleChain(pEffect, chain, maskChain);
        }
    }

    CacheEffect* pEffect;

private:
    void updateBundleChain(CacheEffect* effect, BundleEntryRange* chain, BundleEntryRange* maskChain);
};

class TreeCacheRoot {
public:
    void AddToDepthUpdate(TreeCacheNode* node, uint32_t depthFlag);
};

class TreeCacheNode {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void GetPatternChain(BundleEntryRange* range, uint32_t context);
    virtual bool IsPatternChainNode();

    void AddParentToDepthUpdate()
    {
        if (pRoot && pParent) {
            pRoot->AddToDepthUpdate(pParent, 0x1000000);
        }
    }

    char pad08[0x18 - 0x08];
    TreeCacheRoot* pRoot;
    char pad20[0x30 - 0x20];
    TreeCacheNode* pParent;
    CacheEffectChain Effects;
    TreeCacheNode* pMask;
    char pad48[0x4A - 0x48];
    uint16_t Flags;
    uint32_t UpdateFlags;
    char pad50[0x70 - 0x50];
};

class TreeCacheContainer : public TreeCacheNode {
public:
    virtual void UpdateBundlePattern(uint32_t flags);
    void BuildChildPattern(BundleEntryRange* pattern, uint32_t flags);

    char Children[0x10];
    BundleEntryRange CachedChildPattern;
};

// src: PC_PDB_2019 0x142362450
void TreeCacheContainer::UpdateBundlePattern(uint32_t flags)
{
    if (!IsPatternChainNode()) {
        return;
    }

    BundleEntryRange pattern(0x80000000);
    BuildChildPattern(&pattern, flags);
    BundleEntryRange current;
    {
        uint64_t* src = reinterpret_cast<uint64_t*>(&pattern);
        uint64_t* dst = reinterpret_cast<uint64_t*>(&current);
        dst[2] = src[2];
        dst[1] = src[1];
        dst[0] = src[0];
    }

    if (Effects.pEffect && current.pFirst) {
        BundleEntryRange chain = current;
        if (pMask) {
            BundleEntryRange maskChain;
            pMask->GetPatternChain(&maskChain, 0);
            Effects.UpdateBundleChain(&chain, &maskChain);
        } else {
            Effects.UpdateBundleChain(&chain, 0);
        }
    }

    if ((Flags & 3) == 1 || (Flags & 0x40)) {
        if (CachedChildPattern.GetLength() > 8 && pattern.GetLength() > 8 &&
            CachedChildPattern.pFirst == current.pFirst && CachedChildPattern.pLast == current.pLast) {
            if (CachedChildPattern.GetLength() != pattern.GetLength()) {
                if (pParent && pParent->IsPatternChainNode() && !(pParent->UpdateFlags & 0x3000000)) {
                    AddParentToDepthUpdate();
                }
            }
        } else {
            AddParentToDepthUpdate();
        }
    }

    CachedChildPattern = current;
}

}
}
}   // namespace f4m_142362450

// @f4 0x1423625f0
namespace f4m_1423625f0 {
struct Selection_1423625f0
{
    uint64_t first;
    uint64_t second;
    uint32_t count;

    Selection_1423625f0() throw() : first(0), second(0), count(0) {}
};

struct Options_1423625f0
{
    void* source;       // 0x00
    void* target;       // 0x08
    uint32_t mode;      // 0x10

    explicit Options_1423625f0(void* p) throw() { mode = 1; target = p; source = p; }
};

class Handler_1423625f0;

class Target_1423625f0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void Collect(Selection_1423625f0* out, int flags);   // 0x50
};

struct Owner_1423625f0
{
    char pad00[0x38];
    Handler_1423625f0* handler;     // 0x38
    Target_1423625f0* target;       // 0x40
    char pad48[0x28];
    char optionsSource[8];          // 0x70

    void FUN_1423625f0();
};

void FUN_142450b90(Handler_1423625f0** self, Handler_1423625f0* handler, Options_1423625f0* options, Selection_1423625f0* selection) throw();

void Owner_1423625f0::FUN_1423625f0()
{
    if (target && handler)
    {
        Options_1423625f0 options(optionsSource);
        Selection_1423625f0 selection;
        target->Collect(&selection, 0);
        if (handler)
            FUN_142450b90(&handler, handler, &options, &selection);
    }
}
}   // namespace f4m_1423625f0

// @f4 0x142362670
namespace f4m_142362670 {
// Does nothing (an empty override or callback).
void FUN_142362670()
{
}
}   // namespace f4m_142362670

// @f4 0x142362680
namespace f4m_142362680 {
namespace Scaleform {
namespace Render {
class TreeCacheContainer;
class TreeCacheNode;
class TreeNodeArray;
namespace TreeNode {
class NodeData;
}
}
}
namespace Scaleform {
namespace Render {
class TreeCacheContainer {
public:
    virtual void UpdateChildSubtree(Scaleform::Render::TreeNode::NodeData const * pdata, unsigned short depth);
};
class TreeCacheNode {
public:
    virtual void UpdateChildSubtree(Scaleform::Render::TreeNode::NodeData const *, unsigned short);
};
class TreeNodeArray {
public:
    unsigned __int64 GetSize() const;
};
}
}

// src: PC_PDB_2019 0x142362680
void Scaleform::Render::TreeCacheContainer::UpdateChildSubtree(Scaleform::Render::TreeNode::NodeData const * pdata, unsigned short depth)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pdata;
    uint64_t v1;
    uint64_t _Var2;
    uint8_t *v3;
    uint64_t v4;
    int64_t *v5;
    uint8_t *this_00;
    uint64_t v6;

    ((Scaleform::Render::TreeCacheNode *)((uint8_t *)self))->Scaleform::Render::TreeCacheNode::UpdateChildSubtree((Scaleform::Render::TreeNode::NodeData const *)(a1), depth);
    this_00 = (uint8_t *)(a1 + 0x90);
    v4 = *(uint64_t *)(*(int64_t *)(self + 0x78) + 8);
    v6 = 0;
    _Var2 = ((Scaleform::Render::TreeNodeArray *)(this_00))->GetSize();
    if (_Var2 != 0) {
        do {
            v3 = this_00;
            v1 = *(uint64_t *)((((uint8_t)*this_00 & 1) != 0 ? (uint8_t *)((*(uint64_t *)this_00 & 0xfffffffffffffffe) + 0x10) : v3) + v6 * 8);
            v5 = (int64_t *)(*(uint64_t *)(*(int64_t *)((v1 & 0xfffffffffffff000) + 0x28) + 0x28 + ((int64_t)((v1 - (v1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8) & 0xfffffffffffffffe);
            v4 = (*(uint64_t (**)(int64_t *, uint8_t *, uint64_t, uint64_t, uint16_t))(*v5 + 0x30))(v5,self,v4,v1,depth);
            v6 = v6 + 1;
            _Var2 = ((Scaleform::Render::TreeNodeArray *)(this_00))->GetSize();
        } while (v6 < _Var2);
    }
    return;
}
}   // namespace f4m_142362680

// @f4 0x142362760
namespace f4m_142362760 {
namespace Scaleform { namespace Render {

class State;
enum StateType { State_None };

class StateBag
{
public:
    const State* GetState(StateType type) const;
};

class TreeNode
{
public:
    class NodeData
    {
    public:
        uint8_t pad00[0x0a];
        uint16_t Flags;          // 0x0a
        uint8_t pad0c[0x34];
        StateBag States;         // 0x40
    };
};

class TreeCacheNode
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short depth);
    void updateMaskCache(const TreeNode::NodeData* data, unsigned short depth, bool);

    uint8_t pad08[0x28];
    TreeCacheNode* pParent;      // 0x30
    uint8_t pad38[0x10];
    uint16_t Depth;              // 0x48
    uint16_t Flags;              // 0x4a
};

// src: PC_PDB_2019 0x142362760
void TreeCacheNode::UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short depth)
{
    unsigned old = Flags;
    unsigned flags = old ^ (((old << 1) ^ old) & 0x40);
    if (data->States.GetState((StateType)2))
        flags |= 0x80;
    if (pParent)
        flags |= pParent->Flags & 0xc0;
    if ((bool)((data->Flags >> 9) & 1))
        flags |= 0x200;
    Flags = (uint16_t)flags;
    updateMaskCache(data, depth, true);
}

}}
}   // namespace f4m_142362760

// @f4 0x142362800
namespace f4m_142362800 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheNode::UpdateInsertIntoParent
// src: PC_PDB_2019 0x142362800

namespace Scaleform {

typedef unsigned short UInt16;

template<class T> class ListNode
{
public:
    T* pPrev;
    T* pNext;

    void InsertNodeAfter(T* p)
    {
        p->pPrev          = pNext->pPrev;
        p->pNext          = pNext;
        pNext->pPrev      = p;
        pNext             = p;
    }
};

namespace Render {

enum StateType { State_Scale9 = 2 };

enum NodeFlags
{
    NF_MaskNode         = 0x0020,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_EdgeAA_Mask      = 0x000C
};

enum TreeUpdateFlags
{
    Update_InList           = 0x80000000,
    Update_Pattern          = 0x01000000
};

enum EdgeAAMode { EdgeAA_Inherit = 0 };

class State { };
class Scale9State : public State
{
public:
    static StateType GetType_Static() { return State_Scale9; }
};

class StateBag
{
public:
    const State* FUN_1421cb880(StateType type) const;
    template<class S>
    const S*     GetState() const
    {
        return static_cast<const S*>(FUN_1421cb880(S::GetType_Static()));
    }
    void* pData;
};

class TreeNode
{
public:
    class NodeData
    {
    public:
        char      pad0[0xa];
        UInt16    Flags;
        char      pad1[0x40 - 0xc];
        StateBag  States;

        bool IsMaskNode() const { return (Flags & NF_MaskNode) != 0; }
        template<class S>
        const S* GetState() const { return States.GetState<S>(); }
    };
};

class TreeCacheNode;

class TreeCacheRoot
{
public:
    char           pad[0xb8];
    TreeCacheNode* pUpdateList;

    void AddToUpdate(TreeCacheNode* pnode, unsigned flags);
};

class CacheEffectChain { public: void* p; };

class TreeCacheNode : public ListNode<TreeCacheNode>
{
public:
    TreeCacheRoot*          pRoot;
    void*                   pNode;
    void*                   pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    unsigned                UpdateFlags;
    TreeCacheNode*          pNextUpdate;

    unsigned    GetFlags() const { return Flags; }
    void        SetFlags(unsigned flags) { Flags = (UInt16) flags; }

    TreeCacheNode* GetMask() const { return pMask; }
    void        SetMask(TreeCacheNode* pmask)
    {
        pMask = pmask;
        SetFlags(GetFlags()|0x10);
    }
    void           SetParent(TreeCacheNode* p)  { pParent = p; }
    TreeCacheNode* GetParent() const            { return pParent; }

    virtual ~TreeCacheNode();
    virtual void    HandleChanges(unsigned changeBits) = 0;
    virtual void    UpdateChildSubtree(const TreeNode::NodeData*, UInt16 depth);
    virtual void    HandleRemoveNode();
    virtual void    UpdateTransform();
    virtual void    propagateMaskFlag(unsigned partOfMask);
    virtual void    propagateScale9Flag(unsigned partOfScale9);
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
    virtual void    propagate3DFlag(unsigned parent3D);
    virtual void    UpdateBundlePattern(unsigned flags);
    virtual bool    GetPatternChain();
    virtual bool    IsPatternChainValid() const;

    void FUN_142362020();
    void UpdateInsertIntoParent(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                const TreeNode::NodeData* nodeData, UInt16 depth);
};

inline void TreeCacheRoot::AddToUpdate(TreeCacheNode* pnode, unsigned flags)
{
    if (!(pnode->UpdateFlags & Update_InList))
    {
        pnode->pNextUpdate = pUpdateList;
        pUpdateList = pnode;
        flags |= Update_InList;
    }
    pnode->UpdateFlags |= flags;
}

void TreeCacheNode::UpdateInsertIntoParent(TreeCacheNode* pparent,
                                           TreeCacheNode* pinsert,
                                           const TreeNode::NodeData* nodeData,
                                           UInt16 depth)
{
    TreeCacheNode* oldParent = GetParent();
    if ((oldParent != pparent) ||
        (pinsert && pparent->GetMask() == this) ||
        (!pinsert && pparent->GetMask() != this))
    {
        if (oldParent)
        {
            FUN_142362020();
            if (oldParent->pRoot && oldParent->IsPatternChainValid())
                oldParent->pRoot->AddToUpdate(oldParent, Update_Pattern);
        }

        if (pinsert)
            pinsert->InsertNodeAfter(this);
        if (nodeData)
        {
            if (nodeData->IsMaskNode())
            {
                if (pparent->GetMask() && (pparent->GetMask() != this))
                    pparent->GetMask()->FUN_142362020();
                pparent->SetMask(this);
                SetFlags(GetFlags()|NF_MaskNode);
                propagateMaskFlag(NF_PartOfMask);
            }

            unsigned s9flag = pparent->GetFlags() & NF_PartOfScale9;
            if (nodeData->GetState<Scale9State>())
                s9flag |= NF_PartOfScale9;
            propagateScale9Flag(s9flag);

            propagateEdgeAA((EdgeAAMode)(pparent->GetFlags() & NF_EdgeAA_Mask));
        }
        SetParent(pparent);
    }

    Depth = depth;
    pRoot = pparent->pRoot;

    UpdateChildSubtree(nodeData, depth + 1);
}

}}
}   // namespace f4m_142362800
