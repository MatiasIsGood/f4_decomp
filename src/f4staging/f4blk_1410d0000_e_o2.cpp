// src/f4staging/f4blk_1410d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1410de010
namespace f4m_1410de010 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipSpell;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorEquipSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>* object, unsigned int flags)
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
}   // namespace f4m_1410de010

// @f4 0x1410de070
namespace f4m_1410de070 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPause;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorPause>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorPause>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorPause>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorPause@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorPause>* object, unsigned int flags)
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
}   // namespace f4m_1410de070

// @f4 0x1410de0d0
namespace f4m_1410de0d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ValueChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorChildSelector@VValueChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>* object, unsigned int flags)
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
}   // namespace f4m_1410de0d0

// @f4 0x1410de130
namespace f4m_1410de130 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorDynamicConditionalNode;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorDynamicConditionalNode@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>* object, unsigned int flags)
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
}   // namespace f4m_1410de130

// @f4 0x1410de190
namespace f4m_1410de190 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEquipObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>* object, unsigned int flags)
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
}   // namespace f4m_1410de190

// @f4 0x1410de1f0
namespace f4m_1410de1f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipRangedWeapon;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEquipRangedWeapon@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>* object, unsigned int flags)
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
}   // namespace f4m_1410de1f0

// @f4 0x1410de250
namespace f4m_1410de250 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEquipSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>* object, unsigned int flags)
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
}   // namespace f4m_1410de250

// @f4 0x1410de2b0
namespace f4m_1410de2b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPause;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorPause@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>* object, unsigned int flags)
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
}   // namespace f4m_1410de2b0

// @f4 0x1410de310
namespace f4m_1410de310 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSpawnParallel;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSpawnParallel@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>* object, unsigned int flags)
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
}   // namespace f4m_1410de310

// @f4 0x1410de370
namespace f4m_1410de370 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

enum COMBAT_WEAPON_TYPE : int;

class CombatBehaviorEquipContext;

class CombatInventoryItem;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

template <class T> class NiPointer;

void FUN_1410cb940(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A?AW4COMBAT_WEAPON_TYPE@@PEBVCombatInventoryItem@@@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>>>* object, unsigned int flags)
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
}   // namespace f4m_1410de370

// @f4 0x1410de3d0
namespace f4m_1410de3d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1410de3d0(void* apArg1, int apArg2)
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
}   // namespace f4m_1410de3d0

// @f4 0x1410de430
namespace f4m_1410de430 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipContext;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void FUN_1410cb940(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EAA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>* object, unsigned int flags)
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
}   // namespace f4m_1410de430

// @f4 0x1410de490
namespace f4m_1410de490 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

enum COMBAT_WEAPON_TYPE : int;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void FUN_1410cb940(CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IW4COMBAT_WEAPON_TYPE@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>* object, unsigned int flags)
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
}   // namespace f4m_1410de490

// @f4 0x1410de4f0
namespace f4m_1410de4f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1410de4f0(void* apArg1, int apArg2)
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
}   // namespace f4m_1410de4f0

// @f4 0x1410de550
namespace f4m_1410de550 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410c4a30(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1410de550(void* apArg1, int apArg2)
{
    FUN_1410c4a30(apArg1, apArg2);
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
}   // namespace f4m_1410de550

// @f4 0x1410de5b0
namespace f4m_1410de5b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410ddc00(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1410de5b0(void* apArg1, int apArg2)
{
    FUN_1410ddc00(apArg1, apArg2);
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
}   // namespace f4m_1410de5b0

// @f4 0x1410de610
namespace f4m_1410de610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410c4150(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1410de610(void* apArg1, int apArg2)
{
    FUN_1410c4150(apArg1, apArg2);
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
}   // namespace f4m_1410de610

// @f4 0x1410de670
namespace f4m_1410de670 {
class CombatBehaviorEquipContext;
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

// src: PC_PDB_2019 0x1410de670
template <> void CombatBehaviorContext<CombatBehaviorEquipContext>::Abort() {
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    if (thread->state() == CombatBehaviorThread::Aborted && thread->flags().abortDuringUpdate() && (!thread->parent() || thread->parent()->state() != CombatBehaviorThread::Aborted)) {
            thread->state() = CombatBehaviorThread::Normal;
            thread->flags().clearAbort();
        }
    Fail();
}
}   // namespace f4m_1410de670

// @f4 0x1410de6e0
namespace f4m_1410de6e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410de6e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410de670(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410de6e0 {
    void FUN_1410de6e0(BehaviorThread1410de6e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410de6e0::FUN_1410de6e0(BehaviorThread1410de6e0* thread)
{
    FUN_1410de670(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410de6e0

// @f4 0x1410de6f0
namespace f4m_1410de6f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ValueChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410de6f0

// @f4 0x1410de720
namespace f4m_1410de720 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410de720 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c4c10(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410de720 {
    void FUN_1410de720(BehaviorThread1410de720* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410de720::FUN_1410de720(BehaviorThread1410de720* thread)
{
    FUN_1410c4c10(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410de720

// @f4 0x1410de730
namespace f4m_1410de730 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410de730

// @f4 0x1410de760
namespace f4m_1410de760 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipRangedWeapon;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410de760

// @f4 0x1410de790
namespace f4m_1410de790 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410de790

// @f4 0x1410de7c0
namespace f4m_1410de7c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPause;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410de7c0

// @f4 0x1410de7f0
namespace f4m_1410de7f0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410de7f0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c4520(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410de7f0 {
    void FUN_1410de7f0(BehaviorThread1410de7f0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410de7f0::FUN_1410de7f0(BehaviorThread1410de7f0* thread)
{
    FUN_1410c4520(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410de7f0

// @f4 0x1410de800
namespace f4m_1410de800 {
struct Obj {
    char m_pad_0[0x18];
    char m_arr[1];
};

extern "C" void FUN_142936d38(void*, int, int);
void FUN_1410de800(Obj* self, int a) { FUN_142936d38(self->m_arr, 0, a); }
}   // namespace f4m_1410de800

// @f4 0x1410de810
namespace f4m_1410de810 {
// Does nothing (an empty override or callback).
void FUN_1410de810()
{
}
}   // namespace f4m_1410de810

// @f4 0x1410de820
namespace f4m_1410de820 {
// Per-thread context whose name table lives at +0x138.
struct ThreadContext1410de820 {
    uint8_t unknown000[0x138];
    void* nameTable;
};

extern __declspec(thread) ThreadContext1410de820* DAT_146a8c8f0; // current thread's context

int FUN_1410c3e10(const char* name, void* table, int length);
void FUN_1410c7c40(ThreadContext1410de820* context, int index);
void FUN_1410c7fd0(ThreadContext1410de820* context, bool flag);
void FUN_1410c7be0(ThreadContext1410de820* context);

// Looks up the name (skipping its one-character prefix) in the current context's table and selects it; an unknown
// name falls back to the default entry.
void FUN_1410de820(const char* prefixedName)
{
    void* table = DAT_146a8c8f0->nameTable;
    int index = FUN_1410c3e10(prefixedName + 1, table, -1);
    if (index != -1) {
        FUN_1410c7c40(DAT_146a8c8f0, index);
        return;
    }
    FUN_1410c7fd0(DAT_146a8c8f0, true);
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410de820

// @f4 0x1410de890
namespace f4m_1410de890 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t DAT_146a8c8f0;
void FUN_1410c7be0(int64_t a1);
void FUN_1410c7c40(int64_t a1,uint32_t a2);

void FUN_1410de890(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;
  
  l1 = *(int64_t *) ((int64_t)&DAT_146a8c8f0);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    FUN_1410c7c40(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  FUN_1410c7be0(a2);
  return;
}
}   // namespace f4m_1410de890

// @f4 0x1410dead0
namespace f4m_1410dead0 {
class CombatBehaviorSpawnParallel;
class CombatBehaviorStack;
void FUN_1410dead0(uint8_t *self,uint8_t *a1);
class CombatBehaviorSpawnParallel {
public:
    void Enter();
};
class CombatBehaviorStack {
public:
    void CheckBuffer(unsigned int);
};

uint64_t FUN_1410c0b70();

uint8_t FUN_141b10d00(uint8_t *);
uint8_t FUN_141b10fd0(uint8_t *);

void FUN_1410dead0(uint8_t *self,uint8_t *a1)
{
    int v1;
    uint32_t v2;
    struct { uint32_t v; } w_v3;
    uint64_t v4;
    uint32_t v5;
    uint8_t *this_00;

    v1 = *(int *)(a1 + 0xc);
    ((CombatBehaviorStack *)((uint8_t *)a1))->CheckBuffer(v1 + 0x28U);
    v2 = *(uint32_t *)(a1 + 0xc);
    *(uint32_t *)(a1 + 0xc) = v1 + 0x28U;
    this_00 = (uint8_t *)((uint64_t)v2 + *(int64_t *)a1);
    if (this_00 != (uint8_t *)0x0) {
        w_v3.v = *(uint32_t *)(self + 0x30);
        v4 = FUN_1410c0b70();
        v5 = (*(uint32_t (**)(uint64_t))(self + 0x28))(v4);
        FUN_141b10fd0(this_00);
        FUN_141b10d00((uint8_t *)(this_00 + 0x10));
        *(uint32_t *)(this_00 + 0x18) = w_v3.v;
        *(uint32_t *)(this_00 + 0x20) = v5;
    }
    ((CombatBehaviorSpawnParallel *)((uint8_t *)((uint64_t)*(uint32_t *)(a1 + 0x120) + *(int64_t *)a1)))->Enter();
    return;
}
}   // namespace f4m_1410dead0

// @f4 0x1410deb50
namespace f4m_1410deb50 {
// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;     // 0x00
    unsigned int uiBufferSize;  // 0x08
    unsigned int uiSize;        // 0x0c
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x110];                 // 0x010 - stack frame array
    unsigned int uiStackPosition;       // 0x120
    char pad124[0x14];                  // 0x124
    void* pCurrentNode;                 // 0x138
};

// The current combat behavior thread.  // src: PDB 1.10.155
extern __declspec(thread) struct CombatBehaviorThread* DAT_146a8c8f0;

// CheckBuffer (src: PDB 1.10.155)
extern "C" void __fastcall FUN_14086c050(CombatBehaviorStack* stack, unsigned int newSize);

// IndexChildSelector::SelectChild (src: PDB 1.10.155)
extern "C" int __fastcall FUN_1410c3e10(void* selector, void* currentNode, unsigned int index);

// CombatBehaviorThread::SetFailed (src: PDB 1.10.155)
extern "C" void __fastcall FUN_1410c7fd0(CombatBehaviorThread* thread, bool failed);

// CombatBehaviorThread::Ascend (src: PDB 1.10.155)
extern "C" void __fastcall FUN_1410c7be0(CombatBehaviorThread* thread);

// CombatBehaviorThread::Descend (src: PDB 1.10.155)
extern "C" void __fastcall FUN_1410c7c40(CombatBehaviorThread* thread, int childIndex);

// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector> >::Enter
// src: PDB 1.10.155 - RTTI virtual slot 2
void __fastcall FUN_1410deb50(void* /*this*/, CombatBehaviorThread* apThread)
{
    unsigned int newSize = apThread->Stack.uiSize + 4;
    FUN_14086c050(&apThread->Stack, newSize);
    apThread->Stack.uiSize = newSize;

    const unsigned int& stackPosition = apThread->uiStackPosition;
    unsigned __int64 stackAddress = (unsigned __int64)apThread->Stack.pBuffer + stackPosition;
    CombatBehaviorThread* nodeThread = DAT_146a8c8f0;
    void* currentNode = nodeThread->pCurrentNode;
    unsigned int childIndex = FUN_1410c3e10((void*)(stackAddress + 1), currentNode, 0xFFFFFFFFu);

    if (childIndex != -1)
    {
        FUN_1410c7c40(DAT_146a8c8f0, childIndex);
    }
    else
    {
        FUN_1410c7fd0(DAT_146a8c8f0, true);
        FUN_1410c7be0(DAT_146a8c8f0);
    }
}
}   // namespace f4m_1410deb50

// @f4 0x1410debe0
namespace f4m_1410debe0 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

void FUN_14086c050(Arg1*, unsigned int);
void FUN_1410c4a00(unsigned __int64, float);
void FUN_1410c4a90(unsigned __int64);

void FUN_1410debe0(void*, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 0x10;
	FUN_14086c050(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	FUN_1410c4a00(v2, 0.0f);
	}
	FUN_1410c4a90((unsigned __int64)apArg1->u120 + apArg1->u0);
}
}   // namespace f4m_1410debe0

// @f4 0x1410dec70
namespace f4m_1410dec70 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120;
// both volatile: the size is stored before the frame offset is read)
struct GrowStack4 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    volatile uint32_t size;    // 0C
    uint8_t unk10[0x110];
    volatile uint32_t frame;   // 120
};

void FUN_14086c050(GrowStack4* stack, uint32_t size);   // makes room for the new size
void FUN_1411067c0(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs FUN_1411067c0 on the current
// frame.
void FUN_1410dec70(void* owner, GrowStack4* stack)
{
    uint32_t size = stack->size + 4;
    FUN_14086c050(stack, size);
    stack->size = size;
    FUN_1411067c0(stack->data + stack->frame);
}
}   // namespace f4m_1410dec70

// @f4 0x1410decb0
namespace f4m_1410decb0 {
// The growing byte buffer.  src: reasoned name
struct ByteBuffer {
    void* data;          // +0x00
    char pad08[0x04];
    uint32_t size;       // +0x0c
    char pad10[0x110];
    uint32_t offset;     // +0x120
};

extern "C" void FUN_14086c050(ByteBuffer* self, uint32_t size);
extern "C" void FUN_1411067d0(void* cursor);

// Appends the four reserved bytes and moves the cursor past them.
void FUN_1410decb0(void* unused, ByteBuffer* self)
{
    uint32_t& current = self->size;
    uint32_t size = current + 4;

    FUN_14086c050(self, size);
    current = size;

    FUN_1411067d0((char*)self->data + self->offset);
}
}   // namespace f4m_1410decb0

// @f4 0x1410decf0
namespace f4m_1410decf0 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120;
// both volatile: the size is stored before the frame offset is read)
struct GrowStack4 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    volatile uint32_t size;    // 0C
    uint8_t unk10[0x110];
    volatile uint32_t frame;   // 120
};

void FUN_14086c050(GrowStack4* stack, uint32_t size);   // makes room for the new size
void FUN_1410c50f0(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs FUN_1410c50f0 on the current
// frame.
void FUN_1410decf0(void* owner, GrowStack4* stack)
{
    uint32_t size = stack->size + 4;
    FUN_14086c050(stack, size);
    stack->size = size;
    FUN_1410c50f0(stack->data + stack->frame);
}
}   // namespace f4m_1410decf0

// @f4 0x1410ded30
namespace f4m_1410ded30 {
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

// The context CombatBehaviorEquipContext behaviors run in.  src: RTTI
class CombatBehaviorEquipContext {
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorEquipContext* context = object.Get<CombatBehaviorEquipContext>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_1410ded30

// @f4 0x1410dedc0
namespace f4m_1410dedc0 {
class CombatBehaviorContextBase;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;
template <class T> class CombatStaticBlackboardMemberArray;

class CombatBehaviorEquipContext
{
public:
    ~CombatBehaviorEquipContext();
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
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 0x18;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x128 - 0x10];
    ObjectPtr ContextPtr;               // 0x128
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

// src: PC_PDB_2019 0x1410dedc0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorEquipContext>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace f4m_1410dedc0

// @f4 0x1410dee40
namespace f4m_1410dee40 {
// The child block a combat behavior tree node adjusts: element pointer,
// capacity and the signed child count at +0x0C.
struct CombatBehaviorNodeChildBlock
{
    void* children;
    uint32_t capacity;
    int32_t childCount;
};

// Virtual slot 3 of the node object base.  src: RTTI
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void FUN_1410dee40(CombatBehaviorNodeChildBlock* block);
};

// Shrinks the child count of the block it is given by four.
void CombatBehaviorTreeNodeObjectBase::FUN_1410dee40(CombatBehaviorNodeChildBlock* block)
{
    block->childCount -= 4;
}
}   // namespace f4m_1410dee40

// @f4 0x1410dee50
namespace f4m_1410dee50 {
extern "C" {
    void FUN_1410c4a30(void* param);
}

struct TargetObject {
    void* vtable;
    uint32_t unk_field_1;
    uint32_t unk_field_0x0c;
};

void FUN_1410dee50(TargetObject* self, TargetObject* param) {
    uint32_t val = param->unk_field_0x0c;
    val -= 0x10;
    
    void* base = param->vtable;
    void* target_ptr = (uint8_t*)base + val;
    
    FUN_1410c4a30(target_ptr);
    
    param->unk_field_0x0c -= 0x10;
}
}   // namespace f4m_1410dee50

// @f4 0x1410dee80
namespace f4m_1410dee80 {
// Slot 3 of a behavior tree node's virtual table (RTTI): decreases the
// signed 32-bit value at +0x0C of the node it is given by 4.
void FUN_1410dee80(void* behavior, void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1410dee80

// @f4 0x1410dee90
namespace f4m_1410dee90 {
// Virtual function slot 3 of CombatBehaviorTreeNodeObjectBase (RTTI):
// decrements the signed child counter at +0x0C of the node it is given by 4.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void FUN_1410dee90(void* node);
};

void CombatBehaviorTreeNodeObjectBase::FUN_1410dee90(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1410dee90

// @f4 0x1410deea0
namespace f4m_1410deea0 {
class CombatBehaviorEquipSpell;

// Node state block the node object operates on.
struct CombatBehaviorNodeState {
    int32_t unk00;
    int32_t unk04;
    int32_t unk08;
    int32_t unk0C;
};

// src: RTTI vftable ?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEquipSpell
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void FUN_1410deea0(CombatBehaviorNodeState* state);
};

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>;

// Virtual slot 3: drop the pending count at 0x0C by four.
template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::FUN_1410deea0(CombatBehaviorNodeState* state) {
    state->unk0C -= 4;
}
}   // namespace f4m_1410deea0

// @f4 0x1410deeb0
namespace f4m_1410deeb0 {
// Virtual function slot 3 of CombatBehaviorTreeNodeObjectBase (RTTI):
// subtracts 4 from the signed count at +0x0C of the node it is given.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void FUN_1410deeb0(void* node);
};

void CombatBehaviorTreeNodeObjectBase::FUN_1410deeb0(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1410deeb0

// @f4 0x1410deec0
namespace f4m_1410deec0 {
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
class CombatBehaviorSpawnParallel {
public:
    // The data it keeps on the behavior stack (40 bytes).  src: reasoned
    struct Context {
        // CombatBehaviorParallel::~CombatBehaviorParallel  // src: modding community (Buffout 4 PDB)
        void FUN_1410c4150();

        uint8_t pad00[0x28];
    };
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::Exit(CombatBehaviorThread* thread)
{
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorSpawnParallel::Context) + 3) & ~3u;
    CombatBehaviorSpawnParallel::Context* context = reinterpret_cast<CombatBehaviorSpawnParallel::Context*>(stack.buffer + (stack.size - popped));
    context->FUN_1410c4150();
    stack.size -= popped;
}
}   // namespace f4m_1410deec0

// @f4 0x1410deef0
namespace f4m_1410deef0 {
struct ScrapStackEntry_1410deef0
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1410deef0
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1410deef0* heap;
        ScrapStackEntry_1410deef0 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1410deef0* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1410deef0& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_1410deef0
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1410deef0 entries; // 010
};

__declspec(thread) extern ScrapStack_1410deef0* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack_1410deef0* stack, bool flag);
void FUN_1410c7be0(ScrapStack_1410deef0* stack);
void FUN_1410c7e40(ScrapStack_1410deef0* stack);

void FUN_1410deef0(void* address)
{
    ScrapStack_1410deef0* stack = DAT_146a8c8f0;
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
}   // namespace f4m_1410deef0

// @f4 0x1410def70
namespace f4m_1410def70 {
class CombatBehaviorThread;
struct ThreadArray
{
    unsigned int capacity : 31;             // 0x00
    unsigned int isLocal : 1;
    uint32_t unk04;
    union                                   // 0x08
    {
        CombatBehaviorThread* const* heapEntries;
        CombatBehaviorThread* localEntries[4];
    };
    unsigned int count;                     // 0x28

    __forceinline int Find(const CombatBehaviorThread* thread) const
    {
        int found = -1;
        for (unsigned int index = 0; index < count && found == -1; ++index)
        {
            if ((isLocal ? localEntries : heapEntries)[index] == thread)
                found = index;
        }
        return found;
    }
};
struct ParentBehavior
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160;
    ThreadArray childThreads;               // 0x168
};
class CombatBehaviorThread
{
public:
    unsigned int FUN_1410def70() const;

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158;
    ParentBehavior* parent;                 // 0x160
};

// Returns the place of this thread in the list of its parent, or -1.
unsigned int CombatBehaviorThread::FUN_1410def70() const
{
    if (parent)
        return parent->childThreads.Find(this);
    return -1;
}
}   // namespace f4m_1410def70

// @f4 0x1410defd0
namespace f4m_1410defd0 {
extern int DAT_145ad8d48;
extern unsigned char DAT_145ad8d40[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beba60();

void* FUN_1410defd0()
{
    if ((DAT_145ad8d48 & 1) == 0)
    {
        DAT_145ad8d48 = DAT_145ad8d48 | 1;
        FUN_141b41d40(DAT_145ad8d40, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142beba60);
    }
    return DAT_145ad8d40;
}
}   // namespace f4m_1410defd0
