// src/f4staging/f4blk_140880000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140889610
namespace f4m_140889610 {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* FUN_140889c10(void* owner, bool flag);
void FUN_141b41fc0(void* destination, const BSFixedString& source);
void FUN_1410cb9e0(Node* node, void* context);
void FUN_1410c95a0(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* FUN_140889610(void* result, void* name, void* owner, void* context)
{
    Node* node = FUN_140889c10(owner, true);
    char buffer[260];
    FormatTextBuffer(buffer, 260, "ConditionalNode - %s", name);
    FUN_141b41fc0(node->name, BSFixedString(buffer));
    FUN_1410cb9e0(node, context);
    FUN_1410c95a0(result, name, context);
    return result;
}
}   // namespace f4m_140889610

// @f4 0x1408896c0
namespace f4m_1408896c0 {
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
// haviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGrenade@@P81@EBAMXZ@@@@@@@@@@6B@
// at DAT_142d0d238, the vtable installed here).
extern const void* const DAT_142d0d238;

// The behaviour context the chance is read from. It is declared with two empty bases (multiple inheritance), which
// is what makes its member function pointers a pointer and an adjustment, 16 bytes.
class CombatBehaviorContextGrenadeFirstBase
{
};

class CombatBehaviorContextGrenadeSecondBase
{
};

class CombatBehaviorContextGrenade : public CombatBehaviorContextGrenadeFirstBase, public CombatBehaviorContextGrenadeSecondBase
{
};

// The chance: an expression that calls a float const member function of the context.
struct GrenadeConstChanceExpression
{
	float (CombatBehaviorContextGrenade::*m_function)() const;  // 00
};

// The condition: a bool function of one float, called with the chance.
struct GrenadeConstRandomCondition
{
	bool (*m_function)(float);                 // 00
	GrenadeConstChanceExpression m_argument;  // 08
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
struct GrenadeConstRandomConditionalNode : CombatBehaviorTreeNode
{
	GrenadeConstRandomCondition m_condition;  // 28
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
TreeNodeResult FUN_1408896c0(const char* a_name, const GrenadeConstChanceExpression* a_chance, TreeBuilder* a_builder)
{
	GrenadeConstRandomCondition condition;
	condition.m_function = FUN_14087a320;
	condition.m_argument = *a_chance;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	GrenadeConstRandomConditionalNode* node =
		static_cast<GrenadeConstRandomConditionalNode*>(DAT_1438cc980.Allocate(sizeof(GrenadeConstRandomConditionalNode), 0, false));
	if (node)
	{
		FUN_1410cb900(node);
		node->m_vtable = &DAT_142d0d238;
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
}   // namespace f4m_1408896c0
