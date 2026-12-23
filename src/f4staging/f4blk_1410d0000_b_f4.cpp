// src/f4staging/f4blk_1410d0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1410dbf30
namespace f4m_1410dbf30 {
// FUN_1410dbf30: creates a node with FUN_1410dc940, names it "ConditionalNode - <name>", hands it the context, and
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
Node* FUN_1410dc940(Creator* creator, int unknown);
void FUN_1410cb9e0(Node* node, Context* context);
void FUN_1410c95a0(Result* result, const char* name, Context* context);

Result* FUN_1410dbf30(Result* result, const char* name, Creator* creator, Context* context)
{
    Node* node = FUN_1410dc940(creator, 0);
    char text[0x104];
    FormatTextBuffer(text, sizeof(text), DAT_142d0ca68, name);
    node->name.FUN_141b41fc0(BSFixedString(text));
    FUN_1410cb9e0(node, context);
    FUN_1410c95a0(result, name, context);
    return result;
}
}   // namespace f4m_1410dbf30
