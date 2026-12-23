// src/f4staging/f4blk_140e10000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <new>

// @f4 0x140e1b0a0
namespace f4m_140e1b0a0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140e1b0a0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140e1b0a0

// @f4 0x140e1b250
namespace f4m_140e1b250 {
void FUN_140e1b250(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140e1b250

// @f4 0x140e1b2b0
namespace f4m_140e1b2b0 {
void FUN_140e1b2b0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140e1b2b0

// @f4 0x140e1b310
namespace f4m_140e1b310 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize8_140e1b310(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x8);
    entries->size -= count;
}
}   // namespace f4m_140e1b310

// @f4 0x140e1b370
namespace f4m_140e1b370 {
class SpellItem : public TESForm
{
};

class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

    template <class T>
    void SaveData(T aValue)
    {
        uint32_t uiNewPosition = uiPosition + sizeof(T);
        if (uiNewPosition > uiBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPosition;
    }

protected:
    void ExpandBuffer(unsigned int auiNewSize);

public:
    void* unk00;
    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint64_t Header[2];
    TESForm* pForm;
};

struct CastPowerItem
{
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    SpellItem* pPower;
    float fTimeRemaining;
    CastPowerItem* pNext;
};

// src: PC_PDB_2019 0x140e1b370
void CastPowerItem::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    for (const CastPowerItem* pItem = this; pItem; pItem = pItem->pNext)
    {
        apSaveGameBuffer->SaveFormID(pPower, 0);
        apSaveGameBuffer->SaveData(fTimeRemaining);
    }
}
}   // namespace f4m_140e1b370

// @f4 0x140e1b450
namespace f4m_140e1b450 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140e1b250(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140e1b450(BSTEventSink* sink);
};

void BSTEventSource::FUN_140e1b450(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140e1b250(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140e1b450

// @f4 0x140e1b5f0
namespace f4m_140e1b5f0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140e1b2b0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140e1b5f0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140e1b5f0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140e1b2b0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140e1b5f0

// @f4 0x140e1b9b0
namespace f4m_140e1b9b0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e1b9b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e1b9b0

// @f4 0x140e1ba00
namespace f4m_140e1ba00 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e1ba00 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e1ba00 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e1ba00* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140e1ba00* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140e1ba00(void* context, Entry140e1ba00** item)
{
    EntryManager140e1ba00* manager = DAT_1458cd0a0;
    Entry140e1ba00* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e1ba00

// @f4 0x140e1ba50
namespace f4m_140e1ba50 {
struct Object_140e1ba50
{
    uint32_t unk00;
    uint32_t unk04;
    void*    unk08;
    void*    unk10;
    uint8_t  unk18;
    uint8_t  unk19;
    uint8_t  unk1a;
    uint8_t  unk1b;
    uint8_t  unk1c;
    uint8_t  unk1d;
};

void FUN_140d09aa0(void* writer, const void* value, bool flag);
void FUN_140d0a110(void* writer, uint32_t size);

struct Writer_140e1ba50
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;      
    uint32_t capacity;  
    uint32_t used;      
};

inline void WriterU32_140e1ba50(Writer_140e1ba50* writer, uint32_t value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        FUN_140d0a110(writer, end);

    *(uint32_t*)&writer->data[writer->used] = value;
    writer->used = end;
}

inline void WriterByte_140e1ba50(Writer_140e1ba50* writer, uint8_t value)
{
    uint32_t end = writer->used + 1;
    if (end > writer->capacity)
        FUN_140d0a110(writer, end);

    writer->data[writer->used] = value;
    writer->used = end;
}

void FUN_140e1ba50(Object_140e1ba50* location, Writer_140e1ba50* writer)
{
    WriterU32_140e1ba50(writer, location->unk04);
    FUN_140d09aa0(writer, location->unk08, false);
    FUN_140d09aa0(writer, location->unk10, false);
    WriterByte_140e1ba50(writer, location->unk18);
    WriterByte_140e1ba50(writer, location->unk19);
    WriterByte_140e1ba50(writer, location->unk1a);
    WriterByte_140e1ba50(writer, location->unk1b);
    WriterByte_140e1ba50(writer, location->unk1d);
}
}   // namespace f4m_140e1ba50

// @f4 0x140e1bb80
namespace f4m_140e1bb80 {
class BGSEquipSlot:public TESForm{};TESForm* FUN_140152c90(unsigned);struct Buffer{void FUN_140d06e20(void*,unsigned,unsigned);void FUN_140d06bc0(unsigned*);};struct Object{unsigned f0,f4;BGSEquipSlot* p8;BGSEquipSlot* p10;unsigned char f18,f19,f1a,f1b,f1c,f1d;void FUN_140e1bb80(Buffer*);};
BGSEquipSlot* ReadSlot(Buffer*b){unsigned id=0;b->FUN_140d06bc0(&id);return dynamic_cast<BGSEquipSlot*>(FUN_140152c90(id));}
void Object::FUN_140e1bb80(Buffer*b){b->FUN_140d06e20(&f4,4,4);p8=ReadSlot(b);p10=ReadSlot(b);b->FUN_140d06e20(&f18,1,1);b->FUN_140d06e20(&f19,1,1);b->FUN_140d06e20(&f1a,1,1);b->FUN_140d06e20(&f1b,1,1);b->FUN_140d06e20(&f1d,1,1);}
}   // namespace f4m_140e1bb80

// @f4 0x140e1bf80
namespace f4m_140e1bf80 {
class TESForm;
class Actor;
class SpellItem;
class BGSEquipSlot;

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int flags);
    volatile long refCount;

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;

    void FUN_1402f7b50(TESForm* apObject, TBO_InstanceData* apData) throw();
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apData) throw() { FUN_1402f7b50(apObject, apData); }
    ~BGSObjectInstance()
    {
        if (spInstanceData)
            spInstanceData->DecRef();
    }
};

struct MagicEquipParams
{
    const BGSEquipSlot* pEquipSlot;
    bool bQueueEquip;
    bool bForceEquip;
};

class ActorEquipManager
{
public:
    bool EquipSpell(Actor* apActor, SpellItem* apSpell, BGSEquipSlot const* apSlot);

protected:
    const BGSEquipSlot* GetDesiredEquipSlot(Actor* apActor, const BGSObjectInstance& arObject) throw();
    template <class T, class P>
    bool Equip(Actor* apActor, T apItem, P& arParams) throw();
};

// src: PC_PDB_2019 0x140e1bf80
bool ActorEquipManager::EquipSpell(Actor* apActor, SpellItem* apSpell, BGSEquipSlot const* apSlot)
{
    if (!apActor || !apSpell)
        return true;
    const BGSEquipSlot* slot = apSlot ? apSlot : GetDesiredEquipSlot(apActor, BGSObjectInstance((TESForm*)apSpell, 0));
    MagicEquipParams params;
    params.pEquipSlot = slot;
    params.bQueueEquip = false;
    params.bForceEquip = false;
    return Equip<SpellItem*, MagicEquipParams>(apActor, apSpell, params);
}
}   // namespace f4m_140e1bf80
