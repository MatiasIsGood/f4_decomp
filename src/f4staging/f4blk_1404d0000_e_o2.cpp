// src/f4staging/f4blk_1404d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x1404de1a0
namespace f4m_1404de1a0 {
struct vc0 {
    virtual void s0();
    virtual int s1(__int64, int);
};

static __forceinline bool Cond_1(unsigned int v1003)
{
    return v1003 > (unsigned int)6u;
}

static __forceinline void Help_1(unsigned char& v1023, int& v1008, int& v1025, unsigned int& v1014)
{
    v1023 = (unsigned char)(-(unsigned char)(v1008));
    v1025 = (unsigned int)(v1014);
}

static __forceinline void Help_2(unsigned int& v1026, int v1008, unsigned int& v1027, unsigned int& v1028, int v1025)
{
    v1026 = (unsigned int)(((unsigned char)(v1008) != (unsigned char)0) ? (unsigned int)(-1) : (unsigned int)0);
    v1027 = (unsigned int)(v1026 & (int)10);
    v1028 = (int)(v1027 + v1025);
}

static __forceinline bool Cond_2(unsigned int v1007)
{
    return v1007 > (unsigned int)6u;
}

unsigned int FUN_1404de1a0(__int64 a0)
{
    unsigned int v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    int v1008;
    __int64 v1009;
    unsigned int v1007;
    unsigned int v1014;
    unsigned char v1023;
    unsigned int v1026;
    int v1025;
    unsigned int v1028;
    unsigned char t6;
    unsigned int v1029;
    unsigned int v1002 = (int)(*(int*)((char*)((__int64)(a0))));
    unsigned char t3;
    if (v1002 >= (unsigned int)18) {
        unsigned int v1027;
        v1003 = (unsigned int)(v1002 + (int)(-11));
        if (Cond_1(v1003)) {
            v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
            t3 = (unsigned char)((unsigned char)(v1004) & (unsigned char)1);
            if (t3 == (unsigned char)0) {
                v1005 = (__int64)(v1004);
                goto L1404de1d2;
            }
        }
        v1004 = (*(__int64*)((char*)((__int64)(a0))));
        v1006 = (__int64)(v1004);
        v1005 = (__int64)(v1006 & (__int64)(-2));
        L1404de1d2:;
        v1007 = (unsigned int)(*(int*)((char*)((__int64)(a0))) + (int)(-11));
        if (Cond_2(v1007)) {
            t6 = (unsigned char)((unsigned char)(v1004) & (bool)1u);
            if (t6 == (unsigned char)0) {
                v1008 = (unsigned int)((unsigned int)0);
                goto L1404de1e9;
            }
        }
        v1008 = (unsigned int)((int)1);
        L1404de1e9:;
        v1009 = (__int64)(*(__int64*)((char*)(v1005)));
        v1014 = (int)((vc0*)(v1005))->s1((__int64)(v1004), (int)((unsigned int)(v1002)));
        {
            unsigned char& v1023_in1 = v1023;
            int& v1008_in1 = v1008;
            int& v1025_in1 = v1025;
            unsigned int& v1014_in1 = v1014;
            v1023_in1 = (unsigned char)(-(unsigned char)(v1008_in1));
            v1025_in1 = (unsigned int)(v1014_in1);
            Help_2(v1026, v1008, v1027, v1028, v1025);
        }
        return ((int)(v1028));
    } else {
        v1029 = (unsigned int)(v1002);
        return (int)((int)(v1029));
    }
}
}   // namespace f4m_1404de1a0

// @f4 0x1404de270
namespace f4m_1404de270 {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct Cls_1404de270 {
    uint8_t unk00[0xc08];
    uint64_t f0c08;
    uint64_t f0c10;
    uint8_t unk0c18[0x1ea];
    uint8_t f0e02;
};

extern "C" uint64_t FUN_1404de270(Cls_1404de270* self)
{
    if ((self->f0e02 & 0x20) == 0) {
        uint64_t now = GetTickCount64();
        self->f0c10 += now - self->f0c08;
    }
    if ((self->f0e02 & 0x20) == 0) {
        self->f0c08 = GetTickCount64();
    }
    return self->f0c10;
}
}   // namespace f4m_1404de270

// @f4 0x1404de2c0
namespace f4m_1404de2c0 {
unsigned char FUN_14124e7f0(void*, int);
void* FUN_14124e7b0(void*, int);

unsigned char FUN_1404de2c0(void* self)
{
    uint32_t ret_p2;
    if (FUN_14124e7f0(self, 2) != 0)
    {
        void* state = FUN_14124e7b0(self, 0);
        uint32_t count = *(uint32_t*)((uint8_t*)self + 0xd8);
        int32_t found = -1;
        uint32_t index = 0;
        if (count != 0)
        {
            uint64_t offset = 0;
            do
            {
                if (((found) != -0x1))
                    break;
                uint64_t* base;
                if ((*(uint32_t*)((uint8_t*)self + 0x68) & 0x80000000u) != 0)
                    base = (uint64_t*)((uint8_t*)self + 0x70);
                else
                    base = *(uint64_t**)((uint8_t*)self + 0x70);
                if (*(base + offset) == (uint64_t)state)
                    found = (int32_t)index;
                ++offset;
                ++index;
                
            } while (index < count);
        }
        if (found != -1)
            { ret_p2 = 1; goto exit_p2;
    }
    
}
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1404de2c0

// @f4 0x1404de4b0
namespace f4m_1404de4b0 {
extern "C" {
    float FUN_140410b80(void* self);
}

struct TargetObject {
    uint8_t unk00[0xd8];
    float threshold;
};

bool FUN_1404de4b0(void* self) {
    float val = FUN_140410b80(self);
    return val > ((TargetObject*)self)->threshold;
}
}   // namespace f4m_1404de4b0

// @f4 0x1404de5d0
namespace f4m_1404de5d0 {
// src: REASONED tests whether any selected bits of the field are set.
bool ByteAtCHasMaskBitsWithC0(const uint8_t* fields) {
    return (fields[12] & 0xc0) != 0;
}
}   // namespace f4m_1404de5d0

// @f4 0x1404de5e0
namespace f4m_1404de5e0 {
// The object owning the block pointer at +0x100.  src: reasoned name
struct Owner {
    char pad00[0x100];
    void* block;        // +0x100
    char pad108[0x2c];
    uint32_t flags;     // +0x134
};

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
bool FUN_140080710(void* table, uint8_t type);

// Holds a lock that is acquired on construction.  src: reasoned name
struct LockGuard {
    void* lock;

    explicit LockGuard(void* lock) : lock(lock)
    {
        FUN_141b10930(lock);
    }

    void Release()
    {
        if (lock != NULL)
            FUN_141b10bf0(lock);
    }
};

// Checks the flag and runs the guarded lookup.  src: reasoned name
bool FUN_1404de5e0(Owner* self)
{
    if ((self->flags & 0xc0000) == 0x80000) {
        char* block = (char*)self->block;
        LockGuard guard(block + 0x20);

        bool found = FUN_140080710(block + 8, 0xa9);
        guard.Release();

        if (found)
            return true;
    }

    return false;
}
}   // namespace f4m_1404de5e0

// @f4 0x1404de6f0
namespace f4m_1404de6f0 {
struct Object_1404de6f0
{
    uint32_t FUN_1404de6f0() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 9; // 0x0C
    uint32_t flag : 1;    // bit 9
};

// Returns flag bit 9.
uint32_t Object_1404de6f0::FUN_1404de6f0() const
{
    return flag;
}
}   // namespace f4m_1404de6f0

// @f4 0x1404de700
namespace f4m_1404de700 {
// The object whose signed state byte sits at +0x2cf.  src: reasoned name
struct StateOwner {
    char unknown000[0x2cf];
    signed char state;

    bool FUN_1404de700();
};

// True while the state is 5, 6 or 7.
bool StateOwner::FUN_1404de700()
{
    int s = state;
    bool result = false;
    switch (s) {
    case 5: case 6: case 7:
        result = true;
        break;
    }
    return result;
}
}   // namespace f4m_1404de700

// @f4 0x1404de720
namespace f4m_1404de720 {
// Reasoned: whether a value is in 5..7.
bool FUN_1404de720(int32_t value)
{
    bool result = false;
    if (value >= 5 && value <= 7)
        result = true;
    return result;
}
}   // namespace f4m_1404de720

// @f4 0x1404de740
namespace f4m_1404de740 {
// 8-byte zero-initializer: two stores of the same zero to the same offset,
// one 64-bit wide and one 32-bit wide.
void FUN_1404de740(uint64_t* p)
{
    *p = 0;
    *(uint32_t*)p = 0;
}
}   // namespace f4m_1404de740

// @f4 0x1404de780
namespace f4m_1404de780 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

void* FUN_1404de780(UnkObject* self) {
    return &self->unk24;
}
}   // namespace f4m_1404de780

// @f4 0x1404de790
namespace f4m_1404de790 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_1404de790(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_1404de790

// @f4 0x1404de7a0
namespace f4m_1404de7a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* FUN_1404de7a0(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_1404de7a0

// @f4 0x1404de7b0
namespace f4m_1404de7b0 {
// src: reasoned name

extern unsigned char DAT_1458d4e50[];

void* FUN_1404de7b0()
{
    return DAT_1458d4e50;
}
}   // namespace f4m_1404de7b0

// @f4 0x1404de7c0
namespace f4m_1404de7c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1404de7c0 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* FUN_1404de7c0();
};

void* Cls1404de7c0::FUN_1404de7c0()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1404de7c0

// @f4 0x1404de7e0
namespace f4m_1404de7e0 {
struct Record_1404de7e0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 unk3b8;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 unk408;
    unsigned __int64 unk410;
    unsigned __int64 unk418;
    unsigned __int64 unk420;
    unsigned __int64 unk428;
    unsigned __int64 unk430;
    unsigned int unk438;
    unsigned int flags;
};
unsigned char FUN_1404de7e0(const Record_1404de7e0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 30);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404de7e0

// @f4 0x1404de7f0
namespace f4m_1404de7f0 {
// FUN_1404de7f0: returns the 32-bit handle at +0x6C4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1404de7f0 {
    Handle_1404de7f0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1404de7f0 {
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
    uint32_t unk6C0;  // 6C0
    uint32_t handle;  // 6C4

    Handle_1404de7f0 FUN_1404de7f0();
};

Handle_1404de7f0 Object_1404de7f0::FUN_1404de7f0()
{
    return Handle_1404de7f0(handle);
}
}   // namespace f4m_1404de7f0

// @f4 0x1404de800
namespace f4m_1404de800 {
// BSScript::TypeInfo::QComplexTypePtr  // src: PDB 1.10.155

namespace BSScript
{
	class IComplexType;

	// Array type codes; ARRAY_TYPE_MAX is the first code that stores a complex type pointer.  // src: PDB 1.10.155
	enum
	{
		ARRAY_TYPE_FIRST = 11,
		ARRAY_TYPE_LAST = 17,
		ARRAY_TYPE_MAX = 18,
	};

	// A type code below ARRAY_TYPE_MAX names a plain value type, which has no complex type behind it.
	class TypeInfo
	{
	public:
		union TypeData
		{
			uint32_t eRawType;
			uintptr_t pComplexTypeInfo;
		};

		IComplexType* QComplexTypePtr();  // src: PDB 1.10.155

		TypeData uData;
	};

	IComplexType* TypeInfo::QComplexTypePtr()
	{
		if (uData.eRawType >= ARRAY_TYPE_MAX)
		{
			// An array code, or a pointer whose low bit marks it as a value type to be cleared.
			if (uData.eRawType - ARRAY_TYPE_FIRST <= ARRAY_TYPE_LAST - ARRAY_TYPE_FIRST ||
			    (uData.pComplexTypeInfo & 1) != 0)
				return (IComplexType*)(uData.pComplexTypeInfo & ~(uintptr_t)1);

			return (IComplexType*)uData.pComplexTypeInfo;
		}
		return nullptr;
	}
}
}   // namespace f4m_1404de800

// @f4 0x1404de830
namespace f4m_1404de830 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1404de830 {
    uint8_t unknown0[32];
    int value;
};

// Reads the value through argument 1.
int FUN_1404de830(Owner_1404de830* p) { return p->value; }
}   // namespace f4m_1404de830

// @f4 0x1404de840
namespace f4m_1404de840 {
// The per-thread pointer at .tls offset 0x8a0.  src: reasoned name
extern "C" __declspec(thread) void* DAT_146a8c8a0;

// Returns the thread's current value.
// src: reasoned name
void* FUN_1404de840()
{
    return DAT_146a8c8a0;
}
}   // namespace f4m_1404de840

// @f4 0x1404de860
namespace f4m_1404de860 {
struct Obj {
    char m_pad_0x0[0xd18];
    void* m_value;
};

void* FUN_1404de860(Obj* self) { return self->m_value; }
}   // namespace f4m_1404de860

// @f4 0x1404de870
namespace f4m_1404de870 {
struct Flags
{
	char pad00[0xdff];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool FUN_1404de870(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1404de870

// @f4 0x1404de880
namespace f4m_1404de880 {
struct Obj {
    char m_pad[0xd0];
    int m_value;
};

int FUN_1404de880(Obj* self) { return self->m_value; }
}   // namespace f4m_1404de880

// @f4 0x1404de890
namespace f4m_1404de890 {
// Reasoned: whether the 4-bit mode in bits 14-17 of the flags at 0x0c is 6 or 8.
struct FUN_1404de890_Object
{
    bool FUN_1404de890() const;

    uint8_t  unk00[0xc];
    uint32_t unkLow : 14; // 0x0c
    uint32_t mode : 4;    // bits 14-17
    uint32_t unkHigh : 14;
};

bool FUN_1404de890_Object::FUN_1404de890() const
{
    return mode == 6 || mode == 8;
}
}   // namespace f4m_1404de890

// @f4 0x1404de8b0
namespace f4m_1404de8b0 {
// An object with packed flags at +0xc.  src: reasoned name
struct Flags {
    char unknown000[0xc];
    uint32_t bits;

    uint32_t FUN_1404de8b0() const;
};

// The 4-bit field at bit 14.
uint32_t Flags::FUN_1404de8b0() const
{
    return (bits >> 14) & 15;
}
}   // namespace f4m_1404de8b0

// @f4 0x1404de8c0
namespace f4m_1404de8c0 {
struct FUN_1404de8c0_Other
{
    bool IsSet() const { return flag ? true : false; }
    uint8_t  unk00[0x110];
    uint32_t unkLow : 11;
    uint32_t flag   : 1;
    uint32_t unkHigh : 20;
};

// Reasoned: the flag of the given object (bit 11 at 0x110), or this object's own (bit 11 at 0x2a8).
struct FUN_1404de8c0_Object
{
    bool FUN_1404de8c0(const FUN_1404de8c0_Other* other) const;
    bool IsSet() const { return flag ? true : false; }

    uint8_t  unk00[0x2a8];
    uint32_t unkLow : 11;
    uint32_t flag   : 1;
    uint32_t unkHigh : 20;
};

bool FUN_1404de8c0_Object::FUN_1404de8c0(const FUN_1404de8c0_Other* other) const
{
    if (other)
        return other->IsSet();
    return IsSet();
}
}   // namespace f4m_1404de8c0

// @f4 0x1404de8e0
namespace f4m_1404de8e0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1404de8e0 {
    uint8_t unknown0[32];
    int value;
};

// Reads the value through argument 1.
int FUN_1404de8e0(Owner_1404de8e0* p) { return p->value; }
}   // namespace f4m_1404de8e0

// @f4 0x1404de8f0
namespace f4m_1404de8f0 {
extern void* DAT_1459d9dc8;

void* FUN_1404de8f0()
{
    return DAT_1459d9dc8;
}
}   // namespace f4m_1404de8f0

// @f4 0x1404de900
namespace f4m_1404de900 {
extern void* DAT_1459d9dd0;

void* FUN_1404de900()
{
    return DAT_1459d9dd0;
}
}   // namespace f4m_1404de900

// @f4 0x1404de910
namespace f4m_1404de910 {
extern void* DAT_1459d9dc8;

void* FUN_1404de910()
{
    return DAT_1459d9dc8;
}
}   // namespace f4m_1404de910

// @f4 0x1404de920
namespace f4m_1404de920 {
extern void* DAT_1459d9dd0;

void* FUN_1404de920()
{
    return DAT_1459d9dd0;
}
}   // namespace f4m_1404de920

// @f4 0x1404de930
namespace f4m_1404de930 {
// src: reasoned name

extern unsigned char DAT_1459d9dc8[];

void* FUN_1404de930()
{
    return DAT_1459d9dc8;
}
}   // namespace f4m_1404de930

// @f4 0x1404de940
namespace f4m_1404de940 {
// src: reasoned name

extern unsigned char DAT_1459d9dd0[];

void* FUN_1404de940()
{
    return DAT_1459d9dd0;
}
}   // namespace f4m_1404de940

// @f4 0x1404de950
namespace f4m_1404de950 {
// Reasoned: whether a kind is 11-17, or an odd kind from 18 on.
struct FUN_1404de950_Object
{
    bool FUN_1404de950() const;
    uint32_t kind; // 0x00
};

bool FUN_1404de950_Object::FUN_1404de950() const
{
    uint32_t k = kind;
    if (k - 11 <= 6 || (k >= 18 && (k & 1)))
        return true;
    return false;
}
}   // namespace f4m_1404de950

// @f4 0x1404de970
namespace f4m_1404de970 {
bool FUN_1404de970(const unsigned int* value)
{
    return *value >= 0x12u;
}
}   // namespace f4m_1404de970

// @f4 0x1404de980
namespace f4m_1404de980 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t unk34;
};

unsigned int FUN_1404de980(UnkObject* self) {
    return self->unk34;
}
}   // namespace f4m_1404de980

// @f4 0x1404de990
namespace f4m_1404de990 {
// Reasoned: whether the count at 0x108 is positive.
struct FUN_1404de990_Object
{
    bool FUN_1404de990() const;

    uint8_t          unk000[0x108];
    volatile int32_t count; // 0x108, updated by other threads
};

bool FUN_1404de990_Object::FUN_1404de990() const
{
    return count > 0;
}
}   // namespace f4m_1404de990

// @f4 0x1404de9a0
namespace f4m_1404de9a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_1404de9a0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1404de9a0

// @f4 0x1404de9b0
namespace f4m_1404de9b0 {
struct Record_1404de9b0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 unk3b8;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 unk408;
    unsigned __int64 unk410;
    unsigned __int64 unk418;
    unsigned __int64 unk420;
    unsigned __int64 unk428;
    unsigned __int64 unk430;
    unsigned int unk438;
    unsigned int flags;
};
unsigned char FUN_1404de9b0(const Record_1404de9b0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404de9b0

// @f4 0x1404de9c0
namespace f4m_1404de9c0 {
class NiRefObject {
public:
  virtual ~NiRefObject();
  long refCount;
};
struct CapturedNiPointer {
  uint64_t unknown00;
  NiRefObject *value;
};
// src: reasoned assignment of a captured intrusive reference.
void AssignCapturedNiPointer(const CapturedNiPointer *capture,
                             NiRefObject **destination) {
  NiRefObject *value = capture->value;
  NiRefObject *previous = *destination;
  if (value != previous) {
    if (value)
      _InterlockedIncrement(&value->refCount);
    *destination = value;
    if (previous && !_InterlockedDecrement(&previous->refCount))
      delete previous;
  }
}
}   // namespace f4m_1404de9c0

// @f4 0x1404de9f0
namespace f4m_1404de9f0 {
void* FUN_1404de9f0(void* a)
{
    return (uint8_t*)a + 0x160;
}
}   // namespace f4m_1404de9f0

// @f4 0x1404dea00
namespace f4m_1404dea00 {
struct RefObject {
    virtual void* Destroy(unsigned int flags);
    
    volatile long refCount;
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            Destroy(1);
    }
};

struct Source {
    char pad[0x18];
    RefObject* target;
};

void FUN_1404dea00(Source* self, RefObject** slot) {
    RefObject* incoming = self->target;
    RefObject* old = *slot;
    if (incoming != old) {
        if (incoming)
            incoming->IncRef();
        *slot = incoming;
        if (old)
            old->DecRef();
    }
}

float GetValue(Source* self) {
    return *(float*)((char*)self + 0xc0);
}
}   // namespace f4m_1404dea00

// @f4 0x1404dea30
namespace f4m_1404dea30 {
struct Obj {
    char m_pad_0x0[0xc0];
    float m_value;
};

float FUN_1404dea30(Obj* self) { return self->m_value; }
}   // namespace f4m_1404dea30

// @f4 0x1404dea40
namespace f4m_1404dea40 {
struct Record_1404dea40
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 unk3b8;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 unk408;
    unsigned __int64 unk410;
    unsigned __int64 unk418;
    unsigned __int64 unk420;
    unsigned __int64 unk428;
    unsigned __int64 unk430;
    unsigned int unk438;
    unsigned int flags;
};
unsigned char FUN_1404dea40(const Record_1404dea40* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 19);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404dea40

// @f4 0x1404dea50
namespace f4m_1404dea50 {
struct Obj { char m_pad[1]; };
Obj* FUN_1404dea50(Obj* self) { return (Obj*)((char*)self + 0x1ac); }
}   // namespace f4m_1404dea50

// @f4 0x1404dea60
namespace f4m_1404dea60 {
struct UnkObject {
    float unk00;
};

float FUN_1404dea60(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1404dea60

// @f4 0x1404dea70
namespace f4m_1404dea70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_1404dea70(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1404dea70

// @f4 0x1404dea80
namespace f4m_1404dea80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1404dea80(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1404dea80

// @f4 0x1404dea90
namespace f4m_1404dea90 {
struct Object_1404dea90
{
    bool FUN_1404dea90() const;

    uint8_t unk00[0x43C];
    bool flag : 1; // 0x43C, bit 0
};

// Whether flag bit 0 is set.
bool Object_1404dea90::FUN_1404dea90() const
{
    return flag;
}
}   // namespace f4m_1404dea90

// @f4 0x1404deaa0
namespace f4m_1404deaa0 {
struct UnkObject {
    uint16_t unk00;
    int16_t unk02;
};

int FUN_1404deaa0(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_1404deaa0

// @f4 0x1404deab0
namespace f4m_1404deab0 {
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
    uint32_t unk48;
    uint16_t unk4C;
    int16_t unk4E;
};

int FUN_1404deab0(UnkObject* self) {
    return self->unk4E;
}
}   // namespace f4m_1404deab0

// @f4 0x1404deac0
namespace f4m_1404deac0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_1404deac0(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_1404deac0

// @f4 0x1404dead0
namespace f4m_1404dead0 {
// Returns the object itself.
void* FUN_1404dead0(void* self) { return self; }
}   // namespace f4m_1404dead0

// @f4 0x1404deae0
namespace f4m_1404deae0 {
struct Record_1404deae0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 unk3b8;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 unk408;
    unsigned __int64 unk410;
    unsigned __int64 unk418;
    unsigned __int64 unk420;
    unsigned __int64 unk428;
    unsigned __int64 unk430;
    unsigned int unk438;
    unsigned int flags;
};
unsigned char FUN_1404deae0(const Record_1404deae0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 31);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404deae0

// @f4 0x1404deaf0
namespace f4m_1404deaf0 {
struct Record_1404deaf0
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char FUN_1404deaf0(const Record_1404deaf0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404deaf0

// @f4 0x1404deb00
namespace f4m_1404deb00 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1404deb00 {
    int16_t value;
};

// Reads the object's signed 16-bit field.
int FUN_1404deb00(Owner_1404deb00* p)
{
    return p->value;
}
}   // namespace f4m_1404deb00

// @f4 0x1404deb10
namespace f4m_1404deb10 {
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
    uint32_t unk48;
    int16_t unk4C;
};

int FUN_1404deb10(UnkObject* self) {
    return self->unk4C;
}
}   // namespace f4m_1404deb10

// @f4 0x1404deb20
namespace f4m_1404deb20 {
float FUN_1404deb20(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x38c);
}
}   // namespace f4m_1404deb20

// @f4 0x1404deb30
namespace f4m_1404deb30 {
// FUN_1404deb30: the pointer at +0x3A0 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_1404deb30 {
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
    void*    value;  // 3A0
};

Inner_1404deb30* FUN_14006b1f0();

void* FUN_1404deb30()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_1404deb30

// @f4 0x1404deb70
namespace f4m_1404deb70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426ebfa0(void*);
uint32_t FUN_1426ed210(void*);

void FUN_1404deb70(void* object)
{
    if (object != 0) {
        if (FUN_1426ed210(object) == 0) {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_1404deb70

// @f4 0x1404debf0
namespace f4m_1404debf0 {
void FUN_1404debf0(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe02);
    if ((value1 & 0x20) != 0) {
        return;
    }
    const uint64_t callResult1 = GetTickCount64();
    *reinterpret_cast<uint64_t*>(arg1 + 0xc08) = callResult1;
    return;
}
}   // namespace f4m_1404debf0

// @f4 0x1404dec20
namespace f4m_1404dec20 {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64(void);
extern "C" void* DAT_142c17510;

struct FUN_1404dec20_Struct {
    uint8_t unk0000[0xc08];
    uint64_t unk0c08;
    uint64_t unk0c10;
    uint8_t unk0c18[0x1ea];
    uint8_t unk0e02;
};

extern "C" void FUN_1404dec20(FUN_1404dec20_Struct* self)
{
    if ((self->unk0e02 & 0x20) == 0) {
        unsigned long long now = GetTickCount64();
        self->unk0c10 += now - self->unk0c08;
    }
    if ((self->unk0e02 & 0x20) == 0) {
        self->unk0c08 = GetTickCount64();
    }
}
}   // namespace f4m_1404dec20

// @f4 0x1404dec70
namespace f4m_1404dec70 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142c97338;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f95be250e8271d8ad375030edbfb2dd7>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_f95be250_Copy(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &DAT_142c97338;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace f4m_1404dec70

// @f4 0x1404ded10
namespace f4m_1404ded10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_f95be250...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaf95be250FuncImpl
{
    virtual Lambdaf95be250FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaf95be250FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaf95be250FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaf95be250FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1404ded10

// @f4 0x1404ded70
namespace f4m_1404ded70 {
void FUN_1404dae10(void*, void*);

void FUN_1404ded70(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    FUN_1404dae10(rcx, rdx);
}
}   // namespace f4m_1404ded70

// @f4 0x1404ded80
namespace f4m_1404ded80 {
// Returns the object itself.
void* FUN_1404ded80(void* self) { return self; }
}   // namespace f4m_1404ded80

// @f4 0x1404ded90
namespace f4m_1404ded90 {
// Returns the object itself.
void* FUN_1404ded90(void* self) { return self; }
}   // namespace f4m_1404ded90

// @f4 0x1404deda0
namespace f4m_1404deda0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1404deda0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1404deda0

// @f4 0x1404dedb0
namespace f4m_1404dedb0 {
struct ObjectWithPointer18 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *pointer18;
};

bool FUN_1404dedb0(ObjectWithPointer18 *object) {
  return object->pointer18 == static_cast<void *>(object);
}
}   // namespace f4m_1404dedb0

// @f4 0x1404dedc0
namespace f4m_1404dedc0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142c97338;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f95be250e8271d8ad375030edbfb2dd7>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_f95be250_Move(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &DAT_142c97338;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace f4m_1404dedc0

// @f4 0x1404dee70
namespace f4m_1404dee70 {
// src: reasoned name

extern unsigned char DAT_1436f07a0[];

void* FUN_1404dee70()
{
    return DAT_1436f07a0;
}
}   // namespace f4m_1404dee70

// @f4 0x1404dee80
namespace f4m_1404dee80 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1404dee80(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1404dee80

// @f4 0x1404deec0
namespace f4m_1404deec0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* initializationState);
class ScrapHeap;
ScrapHeap* FUN_141b0e470(MemoryManager* manager);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, size_t alignment);

// src: thread scrap heap allocation with a 56-byte element stride and 8-byte alignment.
void* AllocateScrapRecords(void*, size_t count)
{
    const size_t recordSize = 56;
    const size_t bytes = count * recordSize;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1404deec0

// @f4 0x1404def10
namespace f4m_1404def10 {
class MemoryManager;
class ScrapHeap;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* initializationState);
ScrapHeap* FUN_141b0e470(MemoryManager* manager);
void FUN_141b14580(ScrapHeap* heap, void* allocation);

// src: thread scrap heap lookup followed by deallocation through the returned heap.
void FreeScrapRecords(void*, void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, allocation);
}
}   // namespace f4m_1404def10

// @f4 0x1404def70
namespace f4m_1404def70 {
extern uint8_t DAT_142c97398[];
void FUN_140151e30();

uint64_t * FUN_1404def70(uint64_t *argument1)

{
  FUN_140151e30();
  *argument1 = (uint64_t)DAT_142c97398;
  argument1[4] = 0;
  *(uint32_t *)(argument1 + 5) = 0;
  *(uint32_t *)(argument1 + 6) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x1a) = 0xb;
  return argument1;
}
}   // namespace f4m_1404def70

// @f4 0x1404defb0
namespace f4m_1404defb0 {
extern "C" void FUN_140152220(void* self);
extern "C" void FUN_140152030(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c97398;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct TESGlobal_1404defb0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void FUN_1404defb0(TESGlobal_1404defb0* self)
{
    self->vtable = &DAT_142c97398;
    FUN_140152220(self);
    void* ptr = self->unk20;
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
        self->unk20 = nullptr;
    }
    FUN_140152030(self);
}
}   // namespace f4m_1404defb0
