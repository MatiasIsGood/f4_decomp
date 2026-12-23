// src/f4staging/f4blk_141070000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x141076020
namespace f4m_141076020 {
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

// Reference-counted engine object (NiRefObject layout): slot 1 deletes the object.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// Base of the combat AI objects.
class CombatObject
{
public:
    virtual void Slot00();

    uint64_t unk08;
};

void FUN_14108a530(CombatObject* object);

// Casts one magic item in combat.  src: RTTI
class CombatMagicCaster : public CombatObject
{
public:
    // Releases the held magic item reference, then runs the CombatObject teardown (FUN_14108a530).
    virtual ~CombatMagicCaster()
    {
        NiRefObject* object = item;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
        FUN_14108a530(this);
    }

    NiRefObject* item;  // 0x10
};

// Casts a ward in combat.  src: RTTI
class CombatMagicCasterWard : public CombatMagicCaster
{
public:
    CombatMagicCasterWard* FUN_141076020(uint32_t flags);
};

// Deleting destructor.
CombatMagicCasterWard* CombatMagicCasterWard::FUN_141076020(uint32_t flags)
{
    this->CombatMagicCasterWard::~CombatMagicCasterWard();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141076020

// @f4 0x1410760a0
namespace f4m_1410760a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicItemData;

void FUN_14104a6b0(CombatMagicItemData* object);  // CombatMagicItemData's destructor

// src: RTTI (slot 0 of CombatMagicItemData's vtable, .?AVCombatMagicItemData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicItemData* object, unsigned int flags)
{
    FUN_14104a6b0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410760a0

// @f4 0x141076100
namespace f4m_141076100 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVMagicItemTraversalFunctor@@)
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};

// src: RTTI (.?AVCombatMagicItemSkillChecker@@)
class CombatMagicItemSkillChecker : public MagicItemTraversalFunctor {
public:
    virtual ~CombatMagicItemSkillChecker() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of CombatMagicItemSkillChecker's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* CombatMagicItemSkillChecker::ScalarDeletingDestructor(unsigned int flags)
{
    this->CombatMagicItemSkillChecker::~CombatMagicItemSkillChecker();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_141076100

// @f4 0x141076160
namespace f4m_141076160 {
struct CombatMagicEffectData;
struct Entry_141076160;

struct NoOpPreviousValueFunctor_141076160
{
};

struct Table_141076160
{
    uint32_t pad00;
    uint32_t capacity;              // 0x04
    uint32_t free;                  // 0x08
    uint32_t pad0c;
    Entry_141076160* sentinel;      // 0x10
    uint64_t pad18;
    Entry_141076160* entries;       // 0x20
};

void FUN_141b10830(uint32_t* crc, uint64_t value, uint32_t seed) throw();
bool FUN_14105d010(Table_141076160* table, Entry_141076160* entries, uint32_t hash, const uint64_t* key,
                   CombatMagicEffectData* const* value, NoOpPreviousValueFunctor_141076160* functor) throw();
void FUN_141083740(Table_141076160* table) throw();

static inline uint32_t HashKey(uint64_t key)
{
    uint32_t h;
    FUN_141b10830(&h, key, 0);
    return h;
}

class CombatMagicEffectDataManager
{
public:
    void AddEffectData(uint64_t auiKey, CombatMagicEffectData* apEffectData);

    char pad00[0x10];
    Table_141076160 EffectDataMap;  // 0x10
};

// src: PC_PDB_2019 0x141076160
void CombatMagicEffectDataManager::AddEffectData(uint64_t auiKey, CombatMagicEffectData* apEffectData)
{
    Table_141076160* table = &EffectDataMap;
    uint32_t hash = HashKey(auiKey);
    NoOpPreviousValueFunctor_141076160 functor;
    while (!FUN_14105d010(table, table->entries, hash, &auiKey, &apEffectData, &functor))
        FUN_141083740(table);
}
}   // namespace f4m_141076160

// @f4 0x1410761f0
namespace f4m_1410761f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1410761f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1410761f0

// @f4 0x141076240
namespace f4m_141076240 {
bool FUN_141050090(void* source, void* target);
bool FUN_1410583c0(void* source, void* target);

bool FUN_141076240(void* source, void* target)
{
    if (FUN_141050090(source, target))
    {
        if (FUN_1410583c0(target, source))
            return true;
    }
    return false;
}
}   // namespace f4m_141076240

// @f4 0x141076290
namespace f4m_141076290 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141058000(BGSListForm* list, TESForm* form);

bool FUN_141076290(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141058000(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076290

// @f4 0x1410762e0
namespace f4m_1410762e0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141057e20(BGSListForm* list, TESForm* form);

bool FUN_1410762e0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141057e20(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410762e0

// @f4 0x141076330
namespace f4m_141076330 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141057490(BGSListForm* list, TESForm* form);

bool FUN_141076330(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141057490(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076330

// @f4 0x141076380
namespace f4m_141076380 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141056f10(BGSListForm* list, TESForm* form);

bool FUN_141076380(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141056f10(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076380

// @f4 0x1410763d0
namespace f4m_1410763d0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141057c00(BGSListForm* list, TESForm* form);

bool FUN_1410763d0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141057c00(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410763d0

// @f4 0x141076420
namespace f4m_141076420 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_1410579d0(BGSListForm* list, TESForm* form);

bool FUN_141076420(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_1410579d0(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076420

// @f4 0x141076470
namespace f4m_141076470 {
class CheckSubject;
bool FUN_141050090(void* owner, CheckSubject* subject);   // the first check
bool FUN_14089e260(CheckSubject* subject);                // the check that must fail

// src: the function's name is not known. True when FUN_141050090 passes and FUN_14089e260 fails for the subject.
bool FUN_141076470(void* owner, CheckSubject* subject)
{
    return FUN_141050090(owner, subject) && !FUN_14089e260(subject);
}
}   // namespace f4m_141076470

// @f4 0x1410764a0
namespace f4m_1410764a0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141059650(BGSListForm* list, TESForm* form);

bool FUN_1410764a0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141059650(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410764a0

// @f4 0x1410764f0
namespace f4m_1410764f0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141058cb0(BGSListForm* list, TESForm* form);

bool FUN_1410764f0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141058cb0(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410764f0

// @f4 0x141076540
namespace f4m_141076540 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141055ed0(BGSListForm* list, TESForm* form);

bool FUN_141076540(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141055ed0(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076540

// @f4 0x141076590
namespace f4m_141076590 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141059a10(BGSListForm* list, TESForm* form);

bool FUN_141076590(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141059a10(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076590

// @f4 0x1410765e0
namespace f4m_1410765e0 {
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterStagger>::CheckShouldEquip  // src: PDB 1.10.155
// Returns whether this stagger item should be equipped for the given controller.

struct CombatInventoryItemMagicT; // src: PDB 1.10.155
struct CombatBlackboard;          // src: PDB 1.10.155

struct CombatController // src: PDB 1.10.155
{
    unsigned char pad00[0x58];
    CombatBlackboard* pCombatBlackboard; // src: PDB 1.10.155
};

struct AITimer // src: PDB 1.10.155
{
    float fStartTime;  // src: PDB 1.10.155
    float fTargetTime; // src: PDB 1.10.155
};

extern unsigned char DAT_145ad7b10[]; // MagicStaggerRestrictionTimerKey  // src: PDB 1.10.155
extern float DAT_145ac7a08;           // AITimer::fTimer  // src: PDB 1.10.155

extern bool FUN_141050090(CombatInventoryItemMagicT* apItem, CombatController* apController);
extern bool FUN_14089e260(CombatController* apController);
extern AITimer* FUN_1409baf30(CombatBlackboard* apBlackboard, AITimer* apTimer, const unsigned char* apKey);

bool FUN_1410765e0(CombatInventoryItemMagicT* apItem, CombatController* apController)
{
    if (FUN_141050090(apItem, apController) && !FUN_14089e260(apController))
    {
        AITimer timerScratch;
        AITimer* pTimer = FUN_1409baf30(apController->pCombatBlackboard, &timerScratch, DAT_145ad7b10);
        if (DAT_145ac7a08 - pTimer->fStartTime >= pTimer->fTargetTime)
            return true;
    }
    return false;
}
}   // namespace f4m_1410765e0

// @f4 0x141076640
namespace f4m_141076640 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141056960(BGSListForm* list, TESForm* form);

bool FUN_141076640(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141056960(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076640

// @f4 0x141076690
namespace f4m_141076690 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141058870(BGSListForm* list, TESForm* form);

bool FUN_141076690(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141058870(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076690

// @f4 0x1410766e0
namespace f4m_1410766e0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141055480(BGSListForm* list, TESForm* form);

bool FUN_1410766e0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141055480(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410766e0

// @f4 0x141076730
namespace f4m_141076730 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_1410583c0(BGSListForm* list, TESForm* form);

bool FUN_141076730(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_1410583c0(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076730

// @f4 0x141076780
namespace f4m_141076780 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141058000(BGSListForm* list, TESForm* form);

bool FUN_141076780(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141058000(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076780

// @f4 0x1410767d0
namespace f4m_1410767d0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141057e20(BGSListForm* list, TESForm* form);

bool FUN_1410767d0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141057e20(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410767d0

// @f4 0x141076820
namespace f4m_141076820 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141057490(BGSListForm* list, TESForm* form);

bool FUN_141076820(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141057490(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076820

// @f4 0x141076870
namespace f4m_141076870 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141056f10(BGSListForm* list, TESForm* form);

bool FUN_141076870(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141056f10(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076870

// @f4 0x1410768c0
namespace f4m_1410768c0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141057c00(BGSListForm* list, TESForm* form);

bool FUN_1410768c0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141057c00(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410768c0

// @f4 0x141076910
namespace f4m_141076910 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_1410579d0(BGSListForm* list, TESForm* form);

bool FUN_141076910(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_1410579d0(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076910

// @f4 0x141076960
namespace f4m_141076960 {
class CheckSubject;
bool FUN_141050090(void* owner, CheckSubject* subject);   // the first check
bool FUN_14089e260(CheckSubject* subject);                // the check that must fail

// src: the function's name is not known. True when FUN_141050090 passes and FUN_14089e260 fails for the subject.
bool FUN_141076960(void* owner, CheckSubject* subject)
{
    return FUN_141050090(owner, subject) && !FUN_14089e260(subject);
}
}   // namespace f4m_141076960

// @f4 0x141076990
namespace f4m_141076990 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141059650(BGSListForm* list, TESForm* form);

bool FUN_141076990(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141059650(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076990

// @f4 0x1410769e0
namespace f4m_1410769e0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141058cb0(BGSListForm* list, TESForm* form);

bool FUN_1410769e0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141058cb0(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410769e0

// @f4 0x141076a30
namespace f4m_141076a30 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141055ed0(BGSListForm* list, TESForm* form);

bool FUN_141076a30(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141055ed0(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076a30

// @f4 0x141076a80
namespace f4m_141076a80 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141059a10(BGSListForm* list, TESForm* form);

bool FUN_141076a80(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141059a10(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076a80

// @f4 0x141076ad0
namespace f4m_141076ad0 {
// FUN_141076ad0: a check on an actor: true when FUN_141050090 accepts it, FUN_14089e260 does not, and the timer
// FUN_1409baf30 finds for it (under the key in DAT_145ad7b10) has run its length by the time in DAT_145ac7a08. The
// check, the actor, its timer holder and the timer are private stand-ins in own words.

struct TimerSpan
{
    float start;
    float length;
};

struct TimerKey;
struct TimerHolder;

extern float DAT_145ac7a08;        // the current time
extern TimerKey DAT_145ad7b10;     // the timer's key

struct CheckedActor
{
    uint8_t unknown000[0x58];
    TimerHolder* timers;
};

bool FUN_14089e260(CheckedActor* actor);
const TimerSpan* FUN_1409baf30(TimerHolder* holder, TimerSpan* scratch, const TimerKey* key);

struct ActorCheck
{
    bool FUN_141076ad0(CheckedActor* actor);
    bool FUN_141050090(CheckedActor* actor);
};

bool ActorCheck::FUN_141076ad0(CheckedActor* actor)
{
    if (FUN_141050090(actor) && !FUN_14089e260(actor))
    {
        TimerSpan scratch;
        const TimerSpan* timer = FUN_1409baf30(actor->timers, &scratch, &DAT_145ad7b10);
        if (DAT_145ac7a08 - timer->start >= timer->length)
            return true;
    }
    return false;
}
}   // namespace f4m_141076ad0

// @f4 0x141076b30
namespace f4m_141076b30 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141056960(BGSListForm* list, TESForm* form);

bool FUN_141076b30(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141056960(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076b30

// @f4 0x141076b80
namespace f4m_141076b80 {
// CombatInventoryItemMagic::CheckShouldEquip  // src: PDB 1.10.155
bool FUN_141050090(void* aThis, void* apCombatController);

// CombatMagicCasterTargetEffect::CheckShouldEquip  // src: PDB 1.10.155
bool FUN_141058870(void* apCombatController, void* aThis);

// CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>::CheckShouldEquip  // src: PDB 1.10.155
bool FUN_141076b80(void* thisPtr, void* apCombatController)
{
	return FUN_141050090(thisPtr, apCombatController) != 0
	    && FUN_141058870(apCombatController, thisPtr) != 0;
}
}   // namespace f4m_141076b80

// @f4 0x141076bd0
namespace f4m_141076bd0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141055480(BGSListForm* list, TESForm* form);

bool FUN_141076bd0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141055480(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076bd0

// @f4 0x141076c20
namespace f4m_141076c20 {
struct CombatItemUser;
struct CombatInventoryItem;

bool FUN_141050090(CombatInventoryItem* item, CombatItemUser* user);
bool FUN_1410583c0(CombatItemUser* user, CombatInventoryItem* item);

// The item can be used when the item-side check passes and the user accepts it.
bool FUN_141076c20(CombatInventoryItem* item, CombatItemUser* user)
{
    return FUN_141050090(item, user) && FUN_1410583c0(user, item);
}
}   // namespace f4m_141076c20

// @f4 0x141076c70
namespace f4m_141076c70 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141058000(BGSListForm* list, TESForm* form);

bool FUN_141076c70(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141058000(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076c70

// @f4 0x141076cc0
namespace f4m_141076cc0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141057e20(BGSListForm* list, TESForm* form);

bool FUN_141076cc0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141057e20(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076cc0

// @f4 0x141076d10
namespace f4m_141076d10 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141057490(BGSListForm* list, TESForm* form);

bool FUN_141076d10(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141057490(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076d10

// @f4 0x141076d60
namespace f4m_141076d60 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141056f10(BGSListForm* list, TESForm* form);

bool FUN_141076d60(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141056f10(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076d60

// @f4 0x141076db0
namespace f4m_141076db0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141057c00(BGSListForm* list, TESForm* form);

bool FUN_141076db0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141057c00(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076db0

// @f4 0x141076e00
namespace f4m_141076e00 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_1410579d0(BGSListForm* list, TESForm* form);

bool FUN_141076e00(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_1410579d0(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076e00

// @f4 0x141076e50
namespace f4m_141076e50 {
class CheckSubject;
bool FUN_141050090(void* owner, CheckSubject* subject);   // the first check
bool FUN_14089e260(CheckSubject* subject);                // the check that must fail

// src: the function's name is not known. True when FUN_141050090 passes and FUN_14089e260 fails for the subject.
bool FUN_141076e50(void* owner, CheckSubject* subject)
{
    return FUN_141050090(owner, subject) && !FUN_14089e260(subject);
}
}   // namespace f4m_141076e50

// @f4 0x141076e80
namespace f4m_141076e80 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141059650(BGSListForm* list, TESForm* form);

bool FUN_141076e80(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141059650(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076e80

// @f4 0x141076ed0
namespace f4m_141076ed0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141058cb0(BGSListForm* list, TESForm* form);

bool FUN_141076ed0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141058cb0(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076ed0

// @f4 0x141076f20
namespace f4m_141076f20 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141055ed0(BGSListForm* list, TESForm* form);

bool FUN_141076f20(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141055ed0(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141076f20

// @f4 0x141076f70
namespace f4m_141076f70 {
// Combat scroll item, virtual slot 12: the item qualifies only when the base magic item check passes and the
// script caster accepts it for this controller.

class CombatController;

class CombatInventoryItemScroll
{
public:
	bool FUN_141050090(CombatController* a_controller);

	uint64_t unk00;  // 00
};

class CombatMagicCasterScript
{
public:
	static bool FUN_141059a10(CombatController* a_controller, CombatInventoryItemScroll* a_item);
};

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
	bool FUN_141076f70(CombatController* a_controller);
};

// src: RTTI (CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, slot 12)
template <>
bool CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>::FUN_141076f70(
	CombatController* a_controller)
{
	return CombatInventoryItemScroll::FUN_141050090(a_controller) &&
		CombatMagicCasterScript::FUN_141059a10(a_controller, this);
}
}   // namespace f4m_141076f70

// @f4 0x141076fc0
namespace f4m_141076fc0 {
struct Condition;
struct FixedString;
struct TimerMap;

struct UpdateTimer
{
    float lastUpdate;
    float interval;
};

struct UpdateContext
{
    unsigned char contextState[0x58];
    TimerMap* timers;
};

extern FixedString DAT_145ad7b10;
extern float DAT_145ac7a08;

bool FUN_141050090(Condition* condition, UpdateContext* context);
bool FUN_14089e260(UpdateContext* context);
UpdateTimer* FUN_1409baf30(TimerMap* timers, UpdateTimer* result, const FixedString* key);

inline bool TimerElapsed(TimerMap* timers)
{
    UpdateTimer result;
    const UpdateTimer* timer = FUN_1409baf30(timers, &result, &DAT_145ad7b10);
    return DAT_145ac7a08 - timer->lastUpdate >= timer->interval;
}

bool FUN_141076fc0(Condition* condition, UpdateContext* context)
{
    return FUN_141050090(condition, context) && !FUN_14089e260(context) && TimerElapsed(context->timers);
}
}   // namespace f4m_141076fc0
