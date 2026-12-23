// src/f4staging/f4blk_140fe0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140fed0a0
namespace f4m_140fed0a0 {
struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void FUN_140fed470(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 FUN_140fed0a0(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};

Iterator_140fdee10 Array_140fdee10::FUN_140fed0a0(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    FUN_140fed470(uiIndex, 1);
    return At(uiIndex - 1);
}
}   // namespace f4m_140fed0a0

// @f4 0x140fed110
namespace f4m_140fed110 {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount);

void FUN_140fed110(EntryQueue* queue, void* item)
{
    if (!item)
        return;

    FUN_1400244d0(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == item)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace f4m_140fed110

// @f4 0x140fed2c0
namespace f4m_140fed2c0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_140fed2c0(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140fed2c0

// @f4 0x140fed470
namespace f4m_140fed470 {
// A BSTArray of 8-byte items: the heap block, then the element count.
struct ItemArray140fed470 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10

    void FUN_140fed470(uint32_t index, uint32_t count);
};
// Destroy `count` items starting at `index`.
void FUN_140febcb0(ItemArray140fed470* array, uint32_t index, uint32_t count);

// BSTArray<T>::RemoveRange: destroy `count` items at `index` and close the gap (or just empty the array).
void ItemArray140fed470::FUN_140fed470(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (allocator.data != NULL)
        {
            FUN_140febcb0(this, 0, base.size);
            base.size = 0;
        }
    }
    else
    {
        FUN_140febcb0(this, index, count);
        base.MoveItems(allocator.data, index, index + count, base.size - index - count, 8);
        base.size -= count;
    }
}
}   // namespace f4m_140fed470

// @f4 0x140fed500
namespace f4m_140fed500 {
class VATSCommand;

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140fed500
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_140fed500

// @f4 0x140fed570
namespace f4m_140fed570 {
// A BSTArray of 8-byte elements on the heap allocator.
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes count elements at index by moving the array's tail into the gap (order not kept)
// src: reasoned name (BSTArray RemoveFast pattern)
void BSTPointerArrayRemoveFast(BSTPointerArray* array, uint32_t index, uint32_t count)
{
    uint32_t size = array->base.size;
    uint32_t moveCount = count;
    if (size - index - count < count) {
        moveCount = size - index - count;
    }
    array->base.MoveItems(array->allocator.data, index, size - moveCount, moveCount, 8);
    array->base.size -= count;
}
}   // namespace f4m_140fed570

// @f4 0x140fed5d0
namespace f4m_140fed5d0 {
void FUN_140fed5d0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140fed5d0

// @f4 0x140fed630
namespace f4m_140fed630 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void FUN_140fed6a0(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 FUN_140fed630(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::FUN_140fed630(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    FUN_140fed6a0(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_140fed630

// @f4 0x140fed6a0
namespace f4m_140fed6a0 {
extern void FUN_140febcb0(void* self, uint32_t index, uint32_t count);

void FUN_140fed6a0(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    FUN_140febcb0(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_140fed6a0

// @f4 0x140fed720
namespace f4m_140fed720 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

unsigned __int64 FUN_140febcb0(Object*, unsigned int, unsigned int);

void FUN_140fed720(Object* apThis)
{
	unsigned __int64 r0 = FUN_140febcb0(apThis, apThis->u10 - 1, 1);
	unsigned __int64 v0 = r0;
	--apThis->u10;
}
}   // namespace f4m_140fed720

// @f4 0x140fed790
namespace f4m_140fed790 {
extern void FUN_1412be320(const char* message);
extern void FUN_1402bfcd0(void* block);

struct VatsCameraState;
extern VatsCameraState* FUN_140febbd0(VatsCameraState* state);

// Layout of the camera state owned by the VATS UI.  src: reasoned name from the "UIVATSCameraOut" message.
struct VatsCameraState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* cameraPtr38;
    void* cameraPtr40;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint8_t byte6c;
    uint8_t unk6d;
    uint8_t unk6e;
    uint8_t unk6f;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint8_t unk88;
    bool cameraActive89;

    // Clears the VATS camera state, releases its buffers and forwards to the base reset.
    // src: reasoned name from the "UIVATSCameraOut" message sent here.
    VatsCameraState* Clear();
};

VatsCameraState* VatsCameraState::Clear() {
    if (cameraActive89) {
        cameraActive89 = false;
        FUN_1412be320("UIVATSCameraOut");
    }
    byte6c = 0;
    void*& slot = cameraPtr38;
    if (slot) {
        void* block = slot;
        slot = nullptr;
        FUN_1402bfcd0(block);
    }
    if (cameraPtr40) {
        void* block = cameraPtr40;
        cameraPtr40 = nullptr;
        FUN_1402bfcd0(block);
    }
    return FUN_140febbd0(this);
}
}   // namespace f4m_140fed790

// @f4 0x140fed800
namespace f4m_140fed800 {
struct Source_140fed800
{
    char pad00[0x70];
    float base;         // 0x70
    char pad74[4];
    float scale;        // 0x78
};

extern void* DAT_1458e2a30;

float FUN_140fe3ab0(void* object);

float FUN_140fed800(float value, Source_140fed800* source, bool useGlobal)
{
    float divisor;
    if (useGlobal)
        divisor = FUN_140fe3ab0(DAT_1458e2a30);
    else
        divisor = source->base;
    divisor *= source->scale;
    if (divisor > 0.0f)
        value /= divisor;
    return value;
}
}   // namespace f4m_140fed800

// @f4 0x140fed850
namespace f4m_140fed850 {
extern void* DAT_1458e2a30;

float FUN_140fe3ab0(void* source);

struct ScaleSource
{
    uint8_t unk00[0x70];
    float baseScale;     
    uint8_t unk74[0x78 - 0x74];
    float scaleFactor;   
};

float FUN_140fed850(float value, ScaleSource* target, uint8_t useGlobal)
{
    float scale;
    if (useGlobal)
        scale = FUN_140fe3ab0(DAT_1458e2a30);
    else
        scale = target->baseScale;

    scale *= target->scaleFactor;

    if (scale > 0.0f)
        value *= scale;

    return value;
}
}   // namespace f4m_140fed850

// @f4 0x140feda10
namespace f4m_140feda10 {
extern float DAT_143726a50;

class NiAVObject;
class TESImageSpaceModifier;

class ImageSpaceModifierInstanceForm {
public:
    bool StartTransition(TESImageSpaceModifier* apImod, float afStrengthStart, float afStrengthEnd, NiAVObject* apTarget);
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier* apImod, float afStrength, NiAVObject* apTarget);

    void* unk00;
    void* unk08;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int flags;
};

class BGSCameraShot {
public:
    NiAVObject* GetImagespaceTarget() const;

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
    TESImageSpaceModifier* pImageSpaceMod;
};

class VATSCameraContext {
public:
    void StartCameraImagespaceMod();

    void* unk00;
    void* unk08;
    void* unk10;
    BGSCameraShot* pCameraShot;
    ImageSpaceModifierInstanceForm* pImageSpaceInstance;
};

// src: PC_PDB_2019 0x140feda10
void VATSCameraContext::StartCameraImagespaceMod()
{
    BGSCameraShot* shot = pCameraShot;
    if (shot) {
        struct ImodHolder { TESImageSpaceModifier* p; } imod = { shot->pImageSpaceMod };
        if (pImageSpaceInstance) {
            float fStart = DAT_143726a50;
            NiAVObject* pTarget = shot->GetImagespaceTarget();
            pImageSpaceInstance->StartTransition(imod.p, fStart, 1.0f, pTarget);
        } else {
            ImageSpaceModifierInstanceForm* inst = ImageSpaceModifierInstanceForm::Trigger(imod.p, 1.0f, shot->GetImagespaceTarget());
            pImageSpaceInstance = inst;
            if (inst) {
                inst->flags |= 1;
            }
        }
    }
}
}   // namespace f4m_140feda10

// @f4 0x140fedaa0
namespace f4m_140fedaa0 {
extern float DAT_143726b70;
extern float DAT_143726b58;
extern float DAT_143726b40;
extern float DAT_143726b28;

void FUN_1412be320(const char* name);
void FUN_1402bfcd0(void* object);
void FUN_140febbd0(void* self);

struct Created_140fedaa0
{
    char pad00[0x24];
    uint32_t flags;             // 0x24
};

Created_140fedaa0* FUN_140397d70(float a, float b, float c, float d, float e, float* size, float f);

struct Handle_140fedaa0
{
    void* object;
    void Reset() { if (object) { void* p = object; object = 0; FUN_1402bfcd0(p); } }
};
struct Menu_140fedaa0
{
    char pad00[0x28];
    Created_140fedaa0* created; // 0x28
    char pad30[8];
    Handle_140fedaa0 object38;  // 0x38
    Handle_140fedaa0 object40;  // 0x40
    char pad48[0x6c - 0x48];
    uint8_t flag6c;             // 0x6c
    char pad6d[0x89 - 0x6d];
    uint8_t flag89;             // 0x89

    void FUN_140fedaa0();
};

void Menu_140fedaa0::FUN_140fedaa0()
{
    if (flag89)
    {
        flag89 = 0;
        FUN_1412be320("UIVATSCameraOut");
    }
    flag6c = 0;
    object38.Reset();
    object40.Reset();
    FUN_140febbd0(this);
    float size[2] = { 0.5f, 0.5f };
    created = FUN_140397d70(0.0f, DAT_143726b28, DAT_143726b40, DAT_143726b58, DAT_143726b70, size, 0.0f);
    if (created)
        created->flags |= 1;
}
}   // namespace f4m_140fedaa0

// @f4 0x140fedb60
namespace f4m_140fedb60 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140fed570(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140fedb60(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_140fed570(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140fedb60

// @f4 0x140fedd00
namespace f4m_140fedd00 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140fed5d0(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140fedd00(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_140fed5d0(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140fedd00
