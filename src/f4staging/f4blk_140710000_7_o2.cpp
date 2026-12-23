// src/f4staging/f4blk_140710000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x140717010
namespace f4m_140717010 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned char u10;
};

extern void* DAT_142cfb530[];

Object* FUN_140717010(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = auiArg1;
	apThis->u10 = 0;
	apThis->pVtable = DAT_142cfb530;
	return apThis;
}
}   // namespace f4m_140717010

// @f4 0x140717030
namespace f4m_140717030 {
struct Object
{
    uint8_t unknown000[8];
    void* unknown008;
    uint8_t unknown010;
};

struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual uint8_t unknown078(void* context, void* value);
};

void FUN_140717030(Object* object, Interface* index, void* context)
{
    if (object->unknown010 == 0)
        object->unknown010 = index->unknown078(context, object->unknown008);
}
}   // namespace f4m_140717030

// @f4 0x140717070
namespace f4m_140717070 {
struct Actor; // src: PDB 1.10.155
struct TESQuest; // src: PDB 1.10.155
struct BGSPackageDataList; // src: PDB 1.10.155
struct ActorPackage; // src: PDB 1.10.155
struct IVisitProcedures; // src: PDB 1.10.155

enum PROCESS_TYPE // src: PDB 1.10.155
{
};

int __cdecl FUN_140db8920(Actor *); // src: PDB 1.10.155

struct BGSProcessParams // src: PDB 1.10.155
{
  BGSProcessParams(
    Actor *arProcessingActor,
    ActorPackage *arActorPackage,
    TESQuest *apQuest,
    BGSPackageDataList *aPackageData,
    bool abEvaluateConditions,
    IVisitProcedures *arVisitor,
    float afSeconds,
    bool abPackageDone,
    bool abLoadIntoFurniture);

  Actor *rProcessingActor;          // +0x00
  TESQuest *pQuest;                 // +0x08
  BGSPackageDataList *PackageData;  // +0x10
  ActorPackage *rActorPackage;      // +0x18
  IVisitProcedures *rVisitor;       // +0x20
  float fSeconds;                   // +0x28
  PROCESS_TYPE eProcessLevel;       // +0x2c (4 bytes)
  bool bPackageDone;                // +0x30
  bool bEvaluateConditions;         // +0x31
  bool bContinueProcessing;         // +0x32
  bool bProcedureControlsSpeedAtPathEnd; // +0x33
  bool bLoadIntoFurniture;          // +0x34
};

BGSProcessParams::BGSProcessParams(
    Actor *arProcessingActor,
    ActorPackage *arActorPackage,
    TESQuest *apQuest,
    BGSPackageDataList *aPackageData,
    bool abEvaluateConditions,
    IVisitProcedures *arVisitor,
    float afSeconds,
    bool abPackageDone,
    bool abLoadIntoFurniture)
{
  PackageData = aPackageData;
  rProcessingActor = arProcessingActor;
  fSeconds = afSeconds;
  pQuest = apQuest;
  rActorPackage = arActorPackage;
  rVisitor = arVisitor;
  eProcessLevel = (PROCESS_TYPE)FUN_140db8920(arProcessingActor);
  bContinueProcessing = 0;
  bProcedureControlsSpeedAtPathEnd = 0;
  bPackageDone = abPackageDone;
  bEvaluateConditions = abEvaluateConditions;
  bLoadIntoFurniture = abLoadIntoFurniture;
}
}   // namespace f4m_140717070

// @f4 0x1407170e0
namespace f4m_1407170e0 {
struct OwnerState_1407170e0
{
    char reserved[0x30];
    bool dirty;
};

struct StateFlags_1407170e0
{
    OwnerState_1407170e0* owner;
    char reserved08[8];
    bool flagA;
    bool flagB;
    bool notifyOwner;
};

// src: reasoned name (sets both flags; marks the owner dirty when notification is on)
void StateFlags_SetBoth_1407170e0(StateFlags_1407170e0* state)
{
    state->flagA = true;
    state->flagB = true;
    if (state->notifyOwner)
        state->owner->dirty = true;
}
}   // namespace f4m_1407170e0

// @f4 0x140717100
namespace f4m_140717100 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void FUN_140717100(UnkObject* self) {
    self->unk10 = 1;
}
}   // namespace f4m_140717100

// @f4 0x140717110
namespace f4m_140717110 {
class DispatchInterface140717110_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_140717110(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140717110_16*>(arg2)->Invoke();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    return value3;
}
}   // namespace f4m_140717110

// @f4 0x140717160
namespace f4m_140717160 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140717160(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140717160

// @f4 0x1407171e0
namespace f4m_1407171e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407171e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407171e0

// @f4 0x140717270
namespace f4m_140717270 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140717270(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140717270

// @f4 0x140717290
namespace f4m_140717290 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140717290(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140717290

// @f4 0x1407172e0
namespace f4m_1407172e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407172e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407172e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407172e0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1407172e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1407172e0(void* context, Entry1407172e0** item)
{
    EntryManager1407172e0* manager = DAT_1438ccfd0;
    Entry1407172e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407172e0

// @f4 0x140717330
namespace f4m_140717330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140717330(ManagedObject* const& object)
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
}   // namespace f4m_140717330

// @f4 0x1407173a0
namespace f4m_1407173a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c93808;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407173a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c93808;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407173a0

// @f4 0x1407173f0
namespace f4m_1407173f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140716e10(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407173f0(void* apArg1, int apArg2)
{
    FUN_140716e10(apArg1, apArg2);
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
}   // namespace f4m_1407173f0

// @f4 0x140717500
namespace f4m_140717500 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140717500(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140717500

// @f4 0x140717550
namespace f4m_140717550 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140717550(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140717550

// @f4 0x1407175c0
namespace f4m_1407175c0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1407175c0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1407175c0

// @f4 0x140717620
namespace f4m_140717620 {
// FUN_140717620: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140717620;

class Checker_140717620 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140717620* a_item);  // 20
};

struct Callback_140717620 {
    bool*              result;   // 00
    Checker_140717620* checker;  // 08

    uint32_t FUN_140717620(void* a_key, Item_140717620* a_item);
};

uint32_t Callback_140717620::FUN_140717620(void* a_key, Item_140717620* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140717620

// @f4 0x140717660
namespace f4m_140717660 {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void FUN_141b0f450(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager DAT_1438cc980;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t DAT_1438cce00;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);

// src: reasoned name (memory context of this thread)
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: reasoned name (saves the thread's memory context and sets a new one until Restore)
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESObjectREFR;
class TESObjectCELL;

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: symbol map (PTYPE)
enum PTYPE
{
};

class TESPackage : public TESForm
{
public:
    static TESPackage* CreatePackage(PTYPE aPackageType);

    // src: symbol map (TESPackage::TESPackage); out of line
    TESPackage* FUN_140717820();
    void SetPackType(PTYPE aType);

    uint8_t pad20[0xc8 - 0x20];
};

// src: symbol map (DialoguePackage)
class DialoguePackage : public TESPackage
{
public:
    // src: symbol map (DialoguePackage::DialoguePackage); out of line
    DialoguePackage* FUN_14071f130();

    uint8_t padc8[0xe8 - 0xc8];
};

// src: symbol map (AlarmPackage)
class AlarmPackage : public TESPackage
{
public:
    // src: symbol map (AlarmPackage constructor); out of line
    AlarmPackage* FUN_140f51030();

    uint8_t padc8[0xe0 - 0xc8];
};

// src: symbol map (FleePackage)
class FleePackage : public TESPackage
{
public:
    // src: symbol map (FleePackage::FleePackage); out of line
    FleePackage* FUN_140f53c40(TESObjectREFR* apFleeFrom, TESObjectCELL* apCell, TESObjectREFR* apFleeTo);

    uint8_t padc8[0x100 - 0xc8];
};

// src: symbol map (TrespassPackage)
class TrespassPackage : public TESPackage
{
public:
    // src: symbol map (TrespassPackage::TrespassPackage); out of line
    TrespassPackage* FUN_140f5bc80();

    uint8_t padc8[0xe8 - 0xc8];
};

// src: symbol map (SpectatorPackage)
class SpectatorPackage : public TESPackage
{
public:
    // src: symbol map (SpectatorPackage::SpectatorPackage); out of line
    SpectatorPackage* FUN_140f591c0();

    uint8_t padc8[0x110 - 0xc8];
};

// src: PC_PDB_2019 0x140717660
TESPackage* TESPackage::CreatePackage(PTYPE aPackageType)
{
    FormTypeScope scope(0x70);
    TESPackage* package = 0;
    switch (aPackageType) {
    case 15:
    case 28: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(DialoguePackage));
        package = memory ? static_cast<DialoguePackage*>(memory)->FUN_14071f130() : 0;
        break;
    }
    case 21: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(AlarmPackage));
        package = memory ? static_cast<AlarmPackage*>(memory)->FUN_140f51030() : 0;
        break;
    }
    case 22: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(FleePackage));
        package = memory ? static_cast<FleePackage*>(memory)->FUN_140f53c40(0, 0, 0) : 0;
        break;
    }
    case 23: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(TrespassPackage));
        package = memory ? static_cast<TrespassPackage*>(memory)->FUN_140f5bc80() : 0;
        break;
    }
    case 24: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(SpectatorPackage));
        package = memory ? static_cast<SpectatorPackage*>(memory)->FUN_140f591c0() : 0;
        break;
    }
    case -1:
    case 9:
    case 17:
    case 45:
        break;
    default: {
        void* memory = GetMemoryManager().Allocate(sizeof(TESPackage), 0, false);
        package = memory ? static_cast<TESPackage*>(memory)->FUN_140717820() : 0;
        break;
    }
    }
    if (package)
        package->SetPackType(aPackageType);
    scope.Restore();
    return package;
}
}   // namespace f4m_140717660

// @f4 0x140717820
namespace f4m_140717820 {
struct Member50
{
	char data[0x10];
};

struct Member60
{
	char data[0x18];
};

struct Member78
{
	char data[0x18];
};

struct Member90
{
	char data[0x18];
};

struct Membera8
{
	char data[0x1c];
};

struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x35];
	Member50 k50;
	Member60 k60;
	Member78 k78;
	Member90 k90;
	Membera8 ka8;
	unsigned int uc4;
};
void FUN_140151e30(Object* apThis);
extern void* DAT_142cfb9e8[];
void FUN_140728e90(void* apThis);
void FUN_14072aa00(void* apThis);
void FUN_140725120(void* apThis);
void FUN_140718fe0(Object* apThis);

Object* FUN_140717820(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->pVtable = DAT_142cfb9e8;
	FUN_140728e90(&apThis->k50);
	FUN_14072aa00(&apThis->k60);
	FUN_140725120(&apThis->k78);
	FUN_140725120(&apThis->k90);
	FUN_140725120(&apThis->ka8);
	apThis->uc4 = 0;
	apThis->u1a = 0x52;
	FUN_140718fe0(apThis);
	return apThis;
}
}   // namespace f4m_140717820

// @f4 0x140717890
namespace f4m_140717890 {
struct Object;
struct Type_1458cf080;
struct Type_145a73360;

struct Member50_Object
{
	char data[0x10];
};

struct Member60_Object
{
	char data[0x18];
};

struct Member78_Object
{
	char data[0x18];
};

struct Member90_Object
{
	char data[0x18];
};

struct Membera8_Object
{
	char data[0x1c];
};

struct Object
{
	void** pVtable;
	char pad08[0xc];
	unsigned int u14;
	char pad18[0x8];
	unsigned int u20;
	unsigned char u24;
	char pad25[0x2b];
	Member50_Object k50;
	Member60_Object k60;
	Member78_Object k78;
	Member90_Object k90;
	Membera8_Object ka8;
	unsigned int uc4;
};

struct Type_1458cf080
{
	char pad00[0x100d];
	unsigned char u100d;
};

struct Type_145a73360
{
	char pad00[0x360];
	unsigned int u360;
};

extern Type_1458cf080* DAT_1458cf080;
extern Type_145a73360* DAT_145a73360;
extern unsigned __int64 DAT_1458cee98;
extern void* DAT_142cfb9e8[];
void FUN_140f06e10(unsigned __int64, Object*);
unsigned char FUN_14011b060(Type_1458cf080*, unsigned int);
void FUN_1407190d0(Object*);
void FUN_140725150(void*);
void FUN_14072aa20(void*);
void FUN_140728ef0(void*);
void FUN_140152030(Object*);

void FUN_140717890(Object* apThis)
{
	apThis->pVtable = DAT_142cfb9e8;
	Type_1458cf080* v0;
	v0 = DAT_1458cf080;
	if (!DAT_1458cf080->u100d)
	{
	++apThis->uc4;
	if (((unsigned char)(DAT_145a73360->u360 >> 1) & 1) || apThis->u24 != 0x1a)
	{
	FUN_140f06e10(DAT_1458cee98, apThis);
	}
	--apThis->uc4;
	v0 = DAT_1458cf080;
	}
	unsigned char r1 = FUN_14011b060(v0, apThis->u14);
	if ((unsigned char)r1)
	{
	apThis->u20 = apThis->u20 & 0xfffff7ff;
	}
	FUN_1407190d0(apThis);
	FUN_140725150(&apThis->ka8);
	FUN_140725150(&apThis->k90);
	FUN_140725150(&apThis->k78);
	FUN_14072aa20(&apThis->k60);
	FUN_140728ef0(&apThis->k50);
	FUN_140152030(apThis);
}
}   // namespace f4m_140717890

// @f4 0x140717950
namespace f4m_140717950 {
struct FormRegistry;
extern FormRegistry* DAT_1458cf080;
bool FUN_14011b060(FormRegistry* registry, uint32_t formId);

struct RuntimeForm
{
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void MarkChanged(uint32_t changeMask);
    virtual void ClearChanged(uint32_t changeMask);

    uintptr_t unknown08;
    uint32_t unknown10;
    uint32_t formId;
    uintptr_t unknown18;
    uint32_t runtimeFlags;

    void FUN_140717950(bool enabled);
};

void RuntimeForm::FUN_140717950(bool enabled)
{
    if (enabled)
    {
        runtimeFlags |= 0x10000;
        if (!FUN_14011b060(DAT_1458cf080, formId))
            MarkChanged(0x40000000);
    }
    else
    {
        runtimeFlags &= ~0x10000u;
        if (!FUN_14011b060(DAT_1458cf080, formId))
            ClearChanged(0x40000000);
    }
}
}   // namespace f4m_140717950

// @f4 0x1407179d0
namespace f4m_1407179d0 {
struct PackageOptions {
    unsigned char formData[0x20];
    unsigned int flags;
    unsigned short packageType;
    unsigned char preferredSpeed;
    unsigned char interruptOverride;
    unsigned short interruptFlags;
    unsigned char scheduleData[0x3e];
    void* relatedPackage;
};

template<class T>
inline bool PackageFlag(T flags, unsigned int bit)
{
    return ((flags >> bit) & 1) != 0;
}

template<class T>
inline void SetPackageFlag(T& flags, unsigned int bit, bool enabled)
{
    T mask = static_cast<T>(1u << bit);
    if (enabled)
        flags |= mask;
    else
        flags &= static_cast<T>(~mask);
}

inline bool PackageFlagCleared(unsigned int flags, unsigned int bit)
{
    return !PackageFlag(flags, bit);
}

inline void SetInvertedPackageFlag(unsigned int& flags, unsigned int bit, bool enabled)
{
    if (!enabled)
        flags |= 1u << bit;
    else
        flags &= ~(1u << bit);
}

void FUN_1407179d0(PackageOptions& destination, const PackageOptions& source)
{
    SetPackageFlag(destination.interruptFlags, 0, PackageFlag(source.interruptFlags, 0));
    SetPackageFlag(destination.interruptFlags, 1, PackageFlag(source.interruptFlags, 1));
    SetPackageFlag(destination.interruptFlags, 2, PackageFlag(source.interruptFlags, 2));
    SetPackageFlag(destination.interruptFlags, 3, PackageFlag(source.interruptFlags, 3));
    SetPackageFlag(destination.interruptFlags, 4, PackageFlag(source.interruptFlags, 4));
    SetPackageFlag(destination.interruptFlags, 5, PackageFlag(source.interruptFlags, 5));
    SetPackageFlag(destination.interruptFlags, 6, PackageFlag(source.interruptFlags, 6));
    SetPackageFlag(destination.interruptFlags, 7, PackageFlag(source.interruptFlags, 7));
    SetPackageFlag(destination.interruptFlags, 8, PackageFlag(source.interruptFlags, 8));
    SetPackageFlag(destination.interruptFlags, 9, PackageFlag(source.interruptFlags, 9));
    SetPackageFlag(destination.interruptFlags, 10, PackageFlag(source.interruptFlags, 10));
    SetPackageFlag(destination.flags, 23, PackageFlag(source.flags, 23));
    SetPackageFlag(destination.flags, 20, PackageFlag(source.flags, 20));
    SetPackageFlag(destination.flags, 21, PackageFlag(source.flags, 21));
    SetPackageFlag(destination.flags, 13, PackageFlag(source.flags, 13));
    SetPackageFlag(destination.flags, 17, PackageFlag(source.flags, 17));
    SetInvertedPackageFlag(destination.flags, 27, PackageFlagCleared(source.flags, 27));
    destination.relatedPackage = source.relatedPackage;
    SetPackageFlag(destination.flags, 26, PackageFlag(source.flags, 26));
    SetPackageFlag(destination.flags, 22, PackageFlag(source.flags, 22));
    SetPackageFlag(destination.flags, 19, PackageFlag(source.flags, 19));
    SetPackageFlag(destination.flags, 18, PackageFlag(source.flags, 18));
    SetInvertedPackageFlag(destination.flags, 28, PackageFlagCleared(source.flags, 28));
    SetPackageFlag(destination.flags, 29, PackageFlag(source.flags, 29));
    destination.preferredSpeed = source.preferredSpeed;
}
}   // namespace f4m_1407179d0

// @f4 0x140717c60
namespace f4m_140717c60 {
struct Flags
{
	char pad00[0x20];
	unsigned char ucLow : 6;
	unsigned char ucField : 1;
};

bool FUN_140717c60(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140717c60

// @f4 0x140717c70
namespace f4m_140717c70 {
// FUN_140717c70: sets or clears flag 0x40 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_140717c70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void FUN_140717c70(bool a_set);
};

void Object_140717c70::FUN_140717c70(bool a_set)
{
    if (a_set) {
        flags |= 0x40;
    } else {
        flags &= ~0x40u;
    }
}
}   // namespace f4m_140717c70

// @f4 0x140717c90
namespace f4m_140717c90 {
struct FlagHolder {
    int unk00; int unk04; int unk08; int unk0c;
    int unk10; int unk14; int unk18; int unk1c;
    uint8_t : 7;
    uint8_t flag7 : 1;
    bool FUN_140717c90() const;
};

bool FlagHolder::FUN_140717c90() const {
    return flag7;
}
}   // namespace f4m_140717c90

// @f4 0x140717ca0
namespace f4m_140717ca0 {
// FUN_140717ca0: sets or clears flag 0x80 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_140717ca0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void FUN_140717ca0(bool a_set);
};

void Object_140717ca0::FUN_140717ca0(bool a_set)
{
    if (a_set) {
        flags |= 0x80;
    } else {
        flags &= ~0x80u;
    }
}
}   // namespace f4m_140717ca0

// @f4 0x140717cc0
namespace f4m_140717cc0 {
// src: RTTI
class TESPackage {
public:
    bool GetOncePerDay();

    uint8_t pad00[0x20];
    uint32_t flags;
};

// Bit 10 of the flags at +0x20.  src: modding community (Buffout 4 PDB)
bool TESPackage::GetOncePerDay()
{
    return ((flags >> 10) & 1) ? true : false;
}
}   // namespace f4m_140717cc0

// @f4 0x140717cd0
namespace f4m_140717cd0 {
// FUN_140717cd0: sets or clears flag 0x400 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_140717cd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void FUN_140717cd0(bool a_set);
};

void Object_140717cd0::FUN_140717cd0(bool a_set)
{
    if (a_set) {
        flags |= 0x400;
    } else {
        flags &= ~0x400u;
    }
}
}   // namespace f4m_140717cd0

// @f4 0x140717cf0
namespace f4m_140717cf0 {
// src: RTTI
class TESPackage {
public:
    bool GetIsCreated();

    uint8_t pad00[0x20];
    uint32_t flags;
};

// Bit 11 of the flags at +0x20.  src: modding community (Buffout 4 PDB)
bool TESPackage::GetIsCreated()
{
    return ((flags >> 11) & 1) ? true : false;
}
}   // namespace f4m_140717cf0

// @f4 0x140717d00
namespace f4m_140717d00 {
// The manager the range query runs through.  src: reasoned name
extern "C" void* DAT_1458cf080;

extern "C" bool FUN_14011b060(void* pManager, uint32_t uiValue);

// The object whose flag word is updated.  src: reasoned name
struct FlagOwner
{
    uint8_t  m_auGap00[0x14];
    uint32_t m_uiValue14;    // +0x14
    uint8_t  m_auGap18[0x08];
    uint32_t m_uiFlags20;    // +0x20
};

// Sets or clears the 0x800 flag when the object's id is in the reserved range.
// src: reasoned name
void FUN_140717d00(FlagOwner* self, uint8_t bEnable)
{
    if (FUN_14011b060(DAT_1458cf080, self->m_uiValue14))
    {
        if (bEnable)
            self->m_uiFlags20 |= 0x800;
        else
            self->m_uiFlags20 &= ~0x800;
    }
}
}   // namespace f4m_140717d00

// @f4 0x140717d60
namespace f4m_140717d60 {
struct Record_140717d60
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned int flags;
};

// src: reasoned - returns the inverse of flag bit twelve.
unsigned char IsTwelfthFlagClear(const Record_140717d60* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 12);
    return static_cast<unsigned char>(static_cast<unsigned char>(~bits) & 1ULL);
}
}   // namespace f4m_140717d60

// @f4 0x140717d80
namespace f4m_140717d80 {
struct Flags
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
};

void FUN_140717d80(Flags* object, bool enable)
{
    if (enable)
        object->unknown020 &= 0xffffefff;
    else
        object->unknown020 |= 0x1000;
}
}   // namespace f4m_140717d80

// @f4 0x140717da0
namespace f4m_140717da0 {
// src: RTTI
class TESPackage {
public:
    bool IsScriptPackage();

    uint8_t pad00[0x20];
    uint32_t flags;
};

// Bit 14 of the flags at +0x20.  src: modding community (Buffout 4 PDB)
bool TESPackage::IsScriptPackage()
{
    return ((flags >> 14) & 1) ? true : false;
}
}   // namespace f4m_140717da0

// @f4 0x140717db0
namespace f4m_140717db0 {
// FUN_140717db0: sets or clears flag 0x4000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_140717db0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void FUN_140717db0(bool a_set);
};

void Object_140717db0::FUN_140717db0(bool a_set)
{
    if (a_set) {
        flags |= 0x4000;
    } else {
        flags &= ~0x4000u;
    }
}
}   // namespace f4m_140717db0

// @f4 0x140717dd0
namespace f4m_140717dd0 {
// src: RTTI
class TESPackage {
public:
    bool IsNeverToRun();

    uint8_t pad00[0x20];
    uint32_t flags;
};

// Bit 15 of the flags at +0x20.  src: modding community (Buffout 4 PDB)
bool TESPackage::IsNeverToRun()
{
    return ((flags >> 15) & 1) ? true : false;
}
}   // namespace f4m_140717dd0

// @f4 0x140717ee0
namespace f4m_140717ee0 {
class PackageLocation;

struct PACKAGE_DATA {
    uint32_t iPackFlags;        // 0x00
    uint8_t cPackType;          // 0x04
    uint8_t unk05[0xb];
};

class TESPackageData {
public:
    virtual ~TESPackageData();
};

class TESPackageDataLocation : public TESPackageData {
public:
    PackageLocation* pLocation;     // 0x08
};

class TESPackageDataSecondLocation : public TESPackageData {
public:
    uint64_t unk08;
    PackageLocation* pLocation;     // 0x10
};

class TESPackageDataTwoLocations : public TESPackageData {
public:
    uint64_t unk08;
    uint64_t unk10;
    PackageLocation* pLocation2;    // 0x18
};

class TESPackage {
public:
    PackageLocation* GetPackageSecondLocation();

    uint8_t unk00[0x20];
    PACKAGE_DATA PackData;          // 0x20
    TESPackageData* pPackData;      // 0x30
};

// src: PC_PDB_2019 0x140717ee0
PackageLocation* TESPackage::GetPackageSecondLocation()
{
    if (pPackData && (PackData.cPackType == 15 || PackData.cPackType == 28))
        return static_cast<TESPackageDataTwoLocations*>(pPackData)->pLocation2;
    if (pPackData && PackData.cPackType == 3)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 2)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 9)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 8)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 1)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 16)
        return static_cast<TESPackageDataSecondLocation*>(pPackData)->pLocation;
    return 0;
}
}   // namespace f4m_140717ee0

// @f4 0x140717f60
namespace f4m_140717f60 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

// src: symbol map (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
};

class TESPackageData;

class TESPackage : public TESForm
{
public:
    PackageLocation* GetPackageSecondLocation();
    PackageLocation* GetPackageSearchLocation();

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
};

// src: PC_PDB_2019 0x140717f60
PackageLocation* TESPackage::GetPackageSearchLocation()
{
    switch (PackData.cPackType) {
    case 0:
    case 12:
    case 17:
    case 28:
        return pPackLoc;
    case 2:
    case 3:
    case 8:
    case 16:
        {
            PackageLocation* location = GetPackageSecondLocation();
            if (location && location->GetLocType() == 7)
                return pPackLoc;
        }
        return GetPackageSecondLocation();
    }
    return 0;
}
}   // namespace f4m_140717f60
