// src/f4staging/f4blk_142600000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <algorithm>

// @f4 0x142607250
namespace f4m_142607250 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_1426072c0(void* self, const char* src, size_t count);
}

void FUN_142607250(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_1426072c0(self, src, len);
}
}   // namespace f4m_142607250

// @f4 0x1426072c0
namespace f4m_1426072c0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 4095;
    }

    void FUN_1426072c0(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4096];
};

void FixedString::FUN_1426072c0(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1426072c0

// @f4 0x1426074b0
namespace f4m_1426074b0 {
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern void* DAT_1465a22c8;
void* FUN_142577820(int, const char*, const char*);
void FUN_14259b0e0(void*, uint64_t);

struct FixedString
{
    char* m_first;
    char* m_last;
    char* m_end;
    uint64_t m_size;
    char m_buffer[1800];

    uint64_t MaxLength() const
    {
        uint64_t cap = m_end - m_first;
        return cap != 0 ? cap - 1 : 1799;
    }

    void FUN_1426074b0(const char* str, uint64_t len);
};

void FixedString::FUN_1426074b0(const char* str, uint64_t len)
{
    if (str != 0)
    {
        if (len != 0)
        {
            bool usingDynamic = (m_end - m_first) != 0;
            uint64_t newSize = m_size + len;
            if (usingDynamic || newSize > MaxLength())
            {
                FUN_14259b0e0(this, newSize + 1);
                if (!usingDynamic)
                {
                    memcpy(m_first, m_buffer, m_size + 1);
                    m_buffer[0] = 0;
                }
                memcpy(m_first + m_size, str, len);
                m_first[newSize] = 0;
                m_size = newSize;
            }
            else
            {
                uint64_t toCopy = (std::min)(MaxLength() - m_size, len);
                memcpy(m_buffer + m_size, str, toCopy);
                m_size += toCopy;
                m_buffer[m_size] = 0;
            }
        }
    }
    else if (len != 0)
    {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
        {
            FUN_142577820(4, "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_1426074b0

// @f4 0x142607670
namespace f4m_142607670 {
// Returns the short name of a Bethesda.net environment ("dev", "test", "int", "lt", "lt2", "cert", "stg", "prod");
// an empty string for anything else.

const char* FUN_142607670(uint8_t a_environment)
{
	switch (a_environment) {
	case 0:
		return "dev";
	case 1:
		return "test";
	case 2:
		return "int";
	case 6:
		return "lt";
	case 7:
		return "lt2";
	case 4:
		return "cert";
	case 3:
		return "stg";
	case 5:
		return "prod";
	case 8:
		return "";
	}
	return "";
}
}   // namespace f4m_142607670

// @f4 0x142607700
namespace f4m_142607700 {
extern "C" __declspec(dllimport) uint64_t __stdcall _Xtime_get_ticks(void);

void FUN_142607780(__int64, __int64, __int64, __int64, __int64, __int64, __int64);

struct Scratch {
    volatile uint32_t zero; // +0x0
    uint8_t rest[12];
};

__int64 FUN_142607700(__int64 a0, __int64 a1, __int64 a2, __int64 a3, __int64 a4, __int64 a5)
{
    Scratch scratch;
    scratch.zero = 0;
    uint64_t ticks = _Xtime_get_ticks();
    FUN_142607780(a0, a1, a2, (__int64)ticks, a3, a4, a5);
    return a0;
}
}   // namespace f4m_142607700

// @f4 0x142607960
namespace f4m_142607960 {
extern const char DAT_142c4bb83[];
extern const char DAT_14304f570[];

const char* FUN_142607960(uint32_t index)
{
    switch (index)
    {
    case 0:
        return DAT_14304f570;
    case 1:
        return "live";
    default:
        return DAT_142c4bb83;
    }
}
}   // namespace f4m_142607960

// @f4 0x142607980
namespace f4m_142607980 {
extern const char DAT_142c4bb83[];

const char* FUN_142607980(uint64_t index)
{
    switch (index)
    {
    case 0:
        return "game_start";
    case 1:
        return "game_stop";
    case 2:
        return "login";
    case 3:
        return "logout";
    case 4:
        return "game_heartbeat";
    default:
        return DAT_142c4bb83;
    }
}
}   // namespace f4m_142607980

// @f4 0x1426079d0
namespace f4m_1426079d0 {
// The object whose dword at 0x630 is read; the earlier bytes are named by
// offset so the field lands at the right place.
struct SomeData {
    uint64_t data000;  // 0x000
    uint64_t data008;  // 0x008
    uint64_t data010;  // 0x010
    uint64_t data018;  // 0x018
    uint64_t data020;  // 0x020
    uint64_t data028;  // 0x028
    uint64_t data030;  // 0x030
    uint64_t data038;  // 0x038
    uint64_t data040;  // 0x040
    uint64_t data048;  // 0x048
    uint64_t data050;  // 0x050
    uint64_t data058;  // 0x058
    uint64_t data060;  // 0x060
    uint64_t data068;  // 0x068
    uint64_t data070;  // 0x070
    uint64_t data078;  // 0x078
    uint64_t data080;  // 0x080
    uint64_t data088;  // 0x088
    uint64_t data090;  // 0x090
    uint64_t data098;  // 0x098
    uint64_t data0a0;  // 0x0a0
    uint64_t data0a8;  // 0x0a8
    uint64_t data0b0;  // 0x0b0
    uint64_t data0b8;  // 0x0b8
    uint64_t data0c0;  // 0x0c0
    uint64_t data0c8;  // 0x0c8
    uint64_t data0d0;  // 0x0d0
    uint64_t data0d8;  // 0x0d8
    uint64_t data0e0;  // 0x0e0
    uint64_t data0e8;  // 0x0e8
    uint64_t data0f0;  // 0x0f0
    uint64_t data0f8;  // 0x0f8
    uint64_t data100;  // 0x100
    uint64_t data108;  // 0x108
    uint64_t data110;  // 0x110
    uint64_t data118;  // 0x118
    uint64_t data120;  // 0x120
    uint64_t data128;  // 0x128
    uint64_t data130;  // 0x130
    uint64_t data138;  // 0x138
    uint64_t data140;  // 0x140
    uint64_t data148;  // 0x148
    uint64_t data150;  // 0x150
    uint64_t data158;  // 0x158
    uint64_t data160;  // 0x160
    uint64_t data168;  // 0x168
    uint64_t data170;  // 0x170
    uint64_t data178;  // 0x178
    uint64_t data180;  // 0x180
    uint64_t data188;  // 0x188
    uint64_t data190;  // 0x190
    uint64_t data198;  // 0x198
    uint64_t data1a0;  // 0x1a0
    uint64_t data1a8;  // 0x1a8
    uint64_t data1b0;  // 0x1b0
    uint64_t data1b8;  // 0x1b8
    uint64_t data1c0;  // 0x1c0
    uint64_t data1c8;  // 0x1c8
    uint64_t data1d0;  // 0x1d0
    uint64_t data1d8;  // 0x1d8
    uint64_t data1e0;  // 0x1e0
    uint64_t data1e8;  // 0x1e8
    uint64_t data1f0;  // 0x1f0
    uint64_t data1f8;  // 0x1f8
    uint64_t data200;  // 0x200
    uint64_t data208;  // 0x208
    uint64_t data210;  // 0x210
    uint64_t data218;  // 0x218
    uint64_t data220;  // 0x220
    uint64_t data228;  // 0x228
    uint64_t data230;  // 0x230
    uint64_t data238;  // 0x238
    uint64_t data240;  // 0x240
    uint64_t data248;  // 0x248
    uint64_t data250;  // 0x250
    uint64_t data258;  // 0x258
    uint64_t data260;  // 0x260
    uint64_t data268;  // 0x268
    uint64_t data270;  // 0x270
    uint64_t data278;  // 0x278
    uint64_t data280;  // 0x280
    uint64_t data288;  // 0x288
    uint64_t data290;  // 0x290
    uint64_t data298;  // 0x298
    uint64_t data2a0;  // 0x2a0
    uint64_t data2a8;  // 0x2a8
    uint64_t data2b0;  // 0x2b0
    uint64_t data2b8;  // 0x2b8
    uint64_t data2c0;  // 0x2c0
    uint64_t data2c8;  // 0x2c8
    uint64_t data2d0;  // 0x2d0
    uint64_t data2d8;  // 0x2d8
    uint64_t data2e0;  // 0x2e0
    uint64_t data2e8;  // 0x2e8
    uint64_t data2f0;  // 0x2f0
    uint64_t data2f8;  // 0x2f8
    uint64_t data300;  // 0x300
    uint64_t data308;  // 0x308
    uint64_t data310;  // 0x310
    uint64_t data318;  // 0x318
    uint64_t data320;  // 0x320
    uint64_t data328;  // 0x328
    uint64_t data330;  // 0x330
    uint64_t data338;  // 0x338
    uint64_t data340;  // 0x340
    uint64_t data348;  // 0x348
    uint64_t data350;  // 0x350
    uint64_t data358;  // 0x358
    uint64_t data360;  // 0x360
    uint64_t data368;  // 0x368
    uint64_t data370;  // 0x370
    uint64_t data378;  // 0x378
    uint64_t data380;  // 0x380
    uint64_t data388;  // 0x388
    uint64_t data390;  // 0x390
    uint64_t data398;  // 0x398
    uint64_t data3a0;  // 0x3a0
    uint64_t data3a8;  // 0x3a8
    uint64_t data3b0;  // 0x3b0
    uint64_t data3b8;  // 0x3b8
    uint64_t data3c0;  // 0x3c0
    uint64_t data3c8;  // 0x3c8
    uint64_t data3d0;  // 0x3d0
    uint64_t data3d8;  // 0x3d8
    uint64_t data3e0;  // 0x3e0
    uint64_t data3e8;  // 0x3e8
    uint64_t data3f0;  // 0x3f0
    uint64_t data3f8;  // 0x3f8
    uint64_t data400;  // 0x400
    uint64_t data408;  // 0x408
    uint64_t data410;  // 0x410
    uint64_t data418;  // 0x418
    uint64_t data420;  // 0x420
    uint64_t data428;  // 0x428
    uint64_t data430;  // 0x430
    uint64_t data438;  // 0x438
    uint64_t data440;  // 0x440
    uint64_t data448;  // 0x448
    uint64_t data450;  // 0x450
    uint64_t data458;  // 0x458
    uint64_t data460;  // 0x460
    uint64_t data468;  // 0x468
    uint64_t data470;  // 0x470
    uint64_t data478;  // 0x478
    uint64_t data480;  // 0x480
    uint64_t data488;  // 0x488
    uint64_t data490;  // 0x490
    uint64_t data498;  // 0x498
    uint64_t data4a0;  // 0x4a0
    uint64_t data4a8;  // 0x4a8
    uint64_t data4b0;  // 0x4b0
    uint64_t data4b8;  // 0x4b8
    uint64_t data4c0;  // 0x4c0
    uint64_t data4c8;  // 0x4c8
    uint64_t data4d0;  // 0x4d0
    uint64_t data4d8;  // 0x4d8
    uint64_t data4e0;  // 0x4e0
    uint64_t data4e8;  // 0x4e8
    uint64_t data4f0;  // 0x4f0
    uint64_t data4f8;  // 0x4f8
    uint64_t data500;  // 0x500
    uint64_t data508;  // 0x508
    uint64_t data510;  // 0x510
    uint64_t data518;  // 0x518
    uint64_t data520;  // 0x520
    uint64_t data528;  // 0x528
    uint64_t data530;  // 0x530
    uint64_t data538;  // 0x538
    uint64_t data540;  // 0x540
    uint64_t data548;  // 0x548
    uint64_t data550;  // 0x550
    uint64_t data558;  // 0x558
    uint64_t data560;  // 0x560
    uint64_t data568;  // 0x568
    uint64_t data570;  // 0x570
    uint64_t data578;  // 0x578
    uint64_t data580;  // 0x580
    uint64_t data588;  // 0x588
    uint64_t data590;  // 0x590
    uint64_t data598;  // 0x598
    uint64_t data5a0;  // 0x5a0
    uint64_t data5a8;  // 0x5a8
    uint64_t data5b0;  // 0x5b0
    uint64_t data5b8;  // 0x5b8
    uint64_t data5c0;  // 0x5c0
    uint64_t data5c8;  // 0x5c8
    uint64_t data5d0;  // 0x5d0
    uint64_t data5d8;  // 0x5d8
    uint64_t data5e0;  // 0x5e0
    uint64_t data5e8;  // 0x5e8
    uint64_t data5f0;  // 0x5f0
    uint64_t data5f8;  // 0x5f8
    uint64_t data600;  // 0x600
    uint64_t data608;  // 0x608
    uint64_t data610;  // 0x610
    uint64_t data618;  // 0x618
    uint64_t data620;  // 0x620
    uint64_t data628;  // 0x628
    uint32_t field630;  // 0x630
};

struct Some;

SomeData* FUN_14264bc40(Some* self);

int FUN_1426079d0(Some* self)
{
    SomeData* p = FUN_14264bc40(self);
    if (p->field630 != 0) {
        p = FUN_14264bc40(self);
        return p->field630;
    }
    return 1;
}
}   // namespace f4m_1426079d0

// @f4 0x142607b00
namespace f4m_142607b00 {
struct Object_142607b00
{
    ~Object_142607b00();

    void* data;
};

extern const char DAT_142c4bb83;

Object_142607b00 FUN_142607780(void* owner, void* arg1, void* arg2,
                               const char* name1, const char* name2, void* arg3);

Object_142607b00 FUN_142607b00(void* arg1, void* arg2, void* arg3)
{
    return FUN_142607780(0, arg1, arg2, reinterpret_cast<const char*>(&DAT_142c4bb83), reinterpret_cast<const char*>(&DAT_142c4bb83), arg3);
}
}   // namespace f4m_142607b00

// @f4 0x142607b40
namespace f4m_142607b40 {
extern unsigned char DAT_142c4bb83[];

void FUN_142607780(__int64, __int64, __int64, __int64, __int64, __int64, __int64);

struct ZeroCell
{
    volatile uint32_t value;
    uint8_t rest[12];
};

uint64_t FUN_142607b40(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4)
{
    ZeroCell cell;
    (&cell.value)[0] = 0;
    FUN_142607780((__int64)a1, 1, (__int64)a2, (__int64)a3,
                  (__int64)(uint64_t)&DAT_142c4bb83,
                  (__int64)(uint64_t)&DAT_142c4bb83, (__int64)a4);
    return a1;
}
}   // namespace f4m_142607b40

// @f4 0x142607b80
namespace f4m_142607b80 {
__int64 FUN_1425df8e0(__int64);
void FUN_142607780(__int64, __int64, __int64, __int64, __int64, __int64, __int64);

struct Scratch {
    volatile uint32_t zero;
    uint8_t rest[12];
};

__int64 FUN_142607b80(__int64 a0, __int64 a1, __int64 a2, uint8_t a3, __int64 a4, __int64 a5)
{
    Scratch scratch;
    scratch.zero = 0;
    __int64 v = FUN_1425df8e0(a1);
    FUN_142607780(a0, ((a3 != 0) ? (__int64)-1 : (__int64)0) + 3, 0, a4, v, a2, a5);
    return a0;
}
}   // namespace f4m_142607b80

// @f4 0x142607bf0
namespace f4m_142607bf0 {
extern const char DAT_142c4bb83[];

struct Source;
void* FUN_1425df8e0(Source* source);

// A value wrapped in a class, passed along as it is.
struct Wrapped {
    void* value;
};

// The object this function returns.  FUN_142607780 fills it in from a kind, a described value, a text and the
// two values the caller passed.
struct Built {
    Built(uint64_t kind, Wrapped data, void* described, const char* text, void* extra)
    {
        FUN_142607780(kind, 0, data, described, text, extra);
    }
    ~Built();

    void FUN_142607780(uint64_t kind, uint64_t unused, Wrapped data, void* described, const char* text, void* extra);

    void* content;
};

Built FUN_142607bf0(Source* source, bool flag, Wrapped data, void* extra)
{
    Built built(flag ? 2 : 3, data, FUN_1425df8e0(source), DAT_142c4bb83, extra);
    return built;
}
}   // namespace f4m_142607bf0

// @f4 0x142607c60
namespace f4m_142607c60 {
extern unsigned char DAT_142c4bb83[];

uint64_t FUN_142607700(uint64_t, uint32_t, int64_t, uint64_t, uint64_t, uint64_t) throw();

struct ZeroCell
{
    volatile uint32_t value; // +0x0
    uint8_t rest[12]; // +0x4
};

int64_t FUN_142607c60(uint64_t a1, uint64_t a2, int64_t a3)
{
    ZeroCell cell;
    (&cell.value)[0] = 0;
    FUN_142607700(a1, 0, a2, (uint64_t)&DAT_142c4bb83, (uint64_t)&DAT_142c4bb83, a3);
    return a1;
}
}   // namespace f4m_142607c60

// @f4 0x142607ca0
namespace f4m_142607ca0 {
extern unsigned char DAT_142c4bb83[];

uint64_t FUN_142607700(uint64_t, uint32_t, int64_t, uint64_t, uint64_t, uint64_t) throw();

struct ZeroCell
{
    volatile uint32_t value; // +0x0
    uint8_t rest[12]; // +0x4
};

int64_t FUN_142607ca0(uint64_t a1, uint64_t a2, int64_t a3)
{
    ZeroCell cell;
    (&cell.value)[0] = 0;
    FUN_142607700(a1, 1, a2, (uint64_t)&DAT_142c4bb83, (uint64_t)&DAT_142c4bb83, a3);
    return a1;
}
}   // namespace f4m_142607ca0

// @f4 0x142607ce0
namespace f4m_142607ce0 {
extern unsigned char DAT_142c4bb83[];

uint64_t FUN_142607700(uint64_t, uint32_t, uint64_t, uint64_t, uint64_t, uint64_t) throw();

struct ZeroCell
{
    volatile uint32_t value; // +0x0
    uint8_t rest[12]; // +0x4
};

uint64_t FUN_142607ce0(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4)
{
    ZeroCell cell;
    (&cell.value)[0] = 0;
    FUN_142607700(a1, 4, a2, a3, (uint64_t)&DAT_142c4bb83, a4);
    return a1;
}
}   // namespace f4m_142607ce0

// @f4 0x142607d20
namespace f4m_142607d20 {
// src: PDB 1.10.155
namespace bnet
{
class User;
class HttpResponseInfo;

// src: PDB 1.10.155
template <class Result, class Info>
class Callback;

// src: PDB 1.10.155
struct AsyncOperationObserver
{
    void* m_observable;
    int m_terminationState;
    void* m_mutex;
};

// src: PDB 1.10.155
class AsyncOperationProxy
{
public:
    AsyncOperationObserver m_observer;
    unsigned __int64 m_operationId;

    // Non-trivial class: it is returned in the caller's buffer.
    ~AsyncOperationProxy();
};

// src: PDB 1.10.155
enum EventType
{
    UserLogin = 2,
    UserLogout = 3
};

// src: PDB 1.10.155
class EventLog
{
public:
    static AsyncOperationProxy LogUserEvent(User& user, char* pName, bool bLogin,
                                            Callback<void, HttpResponseInfo>& callback);
};

const char* FUN_1425df8e0(User& user);

AsyncOperationProxy FUN_142607700(const __int64 eventType, const unsigned __int64 flags,
                                  const char* pUserId, char* pName,
                                  Callback<void, HttpResponseInfo>& callback);

// src: PDB 1.10.155
AsyncOperationProxy EventLog::LogUserEvent(User& user, char* pName, bool bLogin,
                                           Callback<void, HttpResponseInfo>& callback)
{
    return FUN_142607700(bLogin ? UserLogin : UserLogout, 0, FUN_1425df8e0(user), pName, callback);
}
}
}   // namespace f4m_142607d20

// @f4 0x142607d90
namespace f4m_142607d90 {
struct LogEntry {
    uint64_t unk00;
    uint64_t unk08;
    ~LogEntry();
};

extern const char DAT_142c4bb83[];

extern void* FUN_1425df8e0(void* context);
extern LogEntry FUN_142607700(
    uint64_t level,
    uint32_t zero,
    void* value,
    const char* name,
    void* data);

LogEntry FUN_142607d90(void* context, bool flag, void* data)
{
    return FUN_142607700(
        flag ? 2ULL : 3ULL,
        0,
        FUN_1425df8e0(context),
        DAT_142c4bb83,
        data);
}
}   // namespace f4m_142607d90
