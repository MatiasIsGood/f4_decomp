// src/f4staging/f4blk_1410c0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1410c3700
namespace f4m_1410c3700 {
// Interned string handle.
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41d40
    BSFixedString(const char* a_cstr);

    // src: PC_PDB_2019 0x141b41fe0
    const char* QString() const;

    const void* pData;              // 0x00
};

// The buffer a game is saved to.
class BGSSaveGameBuffer
{
public:
    // src: PC_PDB_2019 0x140d09b30
    void SaveString(const char* a_value, unsigned int a_length);
};

// The buffer a form is saved to.
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    unsigned int unk00;             // 0x00
};

// Base of the behaviour tree nodes.
class CombatBehaviorNode
{
};

// One node of a behaviour tree: its vtable, then its name.
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();

    BSFixedString name;             // 0x08
};

// The behaviour tree a thread runs: its nodes by index.
class CombatBehaviorTree
{
public:
    void* unk00;                    // 0x00
    void* unk08;                    // 0x08
    void* unk10;                    // 0x10
    CombatBehaviorTreeNode** unk18; // 0x18
    unsigned int unk20;             // 0x20

    // Q14: the node accessor is written by hand; it is inlined at its call.
    const CombatBehaviorTreeNode* GetNode(unsigned int a_index) const { return unk18[a_index]; }
};

class CombatBehaviorThread
{
public:
    void* unk000;                 // 0x000
    void* unk008;                 // 0x008
    void* unk010;                 // 0x010
    void* unk018;                 // 0x018
    void* unk020;                 // 0x020
    void* unk028;                 // 0x028
    void* unk030;                 // 0x030
    void* unk038;                 // 0x038
    void* unk040;                 // 0x040
    void* unk048;                 // 0x048
    void* unk050;                 // 0x050
    void* unk058;                 // 0x058
    void* unk060;                 // 0x060
    void* unk068;                 // 0x068
    void* unk070;                 // 0x070
    void* unk078;                 // 0x078
    void* unk080;                 // 0x080
    void* unk088;                 // 0x088
    void* unk090;                 // 0x090
    void* unk098;                 // 0x098
    void* unk0A0;                 // 0x0A0
    void* unk0A8;                 // 0x0A8
    void* unk0B0;                 // 0x0B0
    void* unk0B8;                 // 0x0B8
    void* unk0C0;                 // 0x0C0
    void* unk0C8;                 // 0x0C8
    void* unk0D0;                 // 0x0D0
    void* unk0D8;                 // 0x0D8
    void* unk0E0;                 // 0x0E0
    void* unk0E8;                 // 0x0E8
    void* unk0F0;                 // 0x0F0
    void* unk0F8;                 // 0x0F8
    void* unk100;                 // 0x100
    void* unk108;                 // 0x108
    void* unk110;                 // 0x110
    void* unk118;                 // 0x118
    void* unk120;                 // 0x120
    void* unk128;                 // 0x128
    void* unk130;                 // 0x130
    CombatBehaviorTree* unk138;     // 0x138
};

// The behaviour thread that is updating on this thread; set for the duration of an update.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

extern unsigned int DAT_1458d4178;      // guard of the static
extern BSFixedString DAT_1458d4170;     // the static
extern void FUN_142b57d10();            // destructor of the static

// A node that runs its child nodes one after another: uiCurrentChild is the child that runs.
class CombatBehaviorSequence : public CombatBehaviorNode
{
public:
    unsigned int uiCurrentChild;    // 0x00

    // src: PC_PDB_2019 0x1410c3700
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

// The empty interned string. This accessor is inlined at its call.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    // Q14: initialisation of the function-local static, written out.
    unsigned int flags = DAT_1458d4178;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_1458d4178 = flags;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

// src: PC_PDB_2019 0x1410c3700
void CombatBehaviorSequence::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    const CombatBehaviorTreeNode* pNode = uiCurrentChild < 0xFFFFFFFFu ? DAT_146a8c8f0->unk138->GetNode(uiCurrentChild) : nullptr;
    const BSFixedString* pName = pNode ? &pNode->name : &BSShaderDataEmptyPath();
    apSaveGameBuffer->SaveString(pName->QString(), 0);
}
}   // namespace f4m_1410c3700

// @f4 0x1410c3970
namespace f4m_1410c3970 {
// The engine's random numbers.  src: f4decomp_symbols.json
namespace BSRandom {
float Float0To1();
uint32_t UnsignedInt(uint32_t max);
}

// The engine's pooled string handle.  src: PC_PDB_2019 (BSFixedString)
struct Unknown1410c3970String {
    const char* data;
};

// A node of a combat behavior tree.  src: PC_PDB_2019 (CombatBehaviorTreeNode layout)
class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual float Unk50();

    Unknown1410c3970String Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    uint32_t uiChildCount;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1410c3970Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1410c3970Functor& functor, uint32_t count, uint32_t itemSize);

// A BSScrapArray<unsigned int>.
struct Unknown1410c3970Array {
    explicit Unknown1410c3970Array(uint32_t count)
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
        Unknown1410c3970Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(uint32_t));
    }
    ~Unknown1410c3970Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    uint32_t* Data() const { return static_cast<uint32_t*>(allocator.data); }

    void Add(const uint32_t& item)
    {
        Unknown1410c3970Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) uint32_t(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The base of the ways a combat behavior tree node picks its next child.  src: PC_PDB_2019 (ChildSelectorBase)
class ChildSelectorBase {
};

// Picks a child not picked before, each with its own chance.  src: PC_PDB_2019 (RandomChanceChildSelector)
class RandomChanceChildSelector : public ChildSelectorBase {
public:
    uint32_t SelectChild(const CombatBehaviorTreeNode* apNode, uint32_t auiCurrentChild);

    uint32_t uiSelectedChildren;
};

// Rolls each child not picked yet against its chance and picks one of those that passed at random; -1 when none did.
// src: PC_PDB_2019 0x1410c3970
uint32_t RandomChanceChildSelector::SelectChild(const CombatBehaviorTreeNode* apNode, uint32_t auiCurrentChild)
{
    Unknown1410c3970Array validChildArray(apNode->uiChildCount);
    uint32_t result = 0xffffffff;
    for (uint32_t i = 0; i < apNode->uiChildCount; ++i) {
        if (!(uiSelectedChildren & (1 << i))) {
            float chance = apNode->pChildArray[i]->Unk50();
            if (!(BSRandom::Float0To1() > chance)) {
                validChildArray.Add(i);
            }
        }
    }
    if (validChildArray.base.size) {
        uint32_t index = BSRandom::UnsignedInt(validChildArray.base.size);
        result = validChildArray.Data()[index];
        uiSelectedChildren |= 1 << result;
    }
    return result;
}
}   // namespace f4m_1410c3970
