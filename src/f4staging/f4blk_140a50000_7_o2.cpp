// src/f4staging/f4blk_140a50000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a57b50
namespace f4m_140a57b50 {
void FUN_140a56c20(void* apThis);

void* FUN_140a57b50(void* apThis)
{
	FUN_140a56c20(apThis);
	return apThis;
}
}   // namespace f4m_140a57b50

// @f4 0x140a57b70
namespace f4m_140a57b70 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void FUN_141b41d70(PooledStringHandle* string, const PooledStringHandle* other);  // BSFixedString's copy constructor


// src: reasoned name. The value kept by the optional, as its members are copied.
struct CopiedValue_s0_48_4c_110_111_112 {
    PooledStringHandle field00;  // 00
    uint32_t field08;  // 08
    uint32_t field0C;  // 0C
    uint8_t field10;  // 10
    uint8_t field11;  // 11
    uint8_t field12;  // 12
    char unk13[0x5];
};

// src: reasoned name. An optional value with its flag at +0x18.
struct Optional_CopiedValue_s0_48_4c_110_111_112 {
    CopiedValue_s0_48_4c_110_111_112 value;  // 00
    bool present;  // 18
};

// src: reasoned name (one instance of an optional constructor template, written out). Copies the value in member by
// member and marks the optional held; returns it.
Optional_CopiedValue_s0_48_4c_110_111_112* FUN_140a57b70(Optional_CopiedValue_s0_48_4c_110_111_112* optional, const CopiedValue_s0_48_4c_110_111_112* value)
{
    optional->present = false;
    FUN_141b41d70(&optional->value.field00, &value->field00);
    optional->value.field08 = value->field08;
    optional->value.field0C = value->field0C;
    optional->value.field10 = value->field10;
    optional->value.field11 = value->field11;
    optional->value.field12 = value->field12;
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a57b70

// @f4 0x140a57bd0
namespace f4m_140a57bd0 {
struct Member20
{
	char data[0x20];
};

struct Member40
{
	char data[0x20];
};

struct Member60
{
	char data[0x20];
};

struct Membera8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20 k20;
	Member40 k40;
	Member60 k60;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned char u90;
	char pad91[0xb];
	unsigned char u9c;
	char pad9d[0x3];
	unsigned int ua0;
	char pada4[0x4];
	Membera8 ka8;
};
void FUN_140a569e0(Object* apThis);
void FUN_140a56930(void* apThis);
void FUN_140a56880(void* apThis);
void FUN_140a56a90(void* apThis);
void FUN_140a56bb0(void* apThis);

Object* FUN_140a57bd0(Object* apThis)
{
	FUN_140a569e0(apThis);
	FUN_140a56930(&apThis->k20);
	FUN_140a56880(&apThis->k40);
	FUN_140a56a90(&apThis->k60);
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u9c = 0;
	apThis->ua0 = 3;
	FUN_140a56bb0(&apThis->ka8);
	return apThis;
}
}   // namespace f4m_140a57bd0

// @f4 0x140a57c40
namespace f4m_140a57c40 {
// src: reasoned name. Two strings side by side (copied by 0x141b42770 and 0x141b41d70).
struct StringPair_141b42770_141b41d70 {
    void* first;   // 00
    void* second;  // 08
};

void FUN_141b42770(void* string, const void* other);  // copies the first string
void FUN_141b41d70(void* string, const void* other);  // copies the second string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies both strings and
// returns the copy.
StringPair_141b42770_141b41d70* FUN_140a57c40(StringPair_141b42770_141b41d70* pair, const StringPair_141b42770_141b41d70* other)
{
    FUN_141b42770(&pair->first, &other->first);
    FUN_141b41d70(&pair->second, &other->second);
    return pair;
}
}   // namespace f4m_140a57c40

// @f4 0x140a57c70
namespace f4m_140a57c70 {
// src: reasoned name. Two strings side by side.
struct StringPairC70 {
    void* first;   // 00
    void* second;  // 08
};

void FUN_141b42740(void* string, const void* source);  // builds the first string
void FUN_141b41d40(void* string, const void* source);  // builds the second string

// src: reasoned name (a constructor, written out). Builds both strings from their sources and returns the pair.
StringPairC70* FUN_140a57c70(StringPairC70* pair, const void* first, const void* second)
{
    FUN_141b42740(&pair->first, first);
    FUN_141b41d40(&pair->second, second);
    return pair;
}
}   // namespace f4m_140a57c70

// @f4 0x140a57ca0
namespace f4m_140a57ca0 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
    uint8_t flag;
};

void FUN_141b42770(NiObject* object);
void FUN_141b41d70(NiObject* object1, NiObject* object2);

NiObject* FUN_140a57ca0(NiObject* object1, NiObject* object2)
{
    object1->flag = 0;
    FUN_141b42770(object1);
    FUN_141b41d70(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    object1->flag = 1;
    return object1;
}
}   // namespace f4m_140a57ca0

// @f4 0x140a57cf0
namespace f4m_140a57cf0 {
struct BSTEventSinkColorUpdateEvent;  // BSTEventSink<ColorUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a57cf0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkColorUpdateEventPtrArray::FUN_140a57cf0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a57cf0

// @f4 0x140a57d30
namespace f4m_140a57d30 {
struct BSTEventSinkDoBeforeNewOrLoadCompletedEvent;  // BSTEventSink<DoBeforeNewOrLoadCompletedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DoBeforeNewOrLoadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoBeforeNewOrLoadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a57d30();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDoBeforeNewOrLoadCompletedEventPtrArray::FUN_140a57d30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a57d30

// @f4 0x140a57d70
namespace f4m_140a57d70 {
struct BSTEventSinkQueueSurvivalBumpDownMessage;  // BSTEventSink<QueueSurvivalBumpDownMessage>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<QueueSurvivalBumpDownMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkQueueSurvivalBumpDownMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a57d70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkQueueSurvivalBumpDownMessagePtrArray::FUN_140a57d70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a57d70

// @f4 0x140a57db0
namespace f4m_140a57db0 {
struct BSTEventSinkRevertPlayerCharacterEvent;  // BSTEventSink<RevertPlayerCharacterEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RevertPlayerCharacterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRevertPlayerCharacterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a57db0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRevertPlayerCharacterEventPtrArray::FUN_140a57db0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a57db0

// @f4 0x140a57df0
namespace f4m_140a57df0 {
struct BSTEventSinkBSTValueRequestEventConditionBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventConditionBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a57df0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventConditionBoyEventPtrArray::FUN_140a57df0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a57df0

// @f4 0x140a57e30
namespace f4m_140a57e30 {
struct BSTEventSinkBSTValueRequestEventFaderMenuDisplayState;  // BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventFaderMenuDisplayStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a57e30();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventFaderMenuDisplayStatePtrArray::FUN_140a57e30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a57e30

// @f4 0x140a57e70
namespace f4m_140a57e70 {
struct BSTEventSinkBSTValueRequestEventPlayerActivatePickRefEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerActivatePickRefEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActivatePickRefEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerActivatePickRefEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a57e70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerActivatePickRefEventPtrArray::FUN_140a57e70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a57e70

// @f4 0x140a57eb0
namespace f4m_140a57eb0 {
struct BSTEventSinkBSTValueRequestEventPlayerAutoAimActorEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerAutoAimActorEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a57eb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerAutoAimActorEventPtrArray::FUN_140a57eb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a57eb0

// @f4 0x140a57ef0
namespace f4m_140a57ef0 {
struct BSTEventSinkBSTValueRequestEventSaveLoadMessageStringEvent;  // BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventSaveLoadMessageStringEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a57ef0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventSaveLoadMessageStringEventPtrArray::FUN_140a57ef0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a57ef0

// @f4 0x140a57f30
namespace f4m_140a57f30 {
struct BSTEventSinkBSTValueRequestEventVATSCommandTargetEvent;  // BSTEventSink<BSTValueRequestEvent<VATSCommandTargetEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<VATSCommandTargetEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventVATSCommandTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a57f30();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventVATSCommandTargetEventPtrArray::FUN_140a57f30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a57f30

// @f4 0x140a57f70
namespace f4m_140a57f70 {
struct BSTEventSinkBSTValueRequestEventVATSForcedEnemyHealthPercentEvent;  // BSTEventSink<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventVATSForcedEnemyHealthPercentEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a57f70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventVATSForcedEnemyHealthPercentEventPtrArray::FUN_140a57f70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a57f70

// @f4 0x140a57fb0
namespace f4m_140a57fb0 {
struct BSTEventSinkConditionBoyEvent;  // BSTEventSink<ConditionBoyEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ConditionBoyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkConditionBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a57fb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkConditionBoyEventPtrArray::FUN_140a57fb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a57fb0

// @f4 0x140a57ff0
namespace f4m_140a57ff0 {
struct BSTEventSinkFaderMenuDisplayState;  // BSTEventSink<FaderMenuDisplayState>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FaderMenuDisplayState>*, BSTArrayHeapAllocator>
struct BSTEventSinkFaderMenuDisplayStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a57ff0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFaderMenuDisplayStatePtrArray::FUN_140a57ff0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a57ff0
