// src/f4staging/f4blk_140870000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14087f010
namespace f4m_14087f010 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

// src: reasoned name. The part of the state object this test reads (+0x148).
struct ThreadStateMode {
    char unk000[0x148];
    uint32_t mode;  // 148
};

void FUN_1410c7fd0(ThreadState* state, bool flag);  // the first step
void FUN_1410c7be0(ThreadState* state);  // the second step
void FUN_14086ed10(void* object);  // the follow-up in mode 1

// src: reasoned name (one instance of a template). In mode 1 runs the first step (false) and hands the object to
// 0x14086ed10; otherwise runs the second step on the state.
void FUN_14087f010(void* object)
{
    ThreadState* state = DAT_146a8c8f0;
    if (reinterpret_cast<ThreadStateMode*>(state)->mode != 1) {
        FUN_1410c7be0(state);
    } else {
        FUN_1410c7fd0(state, false);
        FUN_14086ed10(object);
    }
}
}   // namespace f4m_14087f010

// @f4 0x14087f060
namespace f4m_14087f060 {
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
class BehaviorBaseA {};
class BehaviorBaseB {};
class CombatBehaviorContextChargingMovement : public BehaviorBaseA, public BehaviorBaseB {};
template<class Context, class F, class A> class CombatBehaviorMemberFunc1 {
public:
    F Function;
    A Arg1;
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
template<class E> class CombatBehaviorTreeNodeExecuteFunction : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual void Update(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x14087f060
template<>
void CombatBehaviorTreeNodeExecuteFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBehaviorContextChargingMovement, void (CombatBehaviorContextChargingMovement::*)(float), float> > >::Update(CombatBehaviorThread* apThread) const {
    const void* pNode = apThread->pActiveNode;
    (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Value.Expression.Function)(Value.Expression.Arg1);
    if (pNode == apThread->pActiveNode)
        apThread->Ascend();
}
}   // namespace f4m_14087f060

// @f4 0x14087f0f0
namespace f4m_14087f0f0 {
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
class BehaviorBaseA {};
class BehaviorBaseB {};
class CombatBehaviorContextChargingMovement : public BehaviorBaseA, public BehaviorBaseB {};
template<class Context, class F> class CombatBehaviorMemberFunc {
public:
    F Function;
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
template<class E> class CombatBehaviorTreeNodeExecuteFunction : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual void Update(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x14087f0f0
template<>
void CombatBehaviorTreeNodeExecuteFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, void (CombatBehaviorContextChargingMovement::*)()> > >::Update(CombatBehaviorThread* apThread) const {
    const void* pNode = apThread->pActiveNode;
    (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Value.Expression.Function)();
    if (pNode == apThread->pActiveNode)
        apThread->Ascend();
}
}   // namespace f4m_14087f0f0

// @f4 0x14087f180
namespace f4m_14087f180 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_14087f180()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14087f180

// @f4 0x14087f1b0
namespace f4m_14087f1b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f1b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14087eef0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f1b0 {
    void FUN_14087f1b0(BehaviorThread14087f1b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f1b0::FUN_14087f1b0(BehaviorThread14087f1b0* thread)
{
    FUN_14087eef0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f1b0

// @f4 0x14087f1c0
namespace f4m_14087f1c0 {
struct SelectorRecord
{
    uint32_t state;
    int32_t childIndex;
};

struct SelectorSaveBuffer
{
    unsigned char* records;
    uint32_t capacity;
    uint32_t usedBytes;
    unsigned char recordState[0x110];
    uint32_t selectorOffset;
};

struct BehaviorChildArray;

struct BehaviorSaveRegistry
{
    unsigned char registryState[0x138];
    BehaviorChildArray* children;
    void* activeChild;
    uint32_t mode;
};

extern __declspec(thread) BehaviorSaveRegistry* DAT_146a8c8f0;
void FUN_1410c7be0(BehaviorSaveRegistry* registry);
void FUN_1410c7fd0(BehaviorSaveRegistry* registry, bool release);
void FUN_14086ed10(SelectorRecord* record);

struct FallbackSelector
{
    void FUN_14087f1c0(SelectorSaveBuffer& buffer);
};

void FallbackSelector::FUN_14087f1c0(SelectorSaveBuffer& buffer)
{
    SelectorRecord* record = reinterpret_cast<SelectorRecord*>(buffer.records + buffer.selectorOffset);
    BehaviorSaveRegistry* registry = DAT_146a8c8f0;
    if (registry->mode != 1)
        return FUN_1410c7be0(registry);

    FUN_1410c7fd0(registry, false);
    return FUN_14086ed10(record);
}
}   // namespace f4m_14087f1c0

// @f4 0x14087f220
namespace f4m_14087f220 {
void FUN_14084c070(unsigned char* apData);

void FUN_14087f220(void* apUnused, unsigned char** appBase)
{
	FUN_14084c070(*appBase + *(unsigned int*)((unsigned char*)appBase + 0x120));
}
}   // namespace f4m_14087f220

// @f4 0x14087f230
namespace f4m_14087f230 {
void FUN_1410f8180(unsigned char* apData);

void FUN_14087f230(void* apUnused, unsigned char** appBase)
{
	FUN_1410f8180(*appBase + *(unsigned int*)((unsigned char*)appBase + 0x120));
}
}   // namespace f4m_14087f230

// @f4 0x14087f240
namespace f4m_14087f240 {
void FUN_14084b830(unsigned char* apData);

void FUN_14087f240(void* apUnused, unsigned char** appBase)
{
	FUN_14084b830(*appBase + *(unsigned int*)((unsigned char*)appBase + 0x120));
}
}   // namespace f4m_14087f240

// @f4 0x14087f250
namespace f4m_14087f250 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f250 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410faaf0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f250 {
    void FUN_14087f250(BehaviorThread14087f250* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f250::FUN_14087f250(BehaviorThread14087f250* thread)
{
    FUN_1410faaf0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f250

// @f4 0x14087f260
namespace f4m_14087f260 {
void FUN_14084a1f0(unsigned char* apData);

void FUN_14087f260(void* apUnused, unsigned char** appBase)
{
	FUN_14084a1f0(*appBase + *(unsigned int*)((unsigned char*)appBase + 0x120));
}
}   // namespace f4m_14087f260

// @f4 0x14087f270
namespace f4m_14087f270 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f270 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410fa340(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f270 {
    void FUN_14087f270(BehaviorThread14087f270* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f270::FUN_14087f270(BehaviorThread14087f270* thread)
{
    FUN_1410fa340(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f270

// @f4 0x14087f280
namespace f4m_14087f280 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f280 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410f90f0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f280 {
    void FUN_14087f280(BehaviorThread14087f280* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f280::FUN_14087f280(BehaviorThread14087f280* thread)
{
    FUN_1410f90f0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f280

// @f4 0x14087f290
namespace f4m_14087f290 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f290 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14084d300(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f290 {
    void FUN_14087f290(BehaviorThread14087f290* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f290::FUN_14087f290(BehaviorThread14087f290* thread)
{
    FUN_14084d300(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f290

// @f4 0x14087f2a0
namespace f4m_14087f2a0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_14087f2a0()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14087f2a0

// @f4 0x14087f2d0
namespace f4m_14087f2d0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f2d0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c5090(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f2d0 {
    void FUN_14087f2d0(BehaviorThread14087f2d0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f2d0::FUN_14087f2d0(BehaviorThread14087f2d0* thread)
{
    FUN_1410c5090(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f2d0

// @f4 0x14087f2e0
namespace f4m_14087f2e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f2e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c4df0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f2e0 {
    void FUN_14087f2e0(BehaviorThread14087f2e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f2e0::FUN_14087f2e0(BehaviorThread14087f2e0* thread)
{
    FUN_1410c4df0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f2e0

// @f4 0x14087f2f0
namespace f4m_14087f2f0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f2f0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410f8180(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f2f0 {
    void FUN_14087f2f0(BehaviorThread14087f2f0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f2f0::FUN_14087f2f0(BehaviorThread14087f2f0* thread)
{
    FUN_1410f8180(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f2f0

// @f4 0x14087f300
namespace f4m_14087f300 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f300 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c36b0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f300 {
    void FUN_14087f300(BehaviorThread14087f300* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f300::FUN_14087f300(BehaviorThread14087f300* thread)
{
    FUN_1410c36b0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f300

// @f4 0x14087f310
namespace f4m_14087f310 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_14087f310()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14087f310

// @f4 0x14087f340
namespace f4m_14087f340 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f340 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_140848d90(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f340 {
    void FUN_14087f340(BehaviorThread14087f340* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f340::FUN_14087f340(BehaviorThread14087f340* thread)
{
    FUN_140848d90(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f340

// @f4 0x14087f350
namespace f4m_14087f350 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f350 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14084b290(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f350 {
    void FUN_14087f350(BehaviorThread14087f350* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f350::FUN_14087f350(BehaviorThread14087f350* thread)
{
    FUN_14084b290(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f350

// @f4 0x14087f360
namespace f4m_14087f360 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f360 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410f8c40(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f360 {
    void FUN_14087f360(BehaviorThread14087f360* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f360::FUN_14087f360(BehaviorThread14087f360* thread)
{
    FUN_1410f8c40(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f360

// @f4 0x14087f370
namespace f4m_14087f370 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f370 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_140849780(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f370 {
    void FUN_14087f370(BehaviorThread14087f370* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f370::FUN_14087f370(BehaviorThread14087f370* thread)
{
    FUN_140849780(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f370

// @f4 0x14087f380
namespace f4m_14087f380 {
uint64_t FUN_1408ab590(uint64_t);
uint64_t FUN_1411dc630(uint64_t, uint32_t);
uint64_t FUN_140881db0(uint64_t);
uint64_t FUN_1411dc520(uint64_t, uint32_t);
uint64_t FUN_14087ff20(uint64_t);
uint64_t FUN_14087f790(uint64_t);
uint64_t FUN_140881840(uint64_t);

void FUN_14087f380(uint64_t arg1)
{
    const uint32_t value91 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    if (!(static_cast<uint32_t>(static_cast<uint64_t>(value91) - 0x4) <= 2)) {
        FUN_1411dc630(arg1, value91);
        const uint32_t value301 = *reinterpret_cast<const uint32_t*>(arg1 + 0xb8);
        if (!(value301 != 2)) {
            FUN_140881840(arg1);
        } else {
            if (!(((value301 + 0xfffffff9u) & 0xfffffffdu) == 0)) {
                const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
                if (!(value641 == 0)) {
                    FUN_14087f790(arg1);
                } else {
                    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1 + 0x78);
                    if (!(value841 == 0)) {
                        FUN_14087ff20(arg1);
                    } else {
                        FUN_1411dc520(arg1, 6);
                        *reinterpret_cast<uint32_t*>(arg1 + 0xb8) = 6;
                    }
                }
            } else {
                FUN_140881db0(arg1);
            }
        }
    } else {
        if (!(value91 != 4)) {
            FUN_1408ab590(arg1);
        }
    }
}
}   // namespace f4m_14087f380

// @f4 0x14087f430
namespace f4m_14087f430 {
struct PathSegment;

struct SharedCombatPath
{
    void* virtualFunctions;
    uint64_t unknown08;
    uint32_t unknown10;
    uint32_t state;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    PathSegment* firstSegment;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    PathSegment* nextSegment;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint32_t phase;
};

void FUN_1411dc630(SharedCombatPath* path, uint32_t state);
void FUN_1411dc520(SharedCombatPath* path, uint32_t state);
void FUN_140881b10(SharedCombatPath* path);
void FUN_140881e60(SharedCombatPath* path);
void FUN_14087fb60(SharedCombatPath* path);
void FUN_140880bf0(SharedCombatPath* path);
void FUN_1411d8f80(SharedCombatPath* path);

void FUN_14087f430(SharedCombatPath* path)
{
    uint32_t state = path->state;
    // Advance the path only outside states 4 through 6.
    if (state - 4 > 2)
    {
        FUN_1411dc630(path, state);
        if (path->phase == 2)
        {
            return FUN_140881b10(path);
        }
        if (path->phase == 7 || path->phase == 9)
        {
            return FUN_140881e60(path);
        }
        if (path->nextSegment)
        {
            return FUN_14087fb60(path);
        }
        if (path->firstSegment)
        {
            return FUN_140880bf0(path);
        }
        FUN_1411dc520(path, 6);
        path->phase = 6;
    }
    else if (state == 4)
    {
        return FUN_1411d8f80(path);
    }
}
}   // namespace f4m_14087f430

// @f4 0x14087f540
namespace f4m_14087f540 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

void FUN_1408467a0(void* argument);  // the call made with the state installed

// src: reasoned name (one instance of a template; the first parameter is unused). Installs the given state object
// for this thread, calls 0x1408467a0 with the argument and puts the previous state back.
void FUN_14087f540(void* owner, ThreadState* state, void* argument)
{
    ThreadState* saved = DAT_146a8c8f0;
    DAT_146a8c8f0 = state;
    FUN_1408467a0(argument);
    DAT_146a8c8f0 = saved;
}
}   // namespace f4m_14087f540

// @f4 0x14087f590
namespace f4m_14087f590 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void FUN_14087f590(Object* object)
{
    int status = FUN_1411dda00(&object->unknown0d0, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14087f590

// @f4 0x14087f5e0
namespace f4m_14087f5e0 {
struct Object
{
    uint8_t unknown000[0x14];
    uint32_t state;
    uint8_t unknown018[0x20];
    uint8_t flags;
};

void FUN_1411d9940(Object* object);
void FUN_1411dc520(Object* object, int value);

void FUN_14087f5e0(Object* object)
{
    int value;
    if (object->state == 2 && (object->flags & 1))
        value = 2;
    else
        value = 0;

    switch (value)
    {
    case 1:
        FUN_1411dc520(object, 6);
        return;
    case 2:
        FUN_1411d9940(object);
        return;
    default:
        return;
    }
}
}   // namespace f4m_14087f5e0

// @f4 0x14087f610
namespace f4m_14087f610 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0x98];
    uint8_t unknown098;
};

void FUN_14087f610(Object* object)
{
    int status = FUN_1411dda00(&object->unknown098, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14087f610

// @f4 0x14087f660
namespace f4m_14087f660 {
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

void FUN_14087f660(Obj* obj)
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
}   // namespace f4m_14087f660

// @f4 0x14087f690
namespace f4m_14087f690 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void FUN_14087f690(Object* object)
{
    int status = FUN_1411dda00(&object->unknown078, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14087f690

// @f4 0x14087f6e0
namespace f4m_14087f6e0 {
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

void FUN_14087f6e0(Obj* obj)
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
}   // namespace f4m_14087f6e0

// @f4 0x14087f710
namespace f4m_14087f710 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void FUN_14087f710(Object* object)
{
    int status = FUN_1411dda00(&object->unknown040, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14087f710

// @f4 0x14087f760
namespace f4m_14087f760 {
class CombatPathWithdraw
{
public:
    const void* const* vtable;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;

    int GetResult() const
    {
        if (state == 2 && (flags & 1))
            return 2;
        return 0;
    }

    void FUN_1411d9940();
    void FUN_1411dc520(int status);
    void FUN_14087f760();
};

// Finishes or fails the path request depending on the search result.
void CombatPathWithdraw::FUN_14087f760()
{
    switch (GetResult())
    {
    case 1:
        FUN_1411dc520(6);
        break;
    case 2:
        FUN_1411d9940();
        break;
    }
}
}   // namespace f4m_14087f760
