// src/f4staging/f4blk_1410d0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1410dc080
namespace f4m_1410dc080 {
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
extern char DAT_142d67da8;

void FUN_141b0f450(MemoryManager* heap, int* state);
void FUN_1410cb900(NodeBase* node);
void FUN_141b41fc0(void* registry, const BSFixedString& name);
void* FUN_1410c95a0(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* FUN_1410dc080(void* result, const char* name, const NodeData* data, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    NodeBase* memory = static_cast<NodeBase*>(DAT_1438cc980.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        FUN_1410cb900(memory);
        memory->owner = owner;
        memory->vtable = &DAT_142d67da8;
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
}   // namespace f4m_1410dc080

// @f4 0x1410dc360
namespace f4m_1410dc360 {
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

// src: RTTI (??_7?$CombatBehaviorTreeValueNodeT@IW4COMBAT_WEAPON_TYPE@@@@6B@
// at DAT_142d67e08, the vtable installed here).
extern const void* const DAT_142d67e08;

// The combat weapon type (its enumerators are not used here).
enum COMBAT_WEAPON_TYPE
{
};

// The value expression: a constant combat weapon type.
typedef COMBAT_WEAPON_TYPE WeaponTypeConstantExpression;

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
struct WeaponTypeConstantValueNode : CombatBehaviorTreeNode
{
	CombatBehaviorTreeNode* m_child;  // 28
	WeaponTypeConstantExpression m_expression;     // 30

	WeaponTypeConstantValueNode(CombatBehaviorTreeNode* a_child, const WeaponTypeConstantExpression& a_expression) :
		m_child(a_child)
	{
		m_vtable = &DAT_142d67e08;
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
TreeNodeResult FUN_1410dc360(const char* a_name, const WeaponTypeConstantExpression* a_expression, CombatBehaviorTreeNode* a_child)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	WeaponTypeConstantValueNode* node = new (DAT_1438cc980.Allocate(sizeof(WeaponTypeConstantValueNode), 0, false)) WeaponTypeConstantValueNode(a_child, *a_expression);

	a_child->m_name.FUN_141b41fc0(BSFixedString(a_name));
	char buffer[260];
	FormatTextBuffer(buffer, 260, "ValueNode - %s", a_name);
	return FUN_1410c95a0(buffer, node);
}
}   // namespace f4m_1410dc360

// @f4 0x1410dc590
namespace f4m_1410dc590 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A node that checks its condition again while it runs.  src: RTTI (name); layout src: reasoned (0x10 bytes)
class CombatBehaviorDynamicConditionalNode {
public:
    CombatBehaviorDynamicConditionalNode(float interval = 0.0f) { FUN_1410c4a00(interval); }

    // CombatBehaviorDynamicConditionalNode::CombatBehaviorDynamicConditionalNode(float)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorDynamicConditionalNode* FUN_1410c4a00(float interval);

    uint8_t data[0x10];
};

// Makes room for a CombatBehaviorDynamicConditionalNode on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorDynamicConditionalNode>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorDynamicConditionalNode) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorDynamicConditionalNode();
    return object;
}
}   // namespace f4m_1410dc590
