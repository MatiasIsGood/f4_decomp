// src/f4staging/f4blk_1405d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"

// @f4 0x1405db0b0
namespace f4m_1405db0b0 {
struct TESQuest;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct TESQuest
{
    uint8_t pad0[0x70];
    void* m70;
    uint8_t pad78[0x40];
    void* mb8;
    uint8_t padc0[0x10];
    unsigned char md0;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual Object3* vf3();
};

struct Object3
{
    void* m0;
};

struct Object4
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object5
{
    int m0;
};

extern int DAT_1438cce04;
extern void* DAT_1458e29a8;
void* FUN_14018ca80(void*);
void* FUN_14018cb20(void*);
void* FUN_140411410(void*, void*);
void* FUN_1405e0280(void*, Object2*, void*);
int FUN_1405e2ba0(void*, void*);
void* FUN_1405f1a20(void*, int, void*);
void* FUN_1405f3070(void*, int);
void* FUN_1405f8580(Object2*);
void* FUN_141b10930(void*);
void* FUN_141b109b0(void*);
void* FUN_141b10bf0(void*);
void* FUN_141b10c00(void*);

void FUN_1405db0b0(TESQuest* apThis, void* auiAliasID, void* apRef)
{
    char tmp;
    int tmp2;
    int tmp3;
    Object5* value9;
    unsigned int result;
    Object2* value18;
    Object2* sub;
    Object3* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    void* result12;
    void* result13;
    result = FUN_1405e2ba0(apThis, auiAliasID);
    if (result != -1)
    {
        value18 = (Object2*)(((void**)apThis->m70)[(unsigned int)result]);
        if ((((void**)apThis->m70)[(unsigned int)result]) != 0 && apRef != 0)
        {
            sub = value18;
            result2 = (Object3*)sub->vf3();
            if ((void*)result2->m0 != DAT_1458e29a8)
            {
                result3 = FUN_14018ca80(&tmp);
                result4 = FUN_141b109b0(&apThis->md0);
                result5 = FUN_140411410(apRef, &tmp2);
                void* value8;
                if ((*(unsigned int*)((uint8_t*)apThis->mb8 + ((unsigned __int64)result * 3) * 8 + 0x10)) > 0)
                {
                    Object4* sub2 = (Object4*)((uint8_t*)apThis->mb8 + ((unsigned __int64)result * 3) * 8);
                    if ((sub2->m0 & 0x80000000) != 0)
                    {
                        value9 = (Object5*)&sub2->m8;
                    }
                    else
                    {
                        value8 = sub2->m8;
                        value9 = (Object5*)value8;
                    }
                }
                else
                {
                    value9 = (Object5*)&DAT_1438cce04;
                }
                if (value9->m0 != tmp2)
                {
                    result6 = FUN_1405f3070(apThis, result);
                    tmp3 = tmp2;
                    result7 = FUN_1405f1a20(apThis, result, &tmp3);
                    result8 = FUN_1405e0280(apThis, sub, apRef);
                }
                if (&apThis->md0 != 0)
                {
                    result9 = FUN_141b10c00(&apThis->md0);
                }
                result10 = FUN_141b10930(&apThis->md0);
                result11 = FUN_1405f8580(sub);
                if (&apThis->md0 != 0)
                {
                    result12 = FUN_141b10bf0(&apThis->md0);
                }
                result13 = FUN_14018cb20(&tmp);
            }
        }
    }
}
}   // namespace f4m_1405db0b0

// @f4 0x1405db480
namespace f4m_1405db480 {
struct GlobalLock_1405db480 {
    void* unk00;
};

struct BSReadWriteLock_1405db480 {
    uint64_t unk00;
};

struct ArrayItem_1405db480 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct MainObject_1405db480 {
    uint8_t unk00[0xb8];
    ArrayItem_1405db480* items;
    uint8_t unkC0[0x10];
    BSReadWriteLock_1405db480 lock;
    uint8_t unkD8[0x1d8];
    int32_t counter;
};

extern "C" void FUN_14018ca80(GlobalLock_1405db480* lock);
extern "C" void FUN_14018cb20(GlobalLock_1405db480* lock);
extern "C" void FUN_141b109b0(BSReadWriteLock_1405db480* lock);
extern "C" void FUN_141b10c00(BSReadWriteLock_1405db480* lock);
extern "C" int32_t FUN_1405e2c50(MainObject_1405db480* object, void* source);
extern "C" void FUN_1405dffc0(MainObject_1405db480* object, void* source, void* context);
extern "C" void* FUN_140411410(void* context, void* output);
extern "C" bool FUN_1405ec3a0(ArrayItem_1405db480* item, void* value);
extern "C" void FUN_1405f8580(void* source);

// src: PC_PDB_2019 0x1405db480
void FUN_1405db480(MainObject_1405db480* object, void* source, void* context)
{
    GlobalLock_1405db480 globalLock;
    void* output;
    FUN_14018ca80(&globalLock);

    BSReadWriteLock_1405db480* rwLock = &object->lock;
    FUN_141b109b0(rwLock);

    uint32_t index = FUN_1405e2c50(object, source);
    if (index != -1)
    {
        FUN_1405dffc0(object, source, context);
        void* value = FUN_140411410(context, &output);
        ArrayItem_1405db480* base = object->items;
        uint64_t scaled = (uint64_t)index * 3;
        bool changed = FUN_1405ec3a0((ArrayItem_1405db480*)((uint8_t*)base + scaled * 8), value);
        object->counter -= changed;
    }

    FUN_1405f8580(source);

    if (rwLock)
        FUN_141b10c00(rwLock);

    FUN_14018cb20(&globalLock);
}
}   // namespace f4m_1405db480

// @f4 0x1405db690
namespace f4m_1405db690 {
// Reader/writer lock.
class BSReadWriteLock {
public:
    void FUN_141b109b0();
    void UnlockWrite();

    uint32_t writerThread; // +0x00
    uint32_t lockValue;    // +0x04
};

// Holds the lock taken for the duration of a lookup.
struct WriteLockScope {
    BSReadWriteLock* lock;
};

struct HandleSource;

// Writes the handle of source (or the invalid handle) to handle and returns handle.
uint32_t* FUN_140411410(HandleSource* source, uint32_t* handle);

// Handle list with room for two handles inline (bit 31 of the first word selects the inline buffer).
struct HandleList {
    uint32_t capacity; // +0x00
    uint32_t unk04;    // +0x04
    union {
        uint32_t* heap;    // +0x08
        uint32_t local[2]; // +0x08
    };
    uint32_t size;  // +0x10
    uint32_t unk14; // +0x14
};

// Array of handle lists.
struct HandleListArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct ListKey;

// Map from keys to handle lists, guarded by the lock at +0xD0.
struct HandleListMap {
    void* unk00;     // +0x00
    void* unk08;     // +0x08
    void* unk10;     // +0x10
    void* unk18;     // +0x18
    void* unk20;     // +0x20
    void* unk28;     // +0x28
    void* unk30;     // +0x30
    void* unk38;     // +0x38
    void* unk40;     // +0x40
    void* unk48;     // +0x48
    void* unk50;     // +0x50
    void* unk58;     // +0x58
    void* unk60;     // +0x60
    void* unk68;     // +0x68
    void* unk70;     // +0x70
    void* unk78;     // +0x78
    void* unk80;     // +0x80
    void* unk88;     // +0x88
    void* unk90;     // +0x90
    void* unk98;     // +0x98
    void* unkA0;     // +0xA0
    void* unkA8;     // +0xA8
    void* unkB0;     // +0xB0
    HandleListArray lists; // +0xB8
    BSReadWriteLock lock;  // +0xD0

    uint32_t FUN_1405e2c50(ListKey* key);
    uint32_t FUN_1405db690(ListKey* key, HandleSource* source);
};

// Returns the position of source's handle in the list stored for key, or 0xFFFFFFFF when either is missing.
uint32_t HandleListMap::FUN_1405db690(ListKey* key, HandleSource* source)
{
    WriteLockScope scope = { &lock };
    scope.lock->FUN_141b109b0();
    uint32_t index = FUN_1405e2c50(key);
    uint32_t result = 0xFFFFFFFF;
    if (index != 0xFFFFFFFF) {
        HandleList* all = static_cast<HandleList*>(lists.data);
        uint32_t storage;
        const uint32_t* handle = FUN_140411410(source, &storage);
        HandleList& list = all[index];
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < list.size && found == 0xFFFFFFFF; ++i) {
            const uint32_t* data = (list.capacity & 0x80000000) ? list.local : list.heap;
            if (data[i] == *handle) {
                found = i;
            }
        }
        result = found;
    }
    if (scope.lock) {
        scope.lock->UnlockWrite();
    }
    return result;
}
}   // namespace f4m_1405db690

// @f4 0x1405db770
namespace f4m_1405db770 {
// A lock that guards the owner's map.
struct B770Lock {
    char unk00[0x08];  // 00
};

void FUN_141b109b0(B770Lock* lock) throw();   // locks for writing
void FUN_141b10c00(B770Lock* lock) throw();   // unlocks for writing

// Holds a write lock while in scope.
struct B770WriteLocker {
    B770Lock* lock;

    explicit B770WriteLocker(B770Lock* lock) : lock(lock)
    {
        FUN_141b109b0(lock);
    }

    ~B770WriteLocker()
    {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

// An entry of the owner's map (24 bytes): the id, the value and the chain link.
struct B770Entry {
    uint32_t id;          // 00
    char unk04[0x04];     // 04
    void* value;          // 08
    B770Entry* next;      // 10
};

// What is passed in: its id at +0x18.
struct B770Item {
    char unk00[0x18];     // 00
    uint32_t id;          // 18
};

// The owner: its map of ids (capacity, free count, sentinel, entries) and the map's lock.
struct B770Owner {
    char unk00[0x94];          // 00
    uint32_t capacity;         // 94
    uint32_t freeCount;        // 98
    char unk9C[0x04];          // 9C
    B770Entry* sentinel;       // A0
    char unkA8[0x08];          // A8
    B770Entry* entries;        // B0
    char unkB8[0x18];          // B8
    B770Lock lock;             // D0
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed) throw();   // hashes a key
void FUN_1405f5410(B770Owner* owner, void* value, B770Item* item) throw(); // handles the removed value

// src: reasoned name (removes an item's entry; the real name is not known yet).
// Under the map's write lock, removes the item's id from the map (keeping the chain intact) and hands the removed
// value (or NULL) and the item on.
void FUN_1405db770(B770Owner* owner, B770Item* item)
{
    if (!item) {
        return;
    }
    B770WriteLocker locker(&owner->lock);
    const uint32_t id = item->id;
    void* value = NULL;
    uint32_t hash;
    FUN_141b107a0(&hash, id, 0);
    B770Entry* entries = owner->entries;
    if (entries) {
        B770Entry* entry = &entries[hash & (owner->capacity - 1)];
        if (entry->next) {
            B770Entry* previous = NULL;
            do {
                if (entry->id == id) {
                    goto found;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != owner->sentinel);
            goto notFound;
        found:
            {
                B770Entry* next = entry->next;
                value = entry->value;
                if (next == owner->sentinel) {
                    if (previous) {
                        previous->next = owner->sentinel;
                    }
                    entry->next = NULL;
                } else {
                    entry->next = NULL;
                    memcpy_s(entry, sizeof(B770Entry), next, sizeof(B770Entry));
                    next->next = NULL;
                }
                ++owner->freeCount;
            }
        }
    }
notFound:
    FUN_1405f5410(owner, value, item);
}
}   // namespace f4m_1405db770

// @f4 0x1405dbba0
namespace f4m_1405dbba0 {
// addr: 0x1405dbba0
// src: reasoned name

struct Cal_1405dbba0;
struct Loc_1405dbba0
{
    char pad[0x14];
    uint32_t formID;
};

extern Cal_1405dbba0* DAT_1458d0ac0;
extern "C" bool FUN_1405dbd90(uint32_t id);
extern "C" uint32_t FUN_140d1db40(Cal_1405dbba0* cal);
extern "C" bool FUN_14037ffc0(Loc_1405dbba0* loc, uint32_t hours, bool force);

bool FUN_1405dbba0(Loc_1405dbba0* apLoc, bool abAllowReserved, bool abAllowCleared)
{
    if (apLoc) {
        if ((!abAllowReserved && FUN_1405dbd90(apLoc->formID)) || (!abAllowCleared && FUN_14037ffc0(apLoc, FUN_140d1db40(DAT_1458d0ac0), false)))
            return false;
    }
    return true;
}
}   // namespace f4m_1405dbba0

// @f4 0x1405dbc10
namespace f4m_1405dbc10 {
// TESQuest::CanRefBeAlias. TESObjectREFR and Actor carry the virtual list and members the shared headers do not declare.
namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent {
    struct Event;
}
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
// Base list as in the shared TESObjectREFR.h (shared/tesforms/world/tesobjectrefr.h); vtable from the exe vftable
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250): map name TESObjectREFR::Predestroy
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258): no map name
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260): map name TESObjectREFR::GetEditorLocation
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268): map name TESObjectREFR::GetEditorLocation
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270): no map name
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278): no map name
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280): map name TESObjectREFR::Update3DPosition
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288): map name TESObjectREFR::UpdateSoundCallBack
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290): no map name
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298): no map name
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0): no map name
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8): no map name
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0): no map name
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8): map name Reference1403f3ff0::GetExtraValue
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0): no map name
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8): no map name
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0): no map name
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8): no map name
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0): no map name
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8): no map name
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0): map name TESObjectREFR::UpdateInDialogue
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8): no map name
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300): no map name
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308): map name TESObjectREFR::StopCurrentDialogue
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310): map name TESObjectREFR::FadeCurrentDialogue
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318): no map name
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320): no map name
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328): map name TESObjectREFR::SetActorCause
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330): no map name
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338): no map name
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340): map name TESObjectREFR::GetActorHeightOrRefBound
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348): no map name
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350): no map name
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358): map name TESObjectREFR::SetStartingPosition
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360): map name TESObjectREFR::UpdateRefLight
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368): map name TESObjectREFR::RemoveItem
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370): no map name
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378): no map name
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380): no map name
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388): no map name
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390): no map name
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398): map name TESObjectREFR::SendContainerChangedEvent
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0): no map name
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8): map name TESObjectREFR::RemoveAllObjectsWorn
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0): map name TESObjectREFR::PostRemoveWornObject
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8): no map name
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0): no map name
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8): no map name
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0): map name TESObjectREFR::AddObjecttoContainer
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8): map name TESObjectREFR::GetLookingAtLocation
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0): map name TESObjectREFR::GetMagicCaster
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8): map name TESObjectREFR::GetMagicTarget
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0): no map name
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8): no map name
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400): no map name
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408): no map name
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410): no map name
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418): no map name
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420): map name TESObjectREFR::DetachHavok
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428): map name TESObjectREFR::InitHavok
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430): map name TESObjectREFR::Load3D
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438): map name TESObjectREFR::Release3DRelatedData
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440): map name TESObjectREFR::Set3D
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448): map name TESObjectREFR::ShouldBackgroundClone
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450): no map name
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458): map name TESObjectREFR::Get3D
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460): map name TESObjectREFR::Get3D
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468): no map name
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470): no map name
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478): no map name
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480): map name TESObjectREFR::GetTESModel
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488): no map name
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490): map name TESObjectREFR::GetPhysicsTransform
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498): map name TESObjectREFR::GetBoundMin
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0): map name TESObjectREFR::GetBoundMax
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8): no map name
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0): no map name
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8): map name TESObjectREFR::GetBehaviorRootData
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0): no map name
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8): map name TESObjectREFR::InitNonNPCAnimation
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0): map name TESObjectREFR::CheckAndFixSkinAndBoneOrder
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8): no map name
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0): no map name
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8): no map name
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0): no map name
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8): map name TESObjectREFR::UpdateAnimation
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500): no map name
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508): no map name
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510): no map name
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518): map name TESObjectREFR::GetCurrentBiped
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520): no map name
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528): map name TESObjectREFR::AttachWeapon
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530): no map name
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538): map name TESObjectREFR::CreateInventoryList
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540): no map name
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548): no map name
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550): map name TESObjectREFR::SetObjectReference
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558): no map name
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560): map name TESObjectREFR::GetLinearVelocity
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568): map name TESObjectREFR::ApplyMovementDelta
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570): no map name
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578): no map name
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580): map name TESObjectREFR::Disable
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588): map name TESObjectREFR::ResetInventory
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590): map name TESObjectREFR::GetCurrent3D
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598): no map name
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0): no map name
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8): no map name
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0): no map name
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8): no map name
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0): no map name
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8): no map name
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0): no map name
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8): no map name
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0): no map name
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8): map name TESObjectREFR::SaveGameTest
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0): no map name
    virtual void unresolved_vfunc_191();   // slot 191 (+0x5f8): map name TESObjectREFR::SetParentCell
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600): map name TESObjectREFR::IsDead; src: reasoned parameter name
    bool GetRefRespawns() const;
    unsigned int GetFormID() const { return iFormID; }   // Q14: read through an accessor
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }   // src: reasoned (form flag bit 5, disasm 0x1405dbc10+0x29)
    bool IsDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }   // src: reasoned (form flag bit 11, disasm 0x1405dbc10+0x9c)
    bool IsDestroyed() const { return ((iFormFlags >> 23) & 1) != 0; }   // src: reasoned (form flag bit 23, disasm 0x1405dbc10+0xb5)
};
// Base list as in the shared Actor.h (game/ai/actor.h); no fields needed here
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    bool ShouldReset(unsigned int auiCurrent, bool abIgnoreProcess) const;   // src: reasoned parameter names
};
class Calendar {
public:
    unsigned int GetHoursPassed() const;
};
extern Calendar* DAT_1458d0ac0;
class TESQuest {
public:
    static bool IsFormReserved(unsigned int auiFormID);   // src: reasoned parameter name
    static bool CanRefBeAlias(TESObjectREFR* apRef, bool abAllowDead, bool abAllowDisabled, bool abAllowReserved, bool abAllowDestroyed);
};
// src: PC_PDB_2019 0x1405dbc10
bool TESQuest::CanRefBeAlias(TESObjectREFR* apRef, bool abAllowDead, bool abAllowDisabled, bool abAllowReserved, bool abAllowDestroyed)
{
    bool bResult = true;
    if (!apRef || apRef->IsDeleted()) {
        bResult = false;
    } else if (!abAllowReserved && IsFormReserved(apRef->GetFormID())) {
        bResult = false;
    } else {
        if (!abAllowDead) {
            Actor* pActor = apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;   // src: reasoned (form type 0x41, actor)
            if (pActor && pActor->IsDead(false)) {
                if (!pActor->GetRefRespawns() || !pActor->ShouldReset(DAT_1458d0ac0->GetHoursPassed(), false))
                    bResult = false;
            }
        }
        if (bResult && !abAllowDisabled)
            bResult = !apRef->IsDisabled();
        if (bResult && !abAllowDestroyed)
            bResult = !apRef->IsDestroyed();
    }
    return bResult;
}
}   // namespace f4m_1405dbc10

// @f4 0x1405dbcf0
namespace f4m_1405dbcf0 {
extern uint32_t FUN_140380600(uint64_t);
extern uint32_t FUN_140380820(uint64_t);
extern uint32_t FUN_140380900(uint64_t);
extern uint32_t FUN_1405dbd90(uint64_t);

bool FUN_1405dbcf0(int64_t argument1,char argument2,char argument3,char argument4,char argument5)
{
  char value1;
  bool value2;

  value2 = true;
  if ((argument4 == '\0') && (value1 = FUN_1405dbd90((uint64_t)(*(uint32_t *)(argument1 + 8))), value1 != '\0')) {
    return false;
  }
  if (argument2 == '\0') {
    value1 = FUN_140380820((uint64_t)(*(uint32_t *)(argument1 + 8)));
    value2 = value1 == '\0';
  }
  if (value2) {
    if (argument3 == '\0') {
      value1 = FUN_140380600((uint64_t)(*(uint32_t *)(argument1 + 8)));
      value2 = value1 == '\0';
    }
    if (value2 && (argument5 == '\0')) {
      value1 = FUN_140380900((uint64_t)(*(uint32_t *)(argument1 + 8)));
      return value1 == '\0';
    }
  }
  return value2;
}
}   // namespace f4m_1405dbcf0

// @f4 0x1405dbd90
namespace f4m_1405dbd90 {
struct Entry_1405dbd90
{
    uint32_t key;                     // 0x00
    uint32_t value;                   // 0x04
    Entry_1405dbd90* next;            // 0x08: null when the slot is empty
};

struct Settings_1405dbd90
{
    char pad[0xd0];
    uint8_t enabled;                  // 0xd0
};

struct Key_1405dbd90
{
    uint32_t hash;
};

extern Settings_1405dbd90* DAT_1458d0778;
extern __declspec(thread) bool DAT_146a8c6f8;
extern Entry_1405dbd90* DAT_143715a48;
extern uint32_t DAT_143715a2c;
extern Entry_1405dbd90* DAT_143715a38;

Key_1405dbd90* FUN_141b107a0(Key_1405dbd90* out, uint32_t id, int flag) throw();

bool FUN_1405dbd90(uint32_t id)
{
    bool result = false;
    if (DAT_1458d0778->enabled != 0 && !DAT_146a8c6f8 && id != 0x14)
    {
        Key_1405dbd90 key;
        FUN_141b107a0(&key, id, 0);
        uint32_t hash = key.hash;
        Entry_1405dbd90* found = 0;
        Entry_1405dbd90* entries = DAT_143715a48;
        if (entries)
        {
            Entry_1405dbd90* entry = &entries[hash & (DAT_143715a2c - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != DAT_143715a38);
            }
        }
        bool ok = found != 0;
        uint32_t value = 0;
        if (ok)
            value = found->value;
        if (ok && value != 0)
            result = true;
    }
    return result;
}
}   // namespace f4m_1405dbd90

// @f4 0x1405dbe80
namespace f4m_1405dbe80 {
// src: PC_PDB_2019 0x1405dbe80

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> Entry;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const unsigned int& arKey, const unsigned int& arValue);
};

typedef BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> >, 8> ReservedTraits;

struct ReservedFormMap
{
    typedef ReservedTraits::Entry Entry;

    __forceinline void Clear()
    {
        if (pEntries) {
            Entry* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount--) {
                if (pEntry->pNext) {
                    BSTScatterTableKernel<ReservedTraits>::NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }

        }
        else {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiLastFree = uiCapacity;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // +0x04
    unsigned int uiFree;       // +0x08
    unsigned int uiLastFree;   // +0x0c
    Entry* pSentinel;          // +0x10
    void* pAllocPad;           // +0x18
    Entry* pEntries;           // +0x20
};

extern "C" ReservedFormMap DAT_143715a28;

class TESQuest
{
public:
    static void ReleaseAllReservedForms();
};

void TESQuest::ReleaseAllReservedForms()
{
    DAT_143715a28.Clear();
}
}   // namespace f4m_1405dbe80
