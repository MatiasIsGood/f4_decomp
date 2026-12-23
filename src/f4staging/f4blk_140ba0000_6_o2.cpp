// src/f4staging/f4blk_140ba0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"

// @f4 0x140ba6040
namespace f4m_140ba6040 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_140ba6040(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_140ba6040

// @f4 0x140ba6100
namespace f4m_140ba6100 {
struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct TESBoundObject {};
struct BGSInventoryItem {
    TESBoundObject* object;
    void* stackData;
};

template <class T>
class BSTArray {
public:
    T* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;

    bool empty() const { return size == 0; }
    T* begin() { return empty() ? nullptr : data; }
    const T* begin() const { return empty() ? nullptr : data; }
    T* end() { return empty() ? nullptr : data + size; }
    const T* end() const { return empty() ? nullptr : data + size; }
};

struct LambdaFunctor {
    TESBoundObject** const* target;
    BGSInventoryItem** result;
};

struct BGSInventoryList {
    char eventSource[0x58];
    BSTArray<BGSInventoryItem> DataA;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;

    void ForEach(const LambdaFunctor& functor);
};

// src: PC_PDB_2019 0x140ba6100
// BGSInventoryList::ForEach<<lambda_6fac978e7fbdd4a1c15f65c7c27d1521> >
void BGSInventoryList::ForEach(const LambdaFunctor& functor)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(RWLock);
    for (auto it = DataA.begin(), end = DataA.end(); it != end; ++it) {
        if (it->object == **functor.target) {
            *functor.result = it;
        }
        if (*functor.result) break;
    }
}
}   // namespace f4m_140ba6100

// @f4 0x140ba6190
namespace f4m_140ba6190 {
struct FormBase_140ba6190
{
    char pad00[0x1a];
    uint8_t formType;               // 0x1a
};

struct Entry_140ba6190
{
    FormBase_140ba6190* form;       // 0x00
    void* extra;                    // 0x08
};

struct Temp_140ba6190
{
    char pad[0x10];
};

struct List_140ba6190
{
    Entry_140ba6190* data;          // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10

    Entry_140ba6190* begin() { return size == 0 ? 0 : data; }
    Entry_140ba6190* end() { return size == 0 ? 0 : data + size; }
};

void FUN_1401a5eb0(Temp_140ba6190* out, Entry_140ba6190* entry) throw();
void FUN_1401a5f50(Temp_140ba6190* temp) throw();
void FUN_1403fb9f0(void* target, Temp_140ba6190* temp) throw();
extern void* DAT_145aa4388;

int FUN_140ba6190(List_140ba6190* list)
{
    Entry_140ba6190* it = list->begin();
    Entry_140ba6190* last = list->end();
    for (; it != last; ++it)
    {
        if (it->form->formType == 0x1d)
        {
            Temp_140ba6190 temp;
            FUN_1401a5eb0(&temp, it);
            FUN_1403fb9f0(DAT_145aa4388, &temp);
            FUN_1401a5f50(&temp);
        }
    }
    return 1;
}
}   // namespace f4m_140ba6190

// @f4 0x140ba6200
namespace f4m_140ba6200 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ba6200 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140ba6200* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140ba6200* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ba6200 {
    explicit ReadLockGuard140ba6200(ReadWriteLock140ba6200* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140ba6200() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140ba6200* lock;
};

struct Collection140ba6200 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ba6200 lock;  // 78

    void FUN_140ba6200(void* argument);
};
// Work on the items with `argument`.
void FUN_140ba6190(void* items, void* argument) throw();

// Run FUN_140ba6190 on the items under the read lock.
void Collection140ba6200::FUN_140ba6200(void* argument)
{
    ReadLockGuard140ba6200 guard(&lock);
    FUN_140ba6190(items, argument);
}
}   // namespace f4m_140ba6200

// @f4 0x140ba62c0
namespace f4m_140ba62c0 {
struct SearchEntry {
    uint64_t key;
    uint64_t value;
};

struct SearchOwner {
    char reserved[0x58];
    void* entries;
    uint32_t capacity;
    uint32_t reserved2;
    uint32_t count;
    uint32_t reserved3;
    uint64_t reserved4;
    BSSpinLock lock;
};

struct SearchQuery {
    void** source;
    SearchEntry** result;
};

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);

// Holds the owner's spin lock for the duration of a lookup.
struct ScopedLock {
    BSSpinLock* lock;

    ScopedLock(BSSpinLock* target) : lock(target) { FUN_141b10930(lock); }
    ~ScopedLock() {
        if (lock != nullptr) {
            FUN_141b10bf0(lock);
        }
    }
};

void FUN_140ba62c0(SearchOwner* owner, SearchQuery* query)
{
    ScopedLock guard(&owner->lock);

    uint32_t count = owner->count;
    SearchEntry* bounds[2];
    bounds[1] = nullptr;
    bounds[0] = nullptr;
    if (count != 0) {
        bounds[0] = static_cast<SearchEntry*>(owner->entries);
        bounds[1] = bounds[0] + count;
    }
    SearchEntry* first = bounds[0];
    SearchEntry* last = bounds[1];

    while (first != last) {
        uint64_t wanted = *static_cast<uint64_t*>(*query->source);
        if (first->key == wanted) {
            *query->result = first;
        }
        if (*query->result != nullptr) {
            break;
        }
        ++first;
    }
}
}   // namespace f4m_140ba62c0

// @f4 0x140ba6350
namespace f4m_140ba6350 {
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

uint32_t FUN_140ba4fb0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140ba6350(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140ba4fb0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140ba6350

// @f4 0x140ba63c0
namespace f4m_140ba63c0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ba63c0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140ba63c0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140ba63c0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ba63c0 {
    explicit ReadLockGuard140ba63c0(ReadWriteLock140ba63c0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140ba63c0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140ba63c0* lock;
};

struct Collection140ba63c0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ba63c0 lock;  // 78

    void FUN_140ba63c0(void* argument);
};
// Work on the items with `argument`.
void FUN_140ba6350(void* items, void* argument) throw();

// Run FUN_140ba6350 on the items under the read lock.
void Collection140ba63c0::FUN_140ba63c0(void* argument)
{
    ReadLockGuard140ba63c0 guard(&lock);
    FUN_140ba6350(items, argument);
}
}   // namespace f4m_140ba63c0

// @f4 0x140ba6410
namespace f4m_140ba6410 {
class Item;

extern "C" void FUN_140ba70d0(Item* item, void** context);

class ItemArray
{
public:
    uint32_t FUN_140ba6410(void** context);

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140ba6410(void** context)
{
    Item** current = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        void* contextValue = *context;
        FUN_140ba70d0(*current, &contextValue);
    }
    return 1;
}
}   // namespace f4m_140ba6410

// @f4 0x140ba6480
namespace f4m_140ba6480 {
// BSContainer::ForEachResult  // src: PDB 1.10.155
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};

// src: PDB 1.10.155
struct __declspec(align(8)) BGSModContainer {
    char* pBuffer;        // +0
    unsigned int uiSize;  // +8
};

// src: PDB 1.10.155
struct __declspec(align(8)) AttachmentInstance {
    void* pMod;             // +0
    unsigned char ucIndex;  // +8
};

// src: PDB 1.10.155
extern "C" ForEachResult FUN_140ba59e0(const void* apFunctor, const AttachmentInstance* apInstance);

// src: PC_PDB_2019 0x140ba6480
ForEachResult FUN_140ba6480(const BGSModContainer* thisPtr, const void* arFunctor)
{
    char* pBuffer = thisPtr->pBuffer;
    unsigned int index = 0;

    char* pEntry;
    AttachmentInstance* pInstances;
    unsigned int instanceCount;

    if (pBuffer != nullptr && (pEntry = pBuffer + thisPtr->uiSize) != nullptr)
    {
        unsigned int offset = 0;
        unsigned int steps = 0;
        while (true)
        {
            unsigned char tag = pEntry[3];
            if (tag == 0)
            {
                pInstances = reinterpret_cast<AttachmentInstance*>(pBuffer + offset);
                instanceCount = (*reinterpret_cast<const unsigned int*>(pEntry) >> 4) & 0xFFFFF;
                break;
            }
            if (tag != 0xFF)
            {
                unsigned int value = *reinterpret_cast<const unsigned int*>(pEntry);
                ++steps;
                pEntry += 4;
                offset += value & 0xFFFFFF;
                if (steps < 2)
                    continue;
            }
            instanceCount = 0;
            pInstances = nullptr;
            break;
        }
    }
    else
    {
        instanceCount = 0;
        pInstances = nullptr;
    }

    ForEachResult result = kContinue;
    do
    {
        if (index >= instanceCount)
            break;
        result = FUN_140ba59e0(arFunctor, &pInstances[index]);
        ++index;
    } while (result == kContinue);
    return result;
}
}   // namespace f4m_140ba6480

// @f4 0x140ba66a0
namespace f4m_140ba66a0 {
// BSContainer::ForEachResult  // src: PDB 1.10.155
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};

 // src: reasoned

struct ContainerObject // src: PDB 1.10.155
{
    int i_count; // offset 0
    TESForm* pObj; // offset 8
};

// src: PDB 1.10.155
struct __declspec(align(8)) BaseFormComponent
{
    void* pVtbl; // offset 0
};

// src: PDB 1.10.155
struct __declspec(align(8)) TESContainer : BaseFormComponent
{
    ContainerObject** pContainerObjectsA; // offset 8
    unsigned int uiNumContainerObjects;   // offset 16
};

struct BGSInventoryItem_Stack // src: reasoned
{
    char pad0[0x20];
    int uiCount; // offset 0x20
};

struct BGSInventoryItem_spStackData // src: reasoned
{
    BGSInventoryItem_Stack* pPtr; // offset 0
};

struct BGSInventoryItem // src: reasoned
{
    TESForm* pObject; // offset 0
    BGSInventoryItem_spStackData spStackData; // offset 8
};

struct lambda_6fac978e7fbdd4a1c15f65c7c27d1521 // src: reasoned
{
    BGSInventoryItem** pitem;         // offset 0
    BGSInventoryItem** pequippedItem; // offset 8
};

// src: PDB 1.10.155
struct lambda_6651f1b074625757a25a06ba8226ff6c
{
    BGSInventoryItem* ritem; // offset 0
    const lambda_6fac978e7fbdd4a1c15f65c7c27d1521* arFunctor; // offset 8

    ForEachResult operator()(ContainerObject* apContObj) const
    {
        ForEachResult result = kContinue;
        if (apContObj != nullptr)
        {
            unsigned int i_count = (unsigned int)apContObj->i_count;
            BGSInventoryItem* ritem = this->ritem;
            ritem->pObject = apContObj->pObj;
            BGSInventoryItem_Stack* pPtr = ritem->spStackData.pPtr;
            if (pPtr != nullptr)
            {
                if (i_count < 1)
                    i_count = 1;
                pPtr->uiCount = (int)i_count;
            }
            const lambda_6fac978e7fbdd4a1c15f65c7c27d1521* arFunctor = this->arFunctor;
            if (this->ritem->pObject == (*arFunctor->pitem)->pObject)
                *arFunctor->pequippedItem = this->ritem;
            result = (*arFunctor->pequippedItem == nullptr) ? kContinue : kStop;
        }
        return result;
    }
};

// src: PC_PDB_2019 0x140ba66a0
ForEachResult FUN_140ba66a0(TESContainer* thisPtr, const lambda_6651f1b074625757a25a06ba8226ff6c* arFunc)
{
    ForEachResult result = kContinue;
    for (unsigned int i = 0; i < thisPtr->uiNumContainerObjects; ++i)
    {
        result = (*arFunc)(thisPtr->pContainerObjectsA[i]);
        if (result != kContinue)
            i = thisPtr->uiNumContainerObjects;
    }
    return result;
}
}   // namespace f4m_140ba66a0

// @f4 0x140ba6740
namespace f4m_140ba6740 {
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

uint32_t FUN_140ba4fb0(void* owner, Target* target);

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
        result = FUN_140ba4fb0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140ba6740(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140ba6740

// @f4 0x140ba67d0
namespace f4m_140ba67d0 {
// BSContainer::ForEachResult  // src: PDB 1.10.155
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};

 // src: reasoned

struct ContainerObject // src: PDB 1.10.155
{
    int i_count; // offset 0
    TESForm* pObj; // offset 8
};

// src: PDB 1.10.155
struct __declspec(align(8)) BaseFormComponent
{
    void* pVtbl; // offset 0
};

// src: PDB 1.10.155
struct __declspec(align(8)) TESContainer : BaseFormComponent
{
    ContainerObject** pContainerObjectsA; // offset 8
    unsigned int uiNumContainerObjects;   // offset 16
};

struct BGSInventoryItem_Stack // src: reasoned
{
    char pad0[0x20];
    int uiCount; // offset 0x20
};

struct BGSInventoryItem_spStackData // src: reasoned
{
    BGSInventoryItem_Stack* pPtr; // offset 0
};

struct BGSInventoryItem // src: reasoned
{
    TESForm* pObject; // offset 0
    BGSInventoryItem_spStackData spStackData; // offset 8
};

struct lambda_6fac978e7fbdd4a1c15f65c7c27d1521 // src: reasoned
{
    BGSInventoryItem** pitem;         // offset 0
    BGSInventoryItem** pequippedItem; // offset 8
};

// src: PDB 1.10.155
struct lambda_6651f1b074625757a25a06ba8226ff6c
{
    BGSInventoryItem* ritem; // offset 0
    const lambda_6fac978e7fbdd4a1c15f65c7c27d1521* arFunctor; // offset 8

    ForEachResult operator()(ContainerObject* apContObj) const
    {
        ForEachResult result = kContinue;
        if (apContObj != nullptr)
        {
            unsigned int i_count = (unsigned int)apContObj->i_count;
            BGSInventoryItem* ritem = this->ritem;
            ritem->pObject = apContObj->pObj;
            BGSInventoryItem_Stack* pPtr = ritem->spStackData.pPtr;
            if (pPtr != nullptr)
            {
                if (i_count < 1)
                    i_count = 1;
                pPtr->uiCount = (int)i_count;
            }
            const lambda_6fac978e7fbdd4a1c15f65c7c27d1521* arFunctor = this->arFunctor;
            if (this->ritem->pObject == (*arFunctor->pitem)->pObject)
                *arFunctor->pequippedItem = this->ritem;
            result = (*arFunctor->pequippedItem == nullptr) ? kContinue : kStop;
        }
        return result;
    }
};

// src: PC_PDB_2019 0x140ba66a0
ForEachResult FUN_140ba67d0(TESContainer* thisPtr, const lambda_6651f1b074625757a25a06ba8226ff6c* arFunc)
{
    ForEachResult result = kContinue;
    for (unsigned int i = 0; i < thisPtr->uiNumContainerObjects; ++i)
    {
        result = (*arFunc)(thisPtr->pContainerObjectsA[i]);
        if (result != kContinue)
            i = thisPtr->uiNumContainerObjects;
    }
    return result;
}
}   // namespace f4m_140ba67d0

// @f4 0x140ba6870
namespace f4m_140ba6870 {
struct Target {
    uint64_t pad0;
    uint64_t pad8;
    uint64_t pad10;
    uint64_t pad18;
    uint32_t val;
};

struct PtrObj {
    uint64_t pad0;
    uint64_t pad8;
    uint64_t pad10;
    uint16_t pad18;
    uint8_t type;
};

struct Context {
    PtrObj* ptr;
    Target* target;
};

struct Item {
    uint32_t val;
    uint8_t pad4[0x4];
    PtrObj* ptr;
};

struct Container {
    uint64_t pad0;
    Item** items;
    uint32_t count;
};

struct Local {
    uint64_t a;
    uint64_t b;
};

extern void* DAT_145aa4388;

void FUN_1401a5eb0(Local* local, Context* ctx);
void FUN_1403fb9f0(void* global, Local* local);
void FUN_1401a5f50(Local* local);

uint32_t FUN_140ba6870(Container* self, Context** pctx)
{
    for (uint32_t i = 0; i < self->count; i++)
    {
        Item* item = self->items[i];
        if (item)
        {
            uint32_t val = item->val;
            Context* ctx = *pctx;
            ctx->ptr = item->ptr;
            Target* target = ctx->target;
            if (target)
            {
                target->val = val < 1 ? 1 : val;
            }
            if ((*pctx)->ptr->type == 0x1d)
            {
                Local local;
                FUN_1401a5eb0(&local, *pctx);
                FUN_1403fb9f0(DAT_145aa4388, &local);
                FUN_1401a5f50(&local);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ba6870

// @f4 0x140ba6930
namespace f4m_140ba6930 {
struct Entry32 {
    uint8_t data[0x20];
};

struct Container {
    uint8_t field_0[0x60];
    Entry32* entries;
    uint8_t field_68[0x8];
    uint32_t count;
    uint8_t pad_74[0x4];
    bool flag;
};

int FUN_140ba51f0(void* context, Entry32* entry);

void FUN_140ba6930(Container* container, void* context)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (container->count != 0) {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (container->flag)
            break;
        if (FUN_140ba51f0(context, it) == 0)
            break;
    }
}
}   // namespace f4m_140ba6930

// @f4 0x140ba69a0
namespace f4m_140ba69a0 {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* DAT_1458d4980;
Handler* FUN_1401a3650(void* registry, Form* form);
void FUN_140ba6f50(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void FUN_140ba69a0(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = FUN_1401a3650(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        FUN_140ba6f50(handler, &pack);
    }
}
}   // namespace f4m_140ba69a0

// @f4 0x140ba6a10
namespace f4m_140ba6a10 {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* DAT_1458d4980;
Handler* FUN_1401a3650(void* registry, Form* form);
void FUN_140ba6e60(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void FUN_140ba6a10(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = FUN_1401a3650(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        FUN_140ba6e60(handler, &pack);
    }
}
}   // namespace f4m_140ba6a10

// @f4 0x140ba6a80
namespace f4m_140ba6a80 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union {
        void* pHeap;
        unsigned char local[N]; // Inline element storage when the capacity flag is set.
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        const void* data = (this->uiCapacity & 0x80000000u) ? this->local : this->pHeap;
        return static_cast<const T*>(data)[index];
    }
};

class ExtraDataList;
class TESBoundObject;
class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int&) const;
};
extern BGSInventoryInterface* DAT_1458d4980;

namespace InventoryInterface {
class Handle {
public:
    unsigned int uiUnknown00; // meaning unknown
};
}

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

class InventoryUserUIInterfaceEntry {
public:
    template <class F> void ForEachEntryStack(const F& arFunctor) const;

    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

struct lambda_bab3e3c5d5d41fa98a95d029c69cd6b9 {
    bool& found; // Capture name inferred.

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const {
        const bool bFlagBit5 = ((stack.usFlags >> 5) & 1) != 0; // meaning of usFlags bit 5 unknown
        if (bFlagBit5)
            found = true;
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140ba6a80
template <>
void InventoryUserUIInterfaceEntry::ForEachEntryStack<lambda_bab3e3c5d5d41fa98a95d029c69cd6b9>(
    const lambda_bab3e3c5d5d41fa98a95d029c69cd6b9& arFunctor) const
{
    using namespace BSContainer;
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(hInvHandle.uiUnknown00);
    if (item) {
        unsigned int index = 0;
        unsigned int stackID = 0;
        ForEachResult result = kContinue;
        const BGSInventoryItem::Stack* stack = item->spStackData.ptr;
        while (result == kContinue && stack) {
            ForEachResult stackResult = kContinue;
            if (usStackIndexA[index] == stackID) {
                stackResult = arFunctor(*stack);
                ++index;
                if (stackResult == kContinue && index == usStackIndexA.size)
                    stackResult = kStop;
            }
            result = stackResult;
            ++stackID;
            stack = stack->spNextStack.ptr;
        }
    }
}
}   // namespace f4m_140ba6a80

// @f4 0x140ba6b90
namespace f4m_140ba6b90 {
extern "C" void FUN_140ba6100(void* self, void* param);
extern "C" void* FUN_1404011f0(void* self);
extern "C" void* FUN_1401a5f80();
extern "C" void FUN_140ba66a0(void* self, void* param);

struct FUN_140225990_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void FUN_140ba6b90(FUN_140225990_Struct* self, void* param_rdx, uint8_t param_r8)
{
    void* p = self->unkf8;
    if (p != nullptr) {
        FUN_140ba6100(p, param_rdx);
        return;
    }
    if (param_r8 != 0) {
        return;
    }
    void* obj = FUN_1404011f0(self);
    if (obj != nullptr) {
        void* v = FUN_1401a5f80();
        void* local[2];
        local[0] = v;
        local[1] = param_rdx;
        FUN_140ba66a0(obj, local);
    }
}
}   // namespace f4m_140ba6b90

// @f4 0x140ba6c90
namespace f4m_140ba6c90 {
extern "C" void FUN_140ba62c0(void* self, void* param);
extern "C" void* FUN_1404011f0(void* self);
extern "C" void* FUN_1401a5f80();
extern "C" void FUN_140ba67d0(void* self, void* param);

struct FUN_140225990_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void FUN_140ba6c90(FUN_140225990_Struct* self, void* param_rdx, uint8_t param_r8)
{
    void* p = self->unkf8;
    if (p != nullptr) {
        FUN_140ba62c0(p, param_rdx);
        return;
    }
    if (param_r8 != 0) {
        return;
    }
    void* obj = FUN_1404011f0(self);
    if (obj != nullptr) {
        void* v = FUN_1401a5f80();
        void* local[2];
        local[0] = v;
        local[1] = param_rdx;
        FUN_140ba67d0(obj, local);
    }
}
}   // namespace f4m_140ba6c90

// @f4 0x140ba6d90
namespace f4m_140ba6d90 {
class Element;
class Value;

extern "C" void FUN_140ba70d0(Element* element, Value*& value);

class ElementArray
{
public:
    void FUN_140ba6d90(Value* const& source);

    uint8_t unknown000[0x8];
    Element** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void ElementArray::FUN_140ba6d90(Value* const& source)
{
    Element** current = count == 0 ? 0 : data;
    Element** end = count == 0 ? 0 : data + count;
    for (; current != end; ++current)
    {
        Value* value = source;
        FUN_140ba70d0(*current, value);
    }
}
}   // namespace f4m_140ba6d90

// @f4 0x140ba6df0
namespace f4m_140ba6df0 {
extern "C" int FUN_140ba4cf0(void* self, void* a, uint32_t b);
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
void FUN_140ba6df0(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140ba4cf0(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140ba6df0

// @f4 0x140ba6e60
namespace f4m_140ba6e60 {
bool FUN_14008b240(void* item);

struct ScanText
{
    void* unknown00;
    uint32_t flags;
    uint32_t unknown0C;
    union
    {
        wchar_t* data;
        wchar_t inlineData[1];
    };
    uint32_t length;
    uint32_t unknown1C;
};

struct ScanState
{
    ScanText* text;
    uint32_t* index;
    int* value;
    int** result;
};

struct ScanNode
{
    void* unknown00;
    void* unknown08;
    ScanNode* next;
    void* item;
};

struct Scan
{
    void* unknown00;
    ScanNode* first;
};

int FUN_140ba6e60(Scan* scan, ScanState* state)
{
    ScanNode* node = scan->first;
    int keepGoing = 1;

    do
    {
        if (!node)
            break;

        ScanText* text = state->text;
        keepGoing = 1;
        const wchar_t* characters = (text->flags & 0x80000000) ? text->inlineData : text->data;
        int value = *state->value;
        uint32_t index = *state->index;

        int character = characters[index];
        if (character == value)
        {
            int** result = state->result;
            if (!FUN_14008b240(node->item))
                **result = value;

            keepGoing = (**result == -1);
            ++*state->index;

            if (keepGoing == 1 && *state->index == state->text->length)
                keepGoing = 0;
        }

        ++*state->value;
        node = node->next;
    }
    while (keepGoing == 1);

    return keepGoing;
}
}   // namespace f4m_140ba6e60

// @f4 0x140ba6f50
namespace f4m_140ba6f50 {
// BGSInventoryItem::ForEachStack<<lambda_8a9ad0e58934075848bbf27337d2ca79> > (src: PC_PDB_2019 0x140ba6f50)
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class ExtraDataList
{
public:
    bool CompareListForUI(const ExtraDataList& arOther) const;
};

struct IndexArray_140ba6f50
{
    const unsigned short* GetData() const { return (uiCapacityAndFlag & 0x80000000) ? (const unsigned short*)&pHeap : pHeap; }
    void* pad00;
    unsigned int uiCapacityAndFlag;   // +0x08
    unsigned int pad0c;
    unsigned short* pHeap;            // +0x10 (or inline data)
    unsigned int uiSize;              // +0x18
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad00[0x10];
        Stack* pNextStack;            // +0x10
        ExtraDataList* pExtra;        // +0x18
    };
    template <class F> BSContainer::ForEachResult ForEachStack(const F& arFunc) const;
    void* pObject;
    Stack* pStackData;                // +0x08
};

struct ExtraPtr_140ba6f50
{
    ExtraDataList& operator*() const { return *p; }
    ExtraDataList* p;
};

struct InnerLambda_140ba6f50
{
    const ExtraPtr_140ba6f50* ppExtra;
    unsigned int* puiResult;
    const unsigned int* puiValue;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!arStack.pExtra->CompareListForUI(**ppExtra))
            *puiResult = *puiValue;
        return (BSContainer::ForEachResult)(*puiResult == 0xFFFFFFFF);
    }
};

struct Lambda_140ba6f50
{
    const IndexArray_140ba6f50* pIndices;
    unsigned int* puiIndex;
    unsigned int* puiCount;
    const InnerLambda_140ba6f50* pInner;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (pIndices->GetData()[*puiIndex] == *puiCount)
        {
            eResult = (*pInner)(arStack);
            ++*puiIndex;
            if (eResult == BSContainer::kContinue && *puiIndex == pIndices->uiSize)
                eResult = BSContainer::kStop;
        }
        ++*puiCount;
        return eResult;
    }
};

template <class F> BSContainer::ForEachResult BGSInventoryItem::ForEachStack(const F& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (Stack* pStack = pStackData; eResult == BSContainer::kContinue && pStack; pStack = pStack->pNextStack)
        eResult = arFunc(*pStack);
    return eResult;
}

template BSContainer::ForEachResult BGSInventoryItem::ForEachStack<Lambda_140ba6f50>(const Lambda_140ba6f50&) const;
}   // namespace f4m_140ba6f50
