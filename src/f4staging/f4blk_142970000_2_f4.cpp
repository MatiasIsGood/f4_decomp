// src/f4staging/f4blk_142970000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x1429727f0
namespace f4m_1429727f0 {
void NiFree(void* pvMem);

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

    NiString GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const;
    NiString Mid(unsigned int uiStart, unsigned int uiCount) const;
    NiString Left(unsigned int uiCount) const;
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHandle Allocate(size_t stCount);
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
// src: PC_PDB_2019 0x1429727f0
NiString NiString::GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const
{
    if (uiBegin < uiEnd && m_kHandle != 0 && uiBegin < Length() && uiEnd <= Length())
    {
        size_t stLength = uiEnd - uiBegin;
        NiString kString((unsigned int)(stLength + 2));
        NiStrncpy(kString.m_kHandle, stLength + 1, m_kHandle + uiBegin, stLength);
        kString.m_kHandle[uiEnd - uiBegin] = 0;
        kString.CalcLength();
        return kString;
    }
    return NiString();
}
}   // namespace f4m_1429727f0

// @f4 0x142972d40
namespace f4m_142972d40 {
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

    NiString Left(unsigned int uiCount) const;

protected:
    struct StringHeader
    {
        size_t m_cbBufferSize;
        LONG64 m_RefCount;
        size_t m_cchStringLength;
    };

    static char* Allocate(size_t stCount);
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

// NiString::Left: a new string holding the first uiCount characters.
// src: PC_PDB_2019 0x142972d40
NiString NiString::Left(unsigned int uiCount) const
{
    unsigned int uiStart = 0;
    unsigned int uiEnd = uiStart + uiCount;
    if (uiEnd > Length())
        uiEnd = Length();

    if (uiStart < uiEnd && uiStart < Length() && uiEnd <= Length())
    {
        NiString kString(uiEnd - uiStart + 2);
        strncpy_s(kString.m_kHandle, (size_t)(uiEnd - uiStart) + 1, m_kHandle + uiStart, (size_t)(uiEnd - uiStart));
        kString.m_kHandle[uiEnd - uiStart] = '\0';
        kString.CalcLength();
        return kString;
    }

    return NiString((StringHandle)0);
}
}   // namespace f4m_142972d40

// @f4 0x142972e60
namespace f4m_142972e60 {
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

    NiString Right(unsigned int uiCount) const;

protected:
    struct StringHeader
    {
        size_t m_cbBufferSize;
        LONG64 m_RefCount;
        size_t m_cchStringLength;
    };

    static char* Allocate(size_t stCount);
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

// NiString::Right: a new string holding the last uiCount characters.
// src: PC_PDB_2019 0x142972e60
NiString NiString::Right(unsigned int uiCount) const
{
    unsigned int uiStart = 0;
    unsigned int uiEnd = Length();
    int iStart = (int)(uiEnd - uiCount);
    if (iStart > 0)
        uiStart = iStart;
    if (uiEnd > Length())
        uiEnd = Length();

    if (uiStart < uiEnd && uiStart < Length() && uiEnd <= Length())
    {
        NiString kString(uiEnd - uiStart + 2);
        strncpy_s(kString.m_kHandle, (size_t)(uiEnd - uiStart) + 1, m_kHandle + uiStart, (size_t)(uiEnd - uiStart));
        kString.m_kHandle[uiEnd - uiStart] = '\0';
        kString.CalcLength();
        return kString;
    }

    return NiString((StringHandle)0);
}
}   // namespace f4m_142972e60
