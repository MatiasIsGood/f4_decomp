// src/f4staging/f4blk_142970000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x1429720f0
namespace f4m_1429720f0 {
class NiCompUtility
{
public:
    static void DecompressFloatArray(short const* psSrcArray,
        unsigned int uiSrcCount, float fOffset, float fHalfRange,
        float* pfDestArray, unsigned int uiDestCount);
};

// src: PC_PDB_2019 0x1429720f0
void NiCompUtility::DecompressFloatArray(short const* psSrcArray,
    unsigned int uiSrcCount, float fOffset, float fHalfRange,
    float* pfDestArray, unsigned int uiDestCount)
{
    float fScale = fHalfRange * (1.0f / 32767.0f);
    for (unsigned int i = 0; i < uiDestCount; ++i)
        pfDestArray[i] = (float)psSrcArray[i] * fScale + fOffset;
}
}   // namespace f4m_1429720f0

// @f4 0x142972200
namespace f4m_142972200 {
// NiCompUtility::GetMinMax  // src: PDB 1.10.155
void FUN_142972200(const float* pfArray, int uiCount, float* pfMin, float* pfMax)
{
    unsigned int uiProcessed = 0;
    *pfMin = FLT_MAX;
    const float* pfBase = pfArray;
    *pfMax = -FLT_MAX;
    unsigned long long ullOffset = uiProcessed;

    if (uiCount >= 4)
    {
        const float* pfBlock = pfArray + 2;
        unsigned int uiBlocks = ((unsigned int)(uiCount - 4) >> 2) + 1;
        size_t uiRemaining = uiBlocks;
        uiProcessed = 4 * uiBlocks;
        ullOffset = 4ULL * uiBlocks;

        do
        {
            if (!(pfBlock[-2] >= *pfMin)) *pfMin = pfBlock[-2];
            if (pfBlock[-2] > *pfMax) *pfMax = pfBlock[-2];
            if (!(pfBlock[-1] >= *pfMin)) *pfMin = pfBlock[-1];
            if (pfBlock[-1] > *pfMax) *pfMax = pfBlock[-1];
            if (!(pfBlock[0] >= *pfMin)) *pfMin = pfBlock[0];
            if (pfBlock[0] > *pfMax) *pfMax = pfBlock[0];
            if (!(pfBlock[1] >= *pfMin)) *pfMin = pfBlock[1];
            if (pfBlock[1] > *pfMax) *pfMax = pfBlock[1];
            pfBlock += 4;
            --uiRemaining;
        } while (uiRemaining != 0);
    }

    if (uiProcessed < (unsigned int)uiCount)
    {
        const float* pfTail = pfBase + ullOffset;
        unsigned int uiTail = (unsigned int)uiCount - uiProcessed;
        size_t uiTailCount = uiTail;
        do
        {
            if (!(*pfTail >= *pfMin)) *pfMin = *pfTail;
            if (*pfTail > *pfMax) *pfMax = *pfTail;
            ++pfTail;
            --uiTailCount;
        } while (uiTailCount != 0);
    }
}
}   // namespace f4m_142972200

// @f4 0x142972320
namespace f4m_142972320 {
struct Holder_142972320 {
    char* text;
};
char* FUN_142974f60(void* source);

// Takes an empty text buffer from FUN_142974f60, storing its length in the header 8 bytes before it.
Holder_142972320* FUN_142972320(Holder_142972320* holder, void* source)
{
    holder->text = FUN_142974f60(source);
    *holder->text = 0;
    char* text = holder->text;
    if (text) {
        *reinterpret_cast<size_t*>(text - 8) = strlen(text);
    }
    return holder;
}
}   // namespace f4m_142972320

// @f4 0x142972360
namespace f4m_142972360 {
struct Holder_142972360 {
    char* text;
};
char* FUN_142974f60(void* source);

// Takes an empty text buffer of the size (none when negative) from FUN_142974f60, storing its length before it.
Holder_142972360* FUN_142972360(Holder_142972360* holder, int size)
{
    holder->text = FUN_142974f60(reinterpret_cast<void*>(static_cast<intptr_t>(size < 0 ? 0 : size)));
    *holder->text = 0;
    char* text = holder->text;
    if (text) {
        *reinterpret_cast<size_t*>(text - 8) = strlen(text);
    }
    return holder;
}
}   // namespace f4m_142972360

// @f4 0x1429723b0
namespace f4m_1429723b0 {
struct CharacterStorage
{
    size_t allocationSize;
    size_t referenceCount;
    size_t length;
    char text[8];
};

struct OwnedText
{
    char* text;

    OwnedText* FUN_1429723b0(char character);

    void RefreshLength()
    {
        if (text)
        {
            size_t length = strlen(text);
            CharacterStorage* storage = reinterpret_cast<CharacterStorage*>(text - offsetof(CharacterStorage, text));
            storage->length = length;
        }
    }
};

void* FUN_141b3d6c0(size_t allocationSize);

OwnedText* OwnedText::FUN_1429723b0(char character)
{
    CharacterStorage* storage = static_cast<CharacterStorage*>(FUN_141b3d6c0(sizeof(CharacterStorage)));
    storage->allocationSize = sizeof(CharacterStorage);
    storage->referenceCount = 1;
    storage->length = 0;
    char* buffer = storage->text;
    text = buffer;
    buffer[0] = character;
    buffer[1] = '\0';
    RefreshLength();
    return this;
}
}   // namespace f4m_1429723b0

// @f4 0x142972430
namespace f4m_142972430 {
struct Holder_142972430 {
    char* text;
};
char* FUN_142974ff0(void* source);

// Takes the text from FUN_142974ff0, storing its length in the header 8 bytes before it.
Holder_142972430* FUN_142972430(Holder_142972430* holder, void* source)
{
    char* text = FUN_142974ff0(source);
    holder->text = text;
    if (text) {
        *reinterpret_cast<size_t*>(text - 8) = strlen(text);
    }
    return holder;
}
}   // namespace f4m_142972430

// @f4 0x142972490
namespace f4m_142972490 {
extern void* FUN_141b41fe0(void*);
extern char* FUN_142974ff0(void*);

struct StrHead142972490 {
    uint64_t len;
};

// Stand-in for the string owner (Q5 flagged until include/ has the class).
class Owner142972490 {
public:
    char* f00;            // +0x00

    Owner142972490* FUN_142972490(void* a2);
};

Owner142972490* Owner142972490::FUN_142972490(void* a2)
{
    f00 = FUN_142974ff0(FUN_141b41fe0(a2));
    if (f00) {
        size_t n = (size_t)-1;
        do {
            n++;
        } while (f00[n] != 0);
        ((StrHead142972490*)f00)[-1].len = n;
    }
    return this;
}
}   // namespace f4m_142972490

// @f4 0x1429724e0
namespace f4m_1429724e0 {
struct Holder_1429724e0 {
    char* text;
};
void FUN_141b3d920(void* block);

// Releases the shared text (reference count 16 bytes before it), freeing its block (24 bytes before) on the last one.
void FUN_1429724e0(Holder_1429724e0* holder)
{
    char* text = holder->text;
    if (text) {
        _InterlockedDecrement64(reinterpret_cast<long long*>(text - 0x10));
        if (*reinterpret_cast<long long*>(text - 0x10) == 0) {
            if (holder->text) {
                FUN_141b3d920(holder->text - 0x18);
                holder->text = 0;
            }
        }
        holder->text = 0;
    }
}
}   // namespace f4m_1429724e0

// @f4 0x142972530
namespace f4m_142972530 {
// Returns the count stored 8 bytes before the data, or 0 for no data.
uint32_t FUN_142972530(char** holder)
{
    char* data = *holder;
    if (!data) {
        return 0;
    }
    return *reinterpret_cast<uint32_t*>(data - 8);
}
}   // namespace f4m_142972530

// @f4 0x142972550
namespace f4m_142972550 {
struct StringHolder {
    uint64_t* data;
    bool FUN_142972550() const;
};

bool StringHolder::FUN_142972550() const
{
    uint64_t len = (data == nullptr ? 0 : data[-1]);
    return (uint32_t)len == 0;
}
}   // namespace f4m_142972550

// @f4 0x142972580
namespace f4m_142972580 {
struct Holder_142972580 {
    char* text;
};
void FUN_141b3d920(void* block);

// Releases the shared text (reference count 16 bytes before it), freeing its block (24 bytes before) on the last one.
void FUN_142972580(Holder_142972580* holder)
{
    char* text = holder->text;
    if (text) {
        _InterlockedDecrement64(reinterpret_cast<long long*>(text - 0x10));
        if (*reinterpret_cast<long long*>(text - 0x10) == 0) {
            if (holder->text) {
                FUN_141b3d920(holder->text - 0x18);
                holder->text = 0;
            }
        }
        holder->text = 0;
    }
}
}   // namespace f4m_142972580

// @f4 0x1429725f0
namespace f4m_1429725f0 {
void NiFree(void* pvMem) throw();

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = Allocate(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    unsigned int Length() const
    {
        return (unsigned int)(m_kHandle == 0 ? 0 : GetLength(m_kHandle));
    }

    void SetAt(unsigned int ui, char c);
    void Concatenate(char ch);
    void ToUpper();
    void ToLower();
    NiString GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const;
    NiString Mid(unsigned int uiStart, unsigned int uiCount) const;
    NiString Left(unsigned int uiCount) const;
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHandle Allocate(size_t stCount);
    static StringHandle AllocateAndCopyHandle(StringHandle kHandle);
    static size_t GetRefCount(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_RefCount;
    }
    void CopyOnWrite(bool bForceCopy = false)
    {
        if ((m_kHandle && GetRefCount(m_kHandle) > 1) || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(m_kHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    bool Resize(unsigned int uiDelta);
    void SetLength(size_t stLength)
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = stLength;
    }
    void CalcLength()
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

inline void NiStrncpy(char* pcDest, size_t stDestSize, const char* pcSrc, size_t stCount)
{
    strncpy_s(pcDest, stDestSize, pcSrc, stCount);
}

// src: PC_PDB_2019 0x1429725f0
void NiString::SetAt(unsigned int ui, char c)
{
    unsigned int uiLength = Length();
    if (ui < uiLength)
    {
        CopyOnWrite();
        m_kHandle[ui] = c;
        if (c == 0)
            SetLength(ui);
    }
}
}   // namespace f4m_1429725f0

// @f4 0x142972770
namespace f4m_142972770 {
class NiString {
public:
    char* handle;
    unsigned int Length() const
    {
        size_t length = 0;
        if (handle)
            length = reinterpret_cast<const size_t*>(handle)[-1];
        return static_cast<unsigned int>(length);
    }
    int CompareNoCase(const char* text) const
    {
        if (!handle)
            return -*text;
        return _stricmp(handle, text);
    }
    bool EqualsNoCase(const char* text) const;
};

// src: PC_PDB_2019 0x142972770
bool NiString::EqualsNoCase(const char* text) const
{
    if (!text)
        return !handle;
    if (strlen(text) != Length())
        return false;
    return CompareNoCase(text) == 0;
}
}   // namespace f4m_142972770

// @f4 0x1429728f0
namespace f4m_1429728f0 {
// src: PC_PDB_2019 0x1429728f0 (declaration types; members are read and written at byte offsets)

extern uint8_t* DAT_142c17ab0;
void FUN_1429727f0(uint8_t*, uint8_t*, uint32_t, uint32_t);

uint8_t* FUN_1429728f0(uint8_t* self, uint8_t* a1, uint32_t a2, uint8_t* a3)
{
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((a2 < *(uint32_t*)((uint8_t*)(uint8_t*)t0 - 0x8))) {
            if (((uint64_t)a3 != (uint64_t)0)) {
                r1 = ((uint64_t (*)(uint64_t, uint8_t*))DAT_142c17ab0)((t0 + (uint64_t)a2), a3);
                t2 = DAT_142c17ab0;
                if ((r1 == (uint64_t)0)) {
                    *(uint64_t*)(a1) = (uint64_t)0;
                    return a1;
                } else {
                    FUN_1429727f0(self, a1, a2, ((uint32_t)r1 - *(uint32_t*)(self)));
                    return a1;
                }
            } else {
                *(uint64_t*)(a1) = (uint64_t)0;
                return a1;
            }
        } else {
            *(uint64_t*)(a1) = (uint64_t)0;
            return a1;
        }
    } else {
        *(uint64_t*)(a1) = (uint64_t)0;
        return a1;
    }
}
}   // namespace f4m_1429728f0

// @f4 0x142972990
namespace f4m_142972990 {
// src: PC_PDB_2019 0x142972990

struct NiStringFind142972990
{
    char* m_kHandle;
    unsigned int Find(char c, unsigned int uiStart) const;
};

unsigned int NiStringFind142972990::Find(char c, unsigned int uiStart) const
{
    if (!m_kHandle || uiStart >= *(unsigned int*)(m_kHandle - 8))
        return 0xffffffff;
    const char* found = strchr(m_kHandle + uiStart, c);
    if (!found)
        return 0xffffffff;
    int offset = (int)(found - m_kHandle);
    return offset < 0 ? 0xffffffffu : (unsigned int)offset;
}
}   // namespace f4m_142972990

// @f4 0x1429729e0
namespace f4m_1429729e0 {
struct String_1429729e0 {
    char* data;
};

int FUN_1429729e0(String_1429729e0* self, const char* sub, uint32_t start)
{
    if (!self->data || start >= *(uint32_t*)(self->data - 8) || !sub || !*sub)
        return -1;
    char* found = strstr(self->data + start, sub);
    if (!found)
        return -1;
    int index = (int)(found - self->data);
    if (index < 0)
        index = -1;
    return index;
}
}   // namespace f4m_1429729e0

// @f4 0x142972a40
namespace f4m_142972a40 {
class NiString {
public:
    char* handle;
    unsigned int Length() const
    {
        return handle ? static_cast<unsigned int>(reinterpret_cast<const size_t*>(handle)[-1]) : 0;
    }

    unsigned int Find(const char* text, unsigned int start = 0) const
    {
        if (!handle || start >= Length() || !text || !*text)
            return static_cast<unsigned int>(-1);
        const char* found = strstr(handle + start, text);
        if (!found)
            return static_cast<unsigned int>(-1);
        int offset = static_cast<int>(found - handle);
        return offset < 0 ? static_cast<unsigned int>(-1) : offset;
    }

    bool Contains(const char* text) const;
};

// src: PC_PDB_2019 0x142972a40
bool NiString::Contains(const char* text) const
{
    return Find(text) != static_cast<unsigned int>(-1);
}
}   // namespace f4m_142972a40

// @f4 0x142972aa0
namespace f4m_142972aa0 {
// src: PC_PDB_2019 0x142972aa0
class NiString
{
public:
    unsigned int Length() const;
    bool ContainsNoCase(const char* pcStr) const;
    char* m_kHandle;
};

bool NiString::ContainsNoCase(const char* pcStr) const
{
    const char* pcHandle = m_kHandle;
    if (pcHandle == pcStr && pcStr != NULL)
        return true;
    if (pcStr == NULL || pcHandle == NULL)
        return false;
    size_t stLen = strlen(pcStr);
    for (unsigned int ui = 0; ui < Length(); ui++)
    {
        if (_strnicmp(&pcHandle[ui], pcStr, stLen) == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_142972aa0

// @f4 0x142972b70
namespace f4m_142972b70 {
class NiString
{
public:
    char* m_kHandle;

    unsigned int FindReverse(char c) const;
};

// src: PC_PDB_2019 0x142972b70
unsigned int NiString::FindReverse(char c) const
{
    if (m_kHandle == nullptr)
        return 0xFFFFFFFFu;
    const char* found = strrchr(m_kHandle, c);
    if (found == nullptr)
        return 0xFFFFFFFFu;
    if (c == 0)
        return 0xFFFFFFFFu;
    int diff = static_cast<int>(found - m_kHandle);
    return diff < 0 ? 0xFFFFFFFFu : static_cast<unsigned int>(diff);
}
}   // namespace f4m_142972b70

// @f4 0x142972bd0
namespace f4m_142972bd0 {
struct String_142972bd0
{
    int32_t FUN_142972bd0(const char* characters, uint32_t start) const;

    char* text;
};

// Returns the index of the first character at or after start that is one of characters, or -1 when there is none.
int32_t String_142972bd0::FUN_142972bd0(const char* characters, uint32_t start) const
{
    if (!characters || !*characters || !text)
        return -1;
    const char* found = strpbrk(text + start, characters);
    if (!found)
        return -1;
    int32_t index = (int32_t)(found - text);
    if (index < 0)
        index = -1;
    return index;
}
}   // namespace f4m_142972bd0

// @f4 0x142972c20
namespace f4m_142972c20 {
void NiFree(void* pvMem) throw();
extern "C" char* FUN_142974f60(size_t stCount) throw();

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = FUN_142974f60(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    size_t Length() const
    {
        return m_kHandle == 0 ? 0 : GetLength(m_kHandle);
    }

    NiString Mid(unsigned int uiBegin, unsigned int uiCount) const throw();
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0) return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0) return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0) Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle) { NiFree(GetRealBufferStart(kHandle)); kHandle = 0; }
    }
    void CalcLength()
    {
        if (m_kHandle == 0) return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};


// src: PC_PDB_2019 0x142972c20
NiString NiString::Mid(unsigned int uiBegin, unsigned int uiCount) const throw()
{
    unsigned int uiEnd = uiBegin + uiCount;
    if (uiEnd > (unsigned int)Length() || uiCount == 0xffffffff)
        uiEnd = (unsigned int)Length();

    if (uiBegin < uiEnd && m_kHandle != 0 && uiBegin < (unsigned int)Length() && uiEnd <= (unsigned int)Length())
    {
        NiString kString(uiEnd - uiBegin + 2);
        strncpy_s(kString.m_kHandle, (size_t)(uiEnd - uiBegin) + 1, m_kHandle + uiBegin, uiEnd - uiBegin);
        kString.m_kHandle[uiEnd - uiBegin] = 0;
        kString.CalcLength();
        return kString;
    }
    return NiString();
}
}   // namespace f4m_142972c20

// @f4 0x142972f90
namespace f4m_142972f90 {
void NiFree(void* pvMem);

// src: Gamebryo (NiString: a reference-counted string handle with its header in front of the characters)
class NiString
{
public:
    typedef char* StringHandle;

    explicit NiString(size_t stBuffLength)
    {
        m_kHandle = Allocate(stBuffLength);
        m_kHandle[0] = '\0';
        CalcLength();
    }
    explicit NiString(StringHandle kHandle) : m_kHandle(kHandle) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString()
    {
        DecRefCount(m_kHandle);
    }

    unsigned int Length() const { return (unsigned int)GetLength(m_kHandle); }
    static size_t GetLength(const StringHandle& kHandle) { if (kHandle == 0) return 0; return GetHeader(kHandle)->m_cchStringLength; }

    unsigned int Find(const char* pcString, unsigned int uiStart = 0) const
    {
        if (uiStart >= Length() || pcString[0] == '\0')
            return (unsigned int)-1;

        const char* pcFound = strstr(m_kHandle + uiStart, pcString);
        if (pcFound == 0)
            return (unsigned int)-1;

        int iIndex = (int)(pcFound - m_kHandle);
        if (iIndex < 0)
            return (unsigned int)-1;
        return iIndex;
    }
    void Replace(const char* pcWhatToReplace, const char* pcReplaceWith);

protected:
    struct StringHeader
    {
        size_t m_cbBufferSize;
        LONG64 m_RefCount;
        size_t m_cchStringLength;
    };

    static char* Allocate(size_t stCount);
    static char* AllocateAndCopyHandle(StringHandle kHandle);
    size_t GetRefCount() const { if (m_kHandle == 0) return 0; return GetHeader(m_kHandle)->m_RefCount; }
    bool Resize(unsigned int uiDelta);
    void CopyOnWrite(bool bForceCopy = false)
    {
        if (GetRefCount() > 1 || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(kOldHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetHeader(StringHandle kHandle) { return (StringHeader*)(kHandle - sizeof(StringHeader)); }
    static void IncRefCount(StringHandle kHandle)
    {
        if (kHandle)
            InterlockedIncrement64(&GetHeader(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle)
        {
            StringHeader* pkHeader = GetHeader(kHandle);
            InterlockedDecrement64(&pkHeader->m_RefCount);
            if (pkHeader->m_RefCount == 0)
                Deallocate(kHandle);
            kHandle = 0;
        }
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetHeader(kHandle));
            kHandle = 0;
        }
    }
    void CalcLength()
    {
        if (m_kHandle)
            GetHeader(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

// NiString::Replace: replaces every occurrence of pcWhatToReplace with pcReplaceWith.
// src: PC_PDB_2019 0x142972f90
void NiString::Replace(const char* pcWhatToReplace, const char* pcReplaceWith)
{
    if (pcWhatToReplace == 0 || pcReplaceWith == 0)
        return;

    unsigned int uiWhatLength = (unsigned int)strlen(pcWhatToReplace);
    unsigned int uiWithLength = (unsigned int)strlen(pcReplaceWith);
    unsigned int uiOccurrences = 0;
    unsigned int uiOrigLength = Length();
    unsigned int uiStart = 0;

    while (uiStart < uiOrigLength && uiStart != (unsigned int)-1)
    {
        uiStart = Find(pcWhatToReplace, uiStart);
        if (uiStart != (unsigned int)-1)
        {
            uiOccurrences++;
            uiStart += uiWhatLength;
        }
    }

    if (uiOccurrences > 0)
    {
        unsigned int uiNewLength = uiOrigLength + uiOccurrences * (uiWithLength - uiWhatLength);
        if (uiNewLength > uiOrigLength)
        {
            if (!Resize(uiNewLength - uiOrigLength))
                CopyOnWrite();
        }
        else
        {
            CopyOnWrite();
        }

        uiStart = 0;
        while (uiStart < uiNewLength && uiOccurrences > 0)
        {
            char* pcStart = strstr(m_kHandle + uiStart, pcWhatToReplace);
            char* pcEnd = pcStart + uiWhatLength;
            memmove(pcStart + uiWithLength, pcEnd, strlen(pcEnd) + 1);
            memcpy(pcStart, pcReplaceWith, uiWithLength);
            uiOccurrences--;
            uiStart = (unsigned int)(pcStart - m_kHandle) + uiWithLength;
        }

        CalcLength();
    }
}
}   // namespace f4m_142972f90
