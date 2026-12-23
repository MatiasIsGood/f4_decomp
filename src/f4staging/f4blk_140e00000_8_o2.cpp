// src/f4staging/f4blk_140e00000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include <stdint.h>

// @f4 0x140e08290
namespace f4m_140e08290 {
extern float DAT_142c48d60; // the value used when the extra data is missing

struct BSReadWriteLock_140e08290
{
    void FUN_141b10930() throw(); // locks for reading
    void FUN_141b10bf0() throw(); // unlocks for reading
    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker_140e08290
{
    ReadLocker_140e08290(BSReadWriteLock_140e08290* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~ReadLocker_140e08290()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }
    BSReadWriteLock_140e08290* lock;
};

struct FUN_140e08290_Extra
{
    uint8_t unk00[0x18];
    float   value; // 0x18
};

struct FUN_140e08290_ExtraList
{
    FUN_140e08290_Extra* FUN_140080680(uint8_t type) throw(); // finds the extra data of a type
    uint8_t data[0x18];
};

// src: Bethesda's ExtraDataList (the list at 0x08, its lock at 0x20)
struct FUN_140e08290_Data
{
    uint64_t                  unk00;
    FUN_140e08290_ExtraList   list; // 0x08
    BSReadWriteLock_140e08290 lock; // 0x20
};

struct FUN_140e08290_Item
{
    uint8_t             unk00[0x18];
    FUN_140e08290_Data* extra; // 0x18
};

// Reasoned: a visitor that remembers the index of the item with the largest type-0x25 value.
struct FUN_140e08290_FindBest
{
    float*    best;      // 0x00
    uint32_t* bestIndex; // 0x08
    uint32_t* index;     // 0x10

    int32_t FUN_140e08290(FUN_140e08290_Item* item);
};

int32_t FUN_140e08290_FindBest::FUN_140e08290(FUN_140e08290_Item* item)
{
    FUN_140e08290_Data*  data = item->extra;
    FUN_140e08290_Extra* found;
    {
        ReadLocker_140e08290 locker(&data->lock);
        found = data->list.FUN_140080680(0x25);
    }
    float value = found ? found->value : DAT_142c48d60;
    if (value > *best)
    {
        *best = value;
        *bestIndex = *index;
    }
    ++*index;
    return 1;
}
}   // namespace f4m_140e08290

// @f4 0x140e08590
namespace f4m_140e08590 {
// Evaluates the animation channel and returns its value.  src: traced callee
extern "C" float FUN_1410b7f70(void* pOwner, void* pArg, int32_t iFlags,
                               void* pContext);

// The object wiring the value pointer, the owner and the context.  src:
// reasoned name
struct Self {
    void* m_pValue00;    // +0x00
    void* m_pOwner08;    // +0x08
    void* m_pContext10;  // +0x10
};

// Adds the evaluated channel value to the accumulator.  src: reasoned name
//
// The accumulator pointer is kept in rbx across the call, and eax is set to 1
// before the add/store so the function returns true.
int FUN_140e08590(Self* self, void* pArg)
{
    float* pValue = (float*)self->m_pValue00;

    *pValue += FUN_1410b7f70(self->m_pOwner08, pArg, 0,
                             *(void**)self->m_pContext10);

    return 1;
}
}   // namespace f4m_140e08590

// @f4 0x140e08900
namespace f4m_140e08900 {
class BGSAction;
class BGSEquipIndex { public: unsigned int uiIndex; };
enum ATTACK_STATE_ENUM { ATTACK_STATE_NONE = 0 };
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* pString;
};

class BGSDefaultObjectManager
{
public:
    char pad0[0x20];
    BGSAction* pObjectArray[1];
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: RTTI
class __declspec(novtable) ActionInput
{
public:
    enum ACTIONPRIORITY { kPriority0, kPriority1, kPriority2 };
    struct Data
    {
        union { float fData; int iData; unsigned int uiData; };
    };

    virtual ~ActionInput() throw();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData) throw();

    void* spRef;
    void* spTargetRef;
    BGSAction* pAction;
    int ePriority;
    Data ActionData;
};

struct ActionOutput
{
    ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}

    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    void* pSequence;
    const void* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData) throw()
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData), uiFlags(0)
    {
    }

    ~BGSActionData() throw() {}

    unsigned int uiFlags;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData) throw()
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }

    virtual bool DoIt() throw();
};

extern const BGSActionData TESActionData_vtable[];
extern const BGSActionData BGSActionData_vtable[];

// src: PC_PDB_2019 0x140e08900
void StopActorAttack(Actor* apActor, BGSEquipIndex aEquipIndex, ATTACK_STATE_ENUM aeAttackState)
{
    int object;
    if ((unsigned)(aeAttackState - 8) <= 2)
        object = 0x28;
    else if ((unsigned)(aeAttackState - 15) <= 2)
        object = 0x27;
    else
        return;

    ActionInput::Data data;
    data.uiData = aEquipIndex.uiIndex;
    BGSDefaultObjectManager& objMgr = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
    BGSAction* pAction = objMgr.pObjectArray[object];
    TESActionData actionData(ActionInput::kPriority2, apActor, pAction, 0, data);
    actionData.DoIt();
}
}   // namespace f4m_140e08900

// @f4 0x140e08a00
namespace f4m_140e08a00 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_140e08900(unsigned __int64, unsigned int, unsigned int);

unsigned int FUN_140e08a00(Object* apThis, unsigned int auiArg1, void*, unsigned int auiArg3)
{
	FUN_140e08900(apThis->u0, (unsigned int)auiArg3, (unsigned int)auiArg1);
	return 1;
}
}   // namespace f4m_140e08a00

// @f4 0x140e08a40
namespace f4m_140e08a40 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140e08a40(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140e08a40

// @f4 0x140e08ac0
namespace f4m_140e08ac0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e08ac0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e08ac0

// @f4 0x140e08b40
namespace f4m_140e08b40 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e08b40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e08b40

// @f4 0x140e08bd0
namespace f4m_140e08bd0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140e08bd0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e08bd0

// @f4 0x140e08bf0
namespace f4m_140e08bf0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e08bf0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e08bf0

// @f4 0x140e08c40
namespace f4m_140e08c40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e08c40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e08c40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e08c40* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140e08c40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140e08c40(void* context, Entry140e08c40** item)
{
    EntryManager140e08c40* manager = DAT_1438ccfd0;
    Entry140e08c40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e08c40

// @f4 0x140e08c90
namespace f4m_140e08c90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e08c90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e08c90

// @f4 0x140e08d10
namespace f4m_140e08d10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e08d10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e08d10

// @f4 0x140e08d60
namespace f4m_140e08d60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e08d60(ManagedObject* const& object)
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
}   // namespace f4m_140e08d60

// @f4 0x140e08e20
namespace f4m_140e08e20 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140e08e20(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e08e20

// @f4 0x140e08e60
namespace f4m_140e08e60 {
void FUN_1400115b0(void* apArg1);

int FUN_140e08e60(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140e08e60

// @f4 0x140e08e90
namespace f4m_140e08e90 {
uint64_t FUN_1402f7c20(uint64_t);

bool FUN_140e08e90(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint32_t value131 = *reinterpret_cast<const uint32_t*>(value91 + 0x38);
    if (!((value131 - 1) > 5)) {
        const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value61);
        FUN_1402f7c20(value231);
    }
    const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value61);
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value311);
    return value361 == static_cast<uint64_t>(0);
}
}   // namespace f4m_140e08e90
