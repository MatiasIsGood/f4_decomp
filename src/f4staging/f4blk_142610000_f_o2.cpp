// src/f4staging/f4blk_142610000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <new>
#include <string.h>
#include <intrin.h>
#include <type_traits>
#include <algorithm>
#include <atomic>

// @f4 0x14261f040
namespace f4m_14261f040 {
// Whether the channel's messages are written.  src: reasoned name
extern bool DAT_1438b09dd;
// The channel's id.  src: reasoned name
extern int32_t DAT_1438b09e0;

// Writes one formatted message to a log channel.  src: reasoned name
void FUN_1425a7430(int32_t level, int32_t channel, const char* channelName, const char* format, va_list args);

// Logs a formatted message on the "BDK Network" channel when it is enabled.  src: STRING "BDK Network"
void FUN_14261f040(int32_t level, const char* format, ...)
{
    if (DAT_1438b09dd) {
        va_list args;
        va_start(args, format);
        FUN_1425a7430(level, DAT_1438b09e0, "BDK Network", format, args);
    }
}
}   // namespace f4m_14261f040

// @f4 0x14261f080
namespace f4m_14261f080 {
extern "C" { extern void* const DAT_1465a34b8; }
struct H { void* m_inner; };
struct B { void* m_val; };
struct C { unsigned int m_val; };
struct D { void* m_val; };
struct E { void* m_val; };
// src: reasoned
namespace FUN_1425de040 { struct Obj { Obj(void*, void*, unsigned long long, void*, void*); }; }
void* FUN_14261f080(H* h, B* b, C* c, D* d, E* e) {
  return new (((void* (*)(size_t))DAT_1465a34b8)(0x30)) FUN_1425de040::Obj(h->m_inner ? (char*)h->m_inner + 0x148 : 0, b->m_val, (unsigned long long)c->m_val, d->m_val, e->m_val);
}
}   // namespace f4m_14261f080

// @f4 0x14261f140
namespace f4m_14261f140 {
struct Storage_14261f140
{
    Storage_14261f140() { memset(this, 0, offsetof(Storage_14261f140, owned) + sizeof(owned)); current = begin; }
    ~Storage_14261f140();

    char* begin;        // 0x00
    char* current;      // 0x08
    char* limit;        // 0x10
    char* end;          // 0x18
    bool owned;         // 0x20
};

struct Buffer_14261f140
{
    Buffer_14261f140(const char* string);

    Storage_14261f140 storage;
};

size_t FUN_14259b760(const char* string);
void FUN_142620720(Buffer_14261f140* buffer, const char* data, size_t size);

Buffer_14261f140::Buffer_14261f140(const char* string)
{
    FUN_142620720(this, string, FUN_14259b760(string) + 1);
}
}   // namespace f4m_14261f140

// @f4 0x14261f1a0
namespace f4m_14261f1a0 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
};

struct Obj_14261f1a0
{
    Obj_14261f1a0();
    void FUN_14261f610();

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

Obj_14261f1a0::Obj_14261f1a0() : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    FUN_14261f610();
}

}   // namespace f4m_14261f1a0

// @f4 0x14261f1f0
namespace f4m_14261f1f0 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
};

struct Obj_14261f1f0
{
    Obj_14261f1f0();
    void FUN_14261f610();

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

Obj_14261f1f0::Obj_14261f1f0() : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    FUN_14261f610();
}

}   // namespace f4m_14261f1f0

// @f4 0x14261f260
namespace f4m_14261f260 {
extern unsigned char DAT_143052598[];
extern unsigned char DAT_1430525f8[];
extern unsigned char DAT_143052608[];
extern unsigned char DAT_143052628[];
void FUN_14267d1c0(__int64);
void FUN_14269e430(__int64, __int64, __int64, __int64, __int64, __int64, __int64);

struct M0_14261f260_FUN_14269e660 { __int64 d[1]; M0_14261f260_FUN_14269e660(__int64 p0, __int64 p1, __int64 p2, __int64 p3, __int64 p4, __int64 p5) { FUN_14269e430((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_14261f260_FUN_14269e660(); };
struct C_14261f260 {
    M0_14261f260_FUN_14269e660 m0;
    unsigned char pad8[16];
    __int64 f18;
    unsigned char pad20[256];
    __int64 f120;
    unsigned char pad128[32];
    __int64 f148;
    unsigned char pad150[624];
    int f3c0;
    unsigned char pad3c4[28];
    __int64 f3e0;
    __int64 f3e8;
    unsigned char f3f0;
    C_14261f260(__int64 arg1, __int64 arg2, __int64 arg3, __int64 arg4, __int64 arg5, __int64 arg6);
};
C_14261f260::C_14261f260(__int64 arg1, __int64 arg2, __int64 arg3, __int64 arg4, __int64 arg5, __int64 arg6)
    : m0(arg1, arg2, arg3, arg4, arg5, arg6)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143052598;
    f18 = (__int64)DAT_1430525f8;
    f120 = (__int64)DAT_143052608;
    f148 = (__int64)DAT_143052628;
    f3c0 = 1;
    FUN_14267d1c0(self + 968);
    f3e0 = 0;
    f3e8 = 0;
    f3f0 = 0;
    _InterlockedExchange((long*)((char*)self + 0x3f4), (long)0);
    _InterlockedExchange((long*)((char*)self + 0x3f8), (long)0);
    _InterlockedExchange((long*)((char*)self + 0x3fc), (long)0);
}
}   // namespace f4m_14261f260

// @f4 0x14261f320
namespace f4m_14261f320 {
extern unsigned char DAT_143052598[];
extern unsigned char DAT_1430525f8[];
extern unsigned char DAT_143052608[];
extern unsigned char DAT_143052628[];
extern unsigned char DAT_14306bc58[];
void FUN_14267d1c0(__int64);
void FUN_14269e430(__int64, __int64, __int64, __int64, __int64, __int64, __int64);

struct M0_14261f320_FUN_14269e660 { __int64 d[1]; M0_14261f320_FUN_14269e660(__int64 p0, __int64 p1, __int64 p2, __int64 p3, __int64 p4, __int64 p5) { FUN_14269e430((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_14261f320_FUN_14269e660(); };
struct C_14261f320 {
    M0_14261f320_FUN_14269e660 m0;
    unsigned char pad8[16];
    __int64 f18;
    unsigned char pad20[256];
    __int64 f120;
    unsigned char pad128[32];
    __int64 f148;
    unsigned char pad150[624];
    int f3c0;
    unsigned char pad3c4[28];
    __int64 f3e0;
    __int64 f3e8;
    unsigned char f3f0;
    C_14261f320(__int64 arg1, __int64 arg2, __int64 arg3, __int64 arg4, __int64 arg5);
};
C_14261f320::C_14261f320(__int64 arg1, __int64 arg2, __int64 arg3, __int64 arg4, __int64 arg5)
    : m0(arg1, arg2, arg3, *(__int64*)DAT_14306bc58, arg4, arg5)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143052598;
    f18 = (__int64)DAT_1430525f8;
    f120 = (__int64)DAT_143052608;
    f148 = (__int64)DAT_143052628;
    f3c0 = 1;
    FUN_14267d1c0(self + 968);
    f3e0 = 0;
    f3e8 = 0;
    f3f0 = 0;
    _InterlockedExchange((long*)((char*)self + 0x3f4), (long)0);
    _InterlockedExchange((long*)((char*)self + 0x3f8), (long)0);
    _InterlockedExchange((long*)((char*)self + 0x3fc), (long)0);
}
}   // namespace f4m_14261f320

// @f4 0x14261f3e0
namespace f4m_14261f3e0 {
extern void (*DAT_1465a34c0)(void* storage);

struct BufferRange
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* allocationEnd;

    void FUN_14261f3e0();
};

void BufferRange::FUN_14261f3e0()
{
    if (begin)
    {
        DAT_1465a34c0(begin);
        begin = 0;
        end = 0;
        allocationEnd = 0;
    }
}
}   // namespace f4m_14261f3e0

// @f4 0x14261f410
namespace f4m_14261f410 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14261f410(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14261f410

// @f4 0x14261f440
namespace f4m_14261f440 {
extern char DAT_143052598[],DAT_1430525f8[],DAT_143052608[],DAT_143052628[];
extern void FUN_1425fc630(void*);
extern void FUN_14267d240(void*);
extern void FUN_14267d1d0(void*);
extern void FUN_14269e660(void*);
struct OperationView {void* vtable; unsigned __int64 field08,field10,field18,field20;};
struct DownloaderStorage {void* jobVtable; __int64 field08; unsigned __int64 field10; void* collectionVtable; unsigned __int64 field020; unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; OperationView operation; void* downloaderVtable; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; unsigned __int64 field198; unsigned __int64 field1a0; unsigned __int64 field1a8; unsigned __int64 field1b0; unsigned __int64 field1b8; unsigned __int64 field1c0; unsigned __int64 field1c8; unsigned __int64 field1d0; unsigned __int64 field1d8; unsigned __int64 field1e0; unsigned __int64 field1e8; unsigned __int64 field1f0; unsigned __int64 field1f8; unsigned __int64 field200; unsigned __int64 field208; unsigned __int64 field210; unsigned __int64 field218; unsigned __int64 field220; unsigned __int64 field228; unsigned __int64 field230; unsigned __int64 field238; unsigned __int64 field240; unsigned __int64 field248; unsigned __int64 field250; unsigned __int64 field258; unsigned __int64 field260; unsigned __int64 field268; unsigned __int64 field270; unsigned __int64 field278; unsigned __int64 field280; unsigned __int64 field288; unsigned __int64 field290; unsigned __int64 field298; unsigned __int64 field2a0; unsigned __int64 field2a8; unsigned __int64 field2b0; unsigned __int64 field2b8; unsigned __int64 field2c0; unsigned __int64 field2c8; unsigned __int64 field2d0; unsigned __int64 field2d8; unsigned __int64 field2e0; unsigned __int64 field2e8; unsigned __int64 field2f0; unsigned __int64 field2f8; unsigned __int64 field300; unsigned __int64 field308; unsigned __int64 field310; unsigned __int64 field318; unsigned __int64 field320; unsigned __int64 field328; unsigned __int64 field330; unsigned __int64 field338; unsigned __int64 field340; unsigned __int64 field348; unsigned __int64 field350; unsigned __int64 field358; unsigned __int64 field360; unsigned __int64 field368; unsigned __int64 field370; unsigned __int64 field378; unsigned __int64 field380; unsigned __int64 field388; unsigned __int64 field390; unsigned __int64 field398; unsigned __int64 field3a0; unsigned __int64 field3a8; unsigned __int64 field3b0; unsigned __int64 field3b8; unsigned __int64 field3c0; ~DownloaderStorage(){FUN_14269e660(this);}};
struct FileContainerBase {unsigned __int64 field00,field08,field10; ~FileContainerBase(){FUN_14267d1d0(this);}};
struct FileContainer:FileContainerBase {};
class FUN_14261f440:public DownloaderStorage {public: FileContainer files; ~FUN_14261f440();};
// src: RTTI FileDownloader destructor, 0x14261f440
FUN_14261f440::~FUN_14261f440(){jobVtable=DAT_143052598;collectionVtable=DAT_1430525f8;operation.vtable=DAT_143052608;downloaderVtable=DAT_143052628;operation.field20=static_cast<unsigned __int64>(_InterlockedOr64(&field08,0));FUN_1425fc630(&operation);FUN_14267d240(&files);}
}   // namespace f4m_14261f440

// @f4 0x14261f4f0
namespace f4m_14261f4f0 {
__int64 FUN_14259b760(const void* apString);
void FUN_142620720(void* apThis, const void* apString, __int64 aiLength);

void* FUN_14261f4f0(void* apThis, const void* apString)
{
	FUN_142620720(apThis, apString, FUN_14259b760(apString) + 1);
	return apThis;
}
}   // namespace f4m_14261f4f0

// @f4 0x14261f570
namespace f4m_14261f570 {
void FUN_14261f440(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14261f570(void* apArg1, int apArg2)
{
    FUN_14261f440(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14261f570

// @f4 0x14261f5a0
namespace f4m_14261f5a0 {
typedef void* HINTERNET;
typedef unsigned long DWORD;
extern "C" __declspec(dllimport) int __stdcall WinHttpCloseHandle(HINTERNET handle);
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();

struct HttpRequest {
    std::aligned_storage<0x3e0, 8>::type requestState;
    HINTERNET handle;
    uint32_t requestStatus;
    DWORD error;
    uint32_t callbackStatus;
    volatile long closeStarted;
    volatile long callbackPending;

    void FUN_14261f5a0();
};

void HttpRequest::FUN_14261f5a0()
{
    if (handle && _InterlockedExchange(&closeStarted, 1) == 0) {
        if (!WinHttpCloseHandle(handle)) {
            DWORD closeError = GetLastError();
            if (error == 0 && closeError != 0) {
                error = closeError;
                FUN_14261f5a0();
            }
            _InterlockedExchange(&callbackPending, 0);
        }
    }
}
}   // namespace f4m_14261f5a0

// @f4 0x14261f610
namespace f4m_14261f610 {
// Logging switches and the category tag the string code reports under.
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const uint8_t DAT_1430383c0;
extern const char DAT_14303b180[];

void FUN_142577820(int level, const void* category, const char* message, ...);

// Whether messages of this level are written.
inline bool ShouldLog(int level)
{
    return DAT_1465a22c8 != 0 && DAT_1438b09d4 <= level && DAT_1438b09d8 >= 0;
}

// A wide string with room for 256 characters in place; longer contents move to a heap block.
struct FixedString256
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x100];

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x100 - 1;
    }
};

void FUN_142610b40(FixedString256* string, size_t capacity);

// Appends count characters from source.
void FUN_14261f610(FixedString256* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && ShouldLog(4))
                    FUN_142577820(4, &DAT_1430383c0, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                FUN_142610b40(string, newLength + 1);
                if (!onHeap)
                {
                    if (ShouldLog(4))
                        FUN_142577820(4, &DAT_1430383c0, DAT_14303b180);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && ShouldLog(4))
    {
        return FUN_142577820(4, &DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_14261f610

// @f4 0x14261f860
namespace f4m_14261f860 {
// The record that holds this part at 0x120 (virtual 0x20).
class FUN_14261f860_Outer
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Send(uint64_t message); // 0x20
};

struct FUN_14261f860_Inner
{
    void FUN_14261f860();
};

// Sends message 0x3000000000008 to the record.
void FUN_14261f860_Inner::FUN_14261f860()
{
    reinterpret_cast<FUN_14261f860_Outer*>(reinterpret_cast<char*>(this) - 0x120)->Send(0x3000000000008ull);
}
}   // namespace f4m_14261f860

// @f4 0x14261f880
namespace f4m_14261f880 {
extern "C" void FUN_14261f5a0(void* self);

struct Obj_14261f880 {
    uint64_t unk000;
    uint8_t unk008[0x3e4];
    uint32_t unk3ec;
};

extern "C" void FUN_14261f880(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x120;
    Obj_14261f880* obj = reinterpret_cast<Obj_14261f880*>(base);
    if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x2CC) == 0) {
        obj->unk3ec = 0x2EF1;
        FUN_14261f5a0(base);
    }
    uint64_t* vtable = *reinterpret_cast<uint64_t**>(base);
    typedef void (*Fn)(void*, uint64_t);
    Fn fn = reinterpret_cast<Fn>(vtable[4]);
    fn(base, 0x3000000000008ULL);
}
}   // namespace f4m_14261f880

// @f4 0x14261f8d0
namespace f4m_14261f8d0 {
extern "C" void FUN_14261f5a0(void* self);
extern "C" void FUN_1425ecbc0(void* self);

struct Cls_14261f8d0 {
    void* vtable;
    uint8_t unk08[0x3B8];
    volatile long unk3C0;
};

extern "C" void FUN_14261f8d0(Cls_14261f8d0* self)
{
    bool result = reinterpret_cast<bool(__fastcall*)(Cls_14261f8d0*)>(
        reinterpret_cast<void**>(self->vtable)[5])(self);
    if (result) {
        return;
    }
    _InterlockedExchange(&self->unk3C0, 2);
    FUN_14261f5a0(self);
    FUN_1425ecbc0(self);
}
}   // namespace f4m_14261f8d0

// @f4 0x14261f910
namespace f4m_14261f910 {
// src: RTTI (bnet::FileDownloader, virtual slot 9); Resume is a reasoned name.
// It refuses with the "cancelled" result (code 8 in category 3, the result the cancel path posts after
// ERROR_WINHTTP_OPERATION_CANCELLED) once the download was cancelled; otherwise marks it running again, reads the next
// chunk ("Reading file: %ls") and returns the current result.
namespace bnet {

// A result packs its category into the top 16 bits and its code into the low dword.
typedef unsigned long long Result;

inline Result MakeResult(unsigned int auiCategory, unsigned int auiCode)
{
    return ((Result)auiCategory << 48) | auiCode;
}

class FileDownloader;
}

void FUN_142620600(bnet::FileDownloader* apDownloader);

namespace bnet {

class FileDownloader
{
public:
    enum State
    {
        kState_Idle = 0,
        kState_Running = 1,
        kState_Cancelled = 2
    };

    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Cancel();
    virtual void SetResult(Result aResult);
    virtual bool IsDone();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual Result Resume();

    void ReadNextChunk() { FUN_142620600(this); }   // "Reading file: %ls"

    std::atomic<Result> kResult;   // 008
    char pad010[0x3c0 - 0x10];
    std::atomic<int> iState;       // 3c0
};

Result FileDownloader::Resume()
{
    if (iState == kState_Cancelled)
        return MakeResult(3, 8);
    iState = kState_Running;
    ReadNextChunk();
    return kResult;
}

}
}   // namespace f4m_14261f910

// @f4 0x14261f990
namespace f4m_14261f990 {
// bnet::FileDownloader, from the RTTI class key and its vtable. src: RTTI.
//
// Only the members this function touches are named; the run in between is the
// rest of the downloader's state. The counters and the transfer state are atomics,
// which is why they are read with a compare-exchange load.
namespace bnet {

struct FileDownloader {
    void** vtable;                           // 0x000
    std::atomic<uint64_t> transferState;     // 0x008
    uint8_t unk010[0x150];                   // 0x010
    std::atomic<uint32_t> transferLockOwner; // 0x160
    uint8_t unk164[0x25C];                   // 0x164
    uint32_t state3C0;                       // 0x3C0
    uint8_t unk3C4[0x28];                    // 0x3C4
    uint32_t state3EC;                       // 0x3EC
    uint8_t flag3F0;                         // 0x3F0
    uint8_t unk3F1[3];                       // 0x3F1
    std::atomic<uint32_t> idleFlag3F4;       // 0x3F4
    std::atomic<uint32_t> active3F8;         // 0x3F8
    std::atomic<uint32_t> active3FC;         // 0x3FC

    bool IsIdle();
};

}

bool FUN_1425ecc30(bnet::FileDownloader* self);

// True while the base downloader has work and this one has no transfer left to
// run. src: reasoned name; the idle test its own Stop() (virtual slot 3) consults.
bool bnet::FileDownloader::IsIdle()
{
    bool unlocked = (transferState.load() != 0 || state3EC != 0)
        && transferLockOwner.load() == 0;
    return FUN_1425ecc30(this)
        && flag3F0
        && active3F8.load() == 0
        && active3FC.load() == 0
        && !unlocked;
}
}   // namespace f4m_14261f990

// @f4 0x14261fa60
namespace f4m_14261fa60 {
namespace bnet {

struct Job {
    uint64_t f00;
    std::atomic<int64_t> error;
};

struct JobEntry {
    Job* pJob;
    uint64_t f08;
};

namespace ta {
struct NonThreadSafe {};
struct ErrorPropagation {};
}

template <class ThreadPolicy, class ErrorPolicy>
class Parallel;

} // namespace bnet

extern void FUN_1425ecc80(void* apSelf);
extern bnet::JobEntry* FUN_1425ecc90(void* apSelf);
extern void FUN_142642890(bnet::Job* apJob);

namespace bnet {

template <class ThreadPolicy, class ErrorPolicy>
class Parallel {
public:
    virtual ~Parallel();
    virtual void v1();
    virtual void Execute();
    virtual void v3();
    virtual void PropagateError(int64_t aError);
    virtual void v5();
    virtual void Finish();

    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    JobEntry* pBegin;
    JobEntry* pEnd;
    uint64_t f30;
    uint64_t f38;
    JobEntry Sentinel;

    JobEntry* Begin() {
        return (pBegin != pEnd) ? pBegin : &Sentinel;
    }
};

// src: RTTI (bnet::Parallel<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>, virtual slot 2)
template <>
void Parallel<ta::NonThreadSafe, ta::ErrorPropagation>::Execute() {
    FUN_1425ecc80(this);
    for (JobEntry* it = Begin(); it != FUN_1425ecc90(this); ++it) {
        FUN_142642890(it->pJob);
        Job* pJob = it->pJob;
        if (pJob->error.load() != 0) {
            PropagateError(pJob->error.load());
        }
    }
    Finish();
}

} // namespace bnet
}   // namespace f4m_14261fa60

// @f4 0x14261fb00
namespace f4m_14261fb00 {
namespace bnet {

// A value read and written only with interlocked operations (a read is an interlocked OR with 0).
template <class T> class Atomic;

template <>
class Atomic<int>
{
public:
    int Load() { return _InterlockedOr(&value, 0); }
    void Store(int v) { _InterlockedExchange(&value, v); }
    int Exchange(int v) { return _InterlockedExchange(&value, v); }

    long value;
};

template <class T>
class Atomic<T*>
{
public:
    T* Load() { return reinterpret_cast<T*>(_InterlockedOr64(&value, 0)); }

    __int64 value;   // a T*
};

namespace ta {
struct NonThreadSafe;
struct ErrorPropagation;
}

class Error;

Error* FUN_142642c50(int code);

extern void* (*DAT_1465a34b8)(size_t size);   // allocation function pointer (the Request's memory comes from it)
extern void* DAT_143049710;

template <class ThreadPolicy, class ErrorPolicy>
class Parallel
{
public:
    virtual ~Parallel();
    virtual void Unknown1();   // slot 1, name unknown
    virtual void Execute();
    virtual void Unknown3();   // slot 3, name unknown
    virtual void SetError(Error* error);   // slot 4; name guessed from its use

    Atomic<Error*> mError;   // 0x08
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0A0;   // 0x0a0
    void* unk0A8;   // 0x0a8
    void* unk0B0;   // 0x0b0
    void* unk0B8;   // 0x0b8
    void* unk0C0;   // 0x0c0
    void* unk0C8;   // 0x0c8
    void* unk0D0;   // 0x0d0
    void* unk0D8;   // 0x0d8
    void* unk0E0;   // 0x0e0
    void* unk0E8;   // 0x0e8
    void* unk0F0;   // 0x0f0
    void* unk0F8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    void* unk120;   // 0x120
    void* unk128;   // 0x128
    void* unk130;   // 0x130
    void* unk138;   // 0x138
    void* unk140;   // 0x140
};

class RequestListener;

// The object FileDownloader creates for each download (constructor 0x1425de040; name unknown).
class Request_FUN_1425de040
{
public:
    Request_FUN_1425de040(RequestListener* listener, void* arg2, size_t arg3, void* arg4, void* arg5);

    bool Succeeded() const   // name guessed: true when the status is clear
    {
        if (pCategory == DAT_143049710)
            return status == 0;
        return pCategory == 0;
    }

    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* status;            // 0x18
    void* pCategory;         // 0x20
    void* unk028;            // 0x28
};

// A callback handed to FileDownloader's completion step; the release function runs on destruction.
class Callback
{
public:
    ~Callback()
    {
        if (pRelease)
            pRelease(pContext);
    }

    void* pContext;               // 0x00
    void (*pRelease)(void*);      // 0x08
    void* unk10;                  // 0x10
};

Callback FUN_1426190c0(Request_FUN_1425de040* request);

// The interface the request reports back through (a second base class of FileDownloader, at 0x148).
class RequestListener
{
public:
    virtual void Unknown0();   // slot 0, name unknown
};

class FileDownloader : public Parallel<ta::NonThreadSafe, ta::ErrorPropagation>, public RequestListener
{
public:
    virtual void Execute();

    void FUN_14261f5a0();
    void FUN_1426201c0(const Callback& callback);
    void FUN_142620370(Error* error);
    void FUN_14269ec30();

    Request_FUN_1425de040* mRequest; // 0x150
    void* mArg5;                     // 0x158
    void* unk160;   // 0x160
    void* unk168;   // 0x168
    void* unk170;   // 0x170
    void* unk178;   // 0x178
    void* unk180;   // 0x180
    void* unk188;   // 0x188
    void* unk190;   // 0x190
    void* unk198;   // 0x198
    void* unk1A0;   // 0x1a0
    void* unk1A8;   // 0x1a8
    void* unk1B0;   // 0x1b0
    void* unk1B8;   // 0x1b8
    void* unk1C0;   // 0x1c0
    void* unk1C8;   // 0x1c8
    void* unk1D0;   // 0x1d0
    void* unk1D8;   // 0x1d8
    void* unk1E0;   // 0x1e0
    void* unk1E8;   // 0x1e8
    void* unk1F0;   // 0x1f0
    void* unk1F8;   // 0x1f8
    void* unk200;   // 0x200
    void* unk208;   // 0x208
    void* unk210;   // 0x210
    void* unk218;   // 0x218
    void* unk220;   // 0x220
    void* unk228;   // 0x228
    void* unk230;   // 0x230
    void* unk238;   // 0x238
    void* unk240;   // 0x240
    void* unk248;   // 0x248
    void* unk250;   // 0x250
    void* unk258;   // 0x258
    void* unk260;   // 0x260
    void* unk268;   // 0x268
    void* unk270;   // 0x270
    void* unk278;   // 0x278
    void* unk280;   // 0x280
    void* unk288;   // 0x288
    void* unk290;   // 0x290
    void* unk298;   // 0x298
    void* unk2A0;   // 0x2a0
    void* unk2A8;   // 0x2a8
    void* unk2B0;   // 0x2b0
    void* unk2B8;   // 0x2b8
    void* unk2C0;   // 0x2c0
    void* unk2C8;   // 0x2c8
    void* unk2D0;   // 0x2d0
    void* unk2D8;   // 0x2d8
    void* unk2E0;   // 0x2e0
    void* unk2E8;   // 0x2e8
    void* unk2F0;   // 0x2f0
    void* unk2F8;   // 0x2f8
    void* unk300;   // 0x300
    void* unk308;   // 0x308
    void* unk310;   // 0x310
    void* unk318;   // 0x318
    void* unk320;   // 0x320
    void* unk328;   // 0x328
    void* unk330;   // 0x330
    void* unk338;   // 0x338
    void* unk340;   // 0x340
    void* unk348;   // 0x348
    void* unk350;   // 0x350
    void* unk358;   // 0x358
    void* unk360;   // 0x360
    void* unk368;   // 0x368
    void* unk370;   // 0x370
    void* unk378;   // 0x378
    void* unk380;   // 0x380
    void* mArg2;                     // 0x388
    void* unk390;                    // 0x390
    void* mArg4;                     // 0x398
    void* unk3A0;   // 0x3a0
    void* unk3A8;   // 0x3a8
    void* unk3B0;   // 0x3b0
    void* unk3B8;   // 0x3b8
    Atomic<int> mState;              // 0x3c0
    int unk3C4;   // 0x3c4
    void* unk3C8;   // 0x3c8
    void* unk3D0;   // 0x3d0
    void* unk3D8;   // 0x3d8
    void* unk3E0;   // 0x3e0
    unsigned mArg3;                  // 0x3e8
    int mErrorCode;                  // 0x3ec
    void* unk3f0;                    // 0x3f0
    Atomic<int> mStarted;            // 0x3f8
    Atomic<int> mPending;            // 0x3fc
};

// src: reasoned name (FileDownloader's virtual slot 2; it overrides Parallel::Execute and calls it first)
void FileDownloader::Execute()
{
    Parallel<ta::NonThreadSafe, ta::ErrorPropagation>::Execute();

    if (mStarted.Load() == 0)
    {
        if (mErrorCode != 0 && mError.Load() == 0)
        {
            Error* error = FUN_142642c50(mErrorCode);
            SetError(error);
        }
        if (mError.Load() != 0)
        {
            FUN_142620370(mError.Load());
            return;
        }
    }

    if (mState.Load() == 2)
        return;
    if (mPending.Exchange(0) == 0)
        return;

    FUN_14269ec30();
    void* arg4 = mArg4;
    void* arg2 = mArg2;
    void* memory = DAT_1465a34b8(sizeof(Request_FUN_1425de040));
    mRequest = new (memory) Request_FUN_1425de040(this, arg2, mArg3, arg4, mArg5);
    mArg3 = 0;
    if (mRequest->Succeeded())
    {
        mState.Store(3);
        FUN_14261f5a0();
    }
    else
        mState.Store(0);
    FUN_1426201c0(FUN_1426190c0(mRequest));
}

}
}   // namespace f4m_14261fb00
