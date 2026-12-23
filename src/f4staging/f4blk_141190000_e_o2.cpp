// src/f4staging/f4blk_141190000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14119e180
namespace f4m_14119e180 {
// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The condition a node tests: a function and its target.  src: reasoned name
struct NodeExpression {
    void* function;
    void* target;
};

// The behaviour tree's node base.  src: reasoned name
struct NodeBase {
    void** vtable;
    char unknown008[0x20];
};

void FUN_1410cb900(NodeBase* node) throw();

// The conditional node's vtable.  src: RTTI CombatBehaviorTreeConditionalNode
extern void* DAT_142d77208[];

// A node that runs when its expression holds (or fails, when negated).  src: RTTI CombatBehaviorTreeConditionalNode
struct ConditionalNode : NodeBase {
    ConditionalNode(const NodeExpression& condition, bool negated)
    {
        FUN_1410cb900(this);
        vtable = DAT_142d77208;
        expression = condition;
        negate = negated;
    }

    NodeExpression expression;
    bool negate;
};

// Creates a conditional node for the expression.
ConditionalNode* FUN_14119e180(const NodeExpression* condition, bool negated)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ConditionalNode), 0, false);
    return memory ? new (memory) ConditionalNode(*condition, negated) : nullptr;
}
}   // namespace f4m_14119e180

// @f4 0x14119e220
namespace f4m_14119e220 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d771a8;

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
TreeNode* FUN_14119e220(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d771a8;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_14119e220

// @f4 0x14119e2b0
namespace f4m_14119e2b0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(void* once, void* state);

// The base initialiser of a behaviour node.  src: reasoned name
extern "C" void FUN_1410cb900(void* node);

// The node's vtable.  src: symbol (?$CombatBehaviorTreeConditionalNode...@@6B@)
extern "C" char DAT_142d77148[];

// The target expression the node wraps: two pointers copied into the node.
struct CombatTarget {
    void* m_pFirst;   // +0x00
    void* m_pSecond;  // +0x08
};

// A negation node around one target expression.  src: RTTI
struct ConditionalNode {
    void* m_pVtable;          // +0x00
    unsigned char unknown08[0x20]; // +0x08
    void* m_pFirst;           // +0x28
    void* m_pSecond;          // +0x30
    unsigned char m_bNegate;  // +0x38
    unsigned char unknown39[7]; // +0x39
};

// Allocates and initialises a negation node for the target, or returns NULL.
// src: reasoned name
ConditionalNode* FUN_14119e2b0(CombatTarget* aTarget, bool aNegate)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ConditionalNode* node = (ConditionalNode*)DAT_1438cc980.Allocate(0x40, 0, false);
    if (node) {
        FUN_1410cb900(node);
        node->m_pVtable = DAT_142d77148;
        node->m_pFirst = aTarget->m_pFirst;
        node->m_pSecond = aTarget->m_pSecond;
        node->m_bNegate = aNegate;
        return node;
    }
    return 0;
}
}   // namespace f4m_14119e2b0

// @f4 0x14119e350
namespace f4m_14119e350 {
extern int  DAT_1438cce00;  // memory manager init state (2 = ready)
extern char DAT_1438cc980;  // the global memory manager
void  FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* MemoryManagerAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

class CombatBehaviorTreeCreateContextNodeBase;
void FUN_1410cb900(CombatBehaviorTreeCreateContextNodeBase* node) throw();

// src: RTTI
class __declspec(novtable) CombatBehaviorTreeCreateContextNodeBase
{
public:
    CombatBehaviorTreeCreateContextNodeBase() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeCreateContextNodeBase();

    char pad08[0x20];
};

// src: RTTI
class CombatBehaviorContextSearch;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual ~CombatBehaviorTreeCreateContextNode();
};

// Factory for the search-context node of the combat behaviour tree.
// src: reasoned name (allocates and constructs CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>)
CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>* CreateCombatBehaviorContextSearchNode()
{
    void* memory = MemoryManagerAllocate(sizeof(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>));
    if (memory)
        return new (memory) CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>();
    return 0;
}
}   // namespace f4m_14119e350

// @f4 0x14119e3f0
namespace f4m_14119e3f0 {
struct Pair {
    void* first;
    uint64_t second;
};

// FUN_14119e3f0: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* FUN_14119e3f0(Pair* result, void* first)
{
    Pair local;
    local.first = first;
    *result = local;
    return result;
}
}   // namespace f4m_14119e3f0

// @f4 0x14119e410
namespace f4m_14119e410 {
class Counted_14119e410
{
public:
    virtual void Dummy0();
    virtual void Destroy();
    volatile long refCount;
};

class Owned_14119e410
{
public:
    virtual void* Delete(uint32_t flags);
    volatile long refCount;
};

struct Source_14119e410
{
    void* p0;                       // 0x00
    Counted_14119e410* ref;         // 0x08
    uint64_t p10;
    uint64_t p18;
    uint16_t w20;                   // 0x20
    char pad22[6];
    float f28, f2c, f30;            // 0x28
    float pad34;
    float f38;                      // 0x38
};

struct Triple_14119e410
{
    uint64_t a, b, c;
};

struct Copy_14119e410
{
    Owned_14119e410* owned;         // 0x00
    void* p0;
    Counted_14119e410* ref;
    uint64_t p10;
    uint64_t p18;
    uint16_t w20;
    char pad22[6];
    float f28, f2c;
    float f30;
    float pad34;
    float f38;
    float pad3c;
    Triple_14119e410 t;
};

void* FUN_14119dbb0(void* self, Copy_14119e410* copy, uint64_t a, uint64_t b);

void* FUN_14119e410(void* self, Source_14119e410* s, Triple_14119e410* t, uint64_t a, uint64_t b)
{
    Copy_14119e410 c;
    c.owned = 0;
    c.p0 = s->p0;
    Counted_14119e410* r = s->ref;
    if (r)
        _InterlockedIncrement(&r->refCount);
    c.ref = r;
    c.p10 = s->p10;
    c.p18 = s->p18;
    c.w20 = s->w20;
    c.f28 = s->f28;
    c.f2c = s->f2c;
    c.f30 = s->f30;
    c.f38 = s->f38;
    c.t = *t;
    void* result = FUN_14119dbb0(self, &c, a, b);
    if (c.ref && _InterlockedDecrement(&c.ref->refCount) == 0)
        c.ref->Destroy();
    if (c.owned && _InterlockedDecrement(&c.owned->refCount) == 0)
        c.owned->Delete(1);
    return result;
}
}   // namespace f4m_14119e410

// @f4 0x14119e5c0
namespace f4m_14119e5c0 {
struct Flags_14119e5c0 {
    int64_t val;
};

struct RefObj_14119e5c0 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_14119e5c0 {
    RefObj_14119e5c0* ptr;
    SmartPtr_14119e5c0() : ptr(0) {}
    ~SmartPtr_14119e5c0() {
        RefObj_14119e5c0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2_14119e5c0 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2_14119e5c0 {
    RefObj2_14119e5c0* ptr;
    SmartPtr2_14119e5c0(const SmartPtr2_14119e5c0& o) {
        RefObj2_14119e5c0* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    ~SmartPtr2_14119e5c0() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct SearchStdFlags_14119e5c0 {
    uint32_t f0;
    uint8_t f4;
    SearchStdFlags_14119e5c0() : f0(0x10000), f4(0) {}
};

struct SearchStd_14119e5c0 {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags_14119e5c0 flags;
    SearchStd_14119e5c0() : u00(0), u08(0), flags() {}
    SearchStd_14119e5c0(const SearchStd_14119e5c0& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone_14119e5c0 {
    DestNone_14119e5c0() {}
};

struct Goal_14119e5c0;
extern "C" void FUN_1411a3c10(Goal_14119e5c0* dst, const Goal_14119e5c0& src);
extern "C" void FUN_1411a51a0(Goal_14119e5c0* self);
struct Goal_14119e5c0 {
    uint64_t data[10];
    Goal_14119e5c0(const Goal_14119e5c0& o) { FUN_1411a3c10(this, o); }
    ~Goal_14119e5c0() { FUN_1411a51a0(this); }
};
struct Req_14119e5c0 {
    SmartPtr_14119e5c0 sp;
    Goal_14119e5c0 goal;
    SearchStd_14119e5c0 search;
    Req_14119e5c0(const Goal_14119e5c0& g, const SearchStd_14119e5c0& s) : sp(), goal(g), search(s) {}
};
extern "C" void* FUN_14119dd90(void* actor, const Req_14119e5c0& req, const DestNone_14119e5c0& dest, Flags_14119e5c0 flags);
// src: PC_PDB_2019 0x14119e5c0
void* FUN_14119e5c0(void* actor, const Goal_14119e5c0& goal, const SearchStd_14119e5c0& search, Flags_14119e5c0 flags) {
    Req_14119e5c0 req(goal, search);
    return FUN_14119dd90(actor, req, DestNone_14119e5c0(), flags);
}
}   // namespace f4m_14119e5c0

// @f4 0x14119e670
namespace f4m_14119e670 {
// A reference-counted object (count at +8).  src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;
};

// A counted pointer that starts empty.  src: reasoned name
struct RefPtr {
    RefCounted* object;
    RefPtr() : object(0) {}
    ~RefPtr()
    {
        RefCounted* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->DeleteThis(1);
    }
};

// Three words passed by value.  src: reasoned name
struct Triple {
    void* a;
    void* b;
    void* c;
};

struct Request_14119e670;
void FUN_1411a3c10(Request_14119e670* request) throw();
void FUN_1411a51a0(Request_14119e670* request) throw();

// A request object built around the caller's triple.  src: reasoned name
struct Request_14119e670 {
    char unknown00[0x50];
    Triple triple;

    Request_14119e670(const Triple& t) { FUN_1411a3c10(this); triple.a = t.a; triple.b = t.b; triple.c = t.c; }
    ~Request_14119e670() { FUN_1411a51a0(this); }
};

// The result pointer and the request it is filled from.  src: reasoned name
struct PendingCall_14119e670 {
    RefPtr result;
    Request_14119e670 request;
    PendingCall_14119e670(const Triple& t) : request(t) {}
};

// src: reasoned name
struct Owner_14119e670;
void* FUN_14119dd90(Owner_14119e670* owner, RefPtr* out, void* arg, void* extra) throw();

// src: reasoned name
struct Owner_14119e670 {
    void* FUN_14119e670(void* unused, const Triple* triple, void* arg, void* extra);
};

// Runs the request with a fresh result pointer.
void* Owner_14119e670::FUN_14119e670(void* unused, const Triple* triple, void* arg, void* extra)
{
    PendingCall_14119e670 call(*triple);
    return FUN_14119dd90(this, &call.result, arg, extra);
}
}   // namespace f4m_14119e670

// @f4 0x14119e800
namespace f4m_14119e800 {
uint64_t FUN_14119e820(uint64_t object, uint64_t source, uint64_t count, __m128* result, uint64_t value);

uint64_t FUN_14119e800(uint64_t object, uint64_t source, uint64_t count, uint64_t value)
{
    __m128 result;
    return FUN_14119e820(object, source, count, &result, value);
}
}   // namespace f4m_14119e800

// @f4 0x14119e820
namespace f4m_14119e820 {
struct Flags_14119e820 {
    int64_t val;
};

struct RefObj_14119e820 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_14119e820 {
    RefObj_14119e820* ptr;
    SmartPtr_14119e820() : ptr(0) {}
    ~SmartPtr_14119e820() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy(1);
        }
    }
};

struct RefObj2_14119e820 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2_14119e820 {
    RefObj2_14119e820* ptr;
    SmartPtr2_14119e820(const SmartPtr2_14119e820& o) : ptr(o.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    ~SmartPtr2_14119e820() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct RawSmartPtr2_14119e820 {
    RefObj2_14119e820* ptr;
    RawSmartPtr2_14119e820() {}
    ~RawSmartPtr2_14119e820() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct SearchStdFlags_14119e820 {
    uint32_t f0;
    uint8_t f4;
    SearchStdFlags_14119e820() : f0(0x10000), f4(0) {}
};

struct SearchStd_14119e820 {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags_14119e820 flags;
    SearchStd_14119e820() : u00(0), u08(0), flags() {}
    SearchStd_14119e820(const SearchStd_14119e820& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone_14119e820 {
};

struct Ref80_14119e820 { uint64_t d[16]; long rc; };
struct Ref70_14119e820 { uint64_t d[14]; long rc; };
struct SP80_14119e820 {
    Ref80_14119e820* p;
    SP80_14119e820(const SP80_14119e820& o) : p(o.p) { if (p) _InterlockedIncrement(&p->rc); }
};
struct SP70_14119e820 {
    Ref70_14119e820* p;
    SP70_14119e820(const SP70_14119e820& o) : p(o.p) { if (p) _InterlockedIncrement(&p->rc); }
};
struct Goal_14119e820;
extern "C" void FUN_1411a5250(Goal_14119e820* self);
struct Goal_14119e820 {
    uint64_t u00;
    uint32_t u08;
    SP80_14119e820 p10;
    float f18, f1c, f20;
    SP70_14119e820 p28;
    Goal_14119e820(const Goal_14119e820& o) : u00(o.u00), u08(o.u08), p10(o.p10), f18(o.f18), f1c(o.f1c), f20(o.f20), p28(o.p28) {}
    ~Goal_14119e820() { FUN_1411a5250(this); }
};
struct Req_14119e820 {
    SmartPtr_14119e820 sp;
    Goal_14119e820 goal;
    SearchStd_14119e820 search;
    Req_14119e820(const Goal_14119e820& g, const SearchStd_14119e820& s) : sp(), goal(g), search(s) {}
};
extern "C" void* FUN_14119df70(void* actor, const Req_14119e820& req, const DestNone_14119e820& dest, Flags_14119e820 flags);
// src: PC_PDB_2019 0x14119e820
void* FUN_14119e820(void* actor, const Goal_14119e820& goal, const SearchStd_14119e820& search, const DestNone_14119e820& dest, Flags_14119e820 flags) {
    Req_14119e820 req(goal, search);
    return FUN_14119df70(actor, req, dest, flags);
}
}   // namespace f4m_14119e820

// @f4 0x14119e8f0
namespace f4m_14119e8f0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* const DAT_142d76ac8[];
    void FUN_141b0f450(void* mm, uint32_t* state);
    void* FUN_141b0efd0(void* mm, size_t size, uint32_t align, bool aligned);
    void FUN_1410cb900(void* p);
}

struct NewObj_14119e8f0 {
    const void* vtbl;
    uint64_t pad08[4];
    uint64_t a;
    uint64_t b;
};


struct Src_14119e8f0 {
    uint64_t a;
    uint64_t b;

    // src: reasoned name
    void* CreateClone_14119e8f0();
};


// Allocates a 0x38-byte object, runs base ctor, sets vtable, and copies pair fields.
void* Src_14119e8f0::CreateClone_14119e8f0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    NewObj_14119e8f0* obj = (NewObj_14119e8f0*)FUN_141b0efd0(DAT_1438cc980, 0x38, 0, false);
    if (obj) {
        FUN_1410cb900(obj);
        obj->vtbl = DAT_142d76ac8;
        obj->a = a;
        obj->b = b;
        return obj;
    }
    return NULL;
}
}   // namespace f4m_14119e8f0

// @f4 0x14119e980
namespace f4m_14119e980 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is FUN_1410cb900.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};


class CombatBehaviorSearch;
class CombatSearchLocation { public: enum PRIORITY { P0 }; };

template <class Search, class Expression>
class CombatBehaviorTreeNodeObject1 : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeNodeObject1(const Expression& e) : expression(e) {}
    virtual ~CombatBehaviorTreeNodeObject1();
    Expression expression;
};

typedef CombatBehaviorTreeNodeObject1<CombatBehaviorSearch, CombatSearchLocation::PRIORITY> Node_14119e980;

Node_14119e980* FUN_14119e980(const CombatSearchLocation::PRIORITY* priority)
{
    return new Node_14119e980(*priority);
}
}   // namespace f4m_14119e980

// @f4 0x14119ea00
namespace f4m_14119ea00 {
// A behavior-tree node allocated from the combat behavior pool.  The base
// constructor and the pool helpers live in the game's own code.
extern "C" {
void FUN_1410cb900(void* object);
void* FUN_141b0efd0(void* pool, uint32_t size, uint32_t flags, uint32_t align);
void FUN_141b0f450(void* pool, void* state);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d76e88;
}

struct CombatNode {
    void* vtable;      // +0x00
    uint64_t unk08;    // +0x08
    uint64_t unk10;    // +0x10
    uint64_t unk18;    // +0x18
    uint64_t unk20;    // +0x20
    uint32_t priority; // +0x28
    uint32_t unk2C;    // +0x2c
};

// Builds a search-center behavior-tree node for the given priority source.
CombatNode* FUN_14119ea00(const uint32_t* prioritySource)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    CombatNode* node = (CombatNode*)FUN_141b0efd0(&DAT_1438cc980, sizeof(CombatNode), 0, 0);
    if (node) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d76e88;
        node->priority = *prioritySource;
        return node;
    }
    return nullptr;
}
}   // namespace f4m_14119ea00

// @f4 0x14119ea80
namespace f4m_14119ea80 {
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

class CombatBehaviorSearchInvestigateDoor;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorSearchInvestigateDoor>::Create();
}   // namespace f4m_14119ea80

// @f4 0x14119eaf0
namespace f4m_14119eaf0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* const DAT_142d76f48[];
    void FUN_141b0f450(void* mm, uint32_t* state);
    void* FUN_141b0efd0(void* mm, size_t size, uint32_t align, bool aligned);
    void FUN_1410cb900(void* p);
}

struct NewObj_14119eaf0 {
    const void* vtbl;
    uint64_t pad08[4];
    uint64_t a;
    uint64_t b;
};


struct Src_14119eaf0 {
    uint64_t a;
    uint64_t b;

    // src: reasoned name
    void* CreateClone_14119eaf0();
};


// Allocates a 0x38-byte object, runs base ctor, sets vtable, and copies pair fields.
void* Src_14119eaf0::CreateClone_14119eaf0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    NewObj_14119eaf0* obj = (NewObj_14119eaf0*)FUN_141b0efd0(DAT_1438cc980, 0x38, 0, false);
    if (obj) {
        FUN_1410cb900(obj);
        obj->vtbl = DAT_142d76f48;
        obj->a = a;
        obj->b = b;
        return obj;
    }
    return NULL;
}
}   // namespace f4m_14119eaf0

// @f4 0x14119eb80
namespace f4m_14119eb80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char DAT_142d76c48;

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
CombatBehaviorTreeNode* FUN_14119eb80(const uint32_t* value)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0)
    {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d76c48;
        node->value = *value;
        return node;
    }

    return 0;
}
}   // namespace f4m_14119eb80

// @f4 0x14119ec00
namespace f4m_14119ec00 {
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

class CombatBehaviorSearchTakeCover;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorSearchTakeCover>::Create();
}   // namespace f4m_14119ec00

// @f4 0x14119ec70
namespace f4m_14119ec70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char DAT_142d76dc8;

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
CombatBehaviorTreeNode* FUN_14119ec70(const uint32_t* value)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0)
    {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d76dc8;
        node->value = *value;
        return node;
    }

    return 0;
}
}   // namespace f4m_14119ec70

// @f4 0x14119ecf0
namespace f4m_14119ecf0 {
// Size field at +0x18. src: reasoned from the dword load after the first call.
struct AlignedInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t size;
};

// data at +0x00, cursor at +0x0C. src: reasoned from the pointer add and the dword subtract.
class CursorBuffer {
public:
    uint8_t* data;
    uint32_t unk08;
    uint32_t cursor;

    void FUN_14119ecf0();
};

AlignedInfo* FUN_1411b5f90(CursorBuffer* self);
void FUN_1411a4f50(uint8_t* ptr);

// Reserves a 4-byte-aligned block plus a 0x30 header, then shrinks the cursor.
// src: reasoned from the align-up, the +0x30, and the cursor subtract.
void CursorBuffer::FUN_14119ecf0() {
    AlignedInfo* info = FUN_1411b5f90(this);
    uint32_t block = ((info->size + 3u) & ~3u) + 0x30u;
    FUN_1411a4f50(data + (cursor - block));
    cursor -= (block + 3u) & ~3u;
}
}   // namespace f4m_14119ecf0

// @f4 0x14119ed30
namespace f4m_14119ed30 {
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
void FUN_14119ed30(PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_14119ed30

// @f4 0x14119ed60
namespace f4m_14119ed60 {
class Object_14119ed60
{
public:
    virtual void v0();
    virtual void Destroy();

    volatile long refCount;
};

struct Ptr_14119ed60
{
    ~Ptr_14119ed60()
    {
        Object_14119ed60* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy();
    }
    Object_14119ed60* object;
};

struct Stack_14119ed60
{
    char* data;                 // 0x00
    uint32_t pad08;
    uint32_t used;              // 0x0c

    void FUN_14119ed60();
};

void Stack_14119ed60::FUN_14119ed60()
{
    Ptr_14119ed60* top = (Ptr_14119ed60*)(data + (used - 8));
    top->~Ptr_14119ed60();
    used -= 8;
}
}   // namespace f4m_14119ed60

// @f4 0x14119ed90
namespace f4m_14119ed90 {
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
void FUN_14119ed90(EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x18))->~ObjectStackEntry();
    stack->top -= 0x18;
}
}   // namespace f4m_14119ed90

// @f4 0x14119edc0
namespace f4m_14119edc0 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer at +8
struct PopStackElementTail16 {
    uint8_t unk00[8];
    PopStackObject* object;  // 08

    ~PopStackElementTail16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStackTail16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its +8 pointer and shrinks
// the size.
void FUN_14119edc0(PopStackTail16* stack)
{
    reinterpret_cast<PopStackElementTail16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElementTail16))))->~PopStackElementTail16();
    stack->size -= sizeof(PopStackElementTail16);
}
}   // namespace f4m_14119edc0

// @f4 0x14119ee00
namespace f4m_14119ee00 {
uint64_t FUN_1411a5040(uint64_t);

void FUN_14119ee00(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_1411a5040((static_cast<uint64_t>((value1 - 0x90)) + value2));
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (*reinterpret_cast<const uint32_t*>(arg1 + 0xc) + 0xffffff70u);
}
}   // namespace f4m_14119ee00

// @f4 0x14119ee30
namespace f4m_14119ee30 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void FUN_1411a50d0(uint8_t* data);

void FUN_14119ee30(Object* object)
{
    FUN_1411a50d0(object->data + (object->count - 0x30));
    object->count += -0x30;
}
}   // namespace f4m_14119ee30

// @f4 0x14119ee60
namespace f4m_14119ee60 {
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
void FUN_14119ee60(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_14119ee60

// @f4 0x14119ee90
namespace f4m_14119ee90 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// ??_7?$CombatBehaviorTreeNodeExecuteFunction@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@
// VCombatBehaviorContextSearch@@P81@EAAXPEAVCombatCoverLocation@@@Z$$T@@@@@@6B@
extern void* DAT_142d77068[];

// src: reasoned (the bound member function: 16 bytes)
struct MemberFunc_1411a0000
{
    uint64_t function;
    uint64_t adjustor;
};

// src: RTTI (CombatBehaviorTreeNodeExecuteFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc1<...>>>)
struct ExecuteFunctionNode_14119ee90
{
    void**               vtable;
    uint8_t              base[0x20]; // 0x08, the CombatBehaviorTreeNode part
    MemberFunc_1411a0000 function;   // 0x28
};

void FUN_1410cb900(ExecuteFunctionNode_14119ee90* node) throw(); // base class constructor

// src: reasoned (the expression the node is built from)
struct Expression_14119ee90
{
    ExecuteFunctionNode_14119ee90* FUN_14119ee90() const;

    MemberFunc_1411a0000 function; // 0x00
};

// Creates the tree node that executes this expression.
ExecuteFunctionNode_14119ee90* Expression_14119ee90::FUN_14119ee90() const
{
    ExecuteFunctionNode_14119ee90* node =
        static_cast<ExecuteFunctionNode_14119ee90*>(FUN_141b0efd0(&MemoryManager::GetSingleton(), sizeof(ExecuteFunctionNode_14119ee90), 0, false));
    if (node)
    {
        FUN_1410cb900(node);
        node->vtable = DAT_142d77068;
        node->function = function;
        return node;
    }
    return NULL;
}
}   // namespace f4m_14119ee90

// @f4 0x14119ef20
namespace f4m_14119ef20 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_14119ef20(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_14119ef20

// @f4 0x14119ef70
namespace f4m_14119ef70 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_14119ef70(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_14119ef70

// @f4 0x14119efc0
namespace f4m_14119efc0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FUN_14119efc0(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_14119efc0
