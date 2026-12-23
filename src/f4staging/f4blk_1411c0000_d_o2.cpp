// src/f4staging/f4blk_1411c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1411cd000
namespace f4m_1411cd000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd000(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd000

// @f4 0x1411cd060
namespace f4m_1411cd060 {
class CombatBehaviorFindCoverNode;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1410cb940(CombatBehaviorFindCoverNode* node);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

CombatBehaviorFindCoverNode* FUN_1411cd060(CombatBehaviorFindCoverNode* node, uint32_t flags)
{
    FUN_1410cb940(node);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
    }
    return node;
}
}   // namespace f4m_1411cd060

// @f4 0x1411cd0c0
namespace f4m_1411cd0c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd0c0(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd0c0

// @f4 0x1411cd120
namespace f4m_1411cd120 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd120(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd120

// @f4 0x1411cd180
namespace f4m_1411cd180 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd180(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd180

// @f4 0x1411cd1e0
namespace f4m_1411cd1e0 {
struct EffectController;
struct MemoryManager;

extern "C" {
    extern int32_t DAT_1438cce00;
    extern MemoryManager DAT_1438cc980;

    void FUN_1410cb940(EffectController*);
    void FUN_141b0f450(MemoryManager*, int32_t*);
    void FUN_141b0f2e0(MemoryManager*, void*, bool);
}

EffectController* FUN_1411cd1e0(EffectController* controller, unsigned flags)
{
    FUN_1410cb940(controller);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, controller, false);
    }
    return controller;
}
}   // namespace f4m_1411cd1e0

// @f4 0x1411cd240
namespace f4m_1411cd240 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd240(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd240

// @f4 0x1411cd2a0
namespace f4m_1411cd2a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd2a0(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd2a0

// @f4 0x1411cd300
namespace f4m_1411cd300 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd300(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd300

// @f4 0x1411cd360
namespace f4m_1411cd360 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd360(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd360

// @f4 0x1411cd3c0
namespace f4m_1411cd3c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd3c0(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd3c0

// @f4 0x1411cd420
namespace f4m_1411cd420 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd420(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd420

// @f4 0x1411cd480
namespace f4m_1411cd480 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd480(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd480

// @f4 0x1411cd4e0
namespace f4m_1411cd4e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd4e0(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd4e0

// @f4 0x1411cd540
namespace f4m_1411cd540 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd540(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd540

// @f4 0x1411cd5a0
namespace f4m_1411cd5a0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class CombatBehaviorCoverRushNode;

void FUN_1410cb940(CombatBehaviorCoverRushNode* object);

// Behavior tree node object for CombatBehaviorCoverRush.
class CombatBehaviorCoverRushNode
{
public:
    CombatBehaviorCoverRushNode* FUN_1411cd5a0(uint32_t flags);
};

// Deleting destructor: runs the destructor and frees the object when asked to.
CombatBehaviorCoverRushNode* CombatBehaviorCoverRushNode::FUN_1411cd5a0(uint32_t flags)
{
    FUN_1410cb940(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1411cd5a0

// @f4 0x1411cd600
namespace f4m_1411cd600 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd600(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd600

// @f4 0x1411cd660
namespace f4m_1411cd660 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd660(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd660

// @f4 0x1411cd6c0
namespace f4m_1411cd6c0 {
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::`scalar deleting destructor'
// src: PDB 1.10.155

extern void FUN_1410cb940(void* obj);
extern void FUN_141b0f450(unsigned char* buffer, unsigned int* state);
extern void FUN_141b0f2e0(unsigned char* buffer, void* obj, bool release);
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void* FUN_1411cd6c0(void* thisPtr, int flags)
{
    FUN_1410cb940(thisPtr);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_1411cd6c0

// @f4 0x1411cd720
namespace f4m_1411cd720 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cd720(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd720

// @f4 0x1411cd780
namespace f4m_1411cd780 {
struct MemoryManager;
struct ProcedureState;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1410cb940(ProcedureState* state);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

ProcedureState* FUN_1411cd780(ProcedureState* state, uint32_t flags)
{
    FUN_1410cb940(state);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, state, false);
    }
    return state;
}
}   // namespace f4m_1411cd780

// @f4 0x1411cd7e0
namespace f4m_1411cd7e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextCover;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void FUN_1410cb940(CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@MV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EBAMXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411cd7e0

// @f4 0x1411cd840
namespace f4m_1411cd840 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x1d8];
	NiRefObject* p1d8;
};
void FUN_1408638f0(Object* apThis);

Object* FUN_1411cd840(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1d8 = apThis->p1d8)
	{
		if (_InterlockedDecrement(&p1d8->m_uiRefCount) == 0)
			p1d8->DeleteThis();
	}
	FUN_1408638f0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411cd840

// @f4 0x1411cd8c0
namespace f4m_1411cd8c0 {
// Reference-counted object: the standard interface header { vfptr, refCount }.
struct RefObject {
    void** vfptr;   // 0x00
    int refCount;   // 0x08
};

// Owner of the reference-counted object at 0x1d8.
struct RefHolder {
    char pad0[0x1d8];
    RefObject* object;   // 0x1d8
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

typedef volatile long VolatileLong;

void FUN_1408638f0(void* self);
void FUN_141b0f450(void* lock, int* state);
void FUN_141b0f2e0(void* heap, void* block, unsigned int alignment);

// Releases the held object and the holder's own resources.
// src: reasoned name
void* RefHolder_DeleteThis(RefHolder* self, unsigned int flags)
{
    RefObject* object = self->object;
    if (object != 0 && _InterlockedDecrement((VolatileLong*)&object->refCount) == 0)
        ((void(__fastcall*)(RefObject*))object->vfptr[1])(object);
    FUN_1408638f0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1411cd8c0

// @f4 0x1411cd940
namespace f4m_1411cd940 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x1d8];
	NiRefObject* p1d8;
};
void FUN_1408638f0(Object* apThis);

Object* FUN_1411cd940(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1d8 = apThis->p1d8)
	{
		if (_InterlockedDecrement(&p1d8->m_uiRefCount) == 0)
			p1d8->DeleteThis();
	}
	FUN_1408638f0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411cd940

// @f4 0x1411cd9c0
namespace f4m_1411cd9c0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member80
{
	char data[0x8];
};

struct Object
{
	char pad00[0x80];
	Member80 k80;
};
void FUN_140863bd0(void* apThis);
void FUN_1411e36f0(Object* apThis);

Object* FUN_1411cd9c0(Object* apThis, unsigned int auiFlags)
{
	FUN_140863bd0(&apThis->k80);
	FUN_1411e36f0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411cd9c0

// @f4 0x1411cda30
namespace f4m_1411cda30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411cb820(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cda30(void* apArg1, int apArg2)
{
    FUN_1411cb820(apArg1, apArg2);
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
}   // namespace f4m_1411cda30

// @f4 0x1411cda90
namespace f4m_1411cda90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411cb890(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cda90(void* apArg1, int apArg2)
{
    FUN_1411cb890(apArg1, apArg2);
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
}   // namespace f4m_1411cda90

// @f4 0x1411cdaf0
namespace f4m_1411cdaf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411cb900(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cdaf0(void* apArg1, int apArg2)
{
    FUN_1411cb900(apArg1, apArg2);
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
}   // namespace f4m_1411cdaf0

// @f4 0x1411cdb50
namespace f4m_1411cdb50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411cb970(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cdb50(void* apArg1, int apArg2)
{
    FUN_1411cb970(apArg1, apArg2);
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
}   // namespace f4m_1411cdb50

// @f4 0x1411cdbb0
namespace f4m_1411cdbb0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x170];
	NiRefObject* p170;
};
void FUN_1411ed740(Object* apThis);

Object* FUN_1411cdbb0(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p170 = apThis->p170)
	{
		if (_InterlockedDecrement(&p170->m_uiRefCount) == 0)
			p170->DeleteThis();
	}
	FUN_1411ed740(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411cdbb0

// @f4 0x1411cdc30
namespace f4m_1411cdc30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411cbab0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cdc30(void* apArg1, int apArg2)
{
    FUN_1411cbab0(apArg1, apArg2);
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
}   // namespace f4m_1411cdc30

// @f4 0x1411cdc90
namespace f4m_1411cdc90 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

struct PooledEntry
{
    void* vtable;
};

void FUN_1411cbab0(PooledEntry* entry);

// Runs the entry's destructor and releases its memory when the delete flag is set.
PooledEntry* FUN_1411cdc90(PooledEntry* entry, unsigned int flags)
{
    FUN_1411cbab0(entry);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, entry, false);
    }
    return entry;
}
}   // namespace f4m_1411cdc90

// @f4 0x1411cdcf0
namespace f4m_1411cdcf0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cdcf0(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_1411cdcf0

// @f4 0x1411cdd80
namespace f4m_1411cdd80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411cbbf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cdd80(void* apArg1, int apArg2)
{
    FUN_1411cbbf0(apArg1, apArg2);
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
}   // namespace f4m_1411cdd80

// @f4 0x1411cdde0
namespace f4m_1411cdde0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411cbd00(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cdde0(void* apArg1, int apArg2)
{
    FUN_1411cbd00(apArg1, apArg2);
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
}   // namespace f4m_1411cdde0

// @f4 0x1411cde40
namespace f4m_1411cde40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411cbd00(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cde40(void* apArg1, int apArg2)
{
    FUN_1411cbd00(apArg1, apArg2);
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
}   // namespace f4m_1411cde40

// @f4 0x1411cdea0
namespace f4m_1411cdea0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* FUN_1411cdea0(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1411cdea0

// @f4 0x1411cdf10
namespace f4m_1411cdf10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cdf10(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_1411cdf10

// @f4 0x1411cdfa0
namespace f4m_1411cdfa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411cbd00(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411cdfa0(void* apArg1, int apArg2)
{
    FUN_1411cbd00(apArg1, apArg2);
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
}   // namespace f4m_1411cdfa0
