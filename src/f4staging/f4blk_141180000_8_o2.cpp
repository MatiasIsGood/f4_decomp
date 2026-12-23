// src/f4staging/f4blk_141180000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141188010
namespace f4m_141188010 {
// src: RTTI. Partial layout through the reference data preceding the Actor bases.
class TESObjectREFR : public TESForm
{
    uint64_t unknown20, unknown28, unknown30, unknown38;
    uint64_t unknown40, unknown48, unknown50, unknown58;
    uint64_t unknown60, unknown68, unknown70, unknown78;
    uint64_t unknown80, unknown88, unknown90, unknown98;
    uint64_t unknownA0, unknownA8, unknownB0, unknownB8;
    uint64_t unknownC0, unknownC8, unknownD0, unknownD8;
    uint64_t unknownE0, unknownE8, unknownF0, unknownF8;
    uint64_t unknown100, unknown108;
};

// src: RTTI. Partial base declarations for the Actor adjustment.
class MagicTarget
{
protected:
    virtual ~MagicTarget();
    uint64_t unknown08, unknown10;
};

class ActorState
{
protected:
    virtual ~ActorState();
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 0x1410c0ca0
class CombatBehaviorController
{
    template <class Object, class Member> friend class CombatBehaviorMemberFunc;

protected:
    static Actor* GetCurrentAttacker();
};

// src: PC_PDB_2019 0x141188010
enum FLY_STATE : int;
struct OpNotEquals {};
struct OpOr {};

template <class Object, class Member>
class CombatBehaviorMemberFunc;

template <class Object, class Result, class MemberClass>
class CombatBehaviorMemberFunc<Object, Result (MemberClass::*)() const>
{
public:
    Result (MemberClass::*function)() const; // src: reasoned from the stored member function call

    Result Evaluate() const // src: reasoned from evaluation against the current attacker
    {
        Object* attacker = CombatBehaviorController::GetCurrentAttacker();
        MemberClass* receiver = attacker ? &static_cast<MemberClass&>(*attacker) : nullptr;
        return (receiver->*function)();
    }
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression
{
public:
    Left left;   // src: reasoned from operand evaluation order
    Right right;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression; // src: reasoned from the stored expression type
};

// src: RTTI and the node's child and name lookup declarations.
template <class Item, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class CombatBehaviorTreeNode
{
protected:
    virtual ~CombatBehaviorTreeNode();

    CombatBehaviorTreeNode* parent;
    BSFixedString name;
    BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator> children;
};

template <class Value, class Expression>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode
{
public:
    virtual Value GetValue() const;

private:
    Expression valueExpression; // src: reasoned from the expression stored on the node
};

typedef CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> AttackerPredicate;
typedef CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> AttackerFlyState;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<AttackerFlyState, FLY_STATE, OpNotEquals>> FlyStateComparison;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<AttackerPredicate, FlyStateComparison, OpOr>> MovementCondition;

// src: PC_PDB_2019 0x141188010
template <>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, MovementCondition>::GetValue() const
{
    const MovementCondition& condition = valueExpression;
    const AttackerPredicate& predicate = condition.expression.left;
    const FlyStateComparison& flyState = condition.expression.right;

    int result;
    if (predicate.Evaluate() || flyState.expression.left.Evaluate() != flyState.expression.right)
        result = 1;
    else
        result = 0;

    // Q14: The expression result is narrowed before conversion to the node's value type.
    return static_cast<uint8_t>(result);
}
}   // namespace f4m_141188010

// @f4 0x141188070
namespace f4m_141188070 {
// A behavior-tree value node evaluates a member function on the owning
// combat inventory and compares its floating-point result to a stored
// threshold (OpGreaterThan).  src: RTTI (template name, virtual slot 10)
struct CombatBehaviorTreeValueNode {
    char state[0x30];                       // base / expression state
    float (__cdecl *evaluate)(void* obj);   // +0x30: bound member-function thunk
    float threshold;                        // +0x38: comparison operand
};

// Resolves the inventory the node reads from.  src: callee symbol FUN_1410c0b70
void* FUN_1410c0b70(CombatBehaviorTreeValueNode* node);

int FUN_141188070(CombatBehaviorTreeValueNode* node)
{
    void* owner = FUN_1410c0b70(node);
    float value = node->evaluate(owner);
    return value > node->threshold;
}
}   // namespace f4m_141188070

// @f4 0x1411880a0
namespace f4m_1411880a0 {
class CombatState {};
class __multiple_inheritance Actor;

extern "C" CombatState* FUN_1410c0b30();

template <class Object, class Member>
class CombatBehaviorMemberFunc;

class CombatBehaviorController {
protected:
    static Actor* GetCurrentAttacker();

    template <class Object, class Member>
    friend class CombatBehaviorMemberFunc;
};

template <class Object, class Member>
class CombatBehaviorMemberFunc {
public:
    bool operator()() const
    {
        const Object* object = GetObject(static_cast<Object*>(0));
        return (object->*function)();
    }

private:
    static const CombatState* GetObject(CombatState*) { return FUN_1410c0b30(); }
    static const Actor* GetObject(Actor*) { return CombatBehaviorController::GetCurrentAttacker(); }

    Member function;
};

template <class Value>
class CombatBehaviorExpression {
public:
    bool operator()() const { return value(); }

private:
    Value value;
};

struct OpOr {
    template <class Result, class Left, class Right>
    static bool Apply(const Left& left, const Right& right)
    {
        return left() || right();
    }
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression {
public:
    bool operator()() const { return Operation::template Apply<unsigned>(left, right); }

private:
    Left left;
    Right right;
};

class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();

private:
    char nodeData[0x20];
};

class CombatBehaviorTreeWrapperNode : public CombatBehaviorTreeNode {
    CombatBehaviorTreeNode* child;
};

template <class Result>
class CombatBehaviorTreeValueNode : public CombatBehaviorTreeWrapperNode {
public:
    virtual Result GetValue() const = 0;
};

template <class Result, class Expression>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode<Result> {
public:
    Result GetValue() const override;

private:
    Expression expression;
};

typedef CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const> StateMember;
typedef CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> ActorMember;
typedef CombatBehaviorBinaryExpression<StateMember, CombatBehaviorExpression<ActorMember>, OpOr> EitherPredicate;
typedef CombatBehaviorExpression<EitherPredicate> EitherExpression;

// src: PC_PDB_2019 0x1411880a0
template <>
unsigned CombatBehaviorTreeValueNodeT<unsigned, EitherExpression>::GetValue() const
{
    return expression();
}
}   // namespace f4m_1411880a0

// @f4 0x1411880f0
namespace f4m_1411880f0 {
class __single_inheritance FUN_1411880f0_Target;
typedef bool (FUN_1411880f0_Target::*FUN_1411880f0_Method)();

struct FUN_1411880f0_Ref
{
    uint8_t data[8];
};
FUN_1411880f0_Target* FUN_1410c97a0(FUN_1411880f0_Ref* ref);

// Reasoned: a bound member call; invokes the method (0x30) on the referenced target (0x38).
struct FUN_1411880f0_Call
{
    uint32_t FUN_1411880f0();

    uint8_t              unk00[0x30];
    FUN_1411880f0_Method method; // 0x30
    FUN_1411880f0_Ref    target; // 0x38
};

uint32_t FUN_1411880f0_Call::FUN_1411880f0()
{
    return (FUN_1410c97a0(&target)->*method)();
}
}   // namespace f4m_1411880f0

// @f4 0x141188120
namespace f4m_141188120 {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is FUN_1410cb900.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    char pad08[0x28 - 0x8];
};

class Actor;

namespace CombatBehaviorTree
{
    class CombatBehaviorAttacker
    {
    public:
        void* data;
    };
}

Actor* FUN_1410c97a0(CombatBehaviorTree::CombatBehaviorAttacker* attacker);

struct OpNot;

template <class Function, class Argument>
class CombatBehaviorFunc1
{
public:
    Function function;
    Argument argument;
};

template <class Expression, class Op>
class CombatBehaviorUnaryExpression
{
public:
    Expression expression;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression;
};

struct ValueContext_141188120 { void* pad; };

template <class T, class Value>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    virtual ~CombatBehaviorTreeValueNodeT();
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual int FUN_141188120();

    ValueContext_141188120* context;    // 0x28
    Value value;                        // 0x30
};

typedef CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot> > NotExpression_141188120;

template <>
int CombatBehaviorTreeValueNodeT<bool, NotExpression_141188120>::FUN_141188120()
{
    return !value.expression.expression.function(FUN_1410c97a0(&value.expression.expression.argument));
}
}   // namespace f4m_141188120

// @f4 0x141188150
namespace f4m_141188150 {
// Returns the base address for the offset.  src: reasoned name
extern "C" void* FUN_1410c0ca0(void* aSelf);

// The object being queried.  src: reasoned name
struct Self
{
    char pad000[0x30];
    bool (*m_pfn30)(void* aArg);  // 0x30
    int m_i38;                    // 0x38
};

// Reports whether the callback rejected the offset address.
// src: reasoned name
int FUN_141188150(Self* self)
{
    void* base = FUN_1410c0ca0(self);
    void* address = (char*)base + self->m_i38;
    bool ok = self->m_pfn30(address);
    return ok == 0;
}
}   // namespace f4m_141188150

// @f4 0x141188180
namespace f4m_141188180 {
void FUN_1410c50e0(void* apThis);
void FUN_14116cee0(void* apThis, void* apArg);

void FUN_141188180(char* apThis, void* apArg)
{
	FUN_1410c50e0(apThis);
	FUN_14116cee0(apThis + 8, apArg);
}
}   // namespace f4m_141188180

// @f4 0x1411881b0
namespace f4m_1411881b0 {
extern float DAT_142c5fdb0;
extern float DAT_142c48d68;

void FUN_14086c050(void* context, uint32_t size);
void FUN_1410c5060(void* object, float scale);
void FUN_14116cdc0(void* object, float value, bool flag);
void FUN_1410c50e0(void* object, void* data);
void FUN_14116cee0(void* object, void* data);

struct Builder_1411881b0
{
    uint8_t* base;                   
    uint8_t unk08[4];                
    uint32_t count;                  
    uint8_t unk10[0x110];            
    uint32_t otherOffset;            
};

void FUN_1411881b0(void* context, Builder_1411881b0* builder, void* data)
{
    uint32_t newCount = builder->count + 0x10;
    FUN_14086c050(builder, newCount);
    uint32_t oldCount = builder->count;
    builder->count = newCount;

    uint8_t* slot = oldCount + builder->base;
    if (slot != 0) {
        FUN_1410c5060(slot, DAT_142c5fdb0);
        FUN_14116cdc0(slot + 8, DAT_142c48d68, true);
    }

    uint8_t* other = builder->otherOffset + builder->base;
    FUN_1410c50e0(other, data);
    FUN_14116cee0(other + 8, data);
}
}   // namespace f4m_1411881b0

// @f4 0x141188240
namespace f4m_141188240 {
void FUN_14086c050(void*, int);

void FUN_141188240(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_141188240

// @f4 0x141188280
namespace f4m_141188280 {
void FUN_1410c50d0(void* apThis);
void FUN_14116cec0(void* apThis, void* apArg);

void FUN_141188280(char* apThis, void* apArg)
{
	FUN_1410c50d0(apThis);
	FUN_14116cec0(apThis + 8, apArg);
}
}   // namespace f4m_141188280

// @f4 0x1411882b0
namespace f4m_1411882b0 {
uint64_t FUN_1410c50d0(uint64_t, uint64_t);
uint64_t FUN_14116cec0(uint64_t, uint64_t);

uint64_t FUN_1411882b0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_1410c50d0((static_cast<uint64_t>(value1) + value2), arg3);
    return FUN_14116cec0((static_cast<uint64_t>(value1) + value2) + 0x8, arg3);
}
}   // namespace f4m_1411882b0

// @f4 0x1411882f0
namespace f4m_1411882f0 {
// Does nothing (an empty override or callback).
void FUN_1411882f0()
{
}
}   // namespace f4m_1411882f0

// @f4 0x141188300
namespace f4m_141188300 {
void FUN_1410c5090();

void FUN_141188300(void)
{
    FUN_1410c5090();
    return;
}
}   // namespace f4m_141188300

// @f4 0x141188310
namespace f4m_141188310 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141188310 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c5090(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141188310 {
    void FUN_141188310(BehaviorThread141188310* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141188310::FUN_141188310(BehaviorThread141188310* thread)
{
    FUN_1410c5090(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141188310

// @f4 0x141188320
namespace f4m_141188320 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141188320 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c4fd0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141188320 {
    void FUN_141188320(BehaviorThread141188320* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141188320::FUN_141188320(BehaviorThread141188320* thread)
{
    FUN_1410c4fd0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141188320

// @f4 0x141188330
namespace f4m_141188330 {
class CombatBehaviorMovementIdle;

class CombatBehaviorTrackTarget;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141188330(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141188330

// @f4 0x141188340
namespace f4m_141188340 {
extern void FUN_1410c5020(void* value);

void FUN_141188340(void*, void* value)
{
    FUN_1410c5020(value);
}
}   // namespace f4m_141188340

// @f4 0x141188350
namespace f4m_141188350 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141188350(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141188350

// @f4 0x141188370
namespace f4m_141188370 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_141188370(void **item);
};

bool HolderStub::FUN_141188370(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_141188370

// @f4 0x1411883b0
namespace f4m_1411883b0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1411883b0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1411883b0

// @f4 0x1411883c0
namespace f4m_1411883c0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411883c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411883c0

// @f4 0x141188410
namespace f4m_141188410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141188410(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141188410

// @f4 0x141188460
namespace f4m_141188460 {
struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};
void FUN_141189ed0(Object* apThis);

Object* FUN_141188460(Object* apThis)
{
	FUN_141189ed0(apThis);
	apThis->u0 = 0;
	apThis->u8 = 0xffffffff;
	return apThis;
}
}   // namespace f4m_141188460

// @f4 0x141188490
namespace f4m_141188490 {
class NiAVObject;
class BGSEquipSlot;
class BGSEquipIndex {
public:
  unsigned index;
  BGSEquipIndex() : index(~0u) {}
};
class BSHandleRefObject : public NiRefObject {
public:
  void release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSEquipIndex GetEquipIndex(const BGSEquipSlot *) const;
};
class Actor : public TESObjectREFR {
public:
  NiAVObject *GetFireNode(BGSEquipIndex) const;
};

class CombatState;
class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pCombatState;
  char steering[0x18];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char executionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                              NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw() : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float DAT_145ac7a08;
extern const float DAT_14371e380;
class TESAmmo;
class BGSProjectile;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refs;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(const BGSObjectInstance &);
};
class CombatInventoryItem {
public:
  struct Methods {
    void *slots[6];
    float (*GetMaxRange)(const CombatInventoryItem *);
  } *methods;
  unsigned referenceCount, itemID;
  BGSObjectInstance Item;
  float fScore;
  unsigned Flags;
  const BGSEquipSlot *Slot;
};
class CombatInventoryItemRanged : public CombatInventoryItem {
public:
  TESAmmo *QAmmo() const;
};
class CombatAimController : public NiRefObject {
public:
  enum PRIORITY { kBowPriority = 4 };
  char targetingState[0x20];
  unsigned uiOwnerID, Flags;
  void SetOwnerID(const BGSObjectInstance &item, BGSEquipIndex equip) {
    uiOwnerID = (item.pObject ? item.pObject->iFormID << 8 : 0) | equip.index;
  }
  struct Timer {
    float fStartTime, fTargetTime;
    bool Expired() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }
  } UpdateTimer;
};
class CombatProjectileAimController : public CombatAimController {
public:
  char projectileData[0x74];
  float fAimVariance;
  char fireNodeState[0x18];
  CombatProjectileAimController(CombatController *, BGSProjectile *, const BGSObjectInstance &,
                                NiAVObject *, float, PRIORITY);
  void *operator new(size_t, void *memory) { return memory; }
  void operator delete(void *, void *) {}
  struct Methods {
    void *preceding[13];
    void (*Update)(CombatProjectileAimController *);
  };
  void release() { DecRefCount(); }
  void Update() { (*reinterpret_cast<Methods **>(this))->Update(this); }
  bool CanUpdate() const {
    return (static_cast<unsigned char>(~static_cast<unsigned char>(Flags >> 1)) & 1) != 0;
  }
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : TBO_InstanceData {};
  BGSProjectile *GetProjectile(const TESAmmo *, const InstanceData *) const;
};
class CombatBehaviorContextBow;
class CombatBehaviorContextBase;
template <class Context, class Base> class CombatBehaviorStaticBlackboardBase {};
template <class B> class CombatStaticBlackboard {
public:
  CombatStaticBlackboard();
};
template <class Context>
class CombatBehaviorContext
    : public CombatStaticBlackboard<
          CombatBehaviorStaticBlackboardBase<Context, CombatBehaviorContextBase>> {};
class CombatBehaviorContextBow : public CombatBehaviorContext<CombatBehaviorContextBow> {
public:
  NiPointer<CombatProjectileAimController> spAimController;
  BGSEquipIndex EquipIndex;
  CombatBehaviorContextBow(const CombatInventoryItem *) throw();
};

// src: PC_PDB_2019 0x141188490
CombatBehaviorContextBow::CombatBehaviorContextBow(const CombatInventoryItem *apEquippedItem) throw() {

  CombatController *combat = DAT_146a8c8f0->pController->pCombatController;
  ActorRef spattacker(ActorSource(combat->spCachedAttacker, ActorHandle(combat->hAttacker)));

  BGSObjectInstance item(apEquippedItem->Item);
  TBO_InstanceData *retainedData = item.spInstanceData;
  if (retainedData && !_InterlockedDecrement(&retainedData->refs))
    delete retainedData;
  Actor *attacker = spattacker.actor;
  TESObjectWEAP::InstanceData *instanceData =
      static_cast<TESObjectWEAP::InstanceData *>(item.spInstanceData);
  EquipIndex = attacker->GetEquipIndex(apEquippedItem->Slot);
  TESAmmo *ammo = static_cast<const CombatInventoryItemRanged *>(apEquippedItem)->QAmmo();
  BGSProjectile *projectile =
      static_cast<TESObjectWEAP *>(item.pObject)->GetProjectile(ammo, instanceData);
  if (ammo && projectile) {
    void *memory = MemoryManager::Instance().Allocate(sizeof(CombatProjectileAimController), 0, false);
    CombatProjectileAimController *controller;
    if (memory) {
      CombatController *owner = DAT_146a8c8f0->pController->pCombatController;
      BGSEquipIndex index = EquipIndex;
      float range = apEquippedItem->methods->GetMaxRange(apEquippedItem);
      NiAVObject *fireNode = attacker->GetFireNode(index);
      controller = new (memory) CombatProjectileAimController(owner, projectile, item, fireNode, range,
                                                              CombatAimController::kBowPriority);
    } else
      controller = 0;
    spAimController.Set(controller);
    CombatProjectileAimController *aim = spAimController.ptr;
    aim->SetOwnerID(item, EquipIndex);
    spAimController.ptr->fAimVariance = DAT_14371e380;
    if (spAimController.ptr->UpdateTimer.Expired() && spAimController.ptr->CanUpdate())
      spAimController.ptr->Update();
  }
}
}   // namespace f4m_141188490

// @f4 0x1411889b0
namespace f4m_1411889b0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> DAT_1438cce04;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the thread's current combat behavior thread

// src: PC_PDB_2019 (BGSEquipIndex)
struct BGSEquipIndex
{
    unsigned int uiIndex;
};

namespace ActionInput
{
    // The data an action input carries (here the equip slot it acts with).  src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        Data(const BGSEquipIndex& aIndex) : kEquipIndex(aIndex) {}

        BGSEquipIndex kEquipIndex;
    };
}

// src: PC_PDB_2019 (CombatAnimation::Execute)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_RELEASE_BOW = 10
    };

    __declspec(noalias) static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData) throw();
};

// src: PC_PDB_2019 (CombatProjectileAimController::StartFiring)
class CombatProjectileAimController
{
public:
    void StartFiring() throw();
};

// src: PC_PDB_2019 (CombatBehaviorContextBow, 16 bytes)
class CombatBehaviorContextBow
{
public:
    bool ReleaseBow();

    NiPointer<CombatProjectileAimController> spAimController;   // 0x00
    BGSEquipIndex EquipIndex;                                   // 0x08
};

// Plays the attacker's bow release and, when it plays, starts the aim controller firing.
// src: PC_PDB_2019 0x1411889b0
bool CombatBehaviorContextBow::ReleaseBow()
{
    CombatTargetPtr spattacker(DAT_146a8c8f0->pContext->pController->GetAttacker());
    const bool bReleased = CombatAnimation::Execute(spattacker.pActor, CombatAnimation::ANIM_RELEASE_BOW, EquipIndex);
    if (bReleased && spAimController)
        spAimController->StartFiring();
    return bReleased;
}
}   // namespace f4m_1411889b0

// @f4 0x141188ab0
namespace f4m_141188ab0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (ATTACK_STATE_ENUM; the bow states assumed)
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_BOW_ATTACHED = 8,
    ATTACK_STATE_BOW_DRAWN = 9,
    ATTACK_STATE_BOW_RELEASING = 10
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    __declspec(noalias) ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> DAT_1438cce04;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the thread's current combat behavior thread



namespace ActionInput
{
    // The data an action input carries (here the equip slot it acts with).  src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        Data(const BGSEquipIndex& aIndex) : kEquipIndex(aIndex) {}

        BGSEquipIndex kEquipIndex;
    };
}

// src: PC_PDB_2019 (CombatAnimation::Execute)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_LOWER_BOW = 11
    };

    __declspec(noalias) static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData) throw();
};

// src: PC_PDB_2019 (CombatProjectileAimController: its flags at 0x34)
class CombatProjectileAimController
{
public:
    // Stops drawing and firing.
    void StopFiring() { uiFlags &= ~0x140u; }

    char cData[0x34];
    unsigned int uiFlags;   // 0x34
};

// src: PC_PDB_2019 (CombatBehaviorContextBow, 16 bytes)
class CombatBehaviorContextBow
{
public:
    void LowerBow();

    NiPointer<CombatProjectileAimController> spAimController;   // 0x00
    BGSEquipIndex EquipIndex;                                   // 0x08
};

// Stops the aim controller drawing and firing, and lowers the attacker's bow while it is drawn.
// src: PC_PDB_2019 0x141188ab0
void CombatBehaviorContextBow::LowerBow()
{
    if (spAimController)
        spAimController->StopFiring();
    CombatTargetPtr spattacker(DAT_146a8c8f0->pContext->pController->GetAttacker());
    if (spattacker.pActor)
    {
        const ATTACK_STATE_ENUM eState = spattacker->GetAttackState(EquipIndex);
        if (eState >= ATTACK_STATE_BOW_ATTACHED && eState <= ATTACK_STATE_BOW_RELEASING)
            CombatAnimation::Execute(spattacker.pActor, CombatAnimation::ANIM_LOWER_BOW, EquipIndex);
    }
}
}   // namespace f4m_141188ab0

// @f4 0x141188bf0
namespace f4m_141188bf0 {
// FUN_141188bf0: saves the record: the base part, the member at +8, then registers the object
// at +0 with the stream.

struct SaveStream
{
    void FUN_14108bbf0(void* a_object);
};

struct SavedMember
{
    void FUN_1402abb20(SaveStream* a_stream);
};

struct SavedRecord
{
    void FUN_141188bf0(SaveStream* a_stream);
    void FUN_14118aef0(SaveStream* a_stream);

    void* object;
    SavedMember member;
};

void SavedRecord::FUN_141188bf0(SaveStream* a_stream)
{
    FUN_14118aef0(a_stream);
    member.FUN_1402abb20(a_stream);
    a_stream->FUN_14108bbf0(object);
}
}   // namespace f4m_141188bf0

// @f4 0x141188c30
namespace f4m_141188c30 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

class BGSLoadGameBuffer;

// src: symbol map (the callee's real name and signature)
void LoadFourByteField(unsigned int& a_field, BGSLoadGameBuffer* a_buffer);
NiRefObject* FUN_14108b190(BGSLoadGameBuffer* a_buffer);

class LoadedObject_141188c30;

void FUN_14118ac40(LoadedObject_141188c30* a_object, BGSLoadGameBuffer* a_buffer);

// Loads the first part through FUN_14118ac40, then the four-byte field at +8 and the object pointer at +0.
class LoadedObject_141188c30
{
public:
	void FUN_141188c30(BGSLoadGameBuffer* a_buffer);

	NiPointer<NiRefObject> m_object;  // 00
	unsigned int           m_value;   // 08
};

void LoadedObject_141188c30::FUN_141188c30(BGSLoadGameBuffer* a_buffer)
{
	FUN_14118ac40(this, a_buffer);
	LoadFourByteField(m_value, a_buffer);
	m_object = FUN_14108b190(a_buffer);
}
}   // namespace f4m_141188c30
