// src/f4staging/f4blk_140ac0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140ac3590
namespace f4m_140ac3590 {
extern "C" void FUN_141b42770(void* self, void* other);

struct FUN_140ac3590_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" FUN_140ac3590_Struct* FUN_140ac3590(FUN_140ac3590_Struct* self, FUN_140ac3590_Struct* other)
{
    self->unk10 = 0;
    if (other->unk10 != 0) {
        self->unk00 = other->unk00;
        FUN_141b42770(&self->unk08, &other->unk08);
        self->unk10 = 1;
    }
    self->unk18 = other->unk18;
    return self;
}
}   // namespace f4m_140ac3590

// @f4 0x140ac3720
namespace f4m_140ac3720 {
extern "C" {
    void FUN_140ab3550(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint8_t flag;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint32_t unk_field_12;
    uint16_t unk_field_13;
    uint8_t unk_field_14;
};

TargetObject* FUN_140ac3720(TargetObject* self) {
    ((uint8_t*)self)[0x28] = 0;
    FUN_140ab3550(self);
    ((uint8_t*)self)[0x28] = 1;
    return self;
}
}   // namespace f4m_140ac3720

// @f4 0x140ac37a0
namespace f4m_140ac37a0 {
// src: reasoned name. A record of three parts.
struct ThreePartRecord_0_8_10 {
    void* part0;  // 0
    void* part8;  // 8
    void* part10;  // 10
};

void FUN_141b41ca0(void* part);  // constructs one part

// src: reasoned name (one instance of a constructor, written out as a free function). Constructs the three parts and returns the record.
ThreePartRecord_0_8_10* FUN_140ac37a0(ThreePartRecord_0_8_10* record)
{
    FUN_141b41ca0(&record->part0);
    FUN_141b41ca0(&record->part8);
    FUN_141b41ca0(&record->part10);
    return record;
}
}   // namespace f4m_140ac37a0

// @f4 0x140ac37d0
namespace f4m_140ac37d0 {
struct BSTEventSinkHUDCommmandModeEvent;  // BSTEventSink<HUDCommmandModeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDCommmandModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ac37d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDCommmandModeEventPtrArray::FUN_140ac37d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ac37d0

// @f4 0x140ac3810
namespace f4m_140ac3810 {
struct BSTEventSinkHUDReinitializedEvent;  // BSTEventSink<HUDReinitializedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDReinitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ac3810();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDReinitializedEventPtrArray::FUN_140ac3810()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ac3810

// @f4 0x140ac3850
namespace f4m_140ac3850 {
struct BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ac3850();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEventPtrArray::FUN_140ac3850()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ac3850

// @f4 0x140ac3890
namespace f4m_140ac3890 {
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent;  // BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ac3890();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray::FUN_140ac3890()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ac3890

// @f4 0x140ac38d0
namespace f4m_140ac38d0 {
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEvent;  // BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ac38d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray::FUN_140ac38d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ac38d0

// @f4 0x140ac3910
namespace f4m_140ac3910 {
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent;  // BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ac3910();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray::FUN_140ac3910()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ac3910

// @f4 0x140ac3950
namespace f4m_140ac3950 {
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabled;  // BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ac3950();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray::FUN_140ac3950()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ac3950

// @f4 0x140ac3990
namespace f4m_140ac3990 {
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ac3990();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray::FUN_140ac3990()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ac3990

// @f4 0x140ac39d0
namespace f4m_140ac39d0 {
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ac39d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray::FUN_140ac39d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ac39d0

// @f4 0x140ac3a10
namespace f4m_140ac3a10 {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ac3a10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray::FUN_140ac3a10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ac3a10

// @f4 0x140ac3a50
namespace f4m_140ac3a50 {
struct BSTEventSinkInventoryUpdateEvent;  // BSTEventSink<InventoryUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ac3a50();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryUpdateEventPtrArray::FUN_140ac3a50()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ac3a50

// @f4 0x140ac3a90
namespace f4m_140ac3a90 {
struct BSTEventSinkPipboyLightEvent;  // BSTEventSink<PipboyLightEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PipboyLightEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ac3a90();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPipboyLightEventPtrArray::FUN_140ac3a90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ac3a90

// @f4 0x140ac3ad0
namespace f4m_140ac3ad0 {
struct BSTEventSinkPlayerCommandTypeEvent;  // BSTEventSink<PlayerCommandTypeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerCommandTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ac3ad0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerCommandTypeEventPtrArray::FUN_140ac3ad0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ac3ad0

// @f4 0x140ac3cf0
namespace f4m_140ac3cf0 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void FUN_140ac3cf0(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140ac3cf0

// @f4 0x140ac3d90
namespace f4m_140ac3d90 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void FUN_140ac3d90(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140ac3d90

// @f4 0x140ac3e60
namespace f4m_140ac3e60 {
extern "C" {
    void FUN_141b427e0(void* param);
}

struct TargetObject {
    uint8_t field_00[8];
    uint8_t flag_08;
    uint8_t field_09[7];
    uint8_t flag_10;
};

void FUN_140ac3e60(TargetObject* self) {
    if (self->flag_10 != 0) {
        if (self->flag_08 != 0) {
            FUN_141b427e0(self);
            self->flag_08 = 0;
        }
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140ac3e60

// @f4 0x140ac3e90
namespace f4m_140ac3e90 {
extern "C" {
    void FUN_140a9da60(void* param);
}

void FUN_140ac3e90(void* param) {
    if (((uint8_t*)param)[0x20] != 0) {
        FUN_140a9da60(param);
        ((uint8_t*)param)[0x20] = 0;
    }
}
}   // namespace f4m_140ac3e90

// @f4 0x140ac3f20
namespace f4m_140ac3f20 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void FUN_140ac3f20(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140ac3f20
