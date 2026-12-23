// src/f4staging/f4blk_141b40000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x141b45010
namespace f4m_141b45010 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// A lock word whose top bit is set while a writer holds it.
struct WriteLockWord {
    // Takes the lock for writing, giving up the processor between tries: without sleeping for the first 10000
    // tries, then one millisecond at a time.
    void LockForWrite()
    {
        uint32_t attempts = 0;
        while (_InterlockedCompareExchange(&state, 0x80000000, 0) != 0) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
    }

    long state;
};

// Holds a lock for writing for as long as it lives.
struct WriteLockGuard {
    WriteLockGuard(WriteLockWord* lock);

    WriteLockWord* lock;
};

WriteLockGuard::WriteLockGuard(WriteLockWord* lock) : lock(lock)
{
    lock->LockForWrite();
}
}   // namespace f4m_141b45010

// @f4 0x141b450b0
namespace f4m_141b450b0 {
struct StringEntry;

struct PoolLock
{
    uint32_t owner;
    uint32_t count;
    void* waiters;
};

struct StringPool
{
    static const size_t BucketCount = 65536;
    static const int StripeCount = 128;

    StringEntry* buckets[BucketCount];
    PoolLock locks[StripeCount];
    bool initialized;

    StringPool* FUN_141b450b0();
};

StringPool* StringPool::FUN_141b450b0()
{
    PoolLock* lock = locks;
    for (int remaining = StripeCount - 1; remaining >= 0; --remaining)
    {
        lock->owner = 0;
        ++lock;
    }

    initialized = true;
    memset(buckets, 0, sizeof(buckets));
    return this;
}
}   // namespace f4m_141b450b0

// @f4 0x141b45160
namespace f4m_141b45160 {
// Does nothing (an empty override or callback).
void FUN_141b45160()
{
}
}   // namespace f4m_141b45160

// @f4 0x141b45170
namespace f4m_141b45170 {
struct FUN_141b45170_Data
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    void*    source; // 0x10
    uint8_t  value[8]; // 0x18
};

void* FUN_141b45350(void* source);

// Reasoned: the value storage, direct (0x18) or through its source when flagged (bit 14 at 0x08); none without data.
struct FUN_141b45170_Ref
{
    void* FUN_141b45170() const;
    FUN_141b45170_Data* data;
};

void* FUN_141b45170_Ref::FUN_141b45170() const
{
    if (data)
    {
        if (data->IsIndirect())
            return FUN_141b45350(data->source);
        return data->value;
    }
    return NULL;
}
}   // namespace f4m_141b45170

// @f4 0x141b451a0
namespace f4m_141b451a0 {
// BSStringPool::Entry                                       // src: PDB 1.10.155
struct BSStringPoolEntry
{
    BSStringPoolEntry* pLeft;        // 0x00
    volatile unsigned int uiFlags;   // 0x08
    unsigned int pad0C;              // 0x0C
    unsigned __int64 uiLengthOrPtr;  // 0x10
    wchar_t characters[1];           // 0x18
};

// BSFixedStringWCS                                          // src: PDB 1.10.155
struct BSFixedStringWCS
{
    BSStringPoolEntry* pData;  // 0x00
};

extern "C" wchar_t const* FUN_141b45350(unsigned __int64 lengthOrPtr);

// BSFixedStringWCS::operator wchar_t const *               // src: PDB 1.10.155
wchar_t const* FUN_141b451a0(BSFixedStringWCS* self)
{
    BSStringPoolEntry* pData = self->pData;
    if (pData != nullptr)
    {
        unsigned char flagByte = (unsigned char)(pData->uiFlags >> 14);
        if ((flagByte & 1u) != 0)
            return FUN_141b45350(pData->uiLengthOrPtr);
        return pData->characters;
    }
    return nullptr;
}
}   // namespace f4m_141b451a0

// @f4 0x141b451d0
namespace f4m_141b451d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e0f320[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141b451d0(void** self, uint32_t flags) {
    *self = DAT_142e0f320;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b451d0

// @f4 0x141b45220
namespace f4m_141b45220 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Acquires the lock word by atomically incrementing it while the busy bit is clear;
// backs off with Sleep when the lock is held. src: modding community (BSSpinLock)
void FUN_141b45220(uint32_t* lock, uint32_t* spinCount) {
    long* p = (long*)lock;
    long old = *p;
    long cleared = old & 0x7FFFFFFF;
    old = _InterlockedCompareExchange(p, cleared + 1, cleared);
    if (old == cleared)
        return;
    for (;;) {
        if (old < 0) {
            uint32_t c = *spinCount;
            if (c < 10000) {
                *spinCount = c + 1;
                Sleep(0);
            } else {
                Sleep(1);
            }
            old = *p;
        }
        cleared = old & 0x7FFFFFFF;
        old = _InterlockedCompareExchange(p, cleared + 1, cleared);
        if (old == cleared)
            break;
    }
}
}   // namespace f4m_141b45220

// @f4 0x141b452b0
namespace f4m_141b452b0 {
struct ChainedEntry_141b452b0
{
    char reserved[8];
    unsigned int flags;
    unsigned int reserved0C;
    ChainedEntry_141b452b0* next;

    bool IsForwarded() const { return (flags >> 14) & 1; }
};

unsigned int FUN_141b452b0(ChainedEntry_141b452b0* entry);

// src: reasoned name (follows the forwarding link at +0x10 while flag bit 14 is set, then returns the dword at +0x10)
unsigned int ChainedEntry_GetValue_141b452b0(ChainedEntry_141b452b0* entry)
{
    if (entry->IsForwarded())
        return FUN_141b452b0(entry->next);
    return *(unsigned int*)&entry->next;
}
}   // namespace f4m_141b452b0

// @f4 0x141b452d0
namespace f4m_141b452d0 {
// src: reasoned; a 16-byte entry
struct Entry_141b452d0 {
    void* unk[2];
};

// src: reasoned; address of entry 0x8000 + the low seven bits of the index. Name unknown.
Entry_141b452d0* FUN_141b452d0(Entry_141b452d0* table, unsigned short index)
{
    return &table[(unsigned long long)(index & 0x7f) + 0x8000];
}
}   // namespace f4m_141b452d0

// @f4 0x141b452f0
namespace f4m_141b452f0 {
// The object holding the flags and the value/slot at +0x10.  src: reasoned name
struct Object
{
    uint8_t  pad8[8];
    uint32_t field8;    // +0x08
    uint8_t  pad0c[4];
    uint64_t field10;   // +0x10
};

// Resolves the value slot.  src: reasoned name
extern "C" uint32_t FUN_141b452b0(void* p);

// Computes the shifted value.  src: reasoned name
uint64_t FUN_141b452f0(Object* self)
{
    uint32_t value;
    bool flag = ((self->field8 >> 14) & 1) != 0;
    if (flag)
        value = FUN_141b452b0((void*)self->field10);
    else
        value = (uint32_t)self->field10;

    uint8_t shift = (uint8_t)((self->field8 >> 15) & 1);
    return (uint64_t)(value + 1) << shift;
}
}   // namespace f4m_141b452f0

// @f4 0x141b45330
namespace f4m_141b45330 {
struct ChainedEntry_141b45330
{
    char reserved[8];
    unsigned int flags;
    unsigned int reserved0C;
    ChainedEntry_141b45330* next;
    char data[8];

    bool IsForwarded() const { return (flags >> 14) & 1; }
};

char* FUN_141b45330(ChainedEntry_141b45330* entry);

// src: reasoned name (follows the forwarding link at +0x10 while flag bit 14 is set, then returns the data at +0x18)
char* ChainedEntry_GetData_141b45330(ChainedEntry_141b45330* entry)
{
    if (entry->IsForwarded())
        return FUN_141b45330(entry->next);
    return entry->data;
}
}   // namespace f4m_141b45330

// @f4 0x141b45350
namespace f4m_141b45350 {
struct ChainedEntry_141b45350
{
    char reserved[8];
    unsigned int flags;
    unsigned int reserved0C;
    ChainedEntry_141b45350* next;
    char data[8];

    bool IsForwarded() const { return (flags >> 14) & 1; }
};

char* FUN_141b45350(ChainedEntry_141b45350* entry);

// src: reasoned name (follows the forwarding link at +0x10 while flag bit 14 is set, then returns the data at +0x18)
char* ChainedEntry_GetData_141b45350(ChainedEntry_141b45350* entry)
{
    if (entry->IsForwarded())
        return FUN_141b45350(entry->next);
    return entry->data;
}
}   // namespace f4m_141b45350

// @f4 0x141b45370
namespace f4m_141b45370 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct Lock_141b45370 {
    volatile long raw;
};

void target_141b45370(Lock_141b45370* self) {
    uint32_t spins = 0;
    long expected = (long)((uint32_t)self->raw & 0x7FFFFFFFu);
    long prev = _InterlockedCompareExchange(&self->raw, expected + 1, expected);
    while (prev != expected) {
        if (prev < 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
            prev = self->raw;
        }
        expected = (long)((uint32_t)prev & 0x7FFFFFFFu);
        prev = _InterlockedCompareExchange(&self->raw, expected + 1, expected);
    }
}
}   // namespace f4m_141b45370

// @f4 0x141b453d0
namespace f4m_141b453d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct WriteLock
{
    long state;
    void FUN_141b453d0();
};

void WriteLock::FUN_141b453d0()
{
    const long writerHeld = static_cast<long>(0x80000000u);
    uint32_t attempts = 0;
    while (_InterlockedCompareExchange(&state, writerHeld, 0) != 0)
    {
        unsigned long delay;
        if (attempts < 10000)
        {
            ++attempts;
            delay = 0;
        }
        else
        {
            delay = 1;
        }
        Sleep(delay);
    }
}
}   // namespace f4m_141b453d0

// @f4 0x141b45430
namespace f4m_141b45430 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct Lock_141b45370 {
    volatile long raw;
};

void FUN_141b45430(Lock_141b45370* self) {
    uint32_t spins = 0;
    long expected = (long)((uint32_t)self->raw & 0x7FFFFFFFu);
    long prev = _InterlockedCompareExchange(&self->raw, expected + 1, expected);
    while (prev != expected) {
        if (prev < 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
            prev = self->raw;
        }
        expected = (long)((uint32_t)prev & 0x7FFFFFFFu);
        prev = _InterlockedCompareExchange(&self->raw, expected + 1, expected);
    }
}
}   // namespace f4m_141b45430

// @f4 0x141b45490
namespace f4m_141b45490 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Read/write lock word: bit 31 is the writer, the low bits count readers.
struct ReadWriteLock
{
    long lockWord;

    void FUN_141b45490();
};

// Takes the lock for writing, spinning (then sleeping) until no reader or writer holds it.
void ReadWriteLock::FUN_141b45490()
{
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange(&lockWord, (long)0x80000000, 0) != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
}
}   // namespace f4m_141b45490

// @f4 0x141b45500
namespace f4m_141b45500 {
extern int DAT_145b67560;
extern unsigned char DAT_142e0f314[];
extern void* DAT_145b67558;
void FUN_141b443c0(void*, void*, int);
void FUN_142936bcc(void (*)());
void FUN_142bfdd20();

void* FUN_141b45500()
{
    if ((DAT_145b67560 & 1) == 0)
    {
        DAT_145b67558 = 0;
        DAT_145b67560 = DAT_145b67560 | 1;
        FUN_141b443c0(&DAT_145b67558, DAT_142e0f314, 0);
        FUN_142936bcc(FUN_142bfdd20);
    }
    return &DAT_145b67558;
}
}   // namespace f4m_141b45500

// @f4 0x141b45560
namespace f4m_141b45560 {
extern int DAT_145b67570;
extern unsigned char DAT_142e0f314[];
extern void* DAT_145b67568;
void FUN_141b443c0(void*, void*, unsigned char);
void FUN_142936bcc(void (*)());
void FUN_142bfdd30();

void* FUN_141b45560()
{
    if ((DAT_145b67570 & 1) == 0)
    {
        DAT_145b67568 = 0;
        DAT_145b67570 = DAT_145b67570 | 1;
        FUN_141b443c0(&DAT_145b67568, DAT_142e0f314, 1);
        FUN_142936bcc(FUN_142bfdd30);
    }
    return &DAT_145b67568;
}
}   // namespace f4m_141b45560

// @f4 0x141b45660
namespace f4m_141b45660 {
extern "C" __declspec(dllimport) void __stdcall DebugBreak();
struct FUN_141b45660_Log;
extern FUN_141b45660_Log DAT_142e0f568;
void FUN_140cf9230(FUN_141b45660_Log* log, const char* text);

// Reasoned: the BSTSmartPointer "if helper" dummy: should never be called.
void FUN_141b45660()
{
    FUN_140cf9230(&DAT_142e0f568, "BSTSmartPointerPrivate::IfHelperDummy");
    DebugBreak();
}
}   // namespace f4m_141b45660

// @f4 0x141b456b0
namespace f4m_141b456b0 {
// src: PC_PDB_2019 0x141b456b0

class FixedLengthMemoryManagementPol {};

template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    BSStringT() : pString(nullptr), usLen(0), usMax(0) {}

    bool Set(const T* apString, unsigned __int64 auiMaxLength);
    BSStringT& operator+=(const T* apString);

    const T* c_str() const { return pString ? pString : ""; }
    unsigned int Length() const { return usLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : usLen; }

    T cBuffer[N];            // 0x000
    T* pString;              // 0x108
    unsigned short usLen;    // 0x110
    unsigned short usMax;    // 0x112
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

// `anonymous namespace'::FindLastSlash: index of the last path separator in apPath.
unsigned __int64 FUN_141b45e10(const char* apPath);

namespace FilePathUtilities {
bool Join(const char* apDirPathStart, const char* apDirPathEnd, BSStaticStringT<260>& arsReturnPath);
}

// Joins two path parts, adding a backslash unless the first part already ends with one; true if the result is not empty.
bool FilePathUtilities::Join(const char* apDirPathStart, const char* apDirPathEnd, BSStaticStringT<260>& arsReturnPath) {
    const unsigned int uiStartLength = apDirPathStart ? static_cast<unsigned int>(strlen(apDirPathStart)) : 0;
    BSStaticStringT<260> sdirPathEnd;
    sdirPathEnd.Set(apDirPathEnd, 0);
    bool bAddSlash = false;
    if (apDirPathStart && uiStartLength > 1 && uiStartLength - 1 != FUN_141b45e10(apDirPathStart)) {
        bAddSlash = true;
    }
    arsReturnPath.Set(apDirPathStart, 0);
    if (bAddSlash) {
        arsReturnPath += "\\";
    }
    arsReturnPath += sdirPathEnd.c_str();
    return arsReturnPath.Length() != 0;
}
}   // namespace f4m_141b456b0

// @f4 0x141b457e0
namespace f4m_141b457e0 {
class FixedLengthMemoryManagementPol;

template <class T, int N, class MemoryPolicy>
class BSStringT
{
public:
    bool Set(const T* aString, size_t aLength = 0);
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
};

size_t FUN_141b45e10(const char* aPath);

namespace FilePathUtilities
{

// src: PC_PDB_2019 0x141b457e0
bool SplitPath(const char* apFilePath, BSStaticStringT<260>& arsDirName, BSStaticStringT<260>& arsFileName)
{
    bool bResult = false;
    size_t uiSlashPos = FUN_141b45e10(apFilePath);
    if (uiSlashPos < static_cast<size_t>(-1))
    {
        arsDirName.Set(apFilePath, uiSlashPos);
        if (uiSlashPos != strlen(apFilePath) - 1)
        {
            arsFileName.Set(apFilePath + uiSlashPos + 1, 0);
        }
        else
        {
            arsFileName.Set("", 0);
        }
        bResult = true;
    }
    else
    {
        arsFileName.Set(apFilePath, 0);
        arsDirName.Set("", 0);
    }
    return bResult;
}

}
}   // namespace f4m_141b457e0

// @f4 0x141b458a0
namespace f4m_141b458a0 {
// src: PC_PDB_2019 0x141b458a0

class FixedLengthMemoryManagementPol {};

template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    BSStringT() : pString(nullptr), usLen(0), usMax(0) {}

    bool Set(const T* apString, unsigned __int64 auiMaxLength);
    BSStringT& operator+=(const T* apString);

    const T* c_str() const { return pString ? pString : ""; }
    unsigned int Length() const { return usLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : usLen; }

    T cBuffer[N];            // 0x000
    T* pString;              // 0x108
    unsigned short usLen;    // 0x110
    unsigned short usMax;    // 0x112
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

namespace FilePathUtilities {
bool SplitExt(const char* apFilePath, BSStaticStringT<260>& arsRootName, BSStaticStringT<260>& arsExtension);
}

// Splits apFilePath at its last '.' into root name and extension (the extension keeps the dot).
// Returns false (whole path as root, empty extension) when there is no dot past the first character.
bool FilePathUtilities::SplitExt(const char* apFilePath, BSStaticStringT<260>& arsRootName,
                                 BSStaticStringT<260>& arsExtension) {
    BSStaticStringT<260> sfilePath;
    sfilePath.Set(apFilePath, 0);
    unsigned __int64 uiDot = static_cast<unsigned __int64>(-1);
    for (unsigned __int64 i = static_cast<unsigned __int64>(sfilePath.Length()) - 1;
         i < static_cast<unsigned __int64>(-1) && uiDot == static_cast<unsigned __int64>(-1); --i) {
        if (sfilePath.c_str()[i] == '.') {
            uiDot = i;
        }
    }
    if (uiDot != 0 && uiDot < 0xFFFFFFFF) {
        arsExtension.Set(apFilePath + uiDot, 0);
        arsRootName.Set(sfilePath.c_str(), uiDot);
        return true;
    }
    arsRootName.Set(sfilePath.c_str(), 0);
    arsExtension.Set("", 0);
    return false;
}
}   // namespace f4m_141b458a0

// @f4 0x141b459d0
namespace f4m_141b459d0 {
extern char DAT_142c4bb83;

void FUN_14003b0a0(void* dest, const char* src, int flags);

bool FUN_141b459d0(const char* path, void* dest, bool backslash)
{
    char buffer[0x110];
    char* out = buffer;
    const char* p = path;
    bool ok = true;
    char c = *p;

    if (c != 0)
    {
        do
        {
            if (!ok)
                break;

            if (c == '.')
            {
                char c1 = p[1];
                if (c1 == '\\' || c1 == '/')
                {
                    p += 2;
                }
                else if (c1 == '.')
                {
                    char c2 = p[2];
                    if (c2 == '\\' || c2 == '/')
                    {
                        ok = out > buffer;
                        if (ok)
                        {
                            --out;
                            while (out > buffer)
                            {
                                char prev = out[-1];
                                if (prev == '\\' || prev == '/')
                                    break;
                                --out;
                            }
                            p += 3;
                        }
                    }
                    else
                    {
                        goto normal;
                    }
                }
                else
                {
                    goto normal;
                }
            }
            else
            {
            normal:
                *out = c;
                if (backslash)
                {
                    if (c == '/')
                        *out = '\\';
                }
                else
                {
                    if (c == '\\')
                        *out = '/';
                }
                ++out;
                ++p;
            }

            c = *p;
        } while (c != 0);

        if (!ok)
        {
            FUN_14003b0a0(dest, &DAT_142c4bb83, 0);
            return ok;
        }
    }

    *out = 0;
    FUN_14003b0a0(dest, buffer, 0);
    return ok;
}
}   // namespace f4m_141b459d0

// @f4 0x141b45e10
namespace f4m_141b45e10 {
class FixedLengthMemoryManagementPol {};

template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy
{
public:
    BSStringT() : pString(nullptr), usLen(0), usMax(0) {}
    bool Set(const T* apString, unsigned __int64 auiMaxLength);
    const T* c_str() const { return pString ? pString : ""; }
    unsigned int Length() const { return usLen == 0xffff ? static_cast<unsigned int>(strlen(pString)) : usLen; }

    T cBuffer[N];
    T* pString;
    unsigned short usLen;
    unsigned short usMax;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

namespace
{
// src: PC_PDB_2019 0x141b45e10
unsigned __int64 FindLastSlash(const char* apDirPath)
{
    const size_t npos = static_cast<size_t>(-1);
    size_t forward = npos;
    if (apDirPath) {
        BSStaticStringT<260> sdirPath;
        sdirPath.Set(apDirPath, 0);
        size_t back = npos;
        const char* path = (&sdirPath.pString)[0];
        {
          size_t i = sdirPath.Length();
          while (--i < npos && back == npos) {
              if ((path ? path : "")[i] == '\\') back = i;
          }
          i = sdirPath.Length();
          size_t fwd = forward;
          while (--i < npos && fwd == npos) {
              if (sdirPath.c_str()[i] == '/') fwd = i;
          }
          forward = fwd;
        }
        if (back != npos) {
            if (forward != npos) {
                if (forward <= back) return back;
            } else {
                return back;
            }
        }
    }
    return forward;
}
}
}   // namespace f4m_141b45e10

// @f4 0x141b45f30
namespace f4m_141b45f30 {
class ScrapHeap;
struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int size) const;
    ScrapHeap* pHeap;
};

template<class A, class B>
struct BSTTuple
{
    BSTTuple(A a, B b) : First(a), Second(b) {}
    A First;
    B Second;
};

template<class T, class Allocator, unsigned N>
class BSTObjectArena : public Allocator
{
    struct Page
    {
        T items[N]; // Fixed-capacity storage for the arena elements.
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    // Helper name inferred from its page allocation and linking behavior.
    Page* AllocatePage()
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = static_cast<Page*>(this->Allocate(sizeof(Page)));

        if (page) {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
            return page;
        }
        return 0;
    }

    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr->items + N)) {
            Page* page = AllocatePage();
            pCurr = page;
            pCurrAddPos = reinterpret_cast<char*>(page);
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurrAddPos;
        }
        char* slot = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        ++Size;
        return slot;
    }

public:
    template<class A, class B>
    unsigned int Add(A a, B b)
    {
        new (Reserve()) T(a, b);
        return Size - 1;
    }
};

namespace {
typedef BSTObjectArena<BSTTuple<const char*, size_t>, BSTObjectArenaScrapAlloc, 32> PathArena;

// src: PC_PDB_2019 0x141b45f30
bool MakePathIntoArray(const char* apFilePath, PathArena& arFilePathA)
{
    bool added = false;
    const char* start = apFilePath;
    const char* next = start;
    do {
        start = next;
        const char* slash = strchr(start, '/');
        next = strchr(start, '\\');
        if (slash) {
            if (!next)
                next = slash;
            else
                next = slash < next ? slash : next;
        }
        if (!next)
            break;
        arFilePathA.Add(start, size_t(next - start));
        added = true;
        ++next;
    } while (next);
    size_t length = strlen(start);
    if (length) {
        arFilePathA.Add(start, length);
        return true;
    }
    return added;
}
}
}   // namespace f4m_141b45f30
