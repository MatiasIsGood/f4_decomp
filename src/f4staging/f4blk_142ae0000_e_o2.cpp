// src/f4staging/f4blk_142ae0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aee010
namespace f4m_142aee010 {
extern float DAT_145b67544;
extern float DAT_145b6751c;

// Derives one global setting from another at startup.
void FUN_142aee010()
{
    DAT_145b6751c = DAT_145b67544 * 75.0f;
}
}   // namespace f4m_142aee010

// @f4 0x142aee030
namespace f4m_142aee030 {
extern float DAT_145b67544;
extern float DAT_145b67510;

// Derives one global setting from another at startup.
void FUN_142aee030()
{
    DAT_145b67510 = DAT_145b67544 * 90.0f;
}
}   // namespace f4m_142aee030

// @f4 0x142aee050
namespace f4m_142aee050 {
extern unsigned char DAT_145be7da0[];
extern unsigned char DAT_142bfdd50[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_142aee050()
{
    InitializeCriticalSection(&DAT_145be7da0);
    FUN_142936bcc((void (*)())&DAT_142bfdd50);
}
}   // namespace f4m_142aee050

// @f4 0x142aee080
namespace f4m_142aee080 {
class BSFixedString;

extern BSFixedString DAT_145be7dc8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfdd60();

// src: The initializer's string literal supplies the name.
void InitializeSystemFileStreamerFixedString()
{
    FUN_141b41d40(&DAT_145be7dc8, "SystemFileStreamer");
    FUN_142936bcc(FUN_142bfdd60);
}
}   // namespace f4m_142aee080

// @f4 0x142aee0b0
namespace f4m_142aee0b0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_145be80b0[];
extern unsigned char DAT_145be80c0[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfdd80();

void FUN_142aee0b0()
{
    FUN_141b10fd0(DAT_145be80b0);
    FUN_141b10d00(DAT_145be80c0);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_145be80b0;
        FUN_141b10d50(DAT_145be80c0, &tmp, 8 + 0x38, 8);
    }
    FUN_142936bcc(FUN_142bfdd80);
}
}   // namespace f4m_142aee0b0

// @f4 0x142aee110
namespace f4m_142aee110 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.


int FUN_142936bcc(void* destructor);

extern unsigned char DAT_142bfdde0[];
extern HANDLE DAT_145bfcfd0;

void FUN_142aee110()
{
    DAT_145bfcfd0 = CreateSemaphoreA(NULL, 0, 0x40000000, NULL);
    FUN_142936bcc(DAT_142bfdde0);
}
}   // namespace f4m_142aee110

// @f4 0x142aee140
namespace f4m_142aee140 {
// src: PC_PDB_2019 0x142aee140
// Dynamic initializer of BSJobs::JobThread::PrimaryRingBuffer (BSSystem/BSJobs.cpp).

namespace BSJobs
{
    template <class T>
    struct BSTAtomicValue
    {
        T Value;

        T operator=(T arValue)
        {
            Value = arValue;
            return Value;
        }
    };

    struct SubmitJobDesc
    {
        void* pJobList;                // +0x00
        unsigned int JobIndexStart;    // +0x08
        unsigned int SignalIndexStart; // +0x0c
        int Version;                   // +0x10
    };

    __declspec(align(64)) struct SubmitRingBuffer
    {
        __declspec(align(64)) struct Desc : SubmitJobDesc
        {
            BSTAtomicValue<int> ToConsume;       // +0x18
            BSTAtomicValue<int> ToConsumeCommit; // +0x1c
        };

        Desc BufferA[256];                                    // +0x0000
        BSTAtomicValue<volatile unsigned __int64> Cursor;     // +0x4000
        __declspec(align(64)) volatile unsigned __int64 Committed; // +0x4040
        __declspec(align(64)) volatile unsigned __int64 Claimed;   // +0x4080
    };
}

extern BSJobs::SubmitRingBuffer DAT_145bfd000;

__int64 FUN_142936bcc(void (*apCallback)(void));
void FUN_142bfddf0();

__int64 FUN_142aee140()
{
    BSJobs::SubmitRingBuffer::Desc* pDesc = DAT_145bfd000.BufferA;

    for (int i = 255; i >= 0; --i)
    {
        pDesc->pJobList = nullptr;
        pDesc->JobIndexStart = 0;
        pDesc->SignalIndexStart = 0;
        pDesc->Version = -1;
        pDesc->ToConsume = 0;
        pDesc->ToConsumeCommit = 0;
        ++pDesc;
    }

    DAT_145bfd000.Cursor = 0;
    DAT_145bfd000.Committed = 0;
    DAT_145bfd000.Claimed = 0;

    return FUN_142936bcc(FUN_142bfddf0);
}
}   // namespace f4m_142aee140

// @f4 0x142aee1a0
namespace f4m_142aee1a0 {
void FUN_142bfde00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aee1a0()
{
    FUN_142936bcc(FUN_142bfde00);
}
}   // namespace f4m_142aee1a0

// @f4 0x142aee1b0
namespace f4m_142aee1b0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.


int FUN_142936bcc(void* destructor);

extern unsigned char DAT_142bfde10[];
extern HANDLE DAT_145c010c0;

void FUN_142aee1b0()
{
    DAT_145c010c0 = CreateSemaphoreA(NULL, 0, 0x40000000, NULL);
    FUN_142936bcc(DAT_142bfde10);
}
}   // namespace f4m_142aee1b0

// @f4 0x142aee1e0
namespace f4m_142aee1e0 {
namespace BSJobs
{
    template <class T>
    struct BSTAtomicValue
    {
        T Value;
        T operator=(T arValue)
        {
            Value = arValue;
            return Value;
        }
    };

    struct SubmitJobDesc
    {
        void* pJobList;
        unsigned int JobIndexStart;
        unsigned int SignalIndexStart;
        int Version;
    };

    __declspec(align(64)) struct SubmitRingBuffer
    {
        __declspec(align(64)) struct Desc : SubmitJobDesc
        {
            BSTAtomicValue<int> ToConsume;
            BSTAtomicValue<int> ToConsumeCommit;
        };

        Desc BufferA[256];
        BSTAtomicValue<volatile unsigned __int64> Cursor;
        __declspec(align(64)) volatile unsigned __int64 Committed;
        __declspec(align(64)) volatile unsigned __int64 Claimed;
    };
}

extern BSJobs::SubmitRingBuffer DAT_145c01100;

__int64 FUN_142936bcc(void (*apCallback)(void));
void FUN_142bfde20();

__int64 FUN_142aee1e0()
{
    BSJobs::SubmitRingBuffer::Desc* pDesc = DAT_145c01100.BufferA;

    for (int i = 255; i >= 0; --i)
    {
        pDesc->pJobList = nullptr;
        pDesc->JobIndexStart = 0;
        pDesc->SignalIndexStart = 0;
        pDesc->Version = -1;
        pDesc->ToConsume = 0;
        pDesc->ToConsumeCommit = 0;
        ++pDesc;
    }

    DAT_145c01100.Cursor = 0;
    DAT_145c01100.Committed = 0;
    DAT_145c01100.Claimed = 0;

    return FUN_142936bcc(FUN_142bfde20);
}
}   // namespace f4m_142aee1e0

// @f4 0x142aee330
namespace f4m_142aee330 {
extern int DAT_143846b70;
extern int DAT_143846b80;
extern int DAT_143846b8c;
extern int DAT_143846b98;
extern int DAT_143846ba4;
extern int DAT_143846bb0;
extern int DAT_143846bbc;

int FUN_142aee330()
{
    DAT_143846b80 = DAT_143846b70;
    DAT_143846b8c = DAT_143846b70;
    DAT_143846b98 = DAT_143846b70;
    DAT_143846ba4 = DAT_143846b70;
    DAT_143846bb0 = DAT_143846b70;
    DAT_143846bbc = DAT_143846b70;
    return DAT_143846b70;
}
}   // namespace f4m_142aee330

// @f4 0x142aee360
namespace f4m_142aee360 {
void FUN_142bfde70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aee360()
{
    FUN_142936bcc(FUN_142bfde70);
}
}   // namespace f4m_142aee360

// @f4 0x142aee370
namespace f4m_142aee370 {
void FUN_142bfdea0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aee370()
{
    FUN_142936bcc(FUN_142bfdea0);
}
}   // namespace f4m_142aee370

// @f4 0x142aee380
namespace f4m_142aee380 {
void DAT_142bfdf00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142aee380()
{
    return FUN_142936bcc(DAT_142bfdf00);
}
}   // namespace f4m_142aee380

// @f4 0x142aee390
namespace f4m_142aee390 {
void DAT_142bfdf10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142aee390()
{
    return FUN_142936bcc(DAT_142bfdf10);
}
}   // namespace f4m_142aee390

// @f4 0x142aee3a0
namespace f4m_142aee3a0 {
void DAT_142bfdf20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142aee3a0()
{
    return FUN_142936bcc(DAT_142bfdf20);
}
}   // namespace f4m_142aee3a0

// @f4 0x142aee3d0
namespace f4m_142aee3d0 {
extern float DAT_145c05ecc;
extern float DAT_145c05e94;

// Derives one global setting from another at startup.
void FUN_142aee3d0()
{
    DAT_145c05e94 = DAT_145c05ecc * 10.0f;
}
}   // namespace f4m_142aee3d0

// @f4 0x142aee3f0
namespace f4m_142aee3f0 {
extern float DAT_145c05ecc;
extern float DAT_145c05e7c;

// Derives one global setting from another at startup.
void FUN_142aee3f0()
{
    DAT_145c05e7c = DAT_145c05ecc * 120.0f;
}
}   // namespace f4m_142aee3f0

// @f4 0x142aee410
namespace f4m_142aee410 {
extern float DAT_145c05ecc;
extern float DAT_145c05ea8;

// Derives one global setting from another at startup.
void FUN_142aee410()
{
    DAT_145c05ea8 = DAT_145c05ecc * 135.0f;
}
}   // namespace f4m_142aee410

// @f4 0x142aee430
namespace f4m_142aee430 {
extern float DAT_145c05ecc;
extern float DAT_145c05eac;

// Derives one global setting from another at startup.
void FUN_142aee430()
{
    DAT_145c05eac = DAT_145c05ecc * 150.0f;
}
}   // namespace f4m_142aee430

// @f4 0x142aee450
namespace f4m_142aee450 {
extern float DAT_145c05ecc;
extern float DAT_145c05e88;

// Derives one global setting from another at startup.
void FUN_142aee450()
{
    DAT_145c05e88 = DAT_145c05ecc * 15.0f;
}
}   // namespace f4m_142aee450

// @f4 0x142aee470
namespace f4m_142aee470 {
extern float DAT_145c05ecc;
extern float DAT_145c05e8c;

// Derives one global setting from another at startup.
void FUN_142aee470()
{
    DAT_145c05e8c = DAT_145c05ecc * 180.0f;
}
}   // namespace f4m_142aee470

// @f4 0x142aee490
namespace f4m_142aee490 {
extern float DAT_143847040;
extern float DAT_145c05ecc;

void FUN_142aee490()
{
    DAT_145c05ecc = DAT_143847040;
}
}   // namespace f4m_142aee490

// @f4 0x142aee4b0
namespace f4m_142aee4b0 {
extern float DAT_145c05ecc;
extern float DAT_145c05e90;

// Derives one global setting from another at startup.
void FUN_142aee4b0()
{
    DAT_145c05e90 = DAT_145c05ecc * 270.0f;
}
}   // namespace f4m_142aee4b0

// @f4 0x142aee4d0
namespace f4m_142aee4d0 {
extern float DAT_145c05ecc;
extern float DAT_145c05e74;

// Derives one global setting from another at startup.
void FUN_142aee4d0()
{
    DAT_145c05e74 = DAT_145c05ecc * 30.0f;
}
}   // namespace f4m_142aee4d0

// @f4 0x142aee4f0
namespace f4m_142aee4f0 {
extern float DAT_145c05ecc;
extern float DAT_145c05ea0;

// Derives one global setting from another at startup.
void FUN_142aee4f0()
{
    DAT_145c05ea0 = DAT_145c05ecc * 360.0f;
}
}   // namespace f4m_142aee4f0

// @f4 0x142aee510
namespace f4m_142aee510 {
extern float DAT_145c05ecc;
extern float DAT_145c05e80;

// Derives one global setting from another at startup.
void FUN_142aee510()
{
    DAT_145c05e80 = DAT_145c05ecc * 45.0f;
}
}   // namespace f4m_142aee510

// @f4 0x142aee530
namespace f4m_142aee530 {
extern float DAT_145c05ecc;
extern float DAT_145c05e78;

// Derives one global setting from another at startup.
void FUN_142aee530()
{
    DAT_145c05e78 = DAT_145c05ecc * 5.0f;
}
}   // namespace f4m_142aee530

// @f4 0x142aee550
namespace f4m_142aee550 {
extern float DAT_145c05ecc;
extern float DAT_145c05e84;

// Derives one global setting from another at startup.
void FUN_142aee550()
{
    DAT_145c05e84 = DAT_145c05ecc * 60.0f;
}
}   // namespace f4m_142aee550

// @f4 0x142aee570
namespace f4m_142aee570 {
extern float DAT_145c05ecc;
extern float DAT_145c05ea4;

// Derives one global setting from another at startup.
void FUN_142aee570()
{
    DAT_145c05ea4 = DAT_145c05ecc * 75.0f;
}
}   // namespace f4m_142aee570

// @f4 0x142aee590
namespace f4m_142aee590 {
extern float DAT_145c05ecc;
extern float DAT_145c05e98;

// Derives one global setting from another at startup.
void FUN_142aee590()
{
    DAT_145c05e98 = DAT_145c05ecc * 90.0f;
}
}   // namespace f4m_142aee590

// @f4 0x142aee5b0
namespace f4m_142aee5b0 {
class BSFixedString;

extern BSFixedString DAT_145c08c88;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfdf60();

// src: The initializer's string literal supplies the name.
void InitializeCacheBufferFixedString()
{
    FUN_141b41d40(&DAT_145c08c88, "CacheBuffer");
    FUN_142936bcc(FUN_142bfdf60);
}
}   // namespace f4m_142aee5b0

// @f4 0x142aee5e0
namespace f4m_142aee5e0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

struct ArrayPair_142aee5e0
{
    BSTArrayHeapAllocator_FUN_141b10fd0 allocator;
    BSTArrayBase_FUN_141b10d00 base;
};

struct Container_142aee5e0
{
    union {
        volatile uint64_t word;
        BSSpinLock lock;        // 0x00
    };
    ArrayPair_142aee5e0 a;      // 0x08
    ArrayPair_142aee5e0 b;      // 0x20
    ArrayPair_142aee5e0 c;      // 0x38
    bool flag;                  // 0x50
};

extern Container_142aee5e0 DAT_145c08c90;
void FUN_142bfdf70();
int FUN_142936bcc(void (*function)());

void FUN_142aee5e0()
{
    Container_142aee5e0* p = &DAT_145c08c90;
    p->lock.lockCount = 0;
    (void)p->word;
    new (&p->a) ArrayPair_142aee5e0();
    new (&p->b) ArrayPair_142aee5e0();
    new (&p->c) ArrayPair_142aee5e0();
    p->flag = false;
    FUN_142936bcc(FUN_142bfdf70);
}
}   // namespace f4m_142aee5e0

// @f4 0x142aee6b0
namespace f4m_142aee6b0 {
extern float DAT_145c08d4c;
extern float DAT_145c08d14;

// Derives one global setting from another at startup.
void FUN_142aee6b0()
{
    DAT_145c08d14 = DAT_145c08d4c * 10.0f;
}
}   // namespace f4m_142aee6b0

// @f4 0x142aee6d0
namespace f4m_142aee6d0 {
extern float DAT_145c08d4c;
extern float DAT_145c08cfc;

// Derives one global setting from another at startup.
void FUN_142aee6d0()
{
    DAT_145c08cfc = DAT_145c08d4c * 120.0f;
}
}   // namespace f4m_142aee6d0

// @f4 0x142aee6f0
namespace f4m_142aee6f0 {
extern float DAT_145c08d4c;
extern float DAT_145c08d28;

// Derives one global setting from another at startup.
void FUN_142aee6f0()
{
    DAT_145c08d28 = DAT_145c08d4c * 135.0f;
}
}   // namespace f4m_142aee6f0

// @f4 0x142aee710
namespace f4m_142aee710 {
extern float DAT_145c08d4c;
extern float DAT_145c08d2c;

// Derives one global setting from another at startup.
void FUN_142aee710()
{
    DAT_145c08d2c = DAT_145c08d4c * 150.0f;
}
}   // namespace f4m_142aee710

// @f4 0x142aee730
namespace f4m_142aee730 {
extern float DAT_145c08d4c;
extern float DAT_145c08d08;

// Derives one global setting from another at startup.
void FUN_142aee730()
{
    DAT_145c08d08 = DAT_145c08d4c * 15.0f;
}
}   // namespace f4m_142aee730

// @f4 0x142aee750
namespace f4m_142aee750 {
extern float DAT_145c08d4c;
extern float DAT_145c08d0c;

// Derives one global setting from another at startup.
void FUN_142aee750()
{
    DAT_145c08d0c = DAT_145c08d4c * 180.0f;
}
}   // namespace f4m_142aee750

// @f4 0x142aee770
namespace f4m_142aee770 {
extern float DAT_14384874c;
extern float DAT_145c08d4c;

void FUN_142aee770()
{
    DAT_145c08d4c = DAT_14384874c;
}
}   // namespace f4m_142aee770

// @f4 0x142aee790
namespace f4m_142aee790 {
extern float DAT_145c08d4c;
extern float DAT_145c08d10;

// Derives one global setting from another at startup.
void FUN_142aee790()
{
    DAT_145c08d10 = DAT_145c08d4c * 270.0f;
}
}   // namespace f4m_142aee790

// @f4 0x142aee7b0
namespace f4m_142aee7b0 {
extern float DAT_145c08d4c;
extern float DAT_145c08cf4;

// Derives one global setting from another at startup.
void FUN_142aee7b0()
{
    DAT_145c08cf4 = DAT_145c08d4c * 30.0f;
}
}   // namespace f4m_142aee7b0

// @f4 0x142aee7d0
namespace f4m_142aee7d0 {
extern float DAT_145c08d4c;
extern float DAT_145c08d20;

// Derives one global setting from another at startup.
void FUN_142aee7d0()
{
    DAT_145c08d20 = DAT_145c08d4c * 360.0f;
}
}   // namespace f4m_142aee7d0

// @f4 0x142aee7f0
namespace f4m_142aee7f0 {
extern float DAT_145c08d4c;
extern float DAT_145c08d00;

// Derives one global setting from another at startup.
void FUN_142aee7f0()
{
    DAT_145c08d00 = DAT_145c08d4c * 45.0f;
}
}   // namespace f4m_142aee7f0

// @f4 0x142aee810
namespace f4m_142aee810 {
extern float DAT_145c08d4c;
extern float DAT_145c08cf8;

// Derives one global setting from another at startup.
void FUN_142aee810()
{
    DAT_145c08cf8 = DAT_145c08d4c * 5.0f;
}
}   // namespace f4m_142aee810

// @f4 0x142aee830
namespace f4m_142aee830 {
extern float DAT_145c08d4c;
extern float DAT_145c08d04;

// Derives one global setting from another at startup.
void FUN_142aee830()
{
    DAT_145c08d04 = DAT_145c08d4c * 60.0f;
}
}   // namespace f4m_142aee830

// @f4 0x142aee850
namespace f4m_142aee850 {
extern float DAT_145c08d4c;
extern float DAT_145c08d24;

// Derives one global setting from another at startup.
void FUN_142aee850()
{
    DAT_145c08d24 = DAT_145c08d4c * 75.0f;
}
}   // namespace f4m_142aee850

// @f4 0x142aee870
namespace f4m_142aee870 {
extern float DAT_145c08d4c;
extern float DAT_145c08d18;

// Derives one global setting from another at startup.
void FUN_142aee870()
{
    DAT_145c08d18 = DAT_145c08d4c * 90.0f;
}
}   // namespace f4m_142aee870

// @f4 0x142aee890
namespace f4m_142aee890 {
extern float DAT_143848790;
extern float DAT_145c08d94;

void FUN_142aee890()
{
    DAT_145c08d94 = DAT_143848790;
}
}   // namespace f4m_142aee890

// @f4 0x142aee8b0
namespace f4m_142aee8b0 {
extern float DAT_145c08d94;
extern float DAT_145c08d90;

// Derives one global setting from another at startup.
void FUN_142aee8b0()
{
    DAT_145c08d90 = DAT_145c08d94 * 360.0f;
}
}   // namespace f4m_142aee8b0

// @f4 0x142aee8d0
namespace f4m_142aee8d0 {
extern float DAT_145c08d94;
extern float DAT_145c08d98;

// Derives one global setting from another at startup.
void FUN_142aee8d0()
{
    DAT_145c08d98 = DAT_145c08d94 * 90.0f;
}
}   // namespace f4m_142aee8d0

// @f4 0x142aee8f0
namespace f4m_142aee8f0 {
extern __m128 DAT_142c4c7e0;
extern __m128 DAT_142c66a90;
extern __m128 DAT_142c68f30;
extern __m128 DAT_142de1f50;
extern __m128 DAT_145c08db0;
extern __m128 DAT_145c08dc0;
extern __m128 DAT_145c08dd0;
extern __m128 DAT_145c08de0;

__m128 FUN_142aee8f0()
{
    DAT_145c08db0 = DAT_142c68f30;
    DAT_145c08de0 = DAT_142de1f50;
    DAT_145c08dc0 = DAT_142c4c7e0;
    DAT_145c08dd0 = DAT_142c66a90;
    return DAT_142de1f50;
}
}   // namespace f4m_142aee8f0

// @f4 0x142aee930
namespace f4m_142aee930 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_145c08e30;
extern float DAT_145c08e34;
extern float DAT_145c08e38;

void FUN_142aee930()
{
    DAT_145c08e30 = DAT_145c08da0;
    DAT_145c08e34 = DAT_145c08da4;
    DAT_145c08e38 = DAT_145c08da8;
}
}   // namespace f4m_142aee930

// @f4 0x142aee970
namespace f4m_142aee970 {
extern __declspec(align(16)) unsigned char g_145c08df0[];
extern __declspec(align(16)) unsigned char g_145c08e00[];
extern __declspec(align(16)) unsigned char g_145c08e10[];
extern __declspec(align(16)) unsigned char g_145c08e20[];

// Zeroes four aligned 16-byte globals and returns 0.0f.
// Q14: each zero is spelled differently so cl keeps three separate xorps registers (as in the original).
float FUN_142aee970(void)
{
    __m128 zA = _mm_setzero_ps();
    __m128 zB = _mm_set1_ps(0.0f);
    __m128 zC = _mm_set_ps(0.0f, 0.0f, 0.0f, 0.0f);
    *(__m128*)g_145c08df0 = zA;
    *(__m128*)g_145c08e00 = zB;
    *(__m128*)g_145c08e10 = zC;
    *(__m128*)g_145c08e20 = zA;
    return _mm_cvtss_f32(zA);
}
}   // namespace f4m_142aee970

// @f4 0x142aee9a0
namespace f4m_142aee9a0 {
extern unsigned char DAT_145c08e80[];
void FUN_141ba6400(void*, const char*, int);

void FUN_142aee9a0()
{
    FUN_141ba6400(DAT_145c08e80, "NiObject", 0);
}
}   // namespace f4m_142aee9a0

// @f4 0x142aee9c0
namespace f4m_142aee9c0 {
extern unsigned char DAT_145c08e78[];
void FUN_141bc5ea0(void*);

void FUN_142aee9c0()
{
    FUN_141bc5ea0(DAT_145c08e78);
}
}   // namespace f4m_142aee9c0

// @f4 0x142aee9d0
namespace f4m_142aee9d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c08e90;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiExtraData type by name.  src: STRING "NiExtraData"
void FUN_142aee9d0()
{
    FUN_141ba6400(&DAT_145c08e90, "NiExtraData", &DAT_145c08e80);
}
}   // namespace f4m_142aee9d0

// @f4 0x142aee9f0
namespace f4m_142aee9f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c08ea8;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiObjectNET type by name.  src: STRING "NiObjectNET"
void FUN_142aee9f0()
{
    FUN_141ba6400(&DAT_145c08ea8, "NiObjectNET", &DAT_145c08e80);
}
}   // namespace f4m_142aee9f0

// @f4 0x142aeea10
namespace f4m_142aeea10 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c08ec0;
extern TypeInfo DAT_145c08f38;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiNode type by name.  src: STRING "NiNode"
void FUN_142aeea10()
{
    FUN_141ba6400(&DAT_145c08ec0, "NiNode", &DAT_145c08f38);
}
}   // namespace f4m_142aeea10

// @f4 0x142aeea80
namespace f4m_142aeea80 {
class BSFixedString;

extern BSFixedString DAT_145c08ef8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfdfd0();

// src: The initializer's string literal supplies the name.
void InitializeGenericFixedString()
{
    FUN_141b41d40(&DAT_145c08ef8, "Generic");
    FUN_142936bcc(FUN_142bfdfd0);
}
}   // namespace f4m_142aeea80

// @f4 0x142aeeab0
namespace f4m_142aeeab0 {
class BSFixedString;

extern BSFixedString DAT_145c08f00;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bfdfe0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142aeeab0()
{
    FUN_141b41d40(&DAT_145c08f00, "Disabled");
    FUN_142936bcc(FUN_142bfdfe0);
}
}   // namespace f4m_142aeeab0

// @f4 0x142aeeae0
namespace f4m_142aeeae0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c08ee8;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGeometrySegmentData type by name.  src: STRING "BSGeometrySegmentData"
void FUN_142aeeae0()
{
    FUN_141ba6400(&DAT_145c08ee8, "BSGeometrySegmentData", &DAT_145c08e80);
}
}   // namespace f4m_142aeeae0

// @f4 0x142aeeb50
namespace f4m_142aeeb50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c08f18;
extern TypeInfo DAT_145c08ec0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFlattenedBoneTree type by name.  src: STRING "BSFlattenedBoneTree"
void FUN_142aeeb50()
{
    FUN_141ba6400(&DAT_145c08f18, "BSFlattenedBoneTree", &DAT_145c08ec0);
}
}   // namespace f4m_142aeeb50

// @f4 0x142aeec20
namespace f4m_142aeec20 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_145c08f50;
extern float DAT_145c08f54;
extern float DAT_145c08f58;

void FUN_142aeec20()
{
    DAT_145c08f50 = DAT_145c08da0;
    DAT_145c08f54 = DAT_145c08da4;
    DAT_145c08f58 = DAT_145c08da8;
}
}   // namespace f4m_142aeec20

// @f4 0x142aeec60
namespace f4m_142aeec60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c08f38;
extern TypeInfo DAT_145c08ea8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAVObject type by name.  src: STRING "NiAVObject"
void FUN_142aeec60()
{
    FUN_141ba6400(&DAT_145c08f38, "NiAVObject", &DAT_145c08ea8);
}
}   // namespace f4m_142aeec60

// @f4 0x142aeecd0
namespace f4m_142aeecd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c08f78;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTexture type by name.  src: STRING "NiTexture"
void FUN_142aeecd0()
{
    FUN_141ba6400(&DAT_145c08f78, "NiTexture", &DAT_145c08e80);
}
}   // namespace f4m_142aeecd0

// @f4 0x142aeecf0
namespace f4m_142aeecf0 {
extern unsigned char DAT_145c08f88[];
extern unsigned char DAT_142bfe030[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_142aeecf0()
{
    InitializeCriticalSection(&DAT_145c08f88);
    FUN_142936bcc((void (*)())&DAT_142bfe030);
}
}   // namespace f4m_142aeecf0

// @f4 0x142aeed20
namespace f4m_142aeed20 {
extern uint32_t DAT_145c08fbc;

void FUN_142aeed20()
{
    DAT_145c08fbc = 0;
}
}   // namespace f4m_142aeed20

// @f4 0x142aeed30
namespace f4m_142aeed30 {
void FUN_142bfe040();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aeed30()
{
    FUN_142936bcc(FUN_142bfe040);
}
}   // namespace f4m_142aeed30

// @f4 0x142aeed40
namespace f4m_142aeed40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c08fe8;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTimeController type by name.  src: STRING "NiTimeController"
void FUN_142aeed40()
{
    FUN_141ba6400(&DAT_145c08fe8, "NiTimeController", &DAT_145c08e80);
}
}   // namespace f4m_142aeed40

// @f4 0x142aeedb0
namespace f4m_142aeedb0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c09000;
extern TypeInfo DAT_145c08ec0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSwitchNode type by name.  src: STRING "NiSwitchNode"
void FUN_142aeedb0()
{
    FUN_141ba6400(&DAT_145c09000, "NiSwitchNode", &DAT_145c08ec0);
}
}   // namespace f4m_142aeedb0

// @f4 0x142aeee20
namespace f4m_142aeee20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c09018;
extern TypeInfo DAT_145c0a148;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPointLight type by name.  src: STRING "NiPointLight"
void FUN_142aeee20()
{
    FUN_141ba6400(&DAT_145c09018, "NiPointLight", &DAT_145c0a148);
}
}   // namespace f4m_142aeee20

// @f4 0x142aeeee0
namespace f4m_142aeeee0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a058;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiStringExtraData type by name.  src: STRING "NiStringExtraData"
void FUN_142aeeee0()
{
    FUN_141ba6400(&DAT_145c0a058, "NiStringExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142aeeee0

// @f4 0x142aeef00
namespace f4m_142aeef00 {
class BSFixedString;

extern BSFixedString DAT_145c0a080;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfe050();

// src: The initializer's string literal supplies the name.
void InitializeBSPosDataFixedString()
{
    FUN_141b41d40(&DAT_145c0a080, "BSPosData");
    FUN_142936bcc(FUN_142bfe050);
}
}   // namespace f4m_142aeef00

// @f4 0x142aeef30
namespace f4m_142aeef30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a070;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPositionData type by name.  src: STRING "BSPositionData"
void FUN_142aeef30()
{
    FUN_141ba6400(&DAT_145c0a070, "BSPositionData", &DAT_145c08e90);
}
}   // namespace f4m_142aeef30

// @f4 0x142aeefa0
namespace f4m_142aeefa0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145c0a088;
extern TypeInfo DAT_145c08ea8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiProperty type by name.  src: STRING "NiProperty"
void FUN_142aeefa0()
{
    FUN_141ba6400(&DAT_145c0a088, "NiProperty", &DAT_145c08ea8);
}
}   // namespace f4m_142aeefa0

// @f4 0x142aeefc0
namespace f4m_142aeefc0 {
// Run-time type information of a Gamebryo class: its name and the information of its base class.
struct NiRTTI;

NiRTTI* FUN_141ba6400(NiRTTI* rtti, const char* name, const NiRTTI* baseRTTI);

// NiAlphaProperty's type information (the object NiAlphaProperty::GetRTTI returns), and its base class's.
extern NiRTTI DAT_145c0a0a0;
extern NiRTTI DAT_145c0a088;

// Static initializer of the NiAlphaProperty type information.
void FUN_142aeefc0()
{
    FUN_141ba6400(&DAT_145c0a0a0, "NiAlphaProperty", &DAT_145c0a088);
}
}   // namespace f4m_142aeefc0

// @f4 0x142aeefe0
namespace f4m_142aeefe0 {
void FUN_142bfe060();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aeefe0()
{
    FUN_142936bcc(FUN_142bfe060);
}
}   // namespace f4m_142aeefe0
