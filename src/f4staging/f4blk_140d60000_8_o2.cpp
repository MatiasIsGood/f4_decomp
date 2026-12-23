// src/f4staging/f4blk_140d60000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140d68030
namespace f4m_140d68030 {
namespace FatmanDeaths
{
    struct Event;
}
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}

    BSTEventSink* FUN_140d68030(uint8_t deleteFlags)
    {
        this->BSTEventSink::~BSTEventSink();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class BSTEventSink<FatmanDeaths::Event>;
}   // namespace f4m_140d68030

// @f4 0x140d68080
namespace f4m_140d68080 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace FusionCoreConsumed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FusionCoreConsumed@@@@)
template <>
class BSTEventSink<FusionCoreConsumed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUFusionCoreConsumedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct FusionCoreConsumedToMiscStatHandler : public BSTEventSink<FusionCoreConsumed::Event> {
public:
    virtual ~FusionCoreConsumedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of FusionCoreConsumedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FusionCoreConsumedToMiscStatHandler* object, unsigned int flags)
{
    object->FusionCoreConsumedToMiscStatHandler::~FusionCoreConsumedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68080

// @f4 0x140d680d0
namespace f4m_140d680d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace FusionCoreEjected {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FusionCoreEjected@@@@)
template <>
class BSTEventSink<FusionCoreEjected::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUFusionCoreEjectedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct FusionCoreEjectedToMiscStatHandler : public BSTEventSink<FusionCoreEjected::Event> {
public:
    virtual ~FusionCoreEjectedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of FusionCoreEjectedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FusionCoreEjectedToMiscStatHandler* object, unsigned int flags)
{
    object->FusionCoreEjectedToMiscStatHandler::~FusionCoreEjectedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d680d0

// @f4 0x140d68120
namespace f4m_140d68120 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace TESHarvestEvent {
    struct ItemHarvested;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemHarvested@TESHarvestEvent@@@@)
template <>
class BSTEventSink<TESHarvestEvent::ItemHarvested> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUHarvestToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct HarvestToMiscStatHandler : public BSTEventSink<TESHarvestEvent::ItemHarvested> {
public:
    virtual ~HarvestToMiscStatHandler() {}
};

// src: RTTI (slot 0 of HarvestToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HarvestToMiscStatHandler* object, unsigned int flags)
{
    object->HarvestToMiscStatHandler::~HarvestToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68120

// @f4 0x140d68170
namespace f4m_140d68170 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace HoursPassed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@HoursPassed@@@@)
template <>
class BSTEventSink<HoursPassed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUHoursPassedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct HoursPassedToMiscStatHandler : public BSTEventSink<HoursPassed::Event> {
public:
    virtual ~HoursPassedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of HoursPassedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HoursPassedToMiscStatHandler* object, unsigned int flags)
{
    object->HoursPassedToMiscStatHandler::~HoursPassedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68170

// @f4 0x140d681c0
namespace f4m_140d681c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace InventoryKill {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@InventoryKill@@@@)
template <>
class BSTEventSink<InventoryKill::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUInventoryKillStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct InventoryKillStatHandler : public BSTEventSink<InventoryKill::Event> {
public:
    virtual ~InventoryKillStatHandler() {}
};

// src: RTTI (slot 0 of InventoryKillStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InventoryKillStatHandler* object, unsigned int flags)
{
    object->InventoryKillStatHandler::~InventoryKillStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d681c0

// @f4 0x140d68210
namespace f4m_140d68210 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace InventoryInterface {
    struct CountChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UCountChangedEvent@InventoryInterface@@@@)
template <>
class BSTEventSink<InventoryInterface::CountChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUInventoryToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct InventoryToMiscStatHandler : public BSTEventSink<InventoryInterface::CountChangedEvent> {
public:
    virtual ~InventoryToMiscStatHandler() {}
};

// src: RTTI (slot 0 of InventoryToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InventoryToMiscStatHandler* object, unsigned int flags)
{
    object->InventoryToMiscStatHandler::~InventoryToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68210

// @f4 0x140d68260
namespace f4m_140d68260 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ItemCrafted {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemCrafted@@@@)
template <>
class BSTEventSink<ItemCrafted::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemCraftedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemCraftedToMiscStatHandler : public BSTEventSink<ItemCrafted::Event> {
public:
    virtual ~ItemCraftedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemCraftedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemCraftedToMiscStatHandler* object, unsigned int flags)
{
    object->ItemCraftedToMiscStatHandler::~ItemCraftedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68260

// @f4 0x140d682b0
namespace f4m_140d682b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemPlacedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemPlacedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemPlacedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemPlacedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemPlacedToMiscStatHandler : public BSTEventSink<Workshop::ItemPlacedEvent> {
public:
    virtual ~ItemPlacedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemPlacedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemPlacedToMiscStatHandler* object, unsigned int flags)
{
    object->ItemPlacedToMiscStatHandler::~ItemPlacedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d682b0

// @f4 0x140d68300
namespace f4m_140d68300 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemScrappedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemScrappedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemScrappedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemScrappedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemScrappedToMiscStatHandler : public BSTEventSink<Workshop::ItemScrappedEvent> {
public:
    virtual ~ItemScrappedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemScrappedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemScrappedToMiscStatHandler* object, unsigned int flags)
{
    object->ItemScrappedToMiscStatHandler::~ItemScrappedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68300

// @f4 0x140d68350
namespace f4m_140d68350 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ItemPickpocketed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemPickpocketed@@@@)
template <>
class BSTEventSink<ItemPickpocketed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemsPickpocketedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemsPickpocketedToMiscStatHandler : public BSTEventSink<ItemPickpocketed::Event> {
public:
    virtual ~ItemsPickpocketedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemsPickpocketedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemsPickpocketedToMiscStatHandler* object, unsigned int flags)
{
    object->ItemsPickpocketedToMiscStatHandler::~ItemsPickpocketedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68350

// @f4 0x140d683a0
namespace f4m_140d683a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ItemSteal {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemSteal@@@@)
template <>
class BSTEventSink<ItemSteal::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemsStolenToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemsStolenToMiscStatHandler : public BSTEventSink<ItemSteal::Event> {
public:
    virtual ~ItemsStolenToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemsStolenToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemsStolenToMiscStatHandler* object, unsigned int flags)
{
    object->ItemsStolenToMiscStatHandler::~ItemsStolenToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d683a0

// @f4 0x140d683f0
namespace f4m_140d683f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace JunkItemFound {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@JunkItemFound@@@@)
template <>
class BSTEventSink<JunkItemFound::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUJunkItemFoundStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct JunkItemFoundStatHandler : public BSTEventSink<JunkItemFound::Event> {
public:
    virtual ~JunkItemFoundStatHandler() {}
};

// src: RTTI (slot 0 of JunkItemFoundStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(JunkItemFoundStatHandler* object, unsigned int flags)
{
    object->JunkItemFoundStatHandler::~JunkItemFoundStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d683f0

// @f4 0x140d68440
namespace f4m_140d68440 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace LevelIncrease {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LevelIncrease@@@@)
template <>
class BSTEventSink<LevelIncrease::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AULevelIncreaseToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct LevelIncreaseToMiscStatHandler : public BSTEventSink<LevelIncrease::Event> {
public:
    virtual ~LevelIncreaseToMiscStatHandler() {}
};

// src: RTTI (slot 0 of LevelIncreaseToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LevelIncreaseToMiscStatHandler* object, unsigned int flags)
{
    object->LevelIncreaseToMiscStatHandler::~LevelIncreaseToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68440

// @f4 0x140d68490
namespace f4m_140d68490 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace TravelMarkerStateChange {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@TravelMarkerStateChange@@@@)
template <>
class BSTEventSink<TravelMarkerStateChange::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AULocationDiscoveryMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct LocationDiscoveryMiscStatHandler : public BSTEventSink<TravelMarkerStateChange::Event> {
public:
    virtual ~LocationDiscoveryMiscStatHandler() {}
};

// src: RTTI (slot 0 of LocationDiscoveryMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LocationDiscoveryMiscStatHandler* object, unsigned int flags)
{
    object->LocationDiscoveryMiscStatHandler::~LocationDiscoveryMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68490

// @f4 0x140d684e0
namespace f4m_140d684e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace MineDisarmed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@MineDisarmed@@@@)
template <>
class BSTEventSink<MineDisarmed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUMineDisarmedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct MineDisarmedToMiscStatHandler : public BSTEventSink<MineDisarmed::Event> {
public:
    virtual ~MineDisarmedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of MineDisarmedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MineDisarmedToMiscStatHandler* object, unsigned int flags)
{
    object->MineDisarmedToMiscStatHandler::~MineDisarmedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d684e0

// @f4 0x140d68530
namespace f4m_140d68530 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace MysteriousStrangerVisits {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@MysteriousStrangerVisits@@@@)
template <>
class BSTEventSink<MysteriousStrangerVisits::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUMysteriousStrangerToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct MysteriousStrangerToMiscStatHandler : public BSTEventSink<MysteriousStrangerVisits::Event> {
public:
    virtual ~MysteriousStrangerToMiscStatHandler() {}
};

// src: RTTI (slot 0 of MysteriousStrangerToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MysteriousStrangerToMiscStatHandler* object, unsigned int flags)
{
    object->MysteriousStrangerToMiscStatHandler::~MysteriousStrangerToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68530

// @f4 0x140d68580
namespace f4m_140d68580 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ObjectiveState {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ObjectiveState@@@@)
template <>
class BSTEventSink<ObjectiveState::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUObjectiveStateToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ObjectiveStateToMiscStatHandler : public BSTEventSink<ObjectiveState::Event> {
public:
    virtual ~ObjectiveStateToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ObjectiveStateToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ObjectiveStateToMiscStatHandler* object, unsigned int flags)
{
    object->ObjectiveStateToMiscStatHandler::~ObjectiveStateToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68580

// @f4 0x140d685d0
namespace f4m_140d685d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace PlayerAddicted {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerAddicted@@@@)
template <>
class BSTEventSink<PlayerAddicted::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUPlayerAddictedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct PlayerAddictedToMiscStatHandler : public BSTEventSink<PlayerAddicted::Event> {
public:
    virtual ~PlayerAddictedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of PlayerAddictedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerAddictedToMiscStatHandler* object, unsigned int flags)
{
    object->PlayerAddictedToMiscStatHandler::~PlayerAddictedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d685d0

// @f4 0x140d68620
namespace f4m_140d68620 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace QuestStatus {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@QuestStatus@@@@)
template <>
class BSTEventSink<QuestStatus::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUQuestStatusToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct QuestStatusToMiscStatHandler : public BSTEventSink<QuestStatus::Event> {
public:
    virtual ~QuestStatusToMiscStatHandler() {}
};

// src: RTTI (slot 0 of QuestStatusToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(QuestStatusToMiscStatHandler* object, unsigned int flags)
{
    object->QuestStatusToMiscStatHandler::~QuestStatusToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68620

// @f4 0x140d68670
namespace f4m_140d68670 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace SpeechChallengeSucceeded {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@SpeechChallengeSucceeded@@@@)
template <>
class BSTEventSink<SpeechChallengeSucceeded::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUSpeechChallengeSucceededStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct SpeechChallengeSucceededStatHandler : public BSTEventSink<SpeechChallengeSucceeded::Event> {
public:
    virtual ~SpeechChallengeSucceededStatHandler() {}
};

// src: RTTI (slot 0 of SpeechChallengeSucceededStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SpeechChallengeSucceededStatHandler* object, unsigned int flags)
{
    object->SpeechChallengeSucceededStatHandler::~SpeechChallengeSucceededStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68670

// @f4 0x140d686c0
namespace f4m_140d686c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace TerminalHacked {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@TerminalHacked@@@@)
template <>
class BSTEventSink<TerminalHacked::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUTerminalsHackedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct TerminalsHackedToMiscStatHandler : public BSTEventSink<TerminalHacked::Event> {
public:
    virtual ~TerminalsHackedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of TerminalsHackedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TerminalsHackedToMiscStatHandler* object, unsigned int flags)
{
    object->TerminalsHackedToMiscStatHandler::~TerminalsHackedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d686c0

// @f4 0x140d68710
namespace f4m_140d68710 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Trespass {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@Trespass@@@@)
template <>
class BSTEventSink<Trespass::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUTrespassToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct TrespassToMiscStatHandler : public BSTEventSink<Trespass::Event> {
public:
    virtual ~TrespassToMiscStatHandler() {}
};

// src: RTTI (slot 0 of TrespassToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TrespassToMiscStatHandler* object, unsigned int flags)
{
    object->TrespassToMiscStatHandler::~TrespassToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68710

// @f4 0x140d68790
namespace f4m_140d68790 {
struct Stats_140d68790;
void FUN_1401e1320(Stats_140d68790* stats, uint32_t amount) throw();

struct Incrementer_140d68790
{
    uint64_t pad;
    Stats_140d68790* stats;     // 0x08
    uint8_t amount;             // 0x10
};

int FUN_140d68790(Incrementer_140d68790* self)
{
    FUN_1401e1320(self->stats, self->amount);
    return 0;
}
}   // namespace f4m_140d68790

// @f4 0x140d687b0
namespace f4m_140d687b0 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void FUN_1401e1320(uint64_t, uint32_t);

int FUN_140d687b0(Object* apObject)
{
    uint32_t value = apObject->field10;
    FUN_1401e1320(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d687b0

// @f4 0x140d687d0
namespace f4m_140d687d0 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void FUN_1401e1320(uint64_t, uint32_t);

int FUN_140d687d0(Object* apObject)
{
    uint32_t value = apObject->field10;
    FUN_1401e1320(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d687d0

// @f4 0x140d687f0
namespace f4m_140d687f0 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void FUN_1401e1320(uint64_t, uint32_t);

int FUN_140d687f0(Object* apObject)
{
    uint32_t value = apObject->field10;
    FUN_1401e1320(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d687f0

// @f4 0x140d68810
namespace f4m_140d68810 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void FUN_1401e1320(uint64_t, uint32_t);

int FUN_140d68810(Object* apObject)
{
    uint32_t value = apObject->field10;
    FUN_1401e1320(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d68810

// @f4 0x140d68830
namespace f4m_140d68830 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void FUN_1401e1320(uint64_t, uint32_t);

int FUN_140d68830(Object* apObject)
{
    uint32_t value = apObject->field10;
    FUN_1401e1320(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d68830

// @f4 0x140d68850
namespace f4m_140d68850 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void FUN_1401e1320(uint64_t, uint32_t);

int FUN_140d68850(Object* apObject)
{
    uint32_t value = apObject->field10;
    FUN_1401e1320(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d68850

// @f4 0x140d68870
namespace f4m_140d68870 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void FUN_1401e1320(uint64_t, uint32_t);

int FUN_140d68870(Object* apObject)
{
    uint32_t value = apObject->field10;
    FUN_1401e1320(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d68870

// @f4 0x140d68890
namespace f4m_140d68890 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void FUN_1401e1320(uint64_t, uint32_t);

int FUN_140d68890(Object* apObject)
{
    uint32_t value = apObject->field10;
    FUN_1401e1320(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d68890

// @f4 0x140d688b0
namespace f4m_140d688b0 {
class BSFixedString;

namespace MiscStatManager
{
    // src: PC_PDB_2019 0x1401e1320
    int Increment(const BSFixedString& statName, bool notify);
}

class TESForm;

// Base of all form components.  src: modding community
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// Keyword interface of a form.  src: modding community
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(TESForm* keyword, void* instanceData) const;
};

// Keyword component of a form.  src: modding community
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    TESForm** keywords;
    uint32_t keywordCount;
};

// Leading part of a consumable item form, up to its keyword component.  src: reasoned name
class ConsumableItemBase
{
public:
    virtual ~ConsumableItemBase();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual bool IsFood() const;  // src: reasoned name

    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
};

// Consumable item form (AlchemyItem or IngredientItem).  src: reasoned name
class ConsumableItemForm : public ConsumableItemBase, public BGSKeywordForm
{
};

// src: modding community
class BGSDefaultObjectManager
{
public:
    TESForm* objects[400];
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class Actor;

// Event sent when an actor consumes an item.  src: reasoned name
struct ItemConsumedEvent
{
    ConsumableItemForm* item;
    Actor* actor;
};

extern Actor* DAT_1459d6fd0;
extern TESForm* DAT_1459dcb78;
extern ConsumableItemForm* DAT_1459dcc20;
extern ConsumableItemForm* DAT_1459dcc58;
extern BSFixedString DAT_1458df1c8;
extern BSFixedString DAT_1458df1d0;
extern BSFixedString DAT_1458df1d8;
extern BSFixedString DAT_1458df1e0;
extern BSFixedString DAT_1458df1e8;

// Counts consumed items in the player's statistics.  src: reasoned name
class ItemConsumedStatSink
{
public:
    int FUN_140d688b0(const ItemConsumedEvent& event, void* source);
};

int ItemConsumedStatSink::FUN_140d688b0(const ItemConsumedEvent& event, void* source)
{
    ConsumableItemForm* item = event.item;
    if (item && event.actor && event.actor == DAT_1459d6fd0) {
        if (item->formType == 0x30) {
            TESForm* firstKeyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[392];
            if (item->HasKeyword(firstKeyword, 0)) {
                MiscStatManager::Increment(DAT_1458df1c8, true);
            } else {
                TESForm* secondKeyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[390];
                if (item->HasKeyword(secondKeyword, 0)) {
                    MiscStatManager::Increment(DAT_1458df1e8, true);
                }
            }
            if (item->HasKeyword(DAT_1459dcb78, 0)) {
                MiscStatManager::Increment(DAT_1458df1d0, true);
            } else if (item == DAT_1459dcc20) {
                MiscStatManager::Increment(DAT_1458df1e0, true);
            } else if (item == DAT_1459dcc58) {
                MiscStatManager::Increment(DAT_1458df1d8, true);
            }
        } else if (item->formType == 0x21 && item->IsFood()) {
            MiscStatManager::Increment(DAT_1458df1c8, true);
        }
    }
    return 0;
}
}   // namespace f4m_140d688b0

// @f4 0x140d689e0
namespace f4m_140d689e0 {
// src: PC_PDB_2019 0x140d689e0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1458d05b8;
extern uint64_t DAT_1459d6fd0;
extern uint64_t DAT_1459db348;
extern uint64_t DAT_1459db380;
extern uint64_t DAT_145aa4388;
extern uint8_t DAT_1458df2e0[];
extern uint8_t DAT_1458df2e8[];
extern uint8_t DAT_1458df308[];
extern uint8_t DAT_1458df360[];
bool FUN_140c6b9b0(uint8_t*, uint8_t*);
bool FUN_140ca5380(uint8_t*);
int32_t FUN_1401e1320(uint8_t*, bool);
void FUN_140d66430(uint64_t, uint64_t);

uint32_t FUN_140d689e0(uint64_t a0, uint8_t* a1)
{
    uint64_t v0;
    uint32_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint32_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t t6;
    uint64_t r7;
    int32_t r8;
    uint64_t t9;
    uint64_t t10;
    uint64_t r11;
    uint8_t* t12;
    uint64_t t13;
    uint64_t t14;
    bool r15;
    int32_t r16;
    uint64_t t17;
    bool r18;
    int32_t r19;
    t0 = *(uint64_t*)(a1 + 0x8);
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)(a1);
        if ((t1 != (uint64_t)0)) {
            if ((t1 == DAT_1459d6fd0)) {
                t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x418);
                if ((t2 != (uint64_t)0)) {
                    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x8) = (uint8_t)0x0;
                    FUN_140d66430((t2 + (uint64_t)0x78), a0);
                    if ((*(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x8) == (uint8_t)0x0)) {
                        FUN_1401e1320(DAT_1458df2e0, true);
                    }
                    t3 = *(uint64_t*)(a1 + 0x8);
                    t4 = DAT_1459db348;
                    t5 = DAT_1459db380;
                    t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x50);
                    r7 = ((uint64_t (*)(uint64_t, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x8))((t3 + (uint64_t)0x50), t4, 0);
                    if (((uint8_t)r7 != (uint8_t)0x0)) {
                        r8 = FUN_1401e1320(DAT_1458df2e8, true);
                        v0 = (uint64_t)r8;
                    } else {
                        v0 = (uint64_t)0;
                    }
                    t9 = *(uint64_t*)(a1 + 0x8);
                    t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t9 + 0x50);
                    r11 = ((uint64_t (*)(uint64_t, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t10 + 0x8))((t9 + (uint64_t)0x50), t5, 0);
                    t12 = *(uint8_t**)((uint8_t*)(uint8_t*)t10 + 0x8);
                    if (((uint8_t)r11 != (uint8_t)0x0)) {
                        t13 = DAT_1458d05b8;
                        if ((t13 != (uint64_t)0)) {
                            t14 = DAT_145aa4388;
                            r15 = FUN_140c6b9b0((uint8_t*)(t14 + (uint64_t)0x110), (uint8_t*)t13);
                            if (((uint8_t)r15 != (uint8_t)0x0)) {
                                r16 = FUN_1401e1320(DAT_1458df360, true);
                                v1 = (uint32_t)r16;
                            } else {
                                v1 = 0;
                            }
                            v2 = (uint64_t)v1;
                        } else {
                            v2 = r11;
                        }
                        v3 = v2;
                    } else {
                        v3 = (uint64_t)0;
                    }
                    v4 = v3;
                    v5 = t5;
                } else {
                    v4 = t1;
                    v5 = a0;
                }
                t17 = *(uint64_t*)(a1 + 0x8);
                r18 = FUN_140ca5380((uint8_t*)t17);
                if (((uint8_t)r18 != (uint8_t)0x0)) {
                    r19 = FUN_1401e1320(DAT_1458df308, true);
                    v6 = (uint32_t)r19;
                } else {
                    v6 = 0;
                }
                v7 = (uint64_t)v6;
                v8 = v5;
            } else {
                v7 = t1;
                v8 = a0;
            }
            v9 = v7;
            v10 = v8;
        } else {
            v9 = (uint64_t)0;
            v10 = a0;
        }
        v11 = v10;
    } else {
        v11 = a0;
    }
    return 0;
}
}   // namespace f4m_140d689e0

// @f4 0x140d68af0
namespace f4m_140d68af0 {
extern "C" unsigned char DAT_1458df1c0[];
extern "C" unsigned __int64 DAT_1459d7430;

// src: PDB 1.10.155  MiscStatManager::Increment
void FUN_1401e1320(__int64, char);

// Keyword interface of a TESForm; HasKeyword is virtual slot 1.
struct IKeywordFormBase  // src: PDB 1.10.155
{
    virtual void firstSlot();
    virtual bool HasKeyword(const void* keyword, const void* extra);
};

// The book shown to the player; its keyword interface lives at 0x148.
struct BookObject  // src: PDB 1.10.155
{
    char reserved[0x148];
    IKeywordFormBase keywordFormBase;
};

// BooksRead event: the book the player read.
struct BooksReadEvent  // src: PDB 1.10.155
{
    BookObject* pBook;
};

// src: PDB 1.10.155  `anonymous namespace'::BookReadToMiscStatHandler::ProcessEvent
__int64 FUN_140d68af0(void* self, const BooksReadEvent* arEvt, void* source)
{
    BookObject* book = arEvt->pBook;
    if (book != nullptr)
    {
        const void* keyword = (const void*)DAT_1459d7430;
        if (book->keywordFormBase.HasKeyword(keyword, nullptr))
            FUN_1401e1320((__int64)DAT_1458df1c0, 1);
    }
    return 0;
}
}   // namespace f4m_140d68af0

// @f4 0x140d68c00
namespace f4m_140d68c00 {
extern "C" void FUN_1401e1320(void* self, bool flag);
extern "C" char DAT_1458df310;
extern "C" char DAT_1458df318;
extern "C" char DAT_1458df320;

struct Cls_140d68c00 {
    void* unk00;
    uint8_t* unk08;
    uint8_t unk10;
};

extern "C" int FUN_140d68c00(Cls_140d68c00* self, Cls_140d68c00* other)
{
    FUN_1401e1320(&DAT_1458df310, true);
    if (other->unk10 != 0) {
        FUN_1401e1320(&DAT_1458df318, true);
        if (other->unk00 != nullptr && other->unk08 != nullptr) {
            uint32_t eax = static_cast<uint32_t>(static_cast<signed char>(other->unk08[0x2cf]));
            if (eax <= 4 || eax == 8) {
                ++eax;
                if (eax <= 7) {
                    FUN_1401e1320(&DAT_1458df320, true);
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_140d68c00

// @f4 0x140d68c70
namespace f4m_140d68c70 {
uint64_t FUN_1401e1260(uint64_t, uint32_t, uint8_t);
uint64_t FUN_140eb06b0(uint64_t);

extern unsigned char DAT_1458df188[];
extern uint64_t DAT_145aa4388;
extern unsigned char DAT_1458df280[];

uint32_t FUN_140d68c70(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    FUN_1401e1260(reinterpret_cast<uintptr_t>(DAT_1458df188), value1, 1);
    const uint64_t value3 = DAT_145aa4388;
    const uint64_t callResult2 = FUN_140eb06b0(value3);
    if (static_cast<uint32_t>(callResult2) != 6) {
        return 0;
    }
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2);
    FUN_1401e1260(reinterpret_cast<uintptr_t>(DAT_1458df280), value5, 1);
    return 0;
}
}   // namespace f4m_140d68c70

// @f4 0x140d68cc0
namespace f4m_140d68cc0 {
class Actor;
extern Actor* DAT_1459d6fd0;

struct MiscStat;
extern MiscStat DAT_1458df328;
void FUN_1401e1320(MiscStat* stat, bool increment);

struct DisarmedEvent {
    Actor* actor;
};

// Counts "disarmed" misc stat events for the player.  src: RTTI
class DisarmedToMiscStatHandler {
public:
    uint32_t FUN_140d68cc0(const DisarmedEvent* event);
};

// Bumps the misc stat when the player was the one disarmed; always continues.
uint32_t DisarmedToMiscStatHandler::FUN_140d68cc0(const DisarmedEvent* event) {
    if (event->actor && event->actor == DAT_1459d6fd0) {
        FUN_1401e1320(&DAT_1458df328, true);
    }
    return 0;
}
}   // namespace f4m_140d68cc0

// @f4 0x140d68cf0
namespace f4m_140d68cf0 {
extern "C" void FUN_1401e1320(void* self, uint8_t flag);
extern "C" void* DAT_1459d6fd0;
extern "C" void* DAT_1458df400;

extern "C" int32_t FUN_140d68cf0(void* self, void* obj)
{
    void* p = *reinterpret_cast<void**>(obj);
    if (p != nullptr && p == DAT_1459d6fd0) {
        FUN_1401e1320(&DAT_1458df400, 1);
    }
    return 0;
}
}   // namespace f4m_140d68cf0

// @f4 0x140d68d20
namespace f4m_140d68d20 {
struct ResourceRegistration;
extern ResourceRegistration DAT_1458df1f0;

int32_t FUN_1401e1320(ResourceRegistration* registration, bool notify);

int32_t FUN_140d68d20()
{
    FUN_1401e1320(&DAT_1458df1f0, true);
    return 0;
}
}   // namespace f4m_140d68d20

// @f4 0x140d68d40
namespace f4m_140d68d40 {
extern unsigned char DAT_1458df268[];
void FUN_1401e1320(void*, unsigned char);

int FUN_140d68d40()
{
    FUN_1401e1320(DAT_1458df268, 1);
    return 0;
}
}   // namespace f4m_140d68d40

// @f4 0x140d68d60
namespace f4m_140d68d60 {
extern "C" void* DAT_1459d6fd0;
extern "C" void* DAT_1458df378;
extern "C" void FUN_1401e1320(void* self, uint8_t flag);

extern "C" int32_t FUN_140d68d60(void* self, uint8_t* obj)
{
    void* p = *reinterpret_cast<void**>(obj + 0x10);
    if (p != nullptr && p == DAT_1459d6fd0 && *reinterpret_cast<void**>(obj) != nullptr) {
        FUN_1401e1320(&DAT_1458df378, 1);
    }
    return 0;
}
}   // namespace f4m_140d68d60

// @f4 0x140d68da0
namespace f4m_140d68da0 {
struct MiscStat
{
    void* data;
};

extern MiscStat DAT_1458df190;
extern MiscStat DAT_1458df198;

void FUN_1401e1320(MiscStat* stat, bool increment);

struct HoursPassedEvent
{
    bool sleeping;
};

// Adds the passed hours to the sleeping or waiting statistic.
struct HoursPassedHandler
{
    int FUN_140d68da0(const HoursPassedEvent* event, void* source);
};

int HoursPassedHandler::FUN_140d68da0(const HoursPassedEvent* event, void* source)
{
    if (event->sleeping)
        FUN_1401e1320(&DAT_1458df190, true);
    else
        FUN_1401e1320(&DAT_1458df198, true);
    return 0;
}
}   // namespace f4m_140d68da0

// @f4 0x140d68dd0
namespace f4m_140d68dd0 {
struct EventSink;
struct EventSource;
struct EventHandler;

struct SourceEvent
{
    void* payload;
    EventSource* source;
};

extern EventSource* DAT_145aa4388;
extern EventHandler DAT_1458df208;

void FUN_1401e1260(EventHandler* handler, uint32_t event, bool active);

uint32_t FUN_140d68dd0(EventSink*, const SourceEvent& event)
{
    if (event.source == DAT_145aa4388)
        FUN_1401e1260(&DAT_1458df208, 1, true);
    return 0;
}
}   // namespace f4m_140d68dd0

// @f4 0x140d68e00
namespace f4m_140d68e00 {
struct PlayerRef {
    uint8_t unk00[0x14];
    uint32_t formID;
};

struct CombatSingleton {
    uint8_t unk00[0x38];
    void* combatTarget;
};

struct DamageEvent {
    uint32_t targetID;
    uint32_t source;
    int32_t before;
    int32_t after;
};

extern void* DAT_1458d4980;
extern PlayerRef* DAT_145aa4388;
extern uint8_t DAT_1458df1a0[];
void* FUN_1401a3740(void* lookup, const uint32_t* source);
CombatSingleton* FUN_14006b2a0();
class DamageSink;
void FUN_140d696b0(DamageSink* sink);
void FUN_1401e1260(void* counter, int32_t amount, bool notify);

// Handles damage the player took from the current combat target: notifies and records the amount lost.
uint32_t FUN_140d68e00(DamageSink* sink, const DamageEvent* event) {
    void* source = FUN_1401a3740(DAT_1458d4980, &event->source);
    if (event->targetID == DAT_145aa4388->formID && source && source == FUN_14006b2a0()->combatTarget) {
        FUN_140d696b0(sink);
        if (event->before > event->after) {
            FUN_1401e1260(DAT_1458df1a0, event->before - event->after, true);
        }
    }
    return 0;
}
}   // namespace f4m_140d68e00

// @f4 0x140d68e80
namespace f4m_140d68e80 {
extern "C" unsigned char DAT_1458df368[];
extern "C" unsigned char DAT_1458df370[];
extern "C" unsigned char DAT_1458df380[];
extern "C" unsigned char DAT_1458df388[];
extern "C" unsigned char DAT_1458df3b0[];
extern "C" unsigned char DAT_1458df3b8[];
extern "C" unsigned char DAT_1458df3c0[];
extern "C" unsigned __int64 DAT_1458e2ef0;
extern "C" unsigned __int64 DAT_1458e2f28;
extern "C" unsigned __int64 DAT_1458e3448;
extern "C" unsigned __int64 DAT_1458e3480;

// src: PDB 1.10.155  MiscStatManager::Increment
void FUN_1401e1320(const void* statName, bool increment);
// src: PDB 1.10.155  BGSKeywordForm::GetFormAsKeywordForm
void* FUN_1401414d0(void* form);

// Keyword interface of a TESForm; HasKeyword is virtual slot 1 (index 1, offset 8).
// src: PDB 1.10.155
struct IKeywordFormBase
{
    virtual void firstSlot();
    virtual bool HasKeyword(const void* keyword, const void* extra);
};

// The workbench (TESFurniture) has its keyword form base at offset 0xD8.
// src: PDB 1.10.155
struct TESFurniture
{
    char reserved[0xD8];
    IKeywordFormBase keywordFormBase;
    char reserved2[0x98];
    signed char cType; // WBData.cType at offset 0x178
};

// BGSConstructibleObject recipe with created item at offset 0x60.
// src: PDB 1.10.155
struct BGSConstructibleObject
{
    char reserved[0x60];
    void* pCreatedItem;
};

// BGSKeywordForm has its keyword form base at offset 0x08.
// src: PDB 1.10.155
struct BGSKeywordForm
{
    char reserved[0x08];
    IKeywordFormBase keywordFormBase;
};

// ItemCrafted event data.
// src: PDB 1.10.155
struct ItemCraftedEvent
{
    TESFurniture* pWorkbench;
    BGSConstructibleObject* pRecipe;
};

// src: PDB 1.10.155  `anonymous namespace'::ItemCraftedToMiscStatHandler::ProcessEvent
__int64 FUN_140d68e80(void* self, const ItemCraftedEvent* arEvt, void* source)
{
    TESFurniture* pWorkbench = arEvt->pWorkbench;
    if (pWorkbench != nullptr)
    {
        const void* statName;
        int cType = pWorkbench->cType;
        switch (cType)
        {
        case 2:
            statName = DAT_1458df368; // strWeaponsImproved
            goto LABEL_13;
        case 5:
            // WorkbenchCookingKeyword
            if (pWorkbench->keywordFormBase.HasKeyword((const void*)DAT_1458e3448, nullptr))
            {
                statName = DAT_1458df388; // strFoodCooked
                goto LABEL_13;
            }
            // WorkbenchChemlabKeyword
            if (arEvt->pWorkbench->keywordFormBase.HasKeyword((const void*)DAT_1458e3480, nullptr))
            {
                statName = DAT_1458df380; // strChemsCrafted
                goto LABEL_13;
            }
            break;
        case 7:
            statName = DAT_1458df370; // strArmorImproved
            goto LABEL_13;
        case 9:
            statName = DAT_1458df3b0; // strRobotsImproved
            goto LABEL_13;
        default:
            break;
        LABEL_13:
            FUN_1401e1320(statName, true);
            break;
        }
    }

    BGSConstructibleObject* pRecipe = arEvt->pRecipe;
    if (pRecipe != nullptr)
    {
        void* pCreatedItem = pRecipe->pCreatedItem;
        if (pCreatedItem != nullptr)
        {
            BGSKeywordForm* formAsKeywordForm = reinterpret_cast<BGSKeywordForm*>(FUN_1401414d0(pCreatedItem));
            if (formAsKeywordForm != nullptr)
            {
                // CraftedItemDLC03
                const void* keyword = (const void*)DAT_1458e2ef0;
                if (formAsKeywordForm->keywordFormBase.HasKeyword(keyword, nullptr))
                {
                    FUN_1401e1320(DAT_1458df3b8, true); // strItemsCraftedDLC03
                    return 0;
                }

                // NukaColaRecipe
                keyword = (const void*)DAT_1458e2f28;
                if (formAsKeywordForm->keywordFormBase.HasKeyword(keyword, nullptr))
                {
                    FUN_1401e1320(DAT_1458df3c0, true); // strNukaColaFlavorsCreated
                }
            }
        }
    }

    return 0;
}
}   // namespace f4m_140d68e80

// @f4 0x140d68fa0
namespace f4m_140d68fa0 {
extern unsigned char DAT_1458df3a0[];
void FUN_1401e1320(void*, unsigned char);

int FUN_140d68fa0()
{
    FUN_1401e1320(DAT_1458df3a0, 1);
    return 0;
}
}   // namespace f4m_140d68fa0

// @f4 0x140d68fc0
namespace f4m_140d68fc0 {
extern unsigned char DAT_1458df398[];
void FUN_1401e1320(void*, unsigned char);

int FUN_140d68fc0()
{
    FUN_1401e1320(DAT_1458df398, 1);
    return 0;
}
}   // namespace f4m_140d68fc0

// @f4 0x140d68fe0
namespace f4m_140d68fe0 {
uint64_t FUN_1401e1320(uint64_t, uint8_t);

extern uint64_t DAT_1459d6fd0;
extern unsigned char DAT_1458df3e0[];
extern unsigned char DAT_1458df3d0[];

uint32_t FUN_140d68fe0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if (!(value41 == 0)) {
        const uint64_t value111 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value111 == 0)) {
            const uint64_t value191 = DAT_1459d6fd0;
            if (!(value111 != value191)) {
                const uint8_t value281 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
                if (!(value281 == 0)) {
                    FUN_1401e1320(reinterpret_cast<uintptr_t>(DAT_1458df3d0), 1);
                }
                FUN_1401e1320(reinterpret_cast<uintptr_t>(DAT_1458df3e0), 1);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140d68fe0
