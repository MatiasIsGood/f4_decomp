// src/f4staging/f4blk_140360000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1403650e0
namespace f4m_1403650e0 {
void FUN_1403684f0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_1403650e0(void* apArg1)
{
    FUN_1403684f0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_1403650e0

// @f4 0x140365160
namespace f4m_140365160 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x880];
    unsigned char m880;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x698];
    unsigned char m728;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern __int64 DAT_1458e3f80;
extern unsigned char DAT_142c82550[];
void FUN_140361000(void*, void*);
void FUN_140368ac0(void*);
void FUN_14036a400(void*);
void FUN_141b41e60(void*);
void FUN_141b6d1a0(Object*);
void FUN_141b7dbe0(void*);

void FUN_140365160(Object* apArg1)
{
    apArg1->m0 = DAT_142c82550;
    FUN_14036a400(&apArg1->m100);
    Object3* sub2 = (Object3*)&apArg1->m100;
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x80;
        do
        {
            Object2* sub = (Object2*)sub2;
            FUN_140361000(&sub->m880, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    DAT_1458e3f80 = cur;
    int cur3 = (int)cur + 1;
    Object4* cur2 = (Object4*)&sub2->m728;
    do
    {
        --cur2;
        FUN_141b41e60(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    FUN_140368ac0(&sub2->m80);
    FUN_141b7dbe0(sub2->m88);
    FUN_141b6d1a0(apArg1);
}
}   // namespace f4m_140365160

// @f4 0x140365220
namespace f4m_140365220 {
// The derived entry-database vtable.  src: RTTI
extern "C" uint8_t DAT_142c82358[];
// The process-wide entry-database pointer cleared on teardown.  src: reasoned name
extern "C" uint64_t DAT_1458d08a8;

// Releases the payload's member object at +0.  src: traced callee
extern "C" void FUN_14036a4b0(void* object);
// Flushes one of the payload's four streams.  src: traced callee
extern "C" void FUN_140360f10(void* stream, void** cursor);
// Releases the payload's string table.  src: traced callee
extern "C" void FUN_140365310(void* object);
// Sets the base entry-database vtable (the base destructor).  src: traced callee
extern "C" void FUN_141b6d1a0(void* object);

// The entry-database payload at +0x100 of the store.
// src: reasoned name
struct EntryDBPayload
{
    uint8_t m_kMember00[0x90600];  // 0x00000
    uint8_t m_kStreams[1];         // 0x90600
};

// The combined-cell-geometry store.  src: RTTI (class key
// ??_7?$EntryDB@UDBTraits@BGSCombinedCellGeometryDB@@@BSResource@@6B@)
struct CombinedEntryDB
{
    void* m_pVtable;             // 0x0000
    uint8_t m_auGap0008[0xF8];   // 0x0008
    EntryDBPayload m_kPayload;   // 0x0100
};

// src: reasoned name — releases the store's streams, member and string table.
void FUN_140365220(CombinedEntryDB* self)
{
    self->m_pVtable = DAT_142c82358;

    EntryDBPayload* base = &self->m_kPayload;

    FUN_14036a4b0(base->m_kMember00);

    {
        void* cursor = base;
        for (uint32_t i = 0; i < 4; ++i)
            FUN_140360f10(base->m_kStreams, &cursor);
    }

    DAT_1458d08a8 = 0;

    FUN_140365310(base);

    return FUN_141b6d1a0(self);
}
}   // namespace f4m_140365220

// @f4 0x1403652b0
namespace f4m_1403652b0 {
// Releases the two 16-byte entries at +0x708 (last first), then the member at +0x80 and the pointer at +0x88.

struct Entry16
{
	void FUN_141b41e60();

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

struct Member80
{
	void FUN_140368ac0();

	uint64_t unk00;  // 00
};

void FUN_141b7dbe0(void* a_ptr);

struct Object1403652b0
{
	void FUN_1403652b0();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	Member80 unk80;     // 080
	void* unk88;        // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t unk300;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t unk390;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t unk400;  // 400
	uint64_t unk408;  // 408
	uint64_t unk410;  // 410
	uint64_t unk418;  // 418
	uint64_t unk420;  // 420
	uint64_t unk428;  // 428
	uint64_t unk430;  // 430
	uint64_t unk438;  // 438
	uint64_t unk440;  // 440
	uint64_t unk448;  // 448
	uint64_t unk450;  // 450
	uint64_t unk458;  // 458
	uint64_t unk460;  // 460
	uint64_t unk468;  // 468
	uint64_t unk470;  // 470
	uint64_t unk478;  // 478
	uint64_t unk480;  // 480
	uint64_t unk488;  // 488
	uint64_t unk490;  // 490
	uint64_t unk498;  // 498
	uint64_t unk4A0;  // 4A0
	uint64_t unk4A8;  // 4A8
	uint64_t unk4B0;  // 4B0
	uint64_t unk4B8;  // 4B8
	uint64_t unk4C0;  // 4C0
	uint64_t unk4C8;  // 4C8
	uint64_t unk4D0;  // 4D0
	uint64_t unk4D8;  // 4D8
	uint64_t unk4E0;  // 4E0
	uint64_t unk4E8;  // 4E8
	uint64_t unk4F0;  // 4F0
	uint64_t unk4F8;  // 4F8
	uint64_t unk500;  // 500
	uint64_t unk508;  // 508
	uint64_t unk510;  // 510
	uint64_t unk518;  // 518
	uint64_t unk520;  // 520
	uint64_t unk528;  // 528
	uint64_t unk530;  // 530
	uint64_t unk538;  // 538
	uint64_t unk540;  // 540
	uint64_t unk548;  // 548
	uint64_t unk550;  // 550
	uint64_t unk558;  // 558
	uint64_t unk560;  // 560
	uint64_t unk568;  // 568
	uint64_t unk570;  // 570
	uint64_t unk578;  // 578
	uint64_t unk580;  // 580
	uint64_t unk588;  // 588
	uint64_t unk590;  // 590
	uint64_t unk598;  // 598
	uint64_t unk5A0;  // 5A0
	uint64_t unk5A8;  // 5A8
	uint64_t unk5B0;  // 5B0
	uint64_t unk5B8;  // 5B8
	uint64_t unk5C0;  // 5C0
	uint64_t unk5C8;  // 5C8
	uint64_t unk5D0;  // 5D0
	uint64_t unk5D8;  // 5D8
	uint64_t unk5E0;  // 5E0
	uint64_t unk5E8;  // 5E8
	uint64_t unk5F0;  // 5F0
	uint64_t unk5F8;  // 5F8
	uint64_t unk600;  // 600
	uint64_t unk608;  // 608
	uint64_t unk610;  // 610
	uint64_t unk618;  // 618
	uint64_t unk620;  // 620
	uint64_t unk628;  // 628
	uint64_t unk630;  // 630
	uint64_t unk638;  // 638
	uint64_t unk640;  // 640
	uint64_t unk648;  // 648
	uint64_t unk650;  // 650
	uint64_t unk658;  // 658
	uint64_t unk660;  // 660
	uint64_t unk668;  // 668
	uint64_t unk670;  // 670
	uint64_t unk678;  // 678
	uint64_t unk680;  // 680
	uint64_t unk688;  // 688
	uint64_t unk690;  // 690
	uint64_t unk698;  // 698
	uint64_t unk6A0;  // 6A0
	uint64_t unk6A8;  // 6A8
	uint64_t unk6B0;  // 6B0
	uint64_t unk6B8;  // 6B8
	uint64_t unk6C0;  // 6C0
	uint64_t unk6C8;  // 6C8
	uint64_t unk6D0;  // 6D0
	uint64_t unk6D8;  // 6D8
	uint64_t unk6E0;  // 6E0
	uint64_t unk6E8;  // 6E8
	uint64_t unk6F0;  // 6F0
	uint64_t unk6F8;  // 6F8
	uint64_t unk700;  // 700
	Entry16 unk708[2];  // 708
};

void Object1403652b0::FUN_1403652b0()
{
	int32_t i = 1;
	Entry16* entry = unk708 + 2;
	for (; i >= 0; --i) {
		--entry;
		entry->FUN_141b41e60();
	}
	unk80.FUN_140368ac0();
	FUN_141b7dbe0(unk88);
}
}   // namespace f4m_1403652b0

// @f4 0x140365310
namespace f4m_140365310 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void FUN_140368b80(void* member) throw();
void FUN_141b7dbe0(void* value) throw();

class RefCounted_140365310
{
public:
    virtual ~RefCounted_140365310() throw();
    char pad08[0x28];
    volatile long refCount;     // 0x30
};

struct Ref_140365310
{
    ~Ref_140365310() throw()
    {
        RefCounted_140365310* p = ptr;
        if (p && AtomicDecrement(&p->refCount) == 0)
            delete p;
    }

    RefCounted_140365310* ptr;
};

struct Slot_140365310
{
    Ref_140365310 ref;              // 0x00
    BSFixedString name;             // 0x08
    char pad10[0x10];
};

class Cache_140365310
{
public:
    ~Cache_140365310() throw();

    char pad00[0x80];
    char member80[8];               // 0x80
    void* value88;                  // 0x88
    char pad90[0x70510 - 0x90];
    char slotStorage[sizeof(Slot_140365310) * 0x1000];   // 0x70510
};

Cache_140365310::~Cache_140365310() throw()
{
    int i = 0xfff;
    Slot_140365310* slot = (Slot_140365310*)slotStorage + 0x1000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~Slot_140365310();
    }
    FUN_140368b80(member80);
    FUN_141b7dbe0(value88);
}
}   // namespace f4m_140365310

// @f4 0x140365400
namespace f4m_140365400 {
struct RefObject {
    virtual void Destroy(unsigned flags);
    char pad8[0x28];
    volatile long refCount;
};

struct Slot {
    RefObject* object;
    char pad[0x10];
};

struct SlotTable {
    char header[0x10];
    Slot slots[0x400];
};

void FUN_140365400(SlotTable* self) {
    int i = 0x3ff;
    Slot* slot = self->slots + 0x400;
    for (; i >= 0; i--) {
        --slot;
        RefObject* object = slot->object;
        if (object) {
            long count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                object->Destroy(1);
        }
    }
}
}   // namespace f4m_140365400

// @f4 0x140365450
namespace f4m_140365450 {
// Destructor of a table of 0x2000 entries (class name unknown). Each entry holds a Gamebryo NiPointer and a
// counted pointer to an object with its own reference count at +0x30 (deleted through its virtual destructor).

// src: Gamebryo (NiRefObject)
class NiRefObject140365450
{
public:
    virtual ~NiRefObject140365450();
    virtual void DeleteThis();

    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class CountedObject140365450
{
public:
    virtual ~CountedObject140365450();

    char unk08[0x30 - 0x08];
    volatile long refCount;   // 30
};

// src: Gamebryo (NiPointer<T>)
template <class T>
class NiPointer140365450
{
public:
    ~NiPointer140365450() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

template <class T>
class CountedPtr140365450
{
public:
    ~CountedPtr140365450() throw()
    {
        T* p = object;
        if (p) {
            uint32_t n = _InterlockedDecrement(&p->refCount);
            if (n == 0)
                delete p;
        }
    }

    T* object;
};

struct Entry140365450
{
    NiPointer140365450<NiRefObject140365450> node;      // 00
    CountedPtr140365450<CountedObject140365450> data;   // 08
};

struct Table140365450
{
    void FUN_140365450();

    char entries[0x2000 * sizeof(Entry140365450)];
};

// addr: 0x140365450
// src: reasoned; Gamebryo-style reference-counted table, inferred from the access pattern
// The entries live in raw storage and are destroyed explicitly, last first.
void Table140365450::FUN_140365450()
{
    Entry140365450* entry = (Entry140365450*)entries + 0x2000;
    for (int i = 0x1fff; i >= 0; --i) {
        --entry;
        entry->~Entry140365450();
    }
}
}   // namespace f4m_140365450

// @f4 0x1403654d0
namespace f4m_1403654d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void FUN_140368ac0(NiAVObject* object);
void FUN_141b7dbe0(void* unk8);

void FUN_1403654d0(NiAVObject* object)
{
    FUN_140368ac0(object);
    FUN_141b7dbe0(object->unk8);
}
}   // namespace f4m_1403654d0

// @f4 0x1403654f0
namespace f4m_1403654f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void FUN_140368b80(NiAVObject* object);
void FUN_141b7dbe0(void* unk8);

void FUN_1403654f0(NiAVObject* object)
{
    FUN_140368b80(object);
    FUN_141b7dbe0(object->unk8);
}
}   // namespace f4m_1403654f0

// @f4 0x140365510
namespace f4m_140365510 {
// src: PC_PDB_2019 0x140365510

struct Item;
struct RingSlot { char unknown000[0x18]; };
struct RingOwner {
    char unknown000[0x980];
    RingSlot slots[0x80];
    volatile uint32_t index;
};
struct ItemHolder { Item* item; };

extern RingOwner* DAT_1458e3f80;
bool FUN_141b6e100(Item* item);
void FUN_1400f0440(RingSlot* slot, Item* item);

void FUN_140365510(ItemHolder* holder) {
    Item* item = holder->item;
    if (item) {
        RingOwner* owner = DAT_1458e3f80;
        if (FUN_141b6e100(item)) {
            uint32_t idx = owner->index + 0x7f;
            idx &= 0x7f;
            FUN_1400f0440(&owner->slots[idx], item);
        }
    }
}
}   // namespace f4m_140365510

// @f4 0x140365570
namespace f4m_140365570 {
struct EntryNode_140365570 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_140365570* apEntry);
extern "C" void FUN_140005320(void* apQueue, EntryNode_140365570* apEntry);

struct QueueSlot_140365570 {
    EntryNode_140365570* pHead;
    EntryNode_140365570** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_140365570* apEntry) {
        FUN_140005320(this, apEntry);
    }
};

struct BucketQueue_140365570 {
    QueueSlot_140365570 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_140365570* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_140365570 {
    uint64_t aHeader[1248];
    BucketQueue_140365570 ReleaseQueue;
};

extern "C" EntryDBMgr_140365570* DAT_145975e20;

struct RHandle_140365570 {
    EntryNode_140365570* pEntry;
    ~RHandle_140365570();
};

// src: PC_PDB_2019 0x140365570
RHandle_140365570::~RHandle_140365570() {
    EntryNode_140365570* entry = pEntry;
    if (entry) {
        EntryDBMgr_140365570* db = DAT_145975e20;
        if (FUN_141b6e100(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_140365570

// @f4 0x1403655d0
namespace f4m_1403655d0 {
extern "C" void FUN_141b41e60(void* self);

extern "C" void FUN_1403655d0(void* self)
{
    int32_t count = 1;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x628;
    do {
        p -= 0x10;
        FUN_141b41e60(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_1403655d0

// @f4 0x140365680
namespace f4m_140365680 {
struct Object;

struct Member14_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0xc];
	Member14_Object k14;
};

extern unsigned __int64 DAT_1458e3f88;
extern void* DAT_142c825c0[];
extern void* DAT_142c57290[];
void FUN_141b59da0(void*);

void FUN_140365680(Object* apThis)
{
	apThis->pVtable = DAT_142c825c0;
	FUN_141b59da0(&apThis->k14);
	DAT_1458e3f88 = 0;
	apThis->pVtable = DAT_142c57290;
}
}   // namespace f4m_140365680

// @f4 0x140365700
namespace f4m_140365700 {
// addr: 0x140365700
// src: reasoned name

// src: reasoned name
struct Item_140365700 {
    char unknown000[1];
};

// One slot of the deferred ring.  src: reasoned name
struct RingSlot_140365700 {
    char unknown000[0x18];
};

// A manager with a ring of 4 deferred slots and the current slot index.  src: reasoned name
struct RingOwner_140365700 {
    char unknown000[0x90700];
    RingSlot_140365700 slots[4];
    volatile uint32_t index;
};

// src: reasoned name
struct Part_140365700 {
    char unknown000[1];
};

// An object holding an item, then a part at +0x8.  src: reasoned name
struct ItemHolder_140365700 {
    Item_140365700* item;
    Part_140365700 part;

    void FUN_140365700();
};

extern RingOwner_140365700* DAT_1458d08a8;
void FUN_141b41e60(Part_140365700* part);
bool FUN_141b6e100(Item_140365700* item);
void FUN_1400f04e0(RingSlot_140365700* slot, Item_140365700* item);

// Tears the part down, then queues the item into the previous ring slot when requested.
void ItemHolder_140365700::FUN_140365700()
{
    FUN_141b41e60(&part);
    Item_140365700* held = item;
    if (held) {
        RingOwner_140365700* owner = DAT_1458d08a8;
        if (FUN_141b6e100(held)) {
            uint32_t prev = owner->index + 3;
            FUN_1400f04e0(&owner->slots[prev & 3], held);
        }
    }
}
}   // namespace f4m_140365700

// @f4 0x1403659e0
namespace f4m_1403659e0 {
// Does nothing (an empty override or callback).
void FUN_1403659e0()
{
}
}   // namespace f4m_1403659e0

// @f4 0x1403659f0
namespace f4m_1403659f0 {
void FUN_141b159c0();

void FUN_1403659f0(void)
{
    FUN_141b159c0();
    return;
}
}   // namespace f4m_1403659f0

// @f4 0x140365a00
namespace f4m_140365a00 {
// Win32 critical section (RTL_CRITICAL_SECTION, 0x28 bytes).
struct CriticalSection
{
    void* debugInfo;
    long lockCount;
    long recursionCount;
    void* owningThread;
    void* lockSemaphore;
    uint64_t spinCount;
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CriticalSection* section);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct BGSCombinedCellGeometryDB
{
    struct ModelDB
    {
        struct DBTraits
        {
            struct StorageType;
        };
    };
};

// Queue of messages of one type.
template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue() {}
};

typedef BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType StorageType;

// Fixed-size message queue with its own events and lock.
class StorageMessageQueue : public BSTMessageQueue<StorageType>
{
public:
    void FUN_140365a00();

    uint8_t storage[0x60478];
    void* pending;          // 0x60480
    uint8_t pad60488[0x78];
    void* events[4];        // 0x60500
    CriticalSection lock;   // 0x60520
};

// Destructor: releases the lock and the four event handles, then tears down to the queue base.
void StorageMessageQueue::FUN_140365a00()
{
    DeleteCriticalSection(&lock);
    CloseHandle(events[3]);
    CloseHandle(events[2]);
    CloseHandle(events[1]);
    CloseHandle(events[0]);
    pending = 0;
    this->BSTMessageQueue<StorageType>::~BSTMessageQueue();
}
}   // namespace f4m_140365a00

// @f4 0x140365a70
namespace f4m_140365a70 {
typedef void* Handle;

struct CriticalSection
{
    void* debugInfo;
    int32_t lockCount;
    int32_t recursionCount;
    Handle owningThread;
    Handle lockSemaphore;
    size_t spinCount;
};

extern "C" __declspec(dllimport) int ReleaseSemaphore(Handle semaphore, long releaseCount, long* previousCount);
extern "C" __declspec(dllimport) void Sleep(unsigned long milliseconds);

struct BSThreadState
{
    void* vtable;
    CriticalSection handleLock;
    Handle threadHandle;
    uint32_t threadId;
    uint32_t affinityMask;
    const char* name;
    bool running;
};

struct GeometryMessageQueue
{
    void* vtable;
    unsigned char messageStorage[0x604f8];
    Handle messageSemaphore;
    Handle writeEvent;
    Handle idleEvent;
    Handle stopEvent;
    CriticalSection queueLock;
};

struct CombinedCellGeometryWorker
{
    void* vtable;
    BSThreadState thread;
    uint8_t threadNameStorage[0x28];
    GeometryMessageQueue queue;
    volatile uint32_t running;
    uint32_t pendingCount;
    uint32_t wakeCount;
    bool acceptingMessages;
    volatile bool stopping;
};

extern CombinedCellGeometryWorker* DAT_1458e3f90;

void FUN_140365a00(GeometryMessageQueue* queue);
void FUN_141b159c0(BSThreadState* thread);

void FUN_140365a70(CombinedCellGeometryWorker* worker)
{
    worker->stopping = true;
    ReleaseSemaphore(worker->queue.messageSemaphore, 1, 0);
    uint32_t yieldCount = 0;
    while (worker->running)
    {
        if (yieldCount < 10000)
        {
            ++yieldCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    FUN_140365a00(&worker->queue);
    FUN_141b159c0(&worker->thread);
    DAT_1458e3f90 = 0;
}
}   // namespace f4m_140365a70

// @f4 0x140365b00
namespace f4m_140365b00 {
// src: reasoned name. Reference-counted object with a virtual destructor first in its
// vtable and an interlocked reference count right after the vtable pointer.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

    volatile long refCount;  // 08
};

// src: reasoned name. Intrusive smart pointer holding a RefCountedObject.
class RefCountedObjectPtr
{
public:
    RefCountedObjectPtr& operator=(RefCountedObject* object);

    RefCountedObject* ptr;  // 00
};

RefCountedObjectPtr& RefCountedObjectPtr::operator=(RefCountedObject* object)
{
    RefCountedObject* old = ptr;
    if (object != old)
    {
        if (object)
            object->IncRef();
        ptr = object;
        if (old)
            old->DecRef();
    }
    return *this;
}
}   // namespace f4m_140365b00

// @f4 0x140365b40
namespace f4m_140365b40 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140365b40(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140365b40

// @f4 0x140365b80
namespace f4m_140365b80 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_140365b80(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140365b80

// @f4 0x140365bc0
namespace f4m_140365bc0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_140365bc0(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140365bc0

// @f4 0x140365c10
namespace f4m_140365c10 {
struct Item;

// One 0x18-byte ring entry.  src: reasoned name
struct RingSlot {
    char unknown000[0x18];
};

// A manager holding a ring of 128 entries and its write index.  src: reasoned name
struct RingOwner {
    char unknown000[0x980];
    RingSlot slots[0x80];
    volatile uint32_t index;
};

extern RingOwner* DAT_1458e3f80;
bool FUN_141b6e100(Item* item);
void FUN_1400f0440(RingSlot* slot, Item* item);

// A pointer that hands its old item to the ring when replaced.  src: reasoned name
struct ItemPtr {
    Item* item;

    ItemPtr& FUN_140365c10(Item* other);
};

// Replaces the item, recording the old one in the most recent ring entry.
ItemPtr& ItemPtr::FUN_140365c10(Item* other)
{
    Item* old = item;
    if (other != old) {
        item = other;
        if (old) {
            RingOwner* owner = DAT_1458e3f80;
            if (FUN_141b6e100(old)) {
                uint32_t idx = owner->index + 0x7f;
                idx &= 0x7f;
                FUN_1400f0440(&owner->slots[idx], old);
            }
        }
    }
    return *this;
}
}   // namespace f4m_140365c10

// @f4 0x140365c90
namespace f4m_140365c90 {
// src: PC_PDB_2019 0x140365c90

namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits { struct StorageType {}; }; } }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[36960];
    EntryBucketQueue<EntryType, 4> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* DAT_1458d08a8;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>,
    EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>
>& RHandleType<
    Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>,
    EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>
>::operator=(Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* db = DAT_1458d08a8;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_140365c90

// @f4 0x140365d10
namespace f4m_140365d10 {
void FUN_141b41ed0(void*, void*);

void* FUN_140365d10(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    FUN_141b41ed0(ptr1, ptr2);
    return apArg1;
}
}   // namespace f4m_140365d10

// @f4 0x140365dd0
namespace f4m_140365dd0 {
struct Cls_140365dd0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct RefCounted_140365dd0 {
    virtual void FUN_140365dd0_vt0(uint32_t flags);
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" Cls_140365dd0* FUN_140365dd0(Cls_140365dd0* self, Cls_140365dd0* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    void* oldPtr = self->unk10;
    void* newPtr = src->unk10;
    if (oldPtr != newPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&static_cast<RefCounted_140365dd0*>(newPtr)->refCount);
        }
        self->unk10 = newPtr;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&static_cast<RefCounted_140365dd0*>(oldPtr)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(oldPtr);
                reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0])(oldPtr, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_140365dd0
