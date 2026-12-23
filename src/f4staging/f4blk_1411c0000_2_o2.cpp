// src/f4staging/f4blk_1411c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411c2060
namespace f4m_1411c2060 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
};

void FUN_140e8f060(void*);
void FUN_14108bbf0(unsigned __int64, unsigned __int64);

void FUN_1411c2060(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140e8f060(&apThis->k18);
	FUN_14108bbf0(auiArg1, apThis->u10);
	FUN_14108bbf0(auiArg1, apThis->u8);
}
}   // namespace f4m_1411c2060

// @f4 0x1411c20b0
namespace f4m_1411c20b0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct RefObj_1411c20b0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Source_1411c20b0 { char pad[1]; };

void FUN_140e8f110(void* self) throw();
RefObj_1411c20b0* FUN_14108b190(Source_1411c20b0* s) throw();

class Holder_1411c20b0
{
public:
    char pad00[8];
    RefObj_1411c20b0* second;       // 0x08
    RefObj_1411c20b0* first;        // 0x10
    char pad18[8];

    void FUN_1411c20b0(Source_1411c20b0* src);
};

void Holder_1411c20b0::FUN_1411c20b0(Source_1411c20b0* src)
{
    FUN_140e8f110(pad18);
    RefObj_1411c20b0* n = FUN_14108b190(src);
    RefObj_1411c20b0* old = first;
    if (old != n)
    {
        if (n)
            _InterlockedIncrement(&n->refCount);
        first = n;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    n = FUN_14108b190(src);
    old = second;
    if (old != n)
    {
        if (n)
            _InterlockedIncrement(&n->refCount);
        second = n;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1411c20b0

// @f4 0x1411c29c0
namespace f4m_1411c29c0 {
struct Node_1411c29c0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411c29c0* a_node, Node_1411c29c0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1411c29c0
{
    Node_1411c29c0* node;
};

uint32_t FUN_1411c29c0(NodeRef_1411c29c0* a_this, Node_1411c29c0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411c29c0

// @f4 0x1411c2a30
namespace f4m_1411c2a30 {
struct Node_1411c2a30
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411c2a30* a_node, Node_1411c2a30* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1411c2a30
{
    Node_1411c2a30* node;
};

uint32_t FUN_1411c2a30(NodeRef_1411c2a30* a_this, Node_1411c2a30* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411c2a30

// @f4 0x1411c2aa0
namespace f4m_1411c2aa0 {
struct Condition1411c2aa0;
struct Subject1411c2aa0;

typedef bool (*ConditionFunction1411c2aa0)(Condition1411c2aa0* condition, Subject1411c2aa0* subject);

extern ConditionFunction1411c2aa0** DAT_145a5cf50;

struct Subject1411c2aa0 {
    uint8_t unk00[0x2];
    uint8_t type;
};

struct Condition1411c2aa0 {
    uint8_t unk00[0x2];
    uint8_t type;
    uint8_t flags;
};

// Evaluates an enabled condition for the subject; true when it passes (or is not enabled).
uint32_t FUN_1411c2aa0(Subject1411c2aa0** subject, Condition1411c2aa0* condition)
{
    if (condition->flags & 0x80) {
        Subject1411c2aa0* target = *subject;
        bool result = DAT_145a5cf50[condition->type][target->type](condition, target);
        if (result != (condition->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1411c2aa0

// @f4 0x1411c2b10
namespace f4m_1411c2b10 {
void FUN_140011500(void* target);

int32_t FUN_1411c2b10(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_1411c2b10

// @f4 0x1411c2b40
namespace f4m_1411c2b40 {
void FUN_1400115b0(void* target);

int32_t FUN_1411c2b40(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_1411c2b40
