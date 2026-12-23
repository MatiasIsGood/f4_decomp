// src/f4staging/f4blk_140890000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <float.h>

// @f4 0x140894160
namespace f4m_140894160 {
class TESForm;
class TBO_InstanceData;

// A form plus the instance data that modifies it.
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class CombatBehaviorContextBase {
};

template <class T, class Base>
class CombatBehaviorStaticBlackboardBase : public Base {
};

// Registers the static blackboard members of a context.
template <class Base>
class CombatStaticBlackboard : public Base {
public:
    CombatStaticBlackboard();
};

// The static blackboard members of one context type.
template <class Base>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t unk00[0x18];
    uint32_t uiSize;   // 0x18
};

typedef CombatBehaviorStaticBlackboardBase<class CombatBehaviorContextGun, CombatBehaviorContextBase> CombatBehaviorContextGunBase;

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...Gun...>>::QInstance
CombatStaticBlackboardMemberArray<CombatBehaviorContextGunBase>* FUN_140898ec0();

// The state a gun combat behaviour keeps.
class CombatBehaviorContextGun : public CombatStaticBlackboard<CombatBehaviorContextGunBase> {
public:
    CombatBehaviorContextGun() :
        pUnk20(0), Weapon(0, 0), iEquipIndex(-1)
    {
    }

    struct Timer {
        Timer() : fStart(-FLT_MAX), fEnd(-FLT_MAX) {}
        float fStart;
        float fEnd;
    };
    Timer TimerA;                 // 0x00
    Timer TimerB;                 // 0x08
    struct Pair {
        Pair() : pFirst(0), pSecond(0) {}
        void* pFirst;
        void* pSecond;
    };
    Pair Targets;                 // 0x10
    void* pUnk20;                 // 0x20
    BGSObjectInstance Weapon;     // 0x28
    int32_t iEquipIndex;          // 0x38
};

// A byte buffer of behaviour contexts, each with its static blackboard.
class CombatBehaviorStack {
public:
    // A context in the buffer, by position (the buffer may move).
    class ObjectPtr {
    public:
        ObjectPtr(const CombatBehaviorStack* stack, uint32_t position) : pStack(stack), uiPosition(position) {}

        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    template <class T>
    ObjectPtr Allocate();

    void CheckBuffer(uint32_t size);

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

template <class T>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate()
{
    uint32_t uiNewSize = ((((FUN_140898ec0()->uiSize + 3) & ~3u) + sizeof(T)) & ~3u) + uiSize;
    CheckBuffer(uiNewSize);
    uint32_t uiPosition = uiSize;
    uiSize = uiNewSize;
    ObjectPtr ptr(this, uiPosition);
    new (pBuffer + uiPosition) T;
    return ptr;
}

// src: PC_PDB_2019 0x140894160
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextGun>();
}   // namespace f4m_140894160

// @f4 0x140894420
namespace f4m_140894420 {
struct QueuedCallback
{
    uint8_t unk00;

    QueuedCallback() { FUN_140895100(); }

    QueuedCallback* FUN_140895100();
};

// One 4-byte record in the command buffer.
struct QueuedEntry
{
    uint8_t kind;
    QueuedCallback callback;
    uint16_t unk02;

    QueuedEntry() {}
};

struct CommandBuffer;

struct BufferPosition
{
    CommandBuffer* buffer;
    uint32_t offset;

    BufferPosition(CommandBuffer* owner, uint32_t start) : buffer(owner), offset(start) {}
};

struct CommandBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    void FUN_14086c050(uint32_t required);

    BufferPosition FUN_140894420();
};

// Appends one entry at the end of the buffer and returns where it was placed.
BufferPosition CommandBuffer::FUN_140894420()
{
    uint32_t newSize = size + 4;
    FUN_14086c050(newSize);
    BufferPosition position(this, size);
    size = newSize;
    new (data + position.offset) QueuedEntry();
    return position;
}
}   // namespace f4m_140894420

// @f4 0x140894640
namespace f4m_140894640 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_140894640(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// src: RTTI; its default constructor is FUN_1410cb900.
class CombatBehaviorTreeNode_FUN_1410cb900
{
public:
    CombatBehaviorTreeNode_FUN_1410cb900();
    virtual ~CombatBehaviorTreeNode_FUN_1410cb900();

    char pad08[0x28 - 0x8];
};

template <class Function, class Argument>
class CombatBehaviorFunc1
{
public:
    Function function;
    Argument argument;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression;
};

class CombatBehaviorTreeNode;

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode_FUN_1410cb900
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate)
        : expression(expression), negate(negate)
    {
    }
    virtual ~CombatBehaviorTreeConditionalNode();

    static void* operator new(size_t size) { return Allocate_140894640(size); }

    Expression expression;   // 0x28
    bool negate;             // 0x40
};

class Actor;

class CombatBehaviorTree
{
public:
    class CombatBehaviorAttacker
    {
    };
    template <class Expression>
    static CombatBehaviorTreeNode* CreateConditionalNode(const Expression& arCondition, bool abFail);
};

typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float),
    CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> > > >
    ChargingExpression_140894640;


// src: PC_PDB_2019 0x140894640
template <>
CombatBehaviorTreeNode* CombatBehaviorTree::CreateConditionalNode<ChargingExpression_140894640>(const ChargingExpression_140894640& arCondition, bool abFail)
{
    return (CombatBehaviorTreeNode*)new CombatBehaviorTreeConditionalNode<ChargingExpression_140894640>(arCondition, abFail);
}
}   // namespace f4m_140894640
