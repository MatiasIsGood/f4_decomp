// src/f4staging/f4blk_141b40000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <stdint.h>

// @f4 0x141b43190
namespace f4m_141b43190 {
extern "C" __declspec(dllimport) int memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

class BSStringPool
{
public:
    class Entry;
};

class BSStringPool::Entry
{
public:
    static void Create(Entry*& apResult, const void* apString, unsigned short ausCRC, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull, bool abIsWChar);

private:
    static Entry* Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

public:
    Entry* pLeft;
    volatile unsigned int uiFlags;
    unsigned int pad;
    unsigned __int64 uiLengthOrPtr;
    char data[1];
};

BSStringPool::Entry** FUN_141b42ef0();

// src: PC_PDB_2019 0x141b43190
void BSStringPool::Entry::Create(Entry*& apResult, const void* apString, unsigned short ausCRC, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull, bool abIsWChar)
{
    Entry* pEntry = Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength)
        memcpy_s(pEntry->data, auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
    pEntry->uiFlags = ((((unsigned int)ausCRC << 1) | (unsigned int)abIsWChar) << 15) | 1;
    Entry** ppBucket = FUN_141b42ef0() + ausCRC;
    pEntry->pLeft = *ppBucket;
    *ppBucket = pEntry;
    apResult = pEntry;
}
}   // namespace f4m_141b43190

// @f4 0x141b43230
namespace f4m_141b43230 {
class BSStringPool
{
public:
    class Entry
    {
    public:
        static void CreateAfter(Entry*& apResult, Entry* apPrevEntry, const void* apString,
                                unsigned int auiStringLength, unsigned int auiLenInBytesWithNull,
                                bool abIsWChar);
        static Entry* Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

        Entry* pLeft;
        volatile unsigned int uiFlags;
        uint32_t pad0c;
        unsigned __int64 uiLengthOrPtr;
    };
};

// src: PC_PDB_2019 0x141b43230
void BSStringPool::Entry::CreateAfter(Entry*& apResult, Entry* apPrevEntry, const void* apString,
                                      unsigned int auiStringLength,
                                      unsigned int auiLenInBytesWithNull, bool abIsWChar)
{
    Entry* newEntry = Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength != 0) {
        memcpy_s(newEntry + 1, auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
    }

    // Keep the previous entry's high flag bits and start the new entry with a reference count of one.
    unsigned int uiFlags = ((apPrevEntry->uiFlags / 65536u) * 65536u) | 1u;
    if (apPrevEntry != nullptr) {
        uiFlags |= static_cast<unsigned int>(abIsWChar) << 15;
    }
    newEntry->uiFlags = uiFlags;
    newEntry->pLeft = apPrevEntry->pLeft;
    apResult = apPrevEntry->pLeft = newEntry;
}
}   // namespace f4m_141b43230

// @f4 0x141b432d0
namespace f4m_141b432d0 {
struct StringEntry_141b432d0
{
    StringEntry_141b432d0* next;    // 0x00
    volatile uint32_t flags;            // 0x08
    uint32_t pad0c;
    StringEntry_141b432d0* source;  // 0x10
};

StringEntry_141b432d0* FUN_141b433a0(void* a, uint32_t b);
StringEntry_141b432d0** FUN_141b42ef0();

void FUN_141b432d0(StringEntry_141b432d0** out, StringEntry_141b432d0* src, uint16_t length)
{
    StringEntry_141b432d0* entry = FUN_141b433a0(0, 0);
    uint32_t packed = ((src->flags >> 15) & 1) | (length * 2);
    entry->flags = (packed << 15) | 0x4001;
    entry->source = src;
    uint32_t old = src->flags;
    uint32_t seen;
    do
    {
        seen = old;
        if ((old & 0x3fff) >= 0x3fff)
            break;
        old = _InterlockedCompareExchange((long*)&src->flags, old + 1, old);
    } while (old != seen);

    StringEntry_141b432d0** table = FUN_141b42ef0();
    if (length == (uint16_t)(src->flags >> 16))
    {
        entry->next = src->next;
        src->next = entry;
    }
    else
    {
        entry->next = table[length];
        table[length] = entry;
    }
    *out = entry;
}
}   // namespace f4m_141b432d0

// @f4 0x141b43460
namespace f4m_141b43460 {
// BSStringPool::Entry  // src: PDB 1.10.155
struct BSStringPoolEntry {
    BSStringPoolEntry* pLeft;
    unsigned int uiFlags;
    unsigned __int64 uiLengthOrPtr;
};

// BSStringPool::Entry::Allocate  // src: PDB 1.10.155
extern "C" BSStringPoolEntry* FUN_141b433a0(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

// BSStringPool::Entry::CreateNoLink  // src: PDB 1.10.155
void FUN_141b43460(BSStringPoolEntry** apResult, const void* apString, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull)
{
    BSStringPoolEntry* entry = FUN_141b433a0(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength != 0) {
        memcpy_s(&entry[1], auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
        *apResult = entry;
    } else {
        *apResult = entry;
    }
}
}   // namespace f4m_141b43460

// @f4 0x141b434e0
namespace f4m_141b434e0 {
// BSStringPool::Entry  // src: PDB 1.10.155
struct BSStringPoolEntry
{
    BSStringPoolEntry* pLeft;        // 0x00
    volatile unsigned int uiFlags;   // 0x08
    unsigned __int64 uiLengthOrPtr;  // 0x10
};

extern unsigned char DAT_1438cc980[];  // MemoryManager cbuffer
extern unsigned DAT_1438cce00;         // MemoryManager initFence

extern "C" void FUN_141b0f450(void* cbuffer, void* initFence);       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void FUN_141b0f2e0(void* cbuffer, void* ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155
extern "C" unsigned int FUN_141b452b0(BSStringPoolEntry* entry);    // BSStringPool::Entry::GetLength  // src: PDB 1.10.155

// BSStringPool::Entry::Free  // src: PDB 1.10.155
void FUN_141b434e0(BSStringPoolEntry* apEntry)
{
    unsigned char flagByte = (unsigned char)(apEntry->uiFlags >> 14);
    if ((flagByte & 1u) == 0)
    {
        flagByte = (unsigned char)(apEntry->uiFlags >> 14);
        if ((flagByte & 1u) != 0)
            FUN_141b452b0((BSStringPoolEntry*)apEntry->uiLengthOrPtr);
        (void)apEntry->uiFlags;
    }
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, apEntry, false);
}
}   // namespace f4m_141b434e0

// @f4 0x141b43570
namespace f4m_141b43570 {
extern "C" __declspec(dllimport) uint64_t tolower(...);

extern uint8_t DAT_142e0f340;

int FUN_141b43570(uint16_t *a1,char *a2)
{
    char v1;
    int v2;
    uint32_t v3;
    int v4;

    v1 = *a2;
    v3 = 0;
    v4 = 0;
    if (v1 != '\0') {
        do {
            a2 = a2 + 1;
            v2 = (int)(tolower((int)v1));
            v3 = (uint32_t)*(uint16_t *)(&DAT_142e0f340 + (uint64_t)(((int)(char)v2 ^ v3) & 0xff) * 2) ^ v3 >> 8;
            v4 = v4 + 1;
            v1 = *a2;
        } while (v1 != '\0');
        *a1 = (short)v3;
    }
    else {
        *a1 = 0;
    }
    return v4;
}
}   // namespace f4m_141b43570

// @f4 0x141b43600
namespace f4m_141b43600 {
extern const unsigned short DAT_142e0f340[256];

// src: PC_PDB_2019 0x141b43600 (nonymous namespace'::GenerateCaseSensitiveCRC; ?A0x namespace hash cannot be reproduced)
unsigned int FUN_141b43600(unsigned short& ausCRC, const char* apString)
{
    unsigned int crc = 0;
    unsigned int i = 0;
    for (const char* p = apString; *p; ++p, ++i)
        crc = DAT_142e0f340[(crc ^ *p) & 0xFF] ^ (crc >> 8);
    ausCRC = (unsigned short)crc;
    return i;
}
}   // namespace f4m_141b43600

// @f4 0x141b43670
namespace f4m_141b43670 {
extern "C" {
__declspec(dllimport) unsigned short towlower(unsigned short aChar); // msvcr110.dll!towlower
}

extern const unsigned short DAT_142e0f340[256];

// anonymous namespace::GenerateCaseInsensitiveCRC  // src: PDB 1.10.155
unsigned int FUN_141b43670(unsigned short* ausCRC, const wchar_t* apString)
{
    unsigned short character = *apString;
    const wchar_t* cursor = apString;
    unsigned int crc = 0;
    unsigned int length = 0;

    if (*apString != 0)
    {
        do
        {
            ++cursor;
            unsigned short lowered = towlower(character);
            length++;
            unsigned int index = (crc ^ lowered) & 0xff;
            unsigned int mixed = (crc >> 8) ^ DAT_142e0f340[index];
            unsigned int t0 = mixed;
            crc = (t0 >> 8) ^ DAT_142e0f340[(mixed ^ lowered >> 8) & 0xff];
            character = *cursor;
        } while (*cursor != 0);

        *ausCRC = (unsigned short)crc;
    }
    else
    {
        *ausCRC = 0;
    }
    return length;
}
}   // namespace f4m_141b43670

// @f4 0x141b43720
namespace f4m_141b43720 {
extern const unsigned short DAT_142e0f340[256];   // usCRCTable

// `anonymous namespace'::GenerateCaseSensitiveCRC (BSSystem/BSFixedString.cpp); the anonymous namespace
// decoration is unit-specific, so the target keeps its placeholder name.
// src: PC_PDB_2019 0x141b43720
unsigned int FUN_141b43720(unsigned short& ausCRC, const wchar_t* apString)
{
    unsigned int uiCRC = 0;
    unsigned int uiLength = 0;
    while (*apString) {
        wchar_t c = *apString++;
        uiCRC = DAT_142e0f340[(uiCRC ^ c) & 0xff] ^ (uiCRC >> 8);
        uiCRC = DAT_142e0f340[(uiCRC ^ (c >> 8)) & 0xff] ^ (uiCRC >> 8);
        ++uiLength;
    }
    ausCRC = (unsigned short)uiCRC;
    return uiLength;
}
}   // namespace f4m_141b43720

// @f4 0x141b437f0
namespace f4m_141b437f0 {
void FUN_141b43190(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request_141b437f0 {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through FUN_141b43190. Name unknown.
void FUN_141b437f0(Request_141b437f0* request)
{
    FUN_141b43190(request->target, request->data, request->kind, request->a, request->b, request->c);
}
}   // namespace f4m_141b437f0

// @f4 0x141b43880
namespace f4m_141b43880 {
void FUN_141b43190(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request_141b43880 {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through FUN_141b43190 and marks it done. Name unknown.
void FUN_141b43880(Request_141b43880* request)
{
    FUN_141b43190(request->target, request->data, request->kind, request->a, request->b, request->c);
    *request->done = true;
}
}   // namespace f4m_141b43880

// @f4 0x141b43940
namespace f4m_141b43940 {
extern "C" {
    void FUN_141b43230(void* param_rcx, void* param_rdx, uint64_t param_r8, uint32_t param_r9, uint32_t param_r10, uint8_t param_rsp_28);
}

void FUN_141b43940(void* param_rcx)
{
    struct TargetStruct {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
        uint32_t unk1c;
        uint8_t unk20;
    };

    TargetStruct* self = static_cast<TargetStruct*>(param_rcx);
    void* next_rcx = reinterpret_cast<void*>(self->unk00);
    void* param_rdx = reinterpret_cast<void*>(self->unk08);
    uint64_t param_r8 = self->unk10;
    uint32_t param_r9 = self->unk18;
    uint32_t param_r10 = self->unk1c;
    uint8_t param_rsp_28 = self->unk20;

    FUN_141b43230(
        next_rcx,
        param_rdx,
        param_r8,
        param_r9,
        param_r10,
        param_rsp_28
    );
}
}   // namespace f4m_141b43940

// @f4 0x141b439c0
namespace f4m_141b439c0 {
void FUN_141b43190(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request_141b439c0 {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through FUN_141b43190. Name unknown.
void FUN_141b439c0(Request_141b439c0* request)
{
    FUN_141b43190(request->target, request->data, request->kind, request->a, request->b, request->c);
}
}   // namespace f4m_141b439c0

// @f4 0x141b43a50
namespace f4m_141b43a50 {
void FUN_141b43190(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request_141b43a50 {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through FUN_141b43190 and marks it done. Name unknown.
void FUN_141b43a50(Request_141b43a50* request)
{
    FUN_141b43190(request->target, request->data, request->kind, request->a, request->b, request->c);
    *request->done = true;
}
}   // namespace f4m_141b43a50

// @f4 0x141b43b10
namespace f4m_141b43b10 {
extern "C" {
    void FUN_141b43230(void* param_rcx, void* param_rdx, uint64_t param_r8, uint32_t param_r9, uint32_t param_r10, uint8_t param_rsp_28);
}

void FUN_141b43b10(void* param_rcx)
{
    struct TargetStruct {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
        uint32_t unk1c;
        uint8_t unk20;
    };

    TargetStruct* self = static_cast<TargetStruct*>(param_rcx);
    void* next_rcx = reinterpret_cast<void*>(self->unk00);
    void* param_rdx = reinterpret_cast<void*>(self->unk08);
    uint64_t param_r8 = self->unk10;
    uint32_t param_r9 = self->unk18;
    uint32_t param_r10 = self->unk1c;
    uint8_t param_rsp_28 = self->unk20;

    FUN_141b43230(
        next_rcx,
        param_rdx,
        param_r8,
        param_r9,
        param_r10,
        param_rsp_28
    );
}
}   // namespace f4m_141b43b10

// @f4 0x141b43b50
namespace f4m_141b43b50 {
struct ChainedEntry {
    ChainedEntry* next;
    volatile long flags;
    void* extData;
    char inlineStr[1];

    bool IsNarrow() const { return (~((uint32_t)flags >> 15)) & 1; }
    bool IsChained() const { return ((uint32_t)flags >> 14) & 1; }
};

extern "C" {
ChainedEntry** FUN_141b42ef0();
char* FUN_141b45330(void*);
__declspec(dllimport) int __cdecl _stricmp(const char*, const char*);
}

extern "C" bool FUN_141b43b50(ChainedEntry** outEntry, const char* str, uint16_t bucketIdx, bool caseSensitive) {
    ChainedEntry** table = FUN_141b42ef0();
    ChainedEntry* e = table[bucketIdx];
    if (caseSensitive) {
        while (e) {
            if (e->IsNarrow()) {
                const char* s = e->IsChained() ? FUN_141b45330(e->extData) : e->inlineStr;
                if (strcmp(s, str) == 0) {
                    break;
                }
            }
            e = e->next;
        }
    } else {
        while (e) {
            if (e->IsNarrow()) {
                const char* s = e->IsChained() ? FUN_141b45330(e->extData) : e->inlineStr;
                if (_stricmp(s, str) == 0) {
                    break;
                }
            }
            e = e->next;
        }
    }
    *outEntry = e;
    if (e) {
        uint32_t cur = (uint32_t)e->flags;
        uint32_t prev;
        do {
            prev = cur;
            if ((prev & 0x3fff) >= 0x3fff) {
                break;
            }
            cur = (uint32_t)_InterlockedCompareExchange(&e->flags, (long)(prev + 1), (long)prev);
        } while (cur != prev);
    }
    return e != 0;
}
}   // namespace f4m_141b43b50

// @f4 0x141b43c80
namespace f4m_141b43c80 {
// src: PC_PDB_2019 0x141b43c80
// `anonymous namespace'::FindEntry<wchar_t>  (BSSystem/BSFixedString.cpp)

class BSStringPool
{
public:
    class Entry
    {
    public:
        Entry* pLeft;                   // +0x00
        volatile unsigned int uiFlags;  // +0x08
        unsigned __int64 uiLengthOrPtr; // +0x10
        wchar_t str[1];                 // +0x18

        bool HasString() const
        {
            unsigned int shifted = uiFlags >> 15;
            return (shifted & 1) != 0;
        }

        const wchar_t* GetData() const;
    };
};

extern "C" BSStringPool::Entry** FUN_141b42ef0();
extern "C" const wchar_t* FUN_141b45350(const void* apEntry);

const wchar_t* BSStringPool::Entry::GetData() const
{
    unsigned int shifted = uiFlags >> 14;
    if ((shifted & 1) != 0)
        return FUN_141b45350((const void*)uiLengthOrPtr);
    return str;
}

namespace {
bool FindEntry(BSStringPool::Entry*& apResult, const wchar_t* apString,
               unsigned short ausCRC, bool abCaseSensitive)
{
    BSStringPool::Entry* pEntry = FUN_141b42ef0()[ausCRC];

    if (abCaseSensitive)
    {
        while (pEntry)
        {
            if (pEntry->HasString())
            {
                if (wcscmp(pEntry->GetData(), apString) == 0)
                    break;
            }
            pEntry = pEntry->pLeft;
        }
    }
    else
    {
        while (pEntry)
        {
            if (pEntry->HasString())
            {
                if (_wcsicmp(pEntry->GetData(), apString) == 0)
                    break;
            }
            pEntry = pEntry->pLeft;
        }
    }

    apResult = pEntry;
    if (pEntry)
    {
        unsigned int uiFlags = pEntry->uiFlags;
        unsigned int uiOld;
        do
        {
            uiOld = uiFlags;
            if ((uiFlags & 0x3fff) >= 0x3fff)
                break;
            uiFlags = (unsigned int)_InterlockedCompareExchange(
                (long*)&pEntry->uiFlags, (long)(uiOld + 1), (long)uiOld);
        } while (uiFlags != uiOld);
    }
    return pEntry != 0;
}
}
}   // namespace f4m_141b43c80
