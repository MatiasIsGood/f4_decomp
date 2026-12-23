// src/f4staging/f4blk_141170000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1411711d0
namespace f4m_1411711d0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411711d0;

struct Flags_FUN_1411711d0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411711d0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411711d0* self, Flags_FUN_1411711d0 flags); // 0xA8
};

struct Made_FUN_1411711d0
{
	MadeVtbl_FUN_1411711d0* vtbl;
};

struct Counted_FUN_1411711d0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411711d0
{
	uint8_t pad00[0x40];
	Counted_FUN_1411711d0* counted; // 0x40
};

struct Source_FUN_1411711d0
{
	uint8_t pad00[0x328];
	Holder_FUN_1411711d0* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1411711d0* source, Flags_FUN_1411711d0 flags);
bool FUN_1411f96f0(Source_FUN_1411711d0* source, Flags_FUN_1411711d0 flags);
bool FUN_1403f4d70(Source_FUN_1411711d0* source);
Made_FUN_1411711d0* FUN_141174860(void* memory, Source_FUN_1411711d0* source, void* target, void* extra, Flags_FUN_1411711d0 flags);
Made_FUN_1411711d0* FUN_141174d00(void* memory, Source_FUN_1411711d0* source, void* target, void* extra, Flags_FUN_1411711d0 flags);
Made_FUN_1411711d0* FUN_141174ab0(void* memory, Source_FUN_1411711d0* source, void* target, void* extra, Flags_FUN_1411711d0 flags);
Made_FUN_1411711d0* FUN_141174f50(void* memory, Source_FUN_1411711d0* source, void* target, void* extra, Flags_FUN_1411711d0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411711d0* FUN_1411711d0(Source_FUN_1411711d0* source, void* target, void* extra, Flags_FUN_1411711d0 flags)
{
	Made_FUN_1411711d0* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? FUN_141174860(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? FUN_141174d00(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? FUN_141174ab0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x78);
			made = memory ? FUN_141174f50(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411711d0

// @f4 0x1411713b0
namespace f4m_1411713b0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411713b0;

struct Flags_FUN_1411713b0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411713b0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411713b0* self, Flags_FUN_1411713b0 flags); // 0xA8
};

struct Made_FUN_1411713b0
{
	MadeVtbl_FUN_1411713b0* vtbl;
};

struct Counted_FUN_1411713b0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411713b0
{
	uint8_t pad00[0x40];
	Counted_FUN_1411713b0* counted; // 0x40
};

struct Source_FUN_1411713b0
{
	uint8_t pad00[0x328];
	Holder_FUN_1411713b0* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1411713b0* source, Flags_FUN_1411713b0 flags);
bool FUN_1411f96f0(Source_FUN_1411713b0* source, Flags_FUN_1411713b0 flags);
bool FUN_1403f4d70(Source_FUN_1411713b0* source);
Made_FUN_1411713b0* FUN_141174990(void* memory, Source_FUN_1411713b0* source, void* target, void* extra, Flags_FUN_1411713b0 flags);
Made_FUN_1411713b0* FUN_141174e30(void* memory, Source_FUN_1411713b0* source, void* target, void* extra, Flags_FUN_1411713b0 flags);
Made_FUN_1411713b0* FUN_141174be0(void* memory, Source_FUN_1411713b0* source, void* target, void* extra, Flags_FUN_1411713b0 flags);
Made_FUN_1411713b0* FUN_141175070(void* memory, Source_FUN_1411713b0* source, void* target, void* extra, Flags_FUN_1411713b0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411713b0* FUN_1411713b0(Source_FUN_1411713b0* source, void* target, void* extra, Flags_FUN_1411713b0 flags)
{
	Made_FUN_1411713b0* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x150);
			made = memory ? FUN_141174990(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xF8);
			made = memory ? FUN_141174e30(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x118);
			made = memory ? FUN_141174be0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? FUN_141175070(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411713b0

// @f4 0x141171590
namespace f4m_141171590 {
// FUN_141171590: creates a combat behaviour conditional node (condition: a CombatState member
// value greater than a constant) from the small-block pool, holding the expression and the
// negate flag.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void* FUN_141b0efd0(InstancePool* a_pool, unsigned long long a_size, unsigned int a_alignment, bool a_aligned);

class CombatState;
struct OpGreaterThan;

template <class Context, class Func>
class CombatBehaviorMemberFunc;

template <class Lhs, class Rhs, class Op>
class CombatBehaviorBinaryExpression;

template <class Expr>
class CombatBehaviorExpression;

typedef unsigned int (CombatState::*CombatStateGetter)() const;

struct ConditionExpressionData
{
    void* first;
    void* second;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode
{
public:
    virtual ~CombatBehaviorTreeConditionalNode() {}

    void FUN_1410cb900();

    unsigned char pad08[0x20];
    ConditionExpressionData expression;
    bool negate;
};

typedef CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<
    CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, CombatStateGetter>, int, OpGreaterThan> > >
    StateGreaterNode;

struct StateGreaterArgs
{
    StateGreaterNode* FUN_141171590(bool a_negate);

    ConditionExpressionData expression;
};

StateGreaterNode* StateGreaterArgs::FUN_141171590(bool a_negate)
{
    if (DAT_1438cce00.state != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    StateGreaterNode* node = static_cast<StateGreaterNode*>(FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, false));
    if (node) {
        node->FUN_1410cb900();
        node->StateGreaterNode::~CombatBehaviorTreeConditionalNode();
        node->expression.first = expression.first;
        node->expression.second = expression.second;
        node->negate = a_negate;
        return node;
    }
    return 0;
}
}   // namespace f4m_141171590

// @f4 0x141171640
namespace f4m_141171640 {
struct Flags_141171640 {
    int64_t val;
};

struct RefObj_141171640 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_141171640 {
    RefObj_141171640* ptr;
    SmartPtr_141171640() : ptr(0) {}
    ~SmartPtr_141171640() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy(1);
        }
    }
};

struct RefObj2_141171640 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2_141171640 {
    RefObj2_141171640* ptr;
    SmartPtr2_141171640(const SmartPtr2_141171640& o) {
        RefObj2_141171640* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    ~SmartPtr2_141171640() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct SearchStd_141171640 {
    uint64_t u00;
    uint64_t u08;
    uint32_t f0;
    uint8_t f4;
    SearchStd_141171640() : u00(0), u08(0), f0(0x10000), f4(0) {}
};

struct DestNone_141171640 {
    DestNone_141171640() {}
};

struct Goal_141171640 {
    uint64_t u00;
    float f08, f0c, f10;
    uint8_t b14;
    Goal_141171640(const Goal_141171640& o) : u00(o.u00), f08(o.f08), f0c(o.f0c), f10(o.f10), b14(o.b14) {}
};
struct Req_141171640 {
    SmartPtr_141171640 sp;
    Goal_141171640 goal;
    SearchStd_141171640 search;
    Req_141171640(const Goal_141171640& g, const SearchStd_141171640& s) : sp(), goal(g), search(s) {}
};
extern "C" void* FUN_1411711d0(void* actor, const Req_141171640& req, const DestNone_141171640& dest, Flags_141171640 flags);
// src: PC_PDB_2019 0x141171640
void* FUN_141171640(void* actor, const Goal_141171640& goal, Flags_141171640 flags) {
    Req_141171640 req(goal, SearchStd_141171640());
    return FUN_1411711d0(actor, req, DestNone_141171640(), flags);
}
}   // namespace f4m_141171640

// @f4 0x1411716e0
namespace f4m_1411716e0 {
// Reference-counted object; slot 0 destroys it (flag 1 also frees the memory).
class CountedObject
{
public:
    virtual void DeleteThis(uint32_t flags);

    long refCount;  // 0x08
};

// Counted reference released on destruction.
struct CountedRef
{
    CountedObject* object;

    CountedRef() : object(0) {}
    ~CountedRef()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
};

// A target and a position, with a flag.
struct TargetLocation
{
    void* target;    // 0x00
    float x;         // 0x08
    float y;         // 0x0c
    float z;         // 0x10
    bool exact;      // 0x14
};

// Three words of request options.
struct RequestOptions
{
    uint64_t values[3];
};

// The request built from the inputs; owns a reference filled in by the handler.
struct LocationRequest
{
    CountedRef result;         // 0x00
    TargetLocation location;   // 0x08
    RequestOptions options;    // 0x20
};

struct RequestHandler;

void* FUN_1411711d0(RequestHandler* handler, LocationRequest* request, uint64_t* status) throw();

// Builds a location request from the inputs and passes it to the handler.
void* FUN_1411716e0(RequestHandler* handler, const TargetLocation* location, const RequestOptions* options)
{
    LocationRequest request;
    request.location.target = location->target;
    request.location.x = location->x;
    request.location.y = location->y;
    request.location.z = location->z;
    request.location.exact = location->exact;
    request.options = *options;
    uint64_t status;
    return FUN_1411711d0(handler, &request, &status);
}
}   // namespace f4m_1411716e0

// @f4 0x141171770
namespace f4m_141171770 {
struct Flags_141171770 {
    int64_t val;
};

struct RefObj_141171770 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_141171770 {
    RefObj_141171770* ptr;
    SmartPtr_141171770() : ptr(0) {}
    ~SmartPtr_141171770() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy(1);
        }
    }
};

struct RefObj2_141171770 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2_141171770 {
    RefObj2_141171770* ptr;
    SmartPtr2_141171770(const SmartPtr2_141171770& o) : ptr(o.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    ~SmartPtr2_141171770() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct RawSmartPtr2_141171770 {
    RefObj2_141171770* ptr;
    RawSmartPtr2_141171770() {}
    ~RawSmartPtr2_141171770() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct SearchStdFlags_141171770 {
    uint32_t f0;
    uint8_t f4;
    SearchStdFlags_141171770() : f0(0x10000), f4(0) {}
};

struct SearchStd_141171770 {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags_141171770 flags;
    SearchStd_141171770() : u00(0), u08(0), flags() {}
    SearchStd_141171770(const SearchStd_141171770& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone_141171770 {
};

struct Goal_141171770 {
    uint64_t u00;
    float f08, f0c, f10;
    uint8_t b14;
    Goal_141171770(const Goal_141171770& o) : u00(o.u00), f08(o.f08), f0c(o.f0c), f10(o.f10), b14(o.b14) {}
};
struct Req_141171770 {
    SmartPtr_141171770 sp;
    Goal_141171770 goal;
    SearchStd_141171770 search;
    Req_141171770(const Goal_141171770& g, const SearchStd_141171770& s) : sp(), goal(g), search(s) {}
};
extern "C" void* FUN_1411711d0(void* actor, const Req_141171770& req, const DestNone_141171770& dest, Flags_141171770 flags);
// src: PC_PDB_2019 0x141171770
void* FUN_141171770(void* actor, const Goal_141171770& goal, const SearchStd_141171770& search, const DestNone_141171770& dest, Flags_141171770 flags) {
    Req_141171770 req(goal, search);
    return FUN_1411711d0(actor, req, dest, flags);
}
}   // namespace f4m_141171770

// @f4 0x141171920
namespace f4m_141171920 {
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
class CombatUnreachableTargetAddedEvent;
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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<const CombatUnreachableTargetAddedEvent> >::Create();
}   // namespace f4m_141171920

// @f4 0x141171990
namespace f4m_141171990 {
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

class CombatBehaviorCheckUnreachableTarget;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCheckUnreachableTarget>::Create();
}   // namespace f4m_141171990

// @f4 0x141171a00
namespace f4m_141171a00 {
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

class CombatBehaviorFindValidLocation;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindValidLocation>::Create();
}   // namespace f4m_141171a00

// @f4 0x141171a70
namespace f4m_141171a70 {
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

class CombatBehaviorFindValidLocationLargeActor;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindValidLocationLargeActor>::Create();
}   // namespace f4m_141171a70

// @f4 0x141171ae0
namespace f4m_141171ae0 {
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

class CombatBehaviorFindValidLocationOnNavmesh;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindValidLocationOnNavmesh>::Create();
}   // namespace f4m_141171ae0

// @f4 0x141171b50
namespace f4m_141171b50 {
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

class CombatBehaviorReturnToCombatArea;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorReturnToCombatArea>::Create();
}   // namespace f4m_141171b50

// @f4 0x141171bc0
namespace f4m_141171bc0 {
// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

void FUN_141177a80(void* entry, uint32_t unk);  // destroys one 0x8-byte entry

// src: reasoned name (one instance of a template). Destroys the top 0x8-byte entry and pops it.
void FUN_141171bc0(EntryByteStackTop* stack)
{
    FUN_141177a80(stack->data + (stack->top - 0x8), 0);
    stack->top -= 0x8;
}
}   // namespace f4m_141171bc0

// @f4 0x141171bf0
namespace f4m_141171bf0 {
// src: reasoned name. A 0x50-byte element of a byte stack; 0x1408634b0 destroys one.
struct StackElement_1408634b0 {
    char bytes[0x50];

    void FUN_14116d800();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x50-byte element and pops it.
void FUN_141171bf0(ByteStack* stack)
{
    reinterpret_cast<StackElement_1408634b0*>(stack->block + (stack->used - 0x50))->FUN_14116d800();
    stack->used -= 0x50;
}
}   // namespace f4m_141171bf0

// @f4 0x141171c20
namespace f4m_141171c20 {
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
void FUN_141171c20(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_141171c20

// @f4 0x141171c50
namespace f4m_141171c50 {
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
void FUN_141171c50(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_141171c50

// @f4 0x141171c80
namespace f4m_141171c80 {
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
void FUN_141171c80(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_141171c80

// @f4 0x141171cb0
namespace f4m_141171cb0 {
// A reference-counted object that removes itself when its last reference goes.
struct RefObject {
    long refCount;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    // Drops one reference; returns the decremented count.
    long DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        return count;
    }
};

// Releases one reference; the object deletes itself when the count reaches zero.
static void ReleaseObject(RefObject* object) {
    if (object) {
        long count = object->DecRefCount();
        if (count == 0)
            object->DeleteThis();
    }
}

struct StackRecord {
    RefObject* first;
    RefObject* second;
};

// Byte-addressed stack of 16-byte records.
struct ByteStack {
    char* data;
    uint32_t capacity;
    uint32_t size;
};

// Pops the last record from a byte-counted stack, releasing the two objects it
// holds, then drops the stack's used byte count.
void FUN_141171cb0(ByteStack* self) {
    StackRecord* record = (StackRecord*)(self->data + (self->size - 16));
    ReleaseObject(record->second);
    ReleaseObject(record->first);
    self->size -= 16;
}
}   // namespace f4m_141171cb0

// @f4 0x141171d10
namespace f4m_141171d10 {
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
int FUN_141171d10(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_141171d10

// @f4 0x141171d60
namespace f4m_141171d60 {
struct FUN_141171d60_Element {
    uint64_t first;
    uint16_t id;
    uint8_t rest[14];
};

struct FUN_141171d60_Array {
    FUN_141171d60_Element* data;
    uint64_t reserved;
    uint32_t size;
};

// Finds the first element at or after the start index whose id equals the key; returns -1 when none matches.
uint32_t FUN_141171d60(FUN_141171d60_Array* array, const uint16_t* key, uint32_t start)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = start; i < array->size && found == 0xffffffff; ++i) {
        if (array->data[i].id == *key) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_141171d60

// @f4 0x141171db0
namespace f4m_141171db0 {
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
int FUN_141171db0(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_141171db0

// @f4 0x141171e00
namespace f4m_141171e00 {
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

// _lambda_1f22696ace2a61440123557621458541_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest1f22696ace2a61440123557621458541 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_1f22696ace2a61440123557621458541_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_141171e00(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_141171e00<ShapeTest1f22696ace2a61440123557621458541>(ShapeTest1f22696ace2a61440123557621458541& functor)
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
}   // namespace f4m_141171e00

// @f4 0x141171ee0
namespace f4m_141171ee0 {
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

// _lambda_40b3a849a533f2a9d503c48649210b84_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest40b3a849a533f2a9d503c48649210b84 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_40b3a849a533f2a9d503c48649210b84_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_141171ee0(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_141171ee0<ShapeTest40b3a849a533f2a9d503c48649210b84>(ShapeTest40b3a849a533f2a9d503c48649210b84& functor)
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
}   // namespace f4m_141171ee0
