// src/f4staging/f4blk_141180000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include <string.h>

// @f4 0x141186020
namespace f4m_141186020 {
class __single_inheritance ActorState
{
public:
    virtual ~ActorState();
};

class MagicTarget { public: virtual ~MagicTarget(); };
class __multiple_inheritance Actor : public TESObjectREFR, public MagicTarget, public ActorState {};

enum FLY_STATE
{
};

class CombatBehaviorController
{
protected:
    static Actor* GetCurrentAttacker();
    template <class T, class F> friend class CombatBehaviorMemberFunc;
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    F func;
    template <class R>
    R Evaluate() const
    {
        return (CombatBehaviorController::GetCurrentAttacker()->*func)();
    }
};

template<> template<> inline FLY_STATE
CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>::Evaluate<FLY_STATE>() const
{
    Actor* actor = CombatBehaviorController::GetCurrentAttacker();
    ActorState* state = actor ? reinterpret_cast<ActorState*>(reinterpret_cast<char*>(actor) + 0x128) : 0;
    return (state->*func)();
}
struct OpNotEquals
{
    template <class A, class B>
    static bool Eval(const A& a, const B& b) { return a != b; }
};

struct OpOr
{
    template <class A, class B>
    static bool Eval(const A& a, const B& b) { return a || b; }
};

template <class L, class R, class Op>
class CombatBehaviorBinaryExpression
{
public:
    L left;
    R right;
    bool Evaluate() const { return Op::Eval(left, right); }
    template<class T> operator T() const { return static_cast<T>(Evaluate()); }
};

template <class E>
class CombatBehaviorExpression
{
public:
    E expr;
    template <class T>
    operator T() const { return (T)expr.Evaluate(); }
};

typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals> > FlyExpr;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr> > OrExpr;

template <>
inline bool CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>::Evaluate() const
{
    return left.Evaluate<FLY_STATE>() != right;
}

template <>
inline bool CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr>::Evaluate() const
{
    return left.Evaluate<bool>() || right.expr.Evaluate();
}

// src: PC_PDB_2019 0x141186020
typedef CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr> OrNode;
template OrNode::operator unsigned int() const;
}   // namespace f4m_141186020

// @f4 0x141186080
namespace f4m_141186080 {
// Returns the current context.  src: reasoned name
extern "C" void* FUN_1410c0ca0();

// The object.  src: reasoned name
struct Self
{
    int (*m_pfn0)(void* aArg);  // 0x00
    int m_u8;                   // 0x08
};

// Reports whether the call result differs from the stored value.
// src: reasoned name
int FUN_141186080(Self* self)
{
    void* p = FUN_1410c0ca0();
    void* arg = p != NULL ? (char*)p + 0x128 : NULL;
    int result = self->m_pfn0(arg);
    return result != self->m_u8;
}
}   // namespace f4m_141186080

// @f4 0x1411860c0
namespace f4m_1411860c0 {
class CallbackInput;

// src: reasoned layout from this function: a value callback first, a limit at +8
struct FloatLimitOwner {
    float (*value)(CallbackInput* input);   // 00
    float limit;                             // 08
};

CallbackInput* FUN_1410c0b70(FloatLimitOwner* owner);   // the input for the callback

// src: the function's name is not known. Says whether the callback's value for FUN_1410c0b70(owner) exceeds the limit.
uint32_t FUN_1411860c0(FloatLimitOwner* owner)
{
    return owner->value(FUN_1410c0b70(owner)) > owner->limit;
}
}   // namespace f4m_1411860c0

// @f4 0x1411860f0
namespace f4m_1411860f0 {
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
    template <class Result>
    operator Result() const;

private:
    Left left;
    Right right;
};

typedef CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const> StateMember;
typedef CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> ActorMember;
typedef CombatBehaviorBinaryExpression<StateMember, CombatBehaviorExpression<ActorMember>, OpOr> EitherPredicate;

// src: PC_PDB_2019 0x1411860f0
template <>
template <>
EitherPredicate::operator unsigned() const
{
    return OpOr::Apply<unsigned>(left, right);
}
}   // namespace f4m_1411860f0

// @f4 0x141186140
namespace f4m_141186140 {
class __single_inheritance ActorState
{
public:
    virtual ~ActorState();
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    uint8_t referenceData[0x120];
};

class __multiple_inheritance Actor : public TESObjectREFR, public ActorState
{
};

enum FLY_STATE
{
};

class CombatBehaviorController
{
protected:
    static Actor* GetCurrentAttacker();
    template <class T, class F> friend class CombatBehaviorMemberFunc;
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    F func;
    template <class R>
    R Evaluate() const
    {
        return (CombatBehaviorController::GetCurrentAttacker()->*func)();
    }
};

struct OpNotEquals
{
    template <class A, class B>
    static bool Eval(const A& a, const B& b) { return a != b; }
};

struct OpOr
{
    template <class A, class B>
    static bool Eval(const A& a, const B& b) { return a || b; }
};

template <class L, class R, class Op>
class CombatBehaviorBinaryExpression
{
public:
    L left;
    R right;
    bool Evaluate() const { return Op::Eval(left, right); }
};

template <class E>
class CombatBehaviorExpression
{
public:
    E expr;
    template <class T>
    operator T() const { return (T)expr.Evaluate(); }
};

typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals> > FlyExpr;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr> > OrExpr;

template <>
inline bool CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>::Evaluate() const
{
    return left.Evaluate<FLY_STATE>() != right;
}

template <>
inline bool CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr>::Evaluate() const
{
    return left.Evaluate<bool>() || right.expr.Evaluate();
}

// src: PC_PDB_2019 0x141186140
template OrExpr::operator unsigned int() const;
}   // namespace f4m_141186140

// @f4 0x1411861a0
namespace f4m_1411861a0 {
char *FUN_1410c0ca0(void *object);

struct Handler {
  int32_t (*callback)(char *value);
  int32_t expected;
};

int32_t FUN_1411861a0(Handler *object) {
  char *result = FUN_1410c0ca0(object);
  char *value = result ? result + 0x128 : nullptr;
  return object->callback(value) != object->expected;
}
}   // namespace f4m_1411861a0

// @f4 0x1411861e0
namespace f4m_1411861e0 {
class CallbackInput;

// src: reasoned layout from this function: a value callback first, a limit at +8
struct FloatLimitOwner {
    float (*value)(CallbackInput* input);   // 00
    float limit;                             // 08
};

CallbackInput* FUN_1410c0b70(FloatLimitOwner* owner);   // the input for the callback

// src: the function's name is not known. Says whether the callback's value for FUN_1410c0b70(owner) exceeds the limit.
uint32_t FUN_1411861e0(FloatLimitOwner* owner)
{
    return owner->value(FUN_1410c0b70(owner)) > owner->limit;
}
}   // namespace f4m_1411861e0

// @f4 0x141186210
namespace f4m_141186210 {
struct Context;

Context* FUN_1410c0b30();
char* FUN_1410c0ca0();

// A pair of predicates: the first is tested against the current context, the
// second against an object found at a stored offset from the current target.
struct Checker
{
    bool (*test)(Context*);
    bool (*testTarget)(void*);
    int targetOffset;

    int FUN_141186210();
};

// Returns 1 when either predicate passes, 0 otherwise.
int Checker::FUN_141186210()
{
    return (bool)((test(FUN_1410c0b30()) || testTarget(FUN_1410c0ca0() + targetOffset)) ? 1 : 0);
}
}   // namespace f4m_141186210

// @f4 0x141186260
namespace f4m_141186260 {
class CallbackInput;

// src: reasoned layout from this function: a test callback first, the object it is given at +8
struct SubjectCallbackOwner {
    bool (*test)(CallbackInput* input);   // 00
    uint8_t subject[8];                    // 08
};

CallbackInput* FUN_1410c97a0(void* subject);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to FUN_1410c97a0(owner + 8).
uint32_t FUN_141186260(SubjectCallbackOwner* owner)
{
    return owner->test(FUN_1410c97a0(owner->subject));
}
}   // namespace f4m_141186260

// @f4 0x141186280
namespace f4m_141186280 {
class CallbackInput;

// src: reasoned layout from this function: a test callback first, the object it is given at +8
struct NegatedSubjectOwner {
    bool (*test)(CallbackInput* input);   // 00
    uint8_t subject[8];                    // 08
};

CallbackInput* FUN_1410c97a0(void* subject);   // the input for the test

// src: the function's name is not known. Returns 1 when the owner's callback fails for FUN_1410c97a0(owner + 8), else 0.
uint32_t FUN_141186280(NegatedSubjectOwner* owner)
{
    return owner->test(FUN_1410c97a0(owner->subject)) ? 0 : 1;
}
}   // namespace f4m_141186280

// @f4 0x1411862b0
namespace f4m_1411862b0 {
// src: reasoned layout from this function: a test callback first, then the offset into FUN_1410c0ca0's result it is given
struct NegatedOffsetOwner {
    bool (*test)(uint8_t* input);   // 00
    int32_t offset;                  // 08
};

uint8_t* FUN_1410c0ca0(NegatedOffsetOwner* owner);   // the base the offset applies to

// src: the function's name is not known. Returns 1 when the owner's callback fails for FUN_1410c0ca0(owner) plus the
// owner's offset, else 0.
uint32_t FUN_1411862b0(NegatedOffsetOwner* owner)
{
    return owner->test(FUN_1410c0ca0(owner) + owner->offset) ? 0 : 1;
}
}   // namespace f4m_1411862b0

// @f4 0x1411862e0
namespace f4m_1411862e0 {
class CallbackInput;

// src: reasoned layout from this function: a test callback first, the object it is given at +8
struct SubjectCallbackOwner {
    bool (*test)(CallbackInput* input);   // 00
    uint8_t subject[8];                    // 08
};

CallbackInput* FUN_1410c97a0(void* subject);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to FUN_1410c97a0(owner + 8).
uint32_t FUN_1411862e0(SubjectCallbackOwner* owner)
{
    return owner->test(FUN_1410c97a0(owner->subject));
}
}   // namespace f4m_1411862e0

// @f4 0x141186300
namespace f4m_141186300 {
class CallbackInput;

// src: reasoned layout from this function: a test callback first, the object it is given at +8
struct NegatedSubjectOwner {
    bool (*test)(CallbackInput* input);   // 00
    uint8_t subject[8];                    // 08
};

CallbackInput* FUN_1410c97a0(void* subject);   // the input for the test

// src: the function's name is not known. Returns 1 when the owner's callback fails for FUN_1410c97a0(owner + 8), else 0.
uint32_t FUN_141186300(NegatedSubjectOwner* owner)
{
    return owner->test(FUN_1410c97a0(owner->subject)) ? 0 : 1;
}
}   // namespace f4m_141186300

// @f4 0x141186330
namespace f4m_141186330 {
// src: reasoned layout from this function: a test callback first, then the offset into FUN_1410c0ca0's result it is given
struct NegatedOffsetOwner {
    bool (*test)(uint8_t* input);   // 00
    int32_t offset;                  // 08
};

uint8_t* FUN_1410c0ca0(NegatedOffsetOwner* owner);   // the base the offset applies to

// src: the function's name is not known. Returns 1 when the owner's callback fails for FUN_1410c0ca0(owner) plus the
// owner's offset, else 0.
uint32_t FUN_141186330(NegatedOffsetOwner* owner)
{
    return owner->test(FUN_1410c0ca0(owner) + owner->offset) ? 0 : 1;
}
}   // namespace f4m_141186330

// @f4 0x141186360
namespace f4m_141186360 {
void* FUN_1410c0b70(void* apArg1);

void FUN_141186360(void* apArg1)
{
    void* result = FUN_1410c0b70(apArg1);
    void* (*funcPtr)(void*) = reinterpret_cast<void*(*)(void*)>(*reinterpret_cast<void**>(apArg1));
    funcPtr(result);
}
}   // namespace f4m_141186360

// @f4 0x141186380
namespace f4m_141186380 {
struct ValueField
{
    float value;
    uint8_t unknown004[4];
};

struct Value
{
    uint64_t unknown000;
    ValueField value008;
};

Value* FUN_141186380(Value* object, Value* output, const float* source)
{
    Value result;
    result.unknown000 = object->unknown000;
    result.value008.value = *source;
    output->unknown000 = result.unknown000;
    output->value008 = result.value008;
    return output;
}
}   // namespace f4m_141186380

// @f4 0x141186400
namespace f4m_141186400 {
void FUN_1411864c0(void* apThis);

void* FUN_141186400(void* apThis)
{
	FUN_1411864c0(apThis);
	return apThis;
}
}   // namespace f4m_141186400

// @f4 0x141186420
namespace f4m_141186420 {
void FUN_1411865d0(void* apThis);

void* FUN_141186420(void* apThis)
{
	FUN_1411865d0(apThis);
	return apThis;
}
}   // namespace f4m_141186420

// @f4 0x141186440
namespace f4m_141186440 {
void FUN_1411866d0(void* apThis);

void* FUN_141186440(void* apThis)
{
	FUN_1411866d0(apThis);
	return apThis;
}
}   // namespace f4m_141186440

// @f4 0x141186460
namespace f4m_141186460 {
void FUN_1411867d0(void* apThis);

void* FUN_141186460(void* apThis)
{
	FUN_1411867d0(apThis);
	return apThis;
}
}   // namespace f4m_141186460

// @f4 0x141186480
namespace f4m_141186480 {
void FUN_1411868d0(void* apThis);

void* FUN_141186480(void* apThis)
{
	FUN_1411868d0(apThis);
	return apThis;
}
}   // namespace f4m_141186480

// @f4 0x1411864a0
namespace f4m_1411864a0 {
void FUN_1411869d0(void* apThis);

void* FUN_1411864a0(void* apThis)
{
	FUN_1411869d0(apThis);
	return apThis;
}
}   // namespace f4m_1411864a0

// @f4 0x141186ad0
namespace f4m_141186ad0 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_1410c5060(uint64_t, float);
uint64_t FUN_14116cdc0(uint64_t, float, uint8_t);

extern float DAT_142c5fdb0;
extern float DAT_142c48d68;

uint64_t FUN_141186ad0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (value1 + 16));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 16);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    const float value8 = DAT_142c5fdb0;
    FUN_1410c5060((static_cast<uint64_t>(value3) + value7), value8);
    const float value10 = DAT_142c48d68;
    FUN_14116cdc0((static_cast<uint64_t>(value3) + value7) + 0x8, value10, 1);
    return arg2;
}
}   // namespace f4m_141186ad0

// @f4 0x141186b40
namespace f4m_141186b40 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1410c5060(void* self, float value);
extern "C" void FUN_14116cdc0(void* self, float value, bool flag);
extern "C" float DAT_142c48d68;

struct Cls_141186b40 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void* FUN_141186b40(Cls_141186b40* self, void** out, float* value)
{
    uint32_t old = self->unk0c;
    uint32_t newSize = old + 0x10;
    FUN_14086c050(self, newSize);
    uint32_t prev = self->unk0c;
    self->unk0c = newSize;
    *out = self;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(out) + 8) = prev;
    uint8_t* ptr = static_cast<uint8_t*>(self->data) + prev;
    if (ptr != nullptr) {
        FUN_1410c5060(ptr, *value);
        FUN_14116cdc0(ptr + 8, DAT_142c48d68, true);
    }
    return out;
}
}   // namespace f4m_141186b40

// @f4 0x141186bc0
namespace f4m_141186bc0 {
struct Buf_141186bc0
{
    char* data;     // 0x00
    uint32_t pad8;  // 0x08
    uint32_t size;  // 0x0c
};

struct Ref_141186bc0
{
    Buf_141186bc0* buf;
    uint32_t offset;
};

struct Source_141186bc0
{
    float (*get)(void* ctx);
    void* ctx;
};

void FUN_14086c050(Buf_141186bc0* buf, uint32_t newSize);
void FUN_1410c5060(void* dst, float value);

Ref_141186bc0* FUN_141186bc0(Buf_141186bc0* buf, Ref_141186bc0* out, Source_141186bc0* src)
{
    uint32_t newSize = buf->size + 8;
    FUN_14086c050(buf, newSize);
    uint32_t oldSize = buf->size;
    buf->size = newSize;
    out->buf = buf;
    out->offset = oldSize;
    char* dst = buf->data + oldSize;
    if (dst)
        FUN_1410c5060(dst, src->get(src->ctx));
    return out;
}
}   // namespace f4m_141186bc0

// @f4 0x141186c30
namespace f4m_141186c30 {
void FUN_14086c050(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

struct Record
{
    Object* object;
    int unknown008;
};

Record* FUN_141186c30(Object* object, Record* record)
{
    int nextValue = object->unknown00c + 4;
    FUN_14086c050(object, nextValue);
    int oldValue = object->unknown00c;
    record->object = object;
    record->unknown008 = oldValue;
    object->unknown00c = nextValue;
    return record;
}
}   // namespace f4m_141186c30

// @f4 0x141186c80
namespace f4m_141186c80 {
char* FUN_1410c0ca0() throw();

struct Predicate_141186c80
{
    bool (*test)(void* target);     // 0x00
    int adjust;                     // 0x08

    bool FUN_141186c80(struct Compare_141186c80* other);
};

struct Compare_141186c80
{
    int (*get)(void* target);       // 0x00
    int expected;                   // 0x08
};

bool Predicate_141186c80::FUN_141186c80(Compare_141186c80* other)
{
    char* base = FUN_1410c0ca0();
    if (!test(base + adjust))
    {
        char* actor = FUN_1410c0ca0();
        void* target = actor ? actor + 0x128 : 0;
        if (other->get(target) == other->expected)
            return false;
    }
    return true;
}
}   // namespace f4m_141186c80

// @f4 0x141186ce0
namespace f4m_141186ce0 {
struct Data_141186ce0
{
    uint8_t unk000[0x128];
    uint8_t value[8]; // 0x128
};

struct Object_141186ce0;
Data_141186ce0* FUN_1410c0ca0(Object_141186ce0* object, const int32_t* key);

// A predicate: compares a computed value against the key.
struct Object_141186ce0
{
    bool FUN_141186ce0(const int32_t* key);

    int32_t (*compute)(void* value); // 0x00
};

bool Object_141186ce0::FUN_141186ce0(const int32_t* key)
{
    Data_141186ce0* data = FUN_1410c0ca0(this, key);
    return compute(data ? data->value : NULL) != *key;
}
}   // namespace f4m_141186ce0

// @f4 0x141186d30
namespace f4m_141186d30 {
// Returns the argument for the callback.  src: reasoned name
extern "C" void* FUN_1410c0b70(void* aSelf);

// The object holding the callback.  src: reasoned name
struct Self
{
    float (*m_pfn0)(void* aArg);  // 0x00
};

// Reports whether the callback's value exceeds the threshold.
// src: reasoned name
bool FUN_141186d30(Self* self, float* a2)
{
    void* arg = FUN_1410c0b70(self);
    float result = self->m_pfn0(arg);
    return result > *a2;
}
}   // namespace f4m_141186d30

// @f4 0x141186d60
namespace f4m_141186d60 {
class __single_inheritance FirstSource;
class __multiple_inheritance SecondSource;

typedef bool (FirstSource::*FirstPredicate)();
typedef bool (SecondSource::*SecondPredicate)();

FirstSource* FUN_1410c0b30();
SecondSource* FUN_1410c0ca0();

bool FUN_141186d60(const FirstPredicate& first, const SecondPredicate& second)
{
    if ((FUN_1410c0b30()->*first)() || (FUN_1410c0ca0()->*second)())
        return true;
    return false;
}
}   // namespace f4m_141186d60

// @f4 0x141186dc0
namespace f4m_141186dc0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char DAT_142d73bf8;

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
CombatBehaviorTreeNode* FUN_141186dc0(const uint32_t* value)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0)
    {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d73bf8;
        node->value = *value;
        return node;
    }

    return 0;
}
}   // namespace f4m_141186dc0

// @f4 0x141186e40
namespace f4m_141186e40 {
struct MemoryManager;
struct IdleBehavior;
struct FloatSetting;

struct IdleDurationExpression
{
    float (*readSetting)(FloatSetting* setting);
    FloatSetting* setting;
};

struct BehaviorNode
{
    const void* vtable;
    BehaviorNode* parent;
    BehaviorNode* sibling;
    IdleBehavior* behavior;
    uint64_t nodeState;
    IdleDurationExpression duration;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142d73a78[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_1410cb900(BehaviorNode* node);

inline void* AllocateNode(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

BehaviorNode* FUN_141186e40(const IdleDurationExpression& duration)
{
    BehaviorNode* node = static_cast<BehaviorNode*>(AllocateNode(sizeof(BehaviorNode)));
    if (node)
    {
        FUN_1410cb900(node);
        node->vtable = DAT_142d73a78;
        node->duration.readSetting = duration.readSetting;
        node->duration.setting = duration.setting;
        return node;
    }
    return 0;
}
}   // namespace f4m_141186e40

// @f4 0x141186ed0
namespace f4m_141186ed0 {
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

class CombatBehaviorWaitForCondition;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorWaitForCondition>::Create();
}   // namespace f4m_141186ed0

// @f4 0x141186f40
namespace f4m_141186f40 {
class CombatBehaviorIdle {
    float duration;
    float elapsed;
};

class CombatBehaviorMovementIdle : public CombatBehaviorIdle {};
class CombatTrackTargetAimController;

class CombatBehaviorTrackTarget {
public:
    ~CombatBehaviorTrackTarget();

private:
    CombatTrackTargetAimController* aimController;
};

template <class First, class Second>
class CombatBehaviorComposite {
    First first;
    Second second;
};

class CombatBehaviorStack {
public:
    template <class Object>
    void Deallocate();

private:
    char* buffer;
    uint32_t capacity;
    uint32_t used;
};

typedef CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget> IdleAndTrack;

// src: PC_PDB_2019 0x141186f40
template <>
void CombatBehaviorStack::Deallocate<IdleAndTrack>()
{
    const uint32_t size = sizeof(IdleAndTrack);
    reinterpret_cast<IdleAndTrack*>(buffer + (used - size))->~IdleAndTrack();
    used -= size;
}
}   // namespace f4m_141186f40

// @f4 0x141186fe0
namespace f4m_141186fe0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class AITimeStamp;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }

    char* pBuffer;              // 00
    uint32_t uiSize;            // 08
    uint32_t uiCapacity;        // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Remove(const CombatBlackboardKey<T>& arKey);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x141186fe0
template <>
void CombatBlackboard::Remove<AITimeStamp>(const CombatBlackboardKey<AITimeStamp>& arKey)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    if (Map.m_table.GetAt(&arKey, uiOffset)) {
        if (!(uiOffset & 0xf0000000)) {
            arKey.Destroy(Stack.GetData(uiOffset));
            Map.m_table.SetAt(&arKey, uiOffset | 0xf0000000);
        }
    }
    lock.Release();
}
}   // namespace f4m_141186fe0
