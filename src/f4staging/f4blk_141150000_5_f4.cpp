// src/f4staging/f4blk_141150000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141155040
namespace f4m_141155040 {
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
Node* FUN_141155d60(void* owner, bool flag);
void FUN_141b41fc0(void* destination, const BSFixedString& source);
void FUN_1410cb9e0(Node* node, void* context);
void FUN_1410c95a0(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* FUN_141155040(void* result, void* name, void* owner, void* context)
{
    Node* node = FUN_141155d60(owner, true);
    char buffer[260];
    FormatTextBuffer(buffer, 260, "ConditionalNode - %s", name);
    FUN_141b41fc0(node->name, BSFixedString(buffer));
    FUN_1410cb9e0(node, context);
    FUN_1410c95a0(result, name, context);
    return result;
}
}   // namespace f4m_141155040

// @f4 0x1411550f0
namespace f4m_1411550f0 {
// FUN_1411550f0: creates a node with FUN_140889c10, names it "ConditionalNode - <name>", hands it the context, and
// returns the result that FUN_1410c95a0 fills from the name and the context. The node, its creator, the context and
// the result are private stand-ins in own words; BSFixedString's constructor and destructor and FormatTextBuffer are
// bound by name; the format text is a shared global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void FUN_141b41fc0(const BSFixedString& other);   // assignment

    uint8_t unknown000[0x8];
};

struct Node
{
    uint8_t unknown000[0x8];
    BSFixedString name;
};

class Result;
class Creator;
class Context;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char DAT_142d0ca68[];   // "ConditionalNode - %s"
Node* FUN_140889c10(Creator* creator, int unknown);
void FUN_1410cb9e0(Node* node, Context* context);
void FUN_1410c95a0(Result* result, const char* name, Context* context);

Result* FUN_1411550f0(Result* result, const char* name, Creator* creator, Context* context)
{
    Node* node = FUN_140889c10(creator, 0);
    char text[0x104];
    FormatTextBuffer(text, sizeof(text), DAT_142d0ca68, name);
    node->name.FUN_141b41fc0(BSFixedString(text));
    FUN_1410cb9e0(node, context);
    FUN_1410c95a0(result, name, context);
    return result;
}
}   // namespace f4m_1411550f0

// @f4 0x141155200
namespace f4m_141155200 {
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
extern char DAT_142d70688;

void FUN_141b0f450(MemoryManager* heap, int* state);
void FUN_1410cb900(NodeBase* node);
void FUN_141b41fc0(void* registry, const BSFixedString& name);
void* FUN_1410c95a0(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* FUN_141155200(void* result, const char* name, const NodeData* data, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    NodeBase* memory = static_cast<NodeBase*>(DAT_1438cc980.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        FUN_1410cb900(memory);
        memory->owner = owner;
        memory->vtable = &DAT_142d70688;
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
}   // namespace f4m_141155200

// @f4 0x141155300
namespace f4m_141155300 {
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
extern char DAT_142d70568;

void FUN_141b0f450(MemoryManager* heap, int* state);
void FUN_1410cb900(NodeBase* node);
void FUN_141b41fc0(void* registry, const BSFixedString& name);
void* FUN_1410c95a0(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* FUN_141155300(void* result, const char* name, const NodeData* data, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    NodeBase* memory = static_cast<NodeBase*>(DAT_1438cc980.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        FUN_1410cb900(memory);
        memory->owner = owner;
        memory->vtable = &DAT_142d70568;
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
}   // namespace f4m_141155300
