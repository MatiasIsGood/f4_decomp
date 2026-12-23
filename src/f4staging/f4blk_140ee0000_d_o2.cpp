// src/f4staging/f4blk_140ee0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140eed0f0
namespace f4m_140eed0f0 {
extern "C" void FUN_140f63f90(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct FUN_140deed30_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void FUN_140eed0f0(FUN_140deed30_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    FUN_140f63f90(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace f4m_140eed0f0

// @f4 0x140eed140
namespace f4m_140eed140 {
extern "C" void FUN_140f63620(void* self, void* out, uint8_t flag, void* arg, void* stackArg);

extern "C" void FUN_140eed140(void* self, uint8_t flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    float result;
    FUN_140f63620(p + 0x20, p + 0x10, flag, *reinterpret_cast<void**>(p + 0x40), &result);
    result = result;
    uint32_t bits = *reinterpret_cast<uint32_t*>(&result);
    *reinterpret_cast<uint32_t*>(p + 0x18) = bits;
}
}   // namespace f4m_140eed140

// @f4 0x140eed190
namespace f4m_140eed190 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void FUN_140f63bb0(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void FUN_140eed190(Object* object, uint8_t flag)
{
    float result;
    FUN_140f63bb0(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace f4m_140eed190

// @f4 0x140eed1e0
namespace f4m_140eed1e0 {
class Actor;
class BSFixedString;

template <class A, class T> class PlayerControllerYRawChannel
{
public:
    void operator()(BSFixedString& name, bool flag, A& actor, T& value);
    A* actor;
};

// A float value copied as a whole.
struct Value_140eed1e0
{
    float f;
};

struct Object_140eed1e0
{
    void FUN_140eed1e0(bool flag);

    uint8_t                                    unk00[0x10];
    uint8_t                                    name[8];  // 0x10
    Value_140eed1e0                            value;    // 0x18
    uint8_t                                    unk1C[4];
    PlayerControllerYRawChannel<Actor, float>  channel;  // 0x20
};

void Object_140eed1e0::FUN_140eed1e0(bool flag)
{
    float v;
    channel(*(BSFixedString*)name, flag, *channel.actor, v);
    Value_140eed1e0 result;
    result.f = v;
    value = result;
}
}   // namespace f4m_140eed1e0

// @f4 0x140eed230
namespace f4m_140eed230 {
extern "C" void FUN_140f63620(void* self, void* out, uint8_t flag, void* arg, void* stackArg);

extern "C" void FUN_140eed230(void* self, uint8_t flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    float result;
    FUN_140f63620(p + 0x20, p + 0x10, flag, *reinterpret_cast<void**>(p + 0x40), &result);
    result = result;
    uint32_t bits = *reinterpret_cast<uint32_t*>(&result);
    *reinterpret_cast<uint32_t*>(p + 0x18) = bits;
}
}   // namespace f4m_140eed230

// @f4 0x140eed280
namespace f4m_140eed280 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void FUN_140f63ca0(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void FUN_140eed280(Object* object, uint8_t flag)
{
    float result;
    FUN_140f63ca0(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace f4m_140eed280

// @f4 0x140eed2d0
namespace f4m_140eed2d0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void FUN_140f639f0(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void FUN_140eed2d0(Object* object, uint8_t flag)
{
    float result;
    FUN_140f639f0(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace f4m_140eed2d0

// @f4 0x140eed320
namespace f4m_140eed320 {
// Samples the smoothed channel for the actor and copies the resulting value bits into the channel.  src: reasoned name
extern "C" void FUN_140f63620(void* channel, void* name, bool enabled, void* owner, float* value);

// An animation graph data channel: vtable, the cached name at 0x10, the value at 0x18,
// the smoothed channel at 0x20 and the actor at 0x48.  src: RTTI
struct AnimationGraphDataChannel {
    void* vtable;             // 0x00
    uint32_t field08;         // 0x08
    void* name;               // 0x10
    uint32_t value;           // 0x18
    uint32_t pad1c;           // 0x1c
    char smoothed[0x28];      // 0x20
    void* owner;              // 0x48
};

// Reinterprets a value as its raw bits.  src: reasoned name
inline uint32_t AsBits(float value)
{
    return *(uint32_t*)&value;
}

void FUN_140eed320(AnimationGraphDataChannel* self, bool enabled)
{
    float value;
    FUN_140f63620(&self->smoothed, &self->name, enabled, self->owner, &value);
    self->value = AsBits(value);
}
}   // namespace f4m_140eed320

// @f4 0x140eed370
namespace f4m_140eed370 {
extern "C" void FUN_140f63620(void* self, void* out, uint8_t flag, void* arg, void* stackArg);

extern "C" void FUN_140eed370(void* self, uint8_t flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    float result;
    FUN_140f63620(p + 0x20, p + 0x10, flag, *reinterpret_cast<void**>(p + 0x40), &result);
    result = result;
    uint32_t bits = *reinterpret_cast<uint32_t*>(&result);
    *reinterpret_cast<uint32_t*>(p + 0x18) = bits;
}
}   // namespace f4m_140eed370

// @f4 0x140eed3c0
namespace f4m_140eed3c0 {
class PlayerCharacter;

// src: RTTI (slot 211 of PlayerCharacter's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140eed3c0(PlayerCharacter* object)
{
}
}   // namespace f4m_140eed3c0

// @f4 0x140eed5e0
namespace f4m_140eed5e0 {
extern "C" uint8_t FUN_140eed5e0(const uint8_t* rcx);

uint8_t FUN_140eed5e0(const uint8_t* rcx) {
    uint8_t val = rcx[0xdff];
    uint8_t result = (~(val >> 4)) & 1;

    return result;
}
}   // namespace f4m_140eed5e0

// @f4 0x140eed5f0
namespace f4m_140eed5f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140eed6d0(void*);

void FUN_140eed5f0(Object* apArg1)
{
    FUN_140eed6d0(&apArg1->m8);
}
}   // namespace f4m_140eed5f0

// @f4 0x140eed600
namespace f4m_140eed600 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140eed760(void*);

void FUN_140eed600(Object* apArg1)
{
    FUN_140eed760(&apArg1->m8);
}
}   // namespace f4m_140eed600

// @f4 0x140eed610
namespace f4m_140eed610 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_140eed610(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140eed610

// @f4 0x140eed670
namespace f4m_140eed670 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_140eed670(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140eed670

// @f4 0x140eed6d0
namespace f4m_140eed6d0 {
void FUN_141b107a0(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool FUN_140eed6d0(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140eed6d0

// @f4 0x140eed760
namespace f4m_140eed760 {
void FUN_141b107a0(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool FUN_140eed760(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140eed760

// @f4 0x140eed9c0
namespace f4m_140eed9c0 {
// FUN_140eed9c0: returns the 32-bit handle at +0xBB4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140eed9c0 {
    Handle_140eed9c0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140eed9c0 {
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
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint32_t unkBB0;  // BB0
    uint32_t handle;  // BB4

    Handle_140eed9c0 FUN_140eed9c0();
};

Handle_140eed9c0 Object_140eed9c0::FUN_140eed9c0()
{
    return Handle_140eed9c0(handle);
}
}   // namespace f4m_140eed9c0

// @f4 0x140eed9d0
namespace f4m_140eed9d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
    uint8_t unk61;
};

unsigned int FUN_140eed9d0(UnkObject* self) {
    return self->unk61;
}
}   // namespace f4m_140eed9d0

// @f4 0x140eed9e0
namespace f4m_140eed9e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t unk44;
};

void* FUN_140eed9e0(UnkObject* self) {
    return &self->unk44;
}
}   // namespace f4m_140eed9e0

// @f4 0x140eed9f0
namespace f4m_140eed9f0 {
// Reads the 32-bit value held at offset 0x50 of the object.
int FUN_140eed9f0(void* object)
{
    char* bytes = static_cast<char*>(object);
    return *reinterpret_cast<int*>(bytes + 0x50);
}
}   // namespace f4m_140eed9f0

// @f4 0x140eeda00
namespace f4m_140eeda00 {
// Reads the 32-bit value held at offset 4 of the object.
int FUN_140eeda00(void* object)
{
    char* bytes = static_cast<char*>(object);
    return *reinterpret_cast<int*>(bytes + 4);
}
}   // namespace f4m_140eeda00

// @f4 0x140eeda10
namespace f4m_140eeda10 {
// Reads the 32-bit value the pointer refers to.
int32_t FUN_140eeda10(const int32_t* value)
{
    return *value;
}
}   // namespace f4m_140eeda10

// @f4 0x140eeda20
namespace f4m_140eeda20 {
struct Self140eeda20 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; void* f1b8; void* f1c0; void* f1c8; void* f1d0; void* f1d8; void* f1e0; void* f1e8; void* f1f0; void* f1f8;
    float value;
};

// src: reasoned - field accessor at offset 0x200
float FUN_140eeda20(Self140eeda20* self)
{
    return self->value;
}
}   // namespace f4m_140eeda20

// @f4 0x140eeda30
namespace f4m_140eeda30 {
extern char DAT_1458d5118;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140eeda30() const;
};

const void* BGSProcedureRangeExecState::FUN_140eeda30() const
{
    return &DAT_1458d5118;
}
}   // namespace f4m_140eeda30

// @f4 0x140eeda40
namespace f4m_140eeda40 {
// Returns its argument unchanged; the identity accessor.
void* FUN_140eeda40(void* object)
{
    return object;
}
}   // namespace f4m_140eeda40

// @f4 0x140eeda50
namespace f4m_140eeda50 {
// src: reasoned - address of subobject at 0x198
void* FUN_140eeda50(void* self)
{
    return (char*)self + 0x198;
}
}   // namespace f4m_140eeda50

// @f4 0x140eeda60
namespace f4m_140eeda60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    uint16_t unk54;
    uint8_t unk56;
};

unsigned int FUN_140eeda60(UnkObject* self) {
    return self->unk56;
}
}   // namespace f4m_140eeda60

// @f4 0x140eeda70
namespace f4m_140eeda70 {
// Reads the leading 32-bit field of the object.
int FUN_140eeda70(const int* value)
{
    return *value;
}
}   // namespace f4m_140eeda70

// @f4 0x140eeda80
namespace f4m_140eeda80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_140eeda80(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_140eeda80

// @f4 0x140eeda90
namespace f4m_140eeda90 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_140eeda90(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140eeda90

// @f4 0x140eedaa0
namespace f4m_140eedaa0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_140eedaa0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140eedaa0

// @f4 0x140eedab0
namespace f4m_140eedab0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_140eedab0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140eedab0

// @f4 0x140eedac0
namespace f4m_140eedac0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_140eedac0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140eedac0

// @f4 0x140eedad0
namespace f4m_140eedad0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_140eedad0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140eedad0

// @f4 0x140eedae0
namespace f4m_140eedae0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_140eedae0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140eedae0

// @f4 0x140eedaf0
namespace f4m_140eedaf0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_140eedaf0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140eedaf0

// @f4 0x140eedb00
namespace f4m_140eedb00 {
struct UnkObject_140eedb00 {
    int unk00;
    int unk04;
    int unk08;
};

// Difference between the two counters held by the object.
int FUN_140eedb00(UnkObject_140eedb00* obj)
{
    return obj->unk04 - obj->unk08;
}
}   // namespace f4m_140eedb00

// @f4 0x140eedb10
namespace f4m_140eedb10 {
struct UnkObject_140eedb10 {
    int unk00;
    int unk04;
    int unk08;
};

// Difference between the two counters held by the object.
int FUN_140eedb10(UnkObject_140eedb10* obj)
{
    return obj->unk04 - obj->unk08;
}
}   // namespace f4m_140eedb10

// @f4 0x140eedb20
namespace f4m_140eedb20 {
// src: reasoned name (reads two counters and returns their difference)
struct UnkObject_140eedb20
{
	uint32_t unk00;
	uint32_t end;
	uint32_t start;
};

int FUN_140eedb20(UnkObject_140eedb20* obj)
{
	return obj->end - obj->start;
}
}   // namespace f4m_140eedb20

// @f4 0x140eedb30
namespace f4m_140eedb30 {
// src: reasoned name (reads two counters and returns their difference)
struct UnkObject_140eedb30
{
	uint32_t unk00;
	uint32_t end;
	uint32_t start;
};

int FUN_140eedb30(UnkObject_140eedb30* obj)
{
	return obj->end - obj->start;
}
}   // namespace f4m_140eedb30

// @f4 0x140eedb40
namespace f4m_140eedb40 {
// src: reasoned name (reads two counters and returns their difference)
struct UnkObject_140eedb40
{
	uint32_t unk00;
	uint32_t end;
	uint32_t start;
};

int FUN_140eedb40(UnkObject_140eedb40* obj)
{
	return obj->end - obj->start;
}
}   // namespace f4m_140eedb40

// @f4 0x140eedb50
namespace f4m_140eedb50 {
// src: reasoned name (reads two counters and returns their difference)
struct UnkObject_140eedb50
{
	uint32_t unk00;
	uint32_t end;
	uint32_t start;
};

int FUN_140eedb50(UnkObject_140eedb50* obj)
{
	return obj->end - obj->start;
}
}   // namespace f4m_140eedb50

// @f4 0x140eedb60
namespace f4m_140eedb60 {
// src: reasoned name (reads two counters and returns their difference)
struct UnkObject_140eedb60
{
	uint32_t unk00;
	uint32_t end;
	uint32_t start;
};

int FUN_140eedb60(UnkObject_140eedb60* obj)
{
	return obj->end - obj->start;
}
}   // namespace f4m_140eedb60

// @f4 0x140eedb70
namespace f4m_140eedb70 {
// FUN_140eedb70: reads a global byte flag.
// src: reasoned â€” movzx of a DAT_-bound global.
extern "C" unsigned char DAT_145adb0b0;

unsigned char FUN_140eedb70(void* self) {
    return DAT_145adb0b0;
}
}   // namespace f4m_140eedb70

// @f4 0x140eedb80
namespace f4m_140eedb80 {
extern char DAT_1458d5498;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140eedb80() const;
};

const void* BGSProcedureRangeExecState::FUN_140eedb80() const
{
    return &DAT_1458d5498;
}
}   // namespace f4m_140eedb80

// @f4 0x140eedb90
namespace f4m_140eedb90 {
struct Self140eedb90 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8;
    float value;
};

// src: reasoned - field accessor at offset 0xb0
float FUN_140eedb90(Self140eedb90* self)
{
    return self->value;
}
}   // namespace f4m_140eedb90

// @f4 0x140eedba0
namespace f4m_140eedba0 {
struct Flags
{
	char pad00[0xe00];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool FUN_140eedba0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140eedba0

// @f4 0x140eedbb0
namespace f4m_140eedbb0 {
struct Obj {
    char m_pad[0x388];
    int m_value;
};

int FUN_140eedbb0(Obj* self) { return self->m_value; }
}   // namespace f4m_140eedbb0

// @f4 0x140eedbc0
namespace f4m_140eedbc0 {
extern char DAT_1437962fc;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140eedbc0() const;
};

const void* BGSProcedureRangeExecState::FUN_140eedbc0() const
{
    return &DAT_1437962fc;
}
}   // namespace f4m_140eedbc0

// @f4 0x140eedbd0
namespace f4m_140eedbd0 {
extern char DAT_1437962f8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140eedbd0() const;
};

const void* BGSProcedureRangeExecState::FUN_140eedbd0() const
{
    return &DAT_1437962f8;
}
}   // namespace f4m_140eedbd0

// @f4 0x140eedbe0
namespace f4m_140eedbe0 {
extern char DAT_1437962ec;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140eedbe0() const;
};

const void* BGSProcedureRangeExecState::FUN_140eedbe0() const
{
    return &DAT_1437962ec;
}
}   // namespace f4m_140eedbe0

// @f4 0x140eedbf0
namespace f4m_140eedbf0 {
extern char DAT_1437962f4;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140eedbf0() const;
};

const void* BGSProcedureRangeExecState::FUN_140eedbf0() const
{
    return &DAT_1437962f4;
}
}   // namespace f4m_140eedbf0

// @f4 0x140eedc00
namespace f4m_140eedc00 {
extern char DAT_1437962f0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140eedc00() const;
};

const void* BGSProcedureRangeExecState::FUN_140eedc00() const
{
    return &DAT_1437962f0;
}
}   // namespace f4m_140eedc00

// @f4 0x140eedc10
namespace f4m_140eedc10 {
extern char DAT_143796300;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140eedc10() const;
};

const void* BGSProcedureRangeExecState::FUN_140eedc10() const
{
    return &DAT_143796300;
}
}   // namespace f4m_140eedc10

// @f4 0x140eedc20
namespace f4m_140eedc20 {
extern char DAT_1437962e8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140eedc20() const;
};

const void* BGSProcedureRangeExecState::FUN_140eedc20() const
{
    return &DAT_1437962e8;
}
}   // namespace f4m_140eedc20

// @f4 0x140eedc30
namespace f4m_140eedc30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140eedc30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140eedc30

// @f4 0x140eedc40
namespace f4m_140eedc40 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_140eedc40(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_140eedc40

// @f4 0x140eedc50
namespace f4m_140eedc50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140eedc50(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140eedc50

// @f4 0x140eedc60
namespace f4m_140eedc60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140eedc60(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140eedc60

// @f4 0x140eedc70
namespace f4m_140eedc70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140eedc70(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140eedc70

// @f4 0x140eedc80
namespace f4m_140eedc80 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_140eedc80(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_140eedc80

// @f4 0x140eedc90
namespace f4m_140eedc90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140eedc90(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140eedc90

// @f4 0x140eedca0
namespace f4m_140eedca0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140eedca0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140eedca0

// @f4 0x140eedcb0
namespace f4m_140eedcb0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140eedcb0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140eedcb0

// @f4 0x140eedcc0
namespace f4m_140eedcc0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140eedcc0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140eedcc0

// @f4 0x140eedcd0
namespace f4m_140eedcd0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140eedcd0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140eedcd0

// @f4 0x140eedce0
namespace f4m_140eedce0 {
// FUN_140eedce0: word field getter at far offset 0xec.
// src: reasoned â€” movzx word of an unknown owner's field; Q4 byte arithmetic.
unsigned short FUN_140eedce0(void* self) {
    return *(unsigned short*)((char*)self + 0xec);
}
}   // namespace f4m_140eedce0

// @f4 0x140eedcf0
namespace f4m_140eedcf0 {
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
void FUN_140eedcf0(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140eedcf0

// @f4 0x140eedea0
namespace f4m_140eedea0 {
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
void FUN_140eedea0(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140eedea0
