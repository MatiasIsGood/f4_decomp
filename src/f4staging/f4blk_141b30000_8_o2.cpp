// src/f4staging/f4blk_141b30000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <string>

// @f4 0x141b384c0
namespace f4m_141b384c0 {
struct _RTL_CRITICAL_SECTION;
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
typedef void* HANDLE;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* apSection);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE ahSemaphore, long aiReleaseCount, long* apPreviousCount);


extern CRITICAL_SECTION DAT_145b66d48; // guards both lists
extern HANDLE DAT_145b66d40;
extern void* (*DAT_145b67288)(size_t size);
extern void (*DAT_145b67280)(void* memory);

// A message waiting for the worker thread; free nodes are recycled through a separate list.
struct QueuedMessage
{
    uint32_t id;         // 00
    void* data;          // 08
    uint16_t length;     // 10
    void* callback;      // 18
    QueuedMessage* next; // 20
};

extern QueuedMessage* DAT_145b67270; // pending messages, oldest first
extern QueuedMessage* DAT_145b67278; // free nodes

// Copies the message into a new block and appends it to the pending list, then wakes the worker.
uint32_t FUN_141b384c0(uint32_t id, const void* data, uint16_t length, void* callback)
{
    uint16_t storedLength = length;
    uint32_t storedId = id;
    size_t allocationSize = storedLength;
    void* storedCallback = callback;
    const void* storedData = data;

    void* memory = DAT_145b67288 != 0 ? DAT_145b67288(allocationSize) : malloc(allocationSize);
    if (memory == 0)
        return 0x80010004;

    memcpy(memory, storedData, allocationSize);

    EnterCriticalSection(&DAT_145b66d48);
    QueuedMessage* node = 0;
    QueuedMessage* freeHead = DAT_145b67278;
    if (freeHead != 0) {
        node = freeHead;
        DAT_145b67278 = freeHead->next;
        freeHead->next = 0;
    }
    LeaveCriticalSection(&DAT_145b66d48);

    if (node == 0) {
        if (DAT_145b67280 != 0)
            DAT_145b67280(memory);
        else
            free(memory);
        return 0x80010004;
    }

    node->id = storedId;
    node->data = memory;
    node->length = storedLength;
    node->next = 0;
    node->callback = storedCallback;

    EnterCriticalSection(&DAT_145b66d48);
    node->next = 0;
    if (DAT_145b67270 == 0) {
        DAT_145b67270 = node;
    } else {
        QueuedMessage* tail = DAT_145b67270;
        while (tail->next != 0)
            tail = tail->next;
        tail->next = node;
    }
    LeaveCriticalSection(&DAT_145b66d48);

    ReleaseSemaphore(DAT_145b66d40, 1, 0);
    return 0;
}
}   // namespace f4m_141b384c0

// @f4 0x141b38620
namespace f4m_141b38620 {
// src: PDB 1.10.155 (_termPadLibrary)

extern uint8_t DAT_145b65d40;
extern uint8_t DAT_145b65d42;
extern uint8_t DAT_145b65d43;
extern uint8_t DAT_145b65d44;
extern HANDLE DAT_145b65d48;
extern HANDLE DAT_145b65d50;
extern HANDLE DAT_145b66ca0[];
extern HANDLE DAT_145b66ce0[];
extern HANDLE DAT_145b66d40;
extern uint64_t DAT_145b67280;
extern uint64_t DAT_145b67288;

uint64_t FUN_141b35040();
void FUN_141b35350();
void FUN_141b35870();

bool TerminatePadLibrary_141b38620()
{
    if (DAT_145b65d40 == 1)
    {
        FUN_141b35350();
        DAT_145b65d43 = 0;
        DWORD exitCode = 0x103;
        if (DAT_145b65d48 != 0)
        {
            uint64_t start = FUN_141b35040();
            uint64_t now;
            do {
                GetExitCodeThread(DAT_145b65d48, &exitCode);
                Sleep(100);
                now = FUN_141b35040();
            } while (exitCode == 0x103 && now - start < 5000000);
            if (exitCode == 0x103)
                TerminateThread(DAT_145b65d48, 0);
            DAT_145b65d48 = 0;
        }
        DAT_145b65d42 = 0;

        HANDLE* thread = DAT_145b66ca0;
        HANDLE* end = DAT_145b66ce0;
        do
        {
            exitCode = 0x103;
            if (*thread != 0)
            {
                uint64_t start = FUN_141b35040();
                uint64_t now;
                do {
                    GetExitCodeThread(*thread, &exitCode);
                    Sleep(100);
                    now = FUN_141b35040();
                } while (exitCode == 0x103 && now - start < 5000000);
                if (exitCode == 0x103)
                    TerminateThread(*thread, 0);
                *thread = 0;
            }
            ++thread;
        } while ((int64_t)thread < (int64_t)end);

        DAT_145b65d44 = 0;
        ReleaseSemaphore(DAT_145b66d40, 1, 0);

        exitCode = 0x103;
        if (DAT_145b65d50 != 0)
        {
            uint64_t start = FUN_141b35040();
            uint64_t now;
            do {
                GetExitCodeThread(DAT_145b65d50, &exitCode);
                Sleep(100);
                now = FUN_141b35040();
            } while (exitCode == 0x103 && now - start < 5000000);
            if (exitCode == 0x103)
                TerminateThread(DAT_145b65d50, 0);
            DAT_145b65d50 = 0;
        }
        FUN_141b35870();
        DAT_145b65d40 = 0;
    }
    DAT_145b67288 = 0;
    DAT_145b67280 = 0;
    return true;
}
}   // namespace f4m_141b38620

// @f4 0x141b38a20
namespace f4m_141b38a20 {
struct WString;
extern WString* FUN_141b388b0(WString* self, const WString* rhs, size_t off, size_t count);
extern void FUN_141b370c0(WString* self, size_t newCapacity, size_t oldSize);

struct WString {
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } u;
    size_t size;
    size_t reserved;

    wchar_t* data() { return reserved >= 8 ? u.ptr : u.buf; }
    __forceinline void eos(size_t n)
    {
        size = n;
        data()[n] = 0;
    }
    static __forceinline void copy(wchar_t* dest, const wchar_t* src, size_t n)
    {
        if (n)
            memcpy(dest, src, n * sizeof(wchar_t));
    }
    __forceinline bool grow(size_t n)
    {
        if (n > 0x7ffffffffffffffeULL)
            std::_Xlength_error("string too long");
        if (reserved < n) {
            FUN_141b370c0(this, n, size);
        } else if (n == 0) {
            eos(0);
        }
        return 0 < n;
    }
    WString& assign(const wchar_t* str, size_t count);
};

// src: reasoned name (basic_string<wchar_t>::assign)
WString& WString::assign(const wchar_t* str, size_t count)
{
    if (str && str >= data() && data() + size > str) {
        return *FUN_141b388b0(this, this, str - data(), count);
    }
    if (grow(count)) {
        copy(data(), str, count);
        eos(count);
    }
    return *this;
}
}   // namespace f4m_141b38a20

// @f4 0x141b38b90
namespace f4m_141b38b90 {
extern "C" void FUN_141b37210(void* self, void* node);

struct List_1402739b0 {
    void* head;
    uint64_t count;
};

extern "C" void FUN_141b38b90(List_1402739b0* self)
{
    void* node = self->head;
    FUN_141b37210(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8));
    void* head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 8) = head;
    head = self->head;
    *reinterpret_cast<void**>(head) = head;
    head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 0x10) = head;
    self->count = 0;
}
}   // namespace f4m_141b38b90
