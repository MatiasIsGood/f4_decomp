// src/f4staging/f4blk_1411a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1411a7050
namespace f4m_1411a7050 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411a7050(void* apArg1, int apArg2)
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
}   // namespace f4m_1411a7050

// @f4 0x1411a70b0
namespace f4m_1411a70b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearchInvestigateFromCover;

class GameSettingCollection;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

template <class T> class SettingT;

void FUN_1410cb940(CombatBehaviorTreeNodeObject1<CombatBehaviorSearchInvestigateFromCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorSearchInvestigateFromCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorSearchInvestigateFromCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorSearchInvestigateFromCover@@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAV?$SettingT@VGameSettingCollection@@@@@ZPEAV1@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorSearchInvestigateFromCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>* object, unsigned int flags)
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
}   // namespace f4m_1411a70b0

// @f4 0x1411a7110
namespace f4m_1411a7110 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411a7110(void* apArg1, int apArg2)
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
}   // namespace f4m_1411a7110

// @f4 0x1411a7170
namespace f4m_1411a7170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411a7170(void* apArg1, int apArg2)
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
}   // namespace f4m_1411a7170

// @f4 0x1411a71d0
namespace f4m_1411a71d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearchInvestigateDoor;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorSearchInvestigateDoor>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorSearchInvestigateDoor>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorSearchInvestigateDoor>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorSearchInvestigateDoor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorSearchInvestigateDoor>* object, unsigned int flags)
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
}   // namespace f4m_1411a71d0

// @f4 0x1411a7230
namespace f4m_1411a7230 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearchTakeCover;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorSearchTakeCover>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorSearchTakeCover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorSearchTakeCover>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorSearchTakeCover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorSearchTakeCover>* object, unsigned int flags)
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
}   // namespace f4m_1411a7230

// @f4 0x1411a7290
namespace f4m_1411a7290 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearch;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSearch@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>* object, unsigned int flags)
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
}   // namespace f4m_1411a7290

// @f4 0x1411a72f0
namespace f4m_1411a72f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearchCenter;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSearchCenter@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>* object, unsigned int flags)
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
}   // namespace f4m_1411a72f0

// @f4 0x1411a7350
namespace f4m_1411a7350 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearchInvestigateDoor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSearchInvestigateDoor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>* object, unsigned int flags)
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
}   // namespace f4m_1411a7350

// @f4 0x1411a73b0
namespace f4m_1411a73b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearchInvestigateFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSearchInvestigateFromCover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>* object, unsigned int flags)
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
}   // namespace f4m_1411a73b0

// @f4 0x1411a7410
namespace f4m_1411a7410 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearchLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSearchLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>* object, unsigned int flags)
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
}   // namespace f4m_1411a7410

// @f4 0x1411a7470
namespace f4m_1411a7470 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411a7470(void* apArg1, int apArg2)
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
}   // namespace f4m_1411a7470

// @f4 0x1411a74d0
namespace f4m_1411a74d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411a74d0(void* apArg1, int apArg2)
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
}   // namespace f4m_1411a74d0

// @f4 0x1411a7530
namespace f4m_1411a7530 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextSearch;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeNodeUpdateFunction;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void FUN_1410cb940(CombatBehaviorTreeNodeUpdateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()>, OpNot>>>* object);  // CombatBehaviorTreeNodeUpdateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeUpdateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeNodeUpdateFunction@V?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextSearch@@P81@EAA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeUpdateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()>, OpNot>>>* object, unsigned int flags)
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
}   // namespace f4m_1411a7530

// @f4 0x1411a7590
namespace f4m_1411a7590 {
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

Object* FUN_1411a7590(Object* apThis, unsigned int auiFlags)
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
}   // namespace f4m_1411a7590

// @f4 0x1411a7610
namespace f4m_1411a7610 {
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

Object* FUN_1411a7610(Object* apThis, unsigned int auiFlags)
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
}   // namespace f4m_1411a7610

// @f4 0x1411a7690
namespace f4m_1411a7690 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member1d0
{
	char data[0x8];
};

struct Object
{
	char pad00[0x1d0];
	Member1d0 k1d0;
};
void FUN_1411a51a0(void* apThis);
void FUN_1408638f0(Object* apThis);

Object* FUN_1411a7690(Object* apThis, unsigned int auiFlags)
{
	FUN_1411a51a0(&apThis->k1d0);
	FUN_1408638f0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411a7690

// @f4 0x1411a7700
namespace f4m_1411a7700 {
// The sub-object destroyed before the owning object.  src: reasoned name
struct OwnedPart {
    char data[0x100];
};

// An engine object with an owned part at +0x1d0.  src: reasoned name
struct Composite {
    char pad00[0x1d0];  // +0x000
    OwnedPart part;     // +0x1d0
};

extern "C" void FUN_1411a51a0(OwnedPart* part);
extern "C" void FUN_1408638f0(Composite* self);
extern "C" void FUN_141b0f450(MemoryManager* manager, int* state);
extern "C" MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

// Destroys the owned part and the object, then returns the block to the
// engine heap when the low flag bit is set.  src: reasoned name
extern "C" void* FUN_1411a7700(Composite* self, unsigned int flags)
{
    FUN_1411a51a0(&self->part);
    FUN_1408638f0(self);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }
    return self;
}
}   // namespace f4m_1411a7700

// @f4 0x1411a7770
namespace f4m_1411a7770 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member1d0
{
	char data[0x8];
};

struct Object
{
	char pad00[0x1d0];
	Member1d0 k1d0;
};
void FUN_1411a5250(void* apThis);
void FUN_1408638f0(Object* apThis);

Object* FUN_1411a7770(Object* apThis, unsigned int auiFlags)
{
	FUN_1411a5250(&apThis->k1d0);
	FUN_1408638f0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411a7770

// @f4 0x1411a77e0
namespace f4m_1411a77e0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member1d0
{
	char data[0x8];
};

struct Object
{
	char pad00[0x1d0];
	Member1d0 k1d0;
};
void FUN_1411a5250(void* apThis);
void FUN_1408638f0(Object* apThis);

Object* FUN_1411a77e0(Object* apThis, unsigned int auiFlags)
{
	FUN_1411a5250(&apThis->k1d0);
	FUN_1408638f0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411a77e0

// @f4 0x1411a7850
namespace f4m_1411a7850 {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* manager, int* state);

// Tears down the search tunnel's own members.  src: reasoned name
extern "C" void FUN_1408638f0(void* self);

// A reference-counted engine object.  src: reasoned name
struct Reference
{
    virtual ~Reference();
    virtual void Release();
    long m_lRefCount;   // 0x08
};

// The navmesh search tunnel object.  src: RTTI
// (?$CombatNavmeshSearchTunnel@VCombatPathingGoalPolicyInvestigateLocation@@VCombatPathingSearchPolicyStandard@@)
struct Tunnel
{
    uint8_t m_auGap000[0x1d8];
    Reference* m_pRef;   // 0x1d8
};

// src: reasoned name — destroys the tunnel and frees it when requested.
void* FUN_1411a7850(Tunnel* self, unsigned int flags)
{
    Reference* ref = self->m_pRef;
    if (ref != NULL)
    {
        long count = _InterlockedDecrement(&ref->m_lRefCount);
        if (count == 0)
            ref->Release();
    }

    FUN_1408638f0(self);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(self, false);
    }

    return self;
}
}   // namespace f4m_1411a7850

// @f4 0x1411a78d0
namespace f4m_1411a78d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member1d0
{
	char data[0x8];
};

struct Object
{
	char pad00[0x1d0];
	Member1d0 k1d0;
};
void FUN_1411a51a0(void* apThis);
void FUN_1408638f0(Object* apThis);

Object* FUN_1411a78d0(Object* apThis, unsigned int auiFlags)
{
	FUN_1411a51a0(&apThis->k1d0);
	FUN_1408638f0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411a78d0

// @f4 0x1411a7940
namespace f4m_1411a7940 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member1d0
{
	char data[0x8];
};

struct Object
{
	char pad00[0x1d0];
	Member1d0 k1d0;
};
void FUN_1411a5250(void* apThis);
void FUN_1408638f0(Object* apThis);

Object* FUN_1411a7940(Object* apThis, unsigned int auiFlags)
{
	FUN_1411a5250(&apThis->k1d0);
	FUN_1408638f0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411a7940

// @f4 0x1411a79b0
namespace f4m_1411a79b0 {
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

Object* FUN_1411a79b0(Object* apThis, unsigned int auiFlags)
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
}   // namespace f4m_1411a79b0

// @f4 0x1411a7a20
namespace f4m_1411a7a20 {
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

Object* FUN_1411a7a20(Object* apThis, unsigned int auiFlags)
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
}   // namespace f4m_1411a7a20

// @f4 0x1411a7a90
namespace f4m_1411a7a90 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

struct PathSearch {
    uint8_t searchState[0x70];
    void* nodes;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};
struct CombatPathBuilder {
    uint8_t builderState[0x80];
};

struct CombatPathBuilderWithSearch : CombatPathBuilder {
    PathSearch search;

    CombatPathBuilderWithSearch* FUN_1411a7a90(uint32_t flags);
};

void FUN_140863bd0(PathSearch* search);
void FUN_1411e36f0(CombatPathBuilder* builder);

CombatPathBuilderWithSearch* CombatPathBuilderWithSearch::FUN_1411a7a90(uint32_t flags)
{
    FUN_140863bd0(&search);
    FUN_1411e36f0(this);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1411a7a90

// @f4 0x1411a7b00
namespace f4m_1411a7b00 {
struct MemoryManager;
struct Object;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1411a4960(Object* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeObject(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

Object* FUN_1411a7b00(Object* object, uint32_t deletionFlags)
{
    FUN_1411a4960(object);
    if (deletionFlags & 1)
        FreeObject(object);
    return object;
}
}   // namespace f4m_1411a7b00

// @f4 0x1411a7b60
namespace f4m_1411a7b60 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d76028[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* path);
void FUN_1411a51a0(void* request);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d76028;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1411a51a0(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862cd0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1411a7b60

// @f4 0x1411a7c00
namespace f4m_1411a7c00 {
// src: RTTI (class keys of the CombatPathT instantiation)
class CombatCoveredPath;
template <class Path> class CombatSharedPathT;
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathRequestGeneric;
class CombatPathDestinationNone;

class RefCountedPathData
{
public:
    virtual ~RefCountedPathData();

    long refCount;  // 08
};

struct PathTail
{
    uint64_t unk00;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);
void FUN_1411d9840(void* path);
void FUN_1411a5250(PathTail* tail);
void FUN_140862cd0(void* path);

template <class SharedPath, class Request, class Destination>
class CombatPathT
{
public:
    virtual ~CombatPathT()
    {
        if (state >= 1 && state <= 4) {
            FUN_1411d9840(this);
        }
        FUN_1411a5250(&tail);
        RefCountedPathData* data = pathData;
        if (data && _InterlockedDecrement(&data->refCount) == 0) {
            delete data;
        }
        FUN_140862cd0(this);
    }

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    uint32_t unk08;                  // 08
    uint32_t unk0C;                  // 0C
    uint32_t unk10;                  // 10
    uint32_t state;                  // 14
    uint64_t unk18;                  // 18
    uint64_t unk20;                  // 20
    uint64_t unk28;                  // 28
    uint64_t unk30;                  // 30
    uint64_t unk38;                  // 38
    uint64_t unk40;                  // 40
    uint64_t unk48;                  // 48
    uint64_t unk50;                  // 50
    uint64_t unk58;                  // 58
    uint64_t unk60;                  // 60
    uint64_t unk68;                  // 68
    uint64_t unk70;                  // 70
    uint64_t unk78;                  // 78
    uint64_t unk80;                  // 80
    uint64_t unk88;                  // 88
    uint64_t unk90;                  // 90
    uint64_t unk98;                  // 98
    uint64_t unkA0;                  // A0
    uint64_t unkA8;                  // A8
    uint64_t unkB0;                  // B0
    uint64_t unkB8;                  // B8
    uint64_t unkC0;                  // C0
    uint64_t unkC8;                  // C8
    RefCountedPathData* pathData;    // D0
    PathTail tail;                   // D8
};

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                           CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>,
                           CombatPathDestinationNone>;
}   // namespace f4m_1411a7c00

// @f4 0x1411a7ca0
namespace f4m_1411a7ca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411a4a90(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411a7ca0(void* apArg1, int apArg2)
{
    FUN_1411a4a90(apArg1, apArg2);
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
}   // namespace f4m_1411a7ca0

// @f4 0x1411a7d00
namespace f4m_1411a7d00 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d75f28[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* path);
void FUN_1411a51a0(void* request);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d75f28;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1411a51a0(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1411a7d00

// @f4 0x1411a7da0
namespace f4m_1411a7da0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicySearchWander_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearchWander@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d763c8[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicySearchWander_SearchPolicyStandard_DestinationNone* path);
void FUN_1411a5250(void* request);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicySearchWander_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicySearchWander_SearchPolicyStandard_DestinationNone* CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicySearchWander_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicySearchWander_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d763c8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1411a5250(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1411a7da0

// @f4 0x1411a7e40
namespace f4m_1411a7e40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411a4bc0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411a7e40(void* apArg1, int apArg2)
{
    FUN_1411a4bc0(apArg1, apArg2);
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
}   // namespace f4m_1411a7e40

// @f4 0x1411a7ea0
namespace f4m_1411a7ea0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d75e28[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* path);
void FUN_1411a51a0(void* request);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* CombatPathT_CoveredPath_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d75e28;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1411a51a0(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1411a7ea0

// @f4 0x1411a7f40
namespace f4m_1411a7f40 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicySearchWander_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearchWander@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d762c8[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestGeneric_GoalPolicySearchWander_SearchPolicyStandard_DestinationNone* path);
void FUN_1411a5250(void* request);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestGeneric_GoalPolicySearchWander_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicySearchWander_SearchPolicyStandard_DestinationNone* CombatPathT_CoveredPath_RequestGeneric_GoalPolicySearchWander_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicySearchWander_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d762c8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1411a5250(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1411a7f40

// @f4 0x1411a7fe0
namespace f4m_1411a7fe0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411a4cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411a7fe0(void* apArg1, int apArg2)
{
    FUN_1411a4cf0(apArg1, apArg2);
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
}   // namespace f4m_1411a7fe0
