// src/f4staging/f4blk_140ba0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x140baab60
namespace f4m_140baab60 {
struct Context;
void FUN_1409e7eb0(uint32_t* value);

// Hands a copy of the value on; returns 0.
int FUN_140baab60(Context* context, const uint32_t* value)
{
    uint32_t copy = *value;
    FUN_1409e7eb0(&copy);
    return 0;
}
}   // namespace f4m_140baab60

// @f4 0x140baab90
namespace f4m_140baab90 {
struct InventoryItem;
struct InventoryEntry;

// src: modding community
namespace Scaleform {
namespace GFx {

struct Value;
struct ObjectInterface;

} // namespace GFx
} // namespace Scaleform

bool FUN_1420a8060(Scaleform::GFx::ObjectInterface* objectInterface, void* object,
                   const char* name, Scaleform::GFx::Value* result, bool displayObject);
void FUN_1420b9c80(Scaleform::GFx::ObjectInterface* objectInterface,
                   Scaleform::GFx::Value* value, void* object);

namespace Scaleform {
namespace GFx {

struct Value
{
    enum Type
    {
        kUndefined = 0,
        kInt = 3,
        kDisplayObject = 10,
        kManaged = 0x40,
        kTypeMask = 0x8F
    };

    Value() : objectInterface(nullptr), type(kUndefined) {}

    void ReleaseManaged()
    {
        if (IsManaged())
            FUN_1420b9c80(objectInterface, this, data.object);
    }

    bool GetMember(const char* name, Value* result) const
    {
        return FUN_1420a8060(objectInterface, data.object, name, result,
                             static_cast<uint8_t>(GetType()) == kDisplayObject);
    }

    uint32_t GetType() const { return type & kTypeMask; }
    bool IsManaged() const { return (type & kManaged) != 0; }

    ObjectInterface* objectInterface;
    uint32_t type;
    union
    {
        void* object;
        int32_t integer;
        uint8_t byte;
    } data;
    void* auxiliaryData;
};

} // namespace GFx
} // namespace Scaleform

void FUN_141b10830(uint32_t* hash, InventoryItem* item, uint32_t seed);

extern InventoryEntry* DAT_145a5f8b0;
extern bool DAT_1437599b1;

// src: reasoned name, a displayed item and its associated list data.
struct InventoryListItem
{
    InventoryItem* item;
    void* listData;
};

// src: reasoned name, the list array uses the heap allocator and count.
struct InventoryList
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
};

// src: reasoned name, item lookup uses buckets with linked collisions.
struct InventoryEntryTable
{
    struct Entry
    {
        InventoryItem* item;
        InventoryEntry* value;
        Entry* next;
    };

    const Entry* Find(InventoryItem* const& item, uint32_t hash) const
    {
        const Entry* found = nullptr;
        if (buckets != nullptr) {
            const Entry* entry = &buckets[hash & (capacity - 1)];
            if (entry != nullptr && entry->next != nullptr) {
                do {
                    if (entry->item == item) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry != nullptr && entry != end);
            }
        }
        return found;
    }

    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* end;
    void* allocatorData;
    Entry* buckets;
};

// src: reasoned name, the menu supplies the inventory level and selected index.
struct InventoryMenu
{
    std::aligned_storage<0x20, 8>::type menuBase;
    Scaleform::GFx::Value menuObject;
    std::aligned_storage<0x400, 8>::type inventoryDisplayState;
    InventoryList items;
    void* itemListData;
    uint32_t selectedIndex;
    std::aligned_storage<0xA4, 4>::type selectionState;
    Scaleform::GFx::Value listObject;
    std::aligned_storage<0x2F8, 8>::type inventoryState;
    InventoryEntryTable entries;
};

// src: reasoned name, updates the globally tracked entry for the selected inventory item.
void UpdateSelectedInventoryEntry(InventoryMenu* menu)
{
    Scaleform::GFx::Value inventoryLevel;
    if (menu->menuObject.GetMember("inventoryLevel", &inventoryLevel) &&
        inventoryLevel.data.byte == 1) {
        menu->selectedIndex = 0;
    } else {
        Scaleform::GFx::Value selectedIndex;
        if (menu->listObject.GetMember("selectedIndex", &selectedIndex) &&
            selectedIndex.GetType() == Scaleform::GFx::Value::kInt) {
            const int32_t index = selectedIndex.data.integer;
            menu->selectedIndex = static_cast<uint32_t>(index >= 0 ? index : 0);
        }
        selectedIndex.ReleaseManaged();
    }

    InventoryEntry* selectedEntry = nullptr;
    if (menu->selectedIndex < menu->items.count.size) {
        const InventoryListItem& item =
            static_cast<const InventoryListItem*>(menu->items.storage.data)[menu->selectedIndex];
        uint32_t hash;
        FUN_141b10830(&hash, item.item, 0);

        const InventoryEntryTable::Entry* entry = menu->entries.Find(item.item, hash);
        if (entry != nullptr)
            selectedEntry = entry->value;
    }

    DAT_145a5f8b0 = selectedEntry;
    DAT_1437599b1 = true;
    inventoryLevel.ReleaseManaged();
}
}   // namespace f4m_140baab90
