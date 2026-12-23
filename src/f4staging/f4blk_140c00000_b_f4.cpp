// src/f4staging/f4blk_140c00000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x140c0b4a0
namespace f4m_140c0b4a0 {
class TESForm {
public:
    enum FormType { kArmor = 0x1D, kWeapon = 0x2B };

    char unmodeledBeforeFormType[0x1A];
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& other);

    ~BGSObjectInstance()
    {
        TBO_InstanceData* const data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        enum Flag { kEquippedMask = 7, kFavorite = 1 << 3, kEquippedArmor = 1 << 4 };

        char unmodeledBeforeExtraData[0x18];
        ExtraDataList* extraData;
        uint32_t count;
        uint16_t flags;
    };

    TESBoundObject* object;
};

class BGSEquipSlot {
public:
    bool HasMultipleSlots() const { return (flags & kAllowMultipleSlots) != 0 && numSlots > 1; }

private:
    enum Flag { kAllowMultipleSlots = 1 };
    char unmodeledBeforeSlotCount[0x30];
    uint32_t numSlots;
    uint32_t unmodeledBeforeFlags;
    uint8_t flags;
};

class BaseFormComponent;

class BGSEquipType {
public:
    static BGSEquipType* GetFormAsEquipType(TESForm* object);

    virtual ~BGSEquipType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* other);
    virtual void UnmodeledSlot4();
    virtual void UnmodeledSlot5();
    virtual void UnmodeledSlot6();
    virtual const BGSEquipSlot* GetEquipSlot(const TBO_InstanceData* instanceData) const;
};

struct InventoryEntry {
    enum EquipSlotMask { kPrimarySlotMask = 1 };

    InventoryEntry() : instance(0, 0), count(0), equipSlots(0), favorite(false), tagged(false) {}

    BGSObjectInstance instance;
    uint32_t count;
    uint32_t equipSlots;
    bool favorite;
    bool tagged;
};

enum EQUIP_TYPE {
    kNotEquipped,
    kEquipped,
    kAlternateWeaponSlot,
    kPrimaryWeaponSlot,
    kBothWeaponSlots,
    kEquippedArmor
};

static inline unsigned int CountEquippedSlots(unsigned int slots)
{
    unsigned int count = 0;
    for (; slots; slots &= slots - 1)
        ++count;
    return count;
}

namespace PipboyInventoryUtils {
// src: PC_PDB_2019 0x140c0b4a0
EQUIP_TYPE GetEquipState(const BGSInventoryItem* item, const BGSInventoryItem::Stack* stack)
{
    if (!stack)
        return kNotEquipped;

    InventoryEntry entry;
    entry.instance = BGSObjectInstance(item->object, stack->extraData->GetInstanceData());
    const uint32_t count = stack->count;
    const uint16_t flags = stack->flags;
    TESForm* const object = entry.instance.object;
    entry.count = count;
    entry.equipSlots = flags & BGSInventoryItem::Stack::kEquippedMask;
    entry.favorite = (flags & BGSInventoryItem::Stack::kFavorite) != 0;

    const unsigned int formType = object->formType;
    if (formType != TESForm::kArmor) {
        if (formType == TESForm::kWeapon) {
            if (!entry.equipSlots)
                return kNotEquipped;

            if (CountEquippedSlots(entry.equipSlots) > 1)
                return kBothWeaponSlots;
            // The slot mask occupies the low byte of the inventory entry's equip flags.
            if (!(reinterpret_cast<const uint8_t&>(entry.equipSlots) & InventoryEntry::kPrimarySlotMask))
                return kAlternateWeaponSlot;

            const BGSEquipType* equipType = BGSEquipType::GetFormAsEquipType(object);
            const BGSEquipSlot* slot = equipType ? equipType->GetEquipSlot(entry.instance.instanceData) : 0;
            if (slot) {
                const bool hasMultipleSlots = slot->HasMultipleSlots();
                return static_cast<EQUIP_TYPE>(kPrimaryWeaponSlot + (hasMultipleSlots ? 1 : 0));
            }
            return kNotEquipped;
        }
    } else {
        const bool armorEquipped = (flags & BGSInventoryItem::Stack::kEquippedArmor) != 0;
        if (armorEquipped)
            return kEquippedArmor;
    }
    return static_cast<EQUIP_TYPE>(entry.equipSlots != 0);
}
}
}   // namespace f4m_140c0b4a0

// @f4 0x140c0b920
namespace f4m_140c0b920 {
// src: RTTI (PipboyInventoryData, slot 1). Registers the inventory data with
// its event sources, fills the Pipboy object with its default members, then
// adds the data to the inventory event list and refreshes it.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// member names (BSFixedString)
extern char DAT_145a69448;
extern char DAT_145a69450;
extern char DAT_145a69458;
extern char DAT_145a69468;
extern char DAT_145a694a0;
extern char DAT_145a694a8;
extern char DAT_145a694b0;
extern char DAT_145a694b8;
extern char DAT_145a694c0;
extern char DAT_145a694c8;

class PipboyObject;

class PipboyValue_FUN_140c47ac0
{
public:
    PipboyValue_FUN_140c47ac0(PipboyObject* parent);
    virtual ~PipboyValue_FUN_140c47ac0();

    uint64_t unk08[2];
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue_FUN_140c47ac0
{
public:
    PipboyPrimitiveValue(PipboyObject* parent, T v) : PipboyValue_FUN_140c47ac0(parent), value(v) {}
    virtual ~PipboyPrimitiveValue();

    T value;                     // +0x18
};

struct EventSink
{
    void* vtbl;
};

struct PipboyInventoryData
{
    void*         vtbl;
    uint64_t      unk08[18];
    EventSink     sink98;        // +0x98
    EventSink     sinkA0;        // +0xA0
    EventSink     sinkA8;        // +0xA8
    EventSink     sinkB0;        // +0xB0
    EventSink     sinkB8;        // +0xB8
    EventSink     sinkC0;        // +0xC0
    EventSink     sinkC8;        // +0xC8
    EventSink     sinkD0;        // +0xD0
    EventSink     sinkD8;        // +0xD8
    EventSink     sinkE0;        // +0xE0
    PipboyObject* object;        // +0xE8
};

struct SpinLock_FUN_140c0b920 { uint32_t pad[2]; };
void FUN_141b10930(SpinLock_FUN_140c0b920* lock);
void FUN_141b10bf0(SpinLock_FUN_140c0b920* lock);

struct LockGuard_FUN_140c0b920
{
    explicit LockGuard_FUN_140c0b920(SpinLock_FUN_140c0b920* l) : lock(l) { FUN_141b10930(lock); }
    void Release() { if (lock) FUN_141b10bf0(lock); }
    SpinLock_FUN_140c0b920* lock;
};

struct InventoryList
{
    uint8_t                pad00[0x58];
    uint8_t                list[0x20];   // +0x58
    SpinLock_FUN_140c0b920 lock;         // +0x78
};

struct InventorySources
{
    uint8_t        pad00[0x60];
    uint8_t        source60[0x98];       // +0x60
    InventoryList* list;                 // +0xF8
    uint8_t        padF8[0xC8];
    uint8_t        source1C8[0x58];      // +0x1C8
    uint8_t        source220[8];         // +0x220
};

struct PendingAdd
{
    void*                  owner;
    PipboyInventoryData* const* data;
};

struct Handle
{
    void* unk[2];
};

extern InventorySources* DAT_145aa4388;
extern uint8_t* DAT_1459d75c8;
extern uint8_t* DAT_1458d4980;
extern uint8_t* DAT_145a5fc90;
extern void* DAT_1459dcd70;

void FUN_1403fb380(InventorySources* source, EventSink* sink);
void FUN_140c1ae50(void* source, EventSink* sink);
void FUN_140c1b1b0(void* source, EventSink* sink);
void FUN_140c1b510(void* source, EventSink* sink);
void FUN_140c1b6c0(void* source, EventSink* sink);
void FUN_140c1b360(void* source, EventSink* sink);
void FUN_140e960d0(EventSink* sink);
void FUN_1401a8a00(EventSink* sink);
void FUN_140e96820(EventSink* sink);
void FUN_140c1b000(void* source, EventSink* sink);
PipboyValue_FUN_140c47ac0* FUN_140c04160(void* memory, PipboyObject* parent);
void FUN_140c31a60(PipboyObject* object, void* name, PipboyValue_FUN_140c47ac0* value);
uint32_t FUN_140c0abb0();
void FUN_140c15cd0(void* list, PipboyInventoryData* const* data);
void* FUN_1404011f0(InventorySources* sources);
void* FUN_1401a5f80();
void FUN_140c164b0(void* manager, PendingAdd* add);
void FUN_1401a5db0(Handle* handle, void* source, int unk, int flag);
void FUN_140c0d7b0(PipboyInventoryData* data, Handle* handle, int unk1, int unk2);
void FUN_1401a5f50(Handle* handle);
void FUN_140c0f980(PipboyInventoryData* data, uint32_t kind);
void FUN_1412711c0(void* manager);

inline void AddItem(InventorySources* sources, PipboyInventoryData* const& item)
{
    InventoryList* target = sources->list;
    if (target)
    {
        LockGuard_FUN_140c0b920 guard(&target->lock);
        FUN_140c15cd0(target->list, &item);
        guard.Release();
    }
    else
    {
        void* manager = FUN_1404011f0(sources);
        if (manager)
        {
            PendingAdd add;
            add.owner = FUN_1401a5f80();
            add.data = &item;
            FUN_140c164b0(manager, &add);
        }
    }
}
void FUN_140c0b920(PipboyInventoryData* data)
{
    FUN_1403fb380(DAT_145aa4388, data ? &data->sink98 : 0);
    FUN_140c1ae50(DAT_145aa4388->source60, data ? &data->sinkA8 : 0);
    FUN_140c1b1b0(DAT_1459d75c8 + 8, data ? &data->sinkA0 : 0);
    FUN_140c1b510(DAT_145aa4388->source220, data ? &data->sinkB0 : 0);
    FUN_140c1b6c0(DAT_145aa4388->source1C8, data ? &data->sinkB8 : 0);
    FUN_140c1b360(DAT_1458d4980 + 0x60, data ? &data->sinkC0 : 0);
    FUN_140e960d0(data ? &data->sinkC8 : 0);
    FUN_1401a8a00(data ? &data->sinkD0 : 0);
    FUN_140e96820(data ? &data->sinkE0 : 0);
    FUN_140c1b000(DAT_145a5fc90 + 0x38, data ? &data->sinkD8 : 0);

    {
        PipboyObject* object = data->object;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x80, 0, false);
        PipboyValue_FUN_140c47ac0* array;
        if (memory)
            array = FUN_140c04160(memory, object);
        else
            array = 0;
        FUN_140c31a60(object, &DAT_145a69450, array);
    }
    {
        uint32_t count = FUN_140c0abb0();
        PipboyObject* object = data->object;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, count);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a69448, value);
    }
    {
        PipboyObject* object = data->object;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(object, false);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a69458, value);
    }
    {
        PipboyObject* object = data->object;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x80, 0, false);
        PipboyValue_FUN_140c47ac0* array;
        if (memory)
            array = FUN_140c04160(memory, object);
        else
            array = 0;
        FUN_140c31a60(object, &DAT_145a69468, array);
    }
    {
        PipboyObject* object = data->object;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<int>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<int>(object, 0);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a694c8, value);
    }
    {
        PipboyObject* object = data->object;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, 0);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a694a0, value);
    }
    {
        PipboyObject* object = data->object;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, 0);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a694a8, value);
    }
    {
        PipboyObject* object = data->object;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, 0);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a694b0, value);
    }
    {
        PipboyObject* object = data->object;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(object, false);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a694b8, value);
    }
    {
        PipboyObject* object = data->object;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(object, false);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a694c0, value);
    }

    // the list takes the data by reference to a temporary copy
    AddItem(DAT_145aa4388, data + 0);

    if (DAT_1459dcd70)
    {
        Handle handle;
        FUN_1401a5db0(&handle, DAT_1459dcd70, 0, 1);
        FUN_140c0d7b0(data, &handle, 0, 0);
        FUN_1401a5f50(&handle);
    }
    FUN_140c0f980(data, 0x2b);
    FUN_140c0f980(data, 0x1d);
    FUN_1412711c0(DAT_145a5fc90);
}
}   // namespace f4m_140c0b920
