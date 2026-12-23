// src/f4staging/f4blk_142970000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x142975070
namespace f4m_142975070 {
uint64_t FUN_141b3d6c0(uint64_t);

uint64_t FUN_142975070(uint64_t arg1)
{
    if (!(arg1 != 0)) {
        return static_cast<uint64_t>(0);
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 - 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 - 0x8);
    const uint64_t callResult1 = FUN_141b3d6c0(value1);
    *reinterpret_cast<uint64_t*>(callResult1) = value1;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = 1;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = value2;
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(callResult1 + 0x18), static_cast<size_t>(value2 + 0x1), reinterpret_cast<const void*>(arg1), static_cast<size_t>(value2 + 0x1)));
    return callResult1 + 0x18;
}
}   // namespace f4m_142975070

// @f4 0x1429750e0
namespace f4m_1429750e0 {
struct Holder_1429750e0 {
    char* data;
};
void FUN_141b3d920(void* block);

// Frees the held block (it starts 0x18 bytes before the data), if any, and clears the holder.
void FUN_1429750e0(Holder_1429750e0* holder)
{
    if (holder->data) {
        FUN_141b3d920(holder->data - 0x18);
        holder->data = 0;
    }
}
}   // namespace f4m_1429750e0

// @f4 0x142975130
namespace f4m_142975130 {
struct Holder_142975130 {
    char* text;
};
void FUN_141b3d920(void* block);

// Releases the shared text (reference count 16 bytes before it), freeing its block (24 bytes before) on the last one.
void FUN_142975130(Holder_142975130* holder)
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
}   // namespace f4m_142975130

// @f4 0x1429752d0
namespace f4m_1429752d0 {
void NiFree(void* apMem);

class NiString
{
protected:
    static char* Allocate(size_t auiStrLength);

    static size_t GetRealBufferSize(char* apHandle)
    {
        if (apHandle == 0)
            return 0;
        return *reinterpret_cast<size_t*>(apHandle - 0x18) - 0x18;
    }

    static size_t GetLength(const char* apHandle)
    {
        if (apHandle == 0)
            return 0;
        return *reinterpret_cast<const size_t*>(apHandle - 8);
    }

    static __int64* GetRefCountPtr(char* apHandle)
    {
        return reinterpret_cast<__int64*>(apHandle - 0x10);
    }

    void Deallocate(char*& arpHandle)
    {
        if (arpHandle)
        {
            NiFree(arpHandle - 0x18);
            arpHandle = 0;
        }
    }

    void DecRefCount(char*& arpHandle)
    {
        if (arpHandle)
        {
            __int64* pRefCount = GetRefCountPtr(arpHandle);
            _InterlockedDecrement64(pRefCount);
            if (*pRefCount == 0)
            {
                Deallocate(arpHandle);
            }
            arpHandle = 0;
        }
    }

    void CalcLength()
    {
        if (m_kHandle)
        {
            *reinterpret_cast<size_t*>(m_kHandle - 8) = strlen(m_kHandle);
        }
    }

    bool Resize(unsigned int uiDelta);

private:
    char* m_kHandle;
};

// src: PC_PDB_2019 0x1429752d0
bool NiString::Resize(unsigned int uiDelta)
{
    size_t stNewSize = static_cast<unsigned int>(GetLength(m_kHandle)) + uiDelta;
    if (stNewSize + 1 > GetRealBufferSize(m_kHandle))
    {
        char* pcNewHandle = Allocate(stNewSize);
        unsigned int uiCopyLen = static_cast<unsigned int>(GetLength(m_kHandle));
        memcpy_s(pcNewHandle, stNewSize, m_kHandle, static_cast<unsigned int>(GetLength(m_kHandle)));
        pcNewHandle[uiCopyLen] = '\0';
        DecRefCount(m_kHandle);
        m_kHandle = pcNewHandle;
        CalcLength();
        return true;
    }
    return false;
}
}   // namespace f4m_1429752d0

// @f4 0x1429753d0
namespace f4m_1429753d0 {
// Frees an allocation through the engine allocator.  src: symbol (?NiFree@@YAXPEAX@Z)
extern "C" void FUN_141b3d920(void* pBlock);

// The header in front of a reference-counted payload: the payload starts at
// +0x18 and the shared 64-bit count sits at +0x08.  src: reasoned name
struct RefCountHeader
{
    uint32_t m_uiPad00;              // +0x00
    uint32_t m_uiPad04;
    long long m_iRefCount;           // +0x08
    uint64_t m_uiPad10;              // +0x10
};

// Assigns one reference-counted pointer to another.  src: reasoned name
void FUN_1429753d0(void** ppDst, void** ppSrc)
{
    void* pOld = *ppDst;
    if (*ppSrc == pOld)
        return;

    if (pOld != 0)
    {
        RefCountHeader* pOldHeader = (RefCountHeader*)((char*)pOld - 0x18);
        _InterlockedDecrement64(&pOldHeader->m_iRefCount);
        if (pOldHeader->m_iRefCount == 0)
        {
            if (*ppDst != 0)
            {
                FUN_141b3d920((char*)*ppDst - 0x18);
                *ppDst = 0;
            }
        }
        *ppDst = 0;
    }

    if (*ppSrc != 0)
    {
        RefCountHeader* pNewHeader = (RefCountHeader*)((char*)*ppSrc - 0x18);
        _InterlockedIncrement64(&pNewHeader->m_iRefCount);
    }

    *ppDst = *ppSrc;
}
}   // namespace f4m_1429753d0

// @f4 0x142975470
namespace f4m_142975470 {
void NiFree(void* p);

struct Header_142975470
{
    uint64_t capacity;              // 0x00
    unsigned long long refCount;    // 0x08
    uint64_t length;                // 0x10
};

class NiString
{
protected:
    void CopyOnWrite(bool bForceCopy);
    static char* AllocateAndCopyHandle(char* pcHandle);

public:
    char* m_kHandle;
};

// src: PC_PDB_2019 0x142975470
void NiString::CopyOnWrite(bool bForceCopy)
{
    char* old = m_kHandle;
    if ((old && ((Header_142975470*)(old - 0x18))->refCount > 1) || bForceCopy)
    {
        m_kHandle = AllocateAndCopyHandle(old);
        if (old)
        {
            Header_142975470* header = (Header_142975470*)(old - 0x18);
            _InterlockedDecrement64((long long*)&header->refCount);
            if (header->refCount == 0)
                NiFree(header);
        }
    }
}
}   // namespace f4m_142975470

// @f4 0x1429754d0
namespace f4m_1429754d0 {
// NiString::CopyOnWriteAndResize  // src: PDB 1.10.155

void NiFree(void* pvMemory);

struct NiStringHandle
{
    void* m_pvUnk00;
    uint64_t m_uiRefCount;
    uint64_t m_uiUnk10;
    char m_acString[1];
};

class NiString
{
public:
    void FUN_1429754d0(unsigned int uiSize, bool bForceCopy);

protected:
    bool Resize(unsigned int uiSize);
    static char* AllocateAndCopyHandle(char* pcData);

    char* m_pcData;
};

void NiString::FUN_1429754d0(unsigned int uiSize, bool bForceCopy)
{
    if (Resize(uiSize))
        return;

    char* pcOld = m_pcData;
    if ((pcOld && reinterpret_cast<NiStringHandle*>(pcOld - 0x18)->m_uiRefCount > 1) || bForceCopy)
    {
        m_pcData = AllocateAndCopyHandle(pcOld);
        if (pcOld)
        {
            NiStringHandle* pkOld = reinterpret_cast<NiStringHandle*>(pcOld - 0x18);
            _InterlockedDecrement64(reinterpret_cast<__int64*>(&pkOld->m_uiRefCount));
            if (pkOld->m_uiRefCount == 0)
                NiFree(pkOld);
        }
    }
}
}   // namespace f4m_1429754d0

// @f4 0x142975590
namespace f4m_142975590 {
// src: PC_PDB_2019 0x142975590
// NiString owns a handle to a buffer with a 24-byte header before the characters.
struct NiString
{
    char* m_kHandle;  // src: PDB 1.10.155

    char* vformat(const char* fmt, char* argPtr);  // src: PC_PDB_2019 0x142975590
};

extern "C" __declspec(dllimport) int _vsnprintf_s(char* buffer, size_t bufferSize, size_t count, const char* format, char* argPtr);
extern "C" void* FUN_141b3d6c0(size_t size);
extern "C" void FUN_141b3d920(void* ptr);

char* NiString::vformat(const char* fmt, char* argPtr)  // src: PC_PDB_2019 0x142975590
{
    char* handle = m_kHandle;
    size_t capacity;
    if (handle == nullptr)
        capacity = 0;
    else
        capacity = *(size_t*)(handle - 0x18) - 0x18;

    int written = -1;
    if (capacity != 0)
        _vsnprintf_s(handle, capacity, capacity - 1, fmt, argPtr);

    while (true)
    {
        if (written >= 0)
        {
            if (handle == nullptr)
                goto allocate;
            if ((unsigned int)written != capacity - 1)
                break;
        }
        if (handle != nullptr)
            FUN_141b3d920(handle - 0x18);

    allocate:
        size_t doubled = capacity + capacity;
        if (doubled == 0)
            doubled = 1;
        size_t wanted = (unsigned int)(doubled + 25);
        size_t allocSize;
        if (wanted < 0x20)
            allocSize = 0x20;
        else if (wanted < 0x40)
            allocSize = 0x40;
        else if (wanted < 0x80)
            allocSize = 0x80;
        else if (wanted < 0xff)
            allocSize = 0xff;
        else if (wanted < 0x200)
            allocSize = 0x200;
        else if (wanted < 0x400)
            allocSize = 0x400;
        else
            allocSize = wanted + 1;

        void* memory = FUN_141b3d6c0(allocSize);
        *(size_t*)memory = allocSize;
        handle = (char*)memory + 0x18;
        *(size_t*)((char*)memory + 8) = 1;
        *(size_t*)((char*)memory + 0x10) = 0;

        if (handle == nullptr)
            capacity = 0;
        else
            capacity = *(size_t*)(handle - 0x18) - 0x18;

        written = _vsnprintf_s(handle, capacity, capacity - 1, fmt, argPtr);
    }

    handle[written] = '\0';
    *(long long*)(handle - 8) = written;
    return handle;
}
}   // namespace f4m_142975590

// @f4 0x1429757c0
namespace f4m_1429757c0 {
struct BSFixedString_1429757c0 {
    const char* data;
};

extern "C" const char* __fastcall FUN_141b41fe0(const BSFixedString_1429757c0* s);

struct NiString_1429757c0 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x1429757c0
bool CompareNiFixed_1429757c0(const NiString_1429757c0& a, const BSFixedString_1429757c0& b) {
    return a.Compare(FUN_141b41fe0(&b)) == 0;
}
}   // namespace f4m_1429757c0

// @f4 0x142975970
namespace f4m_142975970 {
struct BSFixedString_142975970 {
    const char* data;
};

extern "C" const char* __fastcall FUN_141b41fe0(const BSFixedString_142975970* s);

struct NiString_142975970 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975970
bool CompareNiFixed_142975970(const NiString_142975970& a, const BSFixedString_142975970& b) {
    return a.Compare(FUN_141b41fe0(&b)) != 0;
}
}   // namespace f4m_142975970

// @f4 0x142975a60
namespace f4m_142975a60 {
struct BSFixedString_142975a60 {
    const char* data;
};

extern "C" const char* __fastcall FUN_141b41fe0(const BSFixedString_142975a60* s);

struct NiString_142975a60 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975a60
bool CompareFixedNi_142975a60(const BSFixedString_142975a60& a, const NiString_142975a60& b) {
    return b.Compare(FUN_141b41fe0(&a)) != 0;
}
}   // namespace f4m_142975a60

// @f4 0x142975bb0
namespace f4m_142975bb0 {
struct BSFixedString_142975bb0 {
    const char* data;
};

extern "C" const char* __fastcall FUN_141b41fe0(const BSFixedString_142975bb0* s);

struct NiString_142975bb0 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975bb0
bool CompareNiFixed_142975bb0(const NiString_142975bb0& a, const BSFixedString_142975bb0& b) {
    return a.Compare(FUN_141b41fe0(&b)) < 0;
}
}   // namespace f4m_142975bb0

// @f4 0x142975ca0
namespace f4m_142975ca0 {
struct BSFixedString_142975ca0 {
    const char* data;
};

extern "C" const char* __fastcall FUN_141b41fe0(const BSFixedString_142975ca0* s);

struct NiString_142975ca0 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975ca0
bool CompareFixedNi_142975ca0(const BSFixedString_142975ca0& a, const NiString_142975ca0& b) {
    return b.Compare(FUN_141b41fe0(&a)) > 0;
}
}   // namespace f4m_142975ca0

// @f4 0x142975df0
namespace f4m_142975df0 {
struct NiString { const char* m_pcString; };
struct BSFixedString { const char* QString() const; };

bool FUN_142975df0(const NiString& s1, const BSFixedString& s2)
{
    int r;
    const char* p2 = s2.QString();
    if (!p2)
    {
        const char* p1 = s1.m_pcString;
        r = p1 ? *p1 : 0;
    }
    else
    {
        const char* p1 = s1.m_pcString;
        if (!p1) r = -*p2;
        else r = strcmp(p1, p2);
    }
    return r > 0;
}
}   // namespace f4m_142975df0

// @f4 0x142975ee0
namespace f4m_142975ee0 {
struct BSFixedString_142975ee0 {
    const char* data;
};

extern "C" const char* __fastcall FUN_141b41fe0(const BSFixedString_142975ee0* s);

struct NiString_142975ee0 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975ee0
bool CompareFixedNi_142975ee0(const BSFixedString_142975ee0& a, const NiString_142975ee0& b) {
    return b.Compare(FUN_141b41fe0(&a)) < 0;
}
}   // namespace f4m_142975ee0
