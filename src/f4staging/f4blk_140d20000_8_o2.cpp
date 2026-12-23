// src/f4staging/f4blk_140d20000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140d28030
namespace f4m_140d28030 {
struct QueuedFileQueueItem {
    void* object;

    QueuedFileQueueItem() : object(0) {}
};

struct QueuedFilePointerQueue {
    QueuedFileQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    QueuedFilePointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void FUN_140d2c4c0(QueuedFilePointerQueue* queue, QueuedFileQueueItem* item);

// src: Reasoned from the QueuedFileQueuePolicy caller and the BSTLocklessQueue object layout.
struct QueuedFileObjectQueue {
    QueuedFileQueueItem data[64];
    QueuedFilePointerQueue queued;
    QueuedFilePointerQueue free;

    QueuedFileObjectQueue();
};

QueuedFileObjectQueue::QueuedFileObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        FUN_140d2c4c0(&free, &data[i]);
}
}   // namespace f4m_140d28030

// @f4 0x140d28240
namespace f4m_140d28240 {
// src: PC_PDB_2019 0x140d28240

extern "C" const void* const DAT_142d3b668;
extern "C" void FUN_140d27050(void*) throw();

struct QueueLock : public BSSpinLock {
    QueueLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct Arena {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    unsigned int count;
    Arena() : p1(0), p2((void*)this), p3(0), p4(0), p5(0), p6(0), count(0) {}
};

struct ObjQueueBase {
    char pad[0x12400];
    ObjQueueBase() throw() {
        FUN_140d27050(this);
    }
};

struct QueueWithOverflow : public ObjQueueBase {
    QueueLock overflowLock;
    Arena overflowQueue;
    QueueWithOverflow() throw() {}
};

struct ReferenceQueuePolicy {};

template <class T>
struct ProcessQueuePolicyBase {
    const void* vtable;
    char pad[0x78];
    QueueWithOverflow q;
    ProcessQueuePolicyBase() throw();
};

template <class T>
ProcessQueuePolicyBase<T>::ProcessQueuePolicyBase() throw() : vtable(&DAT_142d3b668) {}

template ProcessQueuePolicyBase<ReferenceQueuePolicy>::ProcessQueuePolicyBase() throw();
}   // namespace f4m_140d28240

// @f4 0x140d282b0
namespace f4m_140d282b0 {
// src: PC_PDB_2019 0x140d282b0

extern "C" const void* const DAT_142d3b748;
extern "C" void FUN_140d27a60(void*) throw();

struct QueueLock : public BSSpinLock {
    QueueLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct Arena {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    unsigned int count;
    Arena() : p1(0), p2((void*)this), p3(0), p4(0), p5(0), p6(0), count(0) {}
};

struct ObjQueueBase {
    char pad[0x14400];
    ObjQueueBase() throw() {
        FUN_140d27a60(this);
    }
};

struct QueueWithOverflow : public ObjQueueBase {
    QueueLock overflowLock;
    Arena overflowQueue;
    QueueWithOverflow() throw() {}
};

struct TempEffectQueuePolicy {};

template <class T>
struct ProcessQueuePolicyBase {
    const void* vtable;
    char pad[0x78];
    QueueWithOverflow q;
    ProcessQueuePolicyBase() throw();
};

template <class T>
ProcessQueuePolicyBase<T>::ProcessQueuePolicyBase() throw() : vtable(&DAT_142d3b748) {}

template ProcessQueuePolicyBase<TempEffectQueuePolicy>::ProcessQueuePolicyBase() throw();
}   // namespace f4m_140d282b0

// @f4 0x140d28320
namespace f4m_140d28320 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* FUN_140d28320(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_140d28320

// @f4 0x140d28360
namespace f4m_140d28360 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x200];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;
    char unknown284[0x7c];
    uint32_t count300;
    char unknown304[0x7c];
    uint32_t count380;

    Buffers* FUN_140d28360();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_140d28360()
{
    memset(data, 0, sizeof(data));
    count200 = 0;
    count300 = 0;
    count280 = 0;
    count380 = 0;
    return this;
}
}   // namespace f4m_140d28360

// @f4 0x140d283e0
namespace f4m_140d283e0 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* FUN_140d283e0();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_140d283e0()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace f4m_140d283e0

// @f4 0x140d28420
namespace f4m_140d28420 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* FUN_140d28420(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_140d28420

// @f4 0x140d28460
namespace f4m_140d28460 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* FUN_140d28460(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_140d28460

// @f4 0x140d284a0
namespace f4m_140d284a0 {
struct CounterBlock
{
    uint32_t count;
    uint32_t slots[31];
};

struct CounterTable
{
    uint32_t values[256];
    CounterBlock pending;
    CounterBlock available;
    CounterBlock completed;
    CounterBlock recycled;

    CounterTable* FUN_140d284a0();
};

CounterTable* CounterTable::FUN_140d284a0()
{
    memset(values, 0, sizeof(values));
    pending.count = 0;
    completed.count = 0;
    available.count = 0;
    recycled.count = 0;
    return this;
}
}   // namespace f4m_140d284a0

// @f4 0x140d284e0
namespace f4m_140d284e0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* FUN_140d284e0(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_140d284e0

// @f4 0x140d28520
namespace f4m_140d28520 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* FUN_140d28520();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_140d28520()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace f4m_140d28520

// @f4 0x140d28560
namespace f4m_140d28560 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x100];
    uint32_t count100;
    char unknown104[0x7c];
    uint32_t count180;
    char unknown184[0x7c];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;

    Buffers* FUN_140d28560();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_140d28560()
{
    memset(data, 0, sizeof(data));
    count100 = 0;
    count200 = 0;
    count180 = 0;
    count280 = 0;
    return this;
}
}   // namespace f4m_140d28560

// @f4 0x140d285a0
namespace f4m_140d285a0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* FUN_140d285a0(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_140d285a0

// @f4 0x140d285e0
namespace f4m_140d285e0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* FUN_140d285e0(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_140d285e0

// @f4 0x140d28620
namespace f4m_140d28620 {
extern "C" void __fastcall FUN_140d26e40(void* self);

struct _140d28620_Base {
    _140d28620_Base() { FUN_140d26e40(this); }
    uint8_t pad[0x580];
};

struct _140d28620_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28620_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28620_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28620_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28620_Cls : public _140d28620_Base {
public:
    // src: reasoned name
    _140d28620_Cls();
private:
    _140d28620_Lock lock_;
    _140d28620_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28620_Cls::_140d28620_Cls() : _140d28620_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28620

// @f4 0x140d28670
namespace f4m_140d28670 {
extern "C" void __fastcall FUN_140d27220(void* self);

struct _140d28670_Base {
    _140d28670_Base() { FUN_140d27220(this); }
    uint8_t pad[0xd00];
};

struct _140d28670_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28670_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28670_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28670_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28670_Cls : public _140d28670_Base {
public:
    // src: reasoned name
    _140d28670_Cls();
private:
    _140d28670_Lock lock_;
    _140d28670_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28670_Cls::_140d28670_Cls() : _140d28670_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28670

// @f4 0x140d286c0
namespace f4m_140d286c0 {
extern "C" void __fastcall FUN_140d26a80(void* self);

struct _140d286c0_Base {
    _140d286c0_Base() { FUN_140d26a80(this); }
    uint8_t pad[0xe00];
};

struct _140d286c0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d286c0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d286c0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d286c0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d286c0_Cls : public _140d286c0_Base {
public:
    // src: reasoned name
    _140d286c0_Cls();
private:
    _140d286c0_Lock lock_;
    _140d286c0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d286c0_Cls::_140d286c0_Cls() : _140d286c0_Base(), lock_(), sub_() {}
}   // namespace f4m_140d286c0

// @f4 0x140d28710
namespace f4m_140d28710 {
extern "C" void __fastcall FUN_140d26c60(void* self);

struct _140d28710_Base {
    _140d28710_Base() { FUN_140d26c60(this); }
    uint8_t pad[0x900];
};

struct _140d28710_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28710_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28710_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28710_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28710_Cls : public _140d28710_Base {
public:
    // src: reasoned name
    _140d28710_Cls();
private:
    _140d28710_Lock lock_;
    _140d28710_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28710_Cls::_140d28710_Cls() : _140d28710_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28710

// @f4 0x140d28760
namespace f4m_140d28760 {
extern "C" void __fastcall FUN_140d26e40(void* self);

struct _140d28760_Base {
    _140d28760_Base() { FUN_140d26e40(this); }
    uint8_t pad[0x580];
};

struct _140d28760_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28760_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28760_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28760_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28760_Cls : public _140d28760_Base {
public:
    // src: reasoned name
    _140d28760_Cls();
private:
    _140d28760_Lock lock_;
    _140d28760_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28760_Cls::_140d28760_Cls() : _140d28760_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28760

// @f4 0x140d287b0
namespace f4m_140d287b0 {
extern "C" void __fastcall FUN_140d27220(void* self);

struct _140d287b0_Base {
    _140d287b0_Base() { FUN_140d27220(this); }
    uint8_t pad[0xd00];
};

struct _140d287b0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d287b0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d287b0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d287b0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d287b0_Cls : public _140d287b0_Base {
public:
    // src: reasoned name
    _140d287b0_Cls();
private:
    _140d287b0_Lock lock_;
    _140d287b0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d287b0_Cls::_140d287b0_Cls() : _140d287b0_Base(), lock_(), sub_() {}
}   // namespace f4m_140d287b0

// @f4 0x140d28800
namespace f4m_140d28800 {
extern "C" void __fastcall FUN_140d27050(void* self);

struct _140d28800_Base {
    _140d28800_Base() { FUN_140d27050(this); }
    uint8_t pad[0x12400];
};

struct _140d28800_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28800_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28800_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28800_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28800_Cls : public _140d28800_Base {
public:
    // src: reasoned name
    _140d28800_Cls();
private:
    _140d28800_Lock lock_;
    _140d28800_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28800_Cls::_140d28800_Cls() : _140d28800_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28800

// @f4 0x140d28850
namespace f4m_140d28850 {
extern "C" void __fastcall FUN_140d27430(void* self);

struct _140d28850_Base {
    _140d28850_Base() { FUN_140d27430(this); }
    uint8_t pad[0xe00];
};

struct _140d28850_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28850_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28850_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28850_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28850_Cls : public _140d28850_Base {
public:
    // src: reasoned name
    _140d28850_Cls();
private:
    _140d28850_Lock lock_;
    _140d28850_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28850_Cls::_140d28850_Cls() : _140d28850_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28850

// @f4 0x140d288a0
namespace f4m_140d288a0 {
extern "C" void __fastcall FUN_140d27640(void* self);

struct _140d288a0_Base {
    _140d288a0_Base() { FUN_140d27640(this); }
    uint8_t pad[0xe00];
};

struct _140d288a0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d288a0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d288a0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d288a0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d288a0_Cls : public _140d288a0_Base {
public:
    // src: reasoned name
    _140d288a0_Cls();
private:
    _140d288a0_Lock lock_;
    _140d288a0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d288a0_Cls::_140d288a0_Cls() : _140d288a0_Base(), lock_(), sub_() {}
}   // namespace f4m_140d288a0

// @f4 0x140d288f0
namespace f4m_140d288f0 {
extern "C" void __fastcall FUN_140d27850(void* self);

struct _140d288f0_Base {
    _140d288f0_Base() { FUN_140d27850(this); }
    uint8_t pad[0xe00];
};

struct _140d288f0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d288f0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d288f0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d288f0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d288f0_Cls : public _140d288f0_Base {
public:
    // src: reasoned name
    _140d288f0_Cls();
private:
    _140d288f0_Lock lock_;
    _140d288f0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d288f0_Cls::_140d288f0_Cls() : _140d288f0_Base(), lock_(), sub_() {}
}   // namespace f4m_140d288f0

// @f4 0x140d28940
namespace f4m_140d28940 {
extern "C" void __fastcall FUN_140d27c30(void* self);

struct _140d28940_Base {
    _140d28940_Base() { FUN_140d27c30(this); }
    uint8_t pad[0x680];
};

struct _140d28940_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28940_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28940_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28940_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28940_Cls : public _140d28940_Base {
public:
    // src: reasoned name
    _140d28940_Cls();
private:
    _140d28940_Lock lock_;
    _140d28940_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28940_Cls::_140d28940_Cls() : _140d28940_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28940

// @f4 0x140d28990
namespace f4m_140d28990 {
extern "C" void __fastcall FUN_140d27a60(void* self);

struct _140d28990_Base {
    _140d28990_Base() { FUN_140d27a60(this); }
    uint8_t pad[0x14400];
};

struct _140d28990_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28990_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28990_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28990_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28990_Cls : public _140d28990_Base {
public:
    // src: reasoned name
    _140d28990_Cls();
private:
    _140d28990_Lock lock_;
    _140d28990_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28990_Cls::_140d28990_Cls() : _140d28990_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28990

// @f4 0x140d289e0
namespace f4m_140d289e0 {
extern "C" void __fastcall FUN_140d27e20(void* self);

struct _140d289e0_Base {
    _140d289e0_Base() { FUN_140d27e20(this); }
    uint8_t pad[0xe00];
};

struct _140d289e0_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d289e0_Lock() : threadId(0), lockCount(0) {}
};

struct _140d289e0_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d289e0_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d289e0_Cls : public _140d289e0_Base {
public:
    // src: reasoned name
    _140d289e0_Cls();
private:
    _140d289e0_Lock lock_;
    _140d289e0_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d289e0_Cls::_140d289e0_Cls() : _140d289e0_Base(), lock_(), sub_() {}
}   // namespace f4m_140d289e0

// @f4 0x140d28a30
namespace f4m_140d28a30 {
extern "C" void __fastcall FUN_140d28030(void* self);

struct _140d28a30_Base {
    _140d28a30_Base() { FUN_140d28030(this); }
    uint8_t pad[0xe00];
};

struct _140d28a30_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28a30_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28a30_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28a30_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28a30_Cls : public _140d28a30_Base {
public:
    // src: reasoned name
    _140d28a30_Cls();
private:
    _140d28a30_Lock lock_;
    _140d28a30_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28a30_Cls::_140d28a30_Cls() : _140d28a30_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28a30

// @f4 0x140d28a80
namespace f4m_140d28a80 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_140d28240(ConstructedObject* object);

extern const char DAT_142d3b678;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_140d28a80(ConstructedObject* object)
{
    FUN_140d28240(object);
    object->vtable = &DAT_142d3b678;
    return object;
}
}   // namespace f4m_140d28a80

// @f4 0x140d28ab0
namespace f4m_140d28ab0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d3b758[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_140d28ab0();
};
// Base class constructor.
void FUN_140d282b0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_140d28ab0()
{
    FUN_140d282b0(this);
    vftable = DAT_142d3b758;
    return this;
}
}   // namespace f4m_140d28ab0

// @f4 0x140d28ae0
namespace f4m_140d28ae0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* array) throw();

extern const void* const DAT_142c55790[];
extern const void* const DAT_142d3b468[];
extern const void* const DAT_142d3b5b8[];
extern const void* const DAT_142d3b5d0[];

template <class Item, class Allocator = BSTArrayHeapAllocator>
struct BSTArray {  // src: RTTI
    Allocator allocator;
    BSTArrayBase elements;

    void Initialize() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&elements);
    }
};

struct PositionPlayerEvent;  // src: RTTI

template <class Event>
struct BSTEventSink {  // src: RTTI
    const void* const* eventSinkVtable;
};

template <class Event>
struct BSTEventSource {  // src: RTTI
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;

    void InitializeLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
        static_cast<void>(lock);
    }
};

class IDDQueueCollection;  // src: RTTI
class IGCQueue;  // src: PC_PDB_2019
extern IDDQueueCollection* DAT_145a73d10;

template <class T>
struct BSTSingletonExplicit {  // src: RTTI
    void Publish() { DAT_145a73d10 = static_cast<T*>(this); }
};

struct DDQueueInterface {  // src: reasoned name for the interface dispatch pointer
    const void* const* queueCollectionVtable;
};

class IDDQueueCollection : public DDQueueInterface, public BSTSingletonExplicit<IDDQueueCollection> {
public:
    BSTArray<IGCQueue*> queues;

    void Initialize() {
        Publish();
        queueCollectionVtable = DAT_142d3b468;
        queues.Initialize();
    }
};

namespace {
class DDQueueCollection;
}
extern DDQueueCollection* DAT_145a73d18;

template <class T>
struct BSTSingletonSDM {  // src: RTTI
    void Publish() { DAT_145a73d18 = static_cast<T*>(this); }

    bool ownsStorage;  // src: reasoned name for singleton storage state
};

namespace DeferredDeleter {
class QueueStatusEvent;  // src: RTTI
}

namespace {
class DDQueueCollection : public BSTEventSink<PositionPlayerEvent>,
                          public IDDQueueCollection,
                          public BSTSingletonSDM<DDQueueCollection> {
public:
    DDQueueCollection();

private:
    BSTEventSource<DeferredDeleter::QueueStatusEvent> statusEvents;
    bool enabled;  // src: reasoned name for the initial enabled state
};

// src: PC_PDB_2019 0x140d28ae0
DDQueueCollection::DDQueueCollection()
{
    BSTSingletonSDM<DDQueueCollection>::Publish();
    eventSinkVtable = DAT_142c55790;

    statusEvents.InitializeLock();
    statusEvents.sinks.Initialize();
    statusEvents.pendingRegisters.Initialize();
    statusEvents.pendingUnregisters.Initialize();
    statusEvents.notifying = false;

    IDDQueueCollection::Initialize();

    eventSinkVtable = DAT_142d3b5b8;
    queueCollectionVtable = DAT_142d3b5d0;
    enabled = true;
}
}  // namespace
}   // namespace f4m_140d28ae0

// @f4 0x140d28bd0
namespace f4m_140d28bd0 {
extern "C" void* DAT_142d3b468;
extern "C" void* DAT_145a73d10;
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);

struct IDDQueueCollection_140d28bd0 {
    void* vtable;
    uint8_t unk08[0x10];
};

extern "C" IDDQueueCollection_140d28bd0* FUN_140d28bd0(IDDQueueCollection_140d28bd0* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 8;
    if (rbx != nullptr) {
        DAT_145a73d10 = rbx - 8;
    } else {
        DAT_145a73d10 = nullptr;
    }
    self->vtable = &DAT_142d3b468;
    FUN_141b10fd0(rbx);
    FUN_141b10d00(rbx + 0x10);
    return self;
}
}   // namespace f4m_140d28bd0

// @f4 0x140d28d90
namespace f4m_140d28d90 {
void FUN_141b41d70(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140d28d90(char* arg0, void* arg1, uint32_t arg2, uint32_t arg3)
{
    FUN_141b41d70(arg0);
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = arg2;
    *reinterpret_cast<uint32_t*>((arg0 + 0xC)) = arg3;
    return arg0;
}
}   // namespace f4m_140d28d90

// @f4 0x140d28dd0
namespace f4m_140d28dd0 {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d28dd0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray::FUN_140d28dd0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d28dd0

// @f4 0x140d28e10
namespace f4m_140d28e10 {
struct IGCQueue;  // IGCQueue
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<IGCQueue*, BSTArrayHeapAllocator>
struct IGCQueuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d28e10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IGCQueuePtrArray::FUN_140d28e10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d28e10

// @f4 0x140d28e90
namespace f4m_140d28e90 {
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
void FUN_140d28e90(Object* object) {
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
}   // namespace f4m_140d28e90

// @f4 0x140d28f30
namespace f4m_140d28f30 {
struct Slot_140d28f30 {
    uint64_t f0;
};

struct Block_140d28f30 {
    Slot_140d28f30 slots[256];
    Block_140d28f30* next;
};

struct BlockQueue_140d28f30 {
    Block_140d28f30* head;
    Block_140d28f30** tailPtr;
    Block_140d28f30* tail;
    Block_140d28f30* freeList;
    Slot_140d28f30* writeCur;
    Slot_140d28f30* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_140d28f30* blk);
    void FUN_140d28f30();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_140d28f30::FUN_140d28f30() {
    while (count != 0) {
        ++readCur;
        Slot_140d28f30* end = reinterpret_cast<Slot_140d28f30*>(&head->next);
        if (readCur >= end) {
            Block_140d28f30* next = *reinterpret_cast<Block_140d28f30**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            FUN_141b137e0(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_140d28f30* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        FUN_141b137e0(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_140d28f30* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_140d28f30
