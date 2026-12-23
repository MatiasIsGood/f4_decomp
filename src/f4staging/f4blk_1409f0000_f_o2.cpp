// src/f4staging/f4blk_1409f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1409ff0a0
namespace f4m_1409ff0a0 {
// A small-string-optimised text buffer: 16 inline bytes, a size and a
// capacity.  src: reasoned name
struct TextBuffer {
    union {
        char inlineText[0x10];  // +0x00
        char* heapText;         // +0x00
    };
    size_t size;      // +0x10
    size_t capacity;  // +0x18
};

// Moves the contents of one buffer into another, leaving the source empty.
// src: reasoned name
void MoveText(TextBuffer* destination, TextBuffer* source)
{
    if (source->capacity < 0x10) {
        size_t count = source->size + 1;
        if (count != 0)
            memmove(destination, source, count);
    } else {
        if (destination != NULL)
            destination->heapText = source->heapText;
        source->heapText = NULL;
    }

    destination->size = source->size;
    destination->capacity = source->capacity;
    source->capacity = 0xF;
    source->size = 0;
    source->inlineText[0] = 0;
}
}   // namespace f4m_1409ff0a0

// @f4 0x1409ff850
namespace f4m_1409ff850 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409ff850(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409ff850

// @f4 0x1409ff8a0
namespace f4m_1409ff8a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409ff8a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409ff8a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409ff8a0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1409ff8a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409ff8a0(void* context, Entry1409ff8a0** item)
{
    EntryManager1409ff8a0* manager = DAT_1458cd0a0;
    Entry1409ff8a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409ff8a0

// @f4 0x1409ff8f0
namespace f4m_1409ff8f0 {
class Actor;
enum COMMAND_TYPE {};
class ExtraDataList;
class PlayerCharacter;
class TBO_InstanceData;
class TESObjectREFR;
namespace UIUtils { char const * GetHUDTextForCommandOnTarget(COMMAND_TYPE, TESObjectREFR *); }
void FUN_1409ff8f0(uint8_t *self,uint8_t *a1);
class ExtraDataList {
public:
    TBO_InstanceData * GetInstanceData() const;
};
class PlayerCharacter {
public:
    Actor * GetActorDoingPlayerCommand();
    COMMAND_TYPE EvaluateForCommandType(Actor *, TESObjectREFR *) const;
    bool ObjectCloseEnoughToPickUp(TESObjectREFR const *) const;
};

extern uint64_t DAT_1458df008;
extern uint8_t * DAT_1458e2b30;
extern char DAT_145a60020;
extern uint32_t DAT_145a6004c;
extern uint8_t * DAT_145aa4388;
bool FUN_14000ab60(uint8_t *, uint8_t *);

uint64_t FUN_140154ea0(uint8_t *);
uint8_t * FUN_1409dddf0(uint8_t *, uint8_t *);
bool FUN_140a01280(uint8_t *, bool *);

inline bool bit_26(uint32_t f) { return (f >> 26) & 1; }

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

void FUN_1409ff8f0(uint8_t *self,uint8_t *a1)
{
    uint64_t v3;
    uint8_t *v4;
    bool v5;
    char v6;
    uint32_t CVar7;
    uint8_t *v8;
    uint8_t *v9;
    uint8_t *v10;
    uint8_t *v11;
    char *v12;
    bool home_18;
    uint64_t home_20;
    uint8_t *s28 [2];

    if (DAT_145a60020 == '\0') {
        return;
    }
    s28[0] = (uint8_t *)0x0;
    FUN_14000ab60((uint8_t *)&DAT_145a6004c, (uint8_t *)s28);
    v4 = s28[0];
    v8 = (uint8_t *)FUN_140154ea0(s28[0]);
    v3 = DAT_1458df008;
    v9 = ((uint8_t *)(((PlayerCharacter *)(DAT_145aa4388))->GetActorDoingPlayerCommand()));
    if ((((v8 != (uint8_t *)0x0) && (bit_26(*(uint32_t *)(v8 + 0x2d0)))) && (v8 == v9)) && (((v5 = ((PlayerCharacter *)(DAT_145aa4388))->ObjectCloseEnoughToPickUp((TESObjectREFR const *)(v4)), v5 && ((*(uint32_t *)(v8 + 0x130) & 0x1e0000) != 0xe0000)) && (v10 = FUN_1409dddf0(DAT_1458e2b30,(uint8_t *)(&home_20)), *(int *)v10 == DAT_145a6004c)))) {
        v11 = ((uint8_t *)(((ExtraDataList *)(*(uint8_t **)(v8 + 0x100)))->GetInstanceData()));
        v6 = (*(char (**)(uint8_t *, uint64_t, uint8_t *))(*(int64_t *)(v8 + 0x50) + 8))(v8 + 0x50,v3,v11);
        home_18 = true;
        if (v6 == '\0') goto LAB_1409ff9de;
    }
    home_18 = false;
LAB_1409ff9de:
    FUN_140a01280((uint8_t *)(self + 0x18),&home_18);
    if (self[0x20] != (uint8_t)0x0) {
        CVar7 = ((uint32_t)(((PlayerCharacter *)(DAT_145aa4388))->EvaluateForCommandType((Actor *)(v9), (TESObjectREFR *)(v4))));
        v12 = ((char *)(UIUtils::GetHUDTextForCommandOnTarget((COMMAND_TYPE)(CVar7), (TESObjectREFR *)(v4))));
        *(char **)(self + 0x10) = v12;
    }
    if (v4 != (uint8_t *)0x0) {
        DecRefCount(v4 + 0x20);
    }
    return;
}
}   // namespace f4m_1409ff8f0

// @f4 0x1409ffd90
namespace f4m_1409ffd90 {
struct BSHandleRefObject {
	virtual void Destroy();
	virtual void DeleteThis();
	volatile long refCount;
	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
			DeleteThis();
	}
};

struct TESObjectREFR {
	void* vtbl;
	unsigned long long formData0;
	unsigned long long formData1;
	unsigned short formFlags;
	unsigned char formType;
	unsigned char formPad[5];
	BSHandleRefObject refObject;
};

struct Actor : TESObjectREFR {
	void SetCommandState(bool state, bool force);
};

extern unsigned int DAT_145a6004c;
__declspec(noalias) bool FUN_14000ab60(unsigned int& handle, TESObjectREFR*& out);

class CompanionListener {
public:
	static void EndCompanionCommandState();
};

// src: PC_PDB_2019 0x1409ffd90
void CompanionListener::EndCompanionCommandState()
{
	TESObjectREFR* spref = 0;
	FUN_14000ab60(DAT_145a6004c, spref);
	if (!spref)
		return;
	Actor* actor = spref->formType == 0x41 ? static_cast<Actor*>(spref) : 0;
	if (actor) {
		spref->refObject.IncRef();
		Actor* held = static_cast<Actor*>(spref);
		held->SetCommandState(false, false);
		held->refObject.DecRef();
	}
	spref->refObject.DecRef();
}
}   // namespace f4m_1409ffd90

// @f4 0x1409ffe50
namespace f4m_1409ffe50 {
class VisitedItem;

void FUN_140011500(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1409ffe50(VisitedItem* const& item)
{
    FUN_140011500(item);
    return 1;
}
}   // namespace f4m_1409ffe50

// @f4 0x1409ffe80
namespace f4m_1409ffe80 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1409ffe80(VisitedItem* const& item)
{
    FUN_1400115b0(item);
    return 1;
}
}   // namespace f4m_1409ffe80

// @f4 0x1409ffeb0
namespace f4m_1409ffeb0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409ffeb0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409ffeb0

// @f4 0x1409fff30
namespace f4m_1409fff30 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409fff30(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fff30

// @f4 0x1409fffb0
namespace f4m_1409fffb0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409fffb0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fffb0
