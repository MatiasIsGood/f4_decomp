// src/f4staging/f4blk_141b30000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x141b3c020
namespace f4m_141b3c020 {
// src: reasoned; four 8-byte state records with a busy flag first
struct Record_145b66d20 {
    bool busy;
    char rest[7];
};

extern Record_145b66d20 DAT_145b66d20[4];

// src: reasoned; true when none of the four records is busy. Name unknown.
bool FUN_141b3c020()
{
    for (int i = 0; i < 4; ++i) {
        if (DAT_145b66d20[i].busy) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141b3c020

// @f4 0x141b3c050
namespace f4m_141b3c050 {
// A 0x48-byte record keyed by three 16-bit ids.
struct Entry_141b3c050
{
    uint16_t id0;  // 0x00
    uint8_t  unk02[0x12];
    uint16_t id2;  // 0x14
    uint8_t  unk16[0x22];
    uint16_t id1;  // 0x38
    uint8_t  unk3A[0xe];
};

// True when one of the entries has all three ids.
bool FUN_141b3c050(const Entry_141b3c050* entries, uint16_t count, uint16_t id0, uint16_t id1, uint16_t id2)
{
    for (int i = 0; i < count; ++i)
    {
        if (entries[i].id0 == id0 && entries[i].id1 == id1 && entries[i].id2 == id2)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141b3c050

// @f4 0x141b3c090
namespace f4m_141b3c090 {
class NiObject {
public:
    bool FUN_141b3c090();

    void* vtable;
};

bool NiObject::FUN_141b3c090()
{
    return vtable != 0;
}
}   // namespace f4m_141b3c090

// @f4 0x141b3c0a0
namespace f4m_141b3c0a0 {
uint64_t FUN_141b3c0a0(const uint16_t* text)
{
    if (*text == 0)
        return 0;
    uint64_t index = -1;
    do
    {
        ++index;
    } while (text[index] != 0);
    return index;
}
}   // namespace f4m_141b3c0a0

// @f4 0x141b3c0c0
namespace f4m_141b3c0c0 {
void* FUN_141b37450(void* object, void* key);

// src: reasoned; stores FUN_141b37450's result in *result and returns result. Name unknown.
void** FUN_141b3c0c0(void* object, void** result, void* key)
{
    *result = FUN_141b37450(object, key);
    return result;
}
}   // namespace f4m_141b3c0c0

// @f4 0x141b3c1c0
namespace f4m_141b3c1c0 {
extern "C" __declspec(dllimport) unsigned int __stdcall timeBeginPeriod(unsigned int period);
extern "C" __declspec(dllimport) unsigned int __stdcall timeEndPeriod(unsigned int period);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern unsigned int DAT_14384686c;

// src: Windows import (timeBeginPeriod, Sleep, timeEndPeriod); sleeps with the global timer resolution. Name unknown.
unsigned int FUN_141b3c1c0(unsigned long milliseconds)
{
    timeBeginPeriod(DAT_14384686c);
    Sleep(milliseconds);
    return timeEndPeriod(DAT_14384686c);
}
}   // namespace f4m_141b3c1c0

// @f4 0x141b3c1f0
namespace f4m_141b3c1f0 {
typedef unsigned char Byte;
typedef unsigned short Word;

struct RecordReader {
    unsigned char streamState[0x24];
    int version;
};

struct DecodedRecord {
    unsigned recordHeader[2];
    Byte group, index;
    unsigned flags;
    Byte parameters[6];
    Word firstValue;
    Byte mode;
    Word values[6];
    Byte reserved, rangeA, rangeB;
    Word limits[4];
};

extern Word FUN_141b34740(const Byte* source);
extern int FUN_141b35060(const Byte* source, int firstBit, int width, bool signExtend);

void FUN_141b3c1f0(RecordReader* reader, const Byte* source, unsigned, bool longHeader,
                   DecodedRecord* record) {
    const Byte* fields = longHeader ? source + 3 : source + 1;
    switch (fields[4] & 15u) {
    case 0: record->flags |= 0x10; break;
    case 1: record->flags |= 0x30; break;
    case 2: record->flags |= 0x20; break;
    case 3: record->flags |= 0x60; break;
    case 4: record->flags |= 0x40; break;
    case 5: record->flags = 0xc0; break;
    case 6: record->flags = 0x80; break;
    case 7: record->flags = 0x90; break;
    }
    if (fields[4] & 0x10) record->flags |= 0x8000;
    if (fields[4] & 0x20) record->flags |= 0x4000;
    if (fields[4] & 0x40) record->flags |= 0x2000;
    if (fields[4] & 0x80) record->flags |= 0x1000;
    if (fields[5] & 0x01) record->flags |= 0x400;
    if (fields[5] & 0x02) record->flags |= 0x800;
    if (fields[5] & 0x04) record->flags |= 0x100;
    if (fields[5] & 0x08) record->flags |= 0x200;
    if (fields[5] & 0x10) record->flags |= 0x1;
    if (fields[5] & 0x20) record->flags |= 0x8;
    if (fields[5] & 0x40) record->flags |= 0x2;
    if (fields[5] & 0x80) record->flags |= 0x4;
    if (reader->version > 17) {
        if (fields[6] & 2) record->flags |= 0x100000;
        if (fields[6] & 1) record->flags |= 0x10000;
    } else {
        if (fields[6] & 1) record->flags |= 0x100000;
        if (fields[6] & 2) record->flags |= 0x10000;
    }
    record->parameters[0] = fields[0];
    record->parameters[1] = fields[1];
    record->parameters[2] = fields[2];
    record->parameters[3] = fields[3];
    record->parameters[4] = fields[7];
    record->parameters[5] = fields[8];
    record->group = fields[6] >> 2;
    record->index = fields[29] & 127;
    record->firstValue = FUN_141b34740(fields + 9);
    record->values[0] = FUN_141b34740(fields + 12);
    record->values[1] = FUN_141b34740(fields + 14);
    record->values[2] = FUN_141b34740(fields + 16);
    record->values[3] = FUN_141b34740(fields + 18);
    record->values[4] = FUN_141b34740(fields + 20);
    record->values[5] = FUN_141b34740(fields + 22);
    record->mode = fields[11];
    int offset = 33;
    if (fields[32] == 2) offset = 42;
    else if (fields[32] == 3) offset = 51;
    record->reserved = 0;
    record->rangeA = fields[offset + 1];
    record->rangeB = fields[offset + 5];
    record->limits[0] = static_cast<Word>(FUN_141b35060(fields + (offset + 2), 0, 12, false));
    record->limits[1] = static_cast<Word>(FUN_141b35060(fields + (offset + 3), 4, 12, false));
    record->limits[2] = static_cast<Word>(FUN_141b35060(fields + (offset + 6), 0, 12, false));
    record->limits[3] = static_cast<Word>(FUN_141b35060(fields + (offset + 7), 4, 12, false));
}
}   // namespace f4m_141b3c1f0

// @f4 0x141b3c4b0
namespace f4m_141b3c4b0 {
// src: reasoned name (sibling of the BSDirectAtCapturePoseModifier family);
// pops the head of a critical-section protected free list.
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

extern "C" char DAT_145b66d48[];

struct ListNode
{
    uint8_t m_auPad[0x20];
    ListNode* m_pNext;
};

struct ListHead
{
    ListNode* m_pHead;
};

ListNode* FUN_141b3c4b0(ListHead* list)
{
    EnterCriticalSection(DAT_145b66d48);
    ListNode* node = list->m_pHead;
    ListNode* result = 0;
    if (node)
    {
        result = node;
        list->m_pHead = node->m_pNext;
        node->m_pNext = 0;
    }
    LeaveCriticalSection(DAT_145b66d48);
    return result;
}
}   // namespace f4m_141b3c4b0

// @f4 0x141b3c510
namespace f4m_141b3c510 {
extern CRITICAL_SECTION DAT_145b66d48;

struct QueueNode_141b3c510 {
    uint8_t unk00[0x20];
    QueueNode_141b3c510* next;
};

struct Queue_141b3c510 {
    QueueNode_141b3c510* head;
};

void FUN_141b3c510(Queue_141b3c510* queue, QueueNode_141b3c510** nodeSlot)
{
    EnterCriticalSection(&DAT_145b66d48);
    (*nodeSlot)->next = 0;

    QueueNode_141b3c510* cursor = queue->head;
    if (cursor == 0)
        queue->head = *nodeSlot;
    else
    {
        while (cursor->next != 0)
            cursor = cursor->next;
        cursor->next = *nodeSlot;
    }

    LeaveCriticalSection(&DAT_145b66d48);
}
}   // namespace f4m_141b3c510

// @f4 0x141b3c590
namespace f4m_141b3c590 {
extern "C" __declspec(dllimport) void __cdecl free(void* memory);

extern void (*DAT_145b67280)(void* memory);

// src: CRT import (free); installs the free hook, or the CRT free when none is given. Name unknown.
void FUN_141b3c590(void (*hook)(void* memory))
{
    DAT_145b67280 = hook ? hook : free;
}
}   // namespace f4m_141b3c590

// @f4 0x141b3c5b0
namespace f4m_141b3c5b0 {
extern "C" __declspec(dllimport) void* __cdecl malloc(unsigned long long size);

extern void* (*DAT_145b67288)(unsigned long long size);

// src: CRT import (malloc); installs the allocation hook, or the CRT malloc when none is given. Name unknown.
void FUN_141b3c5b0(void* (*hook)(unsigned long long size))
{
    DAT_145b67288 = hook ? hook : malloc;
}
}   // namespace f4m_141b3c5b0

// @f4 0x141b3c5d0
namespace f4m_141b3c5d0 {
struct Object;
struct Arg1;

struct Object
{
	unsigned short u0;
	unsigned short u2;
	unsigned short u4;
	unsigned short u6;
	unsigned short u8;
	unsigned short ua;
	unsigned short uc;
	unsigned short ue;
	unsigned short u10;
	unsigned short u12;
	unsigned short u14;
	unsigned short u16;
	unsigned short u18;
	unsigned short u1a;
	unsigned short u1c;
	unsigned short u1e;
	unsigned short u20;
	unsigned short u22;
};

struct Member1_Arg1
{
	char data[0x2];
};

struct Member3_Arg1
{
	char data[0x2];
};

struct Member5_Arg1
{
	char data[0x2];
};

struct Member7_Arg1
{
	char data[0x2];
};

struct Member9_Arg1
{
	char data[0x2];
};

struct Memberb_Arg1
{
	char data[0x2];
};

struct Memberd_Arg1
{
	char data[0x2];
};

struct Memberf_Arg1
{
	char data[0x2];
};

struct Member11_Arg1
{
	char data[0x2];
};

struct Member13_Arg1
{
	char data[0x2];
};

struct Member15_Arg1
{
	char data[0x2];
};

struct Member17_Arg1
{
	char data[0x2];
};

struct Member19_Arg1
{
	char data[0x2];
};

struct Member1b_Arg1
{
	char data[0x2];
};

struct Member1d_Arg1
{
	char data[0x2];
};

struct Member1f_Arg1
{
	char data[0x2];
};

struct Member21_Arg1
{
	char data[0x2];
};

struct Member23_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x1];
	Member1_Arg1 k1;
	Member3_Arg1 k3;
	Member5_Arg1 k5;
	Member7_Arg1 k7;
	Member9_Arg1 k9;
	Memberb_Arg1 kb;
	Memberd_Arg1 kd;
	Memberf_Arg1 kf;
	Member11_Arg1 k11;
	Member13_Arg1 k13;
	Member15_Arg1 k15;
	Member17_Arg1 k17;
	Member19_Arg1 k19;
	Member1b_Arg1 k1b;
	Member1d_Arg1 k1d;
	Member1f_Arg1 k1f;
	Member21_Arg1 k21;
	Member23_Arg1 k23;
};

unsigned short FUN_141b34740(void*);

void FUN_141b3c5d0(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	if ((unsigned char)auiArg2)
	{
	unsigned short r0 = FUN_141b34740(&apArg1->k1);
	apThis->u0 = (unsigned short)r0;
	unsigned short r1 = FUN_141b34740(&apArg1->k3);
	apThis->u2 = (unsigned short)r1;
	unsigned short r2 = FUN_141b34740(&apArg1->k5);
	apThis->u4 = (unsigned short)r2;
	unsigned short r3 = FUN_141b34740(&apArg1->k7);
	apThis->u6 = (unsigned short)r3;
	unsigned short r4 = FUN_141b34740(&apArg1->k9);
	apThis->ua = (unsigned short)r4;
	unsigned short r5 = FUN_141b34740(&apArg1->kb);
	apThis->ue = (unsigned short)r5;
	unsigned short r6 = FUN_141b34740(&apArg1->kd);
	apThis->u8 = (unsigned short)r6;
	unsigned short r7 = FUN_141b34740(&apArg1->kf);
	apThis->uc = (unsigned short)r7;
	}
	else
	{
	unsigned short r8 = FUN_141b34740(&apArg1->k1);
	apThis->u0 = (unsigned short)r8;
	unsigned short r9 = FUN_141b34740(&apArg1->k3);
	apThis->u2 = (unsigned short)r9;
	unsigned short r10 = FUN_141b34740(&apArg1->k5);
	apThis->u4 = (unsigned short)r10;
	unsigned short r11 = FUN_141b34740(&apArg1->k7);
	apThis->u6 = (unsigned short)r11;
	unsigned short r12 = FUN_141b34740(&apArg1->k9);
	apThis->u8 = (unsigned short)r12;
	unsigned short r13 = FUN_141b34740(&apArg1->kb);
	apThis->ua = (unsigned short)r13;
	unsigned short r14 = FUN_141b34740(&apArg1->kd);
	apThis->uc = (unsigned short)r14;
	unsigned short r15 = FUN_141b34740(&apArg1->kf);
	apThis->ue = (unsigned short)r15;
	}
	unsigned short r16 = FUN_141b34740(&apArg1->k11);
	apThis->u10 = (unsigned short)r16;
	unsigned short r17 = FUN_141b34740(&apArg1->k13);
	apThis->u12 = (unsigned short)r17;
	unsigned short r18 = FUN_141b34740(&apArg1->k15);
	apThis->u14 = (unsigned short)r18;
	unsigned short r19 = FUN_141b34740(&apArg1->k17);
	apThis->u16 = (unsigned short)r19;
	unsigned short r20 = FUN_141b34740(&apArg1->k19);
	apThis->u18 = (unsigned short)r20;
	unsigned short r21 = FUN_141b34740(&apArg1->k1b);
	apThis->u1a = (unsigned short)r21;
	unsigned short r22 = FUN_141b34740(&apArg1->k1d);
	apThis->u1c = (unsigned short)r22;
	unsigned short r23 = FUN_141b34740(&apArg1->k1f);
	apThis->u1e = (unsigned short)r23;
	unsigned short r24 = FUN_141b34740(&apArg1->k21);
	apThis->u20 = (unsigned short)r24;
	unsigned short r25 = FUN_141b34740(&apArg1->k23);
	apThis->u22 = (unsigned short)r25;
}
}   // namespace f4m_141b3c5d0

// @f4 0x141b3c760
namespace f4m_141b3c760 {
struct Arg1;
struct Object;

struct Member21_Arg1
{
	char data[0x2];
};

struct Member23_Arg1
{
	char data[0x2];
};

struct Member25_Arg1
{
	char data[0x4];
};

struct Member29_Arg1
{
	char data[0x2];
};

struct Member2b_Arg1
{
	char data[0x2];
};

struct Member2d_Arg1
{
	char data[0x8];
};

#pragma pack(push, 1)
struct Arg1
{
	char pad00[0x1];
	unsigned __int64 u1;
	unsigned __int64 u9;
	unsigned __int64 u11;
	unsigned __int64 u19;
	Member21_Arg1 k21;
	Member23_Arg1 k23;
	Member25_Arg1 k25;
	Member29_Arg1 k29;
	Member2b_Arg1 k2b;
	Member2d_Arg1 k2d;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct Object
{
	char pad00[0x1b4];
	unsigned __int64 u1b4;
	unsigned __int64 u1bc;
	unsigned __int64 u1c4;
	unsigned __int64 u1cc;
	unsigned short u1d4;
	unsigned short u1d6;
	unsigned int u1d8;
	unsigned short u1dc;
	unsigned short u1de;
	unsigned int u1e0;
};
#pragma pack(pop)

unsigned short FUN_141b34740(void*);
unsigned int FUN_141b34750(void*);

void FUN_141b3c760(Object* apThis, Arg1* apArg1)
{
	apThis->u1b4 = apArg1->u1;
	apThis->u1bc = apArg1->u9;
	apThis->u1c4 = apArg1->u11;
	apThis->u1cc = apArg1->u19;
	unsigned __int64 v0 = apArg1->u19;
	unsigned short r0 = FUN_141b34740(&apArg1->k21);
	apThis->u1d4 = (unsigned short)r0;
	unsigned __int64 v1 = r0;
	unsigned short r1 = FUN_141b34740(&apArg1->k23);
	apThis->u1d6 = (unsigned short)r1;
	unsigned __int64 v2 = r1;
	unsigned int r2 = FUN_141b34750(&apArg1->k25);
	apThis->u1d8 = (unsigned int)r2;
	unsigned __int64 v3 = r2;
	unsigned short r3 = FUN_141b34740(&apArg1->k29);
	apThis->u1dc = (unsigned short)r3;
	unsigned __int64 v4 = r3;
	unsigned short r4 = FUN_141b34740(&apArg1->k2b);
	apThis->u1de = (unsigned short)r4;
	unsigned __int64 v5 = r4;
	unsigned int r5 = FUN_141b34750(&apArg1->k2d);
	unsigned __int64 v6 = r5;
	apThis->u1e0 = (unsigned int)v6;
}
}   // namespace f4m_141b3c760

// @f4 0x141b3c810
namespace f4m_141b3c810 {
uint32_t FUN_141b35790();
void FUN_141b357c0();
void FUN_141b3c760(void*, void*);

void FUN_141b3c810(void* object, void* object2)
{
    if (FUN_141b35790() == 0) {
        FUN_141b3c760(object, object2);
        FUN_141b357c0();
    }
}
}   // namespace f4m_141b3c810

// @f4 0x141b3c850
namespace f4m_141b3c850 {
extern unsigned int DAT_14384686c;

// src: reasoned; replaces the global setting with the value unless it is zero. Name unknown.
void FUN_141b3c850(unsigned int value)
{
    DAT_14384686c = value ? value : DAT_14384686c;
}
}   // namespace f4m_141b3c850

// @f4 0x141b3c870
namespace f4m_141b3c870 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_141b3c870(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_141b3c870

// @f4 0x141b3cce0
namespace f4m_141b3cce0 {
typedef __int64 (*Callback)(__int64, int, int, int, int, int, __int64);
typedef __int64 (*Callback2)(__int64, int, __int64);
typedef void (*Callback3)(__int64);
extern unsigned char DAT_141b3a070[];
extern __int64 DAT_142c17488;
extern __int64 DAT_142c17508;
extern __int64 DAT_142c17d20;
extern unsigned char DAT_145b65d42;
extern unsigned char DAT_145b66ca0[];
extern unsigned char DAT_145b66ce0[];
void FUN_141b34db0(int);
void FUN_141b39f70(__int64);
__int64 FUN_141b3ae30(__int64, unsigned char);
__int64 FUN_141b3c880(__int64, __int64, __int64);

void FUN_141b3cce0(__int64 obj, unsigned char unused)
{
    __int64 ptr;
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 cursor;
    ptr = FUN_141b3ae30(obj + 41, 6);
    if (ptr != 0) {
        value = *(__int64*)((char*)ptr + 8);
        value2 = ((Callback)DAT_142c17488)(value, (int)(unsigned int)-1073741824, (int)((unsigned int)0 + 3), 0, 3, 0, 0);
        value3 = value2;
        if (value2 != -1) {
            ptr2 = FUN_141b3c880(obj, value, value2);
            ptr3 = ptr2;
            if (ptr2 == 0) goto done;
            if (DAT_145b65d42 != 0) {
                value4 = ((Callback2)DAT_142c17d20)((__int64)DAT_141b3a070, 0, ptr2);
                *(__int64*)((char*)ptr3 + 0x18) = value4;
                if (value4 != -1) {
                    cursor = (__int64)DAT_145b66ca0;
                    again:
                    if (*(__int64*)cursor != 0) {
                        cursor += 8;
                        if (cursor < (__int64)DAT_145b66ce0) goto again;
                        return;
                    }
                    *(__int64*)cursor = value4;
                    return;
                }
            }
            ((Callback3)DAT_142c17508)(value3);
            return;
        }
    }
    if (*(unsigned char*)((char*)obj + 0x28) != 0) {
        FUN_141b34db0((unsigned int)*(int*)((char*)obj + 8));
    }
    FUN_141b39f70(obj);
    done:
    return;
}
}   // namespace f4m_141b3cce0

// @f4 0x141b3ce10
namespace f4m_141b3ce10 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) void __cdecl free(void* block);

extern "C" void* DAT_145b67270;
extern "C" void* DAT_145b67280;
extern "C" void* DAT_145b66d40;
extern "C" uint8_t DAT_145b66d48;

struct Node_141b3ce10 {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x10];
    Node_141b3ce10* unk20;
};

extern "C" void FUN_141b3ce10()
{
    for (;;) {
        EnterCriticalSection(&DAT_145b66d48);
        Node_141b3ce10* node = static_cast<Node_141b3ce10*>(DAT_145b67270);
        Node_141b3ce10* rbx = nullptr;
        if (node != nullptr) {
            rbx = node;
            DAT_145b67270 = node->unk20;
            node->unk20 = nullptr;
        }
        LeaveCriticalSection(&DAT_145b66d48);
        if (rbx == nullptr) {
            break;
        }
        void* p = rbx->unk08;
        if (p != nullptr) {
            if (DAT_145b67280 != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_145b67280)(p);
            } else {
                free(p);
            }
        }
    }
    CloseHandle(DAT_145b66d40);
    DeleteCriticalSection(&DAT_145b66d48);
}
}   // namespace f4m_141b3ce10

// @f4 0x141b3ceb0
namespace f4m_141b3ceb0 {
extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(void* hThread, unsigned long* lpExitCode);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall TerminateThread(void* hThread, unsigned long dwExitCode);

uint64_t FUN_141b35040();

struct ThreadHandle_141b3ceb0
{
    void* hThread;

    int FUN_141b3ceb0();
};

// Waits up to five seconds for the thread to exit, then terminates it.
int ThreadHandle_141b3ceb0::FUN_141b3ceb0()
{
    unsigned long exitCode = 0x103;
    if (!hThread)
        return 0x80010037;
    uint64_t start = FUN_141b35040();
    uint64_t now;
    do
    {
        GetExitCodeThread(hThread, &exitCode);
        Sleep(100);
        now = FUN_141b35040();
    } while (exitCode == 0x103 && now - start < 5000000);
    if (exitCode == 0x103)
        TerminateThread(hThread, 0);
    hThread = 0;
    return 0;
}
}   // namespace f4m_141b3ceb0

// @f4 0x141b3cf80
namespace f4m_141b3cf80 {
extern "C" void* __cdecl memcpy(void* destination, const void* source, unsigned long long size);

// src: reasoned; copies count wide characters without a zero check, returning the destination. Name unknown.
wchar_t* FUN_141b3cf80(wchar_t* destination, const wchar_t* source, unsigned long long count)
{
    memcpy(destination, source, count * 2);
    return destination;
}
}   // namespace f4m_141b3cf80
