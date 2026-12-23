// src/f4staging/f4blk_140860000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x140868040
namespace f4m_140868040 {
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
CountedRefHolder* FUN_140868040(CountedRefHolder* holder, uint32_t flags)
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
}   // namespace f4m_140868040

// @f4 0x1408680b0
namespace f4m_1408680b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140846590(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408680b0(void* apArg1, int apArg2)
{
    FUN_140846590(apArg1, apArg2);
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
}   // namespace f4m_1408680b0

// @f4 0x140868110
namespace f4m_140868110 {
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
CountedRefHolder* FUN_140868110(CountedRefHolder* holder, uint32_t flags)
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
}   // namespace f4m_140868110

// @f4 0x140868180
namespace f4m_140868180 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140863590(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140868180(void* apArg1, int apArg2)
{
    FUN_140863590(apArg1, apArg2);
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
}   // namespace f4m_140868180

// @f4 0x1408681e0
namespace f4m_1408681e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1408633d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408681e0(void* apArg1, int apArg2)
{
    FUN_1408633d0(apArg1, apArg2);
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
}   // namespace f4m_1408681e0

// @f4 0x140868240
namespace f4m_140868240 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140863640(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140868240(void* apArg1, int apArg2)
{
    FUN_140863640(apArg1, apArg2);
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
}   // namespace f4m_140868240

// @f4 0x1408682a0
namespace f4m_1408682a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140863720(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408682a0(void* apArg1, int apArg2)
{
    FUN_140863720(apArg1, apArg2);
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
}   // namespace f4m_1408682a0

// @f4 0x140868300
namespace f4m_140868300 {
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
CountedRefHolder* FUN_140868300(CountedRefHolder* holder, uint32_t flags)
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
}   // namespace f4m_140868300

// @f4 0x140868370
namespace f4m_140868370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410c7810(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140868370(void* apArg1, int apArg2)
{
    FUN_1410c7810(apArg1, apArg2);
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
}   // namespace f4m_140868370

// @f4 0x1408683d0
namespace f4m_1408683d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408683d0(void* apArg1, int apArg2)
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
}   // namespace f4m_1408683d0

// @f4 0x140868430
namespace f4m_140868430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140868430(void* apArg1, int apArg2)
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
}   // namespace f4m_140868430

// @f4 0x140868490
namespace f4m_140868490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140863820(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140868490(void* apArg1, int apArg2)
{
    FUN_140863820(apArg1, apArg2);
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
}   // namespace f4m_140868490

// @f4 0x1408684f0
namespace f4m_1408684f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14108a530(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408684f0(void* apArg1, int apArg2)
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
}   // namespace f4m_1408684f0

// @f4 0x140868550
namespace f4m_140868550 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14108a530(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140868550(void* apArg1, int apArg2)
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
}   // namespace f4m_140868550

// @f4 0x1408685b0
namespace f4m_1408685b0 {
struct MemoryManager;
struct CombatObjectBase;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);
void FUN_14108a530(CombatObjectBase* object);

struct CombatObjectBase
{
    CombatObjectBase* FUN_1408685b0(uint32_t deleteFlags);
};

CombatObjectBase* CombatObjectBase::FUN_1408685b0(uint32_t deleteFlags)
{
    FUN_14108a530(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1408685b0

// @f4 0x140868610
namespace f4m_140868610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411d8ee0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140868610(void* apArg1, int apArg2)
{
    FUN_1411d8ee0(apArg1, apArg2);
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
}   // namespace f4m_140868610

// @f4 0x140868670
namespace f4m_140868670 {
class CombatBehaviorContextCloseMovement;
template <class T> class CombatBehaviorContext {
public:
    void Abort();
    void Fail();
};

// Partial layout: only the three fields needed by Abort are known here.
class CombatBehaviorThread {
public:
    enum State { Normal = 0, Failed = 1, Aborted = 2 };
    struct Flags {
        uint32_t bits;
        bool abortDuringUpdate() const { return (bits >> 3) & 1; }
        void clearAbort() { bits &= ~(1u << 3); }
    };
    State& state() { return *reinterpret_cast<State*>(reinterpret_cast<char*>(this) + 0x148); }
    Flags& flags() { return *reinterpret_cast<Flags*>(reinterpret_cast<char*>(this) + 0x150); }
    CombatBehaviorThread* parent() {
        return *reinterpret_cast<CombatBehaviorThread**>(reinterpret_cast<char*>(this) + 0x160);
    }
};

// Current behavior thread; no published name for this TLS variable.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 0x140868670
template <> void CombatBehaviorContext<CombatBehaviorContextCloseMovement>::Abort() {
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    if (thread->state() == CombatBehaviorThread::Aborted && thread->flags().abortDuringUpdate() && (!thread->parent() || thread->parent()->state() != CombatBehaviorThread::Aborted)) {
            thread->state() = CombatBehaviorThread::Normal;
            thread->flags().clearAbort();
        }
    Fail();
}
}   // namespace f4m_140868670

// @f4 0x1408686e0
namespace f4m_1408686e0 {
struct Ctx_1408686e0 {
    char pad[0x150];
    uint32_t flags;
};

struct Inner_1408686e0 {
    char pad[0x138];
    void* handle;
};

struct Obj_1408686e0 {
    char pad[8];
    Inner_1408686e0* inner;
};

extern __declspec(thread) Ctx_1408686e0* DAT_146a8c8f0;

void FUN_1410c7be0(Ctx_1408686e0* ctx);
void FUN_1410c7e40(Inner_1408686e0* inner);

void FUN_1408686e0(Obj_1408686e0* self)
{
    Inner_1408686e0* inner = self->inner;
    if (inner->handle == 0) {
        FUN_1410c7be0((Ctx_1408686e0*)DAT_146a8c8f0);
        return;
    }
    FUN_1410c7e40(inner);
    DAT_146a8c8f0->flags |= 1;
}
}   // namespace f4m_1408686e0

// @f4 0x140868750
namespace f4m_140868750 {
struct LookupSource
{
    void* unk000;   
    void* unk008;   
    void* unk010;   
    void* unk018;   
    void* unk020;   
    void* unk028;   
    void* unk030;   
    void* unk038;   
    void* unk040;   
    void* unk048;   
    void* unk050;   
    void* unk058;   
    void* unk060;   
    void* unk068;   
    void* unk070;   
    void* unk078;   
    void* unk080;   
    void* unk088;   
    void* unk090;   
    void* unk098;   
    void* unk0a0;   
    void* unk0a8;   
    void* unk0b0;   
    void* unk0b8;   
    void* unk0c0;   
    void* unk0c8;   
    void* unk0d0;   
    void* unk0d8;   
    void* unk0e0;   
    void* unk0e8;   
    void* unk0f0;   
    void* unk0f8;   
    void* unk100;   
    void* unk108;   
    void* unk110;   
    void* unk118;   
    uint32_t unk120;   
};

void FUN_140868670(void* element);

void FUN_140868750(void* unused, LookupSource* source)
{
    FUN_140868670(static_cast<char*>(source->unk000) + source->unk120);
}
}   // namespace f4m_140868750

// @f4 0x140868760
namespace f4m_140868760 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868760()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868760

// @f4 0x140868790
namespace f4m_140868790 {
void FUN_1408686e0(unsigned char* apData);

void FUN_140868790(void* apUnused, unsigned char** appBase)
{
	FUN_1408686e0(*appBase + *(unsigned int*)((unsigned char*)appBase + 0x120));
}
}   // namespace f4m_140868790

// @f4 0x1408687a0
namespace f4m_1408687a0 {
struct CombatController;
extern __declspec(thread) CombatController* DAT_146a8c8f0;

void FUN_1410c7be0(CombatController* controller);

struct CombatFallbackSelector
{
    void FUN_1408687a0();
};

void CombatFallbackSelector::FUN_1408687a0()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1408687a0

// @f4 0x1408687d0
namespace f4m_1408687d0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_1408687d0()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1408687d0

// @f4 0x140868800
namespace f4m_140868800 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868800()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868800

// @f4 0x140868830
namespace f4m_140868830 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868830()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868830

// @f4 0x140868860
namespace f4m_140868860 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868860()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868860

// @f4 0x140868890
namespace f4m_140868890 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868890()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868890

// @f4 0x1408688c0
namespace f4m_1408688c0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_1408688c0()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1408688c0

// @f4 0x1408688f0
namespace f4m_1408688f0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_1408688f0()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1408688f0

// @f4 0x140868920
namespace f4m_140868920 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868920()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868920

// @f4 0x140868950
namespace f4m_140868950 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868950()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868950

// @f4 0x140868980
namespace f4m_140868980 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868980()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868980

// @f4 0x1408689b0
namespace f4m_1408689b0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_1408689b0()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1408689b0

// @f4 0x1408689e0
namespace f4m_1408689e0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_1408689e0()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1408689e0

// @f4 0x140868a10
namespace f4m_140868a10 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868a10()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868a10

// @f4 0x140868a40
namespace f4m_140868a40 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868a40()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868a40

// @f4 0x140868a70
namespace f4m_140868a70 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868a70()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868a70

// @f4 0x140868aa0
namespace f4m_140868aa0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868aa0()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868aa0

// @f4 0x140868ad0
namespace f4m_140868ad0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868ad0()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868ad0

// @f4 0x140868b00
namespace f4m_140868b00 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868b00()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868b00

// @f4 0x140868b30
namespace f4m_140868b30 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140868b30()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140868b30

// @f4 0x140868b60
namespace f4m_140868b60 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* FUN_140868b60(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_140868b60

// @f4 0x140868b70
namespace f4m_140868b70 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* FUN_140868b70(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_140868b70

// @f4 0x140868b80
namespace f4m_140868b80 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* FUN_140868b80(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_140868b80

// @f4 0x140868b90
namespace f4m_140868b90 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* FUN_140868b90(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_140868b90

// @f4 0x140868ba0
namespace f4m_140868ba0 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* FUN_140868ba0(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_140868ba0

// @f4 0x140868bb0
namespace f4m_140868bb0 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* FUN_140868bb0(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_140868bb0

// @f4 0x140868bc0
namespace f4m_140868bc0 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* FUN_140868bc0(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_140868bc0

// @f4 0x140868bd0
namespace f4m_140868bd0 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* FUN_140868bd0(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_140868bd0

// @f4 0x140868be0
namespace f4m_140868be0 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* FUN_140868be0(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_140868be0

// @f4 0x140868bf0
namespace f4m_140868bf0 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* FUN_140868bf0(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_140868bf0

// @f4 0x140868c00
namespace f4m_140868c00 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* FUN_140868c00(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_140868c00

// @f4 0x140868c10
namespace f4m_140868c10 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* FUN_140868c10(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_140868c10

// @f4 0x140868c20
namespace f4m_140868c20 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* FUN_140868c20(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_140868c20

// @f4 0x140868c30
namespace f4m_140868c30 {
struct ArrayObject;

// The allocator that keeps a bounded array's first elements inside itself.  src: RTTI
template <unsigned int InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndStorage;

    union {
        ArrayObject* inlineEntries[InlineBytes / sizeof(ArrayObject*)];
        ArrayObject** heapEntries;
    };

    ArrayObject** Data()
    {
        return capacityAndStorage & 0x80000000u ? inlineEntries : heapEntries;
    }
};

// An array of element pointers whose small storage lives in the object itself.
struct InlineObjectArray {
    BSTSmallArrayHeapAllocator<24> storage;
    BSTArrayBase base;
};

// Appends a copy of the value, returning the index it landed at.
uint32_t FUN_140868c30(InlineObjectArray* self, ArrayObject* const& value)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > allocator(&self->storage);
    uint32_t index = self->base.AddUninitialized(allocator, self->storage.capacityAndStorage & 0x7fffffffu,
                                                 sizeof(value));
    if (index != UINT32_MAX)
        new (self->storage.Data() + index) ArrayObject*(value);
    return index;
}
}   // namespace f4m_140868c30

// @f4 0x140868cb0
namespace f4m_140868cb0 {
extern uint8_t DAT_142c5bf48;
uint32_t FUN_141b10d80(uint8_t *, uint8_t *, uint32_t, uint32_t);

uint32_t FUN_140868cb0(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint8_t *v2;
    struct { uint8_t **f0; uint8_t *f1; } m_s18;

    m_s18.f0 = (uint8_t **)(&DAT_142c5bf48);
    m_s18.f1 = self;
    v1 = FUN_141b10d80((uint8_t *)(self + 0x38),(uint8_t *)&m_s18.f0, *(uint32_t *)self & 0x7fffffff,0x18);
    if (v1 != 0xffffffff) {
        if ((*(uint32_t *)self & 0x80000000) != 0) {
            v2 = self + 8;
        }
        else {
            v2 = *(uint8_t **)(self + 8);
        }
        v2 = v2 + (uint64_t)v1 * 0x18;
        if (v2 != (uint8_t *)0x0) {
            *(uint64_t *)v2 = *(uint64_t *)a1;
            *(uint64_t *)(v2 + 8) = *(uint64_t *)(a1 + 8);
            *(uint64_t *)(v2 + 0x10) = *(uint64_t *)(a1 + 0x10);
        }
    }
    return v1;
}
}   // namespace f4m_140868cb0

// @f4 0x140868d40
namespace f4m_140868d40 {
// A BSTArray seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

// src: reasoned name. One 0x28-byte item of the array.
struct ArrayItem28 {
    char unk[0x28];
};

void FUN_140856ae0(HeapArrayParts* array, uint32_t index, uint32_t count, const ArrayItem28& value);  // constructs items

// src: reasoned name (BSTArray<T, A>::push_back, one instance of the template). Makes room for one 0x28-byte item
// through the allocator functor and copies the value in; returns its index, or -1.
uint32_t FUN_140868d40(HeapArrayParts* array, const ArrayItem28& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity, 0x28);
    if (index != 0xffffffff) {
        FUN_140856ae0(array, index, 1, value);
    }
    return index;
}
}   // namespace f4m_140868d40

// @f4 0x140868db0
namespace f4m_140868db0 {
uint64_t FUN_140855f20(uint64_t);
uint64_t FUN_140869810(uint64_t, uint64_t);

uint64_t FUN_140868db0(uint64_t arg1, uint64_t arg2, float arg3, float arg4)
{
    const uint64_t callResult1 = FUN_140855f20((arg1 + 16));
    *reinterpret_cast<float*>(callResult1) = arg3;
    *reinterpret_cast<float*>(callResult1 + 0x4) = arg4;
    FUN_140869810(arg1 + 0x68, callResult1);
    return callResult1;
}
}   // namespace f4m_140868db0
