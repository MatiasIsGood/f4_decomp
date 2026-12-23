// src/f4staging/f4blk_140a60000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x140a6c010
namespace f4m_140a6c010 {
struct Entry;
struct Key;

struct CopyTarget_140a6c010
{
    BSFixedString name;      
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint32_t unk28;          
    uint32_t unk2c;          
    uint32_t unk30;          
    uint32_t unk34;          
    bool hasExtra;           
    uint8_t unk39;           
    uint8_t unk3a;           
    uint8_t unk3b;           
    uint8_t unk3c;           
};
void FUN_141b41d70(Entry*,Key*);
void FUN_141b42770(uint64_t* dest, uint64_t* src);

CopyTarget_140a6c010* FUN_140a6c010(CopyTarget_140a6c010* dest, const CopyTarget_140a6c010* src)
{
    uint8_t* out = (uint8_t*)dest;
    const uint8_t* in = (const uint8_t*)src;

    FUN_141b41d70((Entry*)&dest->name, (Key*)&src->name);

    uint64_t* dstTail = (uint64_t*)(out + 8);
    uint64_t* srcTail = (uint64_t*)(in + 8);
    FUN_141b42770(dstTail, srcTail);

    *(uint64_t*)(out + 0x10) = *(const uint64_t*)(in + 0x10);
    *(uint64_t*)(out + 0x18) = *(const uint64_t*)(in + 0x18);
    *(uint64_t*)(out + 0x20) = *(const uint64_t*)(in + 0x20);
    out[0x38] = 0;
    if (in[0x38])
    {
        *(uint32_t*)(out + 0x28) = *(const uint32_t*)(in + 0x28);
        *(uint32_t*)(out + 0x2c) = *(const uint32_t*)(in + 0x2c);
        *(uint32_t*)(out + 0x30) = *(const uint32_t*)(in + 0x30);
        *(uint32_t*)(out + 0x34) = *(const uint32_t*)(in + 0x34);
        out[0x38] = 1;
    }
    out[0x3c] = in[0x3c];
    return dest;
}
}   // namespace f4m_140a6c010

// @f4 0x140a6c090
namespace f4m_140a6c090 {
extern "C" void FUN_141b42770(void* self);

struct FUN_140a6ad00_Struct {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
};

extern "C" FUN_140a6ad00_Struct* FUN_140a6c090(FUN_140a6ad00_Struct* self, FUN_140a6ad00_Struct* other)
{
    self->unk10 = 0;
    FUN_141b42770(self);
    self->unk08 = other->unk08;
    self->unk09 = other->unk09;
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140a6c090

// @f4 0x140a6c0e0
namespace f4m_140a6c0e0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalInPlaceF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void FUN_141b41d70(OptionalInPlaceF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF8* FUN_140a6c0e0(OptionalInPlaceF8* optional)
{
    optional->present = false;
    FUN_141b41d70(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a6c0e0

// @f4 0x140a6c110
namespace f4m_140a6c110 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalInPlaceF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void FUN_141b41d70(OptionalInPlaceF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF8* FUN_140a6c110(OptionalInPlaceF8* optional)
{
    optional->present = false;
    FUN_141b41d70(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a6c110

// @f4 0x140a6c150
namespace f4m_140a6c150 {
// src: reasoned name. A string followed by two bytes.
struct StringWithTwoBytes {
    void* string;   // 00
    uint8_t first;  // 08
    uint8_t second; // 09
};

void FUN_141b42770(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string and
// both bytes and returns the copy.
StringWithTwoBytes* FUN_140a6c150(StringWithTwoBytes* value, const StringWithTwoBytes* other)
{
    FUN_141b42770(&value->string, &other->string);
    value->first = other->first;
    value->second = other->second;
    return value;
}
}   // namespace f4m_140a6c150

// @f4 0x140a6c1d0
namespace f4m_140a6c1d0 {
struct BSTEventSinkHUDNotificationEvent;  // BSTEventSink<HUDNotificationEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDNotificationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a6c1d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDNotificationEventPtrArray::FUN_140a6c1d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a6c1d0

// @f4 0x140a6c210
namespace f4m_140a6c210 {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a6c210();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray::FUN_140a6c210()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a6c210

// @f4 0x140a6c250
namespace f4m_140a6c250 {
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a6c250();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray::FUN_140a6c250()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a6c250

// @f4 0x140a6c290
namespace f4m_140a6c290 {
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a6c290();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray::FUN_140a6c290()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a6c290

// @f4 0x140a6c2d0
namespace f4m_140a6c2d0 {
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent;  // BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a6c2d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray::FUN_140a6c2d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a6c2d0

// @f4 0x140a6c310
namespace f4m_140a6c310 {
struct BSTEventSinkBSTValueRequestEventShowingExperienceEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a6c310();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray::FUN_140a6c310()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a6c310

// @f4 0x140a6c350
namespace f4m_140a6c350 {
struct BSTEventSinkCanDisplayNextHUDObjective;  // BSTEventSink<CanDisplayNextHUDObjective>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CanDisplayNextHUDObjective>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a6c350();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCanDisplayNextHUDObjectivePtrArray::FUN_140a6c350()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a6c350

// @f4 0x140a6c390
namespace f4m_140a6c390 {
struct BSTEventSinkHUDExperienceUpdateEvent;  // BSTEventSink<HUDExperienceUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDExperienceUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExperienceUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a6c390();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDExperienceUpdateEventPtrArray::FUN_140a6c390()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a6c390

// @f4 0x140a6c3d0
namespace f4m_140a6c3d0 {
struct BSTEventSinkHUDNotificationDisplayEvent;  // BSTEventSink<HUDNotificationDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDNotificationDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a6c3d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDNotificationDisplayEventPtrArray::FUN_140a6c3d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a6c3d0

// @f4 0x140a6c410
namespace f4m_140a6c410 {
struct BSTEventSinkHUDObjectiveDisplayEvent;  // BSTEventSink<HUDObjectiveDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a6c410();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDObjectiveDisplayEventPtrArray::FUN_140a6c410()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a6c410

// @f4 0x140a6c450
namespace f4m_140a6c450 {
struct BSTEventSinkHUDTutorialTextEvent;  // BSTEventSink<HUDTutorialTextEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDTutorialTextEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a6c450();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDTutorialTextEventPtrArray::FUN_140a6c450()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a6c450

// @f4 0x140a6c490
namespace f4m_140a6c490 {
struct BSTEventSinkShowingExperienceEvent;  // BSTEventSink<ShowingExperienceEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingExperienceEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a6c490();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingExperienceEventPtrArray::FUN_140a6c490()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a6c490

// @f4 0x140a6c4d0
namespace f4m_140a6c4d0 {
extern void FUN_140a6da70(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140a6c4d0(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_140a6da70(data);
                data += 0x70;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140a6c4d0

// @f4 0x140a6c540
namespace f4m_140a6c540 {
extern void FUN_141b427e0(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140a6c540(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_141b427e0(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140a6c540

// @f4 0x140a6c780
namespace f4m_140a6c780 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a6c780(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a6c780

// @f4 0x140a6c8a0
namespace f4m_140a6c8a0 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a6c8a0();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a6c8a0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6c8a0

// @f4 0x140a6c940
namespace f4m_140a6c940 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a6c940();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a6c940()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6c940

// @f4 0x140a6c9e0
namespace f4m_140a6c9e0 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a6c9e0();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a6c9e0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6c9e0

// @f4 0x140a6ca80
namespace f4m_140a6ca80 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a6ca80();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a6ca80()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6ca80

// @f4 0x140a6cb20
namespace f4m_140a6cb20 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a6cb20();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a6cb20()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6cb20

// @f4 0x140a6cbc0
namespace f4m_140a6cbc0 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a6cbc0();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a6cbc0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6cbc0

// @f4 0x140a6cc60
namespace f4m_140a6cc60 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a6cc60();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a6cc60()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6cc60

// @f4 0x140a6cd00
namespace f4m_140a6cd00 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a6cd00();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a6cd00()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6cd00

// @f4 0x140a6cda0
namespace f4m_140a6cda0 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a6cda0();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a6cda0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6cda0

// @f4 0x140a6ce40
namespace f4m_140a6ce40 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a6ce40();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a6ce40()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6ce40

// @f4 0x140a6cee0
namespace f4m_140a6cee0 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a6cee0();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a6cee0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6cee0

// @f4 0x140a6cf80
namespace f4m_140a6cf80 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a6cf80();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a6cf80()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6cf80
