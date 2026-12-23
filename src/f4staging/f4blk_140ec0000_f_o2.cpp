// src/f4staging/f4blk_140ec0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140ecf290
namespace f4m_140ecf290 {
struct Node_140ecf290
{
    char pad[0x128];
    void** children;        // 0x128
    uint16_t pad130;
    uint16_t childCount;    // 0x132
};

struct Args_140ecf290
{
    void* a;
    void** b;
    void** c;
    void** d;
};

void FUN_140e9fd60(void* a, void* child, void* b, void* c, void* d);

int FUN_140ecf290(Node_140ecf290* node, Args_140ecf290* args)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= node->childCount)
            done = true;
        else
        {
            void* child = node->children[i];
            if (child)
                FUN_140e9fd60(args->a, child, *args->b, *args->c, *args->d);
            ++i;
        }
    }
    return 1;
}
}   // namespace f4m_140ecf290

// @f4 0x140ecf360
namespace f4m_140ecf360 {
struct Item;
struct Arg;
struct Target;

bool FUN_141025f90(Item* item, Arg* arg);
int FUN_140ede090(Target* target, Item* item);

class Holder {
public:
    int Visit(Target* target, Arg* arg);

    uint8_t pad0[0x10];
    Item** items;
    uint16_t pad2;
    uint16_t count;
};

int Holder::Visit(Target* target, Arg* arg)
{
    int result = 1;
    for (uint32_t i = 0; i < count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = items[i];
        if (item && FUN_141025f90(item, arg))
        {
            result = FUN_140ede090(target, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_140ecf360

// @f4 0x140ecf3f0
namespace f4m_140ecf3f0 {
struct Actor;
struct PlayerCharacter;
extern PlayerCharacter* DAT_145aa4388;

struct QuestTarget;
bool FUN_141025f90(QuestTarget* target, void* data);
int32_t FUN_140ed0c90(QuestTarget* target, void* out, uint32_t flags);
void FUN_141025f10(QuestTarget* target, PlayerCharacter* player);

struct TargetArray {
    QuestTarget* GetAt(uint32_t index) const { return data[index]; }
    uint16_t GetSize() const { return size; }

    void* vtable;
    QuestTarget** data;
    uint16_t capacity;
    uint16_t size;
};

struct TargetOwner {
    uint32_t FUN_140ecf3f0(void* data);

    uint64_t unk00;
    TargetArray targets;
};

// Updates every target that accepts the data and has a valid location.
uint32_t TargetOwner::FUN_140ecf3f0(void* data) {
    for (uint32_t i = 0; i < targets.GetSize(); ++i) {
        QuestTarget* target = targets.GetAt(i);
        if (target && FUN_141025f90(target, data)) {
            uint8_t location[8];
            if (FUN_140ed0c90(target, location, 0)) {
                FUN_141025f10(target, DAT_145aa4388);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ecf3f0

// @f4 0x140ecf480
namespace f4m_140ecf480 {
struct Rec24 { uint32_t count; uint32_t flagsB; void* value; };
struct Sink { void* slot; void* target; };
struct Dest { void* first; Sink* sink; };
struct Pair { Dest* dest; Dest* extra; };
struct RecArray { void* vtbl; Rec24** data; uint32_t size; };

extern void* DAT_145a5fc90;
bool FUN_1412707b0(void* a, void* b);
void** FUN_14024b470(void* a);

static uint32_t StepRec(Rec24* e, Pair* pr)
{
    uint32_t r = 1;
    if (e) {
        uint32_t n = e->count;
        Dest* d = pr->dest;
        *(void**)d = e->value;
        if (d->sink) {
            if (n < 1) n = 1;
            *(uint32_t*)((char*)d->sink + 0x20) = n;
        }
        void* key = *(void**)pr->dest;
        Dest* x = pr->extra;
        if (FUN_1412707b0(DAT_145a5fc90, key)) {
            void* t = *(void**)x;
            void* v = *((void**)x + 1);
            void** p = FUN_14024b470(t);
            if (p) *p = v;
            r = 0;
        }
    }
    return r;
}

uint32_t FUN_140ecf480(RecArray* arr, Pair* pr)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < arr->size; ++i) {
        result = StepRec(arr->data[i], pr);
        if (result != 1) i = arr->size;
    }
    return result;
}
}   // namespace f4m_140ecf480

// @f4 0x140ecf550
namespace f4m_140ecf550 {
// addr: 0x140ecf550
// src: PC_PDB_2019 0x140ecf550
// src: public symbol name, PC_PDB_2019 0x140ecf550
// TESContainer::ForEachContainerObject for a functor that records each object
// into an inventory entry and sums stack counts of matching form types.

struct ContainerObject_140ecf550 {
    uint32_t iCount;
    void* pObj;
};

struct StackData_140ecf550 {
    uint8_t pad[0x20];
    uint32_t uiCount;
};

struct Form_140ecf550 {
    uint8_t pad[0x1A];
    uint8_t eType;
};

struct InventoryItemData_140ecf550 {
    Form_140ecf550* pObject;
    StackData_140ecf550* pStack;
};

struct BGSInventoryItem : InventoryItemData_140ecf550 {
    uint32_t SumStackCounts() const;
};

struct TypeRef_140ecf550 {
    uint32_t* pType;
    uint32_t* pTotal;
};

struct ContainerFunc_140ecf550 {
    BGSInventoryItem* pItem;
    TypeRef_140ecf550* pRef;
};

struct TESContainer_140ecf550 {
    void* vtbl;
    ContainerObject_140ecf550** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

uint32_t FUN_140ecf550(TESContainer_140ecf550* self, ContainerFunc_140ecf550& arFunc) {
    for (uint32_t i = 0; i < self->uiNumContainerObjects; ++i) {
        ContainerObject_140ecf550* pObject = self->pContainerObjectsA[i];
        if (pObject) {
            uint32_t uiCount = pObject->iCount;
            BGSInventoryItem* pItem = arFunc.pItem;
            pItem->pObject = (Form_140ecf550*)pObject->pObj;
            if (pItem->pStack) pItem->pStack->uiCount = uiCount < 1u ? 1u : uiCount;
            BGSInventoryItem* p2 = arFunc.pItem;
            TypeRef_140ecf550* pRef = arFunc.pRef;
            if (p2->pObject && p2->pObject->eType == *pRef->pType)
                *pRef->pTotal += p2->SumStackCounts();
        }
    }
    return 1;
}
}   // namespace f4m_140ecf550

// @f4 0x140ecf600
namespace f4m_140ecf600 {
class TESBoundObject;
class TESObjectREFR;

template <int iFreeListBits, int iRefCountBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { this->iBits = arHandle.iBits; }
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace InventoryInterface
{
    struct CountChangedEvent
    {
        CountChangedEvent(unsigned int auiInventoryOwnerID, unsigned int auiItemID, int aiNewCount, int aiOldCount) :
            uiInventoryOwnerID(auiInventoryOwnerID), uiItemID(auiItemID), iNewCount(aiNewCount), iOldCount(aiOldCount)
        {
        }

        unsigned int uiInventoryOwnerID;
        unsigned int uiItemID;
        int iNewCount;
        int iOldCount;
    };

    class Handle
    {
    public:
        Handle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aOwner, TESBoundObject* apObject) throw();
        ~Handle() throw();

        unsigned int uiID;
    };
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent) throw();
};

class BGSInventoryInterface
{
public:
    unsigned char pad0[8];
    BSTEventSource<InventoryInterface::CountChangedEvent> CountChangedEventSource;

};

extern BGSInventoryInterface* DAT_1458d4980;

class BGSInventoryItem
{
public:
    struct Stack
    {
        unsigned char pad0[0x20];
        unsigned int uiCount;
    };

    unsigned int SumStackCounts() const throw();

    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject
{
    int i_count;
    TESBoundObject* pObj;
    void* pItemExtra;
};

class BaseFormComponentStandIn
{
public:
    void* pVTable;
};

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_145aa4390;
extern TESForm* DAT_145aa4388;

struct NotifyPlayerItemCounts
{
    BGSInventoryItem* pItem;

    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        const unsigned int uiCount = apObject->i_count;
        BGSInventoryItem& item = *pItem;
        item.pObject = apObject->pObj;
        if (item.spStackData)
            item.spStackData->uiCount = uiCount < 1 ? 1 : uiCount;

        const BGSInventoryItem& rItem = *pItem;
        InventoryInterface::Handle handle(DAT_145aa4390, rItem.pObject);
        const unsigned int uiOwnerID = DAT_145aa4388->iFormID;
        InventoryInterface::CountChangedEvent event(uiOwnerID, handle.uiID, rItem.SumStackCounts(), 0);
        DAT_1458d4980->CountChangedEventSource.Notify(event);
        return BSContainer::kContinue;
    }
};

class TESContainer : public BaseFormComponentStandIn
{
public:
    BSContainer::ForEachResult FUN_140ecf600(const NotifyPlayerItemCounts& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// Applies the functor to each container object until it asks to stop.
BSContainer::ForEachResult TESContainer::FUN_140ecf600(const NotifyPlayerItemCounts& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < uiNumContainerObjects && eResult == BSContainer::kContinue; ++i) {
        ContainerObject* pObject = pContainerObjectsA[i];
        if (pObject)
            eResult = arFunc(pObject);
    }
    return eResult;
}
}   // namespace f4m_140ecf600

// @f4 0x140ecf7d0
namespace f4m_140ecf7d0 {
// src: PC_PDB_2019 0x140ecf7d0
// AIProcess::ForEachEquippedItem<lambda> (Game/AI/PlayerCharacter.cpp): under the equipped-items lock, calls the
// functor for each equipped item of the given form type. This instance is the player's muzzle flash update, which
// advances the muzzle flash of every equipped weapon. Defined under its placeholder name: the lambda's type cannot be
// named in source.

class TESObjectREFR;

// src: PC_PDB_2019
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    char unk00[0x1a];
    unsigned char formType;         // 1a
};

// src: PC_PDB_2019 (MuzzleFlash)
class MuzzleFlash
{
public:
    void Update(float afDelta, TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (EquippedItemData, reduced)
class EquippedItemData
{
public:
    char unk00[0x28];
    MuzzleFlash* pMuzzleFlash;      // 28
};

// src: PC_PDB_2019 (EquippedItem, reduced)
struct EquippedItem
{
    TESForm* pItem;                 // 00
    char unk08[0x20 - 0x08];
    EquippedItemData* pData;        // 20
};

// src: PC_PDB_2019 (BSTArray<EquippedItem>, reduced)
struct EquippedItemArray
{
    struct Allocator
    {
        EquippedItem* data;         // 00
        unsigned int capacity;      // 08
    };

    Allocator allocator;            // 00
    unsigned int size;              // 10
};

// The captures of the player's muzzle flash update: the frame time and the player.
struct MuzzleFlashUpdateArgs
{
    const float& fDelta;            // 00
    TESObjectREFR* pRef;            // 08
};

// The lambda's closure: the update arguments, captured by reference through the enclosing lambda.
struct MuzzleFlashUpdateOuter
{
    const MuzzleFlashUpdateArgs& rArgs;
};

struct MuzzleFlashUpdateFunctor
{
    void operator()(const EquippedItem& arItem) const
    {
        MuzzleFlash* pMuzzleFlash = arItem.pData->pMuzzleFlash;
        if (pMuzzleFlash)
            pMuzzleFlash->Update(rOuter.rArgs.fDelta, rOuter.rArgs.pRef);
    }

    const MuzzleFlashUpdateOuter& rOuter;
};

class AIProcess;

// AIProcess::GetEquippedItemArray (the lock overload and the array overload; bound under the same name, so called by address).
BSSpinLock* FUN_140e7ace0(const AIProcess* apProcess);
const EquippedItemArray* FUN_140e7ad00(const AIProcess* apProcess);

BSContainer::ForEachResult FUN_140ecf7d0(const AIProcess* apProcess, unsigned char aeFormType, const MuzzleFlashUpdateFunctor& arFunctor)
{
    BSSpinLock* pLock = FUN_140e7ace0(apProcess);
    if (pLock)
        pLock->Lock();
    const EquippedItemArray* pArray = FUN_140e7ad00(apProcess);
    if (pArray)
    {
        EquippedItem* pIter = !pArray->size ? 0 : pArray->allocator.data;
        EquippedItem* pEnd = !pArray->size ? 0 : pArray->allocator.data + pArray->size;
        for (; pIter != pEnd; ++pIter)
        {
            if (pIter->pItem->formType == aeFormType)
                arFunctor(*pIter);
        }
    }
    if (pLock)
        pLock->Unlock();
    return BSContainer::kContinue;
}
}   // namespace f4m_140ecf7d0

// @f4 0x140ecf8d0
namespace f4m_140ecf8d0 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* FUN_140e7ace0(void* object);
void* FUN_140e7ad00(void* object);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
uint32_t FUN_140ece740(void* object, PointerPair* pair);

uint32_t FUN_140ecf8d0(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140ece740(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140ecf8d0

// @f4 0x140ecf980
namespace f4m_140ecf980 {
// src: PC_PDB_2019 0x140ecf980
// AIProcess::ForEachEquippedItem<lambda> (Game/AI/PlayerCharacter.cpp): under the equipped-items lock, calls the
// functor for each equipped item of the given form type. This instance is the player's muzzle flash update, which
// advances the muzzle flash of every equipped weapon. Defined under its placeholder name: the lambda's type cannot be
// named in source.

class TESObjectREFR;

// src: PC_PDB_2019
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    char unk00[0x1a];
    unsigned char formType;         // 1a
};

// src: PC_PDB_2019 (MuzzleFlash)
class MuzzleFlash
{
public:
    void Update(float afDelta, TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (EquippedItemData, reduced)
class EquippedItemData
{
public:
    char unk00[0x28];
    MuzzleFlash* pMuzzleFlash;      // 28
};

// src: PC_PDB_2019 (EquippedItem, reduced)
struct EquippedItem
{
    TESForm* pItem;                 // 00
    char unk08[0x20 - 0x08];
    EquippedItemData* pData;        // 20
};

// src: PC_PDB_2019 (BSTArray<EquippedItem>)
struct EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// The captures of the player's muzzle flash update: the frame time and the player.
struct MuzzleFlashUpdateArgs
{
    const float& fDelta;            // 00
    TESObjectREFR* pRef;            // 08
};

// The lambda's closure: the update arguments, captured by reference through the enclosing lambda.
struct MuzzleFlashUpdateOuter
{
    const MuzzleFlashUpdateArgs& rArgs;
};

struct MuzzleFlashUpdateFunctor
{
    void operator()(const EquippedItem& arItem) const
    {
        MuzzleFlash* pMuzzleFlash = arItem.pData->pMuzzleFlash;
        if (pMuzzleFlash)
            pMuzzleFlash->Update(rOuter.rArgs.fDelta, rOuter.rArgs.pRef);
    }

    const MuzzleFlashUpdateOuter& rOuter;
};

class AIProcess;

// AIProcess::GetEquippedItemArray (the lock overload and the array overload; bound under the same name, so called by address).
BSSpinLock* FUN_140e7ace0(const AIProcess* apProcess);
const EquippedItemArray* FUN_140e7ad00(const AIProcess* apProcess);

BSContainer::ForEachResult FUN_140ecf980(const AIProcess* apProcess, unsigned char aeFormType, const MuzzleFlashUpdateFunctor& arFunctor)
{
    BSSpinLock* pLock = FUN_140e7ace0(apProcess);
    if (pLock)
        pLock->Lock();
    const EquippedItemArray* pArray = FUN_140e7ad00(apProcess);
    if (pArray)
    {
        EquippedItem* pIter = !pArray->size ? 0 : static_cast<EquippedItem*>(pArray->data);
        EquippedItem* pEnd = !pArray->size ? 0 : static_cast<EquippedItem*>(pArray->data) + pArray->size;
        for (; pIter != pEnd; ++pIter)
        {
            if (pIter->pItem->formType == aeFormType)
                arFunctor(*pIter);
        }
    }
    if (pLock)
        pLock->Unlock();
    return BSContainer::kContinue;
}
}   // namespace f4m_140ecf980

// @f4 0x140ecfa80
namespace f4m_140ecfa80 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* FUN_140e7ace0(void* container);
EntryArray* FUN_140e7ad00(void* container);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140011500(void* target, ListEntry* entry);

int FUN_140ecfa80(void* container, uint8_t kind, void* const* context)
{
    BSSpinLock* lock = FUN_140e7ace0(container);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    EntryArray* entries = FUN_140e7ad00(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == kind) {
                FUN_140011500(*context, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return 1;
}
}   // namespace f4m_140ecfa80

// @f4 0x140ecfc20
namespace f4m_140ecfc20 {
// addr: 0x140e676f0
// src: PC_PDB_2019 0x140e676f0
// src: public symbol name, PC_PDB_2019 0x140e676f0
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

struct EquippedItemInfo_140e676f0 {
    uint8_t unknown00[0x1a];
    uint8_t formType;
};

struct EquippedItem_140e676f0 {
    EquippedItemInfo_140e676f0* pInfo;
    uint8_t unknown08[0x20];
};

struct EquippedItemArray_140e676f0 {
    EquippedItem_140e676f0* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

struct Functor_140e676f0;
struct AIProcess_140e676f0;

uint32_t FUN_140ec6e40(const Functor_140e676f0& arFunctor, EquippedItem_140e676f0* apItem);
BSSpinLock* FUN_140e7ace0(const AIProcess_140e676f0* apProcess);
EquippedItemArray_140e676f0* FUN_140e7ad00(const AIProcess_140e676f0* apProcess);

uint32_t FUN_140ecfc20(const AIProcess_140e676f0* apProcess, uint8_t aeFormType, const Functor_140e676f0& arFunctor)
{
    BSSpinLock* pLock = FUN_140e7ace0(apProcess);
    if (pLock)
        pLock->Lock();
    EquippedItemArray_140e676f0* pArray = FUN_140e7ad00(apProcess);
    uint32_t eResult;
    if (!pArray) {
        eResult = 1;
    } else {
        eResult = 1;
        EquippedItem_140e676f0* pIter = 0;
        if (pArray->uiSize)
            pIter = pArray->pData;
        EquippedItem_140e676f0* pEnd = !pArray->uiSize ? 0 : pArray->pData + pArray->uiSize;
        for (; pIter != pEnd; ++pIter) {
            if (pIter->pInfo->formType == aeFormType) {
                eResult = FUN_140ec6e40(arFunctor, pIter);
                if (eResult != 1)
                    break;
            } else {
                eResult = 1;
            }
        }
    }
    if (pLock)
        pLock->Unlock();
    return eResult;
}
}   // namespace f4m_140ecfc20

// @f4 0x140ecfd10
namespace f4m_140ecfd10 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140ecf7d0(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140ecfd10(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140ecf7d0(process, 0x2b, &slot);
}
}   // namespace f4m_140ecfd10

// @f4 0x140ecfd30
namespace f4m_140ecfd30 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140ecf980(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140ecfd30(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140ecf980(process, 0x2b, &slot);
}
}   // namespace f4m_140ecfd30

// @f4 0x140ecfd50
namespace f4m_140ecfd50 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140ecfb60(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140ecfd50(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140ecfb60(process, 0x2b, &slot);
}
}   // namespace f4m_140ecfd50

// @f4 0x140ecfd70
namespace f4m_140ecfd70 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140ecfd70 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140ece740(void*, void**);

int FUN_140ecfd70(Rel140ecfd70* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140ecfd70* obj = (Rel140ecfd70*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140ece740(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140ecfd70

// @f4 0x140ecfe10
namespace f4m_140ecfe10 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140ecf710(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140ecfe10(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140ecf710(process, 0x2b, &slot);
}
}   // namespace f4m_140ecfe10

// @f4 0x140ecfe30
namespace f4m_140ecfe30 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Member member;

    void FUN_140ecfe30(Arg* arg);
};

void FUN_140ecddd0(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::FUN_140ecfe30(Arg* arg)
{
    Arg* copy = arg;
    FUN_140ecddd0(&member, &copy);
}
}   // namespace f4m_140ecfe30

// @f4 0x140ecfe50
namespace f4m_140ecfe50 {
// src: PDB 1.10.155 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
struct VatsTargetHandle {
	unsigned int iBits;  // 00
};

// src: PDB 1.10.155 (BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>)
struct VatsEffectTargetPtr {
	void* pTarget;  // 00
};

// src: PDB 1.10.155 (BSTScatterTableEntry<...>)
struct VatsTargetEntry {
	VatsTargetHandle Key;        // 00
	VatsEffectTargetPtr Value;   // 08
	VatsTargetEntry* pNext;      // 10
};

// src: PDB 1.10.155 (BSTScatterTableBase<...>)
struct VatsTargetScatterTable {
	unsigned char gap00[4];      // 00
	unsigned int uiSize;         // 04
	unsigned char gap08[0x18];   // 08
	VatsTargetEntry* pTable;     // 20
};

// src: PDB 1.10.155 (BSTHashMapBase<...>)
struct VatsTargetScatterMap {
	unsigned char gap00[8];      // 00
	VatsTargetScatterTable table;  // 08
};

// src: PDB 1.10.155 (BSTHashMapBase<...>::CopyKV<...>)
struct VatsTargetCopyFunctor {
	VatsTargetScatterMap* pTarget;  // 00
};

// src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpPreviousValueFunctor)
struct NoOpPreviousValueFunctor {
};

void FUN_141b107a0(unsigned int* pResult, unsigned int uiData, unsigned int uiSeed);  // BSCRC32::GenerateCRC
bool FUN_140ed49a0(VatsTargetScatterTable* table, VatsTargetEntry* pEntries, unsigned int uiHash,
                   const VatsTargetHandle* aKey, VatsEffectTargetPtr* aValue,
                   NoOpPreviousValueFunctor* previousValue);  // SetAt
void FUN_140ef26d0(VatsTargetScatterTable* table);            // Rehash

struct ScatterIterator {
	VatsTargetEntry* entry;  // 00
	VatsTargetEntry* stop;   // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(VatsTargetEntry* current, VatsTargetEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(VatsTargetScatterTable* table)
{
	VatsTargetEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(VatsTargetScatterTable* table)
{
	VatsTargetEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

// Copies every occupied entry of the source table into the target map.
void FUN_140ecfe50(VatsTargetScatterTable* table, const VatsTargetCopyFunctor* aFunctor)
{
	ScatterIterator current = tableBegin(table);
	ScatterIterator last = tableEnd(table);
	VatsTargetHandle aKey;
	unsigned int aiCRC;
	unsigned int uiHash;
	NoOpPreviousValueFunctor previous;
	for (;;) {
		if (current.entry == last.entry)
			break;
		aKey = current.entry->Key;
		VatsTargetScatterTable* dest = &aFunctor->pTarget->table;
		VatsEffectTargetPtr* aValue = &current.entry->Value;
		FUN_141b107a0(&aiCRC, aKey.iBits, 0);
		uiHash = aiCRC;
		while (!FUN_140ed49a0(dest, dest->pTable, uiHash, &aKey, aValue, &previous))
			FUN_140ef26d0(dest);
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace f4m_140ecfe50

// @f4 0x140ecff90
namespace f4m_140ecff90 {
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

// When a say-once topic was last said.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (12 bytes)
struct SayOnceTimeStampStruct {
    uint32_t data[3];
};

// A hash table: topic ids to their last times.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SayOnceTable {
public:
    struct Entry {
        uint32_t key;
        SayOnceTimeStampStruct value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_093ec977db1ba9adb2da2755132eb589_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140ecff90(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_093ec977db1ba9adb2da2755132eb589_: the work done on each entry (its type has no name in C++).
struct Work093ec977 {
    // _lambda_093ec977db1ba9adb2da2755132eb589_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_140ec64f0(uint32_t& key, SayOnceTimeStampStruct& value);

    BSContainer::ForEachResult operator()(uint32_t& key, SayOnceTimeStampStruct& value) { return FUN_140ec64f0(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void SayOnceTable::FUN_140ecff90<Work093ec977>(Work093ec977& functor)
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
}   // namespace f4m_140ecff90
