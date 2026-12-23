// src/f4staging/f4blk_141150000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14115d060
namespace f4m_14115d060 {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text and the destructor are bound
// by name; the move assignment is called by its address.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString() {}
	~BSFixedString();
	BSFixedString& FUN_141b41fc0(BSFixedString&& a_other);

	const char* m_data;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$
// CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@UOpNot@@@@V?$
// CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorFunc2@P6AMPEBVTESObjectREFR@@0@Z
// VCombatBehaviorAttacker@CombatBehaviorTree@@VCombatBehaviorTarget@3@@@MUOpLessThan@@@@@@UOpAnd@@@@@@@@6B@ at
// DAT_142d70b68, the vtable installed here).
extern const void* const DAT_142d70b68;

// The combat state (its members are not used here).
class CombatState
{
};

class TESObjectREFR;

// The two empty argument tags of a two-argument behaviour function: the attacker and the target.
struct CombatBehaviorAttacker
{
};

struct CombatBehaviorTarget
{
};

// !state.Function(): a const bool member function of the combat state, negated.
struct NotStateExpression
{
	bool (CombatState::*m_function)() const;  // 00
};

// Function(attacker, target): a float function of two references, given the attacker and the target.
struct AttackerTargetFunction
{
	float (*m_function)(const TESObjectREFR*, const TESObjectREFR*);  // 00
	CombatBehaviorAttacker m_attacker;                                 // 08
	CombatBehaviorTarget m_target;                                     // 09
};

// Function(attacker, target) < value.
struct LessThanExpression
{
	AttackerTargetFunction m_left;  // 00
	float m_value;                  // 10
};

// The value expression: (!state.Function()) && (Function(attacker, target) < value).
struct ValueExpression
{
	NotStateExpression m_left;   // 00
	LessThanExpression m_right;  // 08
};

struct CombatBehaviorTreeNode;
void FUN_1410cb900(CombatBehaviorTreeNode* a_node);

// A behaviour-tree node: vtable, name, the rest of the base part (built by FUN_1410cb900).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	void* unk10;                  // 10
	void* unk18;                  // 18
	void* unk20;                  // 20

	CombatBehaviorTreeNode() { FUN_1410cb900(this); }
};

// The value node built here: the base node, the child it decides for and its expression.
struct ValueNode : CombatBehaviorTreeNode
{
	CombatBehaviorTreeNode* m_child;  // 28
	ValueExpression m_expression;     // 30

	ValueNode(CombatBehaviorTreeNode* a_child, const ValueExpression& a_expression) :
		m_child(a_child)
	{
		m_vtable = &DAT_142d70b68;
		m_expression = a_expression;
	}
};

// The value returned: what FUN_1410c95a0 makes of a node name and a node.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

TreeNodeResult FUN_1410c95a0(const char* a_name, CombatBehaviorTreeNode* a_node);

// Creates a value node over a child: the child takes the given name, the value node is named "ValueNode - <name>",
// and the result for the value node is returned.
TreeNodeResult FUN_14115d060(const char* a_name, const ValueExpression* a_expression, CombatBehaviorTreeNode* a_child)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ValueNode* node = new (DAT_1438cc980.Allocate(sizeof(ValueNode), 0, false)) ValueNode(a_child, *a_expression);

	a_child->m_name.FUN_141b41fc0(BSFixedString(a_name));
	char buffer[260];
	FormatTextBuffer(buffer, 260, "ValueNode - %s", a_name);
	return FUN_1410c95a0(buffer, node);
}
}   // namespace f4m_14115d060

// @f4 0x14115d350
namespace f4m_14115d350 {
struct BSFixedString
{
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct NodeData
{
    void* first;
    void* second;
};

struct NodeBase
{
    void* vtable;
    uint8_t field_08[0x20];
    void* owner;
    NodeData data;
};

struct Owner
{
    uint8_t field_00[8];
    uint8_t registry[8];
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142d70b08;

void FUN_141b0f450(MemoryManager* heap, int* state);
void FUN_1410cb900(NodeBase* node);
void FUN_141b41fc0(void* registry, const BSFixedString& name);
void* FUN_1410c95a0(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* FUN_14115d350(void* result, const char* name, const NodeData* data, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    NodeBase* memory = static_cast<NodeBase*>(DAT_1438cc980.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        FUN_1410cb900(memory);
        memory->owner = owner;
        memory->vtable = &DAT_142d70b08;
        memory->data = *data;
        node = memory;
    }
    else
    {
        node = 0;
    }
    FUN_141b41fc0(owner->registry, BSFixedString(name));
    char label[0x104];
    FormatTextBuffer(label, sizeof(label), "ValueNode - %s", name);
    FUN_1410c95a0(result, label, node);
    return result;
}
}   // namespace f4m_14115d350
