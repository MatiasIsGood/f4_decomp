// src/f4staging/f4blk_1409e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <emmintrin.h>

// @f4 0x1409ed0d0
namespace f4m_1409ed0d0 {
class IdTarget;

// src: modding community (TESForm: formID at +0x14)
struct TESForm {
    char unk00[0x14];
    uint32_t formID;  // 14
};

void FUN_14024c670(IdTarget* target, uint32_t* key, uint32_t* value);  // records the id

// src: reasoned name. A visitor recording the id of each form into its target.
struct RecordFormIdVisitor {
    uint32_t FUN_1409ed0d0(TESForm* const& form);

    IdTarget* target;  // 00
};

// Records a non-null form's id (as both key and value) and asks for the next form.
uint32_t RecordFormIdVisitor::FUN_1409ed0d0(TESForm* const& form)
{
    if (form) {
        uint32_t id = form->formID;
        FUN_14024c670(target, &id, &id);
    }
    return 1;
}
}   // namespace f4m_1409ed0d0

// @f4 0x1409ed120
namespace f4m_1409ed120 {
struct Form;
extern Form *FUN_140152c90(unsigned id);
void FUN_141b10830(unsigned *, const void *, unsigned);
struct FormSet;
void FUN_1409f6220(FormSet *);
struct FormSet {
  struct Entry {
    Entry(Form *value, Entry *link) : key(value), next(link) {}
    Form *key;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned hash(Form *key) {
    unsigned result;
    FUN_141b10830(&result, key, 0);
    return result;
  }
  Entry *bucket(unsigned value) const {
    return entries + (static_cast<size_t>(value) & (capacity - 1));
  }
  bool contains(Entry *p, Form *key) const {
    do {
      if (p->key == key)
        return true;
      p = p->next;
    } while (p != sentinel);
    return false;
  }
};
struct FormPair {
  unsigned first, second;
  bool operator==(const FormPair &b) const {
    return first == b.first && second == b.second;
  }
};
struct FormReader;
struct LoadContext {
  FormReader *reader;
};
bool FUN_140248390(FormReader *, unsigned *);
extern FormSet DAT_143759a98, DAT_143759ac8;
extern FormPair *DAT_145a5f958;
extern unsigned DAT_145a5f968;
int FUN_1409ed120(LoadContext *context, FormPair *pair) {
  if (FUN_140248390(context->reader, &pair->first)) {
    Form *form = FUN_140152c90(pair->second);
    if (form) {
      if (FUN_140248390(context->reader, &pair->second)) {
        unsigned value = DAT_143759a98.hash(form);
        for (;;) {
          FormSet::Entry *cells = DAT_143759a98.entries;
          if (cells) {
            unsigned mask = DAT_143759a98.capacity - 1;
            FormSet::Entry *home = DAT_143759a98.bucket(value);
            if (!home->next) {
              new (home) FormSet::Entry(form, DAT_143759a98.sentinel);
              --DAT_143759a98.freeCount;
              break;
            }
            if (DAT_143759a98.contains(home, form))
              break;
            FormSet::Entry *slot = 0;
            if (DAT_143759a98.freeCount) {
              do {
                DAT_143759a98.freeIndex = (DAT_143759a98.freeIndex - 1) & mask;
                FormSet::Entry *entry = cells + DAT_143759a98.freeIndex;
                if (!entry->next)
                  slot = entry;
              } while (!slot);
              --DAT_143759a98.freeCount;
              FormSet::Entry *prev =
                  cells + (size_t(DAT_143759a98.hash(home->key)) &
                           (DAT_143759a98.capacity - 1));
              if (home == prev) {
                new (slot) FormSet::Entry(form, home->next);
                home->next = slot;
              } else {
                while (prev->next != home)
                  prev = prev->next;
                memcpy_s(slot, sizeof(FormSet::Entry), home,
                         sizeof(FormSet::Entry));
                prev->next = slot;
                home->next = DAT_143759a98.sentinel;
                home->key = form;
              }
              break;
            }
          }
          FUN_1409f6220(&DAT_143759a98);
        }
      }
      unsigned found = ~0u;
      for (unsigned i = 0; i < DAT_145a5f968 && found == ~0u; ++i)
        if (DAT_145a5f958[i] == *pair)
          found = i;
      if (found != ~0u) {
        unsigned value = DAT_143759ac8.hash(form);
        for (;;) {
          FormSet::Entry *cells = DAT_143759ac8.entries;
          if (cells) {
            unsigned mask = DAT_143759ac8.capacity - 1;
            FormSet::Entry *home =
                cells + (size_t(value) & static_cast<size_t>(mask));
            if (!home->next) {
              new (home) FormSet::Entry(form, DAT_143759ac8.sentinel);
              --DAT_143759ac8.freeCount;
              break;
            }
            if (DAT_143759ac8.contains(home, form))
              break;
            FormSet::Entry *slot = 0;
            if (DAT_143759ac8.freeCount) {
              do {
                DAT_143759ac8.freeIndex = (DAT_143759ac8.freeIndex - 1) & mask;
                FormSet::Entry *entry =
                    DAT_143759ac8.entries + DAT_143759ac8.freeIndex;
                if (!entry->next)
                  slot = entry;
              } while (!slot);
              --DAT_143759ac8.freeCount;
              FormSet::Entry *prev =
                  cells + (size_t(DAT_143759ac8.hash(home->key)) &
                           (DAT_143759ac8.capacity - 1));
              if (home == prev) {
                new (slot) FormSet::Entry(form, home->next);
                home->next = slot;
              } else {
                while (prev->next != home)
                  prev = prev->next;
                memcpy_s(slot, sizeof(FormSet::Entry), home,
                         sizeof(FormSet::Entry));
                prev->next = slot;
                home->next = DAT_143759ac8.sentinel;
                home->key = form;
              }
              break;
            }
          }
          FUN_1409f6220(&DAT_143759ac8);
        }
      }
    }
  }
  return true;
}
}   // namespace f4m_1409ed120

// @f4 0x1409ed740
namespace f4m_1409ed740 {
extern unsigned char DAT_145a5f8a5;
void FUN_1409ecf00(int, int);

void FUN_1409ed740()
{
    FUN_1409ecf00(0, 0);
    DAT_145a5f8a5 = 1;
}
}   // namespace f4m_1409ed740

// @f4 0x1409ed820
namespace f4m_1409ed820 {
uint64_t FUN_1401414d0(uint64_t);
uint64_t FUN_1401412e0(uint64_t, uint64_t);
uint64_t FUN_1409f00d0(uint64_t, uint64_t);

extern unsigned char DAT_143759af8[];

uint32_t FUN_1409ed820(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    uint64_t localState3;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (value1 == 0) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x38);
    if ((static_cast<uint8_t>((value2 >> 2)) & 1) == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = FUN_1401414d0(value3);
    if (callResult1 == 0) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t callResult2 = FUN_1401412e0(callResult1, value5);
    if (callResult2 == 0) {
        return 1;
    }
    localState2 = (callResult2 + 8);
    if ((callResult2 + 8) == 0) {
        return 1;
    }
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value1 = value8;
    localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
    localState3 = reinterpret_cast<uintptr_t>(&localState1);
    FUN_1409f00d0(reinterpret_cast<uintptr_t>(DAT_143759af8), reinterpret_cast<uintptr_t>(&localState3));
    return 1;
}
}   // namespace f4m_1409ed820

// @f4 0x1409ed8d0
namespace f4m_1409ed8d0 {
// src: reasoned name. The object asked (vtable slot 1 answers for an argument).
class AnsweringObject {
public:
    virtual void V00();
    virtual bool Answer(void* argument, uint32_t mode);  // 08
};

// src: reasoned name. Holds the object asked.
struct AnsweringHolder {
    AnsweringObject* object;  // 00
};

// src: reasoned name. A visitor functor: where to store the answer and the holder of the object asked.
struct AnswerFunctor {
    bool* answer;              // 00
    AnsweringHolder* holder;   // 08
};

// src: reasoned name (one instance of a visitor template). Stores the object's answer for the argument; asks for the
// next one while the answer is false.
uint32_t FUN_1409ed8d0(AnswerFunctor* functor, void* argument)
{
    *functor->answer = functor->holder->object->Answer(argument, 0);
    return *functor->answer == false;
}
}   // namespace f4m_1409ed8d0

// @f4 0x1409ed920
namespace f4m_1409ed920 {
extern uint32_t DAT_1438cce04;  // the invalid handle

// src: reasoned name. The object whose part at +0x110 is updated.
struct HandlePartOwner {
    char unk000[0x110];
    char part[8];  // 110
};

void FUN_140c6b4c0(void* part, void* argument, uint32_t* handle, void* extra);  // updates the part

// src: reasoned name. A functor holding (through a pointer) the object.
struct HandlePartFunctor {
    HandlePartOwner** owner;  // 00
};

// src: reasoned name (one instance of a visitor template). Updates the owner's part for the argument with an invalid
// handle; always asks for the next one.
uint32_t FUN_1409ed920(HandlePartFunctor* functor, void* argument)
{
    uint32_t handle = DAT_1438cce04;
    FUN_140c6b4c0((*functor->owner)->part, argument, &handle, 0);
    return 1;
}
}   // namespace f4m_1409ed920

// @f4 0x1409ed970
namespace f4m_1409ed970 {

class TESForm
{
public:
    uint64_t unknown00, unknown08, unknown10;
    uint16_t unknown18;
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

// src: modding community; F4SE GameObjects.h
class TESObjectWEAP : public TESBoundObject
{
public:
    uint64_t unknown20, unknown28, unknown30, unknown38;
    uint64_t unknown40, unknown48, unknown50, unknown58;
    uint64_t unknown60, unknown68, unknown70, unknown78;
    uint64_t unknown80, unknown88, unknown90, unknown98;
    uint64_t unknownA0, unknownA8, unknownB0, unknownB8;
    uint64_t unknownC0, unknownC8, unknownD0, unknownD8;
    uint64_t unknownE0, unknownE8, unknownF0, unknownF8;
    uint64_t unknown100, unknown108, unknown110, unknown118;
    uint64_t unknown120, unknown128, unknown130, unknown138;
    uint64_t unknown140, unknown148, unknown150, unknown158;
    uint64_t unknown160, unknown168, unknown170, unknown178;
    uint64_t unknown180, unknown188, unknown190, unknown198;
    uint64_t unknown1A0, unknown1A8, unknown1B0, unknown1B8;
    uint64_t unknown1C0, unknown1C8, unknown1D0, unknown1D8;
    uint64_t unknown1E0, unknown1E8, unknown1F0;
    TESForm* addAmmoList;
};

class TBO_InstanceData
{
public:
    uint64_t unknown00, unknown08, unknown10, unknown18;
    uint64_t unknown20, unknown28, unknown30, unknown38;
    uint64_t unknown40, unknown48, unknown50, unknown58;
    TESForm* addAmmoList;
};

class BGSInventoryItem
{
public:
    TBO_InstanceData* GetInstanceData(unsigned int stackIndex) const;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
    BSTSmallArrayHeapAllocatorCore() : capacity(0), local(1) {}

    uint32_t capacity : 31;
    uint32_t local : 1;
    void* heapData;
    uint64_t inlineStorage;
};

struct RemovalData
{
    BSTSmallArrayHeapAllocatorCore allocation;
    BSTArrayBase array;
    TESForm* item;
    uint64_t count;
    __m128i extra;
    void* context;
};

class TESObjectREFR;
struct InventoryRemovalVtable
{
    void* precedingSlots[109];
    void (*RemoveItem)(TESObjectREFR*, TESForm**, RemovalData*);
};

class TESObjectREFR
{
public:
    void RemoveAllFromLeveledItem(TESForm* object);
    const BGSInventoryItem* GetInventoryItem(const TESBoundObject* object) const;

    InventoryRemovalVtable* vtable;
};

void FUN_141b10d00(BSTArrayBase* self);
void FUN_141b10fc0(BSTArrayBase* self);

struct BuildABotRemoval
{
    TESObjectREFR* workshop;
};

// src: reasoned name; removes the item selected by the build-a-bot callback
int RemoveBuildABotItem(const BuildABotRemoval* callback, TESForm* apObj)
{
    TESForm* removeData = apObj;
    if (removeData) {
        const uint8_t leveledItemForm = 0x38;
        const uint8_t weaponForm = 0x2b;
        if (removeData->formType == leveledItemForm) {
            callback->workshop->RemoveAllFromLeveledItem(removeData);
            return 1;
        }

        if (removeData->formType == weaponForm) {
            const TESObjectWEAP* object = static_cast<const TESObjectWEAP*>(removeData);
            const BGSInventoryItem* item = callback->workshop->GetInventoryItem(object);
            TBO_InstanceData* instance = item ? item->GetInstanceData(0) : nullptr;
            TESForm* leveledItem = instance ? instance->addAmmoList : object->addAmmoList;
            callback->workshop->RemoveAllFromLeveledItem(leveledItem);
        }

        RemovalData removal;
        FUN_141b10d00(&removal.array);
        TESObjectREFR* workshop = callback->workshop;
        removal.extra = _mm_setzero_si128();
        removal.item = removeData;
        removal.count = 1;
        removal.context = nullptr;
        TESForm* removedItem;
        workshop->vtable->RemoveItem(workshop, &removedItem, &removal);
        if (removal.allocation.local || removal.allocation.heapData) {
            removal.allocation.Deallocate();
            removal.array.size = 0;
        }
        FUN_141b10fc0(&removal.array);
    }
    return 1;
}
}   // namespace f4m_1409ed970

// @f4 0x1409eda90
namespace f4m_1409eda90 {
class TESForm {
public:
    char pad00[0x1A];
    uint8_t formType;
};

class TESContainer {
public:
    static bool ContainerCanHoldForm(const TESForm* apForm);
};

class BSScrapArrayAllocator {
public:
    void* pAllocator;
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void push_back(const T& arVal) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t idx = AddUninitialized(functor, this->uiCapacity, sizeof(T));
        if (idx != static_cast<uint32_t>(-1)) {
            T* slot = static_cast<T*>(this->pData) + idx;
            if (slot) {
                ::new (slot) T(arVal);
            }
        }
    }
};

struct InnerLambda {
    TESForm** apObj;
    BSTArray<TESForm*, BSScrapArrayAllocator>* pArray;
    bool* pAdded;
};

struct SetShim {
    InnerLambda* pLambda;
};

extern "C" {
extern char DAT_143759af8[];
void FUN_1409f0190(void* pSet, SetShim* pShim);
}

// src: PC_PDB_2019 0x1409eda90
struct BuildABotFormCollector {
    BSTArray<TESForm*, BSScrapArrayAllocator>* pArray;

    uint32_t operator()(TESForm* apObj) const {
        if (apObj && TESContainer::ContainerCanHoldForm(apObj)) {
            bool added = false;
            if (apObj->formType == 0x2B) {
                InnerLambda inner = { &apObj, pArray, &added };
                SetShim shim = { &inner };
                FUN_1409f0190(DAT_143759af8, &shim);
                if (added) {
                    return 1;
                }
            }
            pArray->push_back(apObj);
        }
        return 1;
    }
};

uint32_t (BuildABotFormCollector::*g_ForceEmit)(TESForm*) const = &BuildABotFormCollector::operator();
}   // namespace f4m_1409eda90

// @f4 0x1409edc20
namespace f4m_1409edc20 {
// The polymorphic query object stored inline at offset 0x158 of the inner
// object.  Its second virtual slot is the predicate tested below.
struct Query158 {
    virtual void Unused();
    virtual bool Evaluate(void* context, void* reserved);
};

struct Inner158 {
    char pad[0x158];
    Query158 query;
};

struct Level0 {
    Inner158* inner;
};

// Receiver of FUN_1409edc20: three pointers.
struct Holder {
    Level0* level0;
    void* array;
    bool* flag;
};

extern "C" void FUN_1409f55c0(void* array, uint32_t index, void* source);

bool FUN_1409edc20(Holder* self, void* context)
{
    if (self->level0->inner->query.Evaluate(context, 0)) {
        FUN_1409f55c0(self->array, 0, self->level0);
        *self->flag = true;
    }
    return !*self->flag;
}
}   // namespace f4m_1409edc20

// @f4 0x1409edc80
namespace f4m_1409edc80 {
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
bool FUN_1409edc80(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409edc80

// @f4 0x1409edd00
namespace f4m_1409edd00 {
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
bool FUN_1409edd00(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409edd00

// @f4 0x1409edd80
namespace f4m_1409edd80 {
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
bool FUN_1409edd80(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409edd80

// @f4 0x1409ede10
namespace f4m_1409ede10 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409ede10 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409ede10 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409ede10* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1409ede10* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409ede10(void* context, Entry1409ede10** item)
{
    EntryManager1409ede10* manager = DAT_1438ccfd0;
    Entry1409ede10* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409ede10

// @f4 0x1409ede60
namespace f4m_1409ede60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409ede60(ManagedObject* const& object)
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
}   // namespace f4m_1409ede60

// @f4 0x1409edee0
namespace f4m_1409edee0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409edee0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409edee0

// @f4 0x1409edf00
namespace f4m_1409edf00 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409edf00(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409edf00

// @f4 0x1409edf30
namespace f4m_1409edf30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409edf30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409edf30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409edf30* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1409edf30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409edf30(void* context, Entry1409edf30** item)
{
    EntryManager1409edf30* manager = DAT_1458cd0a0;
    Entry1409edf30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409edf30

// @f4 0x1409edf80
namespace f4m_1409edf80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409edf80(ManagedObject* const& object)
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
}   // namespace f4m_1409edf80
