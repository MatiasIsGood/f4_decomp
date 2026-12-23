// src/f4staging/f4blk_142040000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14204c030
namespace f4m_14204c030 {
extern int DAT_146577af8;
extern unsigned char DAT_146577af0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00ee0();

void* FUN_14204c030()
{
    if ((DAT_146577af8 & 1) == 0)
    {
        DAT_146577af8 = DAT_146577af8 | 1;
        FUN_141b41d40(DAT_146577af0, "QuantityData");
        FUN_142936bcc(FUN_142c00ee0);
    }
    return DAT_146577af0;
}
}   // namespace f4m_14204c030

// @f4 0x14204c090
namespace f4m_14204c090 {
extern int DAT_146577b08;
extern unsigned char DAT_146577b00[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00ef0();

void* FUN_14204c090()
{
    if ((DAT_146577b08 & 1) == 0)
    {
        DAT_146577b08 = DAT_146577b08 | 1;
        FUN_141b41d40(DAT_146577b00, "QuantityMenu");
        FUN_142936bcc(FUN_142c00ef0);
    }
    return DAT_146577b00;
}
}   // namespace f4m_14204c090

// @f4 0x14204c0f0
namespace f4m_14204c0f0 {
extern int DAT_146577b18;
extern unsigned char DAT_146577b10[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00f00();

void* FUN_14204c0f0()
{
    if ((DAT_146577b18 & 1) == 0)
    {
        DAT_146577b18 = DAT_146577b18 | 1;
        FUN_141b41d40(DAT_146577b10, "RaceSexMenu");
        FUN_142936bcc(FUN_142c00f00);
    }
    return DAT_146577b10;
}
}   // namespace f4m_14204c0f0

// @f4 0x14204c150
namespace f4m_14204c150 {
extern int DAT_146577b28;
extern unsigned char DAT_146577b20[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00f10();

void* FUN_14204c150()
{
    if ((DAT_146577b28 & 1) == 0)
    {
        DAT_146577b28 = DAT_146577b28 | 1;
        FUN_141b41d40(DAT_146577b20, "RefreshMenu");
        FUN_142936bcc(FUN_142c00f10);
    }
    return DAT_146577b20;
}
}   // namespace f4m_14204c150

// @f4 0x14204c1b0
namespace f4m_14204c1b0 {
extern int DAT_146577b38;
extern unsigned char DAT_146577b30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00f30();

void* FUN_14204c1b0()
{
    if ((DAT_146577b38 & 1) == 0)
    {
        DAT_146577b38 = DAT_146577b38 | 1;
        FUN_141b41d40(DAT_146577b30, "ScopeMenu");
        FUN_142936bcc(FUN_142c00f30);
    }
    return DAT_146577b30;
}
}   // namespace f4m_14204c1b0

// @f4 0x14204c210
namespace f4m_14204c210 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_146577b40;
extern uint32_t DAT_146577b48;
void DAT_142c00f40();
int FUN_142936bcc(void (*cleanup)());
FixedString* FUN_141b41d40(FixedString* string, const char* text);

const FixedString* FUN_14204c210()
{
    if (!(DAT_146577b48 & 1))
    {
        DAT_146577b48 |= 1;
        FUN_141b41d40(&DAT_146577b40, "ShowJournal");
        FUN_142936bcc(DAT_142c00f40);
    }
    return &DAT_146577b40;
}
}   // namespace f4m_14204c210

// @f4 0x14204c270
namespace f4m_14204c270 {
extern int DAT_146577b58;
extern unsigned char DAT_146577b50[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00f50();

void* FUN_14204c270()
{
    if ((DAT_146577b58 & 1) == 0)
    {
        DAT_146577b58 = DAT_146577b58 | 1;
        FUN_141b41d40(DAT_146577b50, "SitWaitMenu");
        FUN_142936bcc(FUN_142c00f50);
    }
    return DAT_146577b50;
}
}   // namespace f4m_14204c270

// @f4 0x14204c2d0
namespace f4m_14204c2d0 {
extern int DAT_146577b68;
extern unsigned char DAT_146577b60[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00f60();

void* FUN_14204c2d0()
{
    if ((DAT_146577b68 & 1) == 0)
    {
        DAT_146577b68 = DAT_146577b68 | 1;
        FUN_141b41d40(DAT_146577b60, "SleepWaitMenu");
        FUN_142936bcc(FUN_142c00f60);
    }
    return DAT_146577b60;
}
}   // namespace f4m_14204c2d0

// @f4 0x14204c330
namespace f4m_14204c330 {
extern int DAT_146577b78;
extern unsigned char DAT_146577b70[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00f70();

void* FUN_14204c330()
{
    if ((DAT_146577b78 & 1) == 0)
    {
        DAT_146577b78 = DAT_146577b78 | 1;
        FUN_141b41d40(DAT_146577b70, "SoundMenuCancel");
        FUN_142936bcc(FUN_142c00f70);
    }
    return DAT_146577b70;
}
}   // namespace f4m_14204c330

// @f4 0x14204c390
namespace f4m_14204c390 {
extern int DAT_146577b88;
extern unsigned char DAT_146577b80[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00f80();

void* FUN_14204c390()
{
    if ((DAT_146577b88 & 1) == 0)
    {
        DAT_146577b88 = DAT_146577b88 | 1;
        FUN_141b41d40(DAT_146577b80, "SoundMenuOK");
        FUN_142936bcc(FUN_142c00f80);
    }
    return DAT_146577b80;
}
}   // namespace f4m_14204c390

// @f4 0x14204c3f0
namespace f4m_14204c3f0 {
extern int DAT_146577b98;
extern unsigned char DAT_146577b90[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00f20();

void* FUN_14204c3f0()
{
    if ((DAT_146577b98 & 1) == 0)
    {
        DAT_146577b98 = DAT_146577b98 | 1;
        FUN_141b41d40(DAT_146577b90, "SPECIALMenu");
        FUN_142936bcc(FUN_142c00f20);
    }
    return DAT_146577b90;
}
}   // namespace f4m_14204c3f0

// @f4 0x14204c450
namespace f4m_14204c450 {
extern int DAT_146577ba8;
extern unsigned char DAT_146577ba0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00f90();

void* FUN_14204c450()
{
    if ((DAT_146577ba8 & 1) == 0)
    {
        DAT_146577ba8 = DAT_146577ba8 | 1;
        FUN_141b41d40(DAT_146577ba0, "StatsMenu");
        FUN_142936bcc(FUN_142c00f90);
    }
    return DAT_146577ba0;
}
}   // namespace f4m_14204c450

// @f4 0x14204c4b0
namespace f4m_14204c4b0 {
extern int DAT_146577bb8;
extern unsigned char DAT_146577bb0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00fa0();

void* FUN_14204c4b0()
{
    if ((DAT_146577bb8 & 1) == 0)
    {
        DAT_146577bb8 = DAT_146577bb8 | 1;
        FUN_141b41d40(DAT_146577bb0, "StreamingInstallMenu");
        FUN_142936bcc(FUN_142c00fa0);
    }
    return DAT_146577bb0;
}
}   // namespace f4m_14204c4b0

// @f4 0x14204c510
namespace f4m_14204c510 {
extern int DAT_146577bc8;
extern unsigned char DAT_146577bc0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00fb0();

void* FUN_14204c510()
{
    if ((DAT_146577bc8 & 1) == 0)
    {
        DAT_146577bc8 = DAT_146577bc8 | 1;
        FUN_141b41d40(DAT_146577bc0, "TerminalHolotapeMenu");
        FUN_142936bcc(FUN_142c00fb0);
    }
    return DAT_146577bc0;
}
}   // namespace f4m_14204c510

// @f4 0x14204c570
namespace f4m_14204c570 {
extern int DAT_146577bd8;
extern unsigned char DAT_146577bd0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00fc0();

void* FUN_14204c570()
{
    if ((DAT_146577bd8 & 1) == 0)
    {
        DAT_146577bd8 = DAT_146577bd8 | 1;
        FUN_141b41d40(DAT_146577bd0, "TerminalMenu");
        FUN_142936bcc(FUN_142c00fc0);
    }
    return DAT_146577bd0;
}
}   // namespace f4m_14204c570

// @f4 0x14204c5d0
namespace f4m_14204c5d0 {
extern int DAT_146577be8;
extern unsigned char DAT_146577be0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00fd0();

void* FUN_14204c5d0()
{
    if ((DAT_146577be8 & 1) == 0)
    {
        DAT_146577be8 = DAT_146577be8 | 1;
        FUN_141b41d40(DAT_146577be0, "TerminalRenderOverride");
        FUN_142936bcc(FUN_142c00fd0);
    }
    return DAT_146577be0;
}
}   // namespace f4m_14204c5d0

// @f4 0x14204c630
namespace f4m_14204c630 {
extern int DAT_146577bf8;
extern unsigned char DAT_146577bf0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00ff0();

void* FUN_14204c630()
{
    if ((DAT_146577bf8 & 1) == 0)
    {
        DAT_146577bf8 = DAT_146577bf8 | 1;
        FUN_141b41d40(DAT_146577bf0, "TextureWidget");
        FUN_142936bcc(FUN_142c00ff0);
    }
    return DAT_146577bf0;
}
}   // namespace f4m_14204c630

// @f4 0x14204c690
namespace f4m_14204c690 {
extern int DAT_146577c08;
extern unsigned char DAT_146577c00[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00fe0();

void* FUN_14204c690()
{
    if ((DAT_146577c08 & 1) == 0)
    {
        DAT_146577c08 = DAT_146577c08 | 1;
        FUN_141b41d40(DAT_146577c00, "TextWidget");
        FUN_142936bcc(FUN_142c00fe0);
    }
    return DAT_146577c00;
}
}   // namespace f4m_14204c690

// @f4 0x14204c6f0
namespace f4m_14204c6f0 {
extern int DAT_146577c18;
extern unsigned char DAT_146577c10[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c01000();

void* FUN_14204c6f0()
{
    if ((DAT_146577c18 & 1) == 0)
    {
        DAT_146577c18 = DAT_146577c18 | 1;
        FUN_141b41d40(DAT_146577c10, "TitleSequenceMenu");
        FUN_142936bcc(FUN_142c01000);
    }
    return DAT_146577c10;
}
}   // namespace f4m_14204c6f0

// @f4 0x14204c750
namespace f4m_14204c750 {
extern int DAT_146577c28;
extern unsigned char DAT_146577c20[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c01010();

void* FUN_14204c750()
{
    if ((DAT_146577c28 & 1) == 0)
    {
        DAT_146577c28 = DAT_146577c28 | 1;
        FUN_141b41d40(DAT_146577c20, "TopMenu");
        FUN_142936bcc(FUN_142c01010);
    }
    return DAT_146577c20;
}
}   // namespace f4m_14204c750

// @f4 0x14204c7b0
namespace f4m_14204c7b0 {
// Lazily builds the static "TutorialMenu" name string and returns it.
// src: string "TutorialMenu"
extern unsigned int DAT_146577c38;
extern void* DAT_146577c30;
extern "C" void DAT_142c01020();
void FUN_141b41d40(void** str, const char* text);
int FUN_142936bcc(void (*fn)());

void** FUN_14204c7b0()
{
    if (!(DAT_146577c38 & 1)) {
        DAT_146577c38 |= 1;
        FUN_141b41d40(&DAT_146577c30, "TutorialMenu");
        FUN_142936bcc(DAT_142c01020);
    }
    return &DAT_146577c30;
}
}   // namespace f4m_14204c7b0

// @f4 0x14204c810
namespace f4m_14204c810 {
extern int DAT_146577c48;
extern unsigned char DAT_146577c40[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c01030();

void* FUN_14204c810()
{
    if ((DAT_146577c48 & 1) == 0)
    {
        DAT_146577c48 = DAT_146577c48 | 1;
        FUN_141b41d40(DAT_146577c40, "TweenMenu");
        FUN_142936bcc(FUN_142c01030);
    }
    return DAT_146577c40;
}
}   // namespace f4m_14204c810

// @f4 0x14204c870
namespace f4m_14204c870 {
extern int DAT_146577c58;
extern unsigned char DAT_146577c50[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c01040();

void* FUN_14204c870()
{
    if ((DAT_146577c58 & 1) == 0)
    {
        DAT_146577c58 = DAT_146577c58 | 1;
        FUN_141b41d40(DAT_146577c50, "VATSMenu");
        FUN_142936bcc(FUN_142c01040);
    }
    return DAT_146577c50;
}
}   // namespace f4m_14204c870

// @f4 0x14204c8d0
namespace f4m_14204c8d0 {
extern int DAT_146577c68;
extern unsigned char DAT_146577c60[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c01050();

void* FUN_14204c8d0()
{
    if ((DAT_146577c68 & 1) == 0)
    {
        DAT_146577c68 = DAT_146577c68 | 1;
        FUN_141b41d40(DAT_146577c60, "VertibirdMenu");
        FUN_142936bcc(FUN_142c01050);
    }
    return DAT_146577c60;
}
}   // namespace f4m_14204c8d0

// @f4 0x14204c930
namespace f4m_14204c930 {
extern int DAT_146577c78;
extern unsigned char DAT_146577c70[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c01060();

void* FUN_14204c930()
{
    if ((DAT_146577c78 & 1) == 0)
    {
        DAT_146577c78 = DAT_146577c78 | 1;
        FUN_141b41d40(DAT_146577c70, "VignetteMenu");
        FUN_142936bcc(FUN_142c01060);
    }
    return DAT_146577c70;
}
}   // namespace f4m_14204c930

// @f4 0x14204c990
namespace f4m_14204c990 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_146577c80;
extern uint32_t DAT_146577c88;

void FUN_141b41d40(FixedString* destination, const char* text);
void FUN_142c01070();
int FUN_142936bcc(void (*cleanup)());
FixedString* FUN_14204c990()
{
    if (!(DAT_146577c88 & 1u))
    {
        DAT_146577c88 |= 1u;
        FUN_141b41d40(&DAT_146577c80, "VoiceHolotape");
        FUN_142936bcc(FUN_142c01070);
    }
    return &DAT_146577c80;
}
}   // namespace f4m_14204c990

// @f4 0x14204c9f0
namespace f4m_14204c9f0 {
extern int DAT_146577c98;
extern unsigned char DAT_146577c90[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c01090();

void* FUN_14204c9f0()
{
    if ((DAT_146577c98 & 1) == 0)
    {
        DAT_146577c98 = DAT_146577c98 | 1;
        FUN_141b41d40(DAT_146577c90, "Workshop_CaravanMenu");
        FUN_142936bcc(FUN_142c01090);
    }
    return DAT_146577c90;
}
}   // namespace f4m_14204c9f0

// @f4 0x14204ca50
namespace f4m_14204ca50 {
extern int DAT_146577ca8;
extern unsigned char DAT_146577ca0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c01080();

void* FUN_14204ca50()
{
    if ((DAT_146577ca8 & 1) == 0)
    {
        DAT_146577ca8 = DAT_146577ca8 | 1;
        FUN_141b41d40(DAT_146577ca0, "WorkshopMenu");
        FUN_142936bcc(FUN_142c01080);
    }
    return DAT_146577ca0;
}
}   // namespace f4m_14204ca50

// @f4 0x14204cab0
namespace f4m_14204cab0 {
extern int DAT_146577cb8;
extern unsigned char DAT_146577cb0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00ae0();

void* FUN_14204cab0()
{
    if ((DAT_146577cb8 & 1) == 0)
    {
        DAT_146577cb8 = DAT_146577cb8 | 1;
        FUN_141b41d40(DAT_146577cb0, "BackgroundScreenModel");
        FUN_142936bcc(FUN_142c00ae0);
    }
    return DAT_146577cb0;
}
}   // namespace f4m_14204cab0

// @f4 0x14204cb10
namespace f4m_14204cb10 {
// The function installs the object as the current one, seeds its state word and
// constructs the trailing array, then clears the lock state that follows it.

extern void* DAT_1458d0ac8;
void FUN_141b10d00(void* object);

union LockState {
    BSSpinLock lock;
    volatile uint64_t combined;
};

struct TrackedObject {
    int32_t unused00;                                // +0x00
    int32_t unused04;                                // +0x04
    int32_t state;                                   // +0x08
    int32_t unused0C;                                // +0x0c
    __declspec(align(0x200)) int32_t unused200;      // +0x200
    int32_t unused204;                               // +0x204
    int32_t unused208;                               // +0x208
    int32_t unused20C;                               // +0x20c
    BSTArrayBase items;                              // +0x210
    __declspec(align(8)) LockState lockState;        // +0x218
};

TrackedObject* FUN_14204cb10(TrackedObject* self)
{
    DAT_1458d0ac8 = self;
    self->state = 0x80000000;
    FUN_141b10d00(&self->items);
    self->lockState.lock.owningThread = 0;
    self->lockState.lock.lockCount = 0;
    (void)self->lockState.combined;
    return self;
}
}   // namespace f4m_14204cb10

// @f4 0x14204cb60
namespace f4m_14204cb60 {
extern "C" void FUN_142047660(void* arg1);

extern "C" {
    extern uint64_t DAT_1458d0ac8;
}

extern "C" void FUN_14204cb60(void* self)
{
    
    
    
    
    
    FUN_142047660((uint8_t*)self + 8);
    DAT_1458d0ac8 = 0;
}
}   // namespace f4m_14204cb60

// @f4 0x14204cc90
namespace f4m_14204cc90 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_14204cc90
{
    explicit BSAutoLock_14204cc90(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_14204cc90() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Request_14204cc90
{
    void* source;
    uint32_t value;
    bool result;
};

struct Queue_14204cc90
{
    void FUN_14204d1f0(Request_14204cc90* request) throw();
};

struct Owner_14204cc90
{
    char pad00[8];
    Queue_14204cc90 queue;      // 0x08
    char pad09[0x218 - 9];
    BSSpinLock lock;            // 0x218

    bool FUN_14204cc90(void* source, uint32_t value);
};

bool Owner_14204cc90::FUN_14204cc90(void* source, uint32_t value)
{
    Request_14204cc90 request;
    {
        BSAutoLock_14204cc90 guard(&lock);
        request.source = source;
        request.value = value;
        request.result = false;
        queue.FUN_14204d1f0(&request);
    }
    return request.result;
}
}   // namespace f4m_14204cc90

// @f4 0x14204cfb0
namespace f4m_14204cfb0 {
extern "C" void FUN_14204d1f0(void* self, void* key);

struct Key_14204cfb0 {
    void* ptr;
    uint32_t value;
    uint8_t flag;
};

extern "C" bool FUN_14204cfb0(uint8_t** self, void* arg)
{
    uint32_t* src = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    Key_14204cfb0 key;
    key.ptr = arg;
    key.value = *src;
    key.flag = 0;
    FUN_14204d1f0(reinterpret_cast<uint8_t*>(self[3]) + 8, &key);
    *self[0] = key.flag;
    return *self[0] == 0;
}
}   // namespace f4m_14204cfb0
