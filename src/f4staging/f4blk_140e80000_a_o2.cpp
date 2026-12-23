// src/f4staging/f4blk_140e80000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x140e8a0f0
namespace f4m_140e8a0f0 {
// FUN_140e8a0f0: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140e8a010, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140e8a0f0 {
public:
    virtual ~Result_140e8a0f0();

    volatile long refCount;  // 08
};

void FUN_140e8a010(Result_140e8a0f0* a_result, void* a_arg);

class Object_140e8a0f0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140e8a0f0** a_result);  // 20

    void FUN_140e8a0f0(void* a_arg);
};

void Object_140e8a0f0::FUN_140e8a0f0(void* a_arg)
{
    Result_140e8a0f0* result = 0;
    if (Unk04(&result)) {
        FUN_140e8a010(result, a_arg);
    }
    Result_140e8a0f0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140e8a0f0

// @f4 0x140e8a140
namespace f4m_140e8a140 {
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
uint32_t FUN_140e8a140(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140e8a140(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140e8a140

// @f4 0x140e8a210
namespace f4m_140e8a210 {
struct F4BlkSlot58 {
    void* target;
    unsigned char unk08[0x50];
};

struct F4BlkOwner {
    unsigned char unk00[0x40];
    F4BlkSlot58 slots[44];
};

void FUN_140e8b0b0(void* target, const unsigned __int64* value);

void FUN_140e8a210(F4BlkOwner* self, const unsigned __int64* value) {
    for (int i = 0; i < 44; ++i) {
        unsigned __int64 tmp = *value;
        FUN_140e8b0b0(self->slots[i].target, &tmp);
    }
}
}   // namespace f4m_140e8a210

// @f4 0x140e8a260
namespace f4m_140e8a260 {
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

uint32_t FUN_1401ab2c0(void* owner, Target* target);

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
        result = FUN_1401ab2c0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140e8a260(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140e8a260

// @f4 0x140e8a2f0
namespace f4m_140e8a2f0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

void FUN_140af0a00(const BGSInventoryItem& arItem, unsigned int auiStackIndex, float& arfValue, int& ariCount);   // InventoryUserUIUtils::ItemChangeComparator::SetItemInfoHelper (protected)

extern float DAT_145a66b78;   // the compared item's value
extern int DAT_145a66b84;     // the compared item's count

// The lambda in AIProcess_MiddleHigh.cpp that records the item information of the object.
struct SetItemInfoFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arItem.pObject == pObject)
        {
            FUN_140af0a00(arItem, 0, DAT_145a66b78, DAT_145a66b84);
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    TESBoundObject* pObject;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the functor.
class lambda_b0ccfa3fc6b75fb6191ae534292a3eac
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
            eResult = rFunctor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    const SetItemInfoFunctor& rFunctor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x140e8a2f0
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_b0ccfa3fc6b75fb6191ae534292a3eac>(const lambda_b0ccfa3fc6b75fb6191ae534292a3eac& arFunc);
}   // namespace f4m_140e8a2f0

// @f4 0x140e8a4a0
namespace f4m_140e8a4a0 {
// Holds the spin lock for its scope (null lock allowed).
struct BSAutoLock_140e8a4a0
{
    explicit BSAutoLock_140e8a4a0(BSSpinLock* lock) throw() : lock(lock)
    {
        if (lock)
            lock->Lock();
    }
    ~BSAutoLock_140e8a4a0() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Form_140e8a4a0
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
};

struct Entry_140e8a4a0
{
    Form_140e8a4a0* form;       // 0x00
    char pad08[0x20];
};

struct EntryArray_140e8a4a0
{
    Entry_140e8a4a0* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_140e8a4a0* begin() { return size == 0 ? 0 : data; }
    Entry_140e8a4a0* end() { return size == 0 ? 0 : data + size; }
};

struct Inner_140e8a4a0
{
    char pad00[0x280];
    BSSpinLock lock;            // 0x280
    EntryArray_140e8a4a0 entries;   // 0x288
};

struct Visitor_140e8a4a0;
void FUN_140011500(Visitor_140e8a4a0* visitor, Entry_140e8a4a0* entry);

struct Owner_140e8a4a0
{
    char pad00[8];
    Inner_140e8a4a0* inner;     // 0x08

    int FUN_140e8a4a0(uint8_t type, Visitor_140e8a4a0** visitor);
};

int Owner_140e8a4a0::FUN_140e8a4a0(uint8_t type, Visitor_140e8a4a0** visitor)
{
    BSSpinLock* lock;
    if (inner)
    {
        lock = &inner->lock;
        if (lock)
            lock->Lock();
    }
    else
    {
        lock = 0;
    }
    if (inner)
    {
        EntryArray_140e8a4a0* array = &inner->entries;
        if (array)
        {
            Entry_140e8a4a0* it = array->begin();
            Entry_140e8a4a0* last = array->end();
            for (; it != last; ++it)
            {
                if (it->form->type == type)
                    FUN_140011500(*visitor, it);
            }
        }
    }
    if (lock)
        lock->Unlock();
    return 1;
}
}   // namespace f4m_140e8a4a0

// @f4 0x140e8a930
namespace f4m_140e8a930 {
struct TableBase_140e8a930;
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();
int FUN_140e89470(TableBase_140e8a930* table, void* key) throw();

struct BSAutoLock_140e8a930
{
    explicit BSAutoLock_140e8a930(BSSpinLock* lock) throw() : lock(lock) { if (lock) FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140e8a930() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Pad_140e8a930 { char pad[0x280]; };
struct LockBase_140e8a930 : BSSpinLock {};
struct TableBase_140e8a930 { char table[8]; };
struct Data_140e8a930 : Pad_140e8a930, LockBase_140e8a930, TableBase_140e8a930 {};

struct Holder_140e8a930
{
    void* pad;
    Data_140e8a930* data;       // 0x08

    int FUN_140e8a930(void* key);
};

int Holder_140e8a930::FUN_140e8a930(void* key)
{
    BSAutoLock_140e8a930 guard(data);
    if (data) {
        TableBase_140e8a930* t = data;
        if (t)
            return FUN_140e89470(t, key);
    }
    return 1;
}
}   // namespace f4m_140e8a930

// @f4 0x140e8aad0
namespace f4m_140e8aad0 {
struct Callable_140e8aad0 {
    uint64_t unk00;                       
};

struct Target_140e8aad0 {
    uint8_t unk000[0x280];                
    BSSpinLock lock;                      
    Callable_140e8aad0 callable;          
};

struct Self_140e8aad0 {
    uint64_t unk00;                       
    Target_140e8aad0* target;             
};

extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t mode);
extern "C" int FUN_140e89940(Callable_140e8aad0* callable, void** args);

int FUN_140e8aad0(Self_140e8aad0* self, void* arg)
{
    void* value = arg;
    uint8_t code = 0x2b;

    BSSpinLock* lock = self->target ? &self->target->lock : 0;
    if (lock)
        FUN_1400244d0(lock, 0);

    int result;
    if (self->target) {
        Callable_140e8aad0* callable = &self->target->callable;
        if (callable) {
            void* args[2];
            args[0] = &code;
            args[1] = &value;
            result = FUN_140e89940(callable, args);
        } else {
            result = 1;
        }
    } else {
        result = 1;
    }

    if (lock)
        lock->Unlock();
    return result;
}
}   // namespace f4m_140e8aad0

// @f4 0x140e8ab90
namespace f4m_140e8ab90 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140e8a790(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140e8ab90(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140e8a790(process, 0x2b, &slot);
}
}   // namespace f4m_140e8ab90

// @f4 0x140e8abb0
namespace f4m_140e8abb0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140e8a690(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140e8abb0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140e8a690(process, 0x2b, &slot);
}
}   // namespace f4m_140e8abb0

// @f4 0x140e8abd0
namespace f4m_140e8abd0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140e8a590(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140e8abd0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140e8a590(process, 0x2b, &slot);
}
}   // namespace f4m_140e8abd0

// @f4 0x140e8abf0
namespace f4m_140e8abf0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140e8a9d0(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140e8abf0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140e8a9d0(process, 0x2b, &slot);
}
}   // namespace f4m_140e8abf0

// @f4 0x140e8ac10
namespace f4m_140e8ac10 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140e8a3a0(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140e8ac10(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140e8a3a0(process, 0x2b, &slot);
}
}   // namespace f4m_140e8ac10

// @f4 0x140e8ad50
namespace f4m_140e8ad50 {
struct BGSBodyPart {
    BSFixedString NodeName;
    char pad08[0x10d];
    struct {
        uint8_t cType;
    } Data;
};

struct NiNode;

struct NiAVObject {
    virtual void Unk_00() = 0;
    virtual void Unk_08() = 0;
    virtual const void* Unk_10() = 0;
    virtual const NiNode* IsNode_Const() const = 0;
    virtual NiNode* IsNode() = 0;
};

struct MiddleHighProcessData {
    char pad00[0x120];
    NiNode* pDamageRootNode[26];
};

struct DamageRootNodeSetter {
    MiddleHighProcessData* rMiddleHighData;
    NiNode* pRootNode;
};

struct BGSBodyPartData {
    char pad00[0x58];
    BGSBodyPart* pPartArray[26];
};

extern "C" {
    bool FUN_14055d030(const BGSBodyPart* part);
    const char* FUN_141b41fe0(const BSFixedString* str);
    NiAVObject* FUN_141c93980(NiNode* rootNode, const BSFixedString* name, bool param3, bool param4);
}

// BGSBodyPartData::ForEachPart<DamageRootNodeSetter> // src: PDB 1.10.155
void FUN_140e8ad50(BGSBodyPartData* thisPtr, const DamageRootNodeSetter* arFunctor) {
    BGSBodyPart** pPartArray = thisPtr->pPartArray;
    for (size_t i = 26; i != 0; --i) {
        BGSBodyPart* part = *pPartArray;
        if (part != nullptr) {
            NiAVObject* objectByName;
            NiNode* node;
            if (FUN_14055d030(part) &&
                FUN_141b41fe0(&part->NodeName) != nullptr &&
                (objectByName = FUN_141c93980(arFunctor->pRootNode, &part->NodeName, true, true)) != nullptr) {
                node = objectByName->IsNode();
            } else {
                node = nullptr;
            }
            arFunctor->rMiddleHighData->pDamageRootNode[part->Data.cType] = node;
        }
        ++pPartArray;
    }
}
}   // namespace f4m_140e8ad50

// @f4 0x140e8adf0
namespace f4m_140e8adf0 {
struct BSTEventSinkActorInventoryEvent;  // BSTEventSink<ActorInventoryEvent>

// BSTArray<BSTEventSink<ActorInventoryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorInventoryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorInventoryEvent>*, BSTEventSink<ActorInventoryEvent>*>: tells whether two items are the same.
struct BSTEventSinkActorInventoryEventEqualFunctor {
    bool operator()(const BSTEventSinkActorInventoryEvent* a, const BSTEventSinkActorInventoryEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkActorInventoryEventPtrArray& array, BSTEventSinkActorInventoryEvent*& key, BSTEventSinkActorInventoryEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActorInventoryEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140e8adf0

// @f4 0x140e8ae50
namespace f4m_140e8ae50 {
struct BSTEventSinkActorInventoryEvent;  // BSTEventSink<ActorInventoryEvent>

// BSTArray<BSTEventSink<ActorInventoryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorInventoryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorInventoryEventPtrArray& array, BSTEventSinkActorInventoryEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorInventoryEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140e8ae50

// @f4 0x140e8aeb0
namespace f4m_140e8aeb0 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_140e8aeb0 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool FUN_140e8aeb0(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_140e8aeb0::FUN_140e8aeb0(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140e8aeb0

// @f4 0x140e8af10
namespace f4m_140e8af10 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_140e8af10 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool FUN_140e8af10(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_140e8af10::FUN_140e8af10(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140e8af10

// @f4 0x140e8af70
namespace f4m_140e8af70 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140e8af70 {
    void* items[32];
    PointerBlock140e8af70* next;
};

struct SegmentIterator140e8af70 {
    void** current;
    PointerBlock140e8af70* block;

    SegmentIterator140e8af70(void** position, PointerBlock140e8af70* owner) : current(position), block(owner) {}
    SegmentIterator140e8af70(const SegmentIterator140e8af70& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140e8af70 {
    void* unk00;
    PointerBlock140e8af70* readBlock;
    void* unk10;
    PointerBlock140e8af70* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140e8af70* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140e8af70 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140e8af70(Normalize(writeCursor), 0)
                                         : SegmentIterator140e8af70(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedPointerArray_Contains_140e8af70(SegmentedPointerArray140e8af70* array, void* const* value)
{
    SegmentIterator140e8af70 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140e8af70* block = it.block;
    while (current != end) {
        if (*current == *value)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return false;
}
}   // namespace f4m_140e8af70
