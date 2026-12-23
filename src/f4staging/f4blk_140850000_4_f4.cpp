// src/f4staging/f4blk_140850000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140854800
namespace f4m_140854800 {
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

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@Z
// V?$CombatBehaviorExpression@V?$CombatBehaviorFunc@P6AMXZ@@@@@@@@@@6B@ at DAT_142d0c178, the vtable installed here).
extern const void* const DAT_142d0c178;

// The chance: an expression that calls a float function of no arguments.
struct ChanceExpression
{
	float (*m_function)();  // 00
};

// The condition: a bool function of one float, called with the chance.
struct RandomCondition
{
	bool (*m_function)(float);   // 00
	ChanceExpression m_argument;  // 08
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
struct RandomConditionalNode : CombatBehaviorTreeNode
{
	RandomCondition m_condition;  // 28
	bool m_flag38;                // 38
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
TreeNodeResult FUN_140854800(const char* a_name, const ChanceExpression* a_chance, TreeBuilder* a_builder)
{
	RandomCondition condition;
	condition.m_function = FUN_14087a320;
	condition.m_argument = *a_chance;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	RandomConditionalNode* node = static_cast<RandomConditionalNode*>(DAT_1438cc980.Allocate(sizeof(RandomConditionalNode), 0, false));
	if (node)
	{
		FUN_1410cb900(node);
		node->m_vtable = &DAT_142d0c178;
		node->m_condition = condition;
		node->m_flag38 = true;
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
}   // namespace f4m_140854800

// @f4 0x140854910
namespace f4m_140854910 {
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
// haviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBehaviorContextChargingMovement@@P81@EBAM_N@Z_N@@@@@@@@@@6B@
// at DAT_142d0be68, the vtable installed here).
extern const void* const DAT_142d0be68;

// The behaviour context the chance is read from. It is declared with two empty bases (multiple inheritance), which
// is what makes its member function pointers a pointer and an adjustment, 16 bytes.
class CombatBehaviorContextChargingMovementFirstBase
{
};

class CombatBehaviorContextChargingMovementSecondBase
{
};

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextChargingMovementFirstBase, public CombatBehaviorContextChargingMovementSecondBase
{
};

// The chance: an expression that calls a float const member function of the context with one bool argument, and
// that argument.
struct ChargingMovementBoolConstChanceExpression
{
	float (CombatBehaviorContextChargingMovement::*m_function)(bool) const;  // 00
	bool m_argument;                                                       // 10
};

// The condition: a bool function of one float, called with the chance.
struct ChargingMovementBoolConstRandomCondition
{
	bool (*m_function)(float);                 // 00
	ChargingMovementBoolConstChanceExpression m_argument;  // 08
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
struct ChargingMovementBoolConstRandomConditionalNode : CombatBehaviorTreeNode
{
	ChargingMovementBoolConstRandomCondition m_condition;  // 28
	bool m_flag48;                             // 48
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
TreeNodeResult FUN_140854910(const char* a_name, const ChargingMovementBoolConstChanceExpression* a_chance, TreeBuilder* a_builder)
{
	ChargingMovementBoolConstRandomCondition condition;
	condition.m_function = FUN_14087a320;
	condition.m_argument = *a_chance;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ChargingMovementBoolConstRandomConditionalNode* node =
		static_cast<ChargingMovementBoolConstRandomConditionalNode*>(DAT_1438cc980.Allocate(sizeof(ChargingMovementBoolConstRandomConditionalNode), 0, false));
	if (node)
	{
		FUN_1410cb900(node);
		node->m_vtable = &DAT_142d0be68;
		node->m_condition = condition;
		node->m_flag48 = true;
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
}   // namespace f4m_140854910

// @f4 0x140854a30
namespace f4m_140854a30 {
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

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@Z
// V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextChargingMovement@@P81@EAAMXZ@@@@@@@@@@6B@ at DAT_142d0be08,
// the vtable installed here).
extern const void* const DAT_142d0be08;

// The behaviour context the chance is read from. It is declared with two empty bases (multiple inheritance), which
// is what makes its member function pointers a pointer and an adjustment, 16 bytes.
class CombatBehaviorContextChargingMovementFirstBase
{
};

class CombatBehaviorContextChargingMovementSecondBase
{
};

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextChargingMovementFirstBase, public CombatBehaviorContextChargingMovementSecondBase
{
};

// The chance: an expression that calls a float member function of the context.
struct ChargingMovementChanceExpression
{
	float (CombatBehaviorContextChargingMovement::*m_function)();  // 00
};

// The condition: a bool function of one float, called with the chance.
struct ChargingMovementRandomCondition
{
	bool (*m_function)(float);                 // 00
	ChargingMovementChanceExpression m_argument;  // 08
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
struct ChargingMovementRandomConditionalNode : CombatBehaviorTreeNode
{
	ChargingMovementRandomCondition m_condition;  // 28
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

// Creates a random node: a conditional node that passes with the chance the context gives, named
// "RandomNode - <name>", hands it to the builder and returns the builder's result for the name.
TreeNodeResult FUN_140854a30(const char* a_name, const ChargingMovementChanceExpression* a_chance, TreeBuilder* a_builder)
{
	ChargingMovementRandomCondition condition;
	condition.m_function = FUN_14087a320;
	condition.m_argument = *a_chance;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ChargingMovementRandomConditionalNode* node =
		static_cast<ChargingMovementRandomConditionalNode*>(DAT_1438cc980.Allocate(sizeof(ChargingMovementRandomConditionalNode), 0, false));
	if (node)
	{
		FUN_1410cb900(node);
		node->m_vtable = &DAT_142d0be08;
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
}   // namespace f4m_140854a30

// @f4 0x140854b40
namespace f4m_140854b40 {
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
// haviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextChargingMovement@@P81@EBAMXZ@@@@@@@@@@6B@
// at DAT_142d0bda8, the vtable installed here).
extern const void* const DAT_142d0bda8;

// The behaviour context the chance is read from. It is declared with two empty bases (multiple inheritance), which
// is what makes its member function pointers a pointer and an adjustment, 16 bytes.
class CombatBehaviorContextChargingMovementFirstBase
{
};

class CombatBehaviorContextChargingMovementSecondBase
{
};

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextChargingMovementFirstBase, public CombatBehaviorContextChargingMovementSecondBase
{
};

// The chance: an expression that calls a float const member function of the context.
struct ChargingMovementConstChanceExpression
{
	float (CombatBehaviorContextChargingMovement::*m_function)() const;  // 00
};

// The condition: a bool function of one float, called with the chance.
struct ChargingMovementConstRandomCondition
{
	bool (*m_function)(float);                 // 00
	ChargingMovementConstChanceExpression m_argument;  // 08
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
struct ChargingMovementConstRandomConditionalNode : CombatBehaviorTreeNode
{
	ChargingMovementConstRandomCondition m_condition;  // 28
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
TreeNodeResult FUN_140854b40(const char* a_name, const ChargingMovementConstChanceExpression* a_chance, TreeBuilder* a_builder)
{
	ChargingMovementConstRandomCondition condition;
	condition.m_function = FUN_14087a320;
	condition.m_argument = *a_chance;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ChargingMovementConstRandomConditionalNode* node =
		static_cast<ChargingMovementConstRandomConditionalNode*>(DAT_1438cc980.Allocate(sizeof(ChargingMovementConstRandomConditionalNode), 0, false));
	if (node)
	{
		FUN_1410cb900(node);
		node->m_vtable = &DAT_142d0bda8;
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
}   // namespace f4m_140854b40

// @f4 0x140854c50
namespace f4m_140854c50 {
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
// haviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextChargingMovement@@P81@EBAMXZ@@@@@@@@@@6B@
// at DAT_142d0bda8, the vtable installed here).
extern const void* const DAT_142d0bda8;

// The behaviour context the chance is read from. It is declared with two empty bases (multiple inheritance), which
// is what makes its member function pointers a pointer and an adjustment, 16 bytes.
class CombatBehaviorContextChargingMovementFirstBase
{
};

class CombatBehaviorContextChargingMovementSecondBase
{
};

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextChargingMovementFirstBase, public CombatBehaviorContextChargingMovementSecondBase
{
};

// The chance: an expression that calls a float const member function of the context.
struct ChargingMovementConstChanceExpression
{
	float (CombatBehaviorContextChargingMovement::*m_function)() const;  // 00
};

// The condition: a bool function of one float, called with the chance.
struct ChargingMovementConstRandomCondition
{
	bool (*m_function)(float);                 // 00
	ChargingMovementConstChanceExpression m_argument;  // 08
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

// The conditional node built here: the base node, its condition and a flag left clear on creation.
struct ChargingMovementConstRandomConditionalNode : CombatBehaviorTreeNode
{
	ChargingMovementConstRandomCondition m_condition;  // 28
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
TreeNodeResult FUN_140854c50(const char* a_name, const ChargingMovementConstChanceExpression* a_chance, TreeBuilder* a_builder)
{
	ChargingMovementConstRandomCondition condition;
	condition.m_function = FUN_14087a320;
	condition.m_argument = *a_chance;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ChargingMovementConstRandomConditionalNode* node =
		static_cast<ChargingMovementConstRandomConditionalNode*>(DAT_1438cc980.Allocate(sizeof(ChargingMovementConstRandomConditionalNode), 0, false));
	if (node)
	{
		FUN_1410cb900(node);
		node->m_vtable = &DAT_142d0bda8;
		node->m_condition = condition;
		node->m_flag40 = false;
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
}   // namespace f4m_140854c50

// @f4 0x140854e00
namespace f4m_140854e00 {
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

// src: RTTI (??_7?$CombatBehaviorTreeValueNodeT@IH@@6B@
// at DAT_142d0bf28, the vtable installed here).
extern const void* const DAT_142d0bf28;

// The value expression: a constant int.
typedef int ConstantIntExpression;

// A behaviour-tree node: vtable, name, the rest of the base part (built by FUN_1410cb900).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	void* unk10;                  // 10
	void* unk18;                  // 18
	void* unk20;                  // 20
};

void FUN_1410cb900(CombatBehaviorTreeNode* a_node);

// The value node built here: the base node, the child it decides for and its expression. The constructor runs the
// base part's constructor (FUN_1410cb900) first.
struct ConstantIntValueNode : CombatBehaviorTreeNode
{
	CombatBehaviorTreeNode* m_child;  // 28
	ConstantIntExpression m_expression;     // 30

	ConstantIntValueNode(CombatBehaviorTreeNode* a_child, const ConstantIntExpression& a_expression)
	{
		FUN_1410cb900(this);
		m_child = a_child;
		m_vtable = &DAT_142d0bf28;
		m_expression = a_expression;
	}
};

// The value returned: what FUN_1410c95a0 makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

TreeNodeResult FUN_1410c95a0(const char* a_name, CombatBehaviorTreeNode* a_node);

// Creates a value node over a child: the child takes the given name, the value node is named "ValueNode - <name>",
// and the result for the value node is returned.
TreeNodeResult FUN_140854e00(const char* a_name, const ConstantIntExpression* a_expression, CombatBehaviorTreeNode* a_child)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ConstantIntValueNode* node = new (DAT_1438cc980.Allocate(sizeof(ConstantIntValueNode), 0, false)) ConstantIntValueNode(a_child, *a_expression);

	a_child->m_name.FUN_141b41fc0(BSFixedString(a_name));
	char buffer[260];
	FormatTextBuffer(buffer, 260, "ValueNode - %s", a_name);
	return FUN_1410c95a0(buffer, node);
}
}   // namespace f4m_140854e00

// @f4 0x140854ef0
namespace f4m_140854ef0 {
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

// src: RTTI (??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBehaviorCo
// ntextChargingMovement@@P81@EAA_N_N@Z_N@@@@@@6B@
// at DAT_142d0bf98, the vtable installed here).
extern const void* const DAT_142d0bf98;

// The behaviour context the chance is read from. It is declared with two empty bases (multiple inheritance), which
// is what makes its member function pointers a pointer and an adjustment, 16 bytes.
class CombatBehaviorContextChargingMovementFirstBase
{
};

class CombatBehaviorContextChargingMovementSecondBase
{
};

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextChargingMovementFirstBase, public CombatBehaviorContextChargingMovementSecondBase
{
};

// The value expression: context.Function(argument), a bool member function of the context taking one bool, and
// that argument.
struct ChargingMovementBoolFunctionExpression
{
	bool (CombatBehaviorContextChargingMovement::*m_function)(bool);  // 00
	bool m_argument;                                                // 10
};

// A behaviour-tree node: vtable, name, the rest of the base part (built by FUN_1410cb900).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	void* unk10;                  // 10
	void* unk18;                  // 18
	void* unk20;                  // 20
};

void FUN_1410cb900(CombatBehaviorTreeNode* a_node);

// The value node built here: the base node, the child it decides for and its expression. The constructor runs the
// base part's constructor (FUN_1410cb900) first.
struct ChargingMovementBoolFunctionValueNode : CombatBehaviorTreeNode
{
	CombatBehaviorTreeNode* m_child;  // 28
	ChargingMovementBoolFunctionExpression m_expression;     // 30

	ChargingMovementBoolFunctionValueNode(CombatBehaviorTreeNode* a_child, const ChargingMovementBoolFunctionExpression& a_expression)
	{
		FUN_1410cb900(this);
		m_child = a_child;
		m_vtable = &DAT_142d0bf98;
		m_expression = a_expression;
	}
};

// The value returned: what FUN_1410c95a0 makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

TreeNodeResult FUN_1410c95a0(const char* a_name, CombatBehaviorTreeNode* a_node);

// Creates a value node over a child: the child takes the given name, the value node is named "ValueNode - <name>",
// and the result for the value node is returned.
TreeNodeResult FUN_140854ef0(const char* a_name, const ChargingMovementBoolFunctionExpression* a_expression, CombatBehaviorTreeNode* a_child)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ChargingMovementBoolFunctionValueNode* node = new (DAT_1438cc980.Allocate(sizeof(ChargingMovementBoolFunctionValueNode), 0, false)) ChargingMovementBoolFunctionValueNode(a_child, *a_expression);

	a_child->m_name.FUN_141b41fc0(BSFixedString(a_name));
	char buffer[260];
	FormatTextBuffer(buffer, 260, "ValueNode - %s", a_name);
	return FUN_1410c95a0(buffer, node);
}
}   // namespace f4m_140854ef0

// @f4 0x140854ff0
namespace f4m_140854ff0 {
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
extern char DAT_142d0bff8;

void FUN_141b0f450(MemoryManager* heap, int* state);
void FUN_1410cb900(NodeBase* node);
void FUN_141b41fc0(void* registry, const BSFixedString& name);
void* FUN_1410c95a0(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* FUN_140854ff0(void* result, const char* name, const NodeData* data, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    NodeBase* memory = static_cast<NodeBase*>(DAT_1438cc980.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        FUN_1410cb900(memory);
        memory->owner = owner;
        memory->vtable = &DAT_142d0bff8;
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
}   // namespace f4m_140854ff0
