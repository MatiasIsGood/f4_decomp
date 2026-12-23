// src/f4staging/f4blk_141b30000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <process.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <stdint.h>

// @f4 0x141b397c0
namespace f4m_141b397c0 {
struct PadWriteRequest
{
    int deviceId;
    void* data;
    uint16_t size;
    void (*onComplete)(int result, unsigned int size, int deviceId);
    PadWriteRequest* next;
};

extern bool DAT_145b65d44;
extern HANDLE DAT_145b65d50;
extern HANDLE DAT_145b66d40;
extern CRITICAL_SECTION DAT_145b66d48;
extern PadWriteRequest* DAT_145b67270;
extern PadWriteRequest* DAT_145b67278;
extern void (*DAT_145b67280)(void*);

extern "C" void InitLibpad();
int FUN_141b38280(int deviceId, void* data, uint16_t size);
void FUN_141b3ce10();

// src: reasoned - services queued controller writes after initializing libpad
void ProcessPadWriteQueue()
{
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
    InitLibpad();
    while (DAT_145b65d44)
    {
        WaitForSingleObject(DAT_145b66d40, INFINITE);
        if (!DAT_145b65d44)
            break;

        EnterCriticalSection(&DAT_145b66d48);
        PadWriteRequest* request = 0;
        PadWriteRequest* head = DAT_145b67270;
        if (head)
        {
            DAT_145b67270 = head->next;
            head->next = 0;
            request = head;
        }
        LeaveCriticalSection(&DAT_145b66d48);
        if (!request)
            continue;

        if (request->data)
        {
            int result = FUN_141b38280(request->deviceId, request->data, request->size);
            if (request->onComplete)
                request->onComplete(result, request->size, request->deviceId);
            void* data = request->data;
            if (DAT_145b67280)
                DAT_145b67280(data);
            else
                free(data);
        }

        request->deviceId = -1;
        request->data = 0;
        request->size = 0;
        request->next = 0;
        request->onComplete = 0;

        EnterCriticalSection(&DAT_145b66d48);
        request->next = 0;
        PadWriteRequest* last = DAT_145b67278;
        if (!last)
            DAT_145b67278 = request;
        else
        {
            while (last->next)
                last = last->next;
            last->next = request;
        }
        LeaveCriticalSection(&DAT_145b66d48);
    }

    FUN_141b3ce10();
    TerminateThread(DAT_145b65d50, 0);
    _endthread();
}
}   // namespace f4m_141b397c0

// @f4 0x141b39ad0
namespace f4m_141b39ad0 {
extern "C" void* __cdecl memcpy(void* destination, const void* source, unsigned long long size);

// src: reasoned; copies count wide characters (char_traits<wchar_t>::copy), returning the destination. Name unknown.
wchar_t* FUN_141b39ad0(wchar_t* destination, const wchar_t* source, unsigned long long count)
{
    if (count) {
        memcpy(destination, source, count * 2);
    }
    return destination;
}
}   // namespace f4m_141b39ad0

// @f4 0x141b39af0
namespace f4m_141b39af0 {
struct ServiceRecord {
    void* state[2];
    unsigned __int64 identifier;
    void* internal;
    unsigned short group, kind;
    unsigned code;
    unsigned char status, mode, options, priority, format, version, channel, flags;
    char firstName[129], secondName[129], thirdName[129];
};

extern int FUN_141b35790();
extern ServiceRecord* FUN_141b377a0(void* pool, unsigned char kind);
extern void FUN_141b357c0();

ServiceRecord* FUN_141b39af0(const ServiceRecord* source, void* pool, unsigned char kind)
{
    if (FUN_141b35790())
        return 0;
    ServiceRecord* copy = FUN_141b377a0(pool, kind);
    if (copy) {
        copy->identifier = source->identifier;
        copy->group = source->group;
        copy->kind = source->kind;
        copy->code = source->code;
        copy->status = source->status;
        copy->flags = source->flags;
        copy->mode = source->mode;
        copy->options = source->options;
        copy->priority = source->priority;
        copy->format = source->format;
        copy->version = source->version;
        copy->channel = source->channel;
        memcpy(copy->firstName, source->firstName, sizeof(copy->firstName));
        memcpy(copy->secondName, source->secondName, sizeof(copy->secondName));
        memcpy(copy->thirdName, source->thirdName, sizeof(copy->thirdName));
    }
    FUN_141b357c0();
    return copy;
}
}   // namespace f4m_141b39af0

// @f4 0x141b39d60
namespace f4m_141b39d60 {
struct NamedSlot
{
	uint8_t  used;     // 00
	uint8_t  data[7];  // 01
	wchar_t* name;     // 08
};

typedef void* (*AllocFunc)(size_t a_size);

extern NamedSlot DAT_145b66ce0[4];
extern AllocFunc DAT_145b67288;

NamedSlot* FUN_141b39d60(const wchar_t* a_name, const uint8_t* a_data, uint8_t a_count)
{
	for (int32_t i = 0; i < 4; ++i) {
		NamedSlot* slot = &DAT_145b66ce0[i];
		if (!slot->name) {
			size_t length = wcslen(a_name) + 1;
			size_t size = length * sizeof(wchar_t);
			slot->name = static_cast<wchar_t*>(DAT_145b67288 ? DAT_145b67288(size) : malloc(size));
			if (slot->name) {
				memset(slot->name, 0, size);
				wcsncpy_s(slot->name, length, a_name, _TRUNCATE);
			}
			slot->used = 1;
			for (int64_t j = 0; j < a_count; ++j)
				slot->data[j] = a_data[j];
			return slot;
		}
	}
	return 0;
}
}   // namespace f4m_141b39d60

// @f4 0x141b39ee0
namespace f4m_141b39ee0 {
// One of four named buffer slots this cleanup walks (16 bytes each).
struct NamedBufferSlot {
    union {
        struct {
            bool bInUse;
            char szName[7];
        };
        uint64_t uiHeader;
    };
    void* pBuffer;
};

struct SlotRecord {
    char pad00[0x2f];
    unsigned char ucPending;   // 0x2f
};

SlotRecord* FUN_141b3acf0(const char* apName, char acKind);
int FUN_141b35790();
void FUN_141b357c0();

extern NamedBufferSlot DAT_145b66ce0[4];
extern void (*DAT_145b67280)(void* apBuffer);   // optional custom free

// src: FUN_141b39ee0 (name unknown)
void FUN_141b39ee0()
{
    for (int i = 0; i < 4; ++i) {
        NamedBufferSlot* pSlot = &DAT_145b66ce0[i];
        if (pSlot->pBuffer && !pSlot->bInUse) {
            SlotRecord* pRecord = FUN_141b3acf0(pSlot->szName, 6);
            if (pRecord) {
                const int iStatus = FUN_141b35790();
                if (iStatus == 0) {
                    pRecord->ucPending = (unsigned char)iStatus;
                    FUN_141b357c0();
                }
            }
            if (DAT_145b67280)
                DAT_145b67280(pSlot->pBuffer);
            else
                free(pSlot->pBuffer);
            memset(pSlot, 0, sizeof(*pSlot));
        }
    }
}
}   // namespace f4m_141b39ee0

// @f4 0x141b39f70
namespace f4m_141b39f70 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

extern void (*DAT_145b67280)(void*);

struct Resource_141b39f70
{
    void* buffer;               // 0x00
    char pad08[8];
    void* handle;               // 0x10
    char pad18[0x10];
    uint8_t shared;             // 0x28
    char pad29[0x1e8 - 0x29];
};

int FUN_141b35790(Resource_141b39f70* r);
void FUN_141b357c0();

void FUN_141b39f70(Resource_141b39f70* r)
{
    if (FUN_141b35790(r) == 0)
    {
        if (r)
        {
            if (!r->shared)
                CloseHandle(r->handle);
            if (DAT_145b67280)
                DAT_145b67280(r->buffer);
            else
                free(r->buffer);
            memset(r, 0, sizeof(*r));
        }
        FUN_141b357c0();
    }
}
}   // namespace f4m_141b39f70

// @f4 0x141b39fd0
namespace f4m_141b39fd0 {
uint64_t FUN_141b35790();
uint64_t FUN_141b357c0();
uint64_t FUN_141b34db0(uint32_t);
uint64_t FUN_141b379c0(uint64_t);

uint64_t FUN_141b39fd0(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_141b35790();
    if (static_cast<uint32_t>(callResult1) != 0) {
        return callResult1;
    }
    if (arg1 == 0) {
        return FUN_141b357c0();
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0x28);
    if (value2 == static_cast<uint8_t>(callResult1)) {
        return FUN_141b357c0();
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    FUN_141b34db0(value3);
    FUN_141b379c0(arg1);
    return FUN_141b357c0();
}
}   // namespace f4m_141b39fd0
