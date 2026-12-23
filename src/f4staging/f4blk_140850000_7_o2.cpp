// src/f4staging/f4blk_140850000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <cstdint>
#include <new>
#include <intrin.h>

// @f4 0x140857030
namespace f4m_140857030 {
// The 16-byte element walked by the clear loop.
struct Entry {
    uint32_t field00;
    uint32_t field04;
    void*    field08;
};

// The array that the loop clears: size at +4, two range fields after it and
// the element block at +0x20.
struct Inner {
    uint32_t unk00;
    uint32_t count;      // +0x04
    uint32_t count10;    // +0x08
    uint32_t count14;    // +0x0c
    uint8_t  unk18[0x10];
    Entry*   data;       // +0x20
};

struct Container {
    uint8_t vtablePad[8];
    Inner   inner;       // +0x08
};

extern void FUN_140878e50(void* object, void* field);
extern void FUN_1408592b0(Inner* inner, Container** source);

void FUN_140857030(Container* self, Container* source)
{
    if (self == source)
        return;

    Entry* entry = source->inner.data;
    if (entry != 0) {
        uint32_t count = source->inner.count;
        while (count != 0) {
            --count;
            if (entry->field08 != 0) {
                FUN_140878e50(entry, &entry->field04);
                entry->field08 = 0;
            }
            ++entry;
        }
    } else {
        source->inner.count = 0;
    }

    uint32_t count = source->inner.count;
    source->inner.count10 = count;
    source->inner.count14 = count;
    Container* temp = source;
    FUN_1408592b0(&self->inner, &temp);
}
}   // namespace f4m_140857030

// @f4 0x1408572d0
namespace f4m_1408572d0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1408572d0;

struct Flags_FUN_1408572d0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1408572d0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1408572d0* self, Flags_FUN_1408572d0 flags); // 0xA8
};

struct Made_FUN_1408572d0
{
	MadeVtbl_FUN_1408572d0* vtbl;
};

struct Counted_FUN_1408572d0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1408572d0
{
	uint8_t pad00[0x40];
	Counted_FUN_1408572d0* counted; // 0x40
};

struct Source_FUN_1408572d0
{
	uint8_t pad00[0x328];
	Holder_FUN_1408572d0* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1408572d0* source, Flags_FUN_1408572d0 flags);
bool FUN_1411f96f0(Source_FUN_1408572d0* source, Flags_FUN_1408572d0 flags);
bool FUN_1403f4d70(Source_FUN_1408572d0* source);
Made_FUN_1408572d0* FUN_14085f170(void* memory, Source_FUN_1408572d0* source, void* target, void* extra, Flags_FUN_1408572d0 flags);
Made_FUN_1408572d0* FUN_14085f870(void* memory, Source_FUN_1408572d0* source, void* target, void* extra, Flags_FUN_1408572d0 flags);
Made_FUN_1408572d0* FUN_14085f4f0(void* memory, Source_FUN_1408572d0* source, void* target, void* extra, Flags_FUN_1408572d0 flags);
Made_FUN_1408572d0* FUN_14085fbe0(void* memory, Source_FUN_1408572d0* source, void* target, void* extra, Flags_FUN_1408572d0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1408572d0* FUN_1408572d0(Source_FUN_1408572d0* source, void* target, void* extra, Flags_FUN_1408572d0 flags)
{
	Made_FUN_1408572d0* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x1A8);
			made = memory ? FUN_14085f170(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x150);
			made = memory ? FUN_14085f870(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x170);
			made = memory ? FUN_14085f4f0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x118);
			made = memory ? FUN_14085fbe0(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1408572d0

// @f4 0x1408574b0
namespace f4m_1408574b0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1408574b0;

struct Flags_FUN_1408574b0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1408574b0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1408574b0* self, Flags_FUN_1408574b0 flags); // 0xA8
};

struct Made_FUN_1408574b0
{
	MadeVtbl_FUN_1408574b0* vtbl;
};

struct Counted_FUN_1408574b0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1408574b0
{
	uint8_t pad00[0x40];
	Counted_FUN_1408574b0* counted; // 0x40
};

struct Source_FUN_1408574b0
{
	uint8_t pad00[0x328];
	Holder_FUN_1408574b0* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1408574b0* source, Flags_FUN_1408574b0 flags);
bool FUN_1411f96f0(Source_FUN_1408574b0* source, Flags_FUN_1408574b0 flags);
bool FUN_1403f4d70(Source_FUN_1408574b0* source);
Made_FUN_1408574b0* FUN_14085f350(void* memory, Source_FUN_1408574b0* source, void* target, void* extra, Flags_FUN_1408574b0 flags);
Made_FUN_1408574b0* FUN_14085fa40(void* memory, Source_FUN_1408574b0* source, void* target, void* extra, Flags_FUN_1408574b0 flags);
Made_FUN_1408574b0* FUN_14085f6d0(void* memory, Source_FUN_1408574b0* source, void* target, void* extra, Flags_FUN_1408574b0 flags);
Made_FUN_1408574b0* FUN_14085fdb0(void* memory, Source_FUN_1408574b0* source, void* target, void* extra, Flags_FUN_1408574b0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1408574b0* FUN_1408574b0(Source_FUN_1408574b0* source, void* target, void* extra, Flags_FUN_1408574b0 flags)
{
	Made_FUN_1408574b0* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x140);
			made = memory ? FUN_14085f350(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xE8);
			made = memory ? FUN_14085fa40(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? FUN_14085f6d0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? FUN_14085fdb0(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1408574b0

// @f4 0x140857690
namespace f4m_140857690 {
// The combat behavior expression templates only have to name the node's
// vtable here; their bodies live in the game's own headers.
template <class T> class CombatBehaviorExpression;
template <class F> class CombatBehaviorFunc;
template <class F, class E> class CombatBehaviorFunc1;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

// Heap context initialiser, and the node base's constructor.
void FUN_141b0f450(void* context, void* mode);
void FUN_1410cb900(void* object);

// The two function objects a conditional node copies out of its input.
struct CombatBehaviorNodeInput {
    void* condition;
    void* expression;
};

// src: RTTI
template <class Expr>
class CombatBehaviorTreeConditionalNode {
public:
    CombatBehaviorTreeConditionalNode() {}
    virtual void Unknown() {}
    uint8_t baseData[0x20];
    void* condition;
    void* expression;
    bool enabled;
};

typedef CombatBehaviorTreeConditionalNode<
    CombatBehaviorExpression<
        CombatBehaviorFunc1<bool (*)(float),
            CombatBehaviorExpression<CombatBehaviorFunc<float (*)(void)> > > > > CombatBehaviorConditionalNode;

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

void* FUN_140857690(CombatBehaviorNodeInput* input, bool flag)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CombatBehaviorConditionalNode* node =
        static_cast<CombatBehaviorConditionalNode*>(DAT_1438cc980.Allocate(0x40, 0, false));
    if (node) {
        FUN_1410cb900(node);
        new (node) CombatBehaviorConditionalNode;
        node->condition = input->condition;
        node->expression = input->expression;
        node->enabled = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_140857690

// @f4 0x140857730
namespace f4m_140857730 {
class MemoryManager {
protected:
    static void UpdateInitState(char* state, uint32_t* initFlag);
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    static void EnsureInit(char* state, uint32_t* initFlag) {
        if (*initFlag != 2) {
            UpdateInitState(state, initFlag);
        }
    }
};

extern "C" char DAT_1438cc980[1];
extern "C" uint32_t DAT_1438cce00;

class CombatBehaviorContextChargingMovement {};

template <class C, class F, class A>
class CombatBehaviorMemberFunc1 {};

template <class E>
class CombatBehaviorExpression {
public:
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
};

template <class F, class E>
class CombatBehaviorFunc1 {};

class CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode();
    virtual void V0();
    uint8_t pad08[0x20];
};

template <class Expr>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode {
public:
    Expr expr;
    bool flag;
    __forceinline CombatBehaviorTreeConditionalNode(const Expr& e, bool f) : expr(e), flag(f) {}
    virtual void V0();
};

typedef CombatBehaviorExpression<
    CombatBehaviorFunc1<
        bool (*)(float),
        CombatBehaviorExpression<
            CombatBehaviorMemberFunc1<
                CombatBehaviorContextChargingMovement,
                float (CombatBehaviorContextChargingMovement::*)(bool) const,
                bool>>>>
    TargetExpr;

typedef CombatBehaviorTreeConditionalNode<TargetExpr> TargetNode;

extern "C" TargetNode* FUN_140857730(const TargetExpr& expr, bool flag) {
    MemoryManager::EnsureInit(DAT_1438cc980, &DAT_1438cce00);
    void* mem = reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(0x50, 0, false);
    if (mem) {
        return new (mem) TargetNode(expr, flag);
    }
    return nullptr;
}
}   // namespace f4m_140857730

// @f4 0x1408577e0
namespace f4m_1408577e0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int32_t* flags);
extern void FUN_1410cb900(void* object);

class CombatBehaviorContextChargingMovement;

template <class T, class MemberFunc>
class CombatBehaviorMemberFunc { };

template <class T>
class CombatBehaviorExpression { };

template <class Func, class Expr>
class CombatBehaviorFunc1 { };

// The 24 bytes the node copies out of its first parameter.
struct CombatBehaviorSource {
    void* first;
    void* second;
    void* third;
};

// src: RTTI (?$CombatBehaviorTreeConditionalNode@...@@6B@)
template <class Expr>
class CombatBehaviorTreeConditionalNode {
public:
    CombatBehaviorTreeConditionalNode(const CombatBehaviorSource* source, bool flag)
        : field28(source->first), field30(source->second), field38(source->third), flag40(flag) { }

    virtual void Evaluate() { }

private:
    uint8_t unk_08[0x20];
    void* field28;
    void* field30;
    void* field38;
    bool flag40;
    uint8_t unk_41[7];
};

typedef float (CombatBehaviorContextChargingMovement::*ChargingMovementFunc)();
typedef CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, ChargingMovementFunc> MemberFuncExpression;
typedef CombatBehaviorExpression<MemberFuncExpression> InnerExpression;
typedef CombatBehaviorFunc1<bool (*)(float), InnerExpression> ChargingExpression;
typedef CombatBehaviorExpression<ChargingExpression> OuterExpression;
typedef CombatBehaviorTreeConditionalNode<OuterExpression> ConditionalNode;

static_assert(sizeof(ConditionalNode) == 0x48, "node size");

ConditionalNode* FUN_1408577e0(const CombatBehaviorSource* source, bool flag) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    ConditionalNode* node = (ConditionalNode*)DAT_1438cc980.Allocate(0x48, 0, false);
    if (node) {
        FUN_1410cb900(node);
        new (node) ConditionalNode(source, flag);
        return node;
    }
    return 0;
}
}   // namespace f4m_1408577e0

// @f4 0x140857920
namespace f4m_140857920 {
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
class CombatBehaviorContextChargingMovement;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::Create();
}   // namespace f4m_140857920

// @f4 0x140857990
namespace f4m_140857990 {
struct Pair {
    void* first;
    uint64_t second;
};

// FUN_140857990: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* FUN_140857990(Pair* result, void* first)
{
    Pair local;
    local.first = first;
    *result = local;
    return result;
}
}   // namespace f4m_140857990

// @f4 0x140857a50
namespace f4m_140857a50 {
struct ValueField
{
    float value;
    uint8_t unknown004[4];
};

struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    ValueField value010;
};

Value* FUN_140857a50(Value* output, Value* object, const float* source)
{
    Value result;
    result.unknown000 = object->unknown000;
    result.unknown008 = object->unknown008;
    result.value010.value = *source;
    *output = result;
    return output;
}
}   // namespace f4m_140857a50

// @f4 0x140857aa0
namespace f4m_140857aa0 {
struct Value
{
    uint64_t first;
    uint64_t second;
    uint8_t third;
};

Value* FUN_140857aa0(Value* destination, const Value* source, const uint8_t* value)
{
    Value temporary = { source->first, source->second, *value };
    *destination = temporary;
    return destination;
}
}   // namespace f4m_140857aa0

// @f4 0x140857af0
namespace f4m_140857af0 {
struct Value
{
    uint64_t first;
    uint64_t second;
    uint8_t third;
};

Value* FUN_140857af0(Value* destination, const Value* source, const uint8_t* value)
{
    Value temporary = { source->first, source->second, *value };
    *destination = temporary;
    return destination;
}
}   // namespace f4m_140857af0

// @f4 0x140857b50
namespace f4m_140857b50 {
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

struct Vec3 {
    float x;
    float y;
    float z;
};

struct NavMesh;

struct Goal {
    NavMesh* pNavMesh;
    unsigned short usTriangle;
    int unk0A;
    Vec3 Location;
};

struct RefCounted {
    void** vtable;
    long refCount;
};

struct GoalPolicy {
    void* pSearch;
    Goal Goal;
    RefCounted* spTargetLocationSearch;
    RefCounted* spSearchData;
};

struct GoalData {
    void* pSearch;
    Goal Goal;
    RefCounted* spTargetLocationSearch;
    RefCounted* spSearchData;
};

struct NodeMap {
    int unk00, unk04, unk08, unk0C;
    int unk10, unk14, unk18, unk1C;
    int unk20, unk24, unk28, unk2C;
};

struct SearchData {
    int unk00, unk04, unk08, unk0C, unk10, unk14;
    RefCounted* spTargetLocationSearch;
    RefCounted* spSearchData;
    int unk28, unk2C;
    NodeMap nodeMap;
};

struct Request {
    RefCounted* spRequest;
    GoalData GoalData;
    SearchData SearchData;
};

void FUN_1408610d0(SearchData* searchData, const void* searchPolicy);
void* FUN_1408572d0(void* actor, Request* request, void* destination, __int64 params);
void FUN_140861d80(NodeMap* nodeMap);

// src: PDB 1.10.155 -- CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge,CombatPathDestinationActor>
void* FUN_140857b50(void* apActor, const GoalPolicy* arGoalPolicy,
                    const void* arSearchPolicy, void* arDestination, __int64 aParameters)
{
    Request request;
    request.GoalData.pSearch = arGoalPolicy->pSearch;
    request.GoalData.Goal.pNavMesh = arGoalPolicy->Goal.pNavMesh;
    request.GoalData.Goal.usTriangle = arGoalPolicy->Goal.usTriangle;
    request.GoalData.Goal.Location.x = arGoalPolicy->Goal.Location.x;
    request.GoalData.Goal.Location.y = arGoalPolicy->Goal.Location.y;
    request.GoalData.Goal.Location.z = arGoalPolicy->Goal.Location.z;

    RefCounted* targetSearch = arGoalPolicy->spTargetLocationSearch;
    request.spRequest = nullptr;
    request.GoalData.spTargetLocationSearch = targetSearch;
    if (targetSearch) _InterlockedIncrement(&targetSearch->refCount);
    request.GoalData.spTargetLocationSearch = targetSearch;

    RefCounted* searchData = arGoalPolicy->spSearchData;
    request.GoalData.spSearchData = searchData;
    if (searchData) _InterlockedIncrement(&searchData->refCount);
    request.GoalData.spSearchData = searchData;

    FUN_1408610d0(&request.SearchData, arSearchPolicy);
    void* result = FUN_1408572d0(apActor, &request, arDestination, aParameters);
    FUN_140861d80(&request.SearchData.nodeMap);

    RefCounted* p;
    p = request.SearchData.spSearchData;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        ((void(*)(RefCounted*))p->vtable[1])(p);
    p = request.SearchData.spTargetLocationSearch;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        ((void(*)(RefCounted*))p->vtable[1])(p);
    p = request.GoalData.spSearchData;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        ((void(*)(RefCounted*))p->vtable[1])(p);
    p = request.GoalData.spTargetLocationSearch;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        ((void(*)(RefCounted*))p->vtable[1])(p);
    p = request.spRequest;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        ((void(*)(RefCounted*, int))p->vtable[0])(p, 1);
    return result;
}
}   // namespace f4m_140857b50

// @f4 0x140857ca0
namespace f4m_140857ca0 {
struct StackArg { void* ptr; };

struct RefObject {
    virtual void release(int mode) = 0;
    long refCount;
};

struct RefPtr {
    RefObject* ptr;
    ~RefPtr() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->release(1);
        }
    }
};

struct SourceData {
    void* handle;
    float a0, a1, a2, a3, a4, a5, a6;
};

struct ExtraData {
    void* slots[4];
};

struct RequestData {
    RefPtr ref;
    void* handle;
    float a0, a1, a2, a3, a4, a5, a6;
    void* slots[4];
};

extern "C" void* FUN_1408574b0(void* owner, RequestData* request, void* arg4, StackArg arg5);

void* FUN_140857ca0(void* owner, const SourceData* src, const ExtraData* extra, void* arg4, StackArg arg5) {
    RequestData req;
    req.ref.ptr = nullptr;
    req.handle = src->handle;
    req.a0 = src->a0;
    req.a1 = src->a1;
    req.a2 = src->a2;
    req.a3 = src->a3;
    req.a4 = src->a4;
    req.a5 = src->a5;
    req.a6 = src->a6;
    req.slots[0] = extra->slots[0];
    req.slots[1] = extra->slots[1];
    req.slots[2] = extra->slots[2];
    req.slots[3] = extra->slots[3];

    void* result = FUN_1408574b0(owner, &req, arg4, arg5);
    return result;
}
}   // namespace f4m_140857ca0

// @f4 0x140857d70
namespace f4m_140857d70 {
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
class RandomChanceChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorChildSelector;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChanceChildSelector> >::Create();
}   // namespace f4m_140857d70

// @f4 0x140857de0
namespace f4m_140857de0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void FUN_1410cb900(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint8_t DAT_142d0b5e8;

struct CombatBehaviorTreeNodeObject1_140857de0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" CombatBehaviorTreeNodeObject1_140857de0* FUN_140857de0(uint32_t* param)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    CombatBehaviorTreeNodeObject1_140857de0* obj =
        static_cast<CombatBehaviorTreeNodeObject1_140857de0*>(
            FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (obj != nullptr) {
        FUN_1410cb900(obj);
        obj->vtable = &DAT_142d0b5e8;
        obj->unk28 = *param;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140857de0

// @f4 0x140857e60
namespace f4m_140857e60 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is FUN_1410cb900.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    char pad08[0x28 - 0x8];
};

class NextChildSelector;

template <class Selector>
class CombatBehaviorFallbackSelector;

// src: RTTI (vtable ??_7?$CombatBehaviorTreeNodeObject@V?$CombatBehaviorFallbackSelector@VNextChildSelector@@@@@@6B@)
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeNodeObject() throw() {}
    virtual ~CombatBehaviorTreeNodeObject();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
};

typedef CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<NextChildSelector> > FallbackNode_140857e60;

CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900* FUN_140857e60()
{
    return new FallbackNode_140857e60;
}
}   // namespace f4m_140857e60

// @f4 0x140857ed0
namespace f4m_140857ed0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
// Vtable of CombatBehaviorTreeNodeObject<CombatBehaviorAOEAttack>.
extern char DAT_142d0b108;

// A behaviour-tree node; only its vtable pointer is touched here.
struct CombatBehaviorTreeNode {
    const void* vtable;
};

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void FUN_1410cb900(CombatBehaviorTreeNode* node);

// Allocates a 0x28-byte node, runs the base initialiser on it and installs the node's vtable.
CombatBehaviorTreeNode* FUN_140857ed0()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, false));
    if (node != 0)
    {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d0b108;
        return node;
    }

    return 0;
}
}   // namespace f4m_140857ed0

// @f4 0x140857f40
namespace f4m_140857f40 {
extern const unsigned char DAT_142d0b7c8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" {
void FUN_1410cb900(void* node);
void* FUN_141b0efd0(unsigned char* buffer, unsigned int size, unsigned int arg3, bool arg4);
void FUN_141b0f450(unsigned char* buffer, unsigned int* fence);
}

// src: PDB 1.10.155 - CombatBehaviorTreeNode
struct CombatBehaviorTreeNode
{
    const unsigned char* vftable;
};

// CombatBehaviorTree::CreateObject<CombatBehaviorAdvance>  // src: PDB 1.10.155
CombatBehaviorTreeNode* FUN_140857f40()
{
    if (DAT_1438cce00 != 2u)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    CombatBehaviorTreeNode* node =
        (CombatBehaviorTreeNode*)FUN_141b0efd0(DAT_1438cc980, 0x28u, 0u, false);
    if (node != nullptr)
    {
        FUN_1410cb900(node);
        node->vftable = DAT_142d0b7c8;
        return node;
    }
    return node;
}
}   // namespace f4m_140857f40

// @f4 0x140857fb0
namespace f4m_140857fb0 {
struct Result1;
struct Object;
struct Arg1;
struct Arg2;

struct Result1
{
	void** pVtable;
	char pad08[0x20];
	unsigned int u28;
	unsigned int u2c;
	unsigned char u30;
};

struct Object
{
	unsigned int u0;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned char u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d0ae68[];
void FUN_141b0f450(void*, void*);
void FUN_1410cb900(Result1*);

Result1* FUN_140857fb0(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	FUN_1410cb900(r1);
	r1->pVtable = DAT_142d0ae68;
	r1->u28 = apThis->u0;
	r1->u2c = apArg1->u0;
	r1->u30 = (unsigned char)apArg2->u0;
	}
	return r1;
}
}   // namespace f4m_140857fb0
