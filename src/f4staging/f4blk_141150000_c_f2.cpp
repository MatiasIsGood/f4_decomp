// src/f4staging/f4blk_141150000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"

// @f4 0x14115cc40
namespace f4m_14115cc40 {
typedef float (*Callback2R)(uint64_t, uint64_t);
extern uint64_t FUN_1410c97a0(uint64_t);
extern uint64_t FUN_1410c9860(uint64_t);

unsigned int FUN_14115cc40(uint64_t *argument1)
{
  uint64_t value1;
  uint64_t value2;
  float value3;

  value1 = FUN_1410c9860((uint64_t)((int64_t)argument1 + 9));
  value2 = FUN_1410c97a0((uint64_t)(argument1 + 1));
  value3 = ((Callback2R)(*argument1))((uint64_t)(value2), (uint64_t)(value1));
  return value3 < *(float *)(argument1 + 2);
}
}   // namespace f4m_14115cc40

// @f4 0x14115cc80
namespace f4m_14115cc80 {
// src: PC_PDB_2019 0x14115cc80

class Actor;
class TESObjectREFR;
class CombatState
{
public:
    uint64_t uiStateFlags;
};

CombatState* FUN_1410c0b30();

namespace CombatBehaviorTree
{
    class CombatBehaviorAttacker
    {
    public:
        uint8_t ucUnused;
        operator Actor*() const;
    };

    class CombatBehaviorTarget
    {
    public:
        uint8_t ucUnused;
        operator Actor*() const;
    };
}

struct OpNot
{
    template <class T>
    static T Apply(T aValue)
    {
        return !aValue;
    }
};

struct OpLessThan
{
    template <class L, class R>
    static bool Apply(const L& arLeft, const R& arRight)
    {
        return arLeft < arRight;
    }
};

struct OpAnd
{
    template <class L, class R>
    static bool Apply(const L& arLeft, const R& arRight)
    {
        return static_cast<bool>(arLeft) && static_cast<bool>(arRight);
    }
};

template <class Owner, class Func>
class CombatBehaviorMemberFunc
{
    public:
    Func pFunc;

    template <class T>
    operator T() const
    {
        return (FUN_1410c0b30()->*pFunc)();
    }
};

template <class Func, class Arg1, class Arg2>
class CombatBehaviorFunc2
{
    public:
    Func pFunc;
    Arg1 kArg1;
    Arg2 kArg2;

    template <class T>
    operator T() const
    {
        return pFunc(reinterpret_cast<const TESObjectREFR*>(static_cast<Actor*>(kArg1)), reinterpret_cast<const TESObjectREFR*>(static_cast<Actor*>(kArg2)));
    }
};

template <class Expr, class Op>
class CombatBehaviorUnaryExpression
{
    public:
    Expr kExpr;

    template <class T>
    operator T() const
    {
        return Op::Apply<T>(static_cast<T>(kExpr));
    }
};

template <class Left, class Right, class Op>
class CombatBehaviorBinaryExpression
{
    public:
    Left kLeft;
    Right kRight;

    template <class T>
    operator T() const
    {
        return static_cast<T>(Op::Apply(kLeft, kRight));
    }
};

template <class Expr>
class CombatBehaviorExpression
{
    public:
    Expr kExpr;

    template <class T>
    operator T() const
    {
        return static_cast<T>(kExpr);
    }
};

template <class Left, class Op>
class CombatBehaviorBinaryExpression<Left, float, Op>
{
    public:
    Left kLeft;
    float fRight;

    template <class T>
    operator T() const
    {
        return static_cast<T>(Op::Apply(static_cast<float>(kLeft), fRight));
    }
};

typedef CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot> NotInState;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(const TESObjectREFR*, const TESObjectREFR*),
    CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan> > DistanceBelow;

class LowDistanceOutOfStateCheck : public CombatBehaviorBinaryExpression<NotInState, DistanceBelow, OpAnd>
{
public:
    unsigned int FUN_14115cc80() const;
};

unsigned int LowDistanceOutOfStateCheck::FUN_14115cc80() const
{
    return *this;
}
}   // namespace f4m_14115cc80

// @f4 0x14115cd20
namespace f4m_14115cd20 {
class CombatState { public: char pad; };

namespace CombatBehaviorTree
{
    class CombatBehaviorAttacker
    {
    public:
        operator Actor*() const;
        char pad;
    };

    class CombatBehaviorTarget
    {
    public:
        operator Actor*() const;
        char pad;
    };
}

CombatState* FUN_1410c0b30();

struct OpNot {};
struct OpAnd {};
struct OpLessThan {};

typedef bool (CombatState::*CombatStateTest)() const;
typedef float (*ReferenceDistanceFunc)(const TESObjectREFR*, const TESObjectREFR*);

struct LowCombatExpression_14115cd20
{
    CombatStateTest pStateTest;                         // 0x00
    ReferenceDistanceFunc pFunc;                        // 0x08
    CombatBehaviorTree::CombatBehaviorAttacker Attacker; // 0x10
    CombatBehaviorTree::CombatBehaviorTarget Target;     // 0x11
    char pad12[6];
    float fValue;                                       // 0x18

    bool EvaluateNot() const { return !(FUN_1410c0b30()->*pStateTest)(); }
    float EvaluateFunc() const { return pFunc((Actor*)Attacker, (Actor*)Target); }
    bool EvaluateLess() const { return EvaluateFunc() < fValue; }
    bool Evaluate() const { return EvaluateNot() && EvaluateLess(); }

    unsigned int FUN_14115cd20() const;
};

// src: PC_PDB_2019 0x14115cd20 (CombatBehaviorExpression<...OpAnd>::operator unsigned int)
unsigned int LowCombatExpression_14115cd20::FUN_14115cd20() const
{
    return Evaluate();
}
}   // namespace f4m_14115cd20
