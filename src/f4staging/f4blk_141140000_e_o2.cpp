// src/f4staging/f4blk_141140000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14114e190
namespace f4m_14114e190 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_14114e190(char* rcx)
{
    return FUN_1411dd480(rcx + 264, rcx);
}
}   // namespace f4m_14114e190

// @f4 0x14114e1a0
namespace f4m_14114e1a0 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_14114e1a0(char* rcx)
{
    return FUN_1411dd480(rcx + 208, rcx);
}
}   // namespace f4m_14114e1a0

// @f4 0x14114e1b0
namespace f4m_14114e1b0 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_14114e1b0(char* rcx)
{
    return FUN_1411dd480(rcx + 176, rcx);
}
}   // namespace f4m_14114e1b0

// @f4 0x14114e1c0
namespace f4m_14114e1c0 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_14114e1c0(char* rcx)
{
    return FUN_1411dd480(rcx + 120, rcx);
}
}   // namespace f4m_14114e1c0

// @f4 0x14114e1d0
namespace f4m_14114e1d0 {
// Does nothing (an empty override or callback).
void FUN_14114e1d0()
{
}
}   // namespace f4m_14114e1d0

// @f4 0x14114e1e0
namespace f4m_14114e1e0 {
// Does nothing (an empty override or callback).
void FUN_14114e1e0()
{
}
}   // namespace f4m_14114e1e0

// @f4 0x14114e1f0
namespace f4m_14114e1f0 {
// Does nothing (an empty override or callback).
void FUN_14114e1f0()
{
}
}   // namespace f4m_14114e1f0

// @f4 0x14114e200
namespace f4m_14114e200 {
// Does nothing (an empty override or callback).
void FUN_14114e200()
{
}
}   // namespace f4m_14114e200

// @f4 0x14114e210
namespace f4m_14114e210 {
// Does nothing (an empty override or callback).
void FUN_14114e210()
{
}
}   // namespace f4m_14114e210

// @f4 0x14114e220
namespace f4m_14114e220 {
// src: PDB 1.10.155

class CombatNavmeshSearch;
struct NiPoint3_14114e220 {
    float x, y, z;
    NiPoint3_14114e220& operator=(const NiPoint3_14114e220& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct GoalPol_14114e220 {
    uint64_t f00;
    NiPoint3_14114e220 pos;
    float f14;
};
struct SearchPol_14114e220 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
};

extern "C" bool FUN_1411eda30(void* self, CombatNavmeshSearch* search);
extern "C" GoalPol_14114e220* FUN_141142180(CombatNavmeshSearch* search);
extern "C" SearchPol_14114e220* FUN_141016240(CombatNavmeshSearch* search);

struct SetupReq_14114e220 {
    uint8_t unk00[0x168];
    GoalPol_14114e220 goal;
    SearchPol_14114e220 searchPol;

    bool SetupSearch_14114e220(CombatNavmeshSearch* search);
};

bool SetupReq_14114e220::SetupSearch_14114e220(CombatNavmeshSearch* search) {
    bool ok = FUN_1411eda30(this, search);
    if (ok) {
        GoalPol_14114e220* dstGoal = FUN_141142180(search);
        if (dstGoal) {
            *dstGoal = goal;
        }
        SearchPol_14114e220* dstSearch = FUN_141016240(search);
        if (dstSearch) {
            *dstSearch = searchPol;
        }
    }
    return ok;
}
}   // namespace f4m_14114e220

// @f4 0x14114e3b0
namespace f4m_14114e3b0 {
// src: reasoned name

void* FUN_14114e2d0(void*, void*);

void* FUN_14114e3b0(char* rcx)
{
    return FUN_14114e2d0(rcx + 208, rcx);
}
}   // namespace f4m_14114e3b0

// @f4 0x14114e3c0
namespace f4m_14114e3c0 {
// src: reasoned name

void* FUN_14114e2d0(void*, void*);

void* FUN_14114e3c0(char* rcx)
{
    return FUN_14114e2d0(rcx + 152, rcx);
}
}   // namespace f4m_14114e3c0

// @f4 0x14114e3d0
namespace f4m_14114e3d0 {
// src: reasoned name

void* FUN_14114e2d0(void*, void*);

void* FUN_14114e3d0(char* rcx)
{
    return FUN_14114e2d0(rcx + 120, rcx);
}
}   // namespace f4m_14114e3d0

// @f4 0x14114e3e0
namespace f4m_14114e3e0 {
// src: reasoned name

void* FUN_14114e2d0(void*, void*);

void* FUN_14114e3e0(char* rcx)
{
    return FUN_14114e2d0(rcx + 64, rcx);
}
}   // namespace f4m_14114e3e0

// @f4 0x14114e3f0
namespace f4m_14114e3f0 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool FUN_14114e3f0(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_14114e3f0

// @f4 0x14114e440
namespace f4m_14114e440 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool FUN_14114e440(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_14114e440

// @f4 0x14114e4a0
namespace f4m_14114e4a0 {
// src: PC_PDB_2019 0x14114e4a0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee,
// bool (CombatBehaviorContextFlee::*)() const> > >::Update

// The game keeps the active behavior context holder in a thread-local pointer (its .tls offset is 0x8f0).
extern "C" __declspec(thread) void* g_146a8c8f0;

class CombatBehaviorThread;
class CombatBehaviorTreeNode;

// The context the expression evaluates: an empty base is enough, the code only calls a stored member function on it.
class CombatBehaviorContextFlee {
public:
    bool IsFleeing() const;
};

// One entry of the context table: the low dword pair is unused here, the offset at +8 locates the context.
struct ContextEntry {
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0C;
};

// The context table: a base address the entry offsets are relative to, a flag word and the entry storage, which is
// either inline at +0x18 or a heap block whose pointer sits there.
struct ContextTable {
    uint8_t* base;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;
    uint32_t unk14;
    union {
        ContextEntry* pHeap;
        ContextEntry inlineEntries[1];
    };
};

// The thread-local holder: the table pointer and the index of the context in use.
struct ContextHolder {
    uint8_t unk00[0x128];
    ContextTable* pTable;
    uint32_t index;
};

// The stored evaluation target of the expression.
template <class TContext, class TFunc>
class CombatBehaviorMemberFunc {
public:
    bool Evaluate(TContext* apContext) const { return (apContext->*pFunc)(); }

    TFunc pFunc;
};

// The expression wrapping the member function call.
template <class TMemberFunc>
class CombatBehaviorExpression {
public:
    template <class TContext>
    bool Evaluate(TContext* apContext) const { return m_MemberFunc.Evaluate(apContext); }

    TMemberFunc m_MemberFunc;
};

class CombatBehaviorThread {
public:
    void Ascend();

    uint8_t unk00[0x138];
    const CombatBehaviorTreeNode* pCurrentNode;   // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;  // 0x140
    uint32_t eStatus;                             // 0x148
};

class CombatBehaviorTreeNode {
public:
    uint8_t unk00[0x20];
};

template <class TExpression>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    virtual void Update(CombatBehaviorThread* apThread) const;

    TExpression Expression;
};

template <class TExpression>
void CombatBehaviorTreeNodeEvaluateFunction<TExpression>::Update(CombatBehaviorThread* apThread) const
{
    const CombatBehaviorTreeNode* pCurrentNode = apThread->pCurrentNode;
    ContextHolder* pHolder = static_cast<ContextHolder*>(g_146a8c8f0);
    uint32_t uiIndex = pHolder->index;
    ContextTable* pTable = pHolder->pTable;
    ContextEntry* pEntries = (pTable->flags & 0x80000000u) ? pTable->inlineEntries : pTable->pHeap;
    CombatBehaviorContextFlee* pContext = reinterpret_cast<CombatBehaviorContextFlee*>(pTable->base + pEntries[uiIndex].offset);
    if (!Expression.Evaluate(pContext))
        apThread->eStatus = 1;
    if (pCurrentNode == apThread->pCurrentNode)
        apThread->Ascend();
}

template class CombatBehaviorTreeNodeEvaluateFunction<
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const> > >;
}   // namespace f4m_14114e4a0

// @f4 0x14114e530
namespace f4m_14114e530 {
uint64_t FUN_1410c0b30();
typedef uint64_t (*MemberCallback14114e530_24)(uint64_t);
uint64_t FUN_1410c7be0(uint64_t);

uint64_t FUN_14114e530(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
    const uint64_t callResult281 = FUN_1410c0b30();
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback14114e530_24*>(arg1 + 0x28))(callResult281);
    if (!(static_cast<uint8_t>(callResult361) != 0)) {
        *reinterpret_cast<uint32_t*>(arg2 + 0x148) = 1;
    }
    const uint64_t value531 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
    if (value151 != value531) {
        return callResult361;
    } else {
        const uint64_t callResult651 = FUN_1410c7be0(arg2);
        return callResult651;
    }
}
}   // namespace f4m_14114e530

// @f4 0x14114e590
namespace f4m_14114e590 {
extern "C" void* FUN_1410c0b30(void* self);
extern "C" void FUN_1410c7be0(void* self);

struct Cls_14114e590 {
    uint8_t unk00[0x138];
    void* f138;
    uint8_t unk140[0x8];
    uint32_t f148;
};

extern "C" void FUN_14114e590(Cls_14114e590* self, Cls_14114e590* obj)
{
    void* saved = obj->f138;
    void* result = FUN_1410c0b30(self);
    bool ok = reinterpret_cast<bool(__fastcall*)(void*)>(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28))(result);
    if (ok) {
        obj->f148 = 1;
    }
    if (saved == obj->f138) {
        FUN_1410c7be0(obj);
    }
}
}   // namespace f4m_14114e590

// @f4 0x14114e5f0
namespace f4m_14114e5f0 {
struct CombatBehaviorThread;

class CombatBehaviorNodeVariant;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// Moves a behavior thread to the current node's parent node.
void FUN_1410c7be0(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void FUN_14114e5f0(CombatBehaviorNodeVariant* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14114e5f0

// @f4 0x14114e620
namespace f4m_14114e620 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14114e620 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14116d280(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14114e620 {
    void FUN_14114e620(BehaviorThread14114e620* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14114e620::FUN_14114e620(BehaviorThread14114e620* thread)
{
    FUN_14116d280(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14114e620

// @f4 0x14114e630
namespace f4m_14114e630 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14114e630 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14113ab30(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14114e630 {
    void FUN_14114e630(BehaviorThread14114e630* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14114e630::FUN_14114e630(BehaviorThread14114e630* thread)
{
    FUN_14113ab30(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14114e630

// @f4 0x14114e640
namespace f4m_14114e640 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14114e640 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14113ab30(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14114e640 {
    void FUN_14114e640(BehaviorThread14114e640* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14114e640::FUN_14114e640(BehaviorThread14114e640* thread)
{
    FUN_14113ab30(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14114e640

// @f4 0x14114e650
namespace f4m_14114e650 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14114e650 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14113ab30(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14114e650 {
    void FUN_14114e650(BehaviorThread14114e650* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14114e650::FUN_14114e650(BehaviorThread14114e650* thread)
{
    FUN_14113ab30(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14114e650

// @f4 0x14114e660
namespace f4m_14114e660 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14114e660 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14113bcc0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14114e660 {
    void FUN_14114e660(BehaviorThread14114e660* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14114e660::FUN_14114e660(BehaviorThread14114e660* thread)
{
    FUN_14113bcc0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14114e660

// @f4 0x14114e670
namespace f4m_14114e670 {
struct CombatBehaviorThread;

class CombatBehaviorDecoratorNode;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// Moves a behavior thread to the current node's parent node.
void FUN_1410c7be0(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void FUN_14114e670(CombatBehaviorDecoratorNode* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14114e670

// @f4 0x14114e6a0
namespace f4m_14114e6a0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14114e6a0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14113c7d0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14114e6a0 {
    void FUN_14114e6a0(BehaviorThread14114e6a0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14114e6a0::FUN_14114e6a0(BehaviorThread14114e6a0* thread)
{
    FUN_14113c7d0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14114e6a0

// @f4 0x14114e6b0
namespace f4m_14114e6b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14114e6b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14116e710(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14114e6b0 {
    void FUN_14114e6b0(BehaviorThread14114e6b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14114e6b0::FUN_14114e6b0(BehaviorThread14114e6b0* thread)
{
    FUN_14116e710(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14114e6b0

// @f4 0x14114e6c0
namespace f4m_14114e6c0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14114e6c0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14113c590(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14114e6c0 {
    void FUN_14114e6c0(BehaviorThread14114e6c0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14114e6c0::FUN_14114e6c0(BehaviorThread14114e6c0* thread)
{
    FUN_14113c590(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14114e6c0

// @f4 0x14114e6d0
namespace f4m_14114e6d0 {
// Does nothing (an empty override or callback).
void FUN_14114e6d0()
{
}
}   // namespace f4m_14114e6d0

// @f4 0x14114e6e0
namespace f4m_14114e6e0 {
// Does nothing (an empty override or callback).
void FUN_14114e6e0()
{
}
}   // namespace f4m_14114e6e0

// @f4 0x14114e6f0
namespace f4m_14114e6f0 {
extern __declspec(thread) void* volatile DAT_146a8c8f0;
void CreateContextNode_Flee_SyncThreadSlot() { DAT_146a8c8f0 = DAT_146a8c8f0; }
}   // namespace f4m_14114e6f0

// @f4 0x14114e720
namespace f4m_14114e720 {
// src: RTTI CombatBehaviorTreeCreateContextNode<CombatBehaviorContextHide>, virtual slot 10:
// sets the thread's current context while the node is created, then puts the old one back.
extern __declspec(thread) void* DAT_146a8c8f0;
void* FUN_14113cc60(void* a_node);

struct CombatBehaviorTreeCreateContextNode_Hide
{
	void* FUN_14114e720(void* a_context, void* a_node);
};

void* CombatBehaviorTreeCreateContextNode_Hide::FUN_14114e720(void* a_context, void* a_node)
{
	void* old = DAT_146a8c8f0;
	DAT_146a8c8f0 = a_context;
	void* result = FUN_14113cc60(a_node);
	DAT_146a8c8f0 = old;
	return result;
}
}   // namespace f4m_14114e720

// @f4 0x14114e770
namespace f4m_14114e770 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14114e770(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14114e770

// @f4 0x14114e7a0
namespace f4m_14114e7a0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14114e7a0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14114e7a0

// @f4 0x14114e7d0
namespace f4m_14114e7d0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14114e7d0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14114e7d0

// @f4 0x14114e800
namespace f4m_14114e800 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14114e800(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14114e800

// @f4 0x14114e830
namespace f4m_14114e830 {
struct Other_14114e830
{
    uint8_t unk00[0x20];
    uint32_t state; // 0x20
};

struct Object_14114e830
{
    bool FUN_14114e830(const Other_14114e830* other) const;
};

// Whether the other object is in state 1.
bool Object_14114e830::FUN_14114e830(const Other_14114e830* other) const
{
    return other->state == 1;
}
}   // namespace f4m_14114e830

// @f4 0x14114e840
namespace f4m_14114e840 {
// FUN_14114e840: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_14114e840 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_14114e840 {
    uint64_t unk00;  // 00

    bool FUN_14114e840(const Other_14114e840* a_other);
};

bool Object_14114e840::FUN_14114e840(const Other_14114e840* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_14114e840

// @f4 0x14114e850
namespace f4m_14114e850 {
// FUN_14114e850: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_14114e850 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_14114e850 {
    uint64_t unk00;  // 00

    bool FUN_14114e850(const Other_14114e850* a_other);
};

bool Object_14114e850::FUN_14114e850(const Other_14114e850* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_14114e850

// @f4 0x14114e860
namespace f4m_14114e860 {
// FUN_14114e860: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_14114e860 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_14114e860 {
    uint64_t unk00;  // 00

    bool FUN_14114e860(const Other_14114e860* a_other);
};

bool Object_14114e860::FUN_14114e860(const Other_14114e860* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_14114e860

// @f4 0x14114e870
namespace f4m_14114e870 {
// FUN_14114e870: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_14114e870 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_14114e870 {
    uint64_t unk00;  // 00

    bool FUN_14114e870(const Other_14114e870* a_other);
};

bool Object_14114e870::FUN_14114e870(const Other_14114e870* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_14114e870

// @f4 0x14114e880
namespace f4m_14114e880 {
class CombatBehaviorEnableBlackboardFlag;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf210(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool FUN_14114e880(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf210(thread);
}
}   // namespace f4m_14114e880

// @f4 0x14114e890
namespace f4m_14114e890 {
class CombatBehaviorFaceAngle;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14114e890(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14114e890

// @f4 0x14114e8a0
namespace f4m_14114e8a0 {
extern void FUN_1410bf220(void* value);

void FUN_14114e8a0(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_14114e8a0

// @f4 0x14114e8b0
namespace f4m_14114e8b0 {
class CombatBehaviorFleeThroughDoor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14114e8b0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14114e8b0

// @f4 0x14114e8c0
namespace f4m_14114e8c0 {
class CombatBehaviorFleeToAlly;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14114e8c0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14114e8c0

// @f4 0x14114e8d0
namespace f4m_14114e8d0 {
class CombatBehaviorFleeToCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14114e8d0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14114e8d0

// @f4 0x14114e8e0
namespace f4m_14114e8e0 {
class CombatBehaviorForceSuccess;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14114e8e0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14114e8e0

// @f4 0x14114e8f0
namespace f4m_14114e8f0 {
class CombatBehaviorHide;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14114e8f0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14114e8f0

// @f4 0x14114e900
namespace f4m_14114e900 {
class CombatBehaviorMoveToReference;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14114e900(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14114e900

// @f4 0x14114e910
namespace f4m_14114e910 {
class CombatBehaviorPanic;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14114e910(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14114e910

// @f4 0x14114e920
namespace f4m_14114e920 {
class CombatBehaviorTrackTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14114e920(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14114e920

// @f4 0x14114e930
namespace f4m_14114e930 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14114e930(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14114e930

// @f4 0x14114e950
namespace f4m_14114e950 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14114e950(void **item);
};

bool HolderStub::FUN_14114e950(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14114e950

// @f4 0x14114e990
namespace f4m_14114e990 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14114e990(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14114e990

// @f4 0x14114e9a0
namespace f4m_14114e9a0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_14114e9a0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_14114e9a0

// @f4 0x14114e9f0
namespace f4m_14114e9f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14114e9f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14114e9f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14114e9f0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry14114e9f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14114e9f0(void* context, Entry14114e9f0** item)
{
    EntryManager14114e9f0* manager = DAT_1458cd0a0;
    Entry14114e9f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14114e9f0

// @f4 0x14114efc0
namespace f4m_14114efc0 {
// The per-thread combat context.  src: reasoned name
struct CombatContext;
extern __declspec(thread) CombatContext* DAT_146a8c8f0;

void FUN_1410c7fd0(CombatContext* context, bool flag);
void FUN_1410c7be0(CombatContext* context);

// A combat state machine; state 6 ends it, 1..4 are running.  src: reasoned name
class CombatTask {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Update();

    char unknown008[0xc];
    int32_t state;

    bool IsDone() const { return state == 6; }
    bool IsRunning() const { return state >= 1 && state <= 4; }
};

// src: reasoned name
struct CombatTaskOwner {
    CombatTask* task;

    void FUN_14114efc0();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatTaskOwner::FUN_14114efc0()
{
    task->Update();
    if (task->IsDone()) {
        CombatContext* context = DAT_146a8c8f0;
        FUN_1410c7fd0(context, true);
        FUN_1410c7be0(context);
    } else if (!task->IsRunning()) {
        FUN_1410c7be0(DAT_146a8c8f0);
    }
}
}   // namespace f4m_14114efc0
