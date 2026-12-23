// src/f4staging/f4blk_1410d0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x1410d9180
namespace f4m_1410d9180 {
extern "C" {
bool FUN_141b10ff0(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b112d0(void* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11360(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b119a0(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool FUN_141b11a60(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void FUN_141b11be0(void* alloc);
void FUN_141b10fc0(void* base);
void FUN_140021bd0(void* ptr);
}

extern "C" void FUN_1410d74c0(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void FUN_1410d77d0(void* arr, uint32_t startIndex, uint32_t count);

class HeapAlloc_1410d9180 : public BSTArrayHeapAllocator {
public:
    void* GetData() { return data; }
    uint32_t GetCapacity() const { return capacity; }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return FUN_141b10ff0(this, count, itemSize);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return FUN_141b11070(this, minCount, frontCount, shiftCount, backCount, itemSize);
    }
};


struct BSIntrusiveObj_1410d9180 {
    virtual ~BSIntrusiveObj_1410d9180();
    volatile long refCount;
};
struct BSSmartPtr_1410d9180 {
    BSIntrusiveObj_1410d9180* ptr;
    BSSmartPtr_1410d9180() : ptr(0) {}
    ~BSSmartPtr_1410d9180() {
        BSIntrusiveObj_1410d9180* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct Elem_1410d9180 {
    uint8_t unk00[0x10];
    BSSmartPtr_1410d9180 ptr10;
    uint8_t unk18[0x28];
    BSSmartPtr_1410d9180 ptr40;
    uint8_t unk48[0x20];
};

class BSTArraySetSize_1410d9180 : public HeapAlloc_1410d9180, public BSTArrayBase {
public:

    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x1410d9180
bool BSTArraySetSize_1410d9180::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            Elem_1410d9180* p = static_cast<Elem_1410d9180*>(GetData());
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem_1410d9180();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem_1410d9180));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem_1410d9180));
        }
        if (ok) {
            FUN_1410d74c0(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_1410d77d0(this, newSize, size - newSize);
    } else {
        FUN_1410d74c0(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_1410d9180

// @f4 0x1410d92a0
namespace f4m_1410d92a0 {
extern "C" {
bool FUN_141b10ff0(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b112d0(void* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11360(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b119a0(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool FUN_141b11a60(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void FUN_141b11be0(void* alloc);
void FUN_141b10fc0(void* base);
void FUN_140021bd0(void* ptr);
}

extern "C" void FUN_1410d75b0(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void FUN_1410d7840(void* arr, uint32_t startIndex, uint32_t count);

class HeapAlloc_1410d92a0 : public BSTArrayHeapAllocator {
public:
    void* GetData() { return data; }
    uint32_t GetCapacity() const { return capacity; }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return FUN_141b10ff0(this, count, itemSize);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return FUN_141b11070(this, minCount, frontCount, shiftCount, backCount, itemSize);
    }
};


struct BSIntrusiveObj_1410d92a0 {
    virtual ~BSIntrusiveObj_1410d92a0();
    volatile long refCount;
};
struct BSSmartPtr_1410d92a0 {
    BSIntrusiveObj_1410d92a0* ptr;
    BSSmartPtr_1410d92a0() : ptr(0) {}
    ~BSSmartPtr_1410d92a0() {
        BSIntrusiveObj_1410d92a0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct Elem_1410d92a0 {
    uint8_t unk00[0x10];
    BSSmartPtr_1410d92a0 ptr10;
    uint8_t unk18[0x28];
    BSSmartPtr_1410d92a0 ptr40;
    uint8_t unk48[0x20];
};

class BSTArraySetSize_1410d92a0 : public HeapAlloc_1410d92a0, public BSTArrayBase {
public:

    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x1410d92a0
bool BSTArraySetSize_1410d92a0::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            Elem_1410d92a0* p = static_cast<Elem_1410d92a0*>(GetData());
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem_1410d92a0();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem_1410d92a0));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem_1410d92a0));
        }
        if (ok) {
            FUN_1410d75b0(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_1410d7840(this, newSize, size - newSize);
    } else {
        FUN_1410d75b0(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_1410d92a0

// @f4 0x1410d9b30
namespace f4m_1410d9b30 {
// CombatBehaviorTreeActionEquipmentSelector, virtual function slot 0: builds the equipment selection behavior tree.
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    BSFixedString& FUN_141b41fc0(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

class CombatInventoryItem {
public:
    enum TYPE {
        kTypeNone = 0,
        kTypeMelee = 1,
        kTypeRanged = 2,
        kTypeShield = 3,
        kTypeMagic = 4,
        kTypeStaff = 6,
        kTypePotion = 7,
        kTypeScroll = 8
    };
};
enum COMBAT_WEAPON_TYPE {
    kWeaponBow = 1,
    kWeaponGun = 2,
    kWeaponGrenade = 3,
    kWeaponThrown = 4
};
template <class T> class NiPointer;

class CombatBehaviorEquipContext {
public:
    bool FUN_141106120();
    bool FUN_141105ff0();
    bool DAT_1411060e0() const;
    CombatInventoryItem::TYPE FUN_141106180() const;
    const NiPointer<CombatInventoryItem>& FUN_14088d8b0() const;
};
COMBAT_WEAPON_TYPE FUN_1410d99e0(const CombatInventoryItem* item);

// Names of two linked trees (short texts the checker cannot bind by content).
extern "C" const char DAT_142c6be74[];
extern "C" const char DAT_142c53014[];

class CombatBehaviorTreeNode_FUN_1410cb900;
void FUN_1410cb9e0(CombatBehaviorTreeNode_FUN_1410cb900* parent, CombatBehaviorTreeNode_FUN_1410cb900* child) throw();

// The base tree node; its constructor is the function at 0x1410cb900.
class CombatBehaviorTreeNode_FUN_1410cb900 {
public:
    CombatBehaviorTreeNode_FUN_1410cb900() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    BSFixedString name;
    CombatBehaviorTreeNode_FUN_1410cb900* parent;
    CombatBehaviorTreeNode_FUN_1410cb900** children;
    uint32_t childCount;
    uint32_t childCapacity;
};
typedef CombatBehaviorTreeNode_FUN_1410cb900 TreeNode;

class CombatBehaviorTree {};

class CombatBehaviorPause;
class CombatBehaviorSequence;
class CombatBehaviorEquipObject;
class CombatBehaviorEquipSpell;
class CombatBehaviorEquipRangedWeapon;
class CombatBehaviorRepeat;
class CombatBehaviorDynamicConditionalNode;
class ValueChildSelector;
template <class S> class CombatBehaviorChildSelector;
struct OpNot;

template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(F f, const A& a) : func(f), arg(a) {}
    F func;
    A arg;
};
template <class E, class O>
class CombatBehaviorUnaryExpression : public E {
public:
    CombatBehaviorUnaryExpression(const E& e) : E(e) {}
};
template <class E>
class CombatBehaviorExpression : public E {
public:
    CombatBehaviorExpression(const E& e) : E(e) {}
};

template <class T>
class CombatBehaviorTreeNodeObject : public TreeNode {
public:
    CombatBehaviorTreeNodeObject() {}
    virtual void Unk00();
};
template <class E>
class CombatBehaviorTreeNodeEvaluateFunction : public TreeNode {
public:
    CombatBehaviorTreeNodeEvaluateFunction(const E& e) : expr(e) {}
    virtual void Unk00();
    E expr;
};
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};
template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, E e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
};
template <class E>
class CombatBehaviorTreeConditionalNode : public TreeNode {
public:
    CombatBehaviorTreeConditionalNode(const E& e, bool f) : expr(e), flag(f) {}
    virtual void Unk00();
    E expr;
    bool flag;
};

void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
// Its constructor is the function at 0x1410c95a0.
class TreeBuilder_FUN_1410c95a0 {
public:
    TreeBuilder_FUN_1410c95a0(const char* name, TreeNode* node) throw();
    ~TreeBuilder_FUN_1410c95a0() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
    TreeBuilder_FUN_1410c95a0& FUN_1410c9430(const TreeBuilder_FUN_1410c95a0& sibling) throw();
    TreeBuilder_FUN_1410c95a0& FUN_1410c94c0(const TreeBuilder_FUN_1410c95a0& children) throw();
    TreeNode* FUN_1410c94f0() throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
typedef TreeBuilder_FUN_1410c95a0 TreeBuilder;
void FUN_1410c96b0(CombatBehaviorTree* tree, TreeNode* root) throw();

// Makes a node that links to the tree with the given name.
TreeNode* FUN_1410c95f0(const char* name) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

template <class E>
inline TreeNode* CreateEvaluate(const E& e) {
    return new CombatBehaviorTreeNodeEvaluateFunction<E>(e);
}

template <class T, class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.FUN_141b41fc0(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class T, class E>
inline TreeBuilder CreateConditional(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ConditionalNode - %s", name);
    node->name.FUN_141b41fc0(BSFixedString(buffer));
    FUN_1410cb9e0(node, child);
    return TreeBuilder(name, child);
}

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()> ContextFunc;
typedef CombatBehaviorExpression<ContextFunc> ContextTest;
typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const> ContextConstFunc;
typedef CombatBehaviorExpression<ContextConstFunc> ContextConstTest;
typedef CombatBehaviorUnaryExpression<ContextFunc, OpNot> ContextNotFunc;
typedef CombatBehaviorExpression<ContextNotFunc> ContextNot;
typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const> ItemTypeFunc;
typedef CombatBehaviorExpression<ItemTypeFunc> ItemType;
typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> ItemFunc;
typedef CombatBehaviorExpression<ItemFunc> Item;
typedef CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), Item> WeaponTypeFunc;
typedef CombatBehaviorExpression<WeaponTypeFunc> WeaponType;
typedef CombatBehaviorChildSelector<ValueChildSelector> ValueSelector;
typedef CombatInventoryItem::TYPE ItemKind;

inline Item ContextItem(const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*func)() const) {
    return ItemFunc(func);
}

template <class F, class A>
inline CombatBehaviorExpression<CombatBehaviorFunc1<F, A> > ItemValue(F func, const A& arg) {
    return CombatBehaviorFunc1<F, A>(func, arg);
}

void FUN_1410d9b30(CombatBehaviorTree* tree) {
    FUN_1410c96b0(tree,
        TreeBuilder("Action Equipment Selector Repeat", CreateObject<CombatBehaviorRepeat>()).FUN_1410c94c0(
            CreateValueNode<CombatBehaviorDynamicConditionalNode, unsigned int, ContextNot>("!Action Equipment Dynamic Conditional Node", ContextNotFunc(ContextFunc(&CombatBehaviorEquipContext::FUN_141105ff0)), CreateObject<CombatBehaviorDynamicConditionalNode>()).FUN_1410c94c0(
                TreeBuilder("Action Equipment Selector Repeat", CreateObject<CombatBehaviorRepeat>()).FUN_1410c94c0(
                    CreateConditional<CombatBehaviorSequence, ContextConstTest>("Check Equip", ContextConstFunc(&CombatBehaviorEquipContext::DAT_1411060e0), false, CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                        CreateValueNode<ValueSelector, unsigned int, ItemType>("Action Equipment Selector", ItemTypeFunc(&CombatBehaviorEquipContext::FUN_141106180), CreateObject<ValueSelector>()).FUN_1410c94c0(
                            CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Melee Sequence", CombatInventoryItem::kTypeMelee, CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                                TreeBuilder("Equip Weapon", CreateObject<CombatBehaviorEquipObject>()).FUN_1410c9430(
                                    TreeBuilder("Melee Link", FUN_1410c95f0("Melee"))))
                            .FUN_1410c9430(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Ranged Sequence", CombatInventoryItem::kTypeRanged, CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                                    TreeBuilder("Equip Ranged Weapon", CreateObject<CombatBehaviorEquipRangedWeapon>()).FUN_1410c9430(
                                        CreateValueNode<ValueSelector, unsigned int, WeaponType>("Ranged Weapon Selector", ItemValue(FUN_1410d99e0, ContextItem(&CombatBehaviorEquipContext::FUN_14088d8b0)), CreateObject<ValueSelector>()).FUN_1410c94c0(
                                            CreateValueNode<TreeNode, unsigned int, COMBAT_WEAPON_TYPE>("Gun Link", kWeaponGun, FUN_1410c95f0(DAT_142c53014)).FUN_1410c9430(
                                                CreateValueNode<TreeNode, unsigned int, COMBAT_WEAPON_TYPE>("Grenade Link", kWeaponGrenade, FUN_1410c95f0("Grenade"))).FUN_1410c9430(
                                                CreateValueNode<TreeNode, unsigned int, COMBAT_WEAPON_TYPE>("Thrown Link", kWeaponThrown, FUN_1410c95f0("Throw"))).FUN_1410c9430(
                                                CreateValueNode<TreeNode, unsigned int, COMBAT_WEAPON_TYPE>("Bow Link", kWeaponBow, FUN_1410c95f0(DAT_142c6be74)))))))
                            .FUN_1410c9430(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Shield Sequence", CombatInventoryItem::kTypeShield, CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                                    TreeBuilder("Equip Shield", CreateObject<CombatBehaviorEquipObject>()).FUN_1410c9430(
                                        TreeBuilder("Block Link", FUN_1410c95f0("Block")))))
                            .FUN_1410c9430(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Magic Sequence", CombatInventoryItem::kTypeMagic, CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                                    TreeBuilder("Equip Magic", CreateObject<CombatBehaviorEquipSpell>()).FUN_1410c9430(
                                        TreeBuilder("Magic Link", FUN_1410c95f0("Magic")))))
                            .FUN_1410c9430(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Potion Sequence", CombatInventoryItem::kTypePotion, CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                                    TreeBuilder("Equip Potion", CreateEvaluate<ContextTest>(ContextFunc(&CombatBehaviorEquipContext::FUN_141106120))).FUN_1410c9430(
                                        TreeBuilder("Potion Link", FUN_1410c95f0("UsePotion")))))
                            .FUN_1410c9430(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Staff Sequence", CombatInventoryItem::kTypeStaff, CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                                    TreeBuilder("Equip Staff", CreateObject<CombatBehaviorEquipObject>()).FUN_1410c9430(
                                        TreeBuilder("Staff Link", FUN_1410c95f0("Magic")))))
                            .FUN_1410c9430(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Scroll Sequence", CombatInventoryItem::kTypeScroll, CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                                    TreeBuilder("Equip Scroll", CreateObject<CombatBehaviorEquipObject>()).FUN_1410c9430(
                                        TreeBuilder("Scroll Link", FUN_1410c95f0("Magic")))))
                            .FUN_1410c9430(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Empty Sequence", CombatInventoryItem::kTypeNone, CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                                    TreeBuilder("Equip Empty", CreateEvaluate<ContextTest>(ContextFunc(&CombatBehaviorEquipContext::FUN_141106120))).FUN_1410c9430(
                                        TreeBuilder("Equip Pause", CreateObject<CombatBehaviorPause>())))))))))
        .FUN_1410c94f0());
}
}   // namespace f4m_1410d9b30
