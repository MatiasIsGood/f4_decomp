// src/f4staging/f4blk_1411b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1411b9040
namespace f4m_1411b9040 {
// The object whose state is applied.  src: reasoned name
struct StateOwner {
    char pad000[0x168];
    void* handle168;    // +0x168
    char pad170[0x48];
    void* value1b8;     // +0x1b8
    void* value1c0;     // +0x1c0
    void* value1c8;     // +0x1c8
};

// Checks whether this owner may be updated.  src: traced callee
extern "C" bool FUN_1411eda30(StateOwner* self);

// Returns the source object carried by the request, or NULL.  src: traced callee
extern "C" void* FUN_14119f630(void* request);

// Binds a handle to the owner's slot.  src: traced callee
extern "C" void FUN_14119b9d0(void* handle, void* slot);

// Returns the target record carried by the request, or NULL.  src: traced callee
extern "C" void* FUN_141016240(void* request);

// Copies the owner's transform into the request's target record.  src: reasoned name
bool FUN_1411b9040(StateOwner* self, void* request)
{
    bool ok = FUN_1411eda30(self);
    if (ok) {
        void* handle = FUN_14119f630(request);
        if (handle != NULL)
            FUN_14119b9d0(handle, &self->handle168);

        void** target = static_cast<void**>(FUN_141016240(request));
        if (target != NULL) {
            target[0] = self->value1b8;
            target[1] = self->value1c0;
            target[2] = self->value1c8;
        }
    }
    return ok;
}
}   // namespace f4m_1411b9040

// @f4 0x1411b90c0
namespace f4m_1411b90c0 {
struct Vec3_1411b90c0 {
    uint64_t x;
    uint64_t y;
    uint64_t z;
};

struct Owner_1411b90c0 {
    uint8_t unk000[0x168];
    uint8_t unk168[0x30];
    Vec3_1411b90c0 unk198;
};

bool FUN_1411eda30(Owner_1411b90c0* owner, void* target);
void* FUN_14119f6a0(void* target);
void FUN_1411a53f0(void* object, void* data);
Vec3_1411b90c0* FUN_141016240(void* target);

bool FUN_1411b90c0(Owner_1411b90c0* owner, void* target)
{
    bool result = FUN_1411eda30(owner, target);
    if (result)
    {
        void* object = FUN_14119f6a0(target);
        if (object)
            FUN_1411a53f0(object, owner->unk168);
        Vec3_1411b90c0* destination = FUN_141016240(target);
        if (destination)
            *destination = owner->unk198;
    }
    return result;
}
}   // namespace f4m_1411b90c0

// @f4 0x1411b93e0
namespace f4m_1411b93e0 {
// src: reasoned name

void* FUN_1411b9140(void*, void*);

void* FUN_1411b93e0(char* rcx)
{
    return FUN_1411b9140(rcx + 208, rcx);
}
}   // namespace f4m_1411b93e0

// @f4 0x1411b93f0
namespace f4m_1411b93f0 {
// src: reasoned name

void* FUN_1411b9220(void*, void*);

void* FUN_1411b93f0(char* rcx)
{
    return FUN_1411b9220(rcx + 208, rcx);
}
}   // namespace f4m_1411b93f0

// @f4 0x1411b9400
namespace f4m_1411b9400 {
// src: reasoned name

void* FUN_1411b9300(void*, void*);

void* FUN_1411b9400(char* rcx)
{
    return FUN_1411b9300(rcx + 208, rcx);
}
}   // namespace f4m_1411b9400

// @f4 0x1411b9410
namespace f4m_1411b9410 {
// src: reasoned name

void* FUN_1411b9140(void*, void*);

void* FUN_1411b9410(char* rcx)
{
    return FUN_1411b9140(rcx + 152, rcx);
}
}   // namespace f4m_1411b9410

// @f4 0x1411b9420
namespace f4m_1411b9420 {
// src: reasoned name

void* FUN_1411b9220(void*, void*);

void* FUN_1411b9420(char* rcx)
{
    return FUN_1411b9220(rcx + 152, rcx);
}
}   // namespace f4m_1411b9420

// @f4 0x1411b9430
namespace f4m_1411b9430 {
// src: reasoned name

void* FUN_1411b9300(void*, void*);

void* FUN_1411b9430(char* rcx)
{
    return FUN_1411b9300(rcx + 152, rcx);
}
}   // namespace f4m_1411b9430

// @f4 0x1411b9440
namespace f4m_1411b9440 {
// src: reasoned name

void* FUN_1411b9140(void*, void*);

void* FUN_1411b9440(char* rcx)
{
    return FUN_1411b9140(rcx + 120, rcx);
}
}   // namespace f4m_1411b9440

// @f4 0x1411b9450
namespace f4m_1411b9450 {
// src: reasoned name

void* FUN_1411b9220(void*, void*);

void* FUN_1411b9450(char* rcx)
{
    return FUN_1411b9220(rcx + 120, rcx);
}
}   // namespace f4m_1411b9450

// @f4 0x1411b9460
namespace f4m_1411b9460 {
// src: reasoned name

void* FUN_1411b9300(void*, void*);

void* FUN_1411b9460(char* rcx)
{
    return FUN_1411b9300(rcx + 120, rcx);
}
}   // namespace f4m_1411b9460

// @f4 0x1411b9470
namespace f4m_1411b9470 {
// src: reasoned name

void* FUN_1411b9140(void*, void*);

void* FUN_1411b9470(char* rcx)
{
    return FUN_1411b9140(rcx + 64, rcx);
}
}   // namespace f4m_1411b9470

// @f4 0x1411b9480
namespace f4m_1411b9480 {
// src: reasoned name

void* FUN_1411b9220(void*, void*);

void* FUN_1411b9480(char* rcx)
{
    return FUN_1411b9220(rcx + 64, rcx);
}
}   // namespace f4m_1411b9480

// @f4 0x1411b9490
namespace f4m_1411b9490 {
// src: reasoned name

void* FUN_1411b9300(void*, void*);

void* FUN_1411b9490(char* rcx)
{
    return FUN_1411b9300(rcx + 64, rcx);
}
}   // namespace f4m_1411b9490

// @f4 0x1411b94a0
namespace f4m_1411b94a0 {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class AttachChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    AttachChecker* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void FUN_14100ad90(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool FUN_1411b94a0(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        FUN_14100ad90(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace f4m_1411b94a0

// @f4 0x1411b9500
namespace f4m_1411b9500 {
struct Owner_1411b9500;

struct Source_1411b9500
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual bool Provide(Owner_1411b9500* owner);   // 0x48
};

struct Owner_1411b9500
{
    char pad000[0x118];
    void* current;               // 0x118
    char pad120[0x170 - 0x120];
    Source_1411b9500* source;    // 0x170
    char pad178[0x1d8 - 0x178];
    void* target;                // 0x1d8

    bool FUN_1411b9500();
};

void FUN_14100ad90(void* target);

bool Owner_1411b9500::FUN_1411b9500()
{
    bool result = current != 0;
    if (!result && source->Provide(this))
    {
        FUN_14100ad90(target);
        result = true;
    }
    return result;
}
}   // namespace f4m_1411b9500

// @f4 0x1411b9560
namespace f4m_1411b9560 {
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
bool FUN_1411b9560(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_1411b9560

// @f4 0x1411b95b0
namespace f4m_1411b95b0 {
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
bool FUN_1411b95b0(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_1411b95b0

// @f4 0x1411b9600
namespace f4m_1411b9600 {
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
bool FUN_1411b9600(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_1411b9600

// @f4 0x1411b9650
namespace f4m_1411b9650 {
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
bool FUN_1411b9650(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_1411b9650

// @f4 0x1411b96b0
namespace f4m_1411b96b0 {
struct CombatBehaviorTreeNode;
struct CombatCoverLocation;

struct TableEntry_1411b96b0
{
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0c;
};

struct SharedData_1411b96b0
{
    uint8_t* base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint64_t inlineOrPtr;
};

struct SearchContext_1411b96b0
{
    uint64_t unk00[0x25];
    SharedData_1411b96b0* shared;
    uint32_t index;
};

extern "C" __declspec(thread) SearchContext_1411b96b0* DAT_146a8c8f0;

struct Thread_1411b96b0
{
    uint64_t unk00[0x27];
    const CombatBehaviorTreeNode* currentNode;
};

void FUN_1410c7be0(Thread_1411b96b0* thread);

struct ExecuteNode_1411b96b0
{
    uint64_t unk00[5];
    void (*function)(void* context, CombatCoverLocation* cover);
};

void FUN_1411b96b0(ExecuteNode_1411b96b0* self, Thread_1411b96b0* apThread)
{
    uint32_t index = DAT_146a8c8f0->index;
    const CombatBehaviorTreeNode* currentNode = apThread->currentNode;
    SharedData_1411b96b0* shared = DAT_146a8c8f0->shared;

    TableEntry_1411b96b0* table = (shared->flags & 0x80000000)
        ? reinterpret_cast<TableEntry_1411b96b0*>(&shared->inlineOrPtr)
        : reinterpret_cast<TableEntry_1411b96b0*>(shared->inlineOrPtr);

    uint32_t offset = table[index].offset;
    self->function(shared->base + offset, nullptr);

    if (currentNode == apThread->currentNode)
        FUN_1410c7be0(apThread);
}
}   // namespace f4m_1411b96b0

// @f4 0x1411b9730
namespace f4m_1411b9730 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411b9730 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141196970(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411b9730 {
    void FUN_1411b9730(BehaviorThread1411b9730* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411b9730::FUN_1411b9730(BehaviorThread1411b9730* thread)
{
    FUN_141196970(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411b9730

// @f4 0x1411b9740
namespace f4m_1411b9740 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411b9740 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141198870(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411b9740 {
    void FUN_1411b9740(BehaviorThread1411b9740* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411b9740::FUN_1411b9740(BehaviorThread1411b9740* thread)
{
    FUN_141198870(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411b9740

// @f4 0x1411b9750
namespace f4m_1411b9750 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411b9750 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141198ce0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411b9750 {
    void FUN_1411b9750(BehaviorThread1411b9750* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411b9750::FUN_1411b9750(BehaviorThread1411b9750* thread)
{
    FUN_141198ce0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411b9750

// @f4 0x1411b9760
namespace f4m_1411b9760 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411b9760 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c5090(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411b9760 {
    void FUN_1411b9760(BehaviorThread1411b9760* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411b9760::FUN_1411b9760(BehaviorThread1411b9760* thread)
{
    FUN_1410c5090(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411b9760

// @f4 0x1411b9770
namespace f4m_1411b9770 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411b9770 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141197870(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411b9770 {
    void FUN_1411b9770(BehaviorThread1411b9770* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411b9770::FUN_1411b9770(BehaviorThread1411b9770* thread)
{
    FUN_141197870(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411b9770

// @f4 0x1411b9780
namespace f4m_1411b9780 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411b9780 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141199a10(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411b9780 {
    void FUN_1411b9780(BehaviorThread1411b9780* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411b9780::FUN_1411b9780(BehaviorThread1411b9780* thread)
{
    FUN_141199a10(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411b9780

// @f4 0x1411b9790
namespace f4m_1411b9790 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411b9790 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411970c0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411b9790 {
    void FUN_1411b9790(BehaviorThread1411b9790* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411b9790::FUN_1411b9790(BehaviorThread1411b9790* thread)
{
    FUN_1411970c0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411b9790

// @f4 0x1411b97a0
namespace f4m_1411b97a0 {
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
class CombatBehaviorContextSearch {};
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
template<class E> class CombatBehaviorTreeNodeUpdateFunction : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual void Update(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x1411b97a0
template<>
void CombatBehaviorTreeNodeUpdateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()>, OpNot> > >::Update(CombatBehaviorThread* apThread) const {
    const void* pNode = apThread->pActiveNode;
    if (!(!(CurrentBehaviorContext<CombatBehaviorContextSearch>()->*Value.Expression.Operand.Function)()) && pNode == apThread->pActiveNode)
        apThread->Ascend();
}
}   // namespace f4m_1411b97a0

// @f4 0x1411b9830
namespace f4m_1411b9830 {
extern __declspec(thread) void* volatile DAT_146a8c8f0;
void CreateContextNode_Search_SyncThreadSlot() { DAT_146a8c8f0 = DAT_146a8c8f0; }
}   // namespace f4m_1411b9830

// @f4 0x1411b9860
namespace f4m_1411b9860 {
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

void FUN_1411b9860(Obj* obj)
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
}   // namespace f4m_1411b9860

// @f4 0x1411b9890
namespace f4m_1411b9890 {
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

void FUN_1411b9890(Obj* obj)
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
}   // namespace f4m_1411b9890

// @f4 0x1411b98c0
namespace f4m_1411b98c0 {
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

void FUN_1411b98c0(Obj* obj)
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
}   // namespace f4m_1411b98c0

// @f4 0x1411b98f0
namespace f4m_1411b98f0 {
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

void FUN_1411b98f0(Obj* obj)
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
}   // namespace f4m_1411b98f0

// @f4 0x1411b9920
namespace f4m_1411b9920 {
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

void FUN_1411b9920(Obj* obj)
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
}   // namespace f4m_1411b9920

// @f4 0x1411b9950
namespace f4m_1411b9950 {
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

void FUN_1411b9950(Obj* obj)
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
}   // namespace f4m_1411b9950

// @f4 0x1411b9980
namespace f4m_1411b9980 {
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

void FUN_1411b9980(Obj* obj)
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
}   // namespace f4m_1411b9980

// @f4 0x1411b99b0
namespace f4m_1411b99b0 {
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

void FUN_1411b99b0(Obj* obj)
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
}   // namespace f4m_1411b99b0

// @f4 0x1411b99e0
namespace f4m_1411b99e0 {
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

void FUN_1411b99e0(Obj* obj)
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
}   // namespace f4m_1411b99e0

// @f4 0x1411b9a10
namespace f4m_1411b9a10 {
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

void FUN_1411b9a10(Obj* obj)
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
}   // namespace f4m_1411b9a10

// @f4 0x1411b9a40
namespace f4m_1411b9a40 {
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

void FUN_1411b9a40(Obj* obj)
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
}   // namespace f4m_1411b9a40

// @f4 0x1411b9a70
namespace f4m_1411b9a70 {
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

void FUN_1411b9a70(Obj* obj)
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
}   // namespace f4m_1411b9a70

// @f4 0x1411b9aa0
namespace f4m_1411b9aa0 {
// FUN_1411b9aa0: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_1411b9aa0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_1411b9aa0 {
    uint64_t unk00;  // 00

    bool FUN_1411b9aa0(const Other_1411b9aa0* a_other);
};

bool Object_1411b9aa0::FUN_1411b9aa0(const Other_1411b9aa0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_1411b9aa0

// @f4 0x1411b9ab0
namespace f4m_1411b9ab0 {
// FUN_1411b9ab0: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_1411b9ab0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_1411b9ab0 {
    uint64_t unk00;  // 00

    bool FUN_1411b9ab0(const Other_1411b9ab0* a_other);
};

bool Object_1411b9ab0::FUN_1411b9ab0(const Other_1411b9ab0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_1411b9ab0

// @f4 0x1411b9ac0
namespace f4m_1411b9ac0 {
struct Other_1411b9ac0
{
    uint8_t unk00[0x20];
    uint32_t state; // 0x20
};

struct Object_1411b9ac0
{
    bool FUN_1411b9ac0(const Other_1411b9ac0* other) const;
};

// Whether the other object is in state 1.
bool Object_1411b9ac0::FUN_1411b9ac0(const Other_1411b9ac0* other) const
{
    return other->state == 1;
}
}   // namespace f4m_1411b9ac0

// @f4 0x1411b9ad0
namespace f4m_1411b9ad0 {
// FUN_1411b9ad0: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_1411b9ad0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_1411b9ad0 {
    uint64_t unk00;  // 00

    bool FUN_1411b9ad0(const Other_1411b9ad0* a_other);
};

bool Object_1411b9ad0::FUN_1411b9ad0(const Other_1411b9ad0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_1411b9ad0

// @f4 0x1411b9ae0
namespace f4m_1411b9ae0 {
class CombatBehaviorSearch;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411b9ae0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411b9ae0

// @f4 0x1411b9af0
namespace f4m_1411b9af0 {
class CombatBehaviorSearchCenter;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411b9af0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411b9af0

// @f4 0x1411b9b00
namespace f4m_1411b9b00 {
class CombatBehaviorSearchInvestigateDoor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411b9b00(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411b9b00

// @f4 0x1411b9b10
namespace f4m_1411b9b10 {
class CombatBehaviorSearchInvestigateFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411b9b10(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411b9b10

// @f4 0x1411b9b20
namespace f4m_1411b9b20 {
class CombatBehaviorSearchLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411b9b20(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411b9b20

// @f4 0x1411b9b30
namespace f4m_1411b9b30 {
class CombatBehaviorSearchTakeCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411b9b30(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411b9b30

// @f4 0x1411b9b40
namespace f4m_1411b9b40 {
class CombatBehaviorSearchWander;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchWander>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411b9b40(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchWander>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411b9b40

// @f4 0x1411b9b50
namespace f4m_1411b9b50 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1411b9b50(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1411b9b50

// @f4 0x1411b9b70
namespace f4m_1411b9b70 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_1411b9b70(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1411b9b70

// @f4 0x1411b9bb0
namespace f4m_1411b9bb0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1411b9bb0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1411b9bb0

// @f4 0x1411b9bc0
namespace f4m_1411b9bc0 {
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
bool FUN_1411b9bc0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1411b9bc0

// @f4 0x1411b9c10
namespace f4m_1411b9c10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411b9c10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411b9c10

// @f4 0x1411b9c60
namespace f4m_1411b9c60 {
// Stand-in for the static blackboard base; its constructor is FUN_1411cabd0.
struct CombatStaticBlackboard_FUN_1411cabd0
{
    CombatStaticBlackboard_FUN_1411cabd0() throw();
};

struct AITimer_1411b9c60
{
    AITimer_1411b9c60() throw() : fStart(-3.402823466e+38f), fDuration(-3.402823466e+38f) {}
    float fStart;
    float fDuration;
};

struct AITimeStamp_1411b9c60
{
    AITimeStamp_1411b9c60() throw() : fTime(-3.402823466e+38f) {}
    float fTime;
};

struct SmartPtr_1411b9c60
{
    SmartPtr_1411b9c60() throw() : p(0) {}
    void* p;
};

// src: PC_PDB_2019 0x1411b9c60
struct CombatBehaviorContextCover : CombatStaticBlackboard_FUN_1411cabd0
{
    CombatBehaviorContextCover() throw();

    SmartPtr_1411b9c60 spCoverLocation;                 // 0x00
    SmartPtr_1411b9c60 spSuppressiveFireBehavior;       // 0x08
    AITimer_1411b9c60 UpdateTimer;                      // 0x10
    AITimeStamp_1411b9c60 fEnteredCoverTimeStamp;       // 0x18
    AITimeStamp_1411b9c60 fAttackedFromCoverTimeStamp;  // 0x1c
    uint8_t ucAttackFromCoverFailedCount;               // 0x20
    bool bAttackLocationThreatened;                     // 0x21
    bool bAttackLocationInvalid;                        // 0x22
};

CombatBehaviorContextCover::CombatBehaviorContextCover() throw()
    : ucAttackFromCoverFailedCount(0), bAttackLocationThreatened(false), bAttackLocationInvalid(false)
{
}
}   // namespace f4m_1411b9c60
