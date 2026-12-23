// src/f4staging/f4blk_140350000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x14035b0a0
namespace f4m_14035b0a0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14035b0a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140356f30(HashMap_14035b0a0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14035aab0(HashMap_14035b0a0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14035b0a0(HashMap_14035b0a0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140356f30(map, map->entries, hash, key, value, &existed))
    {
        FUN_14035aab0(map);
    }
}
}   // namespace f4m_14035b0a0

// @f4 0x14035b240
namespace f4m_14035b240 {
struct NiPoint2;  // NiPoint2
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiPoint2, BSScrapArrayAllocator>
struct NiPoint2ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint2ArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 8  /* sizeof(NiPoint2) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 8  /* sizeof(NiPoint2) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14035b240

// @f4 0x14035b330
namespace f4m_14035b330 {
// Shifts the slots above index up by one in both 64-bit arrays.
void FUN_14035b330(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_14035b330

// @f4 0x14035b3d0
namespace f4m_14035b3d0 {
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
void FUN_14035ad00(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_14035b3d0(ObjectLists* lists, ListedObject* object)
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
            FUN_14035ad00(&active, index, 1);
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
}   // namespace f4m_14035b3d0

// @f4 0x14035b650
namespace f4m_14035b650 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_14035b650(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14035b650

// @f4 0x14035b6b0
namespace f4m_14035b6b0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_14035b6b0(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_14035b6b0

// @f4 0x14035b6f0
namespace f4m_14035b6f0 {
struct FormVTable;
struct SoulGemForm
{
    const FormVTable* formVtable;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint16_t unidentified18;
    uint8_t formType;
    uint8_t unidentified1b;
    uint32_t unidentified1c;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint64_t unidentified60;
    const FormVTable* componentVtable68;
    uint64_t unidentified70;
    const FormVTable* componentVtable78;
    uint64_t unidentified80;
    uint64_t unidentified88;
    uint64_t unidentified90;
    uint64_t unidentified98;
    uint64_t unidentifieda0;
    uint64_t unidentifieda8;
    uint64_t unidentifiedb0;
    const FormVTable* componentVtableB8;
    uint64_t unidentifiedc0;
    const FormVTable* componentVtableC8;
    uint64_t unidentifiedd0;
    const FormVTable* componentVtableD8;
    uint64_t unidentifiede0;
    const FormVTable* componentVtableE8;
    uint64_t unidentifiedf0;
    const FormVTable* componentVtableF8;
    uint64_t unidentified100;
    uint64_t unidentified108;
    const FormVTable* componentVtable110;
    uint64_t unidentified118;
    uint64_t unidentified120;
    const FormVTable* componentVtable128;
    const FormVTable* componentVtable130;
    uint64_t unidentified138;
    uint64_t unidentified140;
    const FormVTable* componentVtable148;
    uint64_t unidentified150;
    uint64_t unidentified158;
    uint64_t unidentified160;
    const SoulGemForm* linkedGem;
    uint8_t containedSoul;
    uint8_t capacity;
};

extern const FormVTable DAT_142c81a98;
extern const FormVTable DAT_142c81de8;
extern const FormVTable DAT_142c81e38;
extern const FormVTable DAT_142c81e98;
extern const FormVTable DAT_142c81ef8;
extern const FormVTable DAT_142c81f38;
extern const FormVTable DAT_142c81f78;
extern const FormVTable DAT_142c81fb8;
extern const FormVTable DAT_142c81ff8;
extern const FormVTable DAT_142c82038;
extern const FormVTable DAT_142c82080;
extern const FormVTable DAT_142c820a8;

void FUN_140344340(SoulGemForm* gem);
void FUN_140152130(SoulGemForm* gem);

SoulGemForm* FUN_14035b6f0(SoulGemForm* gem)
{
    FUN_140344340(gem);
    gem->formVtable = &DAT_142c81a98;
    gem->componentVtable68 = &DAT_142c81de8;
    gem->componentVtable78 = &DAT_142c81e38;
    gem->componentVtableB8 = &DAT_142c81e98;
    gem->componentVtableC8 = &DAT_142c81ef8;
    gem->componentVtableD8 = &DAT_142c81f38;
    gem->componentVtableE8 = &DAT_142c81f78;
    gem->componentVtableF8 = &DAT_142c81fb8;
    gem->componentVtable110 = &DAT_142c81ff8;
    gem->componentVtable128 = &DAT_142c82038;
    gem->componentVtable130 = &DAT_142c82080;
    gem->componentVtable148 = &DAT_142c820a8;
    gem->formType = 0x36;
    gem->linkedGem = 0;
    gem->containedSoul = 0;
    gem->capacity = 0;
    FUN_140152130(gem);
    return gem;
}
}   // namespace f4m_14035b6f0

// @f4 0x14035b7d0
namespace f4m_14035b7d0 {
extern void* DAT_142c81a98[];
extern void* DAT_142c81de8[];
extern void* DAT_142c81e38[];
extern void* DAT_142c81e98[];
extern void* DAT_142c81ef8[];
extern void* DAT_142c81f38[];
extern void* DAT_142c81f78[];
extern void* DAT_142c81fb8[];
extern void* DAT_142c81ff8[];
extern void* DAT_142c82038[];
extern void* DAT_142c82080[];
extern void* DAT_142c820a8[];
struct Form{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void FUN_140344640();void FUN_1403444d0();void FUN_14035b7d0();};
void Form::FUN_14035b7d0(){field0=DAT_142c81a98;field68=DAT_142c81de8;field78=DAT_142c81e38;fieldb8=DAT_142c81e98;fieldc8=DAT_142c81ef8;fieldd8=DAT_142c81f38;fielde8=DAT_142c81f78;fieldf8=DAT_142c81fb8;field110=DAT_142c81ff8;field128=DAT_142c82038;field130=DAT_142c82080;field148=DAT_142c820a8;FUN_140344640();FUN_1403444d0();}
}   // namespace f4m_14035b7d0

// @f4 0x14035b890
namespace f4m_14035b890 {
// Sets a soul gem form's data to its defaults: no linked soul gem, empty and without capacity, then the form's own
// defaults.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class TESForm
{
public:
    void FUN_140152130();                // TESForm::InitializeData
};

// src: RTTI (TESSoulGem)
class TESSoulGem : public TESForm
{
public:
    void FUN_14035b890();

    unsigned char unknown000[0x168];
    TESSoulGem* linkedSoulGem;
    int8_t currentSoul;
    int8_t soulCapacity;
};

void TESSoulGem::FUN_14035b890()
{
    linkedSoulGem = 0;
    currentSoul = 0;
    soulCapacity = 0;
    TESForm::FUN_140152130();
}
}   // namespace f4m_14035b890

// @f4 0x14035b8b0
namespace f4m_14035b8b0 {
// FUN_14035b8b0: the pointer at +0x780 of the object FUN_14006b2a0 returns.
// src: reasoned (name unknown)
struct Inner_14035b8b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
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
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    void*    value;  // 780
};

Inner_14035b8b0* FUN_14006b2a0();

void* FUN_14035b8b0()
{
    return FUN_14006b2a0()->value;
}
}   // namespace f4m_14035b8b0

// @f4 0x14035b950
namespace f4m_14035b950 {
extern uint32_t DAT_1436e78f0;
extern uint32_t DAT_1436e7920;
extern uint32_t DAT_1436e7950;
extern uint32_t DAT_1436e7980;
extern uint32_t DAT_1436e79b0;
// src: reasoned selection of a configured value by its one-based category.
uint32_t GetConfiguredCategoryValue(uint32_t category) {
  uint32_t value = 0;
  switch (category) {
  case 1:
    value = DAT_1436e78f0;
    break;
  case 2:
    value = DAT_1436e7920;
    break;
  case 3:
    value = DAT_1436e7950;
    break;
  case 4:
    value = DAT_1436e7980;
    break;
  case 5:
    value = DAT_1436e79b0;
    break;
  default:
    break;
  }
  return value;
}
}   // namespace f4m_14035b950

// @f4 0x14035b990
namespace f4m_14035b990 {
// The parsed record the chunk handler reads from.  src: reasoned name
struct Record {
    uint8_t m_pad00[0x2b8];
    uint32_t m_field2b8;  // +0x2b8
};

// The object the chunk data is stored on.  src: reasoned name
struct ChunkTarget {
    uint8_t m_pad00[0x168];
    uint64_t m_field168;  // +0x168
    uint8_t m_field170;   // +0x170
    uint8_t m_field171;   // +0x171
};

// Reads the record's chunk type.  src: traced callee
extern "C" int FUN_1401312a0(Record* record);
// Reads a chunk payload into a buffer.  src: traced callee
extern "C" void FUN_1401317f0(Record* record, void* buffer, int size);

// Handles the sound chunks of a record.  src: reasoned name
void HandleSoundChunk(ChunkTarget* self, Record* record, uint32_t chunkType)
{
    if (record == 0)
        return;

    int kind = FUN_1401312a0(record);
    if (kind != 0x36)
        return;

    switch (chunkType) {
    case 0x304d414e:  // 'NAM0'
        if (record->m_field2b8 == 8) {
            uint32_t value;
            FUN_1401317f0(record, &value, 4);
            self->m_field168 = value;
        }
        break;
    case 0x4c554f53:  // 'SOUL'
        if (record->m_field2b8 == 1)
            FUN_1401317f0(record, &self->m_field170, 1);
        break;
    case 0x50434c53:  // 'SLCP'
        if (record->m_field2b8 == 1)
            FUN_1401317f0(record, &self->m_field171, kind - 0x35);
        break;
    }
}
}   // namespace f4m_14035b990

// @f4 0x14035ba70
namespace f4m_14035ba70 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436e79d0[];
extern unsigned char DAT_1436cb140[];

void FUN_14035ba70(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x168);
    outputValue1 = value1;
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = FUN_140153690(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult1);
    const uint32_t value5 = outputValue1;
    const uint64_t callResult3 = FUN_140152c90(value5);
    const uint64_t callResult4 = FUN_142936c62(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436e79d0), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x168) = callResult4;
    return;
}
}   // namespace f4m_14035ba70

// @f4 0x14035bb10
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESSoulGem_DEFINED")
namespace f4m_14035bb10 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESSoulGem_DEFINED
#define F4_FORM_REFERENCE_TESSoulGem_DEFINED
class TESSoulGem : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_14035bb10(FormReference<TESSoulGem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESSoulGem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14035bb10
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESSoulGem_DEFINED")

// @f4 0x14035bb90
namespace f4m_14035bb90 {
class TESForm;
class TESSoulGem;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESSoulGem, 54>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(54, this);
}
}   // namespace f4m_14035bb90

// @f4 0x14035bc00
namespace f4m_14035bc00 {
class TESForm;
class TESSoulGem;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESSoulGem, 54>::~ConcreteFormFactory()
{
    FUN_140151c30(54);
    FUN_140151af0(this);
}
}   // namespace f4m_14035bc00

// @f4 0x14035bc60
namespace f4m_14035bc60 {
// src: RTTI
class TESSoulGem : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESSoulGem.
TESSoulGem* FUN_14035bc60(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESSoulGem*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14035bc60

// @f4 0x14035bd20
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14035bd20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESSoulGem;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESSoulGem, 54>* FUN_14035bd20(ConcreteFormFactory<TESSoulGem, 54>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESSoulGem, 54>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14035bd20
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14035bd90
namespace f4m_14035bd90 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c820e8[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESSoulGem; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESSoulGem(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c820e8;
    FUN_140151c30(54);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14035bd90

// @f4 0x14035be00
namespace f4m_14035be00 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14035b7d0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14035be00(void* object, uint32_t flags)
{
    FUN_14035b7d0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14035be00

// @f4 0x14035be60
namespace f4m_14035be60 {
class MemoryManager;
class TESSoulGem;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESSoulGem* FUN_14035b6f0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESSoulGem, static_cast<ENUM_FORM_ID>(54)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESSoulGem* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESSoulGem* ConcreteFormFactory<TESSoulGem, static_cast<ENUM_FORM_ID>(54)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x178;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_14035b6f0(storage);
    }
    return nullptr;
}
}   // namespace f4m_14035be60

// @f4 0x14035beb0
namespace f4m_14035beb0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESSoulGem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESSoulGemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x36);
}
}   // namespace f4m_14035beb0

// @f4 0x14035bec0
namespace f4m_14035bec0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14035bec0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14035bec0

// @f4 0x14035bed0
namespace f4m_14035bed0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESSoulGem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESSoulGemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace f4m_14035bed0

// @f4 0x14035bee0
namespace f4m_14035bee0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14035bee0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14035bee0

// @f4 0x14035bef0
namespace f4m_14035bef0 {
class TESSoulGem;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9> {
public:
    virtual unsigned FUN_14035bef0() const;
};

unsigned ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9>::FUN_14035bef0() const
{
    return 97;
}
}   // namespace f4m_14035bef0

// @f4 0x14035bf00
namespace f4m_14035bf00 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14035bf00(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14035bf00

// @f4 0x14035bf20
namespace f4m_14035bf20 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14035bf20(void **item);
};

bool HolderStub::FUN_14035bf20(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14035bf20

// @f4 0x14035bf60
namespace f4m_14035bf60 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14035bf60(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14035bf60

// @f4 0x14035bf70
namespace f4m_14035bf70 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14035bf70(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14035bf70

// @f4 0x14035bfc0
namespace f4m_14035bfc0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14035bfc0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14035bfc0
