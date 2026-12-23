// src/f4staging/f4blk_140fe0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140fe9710
namespace f4m_140fe9710 {
bool FUN_140fe0300(void* object);

struct FlagsOwner122_140fe9710
{
    uint8_t unk000[0x122];
    uint8_t flags122;
};

struct StateHolder_140fe9710
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    uint8_t unkC8;
    uint8_t stateFlag;
};

struct Wrapper_140fe9710
{
    StateHolder_140fe9710* holder;
};

int FUN_140fe9710(Wrapper_140fe9710* wrapper, FlagsOwner122_140fe9710** source)
{
    FlagsOwner122_140fe9710* owner = *source;
    wrapper->holder->stateFlag = FUN_140fe0300(owner);
    if (wrapper->holder->stateFlag == 0)
    {
        uint8_t flags = (*source)->flags122;
        if ((flags & 2) == 0 && (flags & 4) == 0)
            return 1;
    }
    return 0;
}
}   // namespace f4m_140fe9710

// @f4 0x140fe9790
namespace f4m_140fe9790 {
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
bool FUN_140fe9790(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140fe9790

// @f4 0x140fe9810
namespace f4m_140fe9810 {
// The shared reference store, reached opaquely: this unit only uses the entry
// table that starts 0x200 bytes into it, and passes that table on by address.
extern "C" char* DAT_1438ccfd0;
void FUN_140006a20(void* table, void* entry, uint32_t identity);

// Files the slot's entry in the store's table under the owner's identity word.
// Nothing was consumed either way, so the answer is always false.
bool FUN_140fe9810(uint32_t* owner, void** slot)
{
    void* entry = *slot;

    if (entry)
        FUN_140006a20(DAT_1438ccfd0 + 0x200, entry, *owner);
    return false;
}
}   // namespace f4m_140fe9810

// @f4 0x140fe9890
namespace f4m_140fe9890 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fe9890(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fe9890

// @f4 0x140fe9940
namespace f4m_140fe9940 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140fe9940(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fe9940

// @f4 0x140fe9960
namespace f4m_140fe9960 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140fe9960(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fe9960

// @f4 0x140fe99b0
namespace f4m_140fe99b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fe99b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fe99b0

// @f4 0x140fe9a00
namespace f4m_140fe9a00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fe9a00(ManagedObject* const& object)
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
}   // namespace f4m_140fe9a00

// @f4 0x140fe9a60
namespace f4m_140fe9a60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fe9a60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fe9a60

// @f4 0x140fe9ab0
namespace f4m_140fe9ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fe9ab0(ManagedObject* const& object)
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
}   // namespace f4m_140fe9ab0

// @f4 0x140fe9b70
namespace f4m_140fe9b70 {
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
int FUN_140fe9b70(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140fe9b70

// @f4 0x140fe9bb0
namespace f4m_140fe9bb0 {
void FUN_1400115b0(void* apArg1);

int FUN_140fe9bb0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140fe9bb0

// @f4 0x140fe9bf0
namespace f4m_140fe9bf0 {
// src: PDB 1.10.155
struct TESForm {
    void* __vftable;              // +0x00
    char pad[0x12];
    unsigned char cFormType;      // +0x1a
};

// src: PDB 1.10.155
struct EquippedWeaponArrayHolder {
    void* pArray;                 // +0x00
};

// src: PDB 1.10.155
struct TBO_InstanceData {
    EquippedWeaponArrayHolder* dtr_TBO_InstanceData;  // +0x00
};

// src: PDB 1.10.155
struct BGSObjectInstance {
    TESForm* pObject;                 // +0x00
    TBO_InstanceData* spInstanceData; // +0x08
};

// src: PDB 1.10.155
struct EquippedItem {
    BGSObjectInstance Item;           // +0x00
};

extern "C" void FUN_1400115b0(void* array, const EquippedItem* item);

// <lambda_4d7d0ad265bbcd269abaa4feb1e52c4f>::operator()  // src: PDB 1.10.155
__int64 FUN_140fe9bf0(const EquippedItem* arEquippedItem, const EquippedItem* a2)
{
    const TESForm* itemForm = arEquippedItem->Item.pObject;
    const TESForm* weaponForm = a2->Item.pObject;
    unsigned char itemType = *(const unsigned char*)&itemForm->__vftable;
    if (weaponForm->cFormType == itemType)
    {
        TBO_InstanceData* instance = arEquippedItem->Item.spInstanceData;
        void* array = instance->dtr_TBO_InstanceData->pArray;
        FUN_1400115b0(array, a2);
    }
    return 1;
}
}   // namespace f4m_140fe9bf0

// @f4 0x140fe9c80
namespace f4m_140fe9c80 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject_140fe9c80 {
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer_140fe9c80 {
    ReferencedObject_140fe9c80* object;

    explicit ObjectPointer_140fe9c80(ReferencedObject_140fe9c80* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray_140fe9c80 : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t FUN_140fe9c80(ObjectPointerArray_140fe9c80* array, ReferencedObject_140fe9c80* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(ObjectPointer_140fe9c80));
    if (index != uint32_t(-1))
        new (static_cast<ObjectPointer_140fe9c80*>(array->data) + index) ObjectPointer_140fe9c80(object);
    return index;
}
}   // namespace f4m_140fe9c80

// @f4 0x140fe9cf0
namespace f4m_140fe9cf0 {
class TESObjectREFR;
class ScrapHeap;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
    Handle handle;
};

struct BSTObjectArenaScrapAllocBase {
    ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : public Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* write;
    T* read;
    uint32_t count;

    void* Reserve();

public:
    uint32_t size() const { return count; }

    T* Allocate(const T& value)
    {
        return ::new (Reserve()) T(value);
    }
};

template <class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T& lhs, const U& rhs) const;
};

template <class T, class Equal, class Allocator, class U, unsigned PageSize>
unsigned Find(const BSTObjectArena<T, Allocator, PageSize>& arena, const U& value, const Equal& equal);

template <class T, class Allocator, unsigned PageSize>
unsigned AddUnique(BSTObjectArena<T, Allocator, PageSize>& arena, const T& value);

// src: PC_PDB_2019 0x140fe9cf0
template <>
unsigned AddUnique<BSPointerHandle<TESObjectREFR>, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<BSPointerHandle<TESObjectREFR>, BSTObjectArenaScrapAlloc, 32>& arena,
    const BSPointerHandle<TESObjectREFR>& value)
{
    typedef BSPointerHandle<TESObjectREFR> Handle;
    const ArrayEqualFunctor<Handle, Handle> equal;
    unsigned index = Find(arena, value, equal);
    if (index == unsigned(-1)) {
        index = arena.size();
        arena.Allocate(value);
    }
    return index;
}
}   // namespace f4m_140fe9cf0

// @f4 0x140fe9d40
namespace f4m_140fe9d40 {
struct CommandOwner {
  virtual ~CommandOwner();
  virtual void DeleteThis();
  long references;
};
struct CommandAction {
  unsigned char data[0x78];
};
struct VATSCommand {
  long references;
  unsigned char state[12];
  CommandOwner *owner;
  void *context;
  CommandAction action;
  VATSCommand *linkedCommand;
};
struct CommandHeap;
extern CommandHeap DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_140fbfd40(CommandAction *);
extern void FUN_140fbdef0(CommandAction *);
extern void FUN_141b0f450(CommandHeap *, int *);
extern void FUN_141b0f2e0(CommandHeap *, void *, bool);

struct CommandList;
struct CommandIterator {
  VATSCommand **entry;
  CommandIterator(CommandList &list, unsigned index);
  CommandIterator(const CommandIterator &other) : entry(other.entry) {}
  ~CommandIterator() {}
  CommandIterator &operator=(const CommandIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const CommandIterator &rhs) const {
    return entry != rhs.entry;
  }
};
struct CommandList : BSTArrayHeapAllocator, BSTArrayBase {
  VATSCommand **entries() const { return static_cast<VATSCommand **>(data); }
};
inline CommandIterator::CommandIterator(CommandList &list, unsigned index) {
  entry = !list.size ? 0 : list.entries() + index;
}
struct CommandVisitor;
extern unsigned FUN_140fe8870(CommandVisitor *, VATSCommand **, bool *);
extern void FUN_140febcb0(CommandList *, unsigned, unsigned);

void FUN_140fe9d40(CommandList *list, CommandVisitor *visitor, bool unordered) {
  CommandIterator current(*list, 0u);
  unsigned action = 1;
  while (current != CommandIterator(*list, list->size) && action == 1) {
    bool erase = false;
    action = FUN_140fe8870(visitor, current.entry, &erase);
    if (erase) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(current.entry - list->entries());

        unsigned remaining = list->size - index - 1;
        unsigned move = remaining < 1 ? remaining : 1;
        VATSCommand *command = list->entries()[index];
        if (command) {
          if (command->references == 2 && command->linkedCommand == command)
            FUN_140fbfd40(&command->action);
          if (_InterlockedDecrement(&command->references) == 0) {
            FUN_140fbdef0(&command->action);
            CommandOwner *owner = command->owner;
            if (owner && _InterlockedDecrement(&owner->references) == 0)
              owner->DeleteThis();
            if (DAT_1438cce00 != 2)
              FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, command, false);
          }
        }
        list->MoveItems(list->data, index, list->size - move, move,
                        sizeof(command));
        --list->size;
        current = CommandIterator(*list, index);
      } else {
        VATSCommand **entries = list->entries();
        unsigned index = static_cast<unsigned>(current.entry - entries);
        if (list->size == 1) {
          if (list->data) {
            FUN_140febcb0(list, 0, 1);
            list->size = 0;
          }
        } else {
          VATSCommand **slot = list->entries() + index;
          for (unsigned n = 1; n; --n, ++slot) {
            VATSCommand *command = *slot;
            if (command) {
              if (command->references == 2 && command->linkedCommand == command)
                FUN_140fbfd40(&command->action);
              if (_InterlockedDecrement(&command->references) == 0) {
                FUN_140fbdef0(&command->action);
                CommandOwner *owner = command->owner;
                if (owner && _InterlockedDecrement(&owner->references) == 0)
                  owner->DeleteThis();
                if (DAT_1438cce00 != 2)
                  FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, command, false);
              }
            }
          }
          list->MoveItems(list->data, index, index + 1, list->size - index - 1,
                          sizeof(VATSCommand *));
          --list->size;
        }
        current = CommandIterator(*list, index);
      }
    } else {
      ++current.entry;
    }
  }
}
}   // namespace f4m_140fe9d40
