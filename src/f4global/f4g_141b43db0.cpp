#include "f4_common.h"
#include <ctype.h>
#include <intrin.h>
#include <string.h>

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSStringPool
{
    struct Entry
    {
        Entry* pLeft;
        volatile long uiFlags;
        unsigned __int64 uiLengthOrPtr;

        bool IsNarrow() const
        {
            return static_cast<bool>((~((unsigned int)uiFlags >> 15)) & 1);
        }

        bool IsIndirect() const
        {
            return static_cast<bool>(((unsigned int)uiFlags >> 14) & 1);
        }
    };
}

struct Sleeper_141b43db0
{
    uint32_t uiSleepCount;

    Sleeper_141b43db0() : uiSleepCount(0) {}

    void DoSleep()
    {
        if (uiSleepCount < 10000)
        {
            ++uiSleepCount;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }
};

struct AlignedLock_141b43db0
{
    volatile long uiLock;
    uint8_t pad[12];

    void AcquireRead(Sleeper_141b43db0& arSleeper)
    {
        int32_t value = uiLock;
        for (;;)
        {
            int32_t expected = value & 0x7fffffff;
            int32_t old = _InterlockedCompareExchange(&uiLock, expected + 1, expected);
            if (old == expected)
                return;
            value = old;
            if (value < 0)
            {
                arSleeper.DoSleep();
                value = uiLock;
            }
        }
    }

    void ReleaseRead()
    {
        _InterlockedDecrement(&uiLock);
    }

    template <typename F>
    bool WithTryPromoteToWrite(Sleeper_141b43db0& arSleeper, const F& arFunctor)
    {
        bool ok = _InterlockedCompareExchange(&uiLock, (long)0x80000000, 1) == 1;
        if (ok)
        {
            _mm_mfence();
            arFunctor();
            _mm_mfence();
            _InterlockedExchange(&uiLock, 0);
        }
        else
        {
            _InterlockedDecrement(&uiLock);
            arSleeper.DoSleep();
        }
        return ok;
    }
};

struct BucketTable_141b43db0
{
    BSStringPool::Entry* pBuckets[0x10000];
    AlignedLock_141b43db0 Locks[128];
    uint8_t bInitialized;

    AlignedLock_141b43db0& GetLock(uint16_t ausCRC)
    {
        return Locks[(uint32_t)ausCRC & 0x7f];
    }
};

extern const uint16_t DAT_142e0f340[256];
extern BSStringPool::Entry* DAT_145b67580[0x10000];
extern AlignedLock_141b43db0 DAT_145be7580[128];
extern uint32_t DAT_145be7d90;
extern uint8_t DAT_145be7d80;
extern uint8_t DAT_142bfdd40;

BucketTable_141b43db0* FUN_141b42ef0();
void FUN_142936bcc(void* arg);
bool FUN_141b43b50(BSStringPool::Entry*& result, const char* text, uint16_t hash, bool caseSensitive);
void FUN_141b43190(BSStringPool::Entry*& result, const char* text, uint16_t hash, uint32_t charCount, uint32_t byteLength, bool flag);
void FUN_141b432d0(BSStringPool::Entry*& result, BSStringPool::Entry* indirect, uint16_t hash);
void FUN_141b43230(BSStringPool::Entry*& result, BSStringPool::Entry* after, const char* text, uint32_t charCount, uint32_t byteLength, bool flag);
const char* FUN_141b45330(BSStringPool::Entry* chained);
void FUN_141b42fd0(BSStringPool::Entry*& entry);

static inline uint16_t HashCaseSensitive(const char* text, const uint16_t* table, uint32_t& count)
{
    char c = *text;
    uint32_t hash = 0;
    const char* p = text;
    while (c != 0)
    {
        int32_t val = c;
        hash = table[(val ^ hash) & 0xff] ^ (hash >> 8);
        ++p;
        ++count;
        c = *p;
    }
    return (uint16_t)hash;
}

static inline uint16_t HashCaseInsensitive(const char* text, const uint16_t* table, uint32_t& count)
{
    char raw = *text;
    uint32_t hash = 0;
    const char* p = text;
    while (raw != 0)
    {
        ++p;
        char val = (char)tolower(raw);
        hash = table[(val ^ hash) & 0xff] ^ (hash >> 8);
        ++count;
        raw = *p;
    }
    return (uint16_t)hash;
}

static inline uint16_t HashCaseInsensitiveNoCount(const char* text, const uint16_t* table)
{
    char raw = *text;
    uint32_t hash = 0;
    const char* p = text;
    while (raw != 0)
    {
        ++p;
        char val = (char)tolower(raw);
        hash = table[(val ^ hash) & 0xff] ^ (hash >> 8);
        raw = *p;
    }
    return (uint16_t)hash;
}

static inline void IncrementRef(volatile long* flags)
{
    unsigned int old;
    unsigned int cur = (unsigned int)*flags;
    do
    {
        old = cur;
        if ((cur & 0x3fff) >= 0x3fff)
            break;
        cur = (unsigned int)_InterlockedCompareExchange(flags, (long)(cur + 1), (long)cur);
    } while (cur != old);
}

static inline const char* GetEntryText(BSStringPool::Entry* entry)
{
    if (entry->IsIndirect())
        return FUN_141b45330((BSStringPool::Entry*)entry->uiLengthOrPtr);
    return (const char*)(entry + 1);
}

template <typename T>
void GetEntry(BSStringPool::Entry*& apResult, const T* apString, bool abCaseSensitive);

// src: PC_PDB_2019 0x141b43db0
template <>
void GetEntry<char>(BSStringPool::Entry*& apResult, const char* apString, bool abCaseSensitive)
{
    const uint16_t* table = DAT_142e0f340;
    BucketTable_141b43db0* pool = FUN_141b42ef0();

    uint32_t count = 0;
    uint16_t csHash = abCaseSensitive
        ? HashCaseSensitive(apString, table, count)
        : HashCaseInsensitive(apString, table, count);
    uint32_t byteLength = count + 1;

    AlignedLock_141b43db0* csBucketPtr;
    BSStringPool::Entry* pentry = 0;
    {
        Sleeper_141b43db0 sleeper;
        csBucketPtr = &pool->GetLock(csHash);
        AlignedLock_141b43db0& csBucket = *csBucketPtr;
        for (;;)
        {
            csBucket.AcquireRead(sleeper);
            bool found = FUN_141b43b50(pentry, apString, csHash, abCaseSensitive);
            if (found)
            {
                csBucket.ReleaseRead();
                break;
            }
            if (abCaseSensitive)
            {
                csBucket.ReleaseRead();
                break;
            }
            if (csBucket.WithTryPromoteToWrite(sleeper, [&pentry, apString, csHash, count, byteLength]() {
                    FUN_141b43190(pentry, apString, csHash, count, byteLength, false);
                }))
                break;
        }
    }

    if (pentry)
    {
        apResult = pentry;
        return;
    }

    uint16_t ciHash = HashCaseInsensitiveNoCount(apString, table);
    BSStringPool::Entry* pCIEntry;
    bool bCSStringIsIndirect = false;
    {
        Sleeper_141b43db0 sleeper;
        AlignedLock_141b43db0& ciBucket = pool->GetLock(ciHash);
        for (;;)
        {
            ciBucket.AcquireRead(sleeper);

            if ((DAT_145be7d90 & 1) == 0)
            {
                DAT_145be7d90 |= 1;
                AlignedLock_141b43db0* p = DAT_145be7580;
                int i = 127;
                do
                {
                    --i;
                    p->uiLock = 0;
                    ++p;
                } while (i >= 0);
                DAT_145be7d80 = 1;
                memset(DAT_145b67580, 0, sizeof(DAT_145b67580));
                FUN_142936bcc(&DAT_142bfdd40);
            }

            BSStringPool::Entry* entry = DAT_145b67580[ciHash];
            for (; entry; entry = entry->pLeft)
            {
                if (!entry->IsNarrow())
                    continue;
                const char* data = GetEntryText(entry);
                if (_stricmp(data, apString) == 0)
                    break;
            }
            pCIEntry = entry;

            if (entry)
            {
                IncrementRef(&entry->uiFlags);
                const char* data = GetEntryText(entry);
                bCSStringIsIndirect = (strcmp(data, apString) == 0);
                ciBucket.ReleaseRead();
                break;
            }

            if (ciBucket.WithTryPromoteToWrite(sleeper, [&pCIEntry, &bCSStringIsIndirect, apString, ciHash, count, byteLength]() {
                    FUN_141b43190(pCIEntry, apString, ciHash, count, byteLength, false);
                    bCSStringIsIndirect = true;
                }))
                break;
        }
    }

    {
        AlignedLock_141b43db0& csBucket = *csBucketPtr;
        Sleeper_141b43db0 sleeper;
        bool done;
        do
        {
            csBucket.AcquireRead(sleeper);
            if (FUN_141b43b50(pentry, apString, csHash, abCaseSensitive))
            {
                csBucket.ReleaseRead();
                break;
            }
            if (bCSStringIsIndirect)
            {
                if (csHash == ciHash)
                {
                    if (pCIEntry)
                        IncrementRef(&pCIEntry->uiFlags);
                    pentry = pCIEntry;
                    csBucket.ReleaseRead();
                    break;
                }
                done = csBucket.WithTryPromoteToWrite(sleeper, [&pentry, &pCIEntry, csHash]() {
                    FUN_141b432d0(pentry, pCIEntry, csHash);
                });
            }
            else if (csHash == ciHash)
            {
                done = csBucket.WithTryPromoteToWrite(sleeper, [&pentry, &pCIEntry, apString, count, byteLength]() {
                    FUN_141b43230(pentry, pCIEntry, apString, count, byteLength, false);
                });
            }
            else
            {
                done = csBucket.WithTryPromoteToWrite(sleeper, [&pentry, apString, csHash, count, byteLength]() {
                    FUN_141b43190(pentry, apString, csHash, count, byteLength, false);
                });
            }
        } while (!done);
    }

    FUN_141b42fd0(pCIEntry);
    apResult = pentry;
}
