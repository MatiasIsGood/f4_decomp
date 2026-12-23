// src/f4staging/f4blk_140340000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14034e010
namespace f4m_14034e010 {
struct FUN_14034e010_Object
{
    uint8_t       unk00[0x28];
    volatile long refCount; // 0x28
};

struct FUN_14034e010_Ptr
{
    FUN_14034e010_Ptr(const FUN_14034e010_Ptr& other) : object(other.object)
    {
        FUN_14034e010_Object* o = other.object;
        if (o)
            _InterlockedIncrement(&o->refCount);
        object = o;
    }
    FUN_14034e010_Object* object;
};

// Reasoned: constructor (owner, object reference, extra).
struct FUN_14034e010_Entry
{
    FUN_14034e010_Entry(void* owner, const FUN_14034e010_Ptr& object, void* extra);

    void*             owner;  // 0x00
    FUN_14034e010_Ptr object; // 0x08
    void*             extra;  // 0x10
};

FUN_14034e010_Entry::FUN_14034e010_Entry(void* o, const FUN_14034e010_Ptr& p, void* e) : owner(o), object(p), extra(e)
{
}
}   // namespace f4m_14034e010

// @f4 0x14034e040
namespace f4m_14034e040 {
// BSHandleRefObject: the low 10 bits of refCount are the count; slot 1 deletes it.
struct HandleRefObject14034e040 {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// An object whose handle-refcounted base sits at +0x20.
struct Object14034e040 {
    char pad00[0x20];
    HandleRefObject14034e040 handleRef;  // 20
};

struct Holder14034e040 {
    void* vftable;            // 00
    Object14034e040* object;  // 08

    void FUN_14034e040();
};

// Drop the reference to the held object.
void Holder14034e040::FUN_14034e040()
{
    if (object != NULL)
    {
        HandleRefObject14034e040* handleRef = &object->handleRef;
        if ((_InterlockedDecrement(&handleRef->refCount) & 0x3ff) == 0)
        {
            handleRef->DeleteThis();
        }
    }
}
}   // namespace f4m_14034e040

// @f4 0x14034e070
namespace f4m_14034e070 {
class TESLeveledList
{
public:
    bool HasObject(unsigned int aiFormID);
};

struct Entry_14034e070
{
    char pad00[0x14];
    uint32_t id;                    // 0x14
    char pad18[2];
    uint8_t type;                   // 0x1a
    char pad1b[0x68 - 0x1b];
    TESLeveledList leveledList;     // 0x68
};

struct Link_14034e070
{
    char pad[8];
    Entry_14034e070* entry;         // 0x08
};

struct Slot_14034e070
{
    char pad[0x14];
    uint32_t id;                    // 0x14
};

struct Inner_14034e070
{
    char pad[0x5f8];
    Slot_14034e070* slot;           // 0x5f8
};

struct Functor_14034e070;

struct List_14034e070
{
    void FUN_140355210(Functor_14034e070* functor);
    void* head;
};

struct Registry_14034e070
{
    char pad[8];
    List_14034e070 list;            // 0x08
};

struct Functor_14034e070
{
    bool* result;
    uint32_t* id;
};


class Owner_14034e070
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual Registry_14034e070* GetRegistry();      // 0x220

    bool FUN_14034e070(uint32_t id);

    char pad08[0xd0];
    Link_14034e070** items;         // 0xd8
    uint32_t count;                 // 0xe0
    char pad0e4[0x1b8 - 0xe4];
    Inner_14034e070* inner;         // 0x1b8
};

bool Owner_14034e070::FUN_14034e070(uint32_t id)
{
    Slot_14034e070* slot = inner->slot;
    if (!slot || slot->id != id)
    {
        int missing = 1;
        for (uint32_t i = 0; i < count; ++i)
        {
            Entry_14034e070* entry = items[i]->entry;
            if (entry->id == id || (entry->type == 0x38 && entry->leveledList.HasObject(id)))
            {
                missing = 0;
                i = count;
            }
            else
                missing = 1;
        }
        if (missing)
        {
            bool result = false;
            Functor_14034e070 functor = { &result, &id };
            Registry_14034e070* registry = GetRegistry();
            registry->list.FUN_140355210(&functor);
            return result;
        }
    }
    return true;
}
}   // namespace f4m_14034e070

// @f4 0x14034e460
namespace f4m_14034e460 {
class TESForm {
public:
  char pad00[0x14];
  unsigned int formID;
  char pad18[2];
  unsigned char formType;
};
class TESRace : public TESForm {};
class IRaceSubGraphDataFunctor;
struct SubgraphIdentifier;
template <class T> class BSTScrapSet;

class BGSAnimationSubGraphDataSingleton {
public:
  void ForEachDataOfRace(unsigned int auiRaceFormID,
                         IRaceSubGraphDataFunctor &arFunctor) const throw();
};
extern BGSAnimationSubGraphDataSingleton *DAT_1458ced70;


class BSScrapArrayAllocator {
public:
  void Deallocate() throw();
  void *heap;
  void *data;
  unsigned int capacity;
};

extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern bool FUN_141b10d50(BSTArrayBase *, void *, unsigned int, unsigned int) throw();
extern const void *DAT_142c49db8[]; // BSTArrayAllocatorFunctor<BSScrapArrayAllocator>
extern const void *DAT_142c818c0[]; // WeaponUtils::`anonymous'::CollectCalculationIdentifiers

struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};

template <class T> struct FormArrayT : BSTArrayHeapAllocator, BSTArrayBase {
  T *begin() const {
    if (!size)
      return 0;
    return static_cast<T *>(data);
  }
  T *end() const {
    if (!size)
      return 0;
    return static_cast<T *>(data) + size;
  }
};

class TESDataHandler {
public:
  char pad000[0x200];
  FormArrayT<TESForm *> raceArray;
  char pad218[0x470 - 0x218];
  FormArrayT<TESForm *> formArray;
};
extern TESDataHandler *DAT_1458cf080;

struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  ScrapArray(unsigned int n) {
    heap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(this);
    ScrapFunctor f = {DAT_142c49db8, this};
    FUN_141b10d50(this, &f, n, 8);
  }
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  ~ScrapArray() {
    clear();
    FUN_141b10fc0(this);
  }
};
extern unsigned int FUN_140354c50(ScrapArray *, TESRace *) throw();

struct CollectCalculationIdentifiers {
  const void *const *vtable;
  BSTScrapSet<SubgraphIdentifier> *set;
  ScrapArray *raceKeywordBaseArray;
};

struct FindLambda {
  ScrapArray *identifierA;
  bool *bfoundData;
  BSTScrapSet<SubgraphIdentifier> *set;
};
extern int FUN_1403530f0(FindLambda *, TESForm *) throw();

namespace WeaponUtils {
bool FindImportantWeaponSubgraphs(BSTScrapSet<SubgraphIdentifier> &arImportantIdentifiersA);
}

// src: PC_PDB_2019 0x14034e460
bool WeaponUtils::FindImportantWeaponSubgraphs(
    BSTScrapSet<SubgraphIdentifier> &arImportantIdentifiersA) {
  bool bfoundData = false;
  ScrapArray raceKeywordBaseArray(1);
  CollectCalculationIdentifiers collector;
  collector.vtable = DAT_142c818c0;
  collector.set = &arImportantIdentifiersA;
  collector.raceKeywordBaseArray = &raceKeywordBaseArray;
  {
    FormArrayT<TESForm *> &races = DAT_1458cf080->raceArray;
    auto it = races.begin();
    TESForm **end = races.end();
    for (; it != end; ++it) {
      TESForm *form = *it;
      if (form && form->formType == 0x11) {
        TESRace *race = static_cast<TESRace *>(form);
        FUN_140354c50(&raceKeywordBaseArray, race);
        DAT_1458ced70->ForEachDataOfRace(
            race->formID,
            reinterpret_cast<IRaceSubGraphDataFunctor &>(collector));
        raceKeywordBaseArray.clear();
      }
    }
  }
  ScrapArray identifierA(8);
  {
    FindLambda lambda = {&identifierA, &bfoundData, &arImportantIdentifiersA};
    FormArrayT<TESForm *> &forms = DAT_1458cf080->formArray;
    auto it = forms.begin();
    TESForm **end = forms.end();
    for (; it != end; ++it) {
      TESForm *form = *it;
      if (form && !FUN_1403530f0(&lambda, form))
        break;
    }
  }
  return bfoundData;
}
}   // namespace f4m_14034e460

// @f4 0x14034e670
namespace f4m_14034e670 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14034e670(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14034e670

// @f4 0x14034e6c0
namespace f4m_14034e6c0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14034e6c0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14034e6c0

// @f4 0x14034e730
namespace f4m_14034e730 {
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

int FUN_14034e730(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_14034e730

// @f4 0x14034e790
namespace f4m_14034e790 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_14034e790(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_14034e790

// @f4 0x14034e7e0
namespace f4m_14034e7e0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14034e7e0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14034e7e0

// @f4 0x14034e810
namespace f4m_14034e810 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14034e810(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_14034e810

// @f4 0x14034e890
namespace f4m_14034e890 {
void FUN_140141880();

void FUN_14034e890(void)
{
    FUN_140141880();
    return;
}
}   // namespace f4m_14034e890

// @f4 0x14034e8a0
namespace f4m_14034e8a0 {
class BGSModPropertyMod;
struct DamageTypeArray;  // list of (damage type, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb0];
    DamageTypeArray* damageTypes;  // +0xb0
};

class TESObjectWEAP
{
public:
    char m_pad[0x248];
    DamageTypeArray* damageTypes;  // +0x248 (the weapon's own instance data starts at +0x198)
};

// Applies one property mod to a (form, value) pair list, using the base object's list for multiplied mods.
void FUN_140155580(DamageTypeArray** list, const BGSModPropertyMod* mod, TESObjectWEAP* baseObject, DamageTypeArray* baseList, unsigned char rank);

// src: reasoned name. Setter of the "vdDamageTypeValues" weapon instance property (the string sits next to it
// in the property table).
void SetWeaponDamageTypeValuesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    FUN_140155580(&data->damageTypes, mod, baseWeapon, baseWeapon->damageTypes, rank);
}
}   // namespace f4m_14034e8a0

// @f4 0x14034e8d0
namespace f4m_14034e8d0 {
struct DamageTypeArray;  // list of (damage type, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb0];
    DamageTypeArray* damageTypes;  // +0xb0
};

// A typed property value: type 3 holds a pointer to a (form, value) pair list.
struct BGSModPropertyValue
{
    void SetPairList(void* value)
    {
        type = 3;
        p = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "vdDamageTypeValues" weapon instance property (the string sits next to it in the property table).
bool GetWeaponDamageTypeValuesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetPairList(data->damageTypes);
    return true;
}
}   // namespace f4m_14034e8d0

// @f4 0x14034e8f0
namespace f4m_14034e8f0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

struct ActorValueArray;  // list of (actor value, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb8];
    ActorValueArray* actorValues;  // +0xb8
};

class BGSModPropertyMod;

// Applies one property mod to a (form, value) pair list, using the base object's list for multiplied mods.
void FUN_140155580(ActorValueArray** list, const BGSModPropertyMod* mod, TESBoundObject* baseObject, ActorValueArray* baseList, unsigned char rank);

// src: reasoned name. Setter of the "vaActorValues" weapon instance property (the string sits next to it
// in the property table).
void SetWeaponActorValuesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    FUN_140155580(&data->actorValues, mod, baseObject, baseObject->GetBaseInstanceData()->actorValues, rank);
}
}   // namespace f4m_14034e8f0

// @f4 0x14034e960
namespace f4m_14034e960 {
struct ActorValueArray;  // list of (actor value, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb8];
    ActorValueArray* actorValues;  // +0xb8
};

// A typed property value: type 3 holds a pointer to a (form, value) pair list.
struct BGSModPropertyValue
{
    void SetPairList(void* value)
    {
        type = 3;
        p = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "vaActorValues" weapon instance property (the string sits next to it in the property table).
bool GetWeaponActorValuesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetPairList(data->actorValues);
    return true;
}
}   // namespace f4m_14034e960

// @f4 0x14034e980
namespace f4m_14034e980 {
void FUN_140073ab0();

void FUN_14034e980(void)
{
    FUN_140073ab0();
    return;
}
}   // namespace f4m_14034e980

// @f4 0x14034e990
namespace f4m_14034e990 {
void FUN_1402d6cf0();

void FUN_14034e990(void)
{
    FUN_1402d6cf0();
    return;
}
}   // namespace f4m_14034e990

// @f4 0x14034e9a0
namespace f4m_14034e9a0 {
class TESForm
{
public:
    virtual ~TESForm();

    bool IsTemporary() const { return (flags >> 14) & 1; }

    char m_pad[0x8];
    unsigned int flags;       // +0x10
    unsigned int formID;      // +0x14
    char m_pad18[0x2];
    unsigned char formType;   // +0x1a
};

class BGSAimModel : public TESForm
{
public:
    enum { kTypeID = 0x8d };  // AMDL
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

class TESObjectWEAP;

// One property mod: its value, then the operation bits.
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "paAimModel" weapon instance property (the string sits next to it in the
// property table): only an aim model form is taken; a temporary aim model the instance owned is deleted first.
void SetWeaponAimModelProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    TESForm* form = mod->value.form;
    if (form && form->formType == BGSAimModel::kTypeID)
    {
        BGSAimModel* oldAimModel = data->aimModel;
        if (oldAimModel && oldAimModel->IsTemporary())
            delete oldAimModel;
        data->aimModel = static_cast<BGSAimModel*>(form);
    }
}
}   // namespace f4m_14034e9a0

// @f4 0x14034ea00
namespace f4m_14034ea00 {
class TESForm
{
public:
    virtual ~TESForm();

    bool IsTemporary() const { return (flags >> 14) & 1; }

    char m_pad[0x8];
    unsigned int flags;       // +0x10
    unsigned int formID;      // +0x14
    char m_pad18[0x2];
    unsigned char formType;   // +0x1a
};

class BGSZoomData : public TESForm
{
public:
    enum { kTypeID = 0x92 };  // ZOOM
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* zoomData;  // +0x90
};

class TESObjectWEAP;

// One property mod: its value, then the operation bits.
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "pzZoomData" weapon instance property (the string sits next to it in the
// property table): only a zoom data form is taken; a temporary zoom data the instance owned is deleted first.
void SetWeaponZoomDataProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    TESForm* form = mod->value.form;
    if (form && form->formType == BGSZoomData::kTypeID)
    {
        BGSZoomData* oldZoomData = data->zoomData;
        if (oldZoomData && oldZoomData->IsTemporary())
            delete oldZoomData;
        data->zoomData = static_cast<BGSZoomData*>(form);
    }
}
}   // namespace f4m_14034ea00

// @f4 0x14034ea90
namespace f4m_14034ea90 {
struct Cls_14034ea90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Vtbl_14034ea90 {
    uint8_t unk00[0x2b8];
    void* (__fastcall* fn2b8)(void*);
};

struct Obj_14034ea90 {
    Vtbl_14034ea90* vtable;
};

struct Res_14034ea90 {
    uint8_t unk00[0x98];
    Cls_14034ea90* ptr98;
};

extern "C" void FUN_14034ea90(Cls_14034ea90* out, Obj_14034ea90* obj)
{
    if (obj == nullptr) {
        return;
    }
    Res_14034ea90* res = static_cast<Res_14034ea90*>(obj->vtable->fn2b8(obj));
    Cls_14034ea90* src = res->ptr98;
    if (src != nullptr) {
        out->unk00 = src->unk00;
        out->unk08 = src->unk08;
        out->unk10 = src->unk10;
        out->unk18 = src->unk18;
        out->unk20 = src->unk20;
        out->unk28 = src->unk28;
    }
}
}   // namespace f4m_14034ea90

// @f4 0x14034eb20
namespace f4m_14034eb20 {
// src: PC_PDB_2019 0x14034eb20
// WeaponProperties::`anonymous namespace'::GetOrCreateZoomData

extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

class BGSZoomData;
class MemoryManager
{
    friend class BGSZoomData;
protected:
    static void UpdateInitState(char* buffer, unsigned* state) throw();
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class TESForm
{
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void vslot30();
    virtual void vslot31();
    virtual void vslot32();
    virtual void vslot33();
    virtual void vslot34();
    virtual void vslot35();
    virtual void vslot36();
    virtual void vslot37();
    virtual void vslot38();
    virtual void vslot39();
    virtual void vslot40();
    virtual void vslot41();
    virtual void vslot42();
    virtual void vslot43();
    virtual void vslot44();
    virtual void vslot45();
    virtual void vslot46();
    virtual void vslot47();
    virtual void vslot48();
    virtual void vslot49();
    virtual void vslot50();
    virtual void vslot51();
    virtual void vslot52();
    virtual void vslot53();
    virtual void vslot54();
    virtual void vslot55();
    virtual void vslot56();
    virtual void vslot57();
    virtual void vslot58();
    virtual void vslot59();
    virtual void vslot60();
    virtual void vslot61();
    virtual void vslot62();
    virtual void vslot63();
    virtual void vslot64();
    virtual void SetSomething(uint32_t a, bool b);
    void SetTemporary() throw();

    uint8_t pad08[8];
    uint32_t flags;             // 0x10

    bool IsTemporaryFlag() const { return (flags >> 14) & 1; }
};

class BGSZoomData : public TESForm
{
public:
    BGSZoomData() throw();
    BGSZoomData(const BGSZoomData& other) throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(&DAT_1438cc980, (unsigned*)&DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    uint8_t pad[0x40 - 0x18];
};

struct InstanceData_14034eb20
{
    uint8_t pad00[0x90];
    BGSZoomData* pZoomData;     // 0x90
};

BGSZoomData* FUN_14034eb20(InstanceData_14034eb20* data)
{
    if (!data->pZoomData)
    {
        data->pZoomData = new BGSZoomData();
    }
    else if (!data->pZoomData->IsTemporaryFlag())
    {
        data->pZoomData = new BGSZoomData(*data->pZoomData);
    }
    data->pZoomData->SetTemporary();
    data->pZoomData->SetSomething(0, true);
    return data->pZoomData;
}
}   // namespace f4m_14034eb20

// @f4 0x14034ec10
namespace f4m_14034ec10 {
void FUN_140309ec0(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock140309e40
{
public:
    ScaleBlock140309e40() throw();
    ~ScaleBlock140309e40() throw() { FUN_140309ec0(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

// Copies one zoom data record into another.
ScaleBlock140309e40* FUN_140309e90(ScaleBlock140309e40* zoomData, const ScaleBlock140309e40* other) throw();

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock140309e40 data;   // +0x20
};

class TESObjectWEAP
{
public:
    char m_pad[0x228];
    BGSZoomData* zoomData;  // +0x228
};

class TBO_InstanceData;
class BGSModPropertyMod;

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* FUN_14034eb20(TBO_InstanceData* data) throw();

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank) throw();

// src: reasoned name. Setter of the "fZoomDataCameraOffsetX" weapon instance property (the string sits next to it
// in the property table): mods the instance's zoom camera offset, using the base weapon's zoom data for multiplied mods.
void SetWeaponZoomDataCameraOffsetXProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    ScaleBlock140309e40 baseData;
    if (baseWeapon && baseWeapon->zoomData)
        FUN_140309e90(&baseData, &baseWeapon->zoomData->data);
    float baseValue = baseData.cameraOffsetX;
    BGSZoomData* zoomData = FUN_14034eb20(data);
    zoomData->data.cameraOffsetX = FUN_1402fbc50(mod, zoomData->data.cameraOffsetX, baseValue, rank);
}
}   // namespace f4m_14034ec10

// @f4 0x14034ecc0
namespace f4m_14034ecc0 {
void FUN_140309ec0(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock140309e40
{
public:
    ScaleBlock140309e40() throw();
    ~ScaleBlock140309e40() throw() { FUN_140309ec0(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock140309e40 data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* zoomData;  // +0x90
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fZoomDataCameraOffsetX" weapon instance property (the string sits next to it
// in the property table): reads the instance's zoom data, or the zoom data defaults when it has none.
bool GetWeaponZoomDataCameraOffsetXProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    if (data->zoomData)
    {
        value->SetFloat(data->zoomData->data.cameraOffsetX);
    }
    else
    {
        ScaleBlock140309e40 defaults;
        value->SetFloat(defaults.cameraOffsetX);
    }
    return true;
}
}   // namespace f4m_14034ecc0

// @f4 0x14034ed20
namespace f4m_14034ed20 {
struct ScaleBlock140309e40;
void FUN_140309e90(ScaleBlock140309e40* dst, const ScaleBlock140309e40* src) throw();
void FUN_140309ec0(ScaleBlock140309e40* block) throw();

// 0x18-byte value block: ctor sets the leading float to 1.0, the rest to zero.
struct ScaleBlock140309e40
{
    ScaleBlock140309e40();
    ~ScaleBlock140309e40() { FUN_140309ec0(this); }
    ScaleBlock140309e40& operator=(const ScaleBlock140309e40& rhs)
    {
        FUN_140309e90(this, &rhs);
        return *this;
    }

    float    fScale;   // 00
    float    fOffset;  // 04
    uint64_t uiFlags;  // 08
    float    fValue;   // 10
    uint32_t uiExtra;  // 14
};

struct ScaleSource
{
    char                pad00[0x20];
    ScaleBlock140309e40 block;  // 20
};

struct ScaleOwner
{
    char         pad00[0x228];
    ScaleSource* pSource;  // 228
};

struct ScaledEntry
{
    char  pad00[0x30];
    float fValue;  // 30
};

struct ScaleModifier;
float FUN_1402fbc50(ScaleModifier* modifier, float current, float scale, uint8_t level) throw();

struct ScaleTarget;
ScaledEntry* FUN_14034eb20(ScaleTarget* target) throw();

void FUN_14034ed20(ScaleTarget* target, ScaleModifier* modifier, ScaleOwner* owner, uint8_t level)
{
    ScaleBlock140309e40 block;
    if (owner && owner->pSource)
        block = owner->pSource->block;
    float scale = block.fValue;
    ScaledEntry* entry = FUN_14034eb20(target);
    entry->fValue = FUN_1402fbc50(modifier, entry->fValue, scale, level);
}
}   // namespace f4m_14034ed20

// @f4 0x14034edd0
namespace f4m_14034edd0 {
void FUN_140309ec0(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock140309e40
{
public:
    ScaleBlock140309e40() throw();
    ~ScaleBlock140309e40() throw() { FUN_140309ec0(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock140309e40 data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* zoomData;  // +0x90
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fZoomDataCameraOffsetY" weapon instance property (the string sits next to it
// in the property table): reads the instance's zoom data, or the zoom data defaults when it has none.
bool GetWeaponZoomDataCameraOffsetYProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    if (data->zoomData)
    {
        value->SetFloat(data->zoomData->data.cameraOffsetY);
    }
    else
    {
        ScaleBlock140309e40 defaults;
        value->SetFloat(defaults.cameraOffsetY);
    }
    return true;
}
}   // namespace f4m_14034edd0

// @f4 0x14034ee30
namespace f4m_14034ee30 {
void FUN_140309ec0(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock140309e40
{
public:
    ScaleBlock140309e40() throw();
    ~ScaleBlock140309e40() throw() { FUN_140309ec0(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

// Copies one zoom data record into another.
ScaleBlock140309e40* FUN_140309e90(ScaleBlock140309e40* zoomData, const ScaleBlock140309e40* other) throw();

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock140309e40 data;   // +0x20
};

class TESObjectWEAP
{
public:
    char m_pad[0x228];
    BGSZoomData* zoomData;  // +0x228
};

class TBO_InstanceData;
class BGSModPropertyMod;

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* FUN_14034eb20(TBO_InstanceData* data) throw();

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank) throw();

// src: reasoned name. Setter of the "fZoomDataCameraOffsetZ" weapon instance property (the string sits next to it
// in the property table): mods the instance's zoom camera offset, using the base weapon's zoom data for multiplied mods.
void SetWeaponZoomDataCameraOffsetZProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    ScaleBlock140309e40 baseData;
    if (baseWeapon && baseWeapon->zoomData)
        FUN_140309e90(&baseData, &baseWeapon->zoomData->data);
    float baseValue = baseData.cameraOffsetZ;
    BGSZoomData* zoomData = FUN_14034eb20(data);
    zoomData->data.cameraOffsetZ = FUN_1402fbc50(mod, zoomData->data.cameraOffsetZ, baseValue, rank);
}
}   // namespace f4m_14034ee30

// @f4 0x14034eee0
namespace f4m_14034eee0 {
void FUN_140309ec0(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock140309e40
{
public:
    ScaleBlock140309e40() throw();
    ~ScaleBlock140309e40() throw() { FUN_140309ec0(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock140309e40 data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* zoomData;  // +0x90
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fZoomDataCameraOffsetZ" weapon instance property (the string sits next to it
// in the property table): reads the instance's zoom data, or the zoom data defaults when it has none.
bool GetWeaponZoomDataCameraOffsetZProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    if (data->zoomData)
    {
        value->SetFloat(data->zoomData->data.cameraOffsetZ);
    }
    else
    {
        ScaleBlock140309e40 defaults;
        value->SetFloat(defaults.cameraOffsetZ);
    }
    return true;
}
}   // namespace f4m_14034eee0

// @f4 0x14034ef40
namespace f4m_14034ef40 {
// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
struct ScaleBlock140309e40
{
    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock140309e40 data;   // +0x20
};

class TBO_InstanceData;
class TESObjectWEAP;

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        void* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* FUN_14034eb20(TBO_InstanceData* data) throw();

// src: reasoned name. Setter of the "eoZoomDataOverlay" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponZoomDataOverlayProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSZoomData* zoomData = FUN_14034eb20(data);
    if (zoomData && !(mod->operationFlags & 0x1800))
        zoomData->data.overlay = mod->value.i;
}
}   // namespace f4m_14034ef40

// @f4 0x14034ef70
namespace f4m_14034ef70 {
struct ZoomParameters
{
    float fieldOfViewMultiplier;
    uint32_t overlay;
    float cameraOffsetX;
    float cameraOffsetY;
    float cameraOffsetZ;
    float fieldOfViewOffset;
};

struct ZoomForm
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    uint32_t editorData;
    ZoomParameters parameters;
};

struct WeaponInstance
{
    const ZoomForm* GetZoomForm() const
    {
        const size_t zoomFormOffset = 0x90;
        return *reinterpret_cast<const ZoomForm* const*>(
            reinterpret_cast<const char*>(this) + zoomFormOffset);
    }
};

struct PropertyValue
{
    enum Type
    {
        Float,
        Integer
    };

    Type type;
    union
    {
        uint32_t integer;
        float decimal;
        void* object;
    };

    void SetInteger(uint32_t value)
    {
        type = Integer;
        integer = value;
    }
};

void FUN_140309e40(ZoomParameters* parameters);
void FUN_140309ec0(ZoomParameters* parameters);

bool FUN_14034ef70(const WeaponInstance* weapon, PropertyValue* result)
{
    const ZoomForm* zoom = weapon->GetZoomForm();
    if (zoom)
    {
        result->SetInteger(zoom->parameters.overlay);
    }
    else
    {
        ZoomParameters defaults;
        FUN_140309e40(&defaults);
        result->SetInteger(defaults.overlay);
        FUN_140309ec0(&defaults);
    }
    return true;
}
}   // namespace f4m_14034ef70

// @f4 0x14034efd0
namespace f4m_14034efd0 {
class TESForm
{
public:
    char m_pad[0x1a];
    unsigned char formType;  // +0x1a
};

class TESImageSpaceModifier : public TESForm
{
public:
    enum { kTypeID = 0x5d };  // IMAD
};

class BGSZoomData
{
public:
    char m_pad[0x38];
    TESImageSpaceModifier* imageSpaceModifier;  // +0x38
};

class TBO_InstanceData;
class TESObjectWEAP;

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* FUN_14034eb20(TBO_InstanceData* data) throw();

// src: reasoned name. Setter of the "pgZoomDataImageSpace" weapon instance property (the string sits next to it
// in the property table): a form value can only be set; anything but an image space modifier clears it.
void SetWeaponZoomDataImageSpaceProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSZoomData* zoomData = FUN_14034eb20(data);
    if (zoomData && !(mod->operationFlags & 0x1800))
    {
        TESForm* form = mod->value.form;
        zoomData->imageSpaceModifier = (form && form->formType == TESImageSpaceModifier::kTypeID) ? static_cast<TESImageSpaceModifier*>(form) : 0;
    }
}
}   // namespace f4m_14034efd0
