// src/f4staging/f4blk_140b00000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>
#include <new>
#include <stdint.h>

// @f4 0x140b00000
namespace f4m_140b00000 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template<class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return right > left; }
};
// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140b00000
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class TESBoundObject;
typedef const TESBoundObject* SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace f4m_140b00000

// @f4 0x140b000a0
namespace f4m_140b000a0 {

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

class InventoryUserUIInterfaceEntry {
public:
    unsigned int hInvHandle;
    unsigned short usStackIndexA[4];
    unsigned char remainder[20];
};
class ContainerMenuBase {
public:
    class ItemSorter {
    public:
        int operator()(const InventoryUserUIInterfaceEntry&, const InventoryUserUIInterfaceEntry&) const;
        unsigned char sortFields[56];
        unsigned int currentTab;
    };
};


// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) {
            return iFound;
        }
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}
template <class T, class F, class A, class V> unsigned int FindFirstGreaterEqualSorted(const BSTArray<T,A>&, const V&, const F&);

// src: PC_PDB_2019 0x140b000a0
template <>
unsigned int FindFirstGreaterEqualSorted<InventoryUserUIInterfaceEntry, ContainerMenuBase::ItemSorter, BSTArrayHeapAllocator, InventoryUserUIInterfaceEntry>(
    const BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>& arr,
    const InventoryUserUIInterfaceEntry& value,
    const ContainerMenuBase::ItemSorter& sorter)
{
    bool foundExact = false;
    return FindFirstGreaterEqualSortedImpl(arr, value, sorter, foundExact);
}
}   // namespace f4m_140b000a0

// @f4 0x140b00150
namespace f4m_140b00150 {
class InventoryUserUIInterfaceEntry {
public:
    uint64_t hInvHandle;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class ContainerMenuBase {
public:
    class ItemSorter {
    public:
        int operator()(const InventoryUserUIInterfaceEntry& arA, const InventoryUserUIInterfaceEntry& arB) const;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(data)[auiIndex];
    }
};

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted_140b00150(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor,
    bool& arbFoundExact) {
    arbFoundExact = false;
    int iFoundIndex = -1;
    unsigned int uiResult;
    if (arArray.size == 0) {
        uiResult = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFoundIndex == -1) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                iFoundIndex = iMid;
                arbFoundExact = true;
            }
        }
        if (iFoundIndex != -1) {
            uiResult = static_cast<unsigned int>(iFoundIndex);
        } else {
            uiResult = static_cast<unsigned int>(iLow);
        }
    }
    return uiResult;
}

template unsigned int FindFirstGreaterEqualSorted_140b00150<
    InventoryUserUIInterfaceEntry,
    ContainerMenuBase::ItemSorter,
    BSTArrayHeapAllocator,
    InventoryUserUIInterfaceEntry>(
    const BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>& arArray,
    const InventoryUserUIInterfaceEntry& arValue,
    const ContainerMenuBase::ItemSorter& arFunctor,
    bool& arbFoundExact);
}   // namespace f4m_140b00150

// @f4 0x140b00210
namespace f4m_140b00210 {
struct Entry {
    uint64_t key;
    uint64_t value;
};

struct Key {
    uint64_t* id;
    uint64_t value;
};

struct CallArgs {
    uint64_t value;
    int* zero;
};

struct EntryArray {
    Entry* data;
    uint64_t capacity;
    uint32_t size;
    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

void FUN_140b013b0(Entry* entry, CallArgs* args);

int FUN_140b00210(EntryArray* arr, Key* key)
{
    Entry* first = arr->begin();
    Entry* last = arr->end();
    for (Entry* e = first; e != last; ++e) {
        if (e->key == *key->id) {
            int zero = 0;
            CallArgs args;
            args.value = key->value;
            args.zero = &zero;
            FUN_140b013b0(e, &args);
        }
    }
    return 1;
}
}   // namespace f4m_140b00210

// @f4 0x140b002a0
namespace f4m_140b002a0 {
struct BSReadWriteLock
{
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// BSReadWriteLock::LockRead / UnlockRead
void FUN_141b10930(BSReadWriteLock* lock) throw();
void FUN_141b10bf0(BSReadWriteLock* lock) throw();

// Visits the array entries whose key matches the request.
bool FUN_140b00210(void* entries, void* request) throw();

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        FUN_141b10930(lock);
    }
    ~BSAutoReadLock()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    BSReadWriteLock* lock;
};

// Owner class unknown: an array of 16-byte entries guarded by a read-write lock.
class EntryOwner
{
public:
    void FUN_140b002a0(void* request);

    uint8_t unk00[0x58];
    BSTArrayHeapAllocator entries;  // 58
    BSTArrayBase entryCount;        // 68
    void* unk70;                    // 70
    BSReadWriteLock entriesLock;    // 78
};

void EntryOwner::FUN_140b002a0(void* request)
{
    BSAutoReadLock guard(&entriesLock);
    FUN_140b00210(&entries, request);
}
}   // namespace f4m_140b002a0

// @f4 0x140b00320
namespace f4m_140b00320 {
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

uint32_t FUN_140afe490(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140b00320(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140afe490(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b00320

// @f4 0x140b00390
namespace f4m_140b00390 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b00390 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140b00390* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140b00390* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b00390 {
    explicit ReadLockGuard140b00390(ReadWriteLock140b00390* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140b00390() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140b00390* lock;
};

struct Collection140b00390 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b00390 lock;  // 78

    void FUN_140b00390(void* argument);
};
// Work on the items with `argument`.
void FUN_140b00320(void* items, void* argument) throw();

// Run FUN_140b00320 on the items under the read lock.
void Collection140b00390::FUN_140b00390(void* argument)
{
    ReadLockGuard140b00390 guard(&lock);
    FUN_140b00320(items, argument);
}
}   // namespace f4m_140b00390

// @f4 0x140b00420
namespace f4m_140b00420 {
struct Context;
uint32_t FUN_140afd210(Context* context, uint16_t value);

struct IdSmallArray {
    uint16_t* GetData() { return (flags & 0x80000000) ? reinterpret_cast<uint16_t*>(&heapData) : heapData; }
    uint16_t* begin() { return size == 0 ? 0 : GetData(); }
    uint16_t* end() { return size ? GetData() + size : 0; }

    uint32_t FUN_140b00420(Context* context);

    uint32_t flags;
    uint32_t unk04;
    uint16_t* heapData;
    uint32_t size;
};

// Visits each id until the callback stops (returns != 1).
uint32_t IdSmallArray::FUN_140b00420(Context* context) {
    uint32_t result = 1;
    for (uint16_t* it = begin(), *last = end(); it != last; ++it) {
        result = FUN_140afd210(context, *it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140b00420

// @f4 0x140b004b0
namespace f4m_140b004b0 {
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

uint32_t FUN_140afe490(void* owner, Target* target);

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
        result = FUN_140afe490(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140b004b0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b004b0

// @f4 0x140b00540
namespace f4m_140b00540 {
// addr: 0x140b00540
// src: PC_PDB_2019 0x140b00540

struct TESForm_140b00540 {}; // src: reasoned

struct ContainerObject_140b00540 // src: PDB 1.10.155
{
    int i_count; // offset 0
    TESForm_140b00540* pObj; // offset 8
};

// src: PDB 1.10.155
struct __declspec(align(8)) BaseFormComponent_140b00540
{
    void* pVtbl; // offset 0
};

// src: PDB 1.10.155
struct __declspec(align(8)) TESContainer_140b00540 : BaseFormComponent_140b00540
{
    ContainerObject_140b00540** pContainerObjectsA; // offset 8
    unsigned int uiNumContainerObjects;   // offset 16
};

struct BGSInventoryItem_Stack_140b00540 // src: reasoned
{
    char pad0[0x20];
    int uiCount; // offset 0x20
};

struct BGSInventoryItem_spStackData_140b00540 // src: reasoned
{
    BGSInventoryItem_Stack_140b00540* pPtr; // offset 0
};

struct BGSInventoryItem_140b00540 // src: reasoned
{
    TESForm_140b00540* pObject; // offset 0
    BGSInventoryItem_spStackData_140b00540 spStackData; // offset 8
};

struct lambda_7bb80f830995a191718a57c8c07a0914 // src: reasoned
{
    int* capsOwedByPlayer;          // offset 0
    unsigned int* uichestStackIndex; // offset 8
};

struct lambda_36ca881afbe60a2fe53670be2381a9e5 // src: reasoned
{
    const TESForm_140b00540** pgoldForm; // offset 0
    int* capsOwedByPlayer;     // offset 8
};

struct lambda_a97532ab9ae53235810faa72e3a89dde // src: reasoned
{
    BGSInventoryItem_140b00540* ritem; // offset 0
    const lambda_36ca881afbe60a2fe53670be2381a9e5* arFunctor; // offset 8
};

void FUN_140b013b0(BGSInventoryItem_140b00540* item, lambda_7bb80f830995a191718a57c8c07a0914* functor) throw(); // src: reasoned

// src: PC_PDB_2019 0x140b00540
int FUN_140b00540(TESContainer_140b00540* thisPtr, const lambda_a97532ab9ae53235810faa72e3a89dde* arFunc)
{
    for (unsigned int i = 0; i < thisPtr->uiNumContainerObjects; ++i)
    {
        ContainerObject_140b00540* containerObj = thisPtr->pContainerObjectsA[i];
        if (containerObj != nullptr)
        {
            unsigned int i_count = (unsigned int)containerObj->i_count;
            BGSInventoryItem_140b00540* ritem = arFunc->ritem;
            ritem->pObject = containerObj->pObj;
            BGSInventoryItem_Stack_140b00540* pPtr = ritem->spStackData.pPtr;
            if (pPtr != nullptr)
            {
                if (i_count < 1u)
                    i_count = 1u;
                pPtr->uiCount = (int)i_count;
            }
            const lambda_36ca881afbe60a2fe53670be2381a9e5* arFunctor = arFunc->arFunctor;
            if (arFunc->ritem->pObject == *arFunctor->pgoldForm)
            {
                int stackIndex = 0;
                lambda_7bb80f830995a191718a57c8c07a0914 arFunctor_local;
                arFunctor_local.capsOwedByPlayer = arFunctor->capsOwedByPlayer;
                arFunctor_local.uichestStackIndex = (unsigned int*)&stackIndex;
                FUN_140b013b0(arFunc->ritem, &arFunctor_local);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b00540

// @f4 0x140b006a0
namespace f4m_140b006a0 {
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

int FUN_140afd0e0(void* context, Entry32* entry);

void FUN_140b006a0(Container* container, void* context)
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
        if (FUN_140afd0e0(context, it) == 0)
            break;
    }
}
}   // namespace f4m_140b006a0

// @f4 0x140b00710
namespace f4m_140b00710 {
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

int FUN_140afe630(void* context, Entry32* entry);

void FUN_140b00710(Container* container, void* context)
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
        if (FUN_140afe630(context, it) == 0)
            break;
    }
}
}   // namespace f4m_140b00710

// @f4 0x140b00780
namespace f4m_140b00780 {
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

int FUN_140afe940(void* context, Entry32* entry);

void FUN_140b00780(Container* container, void* context)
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
        if (FUN_140afe940(context, it) == 0)
            break;
    }
}
}   // namespace f4m_140b00780

// @f4 0x140b007f0
namespace f4m_140b007f0 {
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
void FUN_140b01300(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void FUN_140b007f0(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = FUN_1401a3650(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        FUN_140b01300(handler, &pack);
    }
}
}   // namespace f4m_140b007f0

// @f4 0x140b00860
namespace f4m_140b00860 {
class BGSInventoryItem {
public:
    struct Stack {
        uint8_t pad00[0x10];
        Stack* next;
    };
    void* object;
    Stack* stack;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& handleID) const;
};

extern "C" BGSInventoryInterface* DAT_1458d4980;

struct SmallU16Arr {
    uint32_t capacity; // bit 31 = inline
    uint32_t pad04;
    union {
        uint16_t* ptr;
        uint16_t inlineData[4];
    };
    uint32_t size;

    const uint16_t* data() const {
        return (capacity & 0x80000000u) ? inlineData : ptr;
    }
};

struct ItemEntry {
    uint32_t handleID;
    uint32_t pad04;
    SmallU16Arr indices;
};

struct SearchFunctor {
    uint32_t* targetIdx;
    bool* found;
};

extern "C" void FUN_140b00860(const ItemEntry* entry, SearchFunctor* fn) {
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(entry->handleID);
    if (!item) {
        return;
    }
    BGSInventoryItem::Stack* stack = item->stack;
    uint32_t arrIdx = 0;
    uint32_t stackIdx = 0;
    uint32_t cont;
    do {
        if (!stack) {
            break;
        }
        cont = 1;
        if (entry->indices.data()[arrIdx] == stackIdx) {
            if (stackIdx == *fn->targetIdx) {
                *fn->found = true;
            }
            cont = (*fn->found == false) ? 1 : 0;
            ++arrIdx;
            if (cont == 1 && arrIdx == entry->indices.size) {
                cont = 0;
            }
        }
        stack = stack->next;
        ++stackIdx;
    } while (cont == 1);
}
}   // namespace f4m_140b00860

// @f4 0x140b00900
namespace f4m_140b00900 {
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
void FUN_140b01150(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void FUN_140b00900(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = FUN_1401a3650(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        FUN_140b01150(handler, &pack);
    }
}
}   // namespace f4m_140b00900

// @f4 0x140b00970
namespace f4m_140b00970 {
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
void FUN_140b010a0(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void FUN_140b00970(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = FUN_1401a3650(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        FUN_140b010a0(handler, &pack);
    }
}
}   // namespace f4m_140b00970

// @f4 0x140b009e0
namespace f4m_140b009e0 {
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
void FUN_140b01200(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void FUN_140b009e0(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = FUN_1401a3650(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        FUN_140b01200(handler, &pack);
    }
}
}   // namespace f4m_140b009e0

// @f4 0x140b00a50
namespace f4m_140b00a50 {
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

namespace InventoryInterface {
// A handle to an inventory entry.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct Handle {
    uint32_t id;
};
}

// The barter menu.  src: RTTI
class BarterMenu {
public:
    // The barter data of one item.  src: modding community (Buffout 4 PDB, name)
    struct ItemBarterData;

    // BarterMenu::UpdateBarterPropertiesOnList  // src: modding community (Buffout 4 PDB)
    void FUN_140afc6a0(InventoryInterface::Handle& handle, ItemBarterData* data);
};

// A hash table: inventory handles to barter data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BarterTable {
public:
    struct Entry {
        InventoryInterface::Handle key;
        BarterMenu::ItemBarterData* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_0fc6f4971e05f4be3433330158b03990_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140b00a50(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_0fc6f4971e05f4be3433330158b03990_: updates the barter properties of each item (its type has no name in C++).
struct UpdateItems0fc6f497 {
    BSContainer::ForEachResult operator()(InventoryInterface::Handle& handle, BarterMenu::ItemBarterData*& data)
    {
        menu->FUN_140afc6a0(handle, data);
        return BSContainer::kContinue;
    }

    BarterMenu* menu;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BarterTable::FUN_140b00a50<UpdateItems0fc6f497>(UpdateItems0fc6f497& functor)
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
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140b00a50

// @f4 0x140b00af0
namespace f4m_140b00af0 {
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

// A hash table: ids to counts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class IntTable {
public:
    struct Entry {
        uint32_t key;
        int32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_4dacbd488d03addc31733c2f876cb7be_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140b00af0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_4dacbd488d03addc31733c2f876cb7be_: the work done on each entry (its type has no name in C++).
struct Work4dacbd48 {
    // _lambda_4dacbd488d03addc31733c2f876cb7be_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_140afdcf0(uint32_t key, int32_t value);

    BSContainer::ForEachResult operator()(uint32_t& key, int32_t& value) { return FUN_140afdcf0(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void IntTable::FUN_140b00af0<Work4dacbd48>(Work4dacbd48& functor)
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
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140b00af0

// @f4 0x140b00b90
namespace f4m_140b00b90 {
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

namespace InventoryInterface {
// A handle to an inventory entry.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct Handle {
    uint32_t id;
};
}

// The barter menu.  src: RTTI
class BarterMenu {
public:
    // The barter data of one item.  src: modding community (Buffout 4 PDB, name)
    struct ItemBarterData;

    // BarterMenu::UpdateBarterPropertiesOnList  // src: modding community (Buffout 4 PDB)
    void FUN_140afc6a0(InventoryInterface::Handle& handle, ItemBarterData* data);
};

// A hash table: inventory handles to barter data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BarterTable {
public:
    struct Entry {
        InventoryInterface::Handle key;
        BarterMenu::ItemBarterData* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_4dffb70ba3d9795d4189499512bd5bd7_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140b00b90(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_4dffb70ba3d9795d4189499512bd5bd7_: updates the barter properties of each item (its type has no name in C++).
struct UpdateItems4dffb70b {
    BSContainer::ForEachResult operator()(InventoryInterface::Handle& handle, BarterMenu::ItemBarterData*& data)
    {
        menu->FUN_140afc6a0(handle, data);
        return BSContainer::kContinue;
    }

    BarterMenu* menu;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BarterTable::FUN_140b00b90<UpdateItems4dffb70b>(UpdateItems4dffb70b& functor)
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
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140b00b90

// @f4 0x140b00c30
namespace f4m_140b00c30 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c52e70[];
extern const void* DAT_142c496c8[];

// The allocator of a BSTSmallArray with room for 16 bytes in place; bit 31 of the capacity says the items are local.
// src: RTTI (BSTSmallArrayHeapAllocator<16>)
struct Unknown140b00c30Allocator {
    uint32_t capacity;
    union {
        void* heap;
        uint32_t local[4];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown140b00c30Functor {
    const void* const* vtable;
    Unknown140b00c30Allocator* allocator;
};

// A BSTSmallArray<unsigned int, 4>.
struct Unknown140b00c30Array {
    uint32_t* Data()
    {
        if (allocator.capacity & 0x80000000) {
            return allocator.local;
        }
        return static_cast<uint32_t*>(allocator.heap);
    }

    void Add(uint32_t item)
    {
        Unknown140b00c30Functor functor;
        functor.vtable = DAT_142c52e70;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) uint32_t(item);
        }
    }

    Unknown140b00c30Allocator allocator;
    BSTArrayBase base;
};

// The lambda's capture: the array, by reference.
struct Unknown140b00c30Lambda {
    Unknown140b00c30Array* keys;
};

// One entry of a BSTHashMap<unsigned int, int>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown140b00c30Entry {
    uint32_t key;
    int32_t value;
    Unknown140b00c30Entry* next;
};

// A position in the map: the entry and the end of the table.
struct Unknown140b00c30Iterator {
    Unknown140b00c30Iterator(Unknown140b00c30Entry* entry, Unknown140b00c30Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->next; }

    Unknown140b00c30Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->next);
        return *this;
    }
    bool operator!=(Unknown140b00c30Entry* other) const { return entry != other; }

    Unknown140b00c30Entry* entry;
    Unknown140b00c30Entry* last;
};

// A BSTHashMap<unsigned int, int>.  src: PC_PDB_2019 (BSTScatterTableBase)
class Unknown140b00c30 {
public:
    Unknown140b00c30Iterator begin() const
    {
        Unknown140b00c30Iterator it(nullptr, nullptr);
        if (table) {
            it.entry = table;
            it.last = table + capacity;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown140b00c30Entry* end() const
    {
        Unknown140b00c30Entry* last;
        if (table) {
            last = table + capacity;
        } else {
            last = nullptr;
        }
        return last;
    }

    void FUN_140b00c30(const Unknown140b00c30Lambda& aFunctor) const;

    uint32_t traits;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Unknown140b00c30Entry* sentinel;
    uint64_t allocator;
    Unknown140b00c30Entry* table;
};

// Calls the functor on every entry of the map: each key goes to the end of the array.  src: PC_PDB_2019 0x140b00c30
void Unknown140b00c30::FUN_140b00c30(const Unknown140b00c30Lambda& aFunctor) const
{
    Unknown140b00c30Iterator it = begin();
    Unknown140b00c30Entry* last = end();
    for (; it != last; ++it) {
        aFunctor.keys->Add(it.entry->key);
    }
}
}   // namespace f4m_140b00c30

// @f4 0x140b00d40
namespace f4m_140b00d40 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FUN_140afd800(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void FUN_140b00d40(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FUN_140afd800(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_140b00d40

// @f4 0x140b00de0
namespace f4m_140b00de0 {
extern "C" uint32_t FUN_140afdbf0(void* visitor, uint32_t k0, uint32_t k1);
struct _140b00de0_Entry {
    uint32_t k0;
    uint32_t k1;
    _140b00de0_Entry* next;
};

struct _140b00de0_Iter {
    _140b00de0_Entry* cur;
    _140b00de0_Entry* end;

    _140b00de0_Iter(_140b00de0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140b00de0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140b00de0_Entry* entries;

    _140b00de0_Iter Begin() const {
        return _140b00de0_Iter(entries, cap);
    }

    _140b00de0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x140b00de0
void _140b00de0_TraverseEntries(_140b00de0_Table* table, void* visitor) {
    _140b00de0_Iter it = table->Begin();
    _140b00de0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_140afdbf0(visitor, it.cur->k0, it.cur->k1);
        it.Advance();
    }
}
}   // namespace f4m_140b00de0

// @f4 0x140b00e80
namespace f4m_140b00e80 {
// addr: 0x140b00e80
// src: PC_PDB_2019 0x140b00e80
// src: public symbol name, PC_PDB_2019 0x140b00e80

struct Entry_140b00e80
{   static bool IsSlotUnused(const Entry_140b00e80* apEntry, const Entry_140b00e80* apEnd) { return apEntry < apEnd && apEntry->next == 0; }
    uint32_t key;
    int32_t value;
    Entry_140b00e80* next;
};

struct Table_140b00e80
{
    uint8_t pad00[4];
    uint32_t count;
    uint8_t pad08[0x18];
    Entry_140b00e80* pTable;
};

struct Functor_140b00e80
{
    int32_t* total;
};

void FUN_140b00e80(const Table_140b00e80* self, const Functor_140b00e80* f)
{
    Entry_140b00e80* cur = 0;
    Entry_140b00e80* last = 0;
    if (self->pTable) {
        cur = self->pTable;
        last = self->pTable + self->count;
        while (Entry_140b00e80::IsSlotUnused(cur, last)) {
            ++cur;
        }
    }
    Entry_140b00e80* end = 0;
    if (self->pTable) {
        end = self->pTable + self->count;
    }
    while (cur != end) {
        *f->total += cur->value;
        do {
            ++cur;
        } while (cur < last && !cur->next);
    }
}
}   // namespace f4m_140b00e80

// @f4 0x140b00f00
namespace f4m_140b00f00 {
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

// src: RTTI
namespace BarterMenu {
// The barter data of one item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (count at +0x30)
struct ItemBarterData {
    uint8_t pad00[0x30];
    int32_t count;
};
}

// A hash table of inventory handles to barter data.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned (capacity at +4, entries at +0x20; 24-byte entries, an empty entry has no next)
class BarterTable {
public:
    struct Entry {
        uint32_t key;
        BarterMenu::ItemBarterData* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_ec47b9773173ebbde4bc1f6bf21a6e64_>  // src: modding community
    // (Buffout 4 PDB)
    template <class F>
    void FUN_140b00f00(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_ec47b9773173ebbde4bc1f6bf21a6e64_: adds up the counts (its type has no name in C++).
struct SumCounts {
    BSContainer::ForEachResult operator()(BarterTable::Entry& entry)
    {
        total += entry.value->count;
        return BSContainer::kContinue;
    }

    int32_t& total;
};

template <>
void BarterTable::FUN_140b00f00<SumCounts>(SumCounts& functor)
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
    while (entry != stop) {
        if (functor(*entry) != BSContainer::kContinue) {
            break;
        }
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140b00f00
