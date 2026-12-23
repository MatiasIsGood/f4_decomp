// src/f4staging/f4blk_141180000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1411864c0
namespace f4m_1411864c0 {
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
// CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@V?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$
// CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpNotEquals@@@@@@UOpOr@@@@@@@@6B@
// at DAT_142d73d18, the vtable installed here).
extern const void* const DAT_142d73d18;

// The actor's state part (single inheritance: its member function pointers are one pointer wide).
class ActorState
{
};

// The two other bases that make the actor a class with multiple inheritance (its member function pointers are a
// pointer and an adjustment).
class ActorFirstBase
{
};

class ActorSecondBase
{
};

class Actor : public ActorFirstBase, public ActorSecondBase, public ActorState
{
};

// The actor's flying state.
enum FLY_STATE
{
};

// actor.Function(): a const bool member function of the actor.
struct ActorFlagExpression
{
	bool (Actor::*m_function)() const;  // 00
};

// actor.GetFlyState() != value: a const member function of the actor's state part, compared with a fly state.
struct FlyStateNotEqualsExpression
{
	FLY_STATE (ActorState::*m_function)() const;  // 00
	FLY_STATE m_value;                            // 08
};

// The value expression: actor.Function() || (actor.GetFlyState() != value).
struct ActorFlagOrFlyStateExpression
{
	ActorFlagExpression m_left;           // 00
	FlyStateNotEqualsExpression m_right;  // 10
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
struct ActorFlagOrFlyStateValueNode : CombatBehaviorTreeNode
{
	CombatBehaviorTreeNode* m_child;                // 28
	ActorFlagOrFlyStateExpression m_expression;     // 30

	ActorFlagOrFlyStateValueNode(CombatBehaviorTreeNode* a_child, const ActorFlagOrFlyStateExpression& a_expression) :
		m_child(a_child)
	{
		m_vtable = &DAT_142d73d18;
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
TreeNodeResult FUN_1411864c0(const char* a_name, const ActorFlagOrFlyStateExpression* a_expression, CombatBehaviorTreeNode* a_child)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ActorFlagOrFlyStateValueNode* node = new (DAT_1438cc980.Allocate(sizeof(ActorFlagOrFlyStateValueNode), 0, false))
		ActorFlagOrFlyStateValueNode(a_child, *a_expression);

	a_child->m_name.FUN_141b41fc0(BSFixedString(a_name));
	char buffer[260];
	FormatTextBuffer(buffer, 260, "ValueNode - %s", a_name);
	return FUN_1410c95a0(buffer, node);
}
}   // namespace f4m_1411864c0

// @f4 0x1411865d0
namespace f4m_1411865d0 {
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
extern char DAT_142d73e38;

void FUN_141b0f450(MemoryManager* heap, int* state);
void FUN_1410cb900(NodeBase* node);
void FUN_141b41fc0(void* registry, const BSFixedString& name);
void* FUN_1410c95a0(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* FUN_1411865d0(void* result, const char* name, const NodeData* data, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    NodeBase* memory = static_cast<NodeBase*>(DAT_1438cc980.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        FUN_1410cb900(memory);
        memory->owner = owner;
        memory->vtable = &DAT_142d73e38;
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
}   // namespace f4m_1411865d0

// @f4 0x1411866d0
namespace f4m_1411866d0 {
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

// src: RTTI (??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBeh
// aviorMemberFunc@VCombatState@@P81@EBA_NXZ@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P81
// @EBA_NXZ@@@@UOpOr@@@@@@@@6B@
// at DAT_142d73dd8, the vtable installed here).
extern const void* const DAT_142d73dd8;

// The combat state (its members are not used here; single inheritance: its member function pointers are one
// pointer wide).
class CombatState
{
};

// The actor's state part (single inheritance: its member function pointers are one pointer wide).
class ActorState
{
};

// The two other bases that make the actor a class with multiple inheritance (its member function pointers are a
// pointer and an adjustment).
class ActorFirstBase
{
};

class ActorSecondBase
{
};

class Actor : public ActorFirstBase, public ActorSecondBase, public ActorState
{
};

// state.Function(): a const bool member function of the combat state.
struct StateFlagExpression
{
	bool (CombatState::*m_function)() const;  // 00
};

// actor.Function(): a const bool member function of the actor.
struct ActorFlagExpression
{
	bool (Actor::*m_function)() const;  // 00
};

// The value expression: state.Function() || actor.Function().
struct StateFlagOrActorFlagExpression
{
	StateFlagExpression m_left;   // 00
	ActorFlagExpression m_right;  // 08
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
struct StateFlagOrActorFlagValueNode : CombatBehaviorTreeNode
{
	CombatBehaviorTreeNode* m_child;  // 28
	StateFlagOrActorFlagExpression m_expression;     // 30

	StateFlagOrActorFlagValueNode(CombatBehaviorTreeNode* a_child, const StateFlagOrActorFlagExpression& a_expression) :
		m_child(a_child)
	{
		m_vtable = &DAT_142d73dd8;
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
TreeNodeResult FUN_1411866d0(const char* a_name, const StateFlagOrActorFlagExpression* a_expression, CombatBehaviorTreeNode* a_child)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	StateFlagOrActorFlagValueNode* node = new (DAT_1438cc980.Allocate(sizeof(StateFlagOrActorFlagValueNode), 0, false)) StateFlagOrActorFlagValueNode(a_child, *a_expression);

	a_child->m_name.FUN_141b41fc0(BSFixedString(a_name));
	char buffer[260];
	FormatTextBuffer(buffer, 260, "ValueNode - %s", a_name);
	return FUN_1410c95a0(buffer, node);
}
}   // namespace f4m_1411866d0

// @f4 0x1411867d0
namespace f4m_1411867d0 {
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
extern char DAT_142d73d78;

void FUN_141b0f450(MemoryManager* heap, int* state);
void FUN_1410cb900(NodeBase* node);
void FUN_141b41fc0(void* registry, const BSFixedString& name);
void* FUN_1410c95a0(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* FUN_1411867d0(void* result, const char* name, const NodeData* data, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    NodeBase* memory = static_cast<NodeBase*>(DAT_1438cc980.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        FUN_1410cb900(memory);
        memory->owner = owner;
        memory->vtable = &DAT_142d73d78;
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
}   // namespace f4m_1411867d0

// @f4 0x1411868d0
namespace f4m_1411868d0 {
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
extern char DAT_142d73c58;

void FUN_141b0f450(MemoryManager* heap, int* state);
void FUN_1410cb900(NodeBase* node);
void FUN_141b41fc0(void* registry, const BSFixedString& name);
void* FUN_1410c95a0(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* FUN_1411868d0(void* result, const char* name, const NodeData* data, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    NodeBase* memory = static_cast<NodeBase*>(DAT_1438cc980.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        FUN_1410cb900(memory);
        memory->owner = owner;
        memory->vtable = &DAT_142d73c58;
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
}   // namespace f4m_1411868d0

// @f4 0x1411869d0
namespace f4m_1411869d0 {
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
extern char DAT_142d73cb8;

void FUN_141b0f450(MemoryManager* heap, int* state);
void FUN_1410cb900(NodeBase* node);
void FUN_141b41fc0(void* registry, const BSFixedString& name);
void* FUN_1410c95a0(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* FUN_1411869d0(void* result, const char* name, const NodeData* data, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    NodeBase* memory = static_cast<NodeBase*>(DAT_1438cc980.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        FUN_1410cb900(memory);
        memory->owner = owner;
        memory->vtable = &DAT_142d73cb8;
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
}   // namespace f4m_1411869d0
