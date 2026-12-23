// src/f4staging/f4blk_142970000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x142973170
namespace f4m_142973170 {
void FUN_141b3d920(void* p);
char* FUN_142975070(char* handle);
struct NiString;
char* FUN_142975590(NiString* self, const char* fmt, char* args);

struct Header_142973170
{
    uint64_t capacity;              // 0x00
    long long refCount;    // 0x08
    uint64_t length;                // 0x10
};

inline void Dec_142973170(volatile long long* v) { _InterlockedDecrement64(v); }
inline void Inc_142973170(volatile long long* v) { _InterlockedIncrement64(v); }

struct NiString
{
    char* data;

    void FUN_142973170(const char* fmt, ...);
};

void NiString::FUN_142973170(const char* fmt, ...)
{
    char* old = data;
    if (old)
        Inc_142973170(&((Header_142973170*)(old - 0x18))->refCount);
    char* current = data;
    data = FUN_142975070(current);
    if (current)
    {
        Header_142973170* header = (Header_142973170*)(current - 0x18);
        Dec_142973170(&header->refCount);
        if (header->refCount == 0)
            FUN_141b3d920(header);
    }
    va_list args;
    va_start(args, fmt);
    data = FUN_142975590(this, fmt, args);
    va_end(args);
    if (old)
    {
        Header_142973170* header = (Header_142973170*)(old - 0x18);
        Dec_142973170(&header->refCount);
        if (header->refCount == 0)
            FUN_141b3d920(header);
    }
}
}   // namespace f4m_142973170

// @f4 0x142973200
namespace f4m_142973200 {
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

    unsigned int Length() const;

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

// src: PC_PDB_2019 0x142973200
void NiString::ToUpper()
{
    if (m_kHandle == 0)
        return;
    CopyOnWrite();
    for (unsigned int ui = 0; ui < Length(); ui++)
    {
        char c = m_kHandle[ui];
        if (c >= 'a' && c <= 'z')
            m_kHandle[ui] = c - 'a' + 'A';
    }
}
}   // namespace f4m_142973200

// @f4 0x142973290
namespace f4m_142973290 {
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

    unsigned int Length() const;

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

// src: PC_PDB_2019 0x142973290
void NiString::ToLower()
{
    if (m_kHandle == 0)
        return;
    CopyOnWrite();
    for (unsigned int ui = 0; ui < Length(); ui++)
    {
        char c = m_kHandle[ui];
        if (c >= 'A' && c <= 'Z')
            m_kHandle[ui] = c - 'A' + 'a';
    }
}
}   // namespace f4m_142973290

// @f4 0x142973320
namespace f4m_142973320 {
// src: PC_PDB_2019 0x141b3d920
void NiFree(void* mem);

class NiString
{
public:
    // src: reasoned name
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    // src: PC_PDB_2019 0x142972530
    unsigned int Length() const
    {
        return (unsigned int)GetLength(m_kHandle);
    }

    void Reverse();

protected:
    // src: reasoned name
    static StringHeader* GetHeader(char* handle)
    {
        return (StringHeader*)(handle - sizeof(StringHeader));
    }

    // src: reasoned name
    static size_t GetLength(char* handle)
    {
        if (handle == 0)
            return 0;
        else
            return GetHeader(handle)->m_cchStringLength;
    }

    // src: PC_PDB_2019 0x142975070
    static char* AllocateAndCopyHandle(char* handle);

    // src: reasoned name
    static void Deallocate(char* handle)
    {
        if (handle)
            NiFree(GetHeader(handle));
    }

    // src: reasoned name
    static void DecRefCount(char* handle)
    {
        if (handle == 0)
            return;
        StringHeader* header = GetHeader(handle);
        _InterlockedDecrement64((long long*)&header->m_RefCount);
        if (header->m_RefCount == 0)
            Deallocate(handle);
    }

    // src: PC_PDB_2019 0x142975470
    void CopyOnWrite(bool bForceCopy = false)
    {
        if ((m_kHandle && GetHeader(m_kHandle)->m_RefCount > 1) || bForceCopy)
        {
            char* oldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(oldHandle);
            DecRefCount(oldHandle);
        }
    }

    // src: reasoned name
    char* m_kHandle;
};

// src: PC_PDB_2019 0x142973320
void NiString::Reverse()
{
    if (m_kHandle == 0 || Length() < 2)
        return;

    CopyOnWrite();

    unsigned int uiEnd = Length() - 1;
    for (unsigned int uiBegin = 0; uiBegin < uiEnd; uiBegin++, uiEnd--)
    {
        char c = m_kHandle[uiBegin];
        m_kHandle[uiBegin] = m_kHandle[uiEnd];
        m_kHandle[uiEnd] = c;
    }
}
}   // namespace f4m_142973320

// @f4 0x1429733d0
namespace f4m_1429733d0 {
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

    void TrimLeft(char c);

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

// NiString::TrimLeft: removes every leading c.
// src: PC_PDB_2019 0x1429733d0
void NiString::TrimLeft(char c)
{
    if (c == '\0' || m_kHandle == 0)
        return;

    CopyOnWrite();

    unsigned int uiTrimCount = 0;
    bool bContinue = true;
    for (unsigned int ui = 0; ui < Length() && bContinue; ui++)
    {
        if (m_kHandle[ui] == c)
            uiTrimCount++;
        else
            bContinue = false;
    }

    if (uiTrimCount > 0)
    {
        memmove(m_kHandle, m_kHandle + uiTrimCount, Length() - uiTrimCount + 1);
        CalcLength();
    }
}
}   // namespace f4m_1429733d0

// @f4 0x1429734d0
namespace f4m_1429734d0 {
void NiFree(void* memory);

class NiString {
public:
    struct StringHeader {
        uint64_t unk00;
        int64_t refCount;
        uint64_t length;
    };

    __forceinline static StringHeader* Header(char* handle) {
        return reinterpret_cast<StringHeader*>(handle) - 1;
    }
    __forceinline static size_t GetLength(char* handle) {
        size_t length = 0;
        if (handle) {
            length = Header(handle)->length;
        }
        return length;
    }
    __forceinline uint32_t Length() const {
        return static_cast<uint32_t>(GetLength(handle));
    }
    __forceinline static void DecRefCount(char* handle) {
        if (handle) {
            StringHeader* header = Header(handle);
            _InterlockedDecrement64(&header->refCount);
            if (header->refCount == 0) {
                NiFree(header);
            }
        }
    }
    __forceinline void CopyOnWrite(bool force = false) {
        if ((handle && static_cast<uint64_t>(Header(handle)->refCount) > 1) || force) {
            char* old = handle;
            handle = FUN_142975070(handle);
            DecRefCount(old);
        }
    }
    __forceinline void CalcLength() {
        if (handle) {
            Header(handle)->length = strlen(handle);
        }
    }

    static char* FUN_142975070(char* handle);
    void FUN_1429734d0(char c);

    char* handle;
};

// Removes trailing c characters.
void NiString::FUN_1429734d0(char c) {
    if (c == 0) {
        return;
    }
    if (!handle) {
        return;
    }
    CopyOnWrite();
    uint32_t count = 0;
    bool keepGoing = true;
    for (int32_t i = Length() - 1; i >= 0 && keepGoing; --i) {
        if (handle[i] == c) {
            ++count;
        } else {
            keepGoing = false;
        }
    }
    if (count > 0) {
        *(handle + Length() - count) = 0;
        CalcLength();
    }
}
}   // namespace f4m_1429734d0

// @f4 0x1429735b0
namespace f4m_1429735b0 {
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

    void Concatenate(const char* pcString);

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

// NiString::Concatenate: appends pcString, also when pcString points into this string's own buffer.
// src: PC_PDB_2019 0x1429735b0
void NiString::Concatenate(const char* pcString)
{
    if (pcString == 0)
        return;

    unsigned int uiLength = (unsigned int)strlen(pcString);
    if (uiLength > 0)
    {
        StringHandle kHandle = m_kHandle;
        bool bHandleHeld = false;
        if (pcString == m_kHandle)
        {
            IncRefCount(kHandle);
            if (!Resize(uiLength))
                CopyOnWrite(true);
            bHandleHeld = true;
        }
        else
        {
            if (!Resize(uiLength))
                CopyOnWrite();
        }

        strcpy_s(m_kHandle + Length(), uiLength + 1, pcString);
        CalcLength();

        if (bHandleHeld)
            DecRefCount(kHandle);
    }
}
}   // namespace f4m_1429735b0

// @f4 0x142973700
namespace f4m_142973700 {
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

// src: PC_PDB_2019 0x142973700
void NiString::Concatenate(char ch)
{
    if (!Resize(1))
        CopyOnWrite();
    size_t stLength = Length();
    m_kHandle[stLength] = ch;
    m_kHandle[stLength + 1] = 0;
    CalcLength();
}
}   // namespace f4m_142973700

// @f4 0x1429737b0
namespace f4m_1429737b0 {
extern "C" {
extern const char DAT_142c937f4[];
extern const char DAT_142c937ec[];
}

struct NiString_1429737b0 {
    const char* m_kHandle;
    bool ToBool(bool& b) const;
};

// Parses a boolean value from the string after skipping leading whitespace.
// src: PC_PDB_2019 0x1429737b0
bool NiString_1429737b0::ToBool(bool& b) const {
    size_t len = 0;
    if (m_kHandle) {
        len = *reinterpret_cast<const size_t*>(m_kHandle - 8);
    }
    bool ws = true;
    uint32_t i = 0;
    if (static_cast<uint32_t>(len) != 0) {
        const char* p = m_kHandle;
        do {
            if (!ws) break;
            char c = *p;
            if (c != '\t' && c != ' ') ws = false;
            ++i;
            ++p;
        } while (i < static_cast<uint32_t>(len));
    }
    const char* s = m_kHandle + i - 1;
    if (strlen(s) < 4) return false;
    if (_strnicmp(s, DAT_142c937f4, 4) == 0) {
        b = true;
        return true;
    }
    if (_strnicmp(s, DAT_142c937ec, 4) == 0) {
        b = false;
        return true;
    }
    return false;
}
}   // namespace f4m_1429737b0

// @f4 0x142973910
namespace f4m_142973910 {
class NiString {
public:
    char* handle;

    unsigned int FindOneOf(const char* characters, unsigned int start = 0) const
    {
        if (!characters || !*characters || !handle)
            return static_cast<unsigned int>(-1);
        const char* found = strpbrk(handle + start, characters);
        if (found) {
            int offset = static_cast<int>(found - handle);
            if (offset >= 0)
                return offset;
        }
        return static_cast<unsigned int>(-1);
    }

    bool ToInt(int& value);
};

// src: PC_PDB_2019 0x142973910
bool NiString::ToInt(int& value)
{
    if (!handle)
        return false;
    value = atoi(handle);
    if (value == 0 && FindOneOf("-0") == static_cast<unsigned int>(-1))
        return false;
    return true;
}
}   // namespace f4m_142973910
