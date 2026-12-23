// src/f4staging/f4blk_1410f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "TESForm.h"

// @f4 0x1410f1010
namespace f4m_1410f1010 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1410f1010(char* rcx)
{
    return FUN_1411dd480(rcx + 256, rcx);
}
}   // namespace f4m_1410f1010

// @f4 0x1410f1020
namespace f4m_1410f1020 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1410f1020(char* rcx)
{
    return FUN_1411dd480(rcx + 200, rcx);
}
}   // namespace f4m_1410f1020

// @f4 0x1410f1030
namespace f4m_1410f1030 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1410f1030(char* rcx)
{
    return FUN_1411dd480(rcx + 168, rcx);
}
}   // namespace f4m_1410f1030

// @f4 0x1410f1040
namespace f4m_1410f1040 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_1410f1040(char* rcx)
{
    return FUN_1411dd480(rcx + 112, rcx);
}
}   // namespace f4m_1410f1040

// @f4 0x1410f1050
namespace f4m_1410f1050 {
// Does nothing (an empty override or callback).
void FUN_1410f1050()
{
}
}   // namespace f4m_1410f1050

// @f4 0x1410f1060
namespace f4m_1410f1060 {
// Does nothing (an empty override or callback).
void FUN_1410f1060()
{
}
}   // namespace f4m_1410f1060

// @f4 0x1410f1070
namespace f4m_1410f1070 {
// Does nothing (an empty override or callback).
void FUN_1410f1070()
{
}
}   // namespace f4m_1410f1070

// @f4 0x1410f1080
namespace f4m_1410f1080 {
// Does nothing (an empty override or callback).
void FUN_1410f1080()
{
}
}   // namespace f4m_1410f1080

// @f4 0x1410f1090
namespace f4m_1410f1090 {
// Does nothing (an empty override or callback).
void FUN_1410f1090()
{
}
}   // namespace f4m_1410f1090

// @f4 0x1410f10a0
namespace f4m_1410f10a0 {
struct CombatPathingRequest;

struct AvoidThreatSettings
{
    uint64_t data[2];
};

struct StandardSearchSettings
{
    uint64_t data[3];
};

struct PathingPolicySettings
{
    AvoidThreatSettings avoidThreat;
    StandardSearchSettings standardSearch;
};

struct CombatPathingSetup
{
    bool FUN_1410f10a0(CombatPathingRequest& request);

    const PathingPolicySettings& PolicySettings() const
    {
        return *reinterpret_cast<const PathingPolicySettings*>(
            reinterpret_cast<const unsigned char*>(this) + 0x168);
    }
};

bool FUN_1411eda30(CombatPathingSetup* setup, CombatPathingRequest& request);
AvoidThreatSettings* FUN_1410e6fb0(CombatPathingRequest& request);
StandardSearchSettings* FUN_141016240(CombatPathingRequest& request);

bool CombatPathingSetup::FUN_1410f10a0(CombatPathingRequest& request)
{
    const bool ready = FUN_1411eda30(this, request);
    if (ready)
    {
        if (AvoidThreatSettings* settings = FUN_1410e6fb0(request))
            memcpy(settings, &PolicySettings().avoidThreat, sizeof(*settings));
        if (StandardSearchSettings* settings = FUN_141016240(request))
            memcpy(settings, &PolicySettings().standardSearch, sizeof(*settings));
    }
    return ready;
}
}   // namespace f4m_1410f10a0

// @f4 0x1410f1210
namespace f4m_1410f1210 {
// src: reasoned name

void* FUN_1410f1130(void*, void*);

void* FUN_1410f1210(char* rcx)
{
    return FUN_1410f1130(rcx + 208, rcx);
}
}   // namespace f4m_1410f1210

// @f4 0x1410f1220
namespace f4m_1410f1220 {
// src: reasoned name

void* FUN_1410f1130(void*, void*);

void* FUN_1410f1220(char* rcx)
{
    return FUN_1410f1130(rcx + 152, rcx);
}
}   // namespace f4m_1410f1220

// @f4 0x1410f1230
namespace f4m_1410f1230 {
// src: reasoned name

void* FUN_1410f1130(void*, void*);

void* FUN_1410f1230(char* rcx)
{
    return FUN_1410f1130(rcx + 120, rcx);
}
}   // namespace f4m_1410f1230

// @f4 0x1410f1240
namespace f4m_1410f1240 {
// src: reasoned name

void* FUN_1410f1130(void*, void*);

void* FUN_1410f1240(char* rcx)
{
    return FUN_1410f1130(rcx + 64, rcx);
}
}   // namespace f4m_1410f1240

// @f4 0x1410f1250
namespace f4m_1410f1250 {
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
bool FUN_1410f1250(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_1410f1250

// @f4 0x1410f12a0
namespace f4m_1410f12a0 {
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
bool FUN_1410f12a0(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_1410f12a0

// @f4 0x1410f1300
namespace f4m_1410f1300 {
// src: PC_PDB_2019 0x1410f1300 (declaration types; members are read and written at byte offsets)

class CombatBehaviorThread {
public:
    enum RESULT { kSucceeded = 0, kFailed = 1 };

    void Ascend();
    void SetFailed(bool failed);

    bool IsFailed() const { return result == kFailed; }

    uint8_t unk000[0x148];
    uint32_t result;  // 148
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;  // the combat behavior thread running on this thread
extern float DAT_145ac7a08;                                     // current combat time

class NextChildSelector {
};

template <class T>
class CombatBehaviorFallbackSelector {
public:
    void Enter();

    void Update()
    {
        if (DAT_146a8c8f0->IsFailed()) {
            DAT_146a8c8f0->SetFailed(false);
            Enter();
        } else {
            DAT_146a8c8f0->Ascend();
        }
    }

    uint8_t unk00;      // 00
    T selector;         // 01
    uint32_t childIndex;  // 04
};

template <class T>
class CombatBehaviorImmediateFallbackSelector : public CombatBehaviorFallbackSelector<T> {
public:
    void Update();

    float startTime;  // 08
    float duration;   // 0C
};

template <>
void CombatBehaviorImmediateFallbackSelector<NextChildSelector>::Update()
{
    if (DAT_146a8c8f0->IsFailed() && !((duration + startTime) - DAT_145ac7a08 >= 0.0f)) {
        CombatBehaviorThread* thread = DAT_146a8c8f0;
        thread->SetFailed(true);
        thread->Ascend();
    } else {
        CombatBehaviorFallbackSelector<NextChildSelector>::Update();
    }
}
}   // namespace f4m_1410f1300

// @f4 0x1410f1390
namespace f4m_1410f1390 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const void* pActiveNode;
    char pad140[8];
    int eStatus;
    void Ascend();
    void Descend(unsigned int auiChild);
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextAvoidThreat {};
struct OpNot {};
template<class Context, class F> class CombatBehaviorMemberFunc {
public:
    F Function;
};
template<class E, class Op> class CombatBehaviorUnaryExpression {
public:
    E Operand;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x20];
};
template<class E> class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual void Update(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x1410f1390
template<>
void CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)()>, OpNot> > >::Update(CombatBehaviorThread* apThread) const {
    const void* pNode = apThread->pActiveNode;
    if (!(!(CurrentBehaviorContext<CombatBehaviorContextAvoidThreat>()->*Value.Expression.Operand.Function)()))
        apThread->eStatus = 1;
    if (pNode == apThread->pActiveNode)
        apThread->Ascend();
}
}   // namespace f4m_1410f1390

// @f4 0x1410f1420
namespace f4m_1410f1420 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f1420 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410f1300(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f1420 {
    void FUN_1410f1420(BehaviorThread1410f1420* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f1420::FUN_1410f1420(BehaviorThread1410f1420* thread)
{
    FUN_1410f1300(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f1420

// @f4 0x1410f1430
namespace f4m_1410f1430 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void FUN_1410f14d0(unsigned __int64, Ptr*);
void FUN_1410f1430(int, Ptr* p) { FUN_1410f14d0(p->m_off + p->m_base, p); }
}   // namespace f4m_1410f1430

// @f4 0x1410f1440
namespace f4m_1410f1440 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f1440 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410e30d0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f1440 {
    void FUN_1410f1440(BehaviorThread1410f1440* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f1440::FUN_1410f1440(BehaviorThread1410f1440* thread)
{
    FUN_1410e30d0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f1440

// @f4 0x1410f1450
namespace f4m_1410f1450 {
extern float DAT_145ac7a08;
extern __declspec(thread) uint32_t DAT_146a8c8f0;
extern void FUN_1410c7be0(uint64_t);

void FUN_1410f1450(uint64_t argument1,int64_t *argument2)
{

  if (*(float *)((uint64_t)*(uint32_t *)(argument2 + 0x24) + 0x14 + *argument2) <=
      DAT_145ac7a08 - *(float *)((uint64_t)*(uint32_t *)(argument2 + 0x24) + 0x10 + *argument2)) {
    FUN_1410c7be0((uint64_t)(*(uint64_t *)
                   &DAT_146a8c8f0));
    return;
  }
  return;
}
}   // namespace f4m_1410f1450

// @f4 0x1410f14a0
namespace f4m_1410f14a0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f14a0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410e25d0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f14a0 {
    void FUN_1410f14a0(BehaviorThread1410f14a0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f14a0::FUN_1410f14a0(BehaviorThread1410f14a0* thread)
{
    FUN_1410e25d0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f14a0

// @f4 0x1410f14b0
namespace f4m_1410f14b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f14b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410e15f0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f14b0 {
    void FUN_1410f14b0(BehaviorThread1410f14b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f14b0::FUN_1410f14b0(BehaviorThread1410f14b0* thread)
{
    FUN_1410e15f0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f14b0

// @f4 0x1410f14c0
namespace f4m_1410f14c0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f14c0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c6900(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f14c0 {
    void FUN_1410f14c0(BehaviorThread1410f14c0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f14c0::FUN_1410f14c0(BehaviorThread1410f14c0* thread)
{
    FUN_1410c6900(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f14c0

// @f4 0x1410f14d0
namespace f4m_1410f14d0 {
class CombatNewThreatEvent;

class CombatBehaviorThread {
public:
    uint8_t unk00[0x148];
    int iStatus;
    uint32_t unk14c;
    uint32_t uiFlags;
    bool GetAscendingUpdate() const;
    void Ascend();
    void Descend(unsigned int);
    void SetFailed(bool);
    bool IsSucceeded() const { return iStatus == 1; }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

template <class T>
class CombatFlagsT {
public:
    T flags;
    bool Get0() const { return (flags & 1) != 0; }
    bool Get1() const { return ((flags >> 1) & 1) != 0; }
};

class CombatBehaviorBranch {
public:
    uint32_t unk00;
};

template <class E>
class CombatBehaviorWaitForEvent;

template <class T, class E>
class CombatBehaviorWaitForEventBase : public CombatBehaviorBranch {
public:
    CombatFlagsT<unsigned int> Flags;
    void Update();
};

// src: PC_PDB_2019 0x1410f14d0
template <class T, class E>
void CombatBehaviorWaitForEventBase<T, E>::Update()
{
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    if (pThread->GetAscendingUpdate()) {
        const bool bSucc = DAT_146a8c8f0->IsSucceeded(); if ((bSucc && Flags.Get1()) || (!bSucc && Flags.Get0())) {
            DAT_146a8c8f0->SetFailed(false);
            Flags.flags |= 4;
            pThread->uiFlags |= 1;
        } else {
            DAT_146a8c8f0->Ascend();
        }
    } else {
        DAT_146a8c8f0->Descend(0);
    }
}

template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>, CombatNewThreatEvent>::Update();
}   // namespace f4m_1410f14d0

// @f4 0x1410f1580
namespace f4m_1410f1580 {
extern __declspec(thread) void* volatile DAT_146a8c8f0;
void CreateContextNode_AvoidThreat_SyncThreadSlot() { DAT_146a8c8f0 = DAT_146a8c8f0; }
}   // namespace f4m_1410f1580

// @f4 0x1410f15b0
namespace f4m_1410f15b0 {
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

void FUN_1410f15b0(Obj* obj)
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
}   // namespace f4m_1410f15b0

// @f4 0x1410f15e0
namespace f4m_1410f15e0 {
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

void FUN_1410f15e0(Obj* obj)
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
}   // namespace f4m_1410f15e0

// @f4 0x1410f1610
namespace f4m_1410f1610 {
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

void FUN_1410f1610(Obj* obj)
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
}   // namespace f4m_1410f1610

// @f4 0x1410f1640
namespace f4m_1410f1640 {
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

void FUN_1410f1640(Obj* obj)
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
}   // namespace f4m_1410f1640

// @f4 0x1410f1670
namespace f4m_1410f1670 {
// FUN_1410f1670: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool FUN_1410f1670(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410f1670

// @f4 0x1410f1680
namespace f4m_1410f1680 {
// FUN_1410f1680: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool FUN_1410f1680(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410f1680

// @f4 0x1410f1690
namespace f4m_1410f1690 {
class NextChildSelector;

template <class T> class CombatBehaviorImmediateFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf200(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is above 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is above 0.
bool FUN_1410f1690(CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf200(thread);
}
}   // namespace f4m_1410f1690

// @f4 0x1410f16a0
namespace f4m_1410f16a0 {
class CombatNewThreatEvent;

template <class T> class CombatBehaviorTreeNodeObjectBase;

template <class T> class CombatBehaviorWaitForEvent;

struct CombatBehaviorThread;

bool FUN_1410bf210(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool FUN_1410f16a0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf210(thread);
}
}   // namespace f4m_1410f16a0

// @f4 0x1410f16b0
namespace f4m_1410f16b0 {
class CombatBehaviorAvoidThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410f16b0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410f16b0

// @f4 0x1410f16c0
namespace f4m_1410f16c0 {
class CombatBehaviorAvoidThreatCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410f16c0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410f16c0

// @f4 0x1410f16d0
namespace f4m_1410f16d0 {
class CombatBehaviorDodgeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410f16d0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410f16d0

// @f4 0x1410f16e0
namespace f4m_1410f16e0 {
class CombatBehaviorEvadeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410f16e0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410f16e0

// @f4 0x1410f16f0
namespace f4m_1410f16f0 {
class CombatBehaviorResetResource;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410f16f0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410f16f0

// @f4 0x1410f1700
namespace f4m_1410f1700 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_1410f1700 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_1410f1700(Source_1410f1700* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_1410f1700

// @f4 0x1410f1720
namespace f4m_1410f1720 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_1410f1720(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1410f1720

// @f4 0x1410f1750
namespace f4m_1410f1750 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1410f1750(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1410f1750

// @f4 0x1410f1770
namespace f4m_1410f1770 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1410f1770(void **item);
};

bool HolderStub::FUN_1410f1770(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1410f1770

// @f4 0x1410f17b0
namespace f4m_1410f17b0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1410f17b0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1410f17b0

// @f4 0x1410f17c0
namespace f4m_1410f17c0 {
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
bool FUN_1410f17c0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410f17c0

// @f4 0x1410f1810
namespace f4m_1410f1810 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1410f1810 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1410f1810 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1410f1810* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1410f1810* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1410f1810(void* context, Entry1410f1810** item)
{
    EntryManager1410f1810* manager = DAT_1458cd0a0;
    Entry1410f1810* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1410f1810

// @f4 0x1410f1ae0
namespace f4m_1410f1ae0 {
class CombatBehaviorContextBlock
{
public:
    bool FUN_1410f1ae0() const;

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    TESForm* blockingItem;      // 0x50
};

// Selector of the "Block/Parry Selector" node: no item, or an item of the form type 0x2b.
bool CombatBehaviorContextBlock::FUN_1410f1ae0() const
{
    return !blockingItem || blockingItem->cFormType == 0x2b;
}
}   // namespace f4m_1410f1ae0
