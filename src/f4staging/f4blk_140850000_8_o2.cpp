// src/f4staging/f4blk_140850000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140858050
namespace f4m_140858050 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBackoff;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBackoff>::Create();
}   // namespace f4m_140858050

// @f4 0x1408580c0
namespace f4m_1408580c0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorChargePast;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChargePast>::Create();
}   // namespace f4m_1408580c0

// @f4 0x1408581b0
namespace f4m_1408581b0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCircle;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCircle>::Create();
}   // namespace f4m_1408581b0

// @f4 0x140858220
namespace f4m_140858220 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFallback;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFallback>::Create();
}   // namespace f4m_140858220

// @f4 0x140858290
namespace f4m_140858290 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFlipDynamicObject;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFlipDynamicObject>::Create();
}   // namespace f4m_140858290

// @f4 0x140858300
namespace f4m_140858300 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorForceFail;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorForceFail>::Create();
}   // namespace f4m_140858300

// @f4 0x140858370
namespace f4m_140858370 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char DAT_142d0b948;

// A behaviour-tree node: its vtable and the value copied from the caller.
struct CombatBehaviorTreeNode {
    const void* vtable;
    uint8_t gap_08[0x20];
    uint32_t value;
};

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void FUN_1410cb900(CombatBehaviorTreeNode* node);

// Allocates a 0x30-byte node, runs the base initialiser on it, installs the node's vtable and copies a value.
CombatBehaviorTreeNode* FUN_140858370(const uint32_t* value)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0)
    {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d0b948;
        node->value = *value;
        return node;
    }

    return 0;
}
}   // namespace f4m_140858370

// @f4 0x1408583f0
namespace f4m_1408583f0 {
struct MemoryManager;

struct BehaviorNode
{
    const void* dispatchTable;
    void* configuration;
    BehaviorNode* parent;
    const char* name;
    uint32_t flags;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d0ac18[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BehaviorNode* FUN_1410cb900(BehaviorNode* node);

BehaviorNode* FUN_1408583f0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    BehaviorNode* node = static_cast<BehaviorNode*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(BehaviorNode), 0, false));
    if (node)
    {
        FUN_1410cb900(node);
        node->dispatchTable = DAT_142d0ac18;
        return node;
    }
    return 0;
}
}   // namespace f4m_1408583f0

// @f4 0x140858460
namespace f4m_140858460 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorReposition;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorReposition>::Create();
}   // namespace f4m_140858460

// @f4 0x1408584d0
namespace f4m_1408584d0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorSequence;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorSequence>::Create();
}   // namespace f4m_1408584d0

// @f4 0x140858540
namespace f4m_140858540 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142d0af28[];
void FUN_1410cb900(void*);
void FUN_141b0f450(void*, void*);

void* FUN_140858540(void** apArg1, uint8_t* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* node = DAT_1438cc980.Allocate(0x38, 0, false);
    if (node)
    {
        FUN_1410cb900(node);
        ((void**)node)[0] = (void*)DAT_142d0af28;
        *(void**)((uint8_t*)node + 0x28) = *apArg1;
        *((uint8_t*)node + 0x30) = *apArg2;
        return node;
    }
    return node;
}
}   // namespace f4m_140858540

// @f4 0x1408585e0
namespace f4m_1408585e0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorSideswipe;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorSideswipe>::Create();
}   // namespace f4m_1408585e0

// @f4 0x140858650
namespace f4m_140858650 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorSprintAway;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorSprintAway>::Create();
}   // namespace f4m_140858650

// @f4 0x1408586c0
namespace f4m_1408586c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
// Vtable of the behaviour-tree node class.
extern char DAT_142d0b888;

// A behaviour-tree node; only its vtable pointer is touched here.
struct BehaviorTreeNode {
    const void* vtable;
};

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void FUN_1410cb900(BehaviorTreeNode* node);

// Allocates a 0x28-byte node, runs the base initialiser on it and installs the node's vtable.
BehaviorTreeNode* FUN_1408586c0()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    BehaviorTreeNode* node = static_cast<BehaviorTreeNode*>(FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, false));
    if (node != 0)
    {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d0b888;
        return node;
    }

    return 0;
}
}   // namespace f4m_1408586c0

// @f4 0x140858730
namespace f4m_140858730 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
// Vtable of the behaviour-tree node class.
extern char DAT_142d0b1c8;

// A behaviour-tree node; only its vtable pointer is touched here.
struct BehaviorTreeNode {
    const void* vtable;
};

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void FUN_1410cb900(BehaviorTreeNode* node);

// Allocates a 0x28-byte node, runs the base initialiser on it and installs the node's vtable.
BehaviorTreeNode* FUN_140858730()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    BehaviorTreeNode* node = static_cast<BehaviorTreeNode*>(FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, false));
    if (node != 0)
    {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d0b1c8;
        return node;
    }

    return 0;
}
}   // namespace f4m_140858730

// @f4 0x1408587a0
namespace f4m_1408587a0 {
extern "C" void FUN_141b0f450(void* owner, void* lock);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t a3, bool a4);
extern "C" void FUN_1410cb900(void* object);
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_142d0b408[];

// src: reasoned name — a combat behavior tree node object.
struct Obj
{
    void* m_pVtable;       // 0x00
    uint8_t m_auGap08[0x20];
    int32_t m_iField28;    // 0x28
    int32_t m_iField2c;    // 0x2c
};

// src: reasoned name — creates the node object.
Obj* FUN_1408587a0(int32_t* a1, int32_t* a2)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    Obj* object = (Obj*)FUN_141b0efd0(DAT_1438cc980, 0x30, 0, false);
    if (object)
    {
        FUN_1410cb900(object);
        object->m_pVtable = DAT_142d0b408;
        object->m_iField28 = *a1;
        object->m_iField2c = *a2;
        return object;
    }
    return NULL;
}
}   // namespace f4m_1408587a0

// @f4 0x140858830
namespace f4m_140858830 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d0b528[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

enum class PathSpeed : uint32_t;

struct WithdrawNode
{
    const void* const* dispatchTable;
    uint64_t nodeState[4];
    PathSpeed withdrawSpeed;
    PathSpeed returnSpeed;
    bool allowFallback;

    void FUN_1410cb900();
};

WithdrawNode* FUN_140858830(const PathSpeed& withdrawSpeed, const PathSpeed& returnSpeed,
                            const bool& allowFallback)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    WithdrawNode* node = static_cast<WithdrawNode*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(WithdrawNode), 0, false));
    if (node)
    {
        node->FUN_1410cb900();
        node->dispatchTable = DAT_142d0b528;
        node->withdrawSpeed = withdrawSpeed;
        node->returnSpeed = returnSpeed;
        node->allowFallback = allowFallback;
    }
    return node;
}
}   // namespace f4m_140858830

// @f4 0x1408588e0
namespace f4m_1408588e0 {
struct Object;
struct Object2;

struct Object
{
    void* __restrict m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410c7810(void*, Object2*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1408588e0(Object* apArg1)
{
    auto t1 = (uint8_t*)apArg1->m0;
    Object2* sub = (Object2*)(t1 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x20)));
    if (sub->m8 != 0)
    {
        void* value2 = sub->m8;
        FUN_1410c7810(sub->m8, sub);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value2, 0);
    }
    apArg1->mc += -0x20;
}
}   // namespace f4m_1408588e0

// @f4 0x140858970
namespace f4m_140858970 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void FUN_140858970(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x18)));
    if (sub->m8 != 0)
    {
        Object3* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg1->mc += -0x18;
}
}   // namespace f4m_140858970

// @f4 0x1408589d0
namespace f4m_1408589d0 {
// src: reasoned name. A 0x20-byte element of a byte stack; 0x1408633d0 destroys one.
struct StackElement_1408633d0 {
    char bytes[0x20];

    void FUN_1408633d0();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x20-byte element and pops it.
void FUN_1408589d0(ByteStack* stack)
{
    reinterpret_cast<StackElement_1408633d0*>(stack->block + (stack->used - 0x20))->FUN_1408633d0();
    stack->used -= 0x20;
}
}   // namespace f4m_1408589d0

// @f4 0x140858a60
namespace f4m_140858a60 {
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void DeleteThis();
    volatile long referenceCount;
};

struct ObjectStackEntry {
    RefCountedObject* object;
    uintptr_t metadata;

    ~ObjectStackEntry()
    {
        RefCountedObject* current = object;
        if (current && _InterlockedDecrement(&current->referenceCount) == 0)
            current->DeleteThis();
    }
};

struct ObjectStack {
    uint8_t* storage;
    uint32_t capacityBytes;
    uint32_t usedBytes;
    void FUN_140858a60();
};

void ObjectStack::FUN_140858a60()
{
    uint32_t offset = usedBytes - sizeof(ObjectStackEntry);
    ObjectStackEntry* entry = reinterpret_cast<ObjectStackEntry*>(storage + offset);
    entry->~ObjectStackEntry();
    usedBytes -= sizeof(ObjectStackEntry);
}
}   // namespace f4m_140858a60

// @f4 0x140858a90
namespace f4m_140858a90 {
// src: reasoned name. A 0x40-byte element of a byte stack; 0x1408634b0 destroys one.
struct StackElement_1408634b0 {
    char bytes[0x40];

    void FUN_1408634b0();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x40-byte element and pops it.
void FUN_140858a90(ByteStack* stack)
{
    reinterpret_cast<StackElement_1408634b0*>(stack->block + (stack->used - 0x40))->FUN_1408634b0();
    stack->used -= 0x40;
}
}   // namespace f4m_140858a90

// @f4 0x140858ac0
namespace f4m_140858ac0 {
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void DeleteThis();
    volatile long referenceCount;
};

struct ObjectStackEntry {
    RefCountedObject* object;
    uintptr_t metadata;

    ~ObjectStackEntry()
    {
        RefCountedObject* current = object;
        if (current && _InterlockedDecrement(&current->referenceCount) == 0)
            current->DeleteThis();
    }
};

struct ObjectStack {
    uint8_t* storage;
    uint32_t capacityBytes;
    uint32_t usedBytes;
    void FUN_140858ac0();
};

void ObjectStack::FUN_140858ac0()
{
    uint32_t offset = usedBytes - sizeof(ObjectStackEntry);
    ObjectStackEntry* entry = reinterpret_cast<ObjectStackEntry*>(storage + offset);
    entry->~ObjectStackEntry();
    usedBytes -= sizeof(ObjectStackEntry);
}
}   // namespace f4m_140858ac0

// @f4 0x140858af0
namespace f4m_140858af0 {
extern "C" void* FUN_140879730(void* self);
extern "C" void FUN_140846590(void* ptr);

extern "C" void FUN_140858af0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* info = FUN_140879730(self);
    uint32_t size = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(info) + 0x18);
    uint32_t aligned = (size + 3) & 0xFFFFFFFC;
    uint32_t total = aligned + 0x70;
    uint32_t offset = *reinterpret_cast<uint32_t*>(p + 0xC) - total;
    FUN_140846590(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(p)) + offset);
    *reinterpret_cast<uint32_t*>(p + 0xC) -= (total + 3) & 0xFFFFFFFC;
}
}   // namespace f4m_140858af0

// @f4 0x140858b30
namespace f4m_140858b30 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedStackObject {
public:
    virtual ~RefCountedStackObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        RefCountedStackObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    RefCountedStackObject* object;  // 00
};

// src: reasoned name (one instance of a template). Destroys the top 0x18-byte entry, which releases the object it
// holds, then pops it.
void FUN_140858b30(EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x18))->~ObjectStackEntry();
    stack->top -= 0x18;
}
}   // namespace f4m_140858b30

// @f4 0x140858b60
namespace f4m_140858b60 {
// src: reasoned name. A 0x40-byte element of a byte stack; 0x140863590 destroys one.
struct StackElement_140863590 {
    char bytes[0x40];

    void FUN_140863590();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x40-byte element and pops it.
void FUN_140858b60(ByteStack* stack)
{
    reinterpret_cast<StackElement_140863590*>(stack->block + (stack->used - 0x40))->FUN_140863590();
    stack->used -= 0x40;
}
}   // namespace f4m_140858b60

// @f4 0x140858bc0
namespace f4m_140858bc0 {
// src: reasoned name. A 0x20-byte element of a byte stack; 0x1408633d0 destroys one.
struct StackElement_1408633d0 {
    char bytes[0x20];

    void FUN_1408633d0();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x20-byte element and pops it.
void FUN_140858bc0(ByteStack* stack)
{
    reinterpret_cast<StackElement_1408633d0*>(stack->block + (stack->used - 0x20))->FUN_1408633d0();
    stack->used -= 0x20;
}
}   // namespace f4m_140858bc0

// @f4 0x140858c10
namespace f4m_140858c10 {
// src: reasoned name. A 0x38-byte element of a byte stack; 0x140863640 destroys one.
struct StackElement_140863640 {
    char bytes[0x38];

    void FUN_140863640();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x38-byte element and pops it.
void FUN_140858c10(ByteStack* stack)
{
    reinterpret_cast<StackElement_140863640*>(stack->block + (stack->used - 0x38))->FUN_140863640();
    stack->used -= 0x38;
}
}   // namespace f4m_140858c10

// @f4 0x140858c40
namespace f4m_140858c40 {
// src: reasoned name. A 0x18-byte element of a byte stack; 0x140863720 destroys one.
struct StackElement_140863720 {
    char bytes[0x18];

    void FUN_140863720();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x18-byte element and pops it.
void FUN_140858c40(ByteStack* stack)
{
    reinterpret_cast<StackElement_140863720*>(stack->block + (stack->used - 0x18))->FUN_140863720();
    stack->used -= 0x18;
}
}   // namespace f4m_140858c40

// @f4 0x140858c70
namespace f4m_140858c70 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedStackObject {
public:
    virtual ~RefCountedStackObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        RefCountedStackObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    RefCountedStackObject* object;  // 00
};

// src: reasoned name (one instance of a template). Destroys the top 0x8-byte entry, which releases the object it
// holds, then pops it.
void FUN_140858c70(EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x8))->~ObjectStackEntry();
    stack->top -= 0x8;
}
}   // namespace f4m_140858c70

// @f4 0x140858ca0
namespace f4m_140858ca0 {
// src: reasoned name. A 0x30-byte element of a byte stack; 0x140863820 destroys one.
struct StackElement_140863820 {
    char bytes[0x30];

    void FUN_140863820();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x30-byte element and pops it.
void FUN_140858ca0(ByteStack* stack)
{
    reinterpret_cast<StackElement_140863820*>(stack->block + (stack->used - 0x30))->FUN_140863820();
    stack->used -= 0x30;
}
}   // namespace f4m_140858ca0

// @f4 0x140858cd0
namespace f4m_140858cd0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern const void* const DAT_142d0b228[];

struct Object_140858cd0
{
    const void* const* vtable; 
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct MemberFuncData_140858cd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);
void FUN_1410cb900(Object_140858cd0* node);

Object_140858cd0* FUN_140858cd0(MemberFuncData_140858cd0* data)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    Object_140858cd0* node = (Object_140858cd0*)FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, 0);
    if (node)
    {
        FUN_1410cb900(node);
        node->vtable = DAT_142d0b228;
        node->unk28 = data->unk00;
        node->unk30 = data->unk08;
        node->unk38 = data->unk10;

        return node;
    }

    return 0;
}
}   // namespace f4m_140858cd0

// @f4 0x140858d60
namespace f4m_140858d60 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* const DAT_142d0af88[];
    void FUN_141b0f450(void* mm, uint32_t* state);
    void* FUN_141b0efd0(void* mm, size_t size, uint32_t align, bool aligned);
    void FUN_1410cb900(void* p);
}

struct NewObj_140858d60 {
    const void* vtbl;
    uint64_t pad08[4];
    uint64_t a;
    uint64_t b;
};


struct Src_140858d60 {
    uint64_t a;
    uint64_t b;

    // src: reasoned name
    void* CreateClone_140858d60();
};


// Allocates a 0x38-byte object, runs base ctor, sets vtable, and copies pair fields.
void* Src_140858d60::CreateClone_140858d60()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    NewObj_140858d60* obj = (NewObj_140858d60*)FUN_141b0efd0(DAT_1438cc980, 0x38, 0, false);
    if (obj) {
        FUN_1410cb900(obj);
        obj->vtbl = DAT_142d0af88;
        obj->a = a;
        obj->b = b;
        return obj;
    }
    return NULL;
}
}   // namespace f4m_140858d60

// @f4 0x140858df0
namespace f4m_140858df0 {
struct SearchEntry
{
    uint64_t key;
    uint16_t subKey;
    uint8_t unknown00A[0x6];
    uint32_t value;
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t key;
    uint16_t subKey;
    uint8_t unknown00A[0x6];
    uint32_t value;
};

int FUN_140858df0(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    uint32_t index = startIndex;
    for (; index < count; ++index)
    {
        if (result != -1)
            break;
        if (object->entries[index].key == target->key &&
            object->entries[index].subKey == target->subKey &&
            object->entries[index].value == target->value)
            result = index;
    }
    return result;
}
}   // namespace f4m_140858df0

// @f4 0x140858e50
namespace f4m_140858e50 {
struct Entry
{
    uint8_t unknown000[0x8];
    uint16_t value;
    uint8_t unknown00A[0xE];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int FUN_140858e50(Container* object, uint16_t* searchValue, unsigned int startIndex)
{
    int result = -1;
    uint32_t count = object->count;
    unsigned int index = startIndex;
    for (; index < count; ++index)
    {
        if (result != -1)
            break;
        if (object->entries[index].value == *searchValue)
            result = (int)index;
    }
    return result;
}
}   // namespace f4m_140858e50

// @f4 0x140858ea0
namespace f4m_140858ea0 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int FUN_140858ea0(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_140858ea0

// @f4 0x140858ef0
namespace f4m_140858ef0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8FromIndex_140858ef0(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140858ef0

// @f4 0x140858f40
namespace f4m_140858f40 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8FromIndex_140858f40(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140858f40

// @f4 0x140858f90
namespace f4m_140858f90 {
// A pair of values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class ScrapHeap;

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator>
template <>
class BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

namespace TupleUtils {
// Orders two pairs by their first values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    int32_t operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
    {
        if (a.first > b.first) {
            return 1;
        }
        if (b.first > a.first) {
            return -1;
        }
        return 0;
    }
};
}

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSTTuple<float, BSTTuple<uint32_t, bool>>, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator, BSTTuple<float, BSTTuple<uint32_t, bool>>>(BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator>& array, BSTTuple<float, BSTTuple<uint32_t, bool>>& key, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<uint32_t, bool>>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSTTuple<float, BSTTuple<uint32_t, bool>>& item = static_cast<BSTTuple<float, BSTTuple<uint32_t, bool>>*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_140858f90
