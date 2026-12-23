// src/f4staging/f4blk_140e10000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140e18050
namespace f4m_140e18050 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e18050 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140e18050* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140e18050* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e18050 {
    explicit ReadLockGuard140e18050(ReadWriteLock140e18050* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140e18050() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140e18050* lock;
};

struct Collection140e18050 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e18050 lock;  // 78

    void FUN_140e18050(void* argument);
};
// Work on the items with `argument`.
void FUN_140e17f80(void* items, void* argument) throw();

// Run FUN_140e17f80 on the items under the read lock.
void Collection140e18050::FUN_140e18050(void* argument)
{
    ReadLockGuard140e18050 guard(&lock);
    FUN_140e17f80(items, argument);
}
}   // namespace f4m_140e18050

// @f4 0x140e180a0
namespace f4m_140e180a0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140e174e0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140e180a0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140e174e0(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140e180a0

// @f4 0x140e180e0
namespace f4m_140e180e0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140e175b0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140e180e0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140e175b0(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140e180e0

// @f4 0x140e18120
namespace f4m_140e18120 {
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
uint32_t FUN_140e18120(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140e18120(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140e18120

// @f4 0x140e181f0
namespace f4m_140e181f0 {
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

uint32_t FUN_1401ab280(void* owner, Target* target);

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
        result = FUN_1401ab280(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140e181f0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140e181f0

// @f4 0x140e18280
namespace f4m_140e18280 {
namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class TBO_InstanceData;
class TESBoundObject;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

struct ContainerObject {
    int32_t iCount;
    TESBoundObject* pObj;
    void* pItemExtra;
};

struct InventoryStack {
    void* pVftable;
    uint32_t uiRefCount;
    uint32_t uiPad0C;
    InventoryStack* spNextStack;
    ExtraDataList* spExtra;
    uint32_t uiCount;
    uint16_t usFlags;
};

struct InventoryItem {
    TESBoundObject* pObject;
    InventoryStack* spStackData;
};

struct FindEquippedExtraFunctor {
    TESBoundObject* pObject;
    TBO_InstanceData* pInstanceData;
    uint32_t uiSlotIndex;
    uint32_t uiPad14;
    ExtraDataList* pExtra;
};

struct ForEachContainerLambda {
    InventoryItem* pItem;
    FindEquippedExtraFunctor* pFunctor;

    BSContainer::ForEachResult operator()(ContainerObject* apObj) const {
        BSContainer::ForEachResult eResult = BSContainer::CONTINUE;
        if (apObj) {
            uint32_t uiCount = static_cast<uint32_t>(apObj->iCount);
            InventoryItem* pCurItem = pItem;
            pCurItem->pObject = apObj->pObj;
            InventoryStack* pStack = pCurItem->spStackData;
            if (pStack) {
                if (uiCount < 1u) {
                    uiCount = 1u;
                }
                pStack->uiCount = uiCount;
            }

            FindEquippedExtraFunctor* pData = pFunctor;
            InventoryItem* pItemPtr = pItem;
            eResult = BSContainer::CONTINUE;
            if (pItemPtr->pObject == pData->pObject) {
                InventoryStack* pIter = pItemPtr->spStackData;
                do {
                    if (!pIter) {
                        break;
                    }
                    TBO_InstanceData* pWanted = pData->pInstanceData;
                    if (pIter->spExtra->GetInstanceData() == pWanted) {
                        if ((pIter->usFlags & (1u << pData->uiSlotIndex)) != 0) {
                            pData->pExtra = pIter->spExtra;
                        }
                    }
                    pIter = pIter->spNextStack;
                } while (!pData->pExtra);
                eResult = BSContainer::STOP;
            }
        }
        return eResult;
    }
};

class BaseFormComponent {
public:
    void* pVftable;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    template <class TFunctor>
    BSContainer::ForEachResult ForEachContainerObject(const TFunctor& arFunc);
};

// src: PC_PDB_2019 0x140e18280
template <>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ForEachContainerLambda>(const ForEachContainerLambda& arFunc) {
    BSContainer::ForEachResult eResult = BSContainer::CONTINUE;
    for (uint32_t uiIndex = 0; uiIndex < uiNumContainerObjects; ++uiIndex) {
        eResult = arFunc(pContainerObjectsA[uiIndex]);
        if (eResult != BSContainer::CONTINUE) {
            uiIndex = uiNumContainerObjects;
        }
    }
    return eResult;
}
}   // namespace f4m_140e18280

// @f4 0x140e18390
namespace f4m_140e18390 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d61f8[];
extern void FUN_140078140(uint64_t);
extern uint64_t FUN_14008a430(uint64_t);
extern uint64_t FUN_140098fd0(uint64_t);
extern void FUN_140e176d0(uint64_t, uint64_t);

void FUN_140e18390(uint64_t argument1,int64_t argument2,int64_t *argument3,uint64_t argument4)
{
  int value1;
  int64_t value2;
  int64_t value3;
  int64_t *value4;

  value2 = (int64_t)__RTDynamicCast((void *)(argument1), (int32_t)(0), (void *)(DAT_1436cb140), (void *)(DAT_1436d61f8), (int)(0));
  if (value2 == 0) {
    return;
  }
  if (((argument3 != (int64_t *)0x0) ||
      ((argument2 != 0 && (argument3 = (int64_t *)FUN_14008a430((uint64_t)(argument2)), argument3 != (int64_t *)0x0)))
      ) && (value3 = ((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3)), value3 != 0)) {
    FUN_140e176d0((uint64_t)(value3), (uint64_t)(argument4));
  }
  value4 = *(int64_t **)(value2 + 8);
  if (value4 == (int64_t *)0x0) {
    if (argument2 == 0) {
      return;
    }
    value4 = (int64_t *)FUN_140098fd0((uint64_t)(argument2));
    if (value4 == (int64_t *)0x0) {
      return;
    }
  }
  value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x348)))((uint64_t)(value4)));
  if ((value1 == 0) && (value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x358))))((uint64_t)(value4)), value1 == 0)) {
    FUN_140078140((uint64_t)(value4));
  }
  return;
}
}   // namespace f4m_140e18390

// @f4 0x140e18460
namespace f4m_140e18460 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d61f8[];
extern uint64_t FUN_14008a430(uint64_t);
extern uint64_t FUN_140098fd0(uint64_t);
extern void FUN_140e17750(uint64_t, uint64_t);

void FUN_140e18460(uint64_t argument1,int64_t argument2,int64_t *argument3,uint64_t *argument4)
{
  int value1;
  int64_t value2;
  int64_t value3;
  int64_t *value4;

  value2 = (int64_t)__RTDynamicCast((void *)(argument1), (int32_t)(0), (void *)(DAT_1436cb140), (void *)(DAT_1436d61f8), (int)(0));
  if (value2 == 0) {
    return;
  }
  if (((argument3 != (int64_t *)0x0) ||
      ((argument2 != 0 && (argument3 = (int64_t *)FUN_14008a430((uint64_t)(argument2)), argument3 != (int64_t *)0x0)))
      ) && (value3 = ((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3)), value3 != 0)) {
    FUN_140e17750((uint64_t)(value3), (uint64_t)(argument4));
  }
  value4 = *(int64_t **)(value2 + 8);
  if (value4 == (int64_t *)0x0) {
    if (argument2 == 0) {
      return;
    }
    value4 = (int64_t *)FUN_140098fd0((uint64_t)(argument2));
    if (value4 == (int64_t *)0x0) {
      return;
    }
  }
  value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x348)))((uint64_t)(value4)));
  if ((value1 == 0) && (value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x358))))((uint64_t)(value4)), value1 == 0)) {
    *(uint8_t *)*argument4 = 1;
  }
  return;
}
}   // namespace f4m_140e18460

// @f4 0x140e18530
namespace f4m_140e18530 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d61f8[];
extern void FUN_140078340(uint64_t, uint8_t);
extern uint64_t FUN_14008a430(uint64_t);
extern uint64_t FUN_140098fd0(uint64_t);
extern void FUN_140e17ae0(uint64_t, uint64_t);

void FUN_140e18530(uint64_t argument1,int64_t argument2,int64_t *argument3,uint64_t argument4)
{
  int value1;
  int64_t value2;
  int64_t value3;
  int64_t *value4;

  value2 = (int64_t)__RTDynamicCast((void *)(argument1), (int32_t)(0), (void *)(DAT_1436cb140), (void *)(DAT_1436d61f8), (int)(0));
  if (value2 == 0) {
    return;
  }
  if (((argument3 != (int64_t *)0x0) ||
      ((argument2 != 0 && (argument3 = (int64_t *)FUN_14008a430((uint64_t)(argument2)), argument3 != (int64_t *)0x0)))
      ) && (value3 = ((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3)), value3 != 0)) {
    FUN_140e17ae0((uint64_t)(value3), (uint64_t)(argument4));
  }
  value4 = *(int64_t **)(value2 + 8);
  if (value4 == (int64_t *)0x0) {
    if (argument2 == 0) {
      return;
    }
    value4 = (int64_t *)FUN_140098fd0((uint64_t)(argument2));
    if (value4 == (int64_t *)0x0) {
      return;
    }
  }
  value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x348)))((uint64_t)(value4)));
  if (value1 == 0) {
    value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x358)))((uint64_t)(value4)));
    if (value1 == 0) {
      FUN_140078340((uint64_t)(value4), (uint8_t)(1));
    }
  }
  return;
}
}   // namespace f4m_140e18530

// @f4 0x140e18610
namespace f4m_140e18610 {
typedef uint64_t (*Callback1R)(uint64_t);
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d61f8[];
extern uint64_t FUN_14008a430(uint64_t);
extern uint64_t FUN_140098fd0(uint64_t);
extern void FUN_140c63450(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_140e17b60(uint64_t, uint64_t);

void FUN_140e18610(uint64_t argument1,int64_t argument2,int64_t *argument3,uint64_t *argument4)
{
  int64_t value1;
  int64_t value2;
  uint64_t value3;

  value1 = (int64_t)__RTDynamicCast((void *)(argument1), (int32_t)(0), (void *)(DAT_1436cb140), (void *)(DAT_1436d61f8), (int)(0));
  if (value1 == 0) {
    return;
  }
  if (((argument3 != (int64_t *)0x0) ||
      ((argument2 != 0 && (argument3 = (int64_t *)FUN_14008a430((uint64_t)(argument2)), argument3 != (int64_t *)0x0)))
      ) && (value2 = ((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3)), value2 != 0)) {
    FUN_140e17b60((uint64_t)(value2), (uint64_t)(argument4));
  }
  value1 = *(int64_t *)(value1 + 8);
  if (value1 == 0) {
    if (argument2 == 0) {
      return;
    }
    value1 = FUN_140098fd0((uint64_t)(argument2));
    if (value1 == 0) {
      return;
    }
  }
  value3 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument4 + 0x3e0)))((uint64_t)((int64_t *)*argument4), (uint64_t)(3));
  FUN_140c63450((uint64_t)(value3), (uint64_t)(value1), (uint64_t)(*(uint64_t *)argument4[1]), (uint64_t)(0));
  return;
}
}   // namespace f4m_140e18610

// @f4 0x140e186e0
namespace f4m_140e186e0 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d61f8[];
extern uint64_t FUN_14008a430(uint64_t);
extern uint64_t FUN_140098fd0(uint64_t);
extern uint64_t FUN_140e12560(uint64_t, uint64_t);
extern void FUN_140e17cf0(uint64_t, uint64_t);

void FUN_140e186e0(uint64_t argument1,int64_t argument2,int64_t *argument3,uint64_t *argument4)
{
  uint8_t value1;
  int value2;
  int64_t value3;
  int64_t value4;
  int64_t *value5;

  value3 = (int64_t)__RTDynamicCast((void *)(argument1), (int32_t)(0), (void *)(DAT_1436cb140), (void *)(DAT_1436d61f8), (int)(0));
  if (value3 == 0) {
    return;
  }
  if (((argument3 != (int64_t *)0x0) ||
      ((argument2 != 0 && (argument3 = (int64_t *)FUN_14008a430((uint64_t)(argument2)), argument3 != (int64_t *)0x0)))
      ) && (value4 = ((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3)), value4 != 0)) {
    FUN_140e17cf0((uint64_t)(value4), (uint64_t)(argument4));
  }
  value5 = *(int64_t **)(value3 + 8);
  if (value5 == (int64_t *)0x0) {
    if (argument2 == 0) {
      return;
    }
    value5 = (int64_t *)FUN_140098fd0((uint64_t)(argument2));
    if (value5 == (int64_t *)0x0) {
      return;
    }
  }
  value2 = (int32_t)(((Callback1R)(*(uint64_t *)(*value5 + 0x348)))((uint64_t)(value5)));
  if ((value2 == 0) && (value2 = (int32_t)(((Callback1R)(*(uint64_t *)(*value5 + 0x358))))((uint64_t)(value5)), value2 == 0)) {
    value1 = (uint8_t)FUN_140e12560((uint64_t)(argument4[1]), (uint64_t)(value5));
    *(uint8_t *)*argument4 = value1;
  }
  return;
}
}   // namespace f4m_140e186e0

// @f4 0x140e188b0
namespace f4m_140e188b0 {
extern "C" void FUN_141b10930(void* self);
extern "C" void FUN_140e17bf0(void* self, void* param);
extern "C" void FUN_141b10bf0(void* self);

struct FUN_14041f820_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void FUN_140e188b0(FUN_14041f820_Struct* self, void* param)
{
    void* p = self->unkf8;
    if (p != nullptr)
    {
        void* rbx = (uint8_t*)p + 0x78;
        void* local = param;
        FUN_141b10930(rbx);
        FUN_140e17bf0((uint8_t*)p + 0x58, &local);
        if (rbx != nullptr)
        {
            FUN_141b10bf0(rbx);
        }
    }
}
}   // namespace f4m_140e188b0

// @f4 0x140e18900
namespace f4m_140e18900 {
extern "C" void FUN_141b10930(void* self);
extern "C" void FUN_140e179e0(void* self, void* param);
extern "C" void FUN_141b10bf0(void* self);

struct FUN_14041f820_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void FUN_140e18900(FUN_14041f820_Struct* self, void* param)
{
    void* p = self->unkf8;
    if (p != nullptr)
    {
        void* rbx = (uint8_t*)p + 0x78;
        void* local = param;
        FUN_141b10930(rbx);
        FUN_140e179e0((uint8_t*)p + 0x58, &local);
        if (rbx != nullptr)
        {
            FUN_141b10bf0(rbx);
        }
    }
}
}   // namespace f4m_140e18900

// @f4 0x140e18ab0
namespace f4m_140e18ab0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140e187c0(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140e18ab0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140e187c0(process, 0x2b, &slot);
}
}   // namespace f4m_140e18ab0

// @f4 0x140e18bb0
namespace f4m_140e18bb0 {
class Handler
{
public:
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
    virtual bool unknown058(uint64_t key, uint8_t flag, uint32_t third, uint64_t value, uint8_t fifth);
};

struct Object
{
    uint8_t unknown000[0x3c8];
    Handler* handlers[4];
};

struct Result
{
    uint64_t key;
    uint8_t state;
    uint8_t flag;
    uint8_t unknown00a[0x6];
    uint64_t value;
};

void FUN_140e18bb0(Object* object, Result* result)
{
    bool proceed = true;
    for (uint32_t index = 0; index < 4; ++index)
    {
        if (!proceed)
            break;
        Handler* handler = object->handlers[index];
        if (handler)
        {
            uint64_t value = result->value;
            bool ok = handler->unknown058(result->key, result->flag, 0, value, 0);
            result->state = ok;
        }
        proceed = (result->state == 0);
    }
}
}   // namespace f4m_140e18bb0

// @f4 0x140e18c30
namespace f4m_140e18c30 {
extern "C" void FUN_140c63910(void* self, uint8_t value);

extern "C" void FUN_140e18c30(void* self, uint8_t* value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x3C8;
    uint64_t count = 4;
    do {
        void* obj = *reinterpret_cast<void**>(p);
        if (obj != nullptr) {
            FUN_140c63910(obj, *value);
        }
        p += 8;
    } while (--count);
}
}   // namespace f4m_140e18c30

// @f4 0x140e18c80
namespace f4m_140e18c80 {
class MagicItem;

// src: RTTI
class MagicCaster
{
public:
    virtual ~MagicCaster();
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
    // src: reasoned name. Slot 22: ActorMagicCaster returns its casting source (left hand, right hand, voice,
    // instant), the base returns 0; the result picks the visitor's caster bit.
    virtual uint32_t GetCastingSource() const;

    char m_pad[0x20];
    MagicItem* pCurrentSpell;  // +0x28
    uint32_t eState;           // +0x30
};

// src: RTTI
class ActorMagicCaster : public MagicCaster
{
};

// src: PC_PDB_2019 (layout in the pack)
class IsCastingMagicCasterVisitor
{
public:
    // src: reasoned name. Notes which casting sources are casting (pSpell, if set) and asks to go on while
    // all casters are wanted or none was found yet.
    bool operator()(MagicCaster* caster)
    {
        if (caster)
        {
            uint32_t source = caster->GetCastingSource();
            MagicItem* spell = caster->pCurrentSpell;
            if (spell && (!bIgnoreReadyState || caster->eState != 3) && (!pSpell || spell == pSpell))
                ucCastersCasting |= 1 << source;
        }
        return bFindAllCasters || !ucCastersCasting;
    }

    MagicItem* pSpell;              // +0x0
    bool bIgnoreReadyState;         // +0x8
    bool bFindAllCasters;           // +0x9
    unsigned char ucCastersCasting; // +0xa
};

// src: PC_PDB_2019
class Actor
{
public:
    template <class T>
    void ForEachMagicCaster(T& visitor);

    char m_pad[0x3c8];
    ActorMagicCaster* pMagicCastersA[4];  // +0x3c8
};

// src: PC_PDB_2019 0x140e18c80
template <class T>
void Actor::ForEachMagicCaster(T& visitor)
{
    bool bContinue = true;
    for (uint32_t i = 0; i < 4 && bContinue; ++i)
        bContinue = visitor(pMagicCastersA[i]);
}

template void Actor::ForEachMagicCaster<IsCastingMagicCasterVisitor>(IsCastingMagicCasterVisitor& visitor);
}   // namespace f4m_140e18c80

// @f4 0x140e18d20
namespace f4m_140e18d20 {
extern "C" void FUN_140c54400(void* self, void* arg);

extern "C" void FUN_140e18d20(void* self, void** arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x3C8;
    uint64_t count = 4;
    do {
        void* obj = *reinterpret_cast<void**>(p);
        if (obj != nullptr) {
            FUN_140c54400(obj, *arg);
        }
        p += 8;
    } while (--count);
}
}   // namespace f4m_140e18d20

// @f4 0x140e18d70
namespace f4m_140e18d70 {
class Child_140e18d70
{
public:
    virtual void Slot0();
    virtual void SetValue(float value);
};

class Owner_140e18d70
{
public:
    void FUN_140e18d70(const float* value);

    char pad00[0x3c8];
    Child_140e18d70* children[4];   // 0x3c8
};

void Owner_140e18d70::FUN_140e18d70(const float* value)
{
    for (int i = 0; i < 4; ++i)
    {
        if (children[i])
            children[i]->SetValue(*value);
    }
}
}   // namespace f4m_140e18d70

// @f4 0x140e18dc0
namespace f4m_140e18dc0 {
int FUN_140c68c20(void* a, void* b);

struct Node_140e18dc0;

struct Entry_140e18dc0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct EntryArray_140e18dc0 {
    Entry_140e18dc0** items;
    uint8_t unk08[0x10];
    uint32_t count;
};

struct Holder_140e18dc0 {
    void* unk00;
    EntryArray_140e18dc0* list;
};

void FUN_140e18dc0(Holder_140e18dc0* holder, void* target)
{
    EntryArray_140e18dc0* list = holder->list;
    if (list == 0)
        return;

    uint32_t count = list->count;
    uint32_t index = 0;
    if (count != 0) {
        do {
            int result = FUN_140c68c20(target, holder->list->items[index]);
            index = (result != 1) ? count : index;
            ++index;
        } while (index < count);
    }
}
}   // namespace f4m_140e18dc0

// @f4 0x140e18e30
namespace f4m_140e18e30 {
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
    // ExtraDataList::GetInstanceData  // src: modding community (Buffout 4 PDB)
    TBO_InstanceData* FUN_14008a430();
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// Finds the extra data of the equipped stack with one instance.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct FindEquippedExtraFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        TBO_InstanceData* wanted = instance;
        if (stack.extra->FUN_14008a430() == wanted && (stack.flags & (1 << flagBit)) != 0) {
            found = stack.extra;
        }
        return found == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }

    TESBoundObject* object;
    TBO_InstanceData* instance;  // src: reasoned (+0x8)
    uint32_t flagBit;            // src: reasoned (+0x10)
    ExtraDataList* found;        // src: reasoned (+0x18)
};

// Calls the functor on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<FindEquippedExtraFunctor>(FindEquippedExtraFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_140e18e30

// @f4 0x140e18ea0
namespace f4m_140e18ea0 {
struct Node_140e18ea0 {
    char pad0[0x10];
    Node_140e18ea0* next;
    void* key;
    char pad1[0x4];
    uint16_t mask;
};

struct Visitor_140e18ea0 {
    void* vptr;
    void* target;
    uint32_t bit;
    void* result;
    void* (*fn)(Visitor_140e18ea0*, Node_140e18ea0*);
};

struct Owner_140e18ea0 {
    void* pad;
    Node_140e18ea0* head;
};

void* FUN_14008a430(void* p);

int FUN_140e18ea0(Owner_140e18ea0* self, Visitor_140e18ea0* v)
{
    int result = 1;
    Node_140e18ea0* node = self->head;
    do {
        if (!node)
            break;
        void* target = v->target;
        if (FUN_14008a430(node->key) == target && (node->mask & (1 << v->bit)))
            v->result = v->fn(v, node);
        node = node->next;
        result = v->result == 0;
    } while (result == 1);
    return result;
}
}   // namespace f4m_140e18ea0

// @f4 0x140e18f20
namespace f4m_140e18f20 {
struct BSTEventSinkSoulsTrapped_Event;  // BSTEventSink<SoulsTrapped::Event>

// BSTArray<BSTEventSink<SoulsTrapped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSoulsTrapped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<SoulsTrapped::Event>*, BSTEventSink<SoulsTrapped::Event>*>: tells whether two items are the same.
struct BSTEventSinkSoulsTrapped_EventEqualFunctor {
    bool operator()(const BSTEventSinkSoulsTrapped_Event* a, const BSTEventSinkSoulsTrapped_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkSoulsTrapped_EventPtrArray& array, BSTEventSinkSoulsTrapped_Event*& key, BSTEventSinkSoulsTrapped_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkSoulsTrapped_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140e18f20

// @f4 0x140e18f80
namespace f4m_140e18f80 {
struct BSTEventSinkSoulsTrapped_Event;  // BSTEventSink<SoulsTrapped::Event>

// BSTArray<BSTEventSink<SoulsTrapped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSoulsTrapped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSoulsTrapped_EventPtrArray& array, BSTEventSinkSoulsTrapped_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSoulsTrapped_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140e18f80

// @f4 0x140e18fe0
namespace f4m_140e18fe0 {
struct BSTEventSinkSpellsLearned_Event;  // BSTEventSink<SpellsLearned::Event>

// BSTArray<BSTEventSink<SpellsLearned::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellsLearned_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<SpellsLearned::Event>*, BSTEventSink<SpellsLearned::Event>*>: tells whether two items are the same.
struct BSTEventSinkSpellsLearned_EventEqualFunctor {
    bool operator()(const BSTEventSinkSpellsLearned_Event* a, const BSTEventSinkSpellsLearned_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkSpellsLearned_EventPtrArray& array, BSTEventSinkSpellsLearned_Event*& key, BSTEventSinkSpellsLearned_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkSpellsLearned_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140e18fe0
