// src/f4staging/f4blk_1410f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1410f45c0
namespace f4m_1410f45c0 {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* FUN_141b41e40(BSFixedString* a_other);
	BSFixedString& FUN_141b41fc0(BSFixedString&& a_other);

	const char* m_data;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBe
// haviorExpression@V?$CombatBehaviorFunc2@P6AMPEAVActor@@0@ZVCombatBehaviorAttacker@CombatBehaviorTree@@VCombatB
// ehaviorTarget@3@@@@@@@@@@@6B@
// at DAT_142d698b8, the vtable installed here).
extern const void* const DAT_142d698b8;

class Actor;

// The two empty argument tags of a two-argument behaviour function: the attacker and the target.
struct CombatBehaviorAttacker
{
};

struct CombatBehaviorTarget
{
};

// The chance: an expression that calls a float function of two actors, given the attacker and the target.
struct AttackerTargetFunctionChanceExpression
{
	float (*m_function)(Actor*, Actor*);  // 00
	CombatBehaviorAttacker m_attacker;   // 08
	CombatBehaviorTarget m_target;       // 09
};

// The condition: a bool function of one float, called with the chance.
struct AttackerTargetFunctionRandomCondition
{
	bool (*m_function)(float);                 // 00
	AttackerTargetFunctionChanceExpression m_argument;  // 08
};

bool FUN_14087a320(float a_chance);

// A behaviour-tree node: vtable, name, the rest of the base part (built by FUN_1410cb900).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	void* unk10;                  // 10
	void* unk18;                  // 18
	void* unk20;                  // 20
};

// The conditional node built here: the base node, its condition and a flag set on creation.
struct AttackerTargetFunctionRandomConditionalNode : CombatBehaviorTreeNode
{
	AttackerTargetFunctionRandomCondition m_condition;  // 28
	bool m_flag40;                             // 40
};


struct TreeBuilder;

// The value returned: what FUN_1410c95a0 makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

void FUN_1410cb900(CombatBehaviorTreeNode* a_node);
void FUN_1410cb9e0(CombatBehaviorTreeNode* a_node, TreeBuilder* a_builder);
TreeNodeResult FUN_1410c95a0(const char* a_name, TreeBuilder* a_builder);

// Creates a random node: a conditional node that passes with the given chance, named "RandomNode - <name>", hands
// it to the builder and returns the builder's result for the name.
TreeNodeResult FUN_1410f45c0(const char* a_name, const AttackerTargetFunctionChanceExpression* a_chance, TreeBuilder* a_builder)
{
	AttackerTargetFunctionRandomCondition condition;
	condition.m_function = FUN_14087a320;
	condition.m_argument = *a_chance;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	AttackerTargetFunctionRandomConditionalNode* node =
		static_cast<AttackerTargetFunctionRandomConditionalNode*>(DAT_1438cc980.Allocate(sizeof(AttackerTargetFunctionRandomConditionalNode), 0, false));
	if (node)
	{
		FUN_1410cb900(node);
		node->m_vtable = &DAT_142d698b8;
		node->m_condition = condition;
		node->m_flag40 = true;
	}
	else
	{
		node = 0;
	}

	char buffer[260];
	FormatTextBuffer(buffer, 260, "RandomNode - %s", a_name);
	node->m_name.FUN_141b41fc0(BSFixedString(buffer));
	FUN_1410cb9e0(node, a_builder);
	return FUN_1410c95a0(a_name, a_builder);
}
}   // namespace f4m_1410f45c0

// @f4 0x1410f4990
namespace f4m_1410f4990 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        FUN_14086c050(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
class CombatBehaviorContextBase;
// src: RTTI (class key)
class CombatBehaviorContextMelee;

// src: modding community (Buffout 4 PDB)
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase> ContextBlackboard;

// A singleton made on first use.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit {
public:
    static T* QInstance();
};

// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextMelee...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* FUN_1410f6ed0();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return FUN_1410f6ed0(); }
};

// The context CombatBehaviorContextBlock behaviors run in.  src: RTTI (name); layout src: reasoned (112 bytes)
class CombatBehaviorContextBlock {
public:
    CombatBehaviorContextBlock() { FUN_141164950(); }

    // CombatBehaviorContextMelee::CombatBehaviorContextMelee(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextBlock* FUN_141164950();

    // CombatBehaviorContextBlock::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410f1860();
    void Enter() { FUN_1410f1860(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint8_t data[112];
};

// Makes room for a CombatBehaviorContextBlock and its blackboard data on top of the stack (rounded up to 4 bytes), constructs it there
// and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextBlock>()
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = size + ((dataSize + sizeof(CombatBehaviorContextBlock) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorContextBlock();
    return object;
}
}   // namespace f4m_1410f4990
