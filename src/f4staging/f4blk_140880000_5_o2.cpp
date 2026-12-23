// src/f4staging/f4blk_140880000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140885030
namespace f4m_140885030 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140885030(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140885030

// @f4 0x140885090
namespace f4m_140885090 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140885090(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140885090

// @f4 0x1408850f0
namespace f4m_1408850f0 {
// Owner per the pack: CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<
// CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest>>>, virtual slot 0. The
// node's block is handed back to the engine heap when the caller asks for it.

// The engine heap object and its init-state word (2 once ready).
extern unsigned char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1410cb940(void* a1, int a2);
void FUN_141b0f450(unsigned char* heap, int* state);
void FUN_141b0f2e0(unsigned char* heap, void* block, bool a3);

// Notifies the node's helper first, then releases the block back to the engine heap when
// the caller asks, initializing the heap first if needed; the pointer is returned either way.
void* FUN_1408850f0(void* a1, int freeIt) {
    FUN_1410cb940(a1, freeIt);
    if ((freeIt & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, a1, false);
    }
    return a1;
}
}   // namespace f4m_1408850f0

// @f4 0x140885150
namespace f4m_140885150 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_1410cb940(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140885150(uint8_t* self, uint32_t flags) {
    FUN_141b41e60(self + 40);
    FUN_1410cb940(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140885150

// @f4 0x1408851c0
namespace f4m_1408851c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408851c0(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1408851c0

// @f4 0x140885220
namespace f4m_140885220 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140885220(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140885220

// @f4 0x140885280
namespace f4m_140885280 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140885280(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140885280

// @f4 0x1408852e0
namespace f4m_1408852e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408852e0(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1408852e0

// @f4 0x140885340
namespace f4m_140885340 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140885340(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140885340

// @f4 0x1408853a0
namespace f4m_1408853a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14108a530(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408853a0(void* apArg1, int apArg2)
{
    FUN_14108a530(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1408853a0

// @f4 0x140885400
namespace f4m_140885400 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410c6370(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140885400(void* apArg1, int apArg2)
{
    FUN_1410c6370(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140885400

// @f4 0x140885460
namespace f4m_140885460 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140884d30(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140885460(void* apArg1, int apArg2)
{
    FUN_140884d30(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140885460

// @f4 0x1408854c0
namespace f4m_1408854c0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
CountedRefHolder* FUN_1408854c0(CountedRefHolder* holder, uint32_t flags)
{
    CountedRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1408854c0

// @f4 0x140885530
namespace f4m_140885530 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned int DAT_145a5c878;

class MemoryManager
{
public:
    friend class CombatBehaviorWaitForMovementRequest;
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class CombatBehaviorThread;
struct MovementRequestListener;

class CombatPtr
{
public:
    void* thread;
    void* behavior;
};

class CombatEventSource
{
protected:
    friend struct MovementRequestListener;
    void Unregister(unsigned int event, const CombatPtr& listener);
};

struct CombatEventState
{
    unsigned char state[0x68];
    CombatEventSource* source;
};

class CombatBehaviorThread
{
public:
    unsigned char threadState[0x158];
    CombatEventState* events;
};

struct MovementRequestContext {};
struct MovementRequestListener
{
    ~MovementRequestListener();
};

class CombatBehaviorWaitForMovementRequest : public MovementRequestContext, public MovementRequestListener
{
public:
    void* FUN_140885530(unsigned int flags);
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
const CombatPtr& FUN_1409b3c00(CombatPtr* listener, CombatBehaviorThread* thread, CombatBehaviorWaitForMovementRequest* behavior);

inline MovementRequestListener::~MovementRequestListener()
{
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    CombatBehaviorWaitForMovementRequest* behavior = static_cast<CombatBehaviorWaitForMovementRequest*>(this);
    CombatEventSource* source = thread->events->source;
    CombatPtr listener;
    const CombatPtr& listenerPtr = FUN_1409b3c00(&listener, thread, behavior);
    source->Unregister(DAT_145a5c878, listenerPtr);
}

// src: PC_PDB_2019 0x140885530 (scalar deleting destructor)
void* CombatBehaviorWaitForMovementRequest::FUN_140885530(unsigned int flags)
{
    this->~CombatBehaviorWaitForMovementRequest();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140885530

// @f4 0x1408855e0
namespace f4m_1408855e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14108a530(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408855e0(void* apArg1, int apArg2)
{
    FUN_14108a530(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1408855e0

// @f4 0x140885640
namespace f4m_140885640 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x18 on top of its base part.
struct CountedRefMemberHolder18 {
    char base[0x18];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 18
};

void FUN_14108a530(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder18* FUN_140885640(CountedRefMemberHolder18* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_14108a530(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140885640

// @f4 0x1408856b0
namespace f4m_1408856b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14108a530(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408856b0(void* apArg1, int apArg2)
{
    FUN_14108a530(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1408856b0

// @f4 0x140885710
namespace f4m_140885710 {
struct CombatBehaviorContext;
struct CombatBehaviorContextData
{
    uint8_t behaviorState[0x148];
    int32_t movementState;
    int32_t requestState;
    uint32_t flags;
    uint8_t childLinkState[0xc];
    CombatBehaviorContextData* child;
};

extern __declspec(thread) CombatBehaviorContextData* DAT_146a8c8f0;
void FUN_140885e30(CombatBehaviorContext* context);

inline bool HasPendingMovement(uint32_t flags)
{
    return (flags >> 3) & 1;
}

void FUN_140885710(CombatBehaviorContext* context)
{
    CombatBehaviorContextData* active = DAT_146a8c8f0;
    if (active->movementState == 2)
    {
        const uint32_t flags = active->flags;
        if (HasPendingMovement(flags))
        {
            const CombatBehaviorContextData* child = active->child;
            if (!child || child->movementState != 2)
            {
                active->movementState = 0;
                active->flags = flags & ~8u;
            }
        }
    }
    FUN_140885e30(context);
}
}   // namespace f4m_140885710

// @f4 0x140885780
namespace f4m_140885780 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140885780 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_140885710(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140885780 {
    void FUN_140885780(BehaviorThread140885780* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140885780::FUN_140885780(BehaviorThread140885780* thread)
{
    FUN_140885710(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140885780

// @f4 0x140885790
namespace f4m_140885790 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140885790 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c6620(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140885790 {
    void FUN_140885790(BehaviorThread140885790* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140885790::FUN_140885790(BehaviorThread140885790* thread)
{
    FUN_1410c6620(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140885790

// @f4 0x1408857a0
namespace f4m_1408857a0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_1408857a0()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1408857a0

// @f4 0x1408857d0
namespace f4m_1408857d0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_1408857d0()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1408857d0

// @f4 0x140885800
namespace f4m_140885800 {
// Struct_140885800: stand-in for an unknown 0x28-byte structure with a
// 32-bit field at 0x24.
// FUN_140885800 stores the sum of two 32-bit values in that field.

struct Struct_140885800
{
    void FUN_140885800(int a, int b);

    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
};

static_assert(offsetof(Struct_140885800, unk24) == 0x24, "");

void Struct_140885800::FUN_140885800(int a, int b)
{
    unk24 = a + b;
}
}   // namespace f4m_140885800

// @f4 0x140885810
namespace f4m_140885810 {
struct Obj {
    char m_pad_0[0x8];
    char m_arr[1];
};

extern "C" void FUN_142936d38(void*, int, int);
void FUN_140885810(Obj* self, int a) { FUN_142936d38(self->m_arr, 0, a); }
}   // namespace f4m_140885810

// @f4 0x140885820
namespace f4m_140885820 {
// src: reasoned name. The fields this function touches.
struct Record_140885820 {
    char unk0[0x48];
    uint32_t mask;  // 48
};

// src: reasoned name. What is tested against the mask.
struct MaskedThing {
    char unk00[8];
    uint32_t bits;  // 08
};

// src: reasoned name. Whether the thing has any of the record's mask bits.
bool FUN_140885820(const Record_140885820* record, const MaskedThing* thing)
{
    if (thing && (thing->bits & record->mask) > 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_140885820

// @f4 0x140885840
namespace f4m_140885840 {
// Does nothing (an empty override or callback).
void FUN_140885840()
{
}
}   // namespace f4m_140885840

// @f4 0x140885850
namespace f4m_140885850 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x140885850 (declaration types; members are read and written at byte offsets)

struct Vol140885850_10_uint32_t
{
    uint8_t pad0[0x10];
    uint32_t volatile f;
};

bool FUN_140885850(uint8_t* self)
{
    uint32_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if (((((uint32_t)((int32_t)((Vol140885850_10_uint32_t*)((uint8_t*)(uint8_t*)t0))->f >> (int8_t)0x1d) & 7) - 2) <= 1)) {
            v0 = ((uint32_t)((int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) >> (int8_t)0x1d) & 7);
        } else {
            v0 = 3;
        }
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) = (*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) & 0x1fffffff);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) = (*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) | (v0 << (uint8_t)0x1d));
        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self)) + 0x38))(*(uint64_t*)(self));
    }
    t1 = *(uint64_t*)(self);
    if ((t1 != (uint64_t)0)) {
        *(uint64_t*)(self) = (uint64_t)0;
        r2 = _InterlockedExchangeAdd((long*)((uint8_t*)(uint8_t*)t1 + 0x8), -1);
        if ((((uint32_t)r2 - 1) == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))(t1);
        }
    }
    return false;
}
}   // namespace f4m_140885850

// @f4 0x1408858d0
namespace f4m_1408858d0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile DAT_145c08e70;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatMovementRequest : public CombatObjectBase {
public:
    CombatMovementRequest() : flags(0) {}
    virtual ~CombatMovementRequest();

    uint32_t flags;
};

// A combat movement request to follow an actor.  src: RTTI (vtable name); layout src: reasoned
class CombatMovementRequestFollowActor : public CombatMovementRequest {
public:
    CombatMovementRequestFollowActor()
    {
    }
    ~CombatMovementRequestFollowActor();

    NiPointer<void> actor;
    NiPointer<void> path;
    Counter state;
};

// Allocates and constructs a new CombatMovementRequestFollowActor.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x30, 0, false);  // sizeof(CombatMovementRequestFollowActor)
    return memory ? new (memory) CombatMovementRequestFollowActor : 0;
}
}   // namespace f4m_1408858d0

// @f4 0x140885960
namespace f4m_140885960 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_140885960(DeletableObject* object) const;
};

void ObjectDeleter::FUN_140885960(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_140885960

// @f4 0x140885980
namespace f4m_140885980 {
// Does nothing (an empty override or callback).
void FUN_140885980()
{
}
}   // namespace f4m_140885980

// @f4 0x140885990
namespace f4m_140885990 {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is FUN_1410cb900.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    char pad08[0x28 - 0x8];
};

class CombatBlackboardFlag
{
};

class CombatBlackboard
{
};

struct NodeContext_140885990
{
    char pad[0x148];
    int state;
};

CombatBlackboard* FUN_1410c0c60();
void FUN_1410c7c40(NodeContext_140885990* ctx, int arg);
void FUN_1410c7be0(NodeContext_140885990* ctx);

template <class Context, class Function, class Argument>
class CombatBehaviorMemberFunc1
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

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate);
    virtual ~CombatBehaviorTreeConditionalNode();
    virtual void Slot1();
    virtual void FUN_140885990(NodeContext_140885990* ctx);

    Expression expression;   // 0x28
    bool negate;             // 0x38
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(const CombatBlackboardFlag*) const, const CombatBlackboardFlag*> > FlagExpression_140885990;

template <>
void CombatBehaviorTreeConditionalNode<FlagExpression_140885990>::FUN_140885990(NodeContext_140885990* ctx)
{
    CombatBlackboard* bb = FUN_1410c0c60();
    if ((bb->*expression.expression.function)(expression.expression.argument)) {
        FUN_1410c7c40(ctx, 0);
        return;
    }
    if (negate)
        ctx->state = 1;
    FUN_1410c7be0(ctx);
}
}   // namespace f4m_140885990

// @f4 0x140885ab0
namespace f4m_140885ab0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
	unsigned int u30;
};

void FUN_14086c050(Arg1*, unsigned int);
void FUN_1410c6310(unsigned __int64, void*, unsigned int, unsigned int);
void FUN_1410c63f0(unsigned __int64);

void FUN_140885ab0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 0x18;
	FUN_14086c050(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	FUN_1410c6310(v2, &apThis->k28, apThis->u30, 0);
	}
	FUN_1410c63f0((unsigned __int64)apArg1->u120 + apArg1->u0);
}
}   // namespace f4m_140885ab0

// @f4 0x140885b10
namespace f4m_140885b10 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1408826a0(void* self);

struct Target_140885b10 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_140885b10(void* unused_rcx, Target_140885b10* self)
{
    uint32_t newSize = self->size + 8;
    FUN_14086c050(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* slot = self->data + oldSize;
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = 0;
    }
    void* tail = self->data + self->unk120;
    FUN_1408826a0(tail);
}
}   // namespace f4m_140885b10

// @f4 0x140885b60
namespace f4m_140885b60 {
struct Stream_140885b60
{
    uint8_t* data;              // 0x00
    char pad08[4];
    uint32_t size;              // 0x0c
    char pad10[0x120 - 0x10];
    uint32_t headerOffset;      // 0x120
};

struct Chunk_140885b60
{
    char pad00;
    char body[3];               // 0x01
    uint32_t type;              // 0x04
};

struct ThreadCtx_140885b60
{
    char pad00[0x150];
    uint32_t flags;             // 0x150
};

extern __declspec(thread) ThreadCtx_140885b60* DAT_146a8c8f0;

void FUN_14086c050(Stream_140885b60* stream, uint32_t newSize);
void FUN_140884480(void* chunk) throw();

class CombatBehaviorWaitForMovementRequest;

template <class Behavior>
class CombatBehaviorTreeNodeObject
{
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void FUN_140885b60(Stream_140885b60* stream);
};

template <class Behavior>
void CombatBehaviorTreeNodeObject<Behavior>::FUN_140885b60(Stream_140885b60* stream)
{
    uint32_t newSize = stream->size + 8;
    FUN_14086c050(stream, newSize);
    uint32_t oldSize = stream->size;
    stream->size = newSize;
    Chunk_140885b60* chunk = (Chunk_140885b60*)(stream->data + oldSize);
    if (chunk)
    {
        FUN_140884480(chunk->body);
        chunk->type = 3;
    }
    *(uint32_t*)(stream->data + stream->headerOffset + 4) |= 4;
    DAT_146a8c8f0->flags |= 1;
}

template class CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest>;
}   // namespace f4m_140885b60

// @f4 0x140885c10
namespace f4m_140885c10 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        FUN_14086c050(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextMovementRequest behaviors run in.  src: RTTI
class CombatBehaviorContextMovementRequest {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextMovementRequest* context = object.Get<CombatBehaviorContextMovementRequest>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_140885c10

// @f4 0x140885c90
namespace f4m_140885c90 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void FUN_1409b3c40(ObjectCallGuard* guard, void* target);  // takes the guard
void FUN_1409b3c70(ObjectCallGuard* guard);                // releases the guard
void* FUN_1409b3c20(void* owner);                          // the object to call
void FUN_140882600(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void FUN_140885c90(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    FUN_1409b3c40(&guard, owner->target);
    FUN_140882600(FUN_1409b3c20(owner), argument);
    FUN_1409b3c70(&guard);
}
}   // namespace f4m_140885c90

// @f4 0x140885ce0
namespace f4m_140885ce0 {
class CombatBehaviorContextBase;
class CombatBehaviorTreeNode;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;

class CombatBehaviorContextMovementRequest
{
public:
    bool ClearRequest();
    ~CombatBehaviorContextMovementRequest();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 8;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_140885ce0
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;                  // 0x000
    StackFrameArray_140885ce0 StackFrameArray;  // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                       // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x140885ce0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->ContextPtr.Get<CombatBehaviorContextMovementRequest>()->ClearRequest();
    apThread->Stack.Deallocate<CombatBehaviorContextMovementRequest>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace f4m_140885ce0

// @f4 0x140885d90
namespace f4m_140885d90 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void FUN_1410c65f0(void* entry);  // called on the marked entry
void FUN_1410c6370(void* entry);  // destroys one 0x18-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Handles the marked
// entry, then destroys the top 0x18-byte entry and pops it.
void FUN_140885d90(void* owner, EntryByteStack* stack)
{
    FUN_1410c65f0(stack->data + stack->markOffset);
    FUN_1410c6370(stack->data + (stack->top - 0x18));
    stack->top -= 0x18;
}
}   // namespace f4m_140885d90

// @f4 0x140885dc0
namespace f4m_140885dc0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorMovementRequest {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorMovementRequest::Exit  // src: modding community (Buffout 4 PDB)
    void FUN_140882880();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorMovementRequest>()->FUN_140882880();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorMovementRequest::Context) + 3) & ~3u;
    CombatBehaviorMovementRequest::Context* context = reinterpret_cast<CombatBehaviorMovementRequest::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_140885dc0

// @f4 0x140885e00
namespace f4m_140885e00 {
// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

void FUN_140885530(void* entry, uint32_t unk);  // destroys one 0x8-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top 0x8-byte entry and pops it.
void FUN_140885e00(void* owner, EntryByteStackTop* stack)
{
    FUN_140885530(stack->data + (stack->top - 0x8), 0);
    stack->top -= 0x8;
}
}   // namespace f4m_140885e00

// @f4 0x140885e30
namespace f4m_140885e30 {
struct ScrapStackEntry_140885e30
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_140885e30
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_140885e30* heap;
        ScrapStackEntry_140885e30 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_140885e30* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_140885e30& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_140885e30
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_140885e30 entries; // 010
};

__declspec(thread) extern ScrapStack_140885e30* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack_140885e30* stack, bool flag);
void FUN_1410c7be0(ScrapStack_140885e30* stack);
void FUN_1410c7e40(ScrapStack_140885e30* stack);

void FUN_140885e30(void* address)
{
    ScrapStack_140885e30* stack = DAT_146a8c8f0;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        FUN_1410c7fd0(stack, true);
        FUN_1410c7be0(stack);
    }
    else
    {
        FUN_1410c7e40(stack);
    }
}
}   // namespace f4m_140885e30

// @f4 0x140885ea0
namespace f4m_140885ea0 {
// src: reasoned name. An object with a pointer at +0x8.
struct KeyAt8 {
    char unk00[0x8];
    void* key;  // 8
};

// src: reasoned name (one instance of a comparison template). Whether the object's pointer at +0x8 is the one
// the handle holds.
bool FUN_140885ea0(const KeyAt8* object, void* const* key)
{
    return object->key == *key;
}
}   // namespace f4m_140885ea0

// @f4 0x140885eb0
namespace f4m_140885eb0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_140885eb0(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FUN_140885ea0(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace f4m_140885eb0

// @f4 0x140885f30
namespace f4m_140885f30 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

void FUN_1410c7fd0(ThreadState* state, bool flag);  // the first step
void FUN_1410c7be0(ThreadState* state);  // the second step

// src: reasoned name (one instance of a template). Runs both steps on this thread's state object, the first with
// the flag.
void FUN_140885f30(bool flag)
{
    ThreadState* state = DAT_146a8c8f0;
    FUN_1410c7fd0(state, flag);
    FUN_1410c7be0(state);
}
}   // namespace f4m_140885f30

// @f4 0x140885fb0
namespace f4m_140885fb0 {
extern int DAT_145a5c8f0;
extern unsigned char DAT_145a5c8e8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc51f0();

void* FUN_140885fb0()
{
    if ((DAT_145a5c8f0 & 1) == 0)
    {
        DAT_145a5c8f0 = DAT_145a5c8f0 | 1;
        FUN_141b41d40(DAT_145a5c8e8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc51f0);
    }
    return DAT_145a5c8e8;
}
}   // namespace f4m_140885fb0
