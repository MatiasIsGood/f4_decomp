// src/f4staging/f4blk_1411c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1411c7000
namespace f4m_1411c7000 {
// src: RTTI vtable ??_7?$CombatBehaviorTreeNodeObject@VCombatBehaviorAttackFromCover@@@@6B@
// The node is allocated from the combat behavior tree node memory manager, then constructed
// in place with the attack-from-cover vtable.

extern "C" {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void* DAT_142d789b8;

void FUN_141b0f450(void* manager, int* guard);
void* FUN_141b0efd0(void* manager, unsigned long size, unsigned long align, unsigned long alignment);
void* FUN_1410cb900(void* node);
}

struct AttackFromCoverNode {
    void* vtable;
    unsigned char rest[0x20];
};

// Creates a combat behavior tree node for attacking from cover.
AttackFromCoverNode* CreateAttackFromCoverNode()  // src: RTTI vtable of CombatBehaviorTreeNodeObject<CombatBehaviorAttackFromCover>
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }

    AttackFromCoverNode* node = (AttackFromCoverNode*)FUN_141b0efd0(DAT_1438cc980, sizeof(AttackFromCoverNode), 0, 0);
    if (node) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d789b8;
        return node;
    }
    return 0;
}
}   // namespace f4m_1411c7000

// @f4 0x1411c7070
namespace f4m_1411c7070 {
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

class CombatBehaviorBlindFireFromCover;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBlindFireFromCover>::Create();
}   // namespace f4m_1411c7070

// @f4 0x1411c70e0
namespace f4m_1411c70e0 {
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

class CombatBehaviorChangeCoverDirection;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverDirection>::Create();
}   // namespace f4m_1411c70e0

// @f4 0x1411c7150
namespace f4m_1411c7150 {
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

class CombatBehaviorChangeCoverPosition;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverPosition>::Create();
}   // namespace f4m_1411c7150

// @f4 0x1411c71c0
namespace f4m_1411c71c0 {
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

class CombatBehaviorChangeCoverStance;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverStance>::Create();
}   // namespace f4m_1411c71c0

// @f4 0x1411c7230
namespace f4m_1411c7230 {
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

class CombatBehaviorCoverAdvance;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCoverAdvance>::Create();
}   // namespace f4m_1411c7230

// @f4 0x1411c72a0
namespace f4m_1411c72a0 {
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

class CombatBehaviorCoverFlank;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCoverFlank>::Create();
}   // namespace f4m_1411c72a0

// @f4 0x1411c7310
namespace f4m_1411c7310 {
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

class CombatBehaviorCoverPairedRush;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCoverPairedRush>::Create();
}   // namespace f4m_1411c7310

// @f4 0x1411c7380
namespace f4m_1411c7380 {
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

class CombatBehaviorCoverRush;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCoverRush>::Create();
}   // namespace f4m_1411c7380

// @f4 0x1411c73f0
namespace f4m_1411c73f0 {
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

class CombatBehaviorFindCover;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindCover>::Create();
}   // namespace f4m_1411c73f0

// @f4 0x1411c7460
namespace f4m_1411c7460 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* const DAT_142d791f8[];
    void FUN_141b0f450(void* mm, uint32_t* state);
    void* FUN_141b0efd0(void* mm, size_t size, uint32_t align, bool aligned);
    void FUN_1410cb900(void* p);
}

struct NewObj_1411c7460 {
    const void* vtbl;
    uint64_t pad08[4];
    uint64_t a;
    uint64_t b;
};


struct Src_1411c7460 {
    uint64_t a;
    uint64_t b;

    // src: reasoned name
    void* CreateClone_1411c7460();
};


// Allocates a 0x38-byte object, runs base ctor, sets vtable, and copies pair fields.
void* Src_1411c7460::CreateClone_1411c7460()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    NewObj_1411c7460* obj = (NewObj_1411c7460*)FUN_141b0efd0(DAT_1438cc980, 0x38, 0, false);
    if (obj) {
        FUN_1410cb900(obj);
        obj->vtbl = DAT_142d791f8;
        obj->a = a;
        obj->b = b;
        return obj;
    }
    return NULL;
}
}   // namespace f4m_1411c7460

// @f4 0x1411c74f0
namespace f4m_1411c74f0 {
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

class CombatBehaviorIgnoreFailure;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorIgnoreFailure>::Create();
}   // namespace f4m_1411c74f0

// @f4 0x1411c7560
namespace f4m_1411c7560 {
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

class CombatBehaviorLoop;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorLoop>::Create();
}   // namespace f4m_1411c7560

// @f4 0x1411c75d0
namespace f4m_1411c75d0 {
struct MemoryManager;
struct BehaviorNode
{
    const void* dispatch;
    void* configuration;
    BehaviorNode* parent;
    const char* name;
    uint32_t flags;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d787d8[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BehaviorNode* FUN_1410cb900(BehaviorNode* node);

BehaviorNode* FUN_1411c75d0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    BehaviorNode* node = static_cast<BehaviorNode*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(BehaviorNode), 0, false));
    if (node)
    {
        FUN_1410cb900(node);
        node->dispatch = DAT_142d787d8;
        return node;
    }
    return 0;
}
}   // namespace f4m_1411c75d0

// @f4 0x1411c7640
namespace f4m_1411c7640 {
struct MemoryManager;
struct GameSetting;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d78838[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct WaitDurationExpression
{
    float (*evaluate)(GameSetting* setting);
    GameSetting* setting;
};

struct WaitBehindCoverNode
{
    const void** dispatch;
    const char* name;
    void* parent;
    void* children;
    uint32_t childCount;
    WaitDurationExpression duration;
};

void FUN_1410cb900(WaitBehindCoverNode* node);

WaitBehindCoverNode* FUN_1411c7640(const WaitDurationExpression& duration)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    WaitBehindCoverNode* node = static_cast<WaitBehindCoverNode*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(WaitBehindCoverNode), 0, false));

    if (node)
    {
        FUN_1410cb900(node);
        node->dispatch = DAT_142d78838;
        node->duration = duration;
        return node;
    }
    return 0;
}
}   // namespace f4m_1411c7640

// @f4 0x1411c76f0
namespace f4m_1411c76f0 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void FUN_1411cbab0(uint8_t* data);

void FUN_1411c76f0(Object* object)
{
    FUN_1411cbab0(object->data + (object->count - 0x20));
    object->count += -0x20;
}
}   // namespace f4m_1411c76f0

// @f4 0x1411c7720
namespace f4m_1411c7720 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void FUN_1411cbab0(uint8_t* data);

void FUN_1411c7720(Object* object)
{
    FUN_1411cbab0(object->data + (object->count - 0x20));
    object->count += -0x20;
}
}   // namespace f4m_1411c7720

// @f4 0x1411c7760
namespace f4m_1411c7760 {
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



void FUN_1411c7760(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x20)));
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
    apArg1->mc += -0x20;
}
}   // namespace f4m_1411c7760

// @f4 0x1411c77d0
namespace f4m_1411c77d0 {
struct Buffer
{
    uint64_t data;
    uint8_t unknown008[4];
    uint32_t used;
};

struct AllocationInfo
{
    uint8_t unknown000[0x18];
    uint32_t blockSize;
};

const AllocationInfo* FUN_1411d50b0();

void FUN_1411cbbf0(uint64_t destination);

void FUN_1411c77d0(Buffer* object)
{
    const AllocationInfo* info = FUN_1411d50b0();
    uint32_t block = (info->blockSize + 3) & 0xfffffffc;
    block += 0x28;
    uint64_t destination = object->data + (object->used - block);
    FUN_1411cbbf0(destination);
    uint32_t shrink = (block + 3) & 0xfffffffc;
    object->used -= shrink;
}
}   // namespace f4m_1411c77d0

// @f4 0x1411c7810
namespace f4m_1411c7810 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void FUN_1411cbd00(uint8_t* data);

void FUN_1411c7810(Object* object)
{
    FUN_1411cbd00(object->data + (object->count - 0x38));
    object->count += -0x38;
}
}   // namespace f4m_1411c7810

// @f4 0x1411c7840
namespace f4m_1411c7840 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void FUN_1411cbd00(uint8_t* data);

void FUN_1411c7840(Object* object)
{
    FUN_1411cbd00(object->data + (object->count - 0x38));
    object->count += -0x38;
}
}   // namespace f4m_1411c7840

// @f4 0x1411c7870
namespace f4m_1411c7870 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void FUN_1411c7870(PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_1411c7870

// @f4 0x1411c78a0
namespace f4m_1411c78a0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct Obj_1411c78a0
{
    virtual void v0();
    virtual void Destroy();
    uint32_t refCount;
};

struct Elem_1411c78a0
{
    Obj_1411c78a0* a;
    Obj_1411c78a0* b;
    uint64_t extra;
};

struct Stack_1411c78a0
{
    char* data;
    uint32_t pad8;
    uint32_t size;
    void FUN_1411c78a0();
};

static inline void Release_1411c78a0(Obj_1411c78a0* o)
{
    if (o && AtomicDecrement((long*)&o->refCount) == 0)
        o->Destroy();
}

void Stack_1411c78a0::FUN_1411c78a0()
{
    Elem_1411c78a0* e = (Elem_1411c78a0*)(data + (size - 0x18));
    Release_1411c78a0(e->b);
    Release_1411c78a0(e->a);
    size -= 0x18;
}
}   // namespace f4m_1411c78a0

// @f4 0x1411c7900
namespace f4m_1411c7900 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void FUN_1411cbd00(uint8_t* data);

void FUN_1411c7900(Object* object)
{
    FUN_1411cbd00(object->data + (object->count - 0x38));
    object->count += -0x38;
}
}   // namespace f4m_1411c7900

// @f4 0x1411c7950
namespace f4m_1411c7950 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void FUN_1411cbda0(uint8_t* data);

void FUN_1411c7950(Object* object)
{
    FUN_1411cbda0(object->data + (object->count - 0x20));
    object->count += -0x20;
}
}   // namespace f4m_1411c7950

// @f4 0x1411c7980
namespace f4m_1411c7980 {
// Base node of a behavior tree: only its vtable pointer is used here.
struct CombatBehaviorTreeNode
{
    void* vtable;          // +0x00
    char  baseFields[0x20]; // +0x08
};

// Expression that wraps a member-function pointer to evaluate.
struct CombatBehaviorExpression
{
    void* Function; // +0x00
};

// Node that evaluates one expression.
struct CombatBehaviorEvaluateFunctionNode : CombatBehaviorTreeNode
{
    void* Value; // +0x28
};

// src: PDB 1.10.155
void FUN_141b0f450(void* apInitState, unsigned int* apInitFence);
void* FUN_141b0efd0(void* apAllocator, unsigned int auiSize, unsigned int auiAlignment, bool abUnused);
void FUN_1410cb900(void* apNode);

extern const unsigned char DAT_142d78ad8[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PDB 1.10.155 - CombatBehaviorTree::EvaluateFunction<...>
void* FUN_1411c7980(CombatBehaviorExpression* arFunction)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    CombatBehaviorEvaluateFunctionNode* node =
        (CombatBehaviorEvaluateFunctionNode*)FUN_141b0efd0(DAT_1438cc980, 0x30, 0, false);
    if (node != nullptr)
    {
        FUN_1410cb900(node);
        node->vtable = (void*)DAT_142d78ad8;
        node->Value = arFunction->Function;
        return node;
    }
    return nullptr;
}
}   // namespace f4m_1411c7980

// @f4 0x1411c7a00
namespace f4m_1411c7a00 {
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
int FUN_1411c7a00(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_1411c7a00

// @f4 0x1411c7a50
namespace f4m_1411c7a50 {
struct Elem_1411c7a50
{
    uint64_t pad0;
    uint16_t id;
    uint8_t pad[14];
};

struct Array_1411c7a50
{
    Elem_1411c7a50* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

int FUN_1411c7a50(Array_1411c7a50* arr, const uint16_t* key, uint32_t start)
{
    int found = -1;
    uint32_t i = start;
    for (; i < arr->size && found == -1; ++i)
    {
        if (arr->data[i].id == *key)
            found = i;
    }
    return found;
}
}   // namespace f4m_1411c7a50

// @f4 0x1411c7aa0
namespace f4m_1411c7aa0 {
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
int FUN_1411c7aa0(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_1411c7aa0

// @f4 0x1411c7af0
namespace f4m_1411c7af0 {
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
int FUN_1411c7af0(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_1411c7af0

// @f4 0x1411c7b40
namespace f4m_1411c7b40 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_0d7a2012b669a1efeae486b1d1347a0b_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest0d7a2012b669a1efeae486b1d1347a0b {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_0d7a2012b669a1efeae486b1d1347a0b_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_1411c7b40(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_1411c7b40<ShapeTest0d7a2012b669a1efeae486b1d1347a0b>(ShapeTest0d7a2012b669a1efeae486b1d1347a0b& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1411c7b40

// @f4 0x1411c7c10
namespace f4m_1411c7c10 {
struct Form_1411c7c10
{
    char pad00[0x1a];
    uint8_t type;                     // 0x1a
};

struct Entry_1411c7c10
{
    Form_1411c7c10* form;             // 0x00
    char pad08[0x10];
    uint32_t id;                      // 0x18
    char pad1c[0x28 - 0x1c];
};

struct Node_1411c7c10
{
    char pad00[8];
    void* target;                     // 0x08
};

struct Holder2_1411c7c10
{
    Node_1411c7c10* node;
};

struct Query_1411c7c10
{
    const uint8_t* type;              // 0x00
    Holder2_1411c7c10** source;       // 0x08
};

struct EntryArray_1411c7c10
{
    Entry_1411c7c10* data;            // 0x00
    char pad08[8];
    uint32_t size;                    // 0x10

    Entry_1411c7c10* begin() { return size == 0 ? 0 : data; }
    Entry_1411c7c10* end() { return size == 0 ? 0 : data + size; }

    int FUN_1411c7c10(Query_1411c7c10* query);
};

extern float DAT_143720948;
float FUN_140d8ea70(void* target, uint32_t id);

int EntryArray_1411c7c10::FUN_1411c7c10(Query_1411c7c10* query)
{
    Entry_1411c7c10* it = begin();
    Entry_1411c7c10* last = end();
    int result = 1;
    while (it != last)
    {
        if (it->form->type == *query->type)
        {
            float limit = DAT_143720948;
            void* target = (*query->source)->node->target;
            float value = FUN_140d8ea70(target, it->id);
            result = !(limit > value);
        }
        else
        {
            result = 1;
        }
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1411c7c10

// @f4 0x1411c7cd0
namespace f4m_1411c7cd0 {
// FUN_1411c7cd0: hands each item of an array whose object has the filter's type to FUN_1411c4630 with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t FUN_1411c4630(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? FUN_1411c4630(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t FUN_1411c7cd0(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_1411c7cd0(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1411c7cd0

// @f4 0x1411c7d70
namespace f4m_1411c7d70 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_5e06a2874019c318780fa75d56356dd9_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest5e06a2874019c318780fa75d56356dd9 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_5e06a2874019c318780fa75d56356dd9_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_1411c7d70(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_1411c7d70<ShapeTest5e06a2874019c318780fa75d56356dd9>(ShapeTest5e06a2874019c318780fa75d56356dd9& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1411c7d70

// @f4 0x1411c7ee0
namespace f4m_1411c7ee0 {
struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    uint8_t pad28[0x8];
    unsigned int m30;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
    uint8_t pad8[0x18];
    unsigned char m20;
    uint8_t pad21[0xaf];
    unsigned char md0;
};

struct Actor
{
    void** m0;
    int* m8;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj20
{
    void* m0;
    void* volatile m8;
};

extern float DAT_1437211e8;
extern float DAT_145ada1f8;
void* FUN_140023740(void*, void*);
unsigned char FUN_140dab700(void*, void*, float);
unsigned char FUN_140dff2b0(void*);

static inline Object2* GetSmartPointer(int handle)
{
    StackObj20 tmp;
    tmp.m0 = 0;
    FUN_140023740(&handle, &tmp.m0);
    Object2* spmember = (Object2*)tmp.m0;
    tmp.m8 = spmember;
    return spmember;
}

int FUN_1411c7ee0(Object* arFunctor, Actor* apIgnoreMember, void* apArg1)
{
    unsigned int i = 0;
    if (arFunctor->m30 > i)
    {
        do
        {
            Object2* spmember = GetSmartPointer(*(int*)((uint8_t*)arFunctor->m20 + (((unsigned __int64)i) * 3) * 8));
            if (spmember != 0)
            {
                unsigned char result2 = FUN_140dff2b0(spmember);
                if (result2 != 0)
                {
                    unsigned char result3 = spmember->vf192(0);
                    if (result3 == 0 && (void*)spmember != (void*)apArg1)
                    {
                        void* hoist0 = apIgnoreMember->m0[1];
                        unsigned char result4 = FUN_140dab700(hoist0, &spmember->md0, DAT_145ada1f8 * DAT_1437211e8);
                        if (result4 != 0)
                        {
                            ++apIgnoreMember->m8[0];
                        }
                    }
                }
                Object6* sub = (Object6*)&spmember->m20;
                long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result5 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
            }
            ++i;
        } while (i < arFunctor->m30);
    }
    return 1;
}
}   // namespace f4m_1411c7ee0

// @f4 0x1411c7ff0
namespace f4m_1411c7ff0 {
void FUN_1411c81c0(void* owner, uint8_t kind, void* argument);   // the general form

// src: the function's name is not known. FUN_1411c81c0 with kind 0x2B and the address of a pointer to the second argument.
void FUN_1411c7ff0(void* owner, void* value)
{
    void* copy = value;
    void* pointer = &copy;
    FUN_1411c81c0(owner, 0x2b, &pointer);
}
}   // namespace f4m_1411c7ff0
