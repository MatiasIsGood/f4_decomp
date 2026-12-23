// src/f4staging/f4blk_141150000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14115c040
namespace f4m_14115c040 {
struct CombatBehaviorThread;

// src: PDB 1.10.155 (CombatBehaviorThread::Ascend)
void FUN_1410c7be0(CombatBehaviorThread* thread);

struct CombatPath
{
	virtual void VFunc00();
	virtual void VFunc08();
	virtual void VFunc10();
	virtual void VFunc18();
	virtual void VFunc20();
	virtual void Update(); // 0x28
	char pad08[0x0C];
	int eState; // 0x14
};

struct CombatBehaviorPursueTarget
{
	CombatPath* path; // NiPointer<CombatPath> spPath, src: PDB 1.10.155
};

// src: PDB 1.10.155 (CombatBehaviorPursueTarget::Update)
void FUN_14115c040(CombatBehaviorPursueTarget* self)
{
	self->path->Update();
	if ((unsigned int)(self->path->eState - 1) > 3)
	{
		extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
		FUN_1410c7be0(DAT_146a8c8f0);
	}
}
}   // namespace f4m_14115c040

// @f4 0x14115c0c0
namespace f4m_14115c0c0 {
// src: reasoned — BSAutoQueuedResource-style shared-pointer assignment (lock inc/dec + virtual release slot 1)
struct Res14115c0c0 {
    virtual void slot0() {}
    virtual void slot1() {}
    volatile long ref;   // +0x08
};

struct Holder14115c0c0 {
    Res14115c0c0* ptr;       // +0x00
};

extern "C" Res14115c0c0* FUN_14108b190(Res14115c0c0*);

void FUN_14115c0c0(Holder14115c0c0* self, Res14115c0c0* p)
{
    Res14115c0c0* np = FUN_14108b190(p);
    Res14115c0c0* old = self->ptr;
    if (old == np) return;
    if (np) _InterlockedIncrement(&np->ref);
    self->ptr = np;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->slot1();
    }
}
}   // namespace f4m_14115c0c0

// @f4 0x14115c150
namespace f4m_14115c150 {
struct Node_14115c150
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_14115c150* a_node, Node_14115c150* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_14115c150
{
    Node_14115c150* node;
};

uint32_t FUN_14115c150(NodeRef_14115c150* a_this, Node_14115c150* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14115c150

// @f4 0x14115c1c0
namespace f4m_14115c1c0 {
struct Node_14115c1c0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_14115c1c0* a_node, Node_14115c1c0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_14115c1c0
{
    Node_14115c1c0* node;
};

uint32_t FUN_14115c1c0(NodeRef_14115c1c0* a_this, Node_14115c1c0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14115c1c0

// @f4 0x14115c230
namespace f4m_14115c230 {
struct Node_14115c230 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_14115c230)(Node_14115c230*, Node_14115c230*);
extern PredFn_14115c230** DAT_145a5cf50;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int FUN_14115c230(Node_14115c230** a, Node_14115c230* b) {
    if ((b->flags & 0x80) != 0) {
        Node_14115c230* n = *a;
        if (DAT_145a5cf50[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14115c230

// @f4 0x14115c9e0
namespace f4m_14115c9e0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14115c9e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14115c9e0

// @f4 0x14115ca60
namespace f4m_14115ca60 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14115ca60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14115ca60

// @f4 0x14115caf0
namespace f4m_14115caf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14115caf0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14115caf0

// @f4 0x14115cb10
namespace f4m_14115cb10 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14115cb10(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14115cb10

// @f4 0x14115cb60
namespace f4m_14115cb60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14115cb60(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14115cb60

// @f4 0x14115cbb0
namespace f4m_14115cbb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14115cbb0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14115cbb0

// @f4 0x14115cce0
namespace f4m_14115cce0 {
extern "C" void* FUN_1410c9860(void* aSub);
extern "C" void* FUN_1410c97a0(void* aSub);

struct Self
{
    float (*m_pfn0)(void* a1, void* a2);
    char m_sub8[0x08];
    float m_f10;
};

int FUN_14115cce0(Self* self)
{
    void* a = FUN_1410c9860((char*)self + 9);
    void* b = FUN_1410c97a0((char*)self + 8);
    float r = self->m_pfn0(b, a);
    return !(r >= self->m_f10);
}
}   // namespace f4m_14115cce0

// @f4 0x14115cd80
namespace f4m_14115cd80 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct OwnerCallbackHolder {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* FUN_1410c0bb0(OwnerCallbackHolder* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to FUN_1410c0bb0(owner).
uint32_t FUN_14115cd80(OwnerCallbackHolder* owner)
{
    return owner->test(FUN_1410c0bb0(owner));
}
}   // namespace f4m_14115cd80

// @f4 0x14115cda0
namespace f4m_14115cda0 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct OwnerCallbackHolder {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* FUN_1410c0b30(OwnerCallbackHolder* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to FUN_1410c0b30(owner).
uint32_t FUN_14115cda0(OwnerCallbackHolder* owner)
{
    return owner->test(FUN_1410c0b30(owner));
}
}   // namespace f4m_14115cda0

// @f4 0x14115cdc0
namespace f4m_14115cdc0 {
uint64_t FUN_1410c0c30();
uint64_t FUN_1410c97a0(uint64_t);
typedef uint64_t (*MemberCallback14115cdc0_24)(uint64_t, uint64_t);

uint32_t FUN_14115cdc0(uint64_t arg1)
{
    const uint64_t callResult131 = FUN_1410c0c30();
    const uint64_t callResult251 = FUN_1410c97a0(arg1 + 0x8);
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback14115cdc0_24*>(arg1))(callResult131, callResult251);
    return static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint8_t>(callResult361) == 0));
}
}   // namespace f4m_14115cdc0

// @f4 0x14115ce00
namespace f4m_14115ce00 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct NegatedCallbackOwner {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* FUN_1410c0b30(NegatedCallbackOwner* owner);   // the input for the test

// src: the function's name is not known. Returns 1 when the owner's callback fails for FUN_1410c0b30(owner), else 0.
uint32_t FUN_14115ce00(NegatedCallbackOwner* owner)
{
    return owner->test(FUN_1410c0b30(owner)) ? 0 : 1;
}
}   // namespace f4m_14115ce00

// @f4 0x14115ce30
namespace f4m_14115ce30 {
uint64_t FUN_1410c0c30();
uint64_t FUN_1410c97a0(uint64_t);
typedef uint64_t (*MemberCallback14115ce30_24)(uint64_t, uint64_t);

uint32_t FUN_14115ce30(uint64_t arg1)
{
    const uint64_t callResult131 = FUN_1410c0c30();
    const uint64_t callResult251 = FUN_1410c97a0(arg1 + 0x8);
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback14115ce30_24*>(arg1))(callResult131, callResult251);
    return static_cast<uint32_t>(static_cast<uint8_t>(callResult361));
}
}   // namespace f4m_14115ce30

// @f4 0x14115ce70
namespace f4m_14115ce70 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct OwnerCallbackHolder {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* FUN_1410c0bb0(OwnerCallbackHolder* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to FUN_1410c0bb0(owner).
uint32_t FUN_14115ce70(OwnerCallbackHolder* owner)
{
    return owner->test(FUN_1410c0bb0(owner));
}
}   // namespace f4m_14115ce70

// @f4 0x14115ce90
namespace f4m_14115ce90 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct OwnerCallbackHolder {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* FUN_1410c0b30(OwnerCallbackHolder* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to FUN_1410c0b30(owner).
uint32_t FUN_14115ce90(OwnerCallbackHolder* owner)
{
    return owner->test(FUN_1410c0b30(owner));
}
}   // namespace f4m_14115ce90

// @f4 0x14115ceb0
namespace f4m_14115ceb0 {
uint64_t FUN_1410c0c30();
uint64_t FUN_1410c97a0(uint64_t);
typedef uint64_t (*MemberCallback14115ceb0_24)(uint64_t, uint64_t);

uint32_t FUN_14115ceb0(uint64_t arg1)
{
    const uint64_t callResult131 = FUN_1410c0c30();
    const uint64_t callResult251 = FUN_1410c97a0(arg1 + 0x8);
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback14115ceb0_24*>(arg1))(callResult131, callResult251);
    return static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint8_t>(callResult361) == 0));
}
}   // namespace f4m_14115ceb0

// @f4 0x14115cef0
namespace f4m_14115cef0 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct NegatedCallbackOwner {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* FUN_1410c0b30(NegatedCallbackOwner* owner);   // the input for the test

// src: the function's name is not known. Returns 1 when the owner's callback fails for FUN_1410c0b30(owner), else 0.
uint32_t FUN_14115cef0(NegatedCallbackOwner* owner)
{
    return owner->test(FUN_1410c0b30(owner)) ? 0 : 1;
}
}   // namespace f4m_14115cef0

// @f4 0x14115cf20
namespace f4m_14115cf20 {
extern "C" void* FUN_1410c9860(void* self);
extern "C" void* FUN_1410c97a0(void* self);

extern "C" void FUN_14115cf20(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* a = FUN_1410c9860(p + 9);
    void* b = FUN_1410c97a0(p + 8);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(*reinterpret_cast<void**>(self));
    fn(b, a);
}
}   // namespace f4m_14115cf20

// @f4 0x14115cf60
namespace f4m_14115cf60 {
class Actor;
class TESObjectREFR;

class CombatBehaviorTree {
public:
    class CombatBehaviorAttacker {};
    class CombatBehaviorTarget {};
};

struct OpLessThan;

template <class Function, class First, class Second>
class CombatBehaviorFunc2 {
    Function function;
    First first;
    Second second;
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const Left& left, const Right& right) : left(left), right(right) {}

private:
    Left left;
    Right right;
};

template <class Value>
class CombatBehaviorExpression {
public:
    explicit CombatBehaviorExpression(const Value& value) : value(value) {}

    template <class Right>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<Value, Right, OpLessThan> >
    operator<(const Right& arValue1);

private:
    Value value;
};

typedef float (*ReferenceDistance)(const TESObjectREFR*, const TESObjectREFR*);
typedef CombatBehaviorFunc2<ReferenceDistance, CombatBehaviorTree::CombatBehaviorAttacker,
                            CombatBehaviorTree::CombatBehaviorTarget> DistanceFunction;
typedef CombatBehaviorBinaryExpression<DistanceFunction, float, OpLessThan> DistanceComparison;

// src: PC_PDB_2019 0x14115cf60
template <>
template <>
CombatBehaviorExpression<DistanceComparison>
CombatBehaviorExpression<DistanceFunction>::operator< <float>(const float& arValue1)
{
    return CombatBehaviorExpression<DistanceComparison>(DistanceComparison(value, arValue1));
}
}   // namespace f4m_14115cf60

// @f4 0x14115cfc0
namespace f4m_14115cfc0 {
void FUN_14115d060(void* apThis);

void* FUN_14115cfc0(void* apThis)
{
	FUN_14115d060(apThis);
	return apThis;
}
}   // namespace f4m_14115cfc0

// @f4 0x14115cfe0
namespace f4m_14115cfe0 {
void FUN_14115d170(void* apThis);

void* FUN_14115cfe0(void* apThis)
{
	FUN_14115d170(apThis);
	return apThis;
}
}   // namespace f4m_14115cfe0
