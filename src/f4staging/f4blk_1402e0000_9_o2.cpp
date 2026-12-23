// src/f4staging/f4blk_1402e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSScrapArray.h"

// @f4 0x1402e9160
namespace f4m_1402e9160 {
struct ItemVisitor;
struct Item;
struct ItemEntry
{
    Item* item;
    void* metadata;
};

enum VisitResult
{
    StopVisit,
    ContinueVisit
};

VisitResult FUN_1402e9d10(ItemVisitor* visitor, const ItemEntry& entry);

struct ItemArray
{
    ItemEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    ItemEntry* GetIterator(uint32_t index) const
    {
        ItemEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }
};

VisitResult FUN_1402e9160(const ItemArray* array, ItemVisitor* visitor)
{
    ItemEntry* iterator = array->GetIterator(0);
    ItemEntry* end = array->GetIterator(array->count);
    VisitResult result = ContinueVisit;
    for (; iterator != end; ++iterator)
    {
        result = FUN_1402e9d10(visitor, *iterator);
        if (result != ContinueVisit)
            break;
    }
    return result;
}
}   // namespace f4m_1402e9160

// @f4 0x1402e91d0
namespace f4m_1402e91d0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1402e91d0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1402e91d0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1402e91d0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1402e91d0 {
    explicit ReadLockGuard1402e91d0(ReadWriteLock1402e91d0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1402e91d0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1402e91d0* lock;
};

struct Collection1402e91d0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1402e91d0 lock;  // 78

    void FUN_1402e91d0(void* argument);
};
// Work on the items with `argument`.
void FUN_1402e9160(void* items, void* argument) throw();

// Run FUN_1402e9160 on the items under the read lock.
void Collection1402e91d0::FUN_1402e91d0(void* argument)
{
    ReadLockGuard1402e91d0 guard(&lock);
    FUN_1402e9160(items, argument);
}
}   // namespace f4m_1402e91d0

// @f4 0x1402e9220
namespace f4m_1402e9220 {
enum ENUM_FORM_ID {};
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class TESForm {public:unsigned char FormType()const{return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this)+26);}};
class BGSListForm:public TESForm {public:int GetItemIndex(const TESForm*)const;};
class BGSConstructibleObject:public TESForm {public:TESForm* CreatedItem()const{return *reinterpret_cast<TESForm*const*>(reinterpret_cast<const char*>(this)+96);}};
namespace {struct RecipeFinder {const TESForm*pSearch;BGSConstructibleObject*pFound;};}template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(reinterpret_cast<const char*>(this)+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,F&);
};
// src: PC_PDB_2019 0x1402e9220
template<>void TESDataHandler::ForEachFormOfType<RecipeFinder>(ENUM_FORM_ID type,RecipeFinder&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(form){
   if(form->FormType()==0x8f){
    BGSConstructibleObject*recipe=static_cast<BGSConstructibleObject*>(form);
    TESForm*created=recipe->CreatedItem();
    if(created==functor.pSearch||(created&&created->FormType()==0x5e&&static_cast<BGSListForm*>(created)->GetItemIndex(functor.pSearch)>=0))functor.pFound=recipe;
   }
   result=static_cast<BSContainer::ForEachResult>(functor.pFound==0);
  }
  return result;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace f4m_1402e9220

// @f4 0x1402e92d0
namespace f4m_1402e92d0 {
class TESForm;

void FUN_1401547a0(TESForm* form, uint16_t flags, bool set);

struct FormArray {
    TESForm** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    TESForm** begin() const { return size == 0 ? nullptr : data; }
    TESForm** end() const { return size == 0 ? nullptr : data + size; }
};

class BGSListForm {
public:
    void FUN_1402e92d0();

    uint8_t list[0x20];
    FormArray forms;
};

void BGSListForm::FUN_1402e92d0()
{
    for (TESForm* form : forms) {
        if (form) {
            FUN_1401547a0(form, 1, true);
        }
    }
}
}   // namespace f4m_1402e92d0

// @f4 0x1402e9330
namespace f4m_1402e9330 {
extern "C" int FUN_1402e8640(void* self, void* a, uint32_t b);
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
void FUN_1402e9330(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_1402e8640(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_1402e9330

// @f4 0x1402e93a0
namespace f4m_1402e93a0 {
class TESForm;
class BGSInventoryList;
struct ItemTupleArray;
unsigned int GetWorkshopComponentCount(bool,unsigned int);
bool ListHasItem(BGSInventoryList&,TESForm*,unsigned int,ItemTupleArray*,unsigned int*,void*);
template<class A,class B>struct BSTTuple {A first;B second;};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
};
namespace BGSTypedFormValuePair {
union SharedVal {unsigned int i;float f;};
template<class F>void ForEachPair(const F&,const BSTArray<BSTTuple<TESForm*,SharedVal> >*);
}
struct WorkshopInventoryVisitor {
 const bool& useWorkshopCounts;bool& result;BGSInventoryList& inventory;ItemTupleArray*& tuples;void*& context;
 void operator()(TESForm* form,BGSTypedFormValuePair::SharedVal value)const {
  unsigned int count=GetWorkshopComponentCount(useWorkshopCounts,value.i);
  result=ListHasItem(inventory,form,count,tuples,0,context)&&result;
 }
};
// src: PC_PDB_2019 0x1402e93a0
// src: reasoned name for inventory-validation callback captures
namespace BGSTypedFormValuePair {
template<>
void ForEachPair<WorkshopInventoryVisitor>(const WorkshopInventoryVisitor& arFunc,const BSTArray<BSTTuple<TESForm*,SharedVal> >* apPairs) {
 if(apPairs){
  BSTArrayConstIterator<BSTTuple<TESForm*,SharedVal> > current=apPairs->begin();const BSTTuple<TESForm*,SharedVal>* end=apPairs->end();
  for(;current!=end;++current)arFunc((*current).first,(*current).second);
 }
}
}
}   // namespace f4m_1402e93a0

// @f4 0x1402e9470
namespace f4m_1402e9470 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_1402e9470(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1402e9470(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1402e9470

// @f4 0x1402e94f0
namespace f4m_1402e94f0 {
extern "C" bool FUN_1401317f0(void* self, uint32_t* out, uint32_t size);

extern "C" bool FUN_1402e94f0(void* self, uint64_t* out)
{
    uint32_t value = 0;
    bool result = FUN_1401317f0(self, &value, 4);
    if (result) {
        *out = value;
    }
    return result;
}
}   // namespace f4m_1402e94f0

// @f4 0x1402e9550
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402e9550 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_1402e9550(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1402e9550
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402e9610
namespace f4m_1402e9610 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_1402ea340(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_1402e9610(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_1402e9610(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_1402ea340(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402e9610

// @f4 0x1402e9780
namespace f4m_1402e9780 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1402ea720(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1402e9610(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1402e9780(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402e9610(table, table->entries, keyHash, key, value, extra)) {
        FUN_1402ea720(table);
    }
}
}   // namespace f4m_1402e9780

// @f4 0x1402e9830
namespace f4m_1402e9830 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402e9830 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402e9830* FUN_1402e9830();
};

extern void FUN_141b10d00(void*);

Cls1402e9830* Cls1402e9830::FUN_1402e9830()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1402e9830

// @f4 0x1402e9860
namespace f4m_1402e9860 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402e9860 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402e9860* FUN_1402e9860();
};

extern void FUN_141b10d00(void*);

Cls1402e9860* Cls1402e9860::FUN_1402e9860()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1402e9860

// @f4 0x1402e99d0
namespace f4m_1402e99d0 {
class TESForm;
class BGSConstructibleObject;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSConstructibleObject, 143>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(143, this);
}
}   // namespace f4m_1402e99d0

// @f4 0x1402e9a80
namespace f4m_1402e9a80 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(unsigned char* manager, int* counter);
void FUN_141b0f2e0(unsigned char* manager, void* link, void* context);

void FUN_1402e9a80(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1402e9a80

// @f4 0x1402e9b40
namespace f4m_1402e9b40 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1402ea690(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1402e9b40(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1402ea690(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1402e9b40

// @f4 0x1402e9c40
namespace f4m_1402e9c40 {
class TESForm;
class BGSConstructibleObject;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSConstructibleObject, 143>::~ConcreteFormFactory()
{
    FUN_140151c30(143);
    FUN_140151af0(this);
}
}   // namespace f4m_1402e9c40

// @f4 0x1402e9d10
namespace f4m_1402e9d10 {
class TESBoundObject : public TESForm {
public:
  char boundObjectData[0x48];
};
class TESObjectMISC : public TESBoundObject {
public:
  char miscComponents[0xf0];
  void *pComponentDataA;
  void *GetComponentData() const { return pComponentDataA; }
};
class BGSComponent : public TESBoundObject {
public:
  char componentData[0x30];
  TESObjectMISC *pScrapItem;
};
class ExtraDataList;
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *spStackData;
  TESBoundObject *GetObject() const { return pObject; }
};

struct OwnedItem {
  TESBoundObject *first;
  unsigned int second;
  OwnedItem(TESBoundObject *apFirst, unsigned int auiSecond) : first(apFirst), second(auiSecond) {}
  OwnedItem(const OwnedItem &arOther) : first(arOther.first), second(arOther.second) {}
  OwnedItem &operator=(const OwnedItem &arOther) {
    if (&arOther != this) {
      first = arOther.first;
      second = arOther.second;
    }
    return *this;
  }
};

struct OwnedItemArray : BSScrapArrayAllocator, BSTArrayBase {
  OwnedItem &operator[](unsigned int index) {
    return static_cast<OwnedItem *>(data)[index];
  }
};

namespace BSContainer { enum ForEachResult : int { kStop, kContinue }; }

class ComponentFinder {
  BGSComponent *pComponent;
  OwnedItemArray *pOut;
  void *pPairs;
  unsigned int requested;
  unsigned int remaining;
  bool bMatch;

public:
  BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem);
};

// Each method call passes the object first. The pair lookup and array insertion pass only pointers to their containers.
extern const ExtraDataList *FUN_1401a6e50(const BGSInventoryItem *self, unsigned int auiIndex);
extern bool FUN_1400989a0(const ExtraDataList *self);
extern unsigned int FUN_140154f60(void *apPairs, const TESForm *apForm);
extern unsigned int FUN_1401a61d0(const BGSInventoryItem *self);
extern unsigned int FUN_14021e9c0(void *self, TESBoundObject *aP0, unsigned int aP1);

// src: PC_PDB_2019 0x1402e9d10
BSContainer::ForEachResult ComponentFinder::operator()(const BGSInventoryItem &arItem) {
  if (arItem.GetObject() && arItem.GetObject()->cFormType == 0x23 &&
      !FUN_1400989a0(FUN_1401a6e50(&arItem, 0)) &&
      bMatch == (pComponent->pScrapItem == arItem.GetObject())) {
    unsigned int uiScale = FUN_140154f60(
        static_cast<TESObjectMISC *>(arItem.GetObject())->GetComponentData(), pComponent);
    if (uiScale) {
      unsigned int alreadyCounted;
      unsigned int &itemCredit = alreadyCounted;
      unsigned int uiCount = FUN_1401a61d0(&arItem);
      itemCredit = 0;
      if (pPairs)
        itemCredit = FUN_140154f60(pPairs, arItem.GetObject());
      uiCount -= alreadyCounted;
      unsigned int uiNeeded = uiCount * uiScale;
      if (remaining > uiNeeded) {
        remaining -= uiNeeded;
      } else {
        uiCount = remaining / uiScale;
        if (remaining % uiScale)
          ++uiCount;
        remaining = 0;
      }
      OwnedItemArray *items = pOut;
      if (items) {
        TESBoundObject *pFind = arItem.GetObject();
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < items->size && uiIndex == 0xffffffff; ++i) {
          if (pFind == (*items)[i].first)
            uiIndex = i;
        }
        if (uiIndex != 0xffffffff) {
          OwnedItem data((*items)[uiIndex].first, uiCount + alreadyCounted);
          if ((*items)[uiIndex].second < data.second)
            (*items)[uiIndex] = data;
        } else {
          FUN_14021e9c0(items, arItem.GetObject(), uiCount);
        }
      }
    }
  }
  return static_cast<BSContainer::ForEachResult>(remaining > 0);
}
}   // namespace f4m_1402e9d10

// @f4 0x1402e9e80
namespace f4m_1402e9e80 {
extern "C" int FUN_1404b07c0(void* a, void* b);

struct Cls_1402e9e80 {
    void* unk00;
    void* unk08;
};

extern "C" bool FUN_1402e9e80(Cls_1402e9e80* self, void* arg)
{
    if (arg != nullptr) {
        if (*reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(arg) + 0x1a) == 0x8f) {
            void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(arg) + 0x60);
            void* q = self->unk00;
            if (p == q) {
                self->unk08 = arg;
            } else if (p != nullptr) {
                if (*reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(p) + 0x1a) == 0x5e) {
                    if (FUN_1404b07c0(p, q) >= 0) {
                        self->unk08 = arg;
                    }
                }
            }
        }
    }
    return self->unk08 == nullptr;
}
}   // namespace f4m_1402e9e80

// @f4 0x1402e9ed4
namespace f4m_1402e9ed4 {
// src: RTTI, secondary base of BGSConstructibleObject
class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    virtual ~BGSPickupPutdownSounds();
};

// src: RTTI, BGSConstructibleObject and its first two bases
class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds
{
public:
    BGSConstructibleObject();
    virtual ~BGSConstructibleObject();
};

// src: RTTI, the secondary vtable supplies the deleting destructor thunk.
BGSConstructibleObject::BGSConstructibleObject()
{
}
}   // namespace f4m_1402e9ed4

// @f4 0x1402e9ee0
namespace f4m_1402e9ee0 {
struct BGSConstructibleObjectPrimaryBase_1402e9ee0 {
    virtual ~BGSConstructibleObjectPrimaryBase_1402e9ee0();
    char pad[0x30];
};

struct BGSConstructibleObjectSecondaryBase_1402e9ee0 {
    virtual ~BGSConstructibleObjectSecondaryBase_1402e9ee0();
};

class BGSConstructibleObject : public BGSConstructibleObjectPrimaryBase_1402e9ee0, public BGSConstructibleObjectSecondaryBase_1402e9ee0 {
public:
    // src: RTTI 0x1402e9ee0
    virtual ~BGSConstructibleObject();
};


template <class T>
void InstantiateVtable_1402e9ee0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1402e9ee0<BGSConstructibleObject>();
}   // namespace f4m_1402e9ee0

// @f4 0x1402e9ef0
namespace f4m_1402e9ef0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1402e9ef0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1402e9ef0

// @f4 0x1402e9f40
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e9f40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSConstructibleObject;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSConstructibleObject, 143>* FUN_1402e9f40(ConcreteFormFactory<BGSConstructibleObject, 143>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSConstructibleObject, 143>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e9f40
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e9fb0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e9fb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSConstructibleObject;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSConstructibleObject, 143>* FUN_1402e9fb0(ConcreteFormFactory<BGSConstructibleObject, 143>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSConstructibleObject, 143>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e9fb0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")
