// src/f4staging/f4blk_140cc0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x140cce060
namespace f4m_140cce060 {
extern unsigned char DAT_1437896e8[];
extern unsigned DAT_1438cce04;

namespace
{
struct ReceiverMap
{
    unsigned char pad00[0x0C];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const void* pTerminator;
    unsigned char pad20[8];
    void* pTable;
    unsigned int lastFreeEntry;
    unsigned short reserved34;
};

// src: PDB 1.10.155
struct ReceiverData
{
    ReceiverMap RangeMap;
    unsigned int handleBits;
    unsigned int reserved3C;
    uint64_t reserved40;
    float fTunedFreq;
    float fCurrFreq;
    float initialValueX;
    float initialValueY;
    float initialValueZ;
    bool bEnabled;
};

template <class T, unsigned int N>
struct StaticObjectCache;

template <>
struct StaticObjectCache<ReceiverData, 64>
{
    ReceiverData ObjectCache[64];
    unsigned char ObjectStatus[8];
    int iOverflowCount;

    StaticObjectCache();
};

// src: PC_PDB_2019 0x140cce060
StaticObjectCache<ReceiverData, 64>::StaticObjectCache()
{
    int i = 63;
    ReceiverData* receiver = ObjectCache;
    do
    {
        --i;
        receiver->RangeMap.uiSize = 0;
        receiver->RangeMap.uiFree = 0;
        receiver->RangeMap.uiLastFree = 0;
        receiver->RangeMap.pTerminator = DAT_1437896e8;
        receiver->RangeMap.pTable = nullptr;
        receiver->RangeMap.lastFreeEntry = 0xFFFFFFFF;
        receiver->RangeMap.reserved34 = 0;
        ++receiver;
        receiver[-1].handleBits = DAT_1438cce04;
        receiver[-1].reserved40 = 0;
        receiver[-1].fTunedFreq = 0.0f;
        receiver[-1].fCurrFreq = 0.0f;
        receiver[-1].initialValueX = 1.0f;
        receiver[-1].initialValueY = 1.0f;
        receiver[-1].initialValueZ = 1.0f;
        receiver[-1].bEnabled = false;
    } while (i >= 0);

    iOverflowCount = 0;
    memset(ObjectStatus, 0, sizeof(ObjectStatus));
}
}
}   // namespace f4m_140cce060

// @f4 0x140cce0f0
namespace f4m_140cce0f0 {
extern uint8_t DAT_143784f0c[];

struct RepeaterData {
    uint32_t unk00[3];
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    void* dataPtr;
    uint64_t unk20;
    uint64_t unk28;
};

struct StaticObjectCache {
    RepeaterData entries[16];
    uint8_t unk300[2];
    uint32_t count;
};

StaticObjectCache* FUN_140cce0f0(StaticObjectCache* cache)
{
    RepeaterData* entry = cache->entries;
    for (int i = 15; i >= 0; --i) {
        entry->unk0C = 0;
        entry->unk10 = 0;
        entry->unk14 = 0;
        entry->dataPtr = DAT_143784f0c;
        entry->unk28 = 0;
        ++entry;
    }
    cache->count = 0;
    memset(cache->unk300, 0, sizeof(cache->unk300));
    return cache;
}
}   // namespace f4m_140cce0f0

// @f4 0x140cce140
namespace f4m_140cce140 {
// src: PDB 1.10.155
// DAT_1437896e0: BSTScatterTable sentinel terminator
extern const void* DAT_1437896e0[];
// DAT_1438cce04: BSUntypedPointerHandle<21,5>::hNull
extern unsigned int DAT_1438cce04;

// src: PDB 1.10.155
struct ReceiverMap_t
{
    char pad0[0x0C];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const void* pTerminator;
    char pad20[8];
    void* pTable;
};

// src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int iBits;

    BSPointerHandle& operator=(unsigned int rhs)
    {
        iBits = rhs;
        return *this;
    }
};

// src: PDB 1.10.155
struct SceneChannel
{
    ReceiverMap_t ReceiverMap;
    BSPointerHandle PrimaryReceiver;
    unsigned int uiSoundID;
    float fDesiredDuration;
    bool bSoundQueued;
    char pad3D[3];
};

// src: PDB 1.10.155
struct StaticObjectCache_SceneChannel_32
{
    SceneChannel ObjectCache[32];
    unsigned char ObjectStatus[4];
    int iOverflowCount;
};

// src: PDB 1.10.155
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::SceneChannel,32>::StaticObjectCache<`anonymous namespace'::SceneChannel,32>
StaticObjectCache_SceneChannel_32* FUN_140cce140(StaticObjectCache_SceneChannel_32* self)
{
    int i = 31;
    SceneChannel* channel = self->ObjectCache;
    do {
        --i;
        channel->ReceiverMap.uiSize = 0;
        channel->ReceiverMap.uiFree = 0;
        channel->ReceiverMap.uiLastFree = 0;
        channel->ReceiverMap.pTerminator = (const void*)DAT_1437896e0;
        channel->ReceiverMap.pTable = nullptr;
        channel->PrimaryReceiver = DAT_1438cce04;
        channel->uiSoundID = 0xFFFFFFFF;
        channel->fDesiredDuration = 0.0f;
        channel->bSoundQueued = false;
        ++channel;
    } while (i >= 0);
    *(uint64_t*)self->ObjectStatus = 0;
    return self;
}
}   // namespace f4m_140cce140

// @f4 0x140cce1a0
namespace f4m_140cce1a0 {
// addr: 0x140cce1a0
// src: public symbol name, PC_PDB_2019 0x140cce1a0

extern unsigned char DAT_1437896e4;   // shared empty-string storage
extern unsigned int DAT_1438cce04;    // null handle value

// Object handle that starts out as the null handle.
struct Handle_140cce1a0
{
    unsigned int uiHandle;            // 0000

    Handle_140cce1a0() : uiHandle(DAT_1438cce04) {}
};

// String reference that starts out pointing at the empty string.
struct StringRef_140cce1a0
{
    const unsigned char* pData;       // 0000

    StringRef_140cce1a0() : pData(&DAT_1437896e4) {}
};

// Head of the free list.
struct ListHead_140cce1a0
{
    void* pFirst;                     // 0000
};

// One slot of the cache; only the members the constructor writes are named.
struct TransmitterData_140cce1a0
{
    unsigned int unk00;               // 0000
    unsigned int unk04;               // 0004
    unsigned int unk08;               // 0008
    float fX;                         // 000c
    float fY;                         // 0010
    float fZ;                         // 0014
    StringRef_140cce1a0 name;         // 0018
    unsigned int unk20;               // 0020
    unsigned int unk24;               // 0024
    void* pNext;                      // 0028
    Handle_140cce1a0 hFirst;          // 0030
    Handle_140cce1a0 hSecond;         // 0034
    unsigned int unk38;               // 0038
    unsigned short unk3c;             // 003c
    unsigned char unk3e;              // 003e
    unsigned char unk3f;              // 003f

    TransmitterData_140cce1a0() : fX(0.0f), fY(0.0f), fZ(0.0f), pNext(0), unk38(0), unk3c(0), unk3e(0)
    {
    }
};

// Fixed-size cache of 64 transmitter records.
class StaticObjectCache_140cce1a0
{
public:
    TransmitterData_140cce1a0 m_entries[64];   // 0000
    ListHead_140cce1a0 m_head;                 // 1000
    unsigned int m_uiCount;                    // 1008

    StaticObjectCache_140cce1a0();
};

// FUN_140cce1a0: builds every slot, then empties the free list.

StaticObjectCache_140cce1a0::StaticObjectCache_140cce1a0()
{
    m_uiCount = 0;
    m_head = ListHead_140cce1a0();
}
}   // namespace f4m_140cce1a0

// @f4 0x140cce210
namespace f4m_140cce210 {
void* FUN_140cce210(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140cce210

// @f4 0x140cce220
namespace f4m_140cce220 {
void* FUN_140cce220(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140cce220

// @f4 0x140cce230
namespace f4m_140cce230 {
void* FUN_140cce230(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140cce230

// @f4 0x140cce240
namespace f4m_140cce240 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140cce240(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140cce240

// @f4 0x140cce250
namespace f4m_140cce250 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* FUN_140cce250(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_140cce250

// @f4 0x140cce270
namespace f4m_140cce270 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140cce270(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140cce270

// @f4 0x140cce280
namespace f4m_140cce280 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140cce280(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140cce280

// @f4 0x140cce290
namespace f4m_140cce290 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140cce290(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140cce290

// @f4 0x140cce2a0
namespace f4m_140cce2a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140cce2a0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140cce2a0

// @f4 0x140cce2b0
namespace f4m_140cce2b0 {
// A pair of 8-byte values.
struct Pair140cce2b0 {
    uint64_t first;
    uint64_t second;

    Pair140cce2b0* FUN_140cce2b0(const Pair140cce2b0& other);
};

// Copy assignment.
Pair140cce2b0* Pair140cce2b0::FUN_140cce2b0(const Pair140cce2b0& other)
{
    first = other.first;
    second = other.second;
    return this;
}
}   // namespace f4m_140cce2b0

// @f4 0x140cce2d0
namespace f4m_140cce2d0 {
// Reasoned: a reference that starts unset.
struct FUN_140cce2d0_Ref
{
    FUN_140cce2d0_Ref() : id(0xffffffff), indexLow(0), indexHigh(0) {}
    uint32_t id;    // 0x00
    uint8_t  indexLow;  // 0x04
    uint8_t  indexHigh; // 0x05
};

// Reasoned: constructor; both references start unset.
struct FUN_140cce2d0_Pair
{
    FUN_140cce2d0_Pair();

    FUN_140cce2d0_Ref first;  // 0x00
    FUN_140cce2d0_Ref second; // 0x08
};

FUN_140cce2d0_Pair::FUN_140cce2d0_Pair()
{
}
}   // namespace f4m_140cce2d0

// @f4 0x140cce2f0
namespace f4m_140cce2f0 {
struct DispatchObject140cce2f0 { const void* dispatch; };
extern const char DAT_142d358e0[];

DispatchObject140cce2f0* FUN_140cce2f0(DispatchObject140cce2f0* self)
{
    self->dispatch = DAT_142d358e0;
    return self;
}
}   // namespace f4m_140cce2f0

// @f4 0x140cce300
namespace f4m_140cce300 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140cce300(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140cce300

// @f4 0x140cce310
namespace f4m_140cce310 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140cce310(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140cce310

// @f4 0x140cce320
namespace f4m_140cce320 {
struct DispatchObject140cce320 { const void* dispatch; };
extern const char DAT_142d35898[];

DispatchObject140cce320* FUN_140cce320(DispatchObject140cce320* self)
{
    self->dispatch = DAT_142d35898;
    return self;
}
}   // namespace f4m_140cce320

// @f4 0x140cce330
namespace f4m_140cce330 {
// A small record holding a scalar value at offset 0 and a byte flag at offset 4.
struct ValueRecord {
    float value;        // offset 0x0
    uint8_t flag;       // offset 0x4
};

// Stores the supplied scalar and flag into the record and returns the record.
// src: reasoned from the instruction sequence (12-byte leaf setter).
ValueRecord* FUN_140cce330(ValueRecord* record, float value, uint8_t flag)
{
    record->value = value;
    record->flag = flag;
    return record;
}
}   // namespace f4m_140cce330

// @f4 0x140cce340
namespace f4m_140cce340 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140cce340(char* arg0, float arg1, uint8_t arg2)
{
    *reinterpret_cast<float*>(arg0) = arg1;
    *reinterpret_cast<uint8_t*>((arg0 + 0x4)) = arg2;
    return arg0;
}
}   // namespace f4m_140cce340

// @f4 0x140cce350
namespace f4m_140cce350 {
// A pointer paired with a one-byte flag.
struct FlaggedPointer
{
	void* m_pointer;       // 00
	bool m_flag;           // 08

	FlaggedPointer* FUN_140cce350(void* a_pointer, bool a_flag);
};

// Sets both members and returns the object, as an initialiser does.
FlaggedPointer* FlaggedPointer::FUN_140cce350(void* a_pointer, bool a_flag)
{
	m_pointer = a_pointer;
	m_flag = a_flag;
	return this;
}
}   // namespace f4m_140cce350

// @f4 0x140cce360
namespace f4m_140cce360 {
struct DispatchObject140cce360 { const void* dispatch; };
extern const char DAT_142d35880[];

DispatchObject140cce360* FUN_140cce360(DispatchObject140cce360* self)
{
    self->dispatch = DAT_142d35880;
    return self;
}
}   // namespace f4m_140cce360

// @f4 0x140cce370
namespace f4m_140cce370 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// src: reasoned name -- initializes a six-component vector record with extent bounds
struct BoundsRecord {
    float    v0;      // 0x00
    float    v1;      // 0x04
    float    v2;      // 0x08
    float    v3;      // 0x0c
    float    v4;      // 0x10
    float    v5;      // 0x14
    uint64_t z18;     // 0x18
    uint64_t z20;     // 0x20
    float    extent0; // 0x28
    uint32_t z2c;     // 0x2c
    uint32_t z30;     // 0x30
    float    extent1; // 0x34
    uint32_t z38;     // 0x38
    uint32_t z3c;     // 0x3c
};

BoundsRecord* FUN_140cce370(BoundsRecord* self)
{
    self->v0 = DAT_145c08da0;
    self->v1 = DAT_145c08da4;
    self->v2 = DAT_145c08da8;
    self->v3 = DAT_145c08da0;
    self->v4 = DAT_145c08da4;
    float& rf = self->v5;
    float t = DAT_145c08da8;
    self->z18 = 0;
    rf = t;
    self->z20 = 0;
    self->extent0 = 3.4028234663852886e+38f;
    self->z2c = 0;
    self->z30 = 0;
    self->extent1 = 3.4028234663852886e+38f;
    self->z38 = 0;
    self->z3c = 0;
    return self;
}
}   // namespace f4m_140cce370

// @f4 0x140cce3f0
namespace f4m_140cce3f0 {
extern uint8_t DAT_1437896e8;
extern uint32_t DAT_1438cce04;

// An object of at least 0x5d bytes; only the fields its constructor sets are named.
struct Record {
    // A link to another object with its index and flags.
    struct Link {
        Link() : target(0), index(-1), flags(0) {}

        uint64_t target;
        int32_t index;
        uint16_t flags;
    };

    // The two ends of a list.
    struct List {
        List() : head(0), tail(0) {}

        uint64_t head;
        uint64_t tail;
    };

    Record();

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t first;
    uint32_t second;
    uint32_t third;
    void* table;
    uint64_t unknown20;
    Link link;
    uint32_t stamp;
    List list;
    float scaleX;
    float scaleY;
    float scaleZ;
    bool dirty;
};

// Sets every field to its default: no link, an empty list and a scale of one.
Record::Record() :
    first(0),
    second(0),
    third(0),
    table(&DAT_1437896e8),
    stamp(DAT_1438cce04),
    scaleX(1.0f),
    scaleY(1.0f),
    scaleZ(1.0f),
    dirty(false)
{
}
}   // namespace f4m_140cce3f0

// @f4 0x140cce440
namespace f4m_140cce440 {
extern char DAT_143784f0c;

void* FUN_140cce440(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&DAT_143784f0c;
    *(uint64_t*)((uint8_t*)rcx + 0x28) = 0;
    return rcx;
}
}   // namespace f4m_140cce440

// @f4 0x140cce460
namespace f4m_140cce460 {
extern "C" uint8_t DAT_1437896e0[];
extern "C" int DAT_1438cce04;

#pragma pack(push, 1)
struct Self
{
    uint8_t  m_auGap00[0x0c];
    uint64_t m_uField0c;   // 0x0c
    uint32_t m_uField14;   // 0x14
    void*    m_pField18;   // 0x18
    uint8_t  m_auGap20[8];
    uint64_t m_uField28;   // 0x28
    uint32_t m_uField30;   // 0x30
    uint32_t m_uField34;   // 0x34
    uint32_t m_uField38;   // 0x38
    uint8_t  m_uField3c;   // 0x3c
};
#pragma pack(pop)

Self* FUN_140cce460(Self* self)
{
    self->m_pField18 = DAT_1437896e0;
    self->m_uField0c = 0;
    self->m_uField14 = 0;
    self->m_uField28 = 0;
    self->m_uField30 = DAT_1438cce04;
    uint32_t* slot = &self->m_uField34;
    *slot = 0xffffffff;
    self->m_uField38 = 0;
    self->m_uField3c = 0;
    return self;
}
}   // namespace f4m_140cce460

// @f4 0x140cce4a0
namespace f4m_140cce4a0 {
extern uint8_t  DAT_1437896e4[];
extern uint32_t DAT_1438cce04;

#pragma pack(push, 4)
struct Object_140cce4a0
{
    Object_140cce4a0* FUN_140cce4a0(); // constructor

    uint8_t  unk00[0xc];
    uint64_t unk0C; // 0x0c
    uint32_t unk14; // 0x14
    void*    unk18; // 0x18
    uint8_t  unk20[8];
    uint64_t unk28; // 0x28
    uint32_t unk30; // 0x30
    uint32_t unk34; // 0x34
    struct
    {
        void Clear() { a = 0; b = 0; c = 0; }
        uint32_t a; // 0x38
        uint16_t b; // 0x3c
        uint8_t  c; // 0x3e
    } unk38;
};
#pragma pack(pop)

Object_140cce4a0* Object_140cce4a0::FUN_140cce4a0()
{
    unk18 = DAT_1437896e4;
    unk0C = 0;
    unk14 = 0;
    unk28 = 0;
    unk30 = DAT_1438cce04;
    unk34 = DAT_1438cce04;
    unk38.Clear();
    return this;
}
}   // namespace f4m_140cce4a0

// @f4 0x140cce4e0
namespace f4m_140cce4e0 {
struct DispatchObject140cce4e0 { const void* dispatch; };
extern const char DAT_142d358c8[];

DispatchObject140cce4e0* FUN_140cce4e0(DispatchObject140cce4e0* self)
{
    self->dispatch = DAT_142d358c8;
    return self;
}
}   // namespace f4m_140cce4e0

// @f4 0x140cce4f0
namespace f4m_140cce4f0 {
// Does nothing (an empty override or callback).
void FUN_140cce4f0()
{
}
}   // namespace f4m_140cce4f0

// @f4 0x140cce500
namespace f4m_140cce500 {
// Does nothing (an empty override or callback).
void FUN_140cce500()
{
}
}   // namespace f4m_140cce500

// @f4 0x140cce510
namespace f4m_140cce510 {
// Does nothing (an empty override or callback).
void FUN_140cce510()
{
}
}   // namespace f4m_140cce510

// @f4 0x140cce520
namespace f4m_140cce520 {
// Does nothing (an empty override or callback).
void FUN_140cce520()
{
}
}   // namespace f4m_140cce520

// @f4 0x140cce530
namespace f4m_140cce530 {
// Does nothing (an empty override or callback).
void FUN_140cce530()
{
}
}   // namespace f4m_140cce530

// @f4 0x140cce540
namespace f4m_140cce540 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140cce540();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140cce540()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140cce540

// @f4 0x140cce570
namespace f4m_140cce570 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140cce570();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140cce570()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140cce570

// @f4 0x140cce5a0
namespace f4m_140cce5a0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140cce5a0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140cce5a0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140cce5a0

// @f4 0x140cce5d0
namespace f4m_140cce5d0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140cce5d0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140cce5d0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140cce5d0

// @f4 0x140cce600
namespace f4m_140cce600 {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140cce600();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::FUN_140cce600()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140cce600

// @f4 0x140cce640
namespace f4m_140cce640 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140cce640();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::FUN_140cce640()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140cce640

// @f4 0x140cce680
namespace f4m_140cce680 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140cce680();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::FUN_140cce680()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140cce680

// @f4 0x140cce7e0
namespace f4m_140cce7e0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140cce7e0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140cce7e0

// @f4 0x140cce880
namespace f4m_140cce880 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140cce880(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140cce880

// @f4 0x140cce920
namespace f4m_140cce920 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140cce920(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140cce920

// @f4 0x140cceb10
namespace f4m_140cceb10 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140cd27c0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140cceb10(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140cd27c0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140cceb10

// @f4 0x140ccebd0
namespace f4m_140ccebd0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_140cd27d0(void* key, void* val);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140ccebd0(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                FUN_140cd27d0(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_140ccebd0

// @f4 0x140ccec90
namespace f4m_140ccec90 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_140cd27e0(uint32_t* key, uint64_t* value);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b0f450(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void FUN_140ccec90(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                FUN_140cd27e0(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140ccec90

// @f4 0x140cced60
namespace f4m_140cced60 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_140cd27f0(uint32_t* key, uint64_t* value);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b0f450(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void FUN_140cced60(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                FUN_140cd27f0(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140cced60

// @f4 0x140ccee30
namespace f4m_140ccee30 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_140cd2800(uint32_t* key, uint64_t* value);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b0f450(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void FUN_140ccee30(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                FUN_140cd2800(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140ccee30

// @f4 0x140ccef00
namespace f4m_140ccef00 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}

struct EntryValue
{
    void* resource;
};

struct Entry
{
    uint32_t key;
    EntryValue value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void FUN_140cd2810(const uint32_t* key, EntryValue* value);

void FUN_140ccef00(ScatterTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                const uint32_t key = entry->key;
                FUN_140cd2810(&key, &entry->value);
                entry->next = 0;
            }
        }
        FreeAllocation(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->freeSlotHint = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->freeSlotHint = 0;
    }
}
}   // namespace f4m_140ccef00

// @f4 0x140ccefd0
namespace f4m_140ccefd0 {
// One chained hash-table slot.
struct HashEntry_140ccefd0 {
	uint32_t key;               // 00
	uint32_t value[5];          // 04
	HashEntry_140ccefd0* next;  // 18
};

// The table: bucket array at 0x20.
struct HashTable_140ccefd0 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_140ccefd0* buckets; // 20
};

struct OwnedObject;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_140cd2820(uint32_t* key, uint32_t* value);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table and frees its bucket array.
void FUN_140ccefd0(HashTable_140ccefd0* table)
{
	HashEntry_140ccefd0* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t key = entry->key;
				FUN_140cd2820(&key, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		entry = table->buckets;
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
		table->count = 0;
		table->limit = 0;
		table->buckets = 0;
		table->unk0C = 0;
	} else {
		table->count = 0;
		table->limit = 0;
		table->unk0C = 0;
	}
}
}   // namespace f4m_140ccefd0
