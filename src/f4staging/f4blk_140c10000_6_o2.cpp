// src/f4staging/f4blk_140c10000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <new>

// @f4 0x140c16040
namespace f4m_140c16040 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140c12d70(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140c16040(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140c12d70(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c16040

// @f4 0x140c160b0
namespace f4m_140c160b0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140c160b0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140c160b0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140c160b0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140c160b0 {
    explicit ReadLockGuard140c160b0(ReadWriteLock140c160b0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140c160b0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140c160b0* lock;
};

struct Collection140c160b0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140c160b0 lock;  // 78

    void FUN_140c160b0(void* argument);
};
// Work on the items with `argument`.
void FUN_140c16040(void* items, void* argument) throw();

// Run FUN_140c16040 on the items under the read lock.
void Collection140c160b0::FUN_140c160b0(void* argument)
{
    ReadLockGuard140c160b0 guard(&lock);
    FUN_140c16040(items, argument);
}
}   // namespace f4m_140c160b0

// @f4 0x140c16100
namespace f4m_140c16100 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool FUN_1401a6c20(Element* element, int flags);
extern int FUN_140c11f00(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (FUN_1401a6c20(element, 0)) {
        return FUN_140c11f00(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int FUN_140c16100(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140c16100

// @f4 0x140c16190
namespace f4m_140c16190 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140c16190 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140c16190* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140c16190* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140c16190 {
    explicit ReadLockGuard140c16190(ReadWriteLock140c16190* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140c16190() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140c16190* lock;
};

struct Collection140c16190 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140c16190 lock;  // 78

    void FUN_140c16190(void* argument);
};
// Work on the items with `argument`.
void FUN_140c16100(void* items, void* argument) throw();

// Run FUN_140c16100 on the items under the read lock.
void Collection140c16190::FUN_140c16190(void* argument)
{
    ReadLockGuard140c16190 guard(&lock);
    FUN_140c16100(items, argument);
}
}   // namespace f4m_140c16190

// @f4 0x140c161e0
namespace f4m_140c161e0 {
struct Item;
struct Context;

uint32_t FUN_140c12200(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140c161e0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140c12200(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140c161e0

// @f4 0x140c16250
namespace f4m_140c16250 {
struct Item;
struct Context;

uint32_t FUN_140c120f0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140c16250(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140c120f0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140c16250

// @f4 0x140c162c0
namespace f4m_140c162c0 {
// Each element is tested against two values carried by the caller's context.
int FUN_140c16350(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140c162c0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140c16350(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c162c0

// @f4 0x140c16350
namespace f4m_140c16350 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_140c16350(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140c16350(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140c16350

// @f4 0x140c16420
namespace f4m_140c16420 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140c12d70(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140c12d70(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140c16420(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140c16420

// @f4 0x140c164b0
namespace f4m_140c164b0 {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
class TESObjectREFR;
template<unsigned int Bits,unsigned int Flags>class BSUntypedPointerHandle {public:unsigned int value;};
template<class T,class Handle>class BSPointerHandle:public Handle {
public:BSPointerHandle(){}BSPointerHandle(const BSPointerHandle& other){value=other.value;}
 BSPointerHandle& operator=(const BSPointerHandle& other){value=other.value;return *this;}
};
class ExtraDataList {
public:
 void GetUniqueID(unsigned short&,unsigned int&)const;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > GetOriginalReference()const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;} T* get()const{return pPtr;}};
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {
public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;
};
class TESBoundObject:public TESForm {};
class BGSTerminal:public TESBoundObject {};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 bool IsFlag20Set()const{return ((usFlags>>5)&1)!=0;}
 };
 template<class F> BSContainer::ForEachResult ForEachStack(const F& func)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  for(const Stack* stack=spStackData.get();result==BSContainer::kContinue&&stack;stack=stack->spNextStack.get())
   result=func(*stack);
  return result;
 }
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};

namespace InventoryUserUIUtils {bool IsValidItem(const BGSInventoryItem&,unsigned int);}
struct InventoryDataVisitor;
class PipboyInventoryData {
 friend struct InventoryDataVisitor;
 void AddItemToData(const BGSInventoryItem*,const BGSInventoryItem::Stack*,unsigned int);
};
struct InventoryDataVisitor {
 PipboyInventoryData* owner;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  unsigned int index=0;
  return item.ForEachStack([&](const BGSInventoryItem::Stack& stack) {
   if(!stack.IsFlag20Set()&&InventoryUserUIUtils::IsValidItem(item,index)&&stack.uiCount>0)
    owner->AddItemToData(&item,&stack,index);
   ++index;
   return BSContainer::kContinue;
  });
 }
};
struct ContainerInventoryVisitor {
 BGSInventoryItem& item;InventoryDataVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140c164b0
// src: reasoned names for the inventory visitor and its captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerInventoryVisitor>(const ContainerInventoryVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_140c164b0

// @f4 0x140c16620
namespace f4m_140c16620 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* FUN_14008a430(Owner* owner);
void* FUN_140098fd0(Owner* owner);
void FUN_140c15f60(void* target, Output* output);
void FUN_140c13930(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void FUN_140c16620(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = FUN_14008a430(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                FUN_140c15f60(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = FUN_140098fd0(owner);
        }
        FUN_140c13930(output, value);
    }
}
}   // namespace f4m_140c16620

// @f4 0x140c166d0
namespace f4m_140c166d0 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* FUN_14008a430(Owner* owner);
void* FUN_140098fd0(Owner* owner);
void FUN_140c16250(void* target, Output* output);
void FUN_140c120f0(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void FUN_140c166d0(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = FUN_14008a430(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                FUN_140c16250(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = FUN_140098fd0(owner);
        }
        FUN_140c120f0(output, value);
    }
}
}   // namespace f4m_140c166d0

// @f4 0x140c16780
namespace f4m_140c16780 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock140c16780 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock140c16780* lock) throw();
void FUN_141b10bf0(EntryLock140c16780* lock) throw();

struct ReadLockGuard140c16780 {
    EntryLock140c16780* lock;
    ReadLockGuard140c16780(EntryLock140c16780* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard140c16780()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140c16780 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList140c16780 {
    uint8_t unk00[0x58];
    Entry140c16780* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140c16780 lock;

    inline Entry140c16780* Begin() { return !count ? 0 : entries; }
    inline Entry140c16780* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140c16780 {
    uint8_t unk00[0xf8];
    EntryList140c16780* list;
};

struct EntryVisitor140c16780;

bool FUN_1401a6c20(Entry140c16780* entry, void* filter) throw();
uint32_t FUN_140c11f00(EntryVisitor140c16780* visitor, Entry140c16780* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_140c16780(EntryOwner140c16780* owner, EntryVisitor140c16780* visitor)
{
    EntryList140c16780* list = owner->list;
    if (!list)
        return;
    ReadLockGuard140c16780 guard(&list->lock);
    struct { Entry140c16780* p; } it;
    it.p = list->Begin();
    Entry140c16780* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_140c11f00(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_140c16780

// @f4 0x140c16830
namespace f4m_140c16830 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// Form types.  src: modding community (CommonLibF4, name)
enum ENUM_FORM_ID {
    kNONE = 0
};

// src: RTTI
class PipboyInventoryData {
public:
    // PipboyInventoryData::RepopulateItemCardOnSection  // src: modding community (Buffout 4 PDB)
    void FUN_140c105b0(ENUM_FORM_ID type);
};

// A hash table: a set.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormTypeSet {
public:
    struct Entry {
        ENUM_FORM_ID key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<ENUM_FORM_ID,BSTScatterTableDefaultHashPolicy,BSTScatt  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140c16830(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_5fb977fcfb2515b7176882f7d5d7e881_>: fills the item card of each form type section again (the lambda's type has no name in C++).
struct SetWork5fb977fc {
    BSContainer::ForEachResult operator()(const ENUM_FORM_ID& key)
    {
        data->FUN_140c105b0(key);
        return BSContainer::kContinue;
    }

    PipboyInventoryData*& data;
};

// Calls the functor on each used entry until it says to stop.
template <>
void FormTypeSet::FUN_140c16830<SetWork5fb977fc>(SetWork5fb977fc& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140c16830

// @f4 0x140c16a40
namespace f4m_140c16a40 {
extern "C" int FUN_140c129f0(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140c16a40(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140c129f0(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140c16a40

// @f4 0x140c16ab0
namespace f4m_140c16ab0 {
extern "C" int FUN_140c139d0(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140c16ab0(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140c139d0(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140c16ab0

// @f4 0x140c16b20
namespace f4m_140c16b20 {
extern "C" int FUN_140c12560(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140c16b20(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140c12560(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140c16b20

// @f4 0x140c16b90
namespace f4m_140c16b90 {
extern "C" void* FUN_141b42740(void*, char const*);
extern "C" void FUN_141b427e0(void*);
extern "C" void* FUN_140c0f690(void*, void*, int, void*);
extern "C" char const* FUN_14069f7f0(void*);

struct PairEntry
{
    void* form;
    int value;
    int pad;
};

struct PairArray
{
    PairEntry* data;
    uint64_t pad8;
    uint32_t size;

    bool empty() const { return size == 0; }
    PairEntry* begin() const { return empty() ? 0 : data; }
    PairEntry* end() const { return empty() ? 0 : data + size; }
};

struct Lambda
{
    void* pOwner;
    void* pArray;

    void operator()(void* str, int value) const
    {
        FUN_140c0f690(pOwner, str, value, pArray);
    }
};

void FUN_140c16b90(Lambda const& arFunc, PairArray const* apPairs)
{
    if (!apPairs)
        return;
    for (PairEntry const& pair : *apPairs)
    {
        void* form = pair.form;
        int value = pair.value;
        if (form && *((uint8_t*)form + 0x1a) == 0x62)
        {
            char const* abbr = FUN_14069f7f0(form);
            if (abbr && *abbr)
            {
                uint64_t storage;
                void* str = FUN_141b42740(&storage, FUN_14069f7f0(form));
                arFunc(str, value);
                FUN_141b427e0(&storage);
            }
        }
    }
}
}   // namespace f4m_140c16b90

// @f4 0x140c16c50
namespace f4m_140c16c50 {
extern "C" int FUN_140c12330(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140c16c50(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140c12330(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140c16c50

// @f4 0x140c16cc0
namespace f4m_140c16cc0 {
extern "C" int FUN_140c11fb0(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140c16cc0(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140c11fb0(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140c16cc0

// @f4 0x140c16d30
namespace f4m_140c16d30 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

struct BGSInventoryItem;

namespace InventoryUserUIUtils {
// InventoryUserUIUtils::IsValidItem  // src: modding community (Buffout 4 PDB)
bool FUN_140aed530(BGSInventoryItem& item, uint32_t stackIndex);
}

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_3d2fbbf543270b37750d1a2d1c664e76_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_140c16d30(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// The Pip-Boy's copy of the player's inventory.  src: RTTI
class PipboyInventoryData {
public:
    // PipboyInventoryData::AddItemToData  // src: modding community (Buffout 4 PDB)
    void FUN_140c0d7b0(BGSInventoryItem* item, BGSInventoryItem::Stack* stack, uint32_t stackIndex);
};

// _lambda_3d2fbbf543270b37750d1a2d1c664e76_: adds each valid stack of an item to the Pip-Boy data (its type has no
// name in C++).
struct AddStacks3d2fbbf5 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if (!stack.IsFlag20() && InventoryUserUIUtils::FUN_140aed530(item, index) && stack.count > 0) {
            data->FUN_140c0d7b0(&item, &stack, index);
        }
        ++index;
        return BSContainer::kContinue;
    }

    BGSInventoryItem& item;
    uint32_t& index;
    PipboyInventoryData*& data;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::FUN_140c16d30<AddStacks3d2fbbf5>(AddStacks3d2fbbf5& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_140c16d30

// @f4 0x140c16da0
namespace f4m_140c16da0 {
// src: PC_PDB_2019 0x140c16da0
// BGSInventoryItem::ForEachStack<lambda> instantiated from PipboyInventoryData.cpp.
// Lambda-template target, written as FUN_140c16da0 taking a named functor.

class TESBoundObject;
class PipboyObject;
enum ENUM_FORM_ID : unsigned char {};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RP>
class BSTSmartPointer {
public:
	T* get() const { return pObject; }
	T* pObject;
};

class TESForm {
public:
	char pad00[0x1a];
	ENUM_FORM_ID formType;  // 1a
};

class BGSInventoryItem {
public:
	class Stack {
	public:
		void* vtbl;  // 00
		unsigned int uiRefCount;  // 08
		BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;  // 10
	};

	BSContainer::ForEachResult FUN_140c16da0(const struct ForEachStackFunctor& arFunctor) const;

	TESBoundObject* pObject;  // 00
	BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;  // 08
};

class PipboyInventoryData {
public:
	struct StackEntry {
		PipboyObject* pObject;
	};
	friend struct ForEachStackFunctor;

private:
	StackEntry* GetMergeableStackEntry(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack);
	void PopulateComparisonInfoForItem(ENUM_FORM_ID aeType, PipboyObject* apObject);
};

// Closure of the lambda: [this, &pItem]
struct ForEachStackFunctor {
	BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack) const {
		PipboyInventoryData::StackEntry* pEntry = pThis->GetMergeableStackEntry(rpItem, apStack);
		if (pEntry)
			pThis->PopulateComparisonInfoForItem(
				reinterpret_cast<TESForm*>(rpItem->pObject)->formType, pEntry->pObject);
		return BSContainer::kContinue;
	}
	PipboyInventoryData* pThis;
	const BGSInventoryItem*& rpItem;
};

BSContainer::ForEachResult BGSInventoryItem::FUN_140c16da0(const ForEachStackFunctor& arFunctor) const {
	BSContainer::ForEachResult eResult = BSContainer::kContinue;
	Stack* pStack = spStackData.get();
	do {
		if (!pStack)
			break;
		eResult = arFunctor(pStack);
		pStack = pStack->spNextStack.get();
	} while (eResult == BSContainer::kContinue);
	return eResult;
}
}   // namespace f4m_140c16da0

// @f4 0x140c16e00
namespace f4m_140c16e00 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

struct BGSInventoryItem;

namespace InventoryUserUIUtils {
// InventoryUserUIUtils::IsValidItem  // src: modding community (Buffout 4 PDB)
bool FUN_140aed530(BGSInventoryItem& item, uint32_t stackIndex);
}

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_f61abdd64f98f3dd697c4165d71befde_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_140c16e00(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// The Pip-Boy's copy of the player's inventory.  src: RTTI
class PipboyInventoryData {
public:
    // PipboyInventoryData::AddItemToData  // src: modding community (Buffout 4 PDB)
    void FUN_140c0d7b0(BGSInventoryItem* item, BGSInventoryItem::Stack* stack, uint32_t stackIndex);
};

// _lambda_f61abdd64f98f3dd697c4165d71befde_: counts the stacks of an item and adds each valid one to the Pip-Boy data
// (its type has no name in C++).
struct AddStacksF61abdd6 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        total += stack.count;
        if (!stack.IsFlag20() && InventoryUserUIUtils::FUN_140aed530(*item, index) && stack.count > 0) {
            self->FUN_140c0d7b0(item, &stack, index);
        }
        ++index;
        return BSContainer::kContinue;
    }

    uint32_t& total;
    BGSInventoryItem*& item;
    uint32_t& index;
    PipboyInventoryData* self;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::FUN_140c16e00<AddStacksF61abdd6>(AddStacksF61abdd6& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_140c16e00

// @f4 0x140c16e80
namespace f4m_140c16e80 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140c16e80(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140c16e80

// @f4 0x140c16ef0
namespace f4m_140c16ef0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_140c16ef0(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_140c16ef0

// @f4 0x140c16fc0
namespace f4m_140c16fc0 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_140c16fc0(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c16fc0
