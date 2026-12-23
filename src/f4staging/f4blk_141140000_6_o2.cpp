// src/f4staging/f4blk_141140000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141146010
namespace f4m_141146010 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFleeThroughDoor;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorFleeThroughDoor>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFleeThroughDoor>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFleeThroughDoor>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFleeThroughDoor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFleeThroughDoor>* object, unsigned int flags)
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
}   // namespace f4m_141146010

// @f4 0x141146070
namespace f4m_141146070 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFleeToAlly;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorFleeToAlly>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFleeToAlly>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFleeToAlly>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFleeToAlly@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFleeToAlly>* object, unsigned int flags)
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
}   // namespace f4m_141146070

// @f4 0x1411460d0
namespace f4m_1411460d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFleeToCover;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorFleeToCover>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFleeToCover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFleeToCover>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFleeToCover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFleeToCover>* object, unsigned int flags)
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
}   // namespace f4m_1411460d0

// @f4 0x141146130
namespace f4m_141146130 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorForceSuccess;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorForceSuccess@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>* object, unsigned int flags)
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
}   // namespace f4m_141146130

// @f4 0x141146190
namespace f4m_141146190 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorHide;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorHide>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorHide>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorHide>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorHide@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorHide>* object, unsigned int flags)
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
}   // namespace f4m_141146190

// @f4 0x1411461f0
namespace f4m_1411461f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPanic;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorPanic>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorPanic>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorPanic>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorPanic@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorPanic>* object, unsigned int flags)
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
}   // namespace f4m_1411461f0

// @f4 0x141146250
namespace f4m_141146250 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorTrackTarget;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorTrackTarget@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>* object, unsigned int flags)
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
}   // namespace f4m_141146250

// @f4 0x1411462b0
namespace f4m_1411462b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEnableBlackboardFlag;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEnableBlackboardFlag@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>* object, unsigned int flags)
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
}   // namespace f4m_1411462b0

// @f4 0x141146310
namespace f4m_141146310 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFaceAngle;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFaceAngle@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>* object, unsigned int flags)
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
}   // namespace f4m_141146310

// @f4 0x141146370
namespace f4m_141146370 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFlee;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlee@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>* object, unsigned int flags)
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
}   // namespace f4m_141146370

// @f4 0x1411463d0
namespace f4m_1411463d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFleeThroughDoor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFleeThroughDoor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>* object, unsigned int flags)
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
}   // namespace f4m_1411463d0

// @f4 0x141146430
namespace f4m_141146430 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFleeToAlly;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFleeToAlly@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>* object, unsigned int flags)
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
}   // namespace f4m_141146430

// @f4 0x141146490
namespace f4m_141146490 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFleeToCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFleeToCover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>* object, unsigned int flags)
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
}   // namespace f4m_141146490

// @f4 0x1411464f0
namespace f4m_1411464f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorForceSuccess;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorForceSuccess@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>* object, unsigned int flags)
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
}   // namespace f4m_1411464f0

// @f4 0x141146550
namespace f4m_141146550 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorHide;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorHide@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>* object, unsigned int flags)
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
}   // namespace f4m_141146550

// @f4 0x1411465b0
namespace f4m_1411465b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorMoveToReference;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorMoveToReference@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>* object, unsigned int flags)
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
}   // namespace f4m_1411465b0

// @f4 0x141146610
namespace f4m_141146610 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPanic;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorPanic@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>* object, unsigned int flags)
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
}   // namespace f4m_141146610

// @f4 0x141146670
namespace f4m_141146670 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorTrackTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorTrackTarget@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>* object, unsigned int flags)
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
}   // namespace f4m_141146670

// @f4 0x1411466d0
namespace f4m_1411466d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AITimeStamp;

class TESObjectREFR;

template <class T0, class T1> struct BSTTuple;

template <class T> class CombatBlackboardKey;

void FUN_141001390(CombatBlackboardKey<BSTTuple<TESObjectREFR*, AITimeStamp>>* object);  // CombatBlackboardKey<BSTTuple<TESObjectREFR*, AITimeStamp>>'s destructor

// src: RTTI (slot 0 of CombatBlackboardKey<BSTTuple<TESObjectREFR*, AITimeStamp>>'s vtable, .?AV?$CombatBlackboardKey@U?$BSTTuple@PEAVTESObjectREFR@@VAITimeStamp@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardKey<BSTTuple<TESObjectREFR*, AITimeStamp>>* object, unsigned int flags)
{
    FUN_141001390(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411466d0

// @f4 0x141146730
namespace f4m_141146730 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AITimeStamp;

class CombatBlackboardMemberBase;

class TESObjectREFR;

template <class T0, class T1> struct BSTTuple;

template <class T0, class T1> class CombatBlackboardMember;

void FUN_141001390(CombatBlackboardMember<CombatBlackboardMemberBase, BSTTuple<TESObjectREFR*, AITimeStamp>>* object);  // CombatBlackboardMember<CombatBlackboardMemberBase, BSTTuple<TESObjectREFR*, AITimeStamp>>'s destructor

// src: RTTI (slot 0 of CombatBlackboardMember<CombatBlackboardMemberBase, BSTTuple<TESObjectREFR*, AITimeStamp>>'s vtable, .?AV?$CombatBlackboardMember@VCombatBlackboardMemberBase@@U?$BSTTuple@PEAVTESObjectREFR@@VAITimeStamp@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardMember<CombatBlackboardMemberBase, BSTTuple<TESObjectREFR*, AITimeStamp>>* object, unsigned int flags)
{
    FUN_141001390(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141146730

// @f4 0x141146790
namespace f4m_141146790 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchT;

template <class T> class CombatPathingSearchPolicyTunnel;

void FUN_1408638f0(CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>* object);  // CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>'s vtable, .?AV?$CombatNavmeshSearchT@VCombatPathingGoalPolicyFlee@@V?$CombatPathingSearchPolicyTunnel@VCombatPathingSearchPolicyStandard@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>* object, unsigned int flags)
{
    FUN_1408638f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141146790

// @f4 0x1411467f0
namespace f4m_1411467f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchT;

void FUN_1408638f0(CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* object);  // CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatNavmeshSearchT@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    FUN_1408638f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411467f0

// @f4 0x141146850
namespace f4m_141146850 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchTunnel;

void FUN_1408638f0(CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* object);  // CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatNavmeshSearchTunnel@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    FUN_1408638f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141146850

// @f4 0x1411468b0
namespace f4m_1411468b0 {
void FUN_140863bd0(void* subobject);
void FUN_1411e36f0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI CombatPathBuilderTOfCombatPathBuilderOpen; REASONED; destroys the object and conditionally releases its storage.
void* FUN_1411468b0(void* object, uint32_t flags) {
    FUN_140863bd0(static_cast<unsigned char*>(object) + 0x80);
    FUN_1411e36f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1411468b0

// @f4 0x141146920
namespace f4m_141146920 {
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

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d6ea08[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone* path);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone* CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d6ea08;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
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
}   // namespace f4m_141146920

// @f4 0x1411469b0
namespace f4m_1411469b0 {
// src: RTTI (vtable symbol in the image) - CombatPathT<Flee/Standard/None> initializer, virtual slot 0.
extern "C" void FUN_140862e70(void* self);
extern "C" void FUN_1411d9840(void* self);
extern "C" void FUN_141b0f2e0(void* a, void* b, void* c);
extern "C" void FUN_141b0f450(void* a, void* b);

extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

// Ref-counted destination handle: vtable at +0, intrusive count at +8.
struct PathDestinationHandle {
    virtual void Destroy(unsigned int flags) = 0;
    volatile long refCount;
};

class CombatPath {};
class CombatPathingGoalPolicyFlee {};
class CombatPathingSearchPolicyStandard {};
class CombatPathDestinationNone {};

template <class T> class CombatSharedPathT {};
template <class G, class S> class CombatPathRequestGeneric {};

template <class P, class R, class D>
class CombatPathT {
public:
    CombatPathT(unsigned int flags)
    {
        if (pathState >= 1 && pathState <= 4)
            FUN_1411d9840(this);

        PathDestinationHandle* destination = pathDestination;
        if (destination && _InterlockedDecrement(&destination->refCount) == 0)
            destination->Destroy(1);

        FUN_140862e70(this);

        if (flags & 1) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, this, 0);
        }
    }

    virtual void reservedSlot() {}

    uint64_t field08;
    uint32_t field10;
    uint32_t pathState;
    uint64_t data00, data01, data02, data03, data04, data05, data06, data07;
    uint64_t data08, data09, data0a, data0b, data0c, data0d, data0e, data0f;
    PathDestinationHandle* pathDestination;
};

// Emit the exact specialization named by the image's vtable symbol.
template class CombatPathT<CombatSharedPathT<CombatPath>,
                           CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>,
                           CombatPathDestinationNone>;
}   // namespace f4m_1411469b0

// @f4 0x141146a40
namespace f4m_141146a40 {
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

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d6e808[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d6e808;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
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
}   // namespace f4m_141146a40

// @f4 0x141146ad0
namespace f4m_141146ad0 {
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

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d6e708[];
void FUN_1411d9840(CombatPathT_Path_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone* path);
void FUN_1411d8ee0(CombatPathT_Path_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone* CombatPathT_Path_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_Path_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d6e708;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141146ad0

// @f4 0x141146b60
namespace f4m_141146b60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathingRequestGeneric;

void FUN_1411ed740(CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* object);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    FUN_1411ed740(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141146b60

// @f4 0x141146bc0
namespace f4m_141146bc0 {
// src: PC_PDB_2019 0x141146bc0
// Game/AI/Combat/CombatBehaviorFlee.cpp: CombatBehaviorContextFlee::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// One member of a combat behavior's static blackboard: knows how to manage the member stored at uiOffset.
class CombatStaticBlackboardMemberBase
{
public:
    virtual ~CombatStaticBlackboardMemberBase();
    virtual void Construct(void* pMember) const = 0;
    virtual void Copy(void* pMember, const void* pSource) const = 0;
    virtual void Save(const void* pMember) const = 0;
    virtual void Destruct(void* pMember) const = 0;

    void* pName;
    unsigned int uiOffset;
};

// A BSTArray<CombatStaticBlackboardMemberBase*>.
struct CombatStaticBlackboardMemberArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    CombatStaticBlackboardMemberBase* GetAt(unsigned int uiIndex) const { return static_cast<CombatStaticBlackboardMemberBase**>(data)[uiIndex]; }
};

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<
//     CombatBehaviorContextFlee, CombatBehaviorContextBase>>>::QInstance
CombatStaticBlackboardMemberArray* FUN_14114d0e0();

template <class T>
class CombatBehaviorContext
{
public:
    ~CombatBehaviorContext()
    {
        CombatStaticBlackboardMemberArray* pArray = FUN_14114d0e0();
        if (pArray->size)
        {
            for (unsigned int i = 0; i < pArray->size; ++i)
            {
                CombatStaticBlackboardMemberBase* pMember = pArray->GetAt(i);
                pMember->Destruct(reinterpret_cast<char*>(this) + pMember->uiOffset);
            }
        }
    }
};

class CombatBehaviorContextFlee : public CombatBehaviorContext<CombatBehaviorContextFlee>
{
};

void* FUN_141146bc0(CombatBehaviorContextFlee* pContext, unsigned int uiFlags)
{
    pContext->~CombatBehaviorContextFlee();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pContext, false);
    return pContext;
}
}   // namespace f4m_141146bc0

// @f4 0x141146c60
namespace f4m_141146c60 {
// src: PC_PDB_2019 0x141146c60
// Game/AI/Combat/CombatBehaviorFlee.cpp: CombatBehaviorContextHide::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// One member of a combat behavior's static blackboard: knows how to manage the member stored at uiOffset.
class CombatStaticBlackboardMemberBase
{
public:
    virtual ~CombatStaticBlackboardMemberBase();
    virtual void Construct(void* pMember) const = 0;
    virtual void Copy(void* pMember, const void* pSource) const = 0;
    virtual void Save(const void* pMember) const = 0;
    virtual void Destruct(void* pMember) const = 0;

    void* pName;
    unsigned int uiOffset;
};

// A BSTArray<CombatStaticBlackboardMemberBase*>.
struct CombatStaticBlackboardMemberArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    CombatStaticBlackboardMemberBase* GetAt(unsigned int uiIndex) const { return static_cast<CombatStaticBlackboardMemberBase**>(data)[uiIndex]; }
};

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<
//     CombatBehaviorContextHide, CombatBehaviorContextBase>>>::QInstance
CombatStaticBlackboardMemberArray* FUN_14114d0e0();

template <class T>
class CombatBehaviorContext
{
public:
    ~CombatBehaviorContext()
    {
        CombatStaticBlackboardMemberArray* pArray = FUN_14114d0e0();
        if (pArray->size)
        {
            for (unsigned int i = 0; i < pArray->size; ++i)
            {
                CombatStaticBlackboardMemberBase* pMember = pArray->GetAt(i);
                pMember->Destruct(reinterpret_cast<char*>(this) + pMember->uiOffset);
            }
        }
    }
};

class CombatBehaviorContextHide : public CombatBehaviorContext<CombatBehaviorContextHide>
{
};

void* FUN_141146c60(CombatBehaviorContextHide* pContext, unsigned int uiFlags)
{
    pContext->~CombatBehaviorContextHide();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pContext, false);
    return pContext;
}
}   // namespace f4m_141146c60

// @f4 0x141146d00
namespace f4m_141146d00 {
// CombatBehaviorFaceAngle::`scalar deleting destructor' // src: PDB 1.10.155

struct CombatBehaviorFaceAngle; // src: PDB 1.10.155

void __fastcall FUN_14116d260(CombatBehaviorFaceAngle* thisptr);
void __fastcall FUN_141b0f450(unsigned char* cbuffer, unsigned* uinitFence);
void __fastcall FUN_141b0f2e0(unsigned char* cbuffer, void* ptr, int a3);

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

CombatBehaviorFaceAngle* __fastcall FUN_141146d00(CombatBehaviorFaceAngle* thisptr, int deallocate) {
  FUN_14116d260(thisptr);
  if (deallocate & 1) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, thisptr, 0);
  }
  return thisptr;
}
}   // namespace f4m_141146d00

// @f4 0x141146d60
namespace f4m_141146d60 {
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

void* FUN_141146d60(Object* apArg1, int apArg2)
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
}   // namespace f4m_141146d60

// @f4 0x141146df0
namespace f4m_141146df0 {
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

void* FUN_141146df0(Object* apArg1, int apArg2)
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
}   // namespace f4m_141146df0

// @f4 0x141146e80
namespace f4m_141146e80 {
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

void* FUN_141146e80(Object* apArg1, int apArg2)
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
}   // namespace f4m_141146e80

// @f4 0x141146f10
namespace f4m_141146f10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141145270(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141146f10(void* apArg1, int apArg2)
{
    FUN_141145270(apArg1, apArg2);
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
}   // namespace f4m_141146f10

// @f4 0x141146f70
namespace f4m_141146f70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14116e6e0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141146f70(void* apArg1, int apArg2)
{
    FUN_14116e6e0(apArg1, apArg2);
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
}   // namespace f4m_141146f70

// @f4 0x141146fd0
namespace f4m_141146fd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14116cea0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141146fd0(void* apArg1, int apArg2)
{
    FUN_14116cea0(apArg1, apArg2);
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
}   // namespace f4m_141146fd0
