// src/f4staging/f4blk_1410e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1410e60f0
namespace f4m_1410e60f0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1410e60f0;

struct Flags_FUN_1410e60f0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1410e60f0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1410e60f0* self, Flags_FUN_1410e60f0 flags); // 0xA8
};

struct Made_FUN_1410e60f0
{
	MadeVtbl_FUN_1410e60f0* vtbl;
};

struct Counted_FUN_1410e60f0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1410e60f0
{
	uint8_t pad00[0x40];
	Counted_FUN_1410e60f0* counted; // 0x40
};

struct Source_FUN_1410e60f0
{
	uint8_t pad00[0x328];
	Holder_FUN_1410e60f0* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1410e60f0* source, Flags_FUN_1410e60f0 flags);
bool FUN_1411f96f0(Source_FUN_1410e60f0* source, Flags_FUN_1410e60f0 flags);
bool FUN_1403f4d70(Source_FUN_1410e60f0* source);
Made_FUN_1410e60f0* FUN_1410e8340(void* memory, Source_FUN_1410e60f0* source, void* target, void* extra, Flags_FUN_1410e60f0 flags);
Made_FUN_1410e60f0* FUN_1410e84e0(void* memory, Source_FUN_1410e60f0* source, void* target, void* extra, Flags_FUN_1410e60f0 flags);
Made_FUN_1410e60f0* FUN_1410e8410(void* memory, Source_FUN_1410e60f0* source, void* target, void* extra, Flags_FUN_1410e60f0 flags);
Made_FUN_1410e60f0* FUN_1410e85b0(void* memory, Source_FUN_1410e60f0* source, void* target, void* extra, Flags_FUN_1410e60f0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1410e60f0* FUN_1410e60f0(Source_FUN_1410e60f0* source, void* target, void* extra, Flags_FUN_1410e60f0 flags)
{
	Made_FUN_1410e60f0* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x100);
			made = memory ? FUN_1410e8340(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA8);
			made = memory ? FUN_1410e84e0(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0xC8);
			made = memory ? FUN_1410e8410(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x70);
			made = memory ? FUN_1410e85b0(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1410e60f0

// @f4 0x1410e62d0
namespace f4m_1410e62d0 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d68fb8;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, bool clear);
void FUN_1410cb900(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* FUN_1410e62d0(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d68fb8;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410e62d0

// @f4 0x1410e6360
namespace f4m_1410e6360 {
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

// src: RTTI
class CombatBehaviorContextAvoidThreat;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::Create();
}   // namespace f4m_1410e6360

// @f4 0x1410e6470
namespace f4m_1410e6470 {
struct Counted {
    virtual void Destroy(uint32_t flags);
    uint32_t refCount;
};

struct KeyPart {
    void* first;
    void* second;
};

struct ValuePart {
    void* first;
    void* second;
    void* third;
};

struct Request {
    Counted* handle;
    KeyPart key;
    ValuePart value;
};

struct Target {
    void* FUN_1410e60f0(Request* req, void** scratch);
    void* FUN_1410e6470(KeyPart* key, ValuePart* value);
};

void* Target::FUN_1410e6470(KeyPart* key, ValuePart* value)
{
    void* scratch;
    Request req;
    req.handle = 0;
    req.key = *key;
    req.value = *value;
    void* result = FUN_1410e60f0(&req, &scratch);
    if (req.handle) {
        if (_InterlockedDecrement((long*)&req.handle->refCount) == 0)
            req.handle->Destroy(1);
    }
    return result;
}
}   // namespace f4m_1410e6470

// @f4 0x1410e64e0
namespace f4m_1410e64e0 {
// src: RTTI
class Actor;
// src: RTTI
class CombatPath;

// src: RTTI
class CombatPathingGoalPolicy {
public:
    void* pSearch;
};

// src: RTTI
class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy {
public:
    float fCurrentThreatScore;
    float fActorHealth;
};

// src: RTTI
class CombatPathingRequest;

// src: RTTI
class CombatPathingSearchPolicy {
public:
    void* pSearch;
};

// src: RTTI
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: RTTI
class CombatPathDestination {
};

// src: RTTI
class CombatPathDestinationNone : public CombatPathDestination {
};

// src: PC_PDB_2019 CombatFlagsT<__int64>
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

// Reference-counted object owned by a path request.
struct RefCounted_1410e64e0 {
    virtual void Destroy_1410e64e0(int aFlags);
    long iRefCount;
};

// Intrusive pointer to a reference-counted object.
struct Object_1410e64e0 {
    RefCounted_1410e64e0* pObject;

    Object_1410e64e0() : pObject(0) {}
    ~Object_1410e64e0()
    {
        if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
            pObject->Destroy_1410e64e0(1);
    }
};

// src: PC_PDB_2019 CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>
template <class G, class S>
class CombatPathRequestGeneric {
public:
    Object_1410e64e0 spRequest;
    G GoalData;
    S SearchData;

    CombatPathRequestGeneric(const G& arGoal, const S& arSearch)
        : GoalData(arGoal), SearchData(arSearch) {}
};

// src: PC_PDB_2019 CombatPathUtilities
class CombatPathUtilities {
public:
    template <class G, class S, class D>
    static CombatPath* CreateGenericPath(Actor* apActor, const G& arGoalPolicy, const S& arSearchPolicy,
                                         const D& arDestination, CombatFlagsT<__int64> aParameters);

protected:
    // src: PC_PDB_2019 0x1410e60f0
    template <class R, class D>
    static CombatPath* CreateCombatPath(Actor* apActor, const R& arRequest, const D& arDestination,
                                        CombatFlagsT<__int64> aParameters) throw();
};

// src: PC_PDB_2019 0x1410e64e0
template <>
CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard,
                                                  CombatPathDestinationNone>(
    Actor* apActor, const CombatPathingGoalPolicyAvoidThreat& arGoalPolicy,
    const CombatPathingSearchPolicyStandard& arSearchPolicy, const CombatPathDestinationNone& arDestination,
    CombatFlagsT<__int64> aParameters)
{
    CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard> request(
        arGoalPolicy, arSearchPolicy);
    return CreateCombatPath(apActor, request, arDestination, aParameters);
}
}   // namespace f4m_1410e64e0

// @f4 0x1410e6560
namespace f4m_1410e6560 {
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

// src: RTTI
class NextChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorImmediateFallbackSelector;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::Create();
}   // namespace f4m_1410e6560

// @f4 0x1410e65d0
namespace f4m_1410e65d0 {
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

// src: RTTI
class CombatNewThreatEvent;
// src: RTTI
template <class Selector>
class CombatBehaviorWaitForEvent;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::Create();
}   // namespace f4m_1410e65d0

// @f4 0x1410e6640
namespace f4m_1410e6640 {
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

class CombatBehaviorAvoidThreat;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>::Create();
}   // namespace f4m_1410e6640

// @f4 0x1410e66b0
namespace f4m_1410e66b0 {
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

class CombatBehaviorAvoidThreatCover;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>::Create();
}   // namespace f4m_1410e66b0

// @f4 0x1410e6720
namespace f4m_1410e6720 {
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

class CombatBehaviorDodgeThreat;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>::Create();
}   // namespace f4m_1410e6720

// @f4 0x1410e6790
namespace f4m_1410e6790 {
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

class CombatBehaviorEvadeThreat;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>::Create();
}   // namespace f4m_1410e6790

// @f4 0x1410e6800
namespace f4m_1410e6800 {
// CombatBehaviorTreeNode: the base of every node in a combat behavior tree.  // src: PDB 1.10.155
struct CombatBehaviorTreeNode
{
    const void *pvfTable;                    // 0x00
    unsigned __int8 padName[0x8];           // 0x08  BSFixedString Name
    CombatBehaviorTreeNode *pParent;        // 0x10
    CombatBehaviorTreeNode **pChildArray;    // 0x18
    unsigned int uiChildCount;              // 0x20
};

// A node carrying one data member beyond the base node.  // src: PDB 1.10.155
template <class DataT>
struct CombatBehaviorTreeNodeObject1 : CombatBehaviorTreeNode
{
    DataT Data1; // 0x28
};

// CombatBehaviorTree: builds and owns the nodes of a combat behavior tree.  // src: PDB 1.10.155
namespace CombatBehaviorTree
{
    CombatBehaviorTreeNodeObject1<BSFixedString> *CreateObject(const BSFixedString *arData1);
}

// The reset-resource node this factory builds.  // src: PDB 1.10.155
typedef CombatBehaviorTreeNodeObject1<BSFixedString> CombatBehaviorResetResource;

// The node buffer shared by the behavior tree, guarded by the init fence next to it.
extern "C" unsigned char DAT_1438cc980[]; // combat behavior tree node buffer
extern "C" unsigned DAT_1438cce00;        // init fence: 2 when the buffer exists
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorResetResource, BSFixedString>.
extern "C" const void *DAT_142d68f58[];   // src: PDB 1.10.155

// MemoryManager::UpdateInitState, MemoryManager::Allocate.  // src: PDB 1.10.155
void FUN_141b0f450(void *apBuffer, unsigned *apInitFence);
void *FUN_141b0efd0(void *apBuffer, unsigned int aSize, unsigned int aAlign, bool aZero);
// CombatBehaviorTreeNode::CombatBehaviorTreeNode.  // src: PDB 1.10.155
void FUN_1410cb900(CombatBehaviorTreeNode *pThis);
// BSFixedString::BSFixedString.  // src: PDB 1.10.155
void FUN_141b41d70(BSFixedString *pThis, const BSFixedString *arRhs);

// Builds one reset-resource node from the supplied string data.
CombatBehaviorResetResource *CombatBehaviorTree::CreateObject(const BSFixedString *arData1)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    CombatBehaviorResetResource *node =
        (CombatBehaviorResetResource *)FUN_141b0efd0(DAT_1438cc980, 0x30u, 0u, false);
    if (node != nullptr)
    {
        FUN_1410cb900(node);
        node->pvfTable = DAT_142d68f58;
        FUN_141b41d70(&node->Data1, arData1);
        return node;
    }
    return node;
}
}   // namespace f4m_1410e6800

// @f4 0x1410e6890
namespace f4m_1410e6890 {
void FUN_1410ea1c0(void* item, void* replacement);

// A stack of 8-byte items kept in a byte buffer.
struct ByteStack {
    void FUN_1410e6890();

    char* buffer;
    uint32_t unk08;
    uint32_t used;
};

// Pops the top item: releases it, then drops its 8 bytes.
void ByteStack::FUN_1410e6890()
{
    FUN_1410ea1c0(buffer + (used - 8), 0);
    used -= 8;
}
}   // namespace f4m_1410e6890

// @f4 0x1410e68c0
namespace f4m_1410e68c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object5* m0; // +0x0
    Object4* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void FUN_1410e68c0(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x30)));
    if (sub->m10 != 0)
    {
        Object3* value2 = sub->m10;
        long count0 = _InterlockedDecrement((long*)&sub->m10->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m8 != 0)
    {
        Object4* value3 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value3->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object5* value4 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value4->vf1();
        }
    }
    apArg1->mc += -0x30;
}
}   // namespace f4m_1410e68c0

// @f4 0x1410e6940
namespace f4m_1410e6940 {
class Node {
public:
    virtual void vfunc00();
    virtual void Destroy();
    long refCount;
};

class Handle {
public:
    virtual ~Handle();
    long refCount;
};

struct Entry {
    Node* node;
    Handle* handle;
    void* extra;
};

struct EntryStack {
    char* data;
    uint32_t field08;
    uint32_t size;
};

void FUN_1410e6940(EntryStack* stack)
{
    uint32_t offset = stack->size - sizeof(Entry);
    Entry* entry = (Entry*)(stack->data + offset);
    Handle* handle = entry->handle;
    if (handle) {
        uint32_t newRefCount = _InterlockedDecrement(&handle->refCount);
        if (newRefCount == 0)
            delete handle;
    }
    Node* node = entry->node;
    if (node) {
        uint32_t newRefCount = _InterlockedDecrement(&node->refCount);
        if (newRefCount == 0)
            node->Destroy();
    }
    stack->size -= sizeof(Entry);
}
}   // namespace f4m_1410e6940

// @f4 0x1410e69a0
namespace f4m_1410e69a0 {
struct Buffer
{
    uint8_t* data;
    uint8_t unknown008[4];
    uint32_t size;
};

struct AllocState
{
    uint8_t unknown000[0x18];
    uint32_t alignment;
};

AllocState* FUN_1410effb0();

void FUN_1410e91a0(uint8_t* destination);

void FUN_1410e69a0(Buffer* buffer)
{
    AllocState* state = FUN_1410effb0();
    uint32_t size = buffer->size;
    uint32_t blockSize = ((state->alignment + 3) & 0xfffffffc) + 8;
    uint8_t* destination = buffer->data + (size - blockSize);
    FUN_1410e91a0(destination);
    buffer->size -= (blockSize + 3) & 0xfffffffc;
}
}   // namespace f4m_1410e69a0

// @f4 0x1410e69e0
namespace f4m_1410e69e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object5* m0; // +0x0
    Object4* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void FUN_1410e69e0(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x28)));
    if (sub->m10 != 0)
    {
        Object3* value2 = sub->m10;
        long count0 = _InterlockedDecrement((long*)&sub->m10->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m8 != 0)
    {
        Object4* value3 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value3->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object5* value4 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value4->vf1();
        }
    }
    apArg1->mc += -0x28;
}
}   // namespace f4m_1410e69e0

// @f4 0x1410e6a60
namespace f4m_1410e6a60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object5* m0; // +0x0
    Object4* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void FUN_1410e6a60(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x18)));
    if (sub->m10 != 0)
    {
        Object3* value2 = sub->m10;
        long count0 = _InterlockedDecrement((long*)&sub->m10->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m8 != 0)
    {
        Object4* value3 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value3->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object5* value4 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value4->vf1();
        }
    }
    apArg1->mc += -0x18;
}
}   // namespace f4m_1410e6a60

// @f4 0x1410e6ae0
namespace f4m_1410e6ae0 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void FUN_1410e6ae0(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_1410e6ae0

// @f4 0x1410e6b10
namespace f4m_1410e6b10 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d68b98;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_1410e6b10(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d68b98;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410e6b10

// @f4 0x1410e6b90
namespace f4m_1410e6b90 {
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
int FUN_1410e6b90(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_1410e6b90

// @f4 0x1410e6be0
namespace f4m_1410e6be0 {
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
int FUN_1410e6be0(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_1410e6be0

// @f4 0x1410e6c30
namespace f4m_1410e6c30 {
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

// _lambda_1d429929c8350a6ba1a8166c392e4b04_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest1d429929c8350a6ba1a8166c392e4b04 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_1d429929c8350a6ba1a8166c392e4b04_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_1410e6c30(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_1410e6c30<ShapeTest1d429929c8350a6ba1a8166c392e4b04>(ShapeTest1d429929c8350a6ba1a8166c392e4b04& functor)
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
}   // namespace f4m_1410e6c30

// @f4 0x1410e6d00
namespace f4m_1410e6d00 {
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

// _lambda_5fa5b3a935e3c733d720ef6300a768b4_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest5fa5b3a935e3c733d720ef6300a768b4 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_5fa5b3a935e3c733d720ef6300a768b4_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_1410e6d00(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_1410e6d00<ShapeTest5fa5b3a935e3c733d720ef6300a768b4>(ShapeTest5fa5b3a935e3c733d720ef6300a768b4& functor)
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
}   // namespace f4m_1410e6d00

// @f4 0x1410e6dd0
namespace f4m_1410e6dd0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1410e4c40(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1410e6dd0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1410e4c40(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410e6dd0

// @f4 0x1410e6e60
namespace f4m_1410e6e60 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char DAT_142d090b8[];
extern uint32_t DAT_145a59518;
extern uint32_t DAT_145a59514;
extern uint32_t DAT_145a59520;
extern uint32_t DAT_145a5951c;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath1410e6e60 {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId1410e6e60()
{
    if (!(DAT_145a59518 & 1)) {
        DAT_145a59518 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, DAT_142d090b8, 0, 0);
        DAT_145a59514 = hash;
    }
    return DAT_145a59514;
}

__forceinline uint32_t GetOpenBuilderTypeId1410e6e60()
{
    if (!(DAT_145a59520 & 1)) {
        DAT_145a59520 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = hash;
    }
    return DAT_145a5951c;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId_1410e6e60(CombatPath1410e6e60* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId1410e6e60();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId1410e6e60();
    return GetOpenBuilderTypeId1410e6e60();
}
}   // namespace f4m_1410e6e60

// @f4 0x1410e6f10
namespace f4m_1410e6f10 {
extern unsigned int DAT_145a59520;
extern unsigned int DAT_145a5951c;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen_1410e6f10()
{
    if (!(DAT_145a59520 & 1))
    {
        DAT_145a59520 |= 1;
        unsigned int crc;
        FUN_141b10470(&crc, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = crc;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_1410e6f10

// @f4 0x1410e6fb0
namespace f4m_1410e6fb0 {
class CombatPathingTypeSink
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t DAT_145ad8de4;
extern uint32_t DAT_145ad8de0;
void FUN_141b10470(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyAvoidThreat": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyAvoidThreatType(CombatPathingTypeSink* sink)
{
    uint32_t typeID;
    if (!(DAT_145ad8de4 & 1)) {
        DAT_145ad8de4 |= 1;
        typeID = 0;
        FUN_141b10470(&typeID, "CombatPathingGoalPolicyAvoidThreat", nullptr, nullptr);
        DAT_145ad8de0 = typeID;
    }
    sink->WriteTypeID(DAT_145ad8de0);
}
}   // namespace f4m_1410e6fb0
