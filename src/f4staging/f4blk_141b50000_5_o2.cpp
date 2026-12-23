// src/f4staging/f4blk_141b50000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141b55290
namespace f4m_141b55290 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);

struct Pending_141b55290 {
    uint32_t flags;
    uint32_t unk04, unk08, unk0c, unk10;
};

// src: RTTI
class BSFile;

void FUN_141b47420(Pending_141b55290* pending, void* argument);
void FUN_141b55e00(BSFile* file);

// src: RTTI
class BSFile {
public:
    uint64_t unk00, unk08, unk10;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    void* buffer;
    Pending_141b55290 pending;
    bool ready;

    bool FUN_141b55290(void* argument);
};

static inline void ReleaseBlock_141b55290(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

bool BSFile::FUN_141b55290(void* argument)
{
    uint32_t state = pending.flags & 0x3fffffff;
    if (state == 0 || state == 3)
        return true;
    void* block = buffer;
    unk20 = 0;
    unk18 = 0;
    if (block) {
        ReleaseBlock_141b55290(block);
        buffer = 0;
    }
    FUN_141b47420(&pending, argument);
    FUN_141b55e00(this);
    return ready;
}
}   // namespace f4m_141b55290

// @f4 0x141b55360
namespace f4m_141b55360 {
// A buffered file.  src: RTTI (the class owning this virtual function)
class BSFile {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Seek(int64_t offset, int32_t origin);

    void FUN_141b3ed00();
    uint64_t FUN_141b3ea00();
    uint64_t FUN_141b55360();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t mode;
    uint32_t unk3C;
    uint64_t unk40;
    uint32_t bufferState;
    uint32_t unk4C;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t size;
};

// Works the file's size out again: a buffer in state 1 or 3 is flushed first, the file is rewound, and for files
// opened in mode 0 or 3 the size is read from the system. Returns the size.
uint64_t BSFile::FUN_141b55360()
{
    size = 0;
    if (bufferState == 1 || bufferState == 3) {
        FUN_141b3ed00();
    }
    Seek(0, 0);
    uint32_t openMode = mode & 0x3FFFFFFF;
    if (openMode == 0 || openMode == 3) {
        size = FUN_141b3ea00();
    }
    return size;
}
}   // namespace f4m_141b55360

// @f4 0x141b553d0
namespace f4m_141b553d0 {
// Source: disassembly of 0x141b553d0 + PC_PDB_2019 facts: PDB function facts (name, params arString / auiMaxLength, locals ptempBuf / ch),
// PDB class layouts of NiBinaryStream, NiFile, BSSystemFile, BSFile, BSStringT; exe vftable ??_7BSFile@@6B@ slots named by PDB function facts.

// src: PC_PDB_2019 DynamicMemoryManagementPol (empty policy base)
template <class T, int N>
class DynamicMemoryManagementPol {
};

// src: PC_PDB_2019 BSStringT<wchar_t,-1,DynamicMemoryManagementPol> (bscore/bsstring.h:459, 16 bytes)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N> {
public:
    bool Set(const T* apString, uint64_t auiLength);   // src: PC_PDB_2019 BSStringT::Set (map name)
    BSStringT& operator+=(const T* apString);          // src: PC_PDB_2019 BSStringT::operator+= (map name)
    // src: reasoned (the string length, counted when it does not fit the 16-bit field)
    unsigned int GetLength() const { return sLen == 0xFFFF ? (unsigned int)wcslen(pString) : sLen; }

    T* pString;               // 0x00
    unsigned short sLen;      // 0x08
    unsigned short sMaxLen;   // 0x0a
};

// src: PC_PDB_2019 BSSystemFile (bssystem/bssystemfile.h:42, 16 bytes)
class BSSystemFile {
public:
    unsigned int uiFlags;   // 0x00
    void* hFile;            // 0x08
};

// src: PC_PDB_2019 NiBinaryStream (16 bytes, vtable from ??_7NiBinaryStream@@6B@)
class NiBinaryStream {
public:
    struct BufferInfo;   // src: PC_PDB_2019 NiBinaryStream::BufferInfo
    virtual ~NiBinaryStream();
    virtual bool IsGood() = 0;                                 // src: reasoned (slot 1, pure in the base vtable)
    virtual void Seek(int64_t iNumBytes) = 0;                  // src: PC_PDB_2019 NiFile::Seek (slot 2)
    virtual uint64_t GetPosition() const;                      // src: PC_PDB_2019 NiBinaryStream::GetPosition (slot 3)
    virtual void GetBufferInfo(BufferInfo& aInfo);             // src: PC_PDB_2019 NiFile::GetBufferInfo (slot 4)
private:
    virtual uint64_t DoRead(void* apBuffer, uint64_t auiBytes) = 0;          // src: PC_PDB_2019 BSFile::DoRead (slot 5)
    virtual uint64_t DoWrite(const void* apBuffer, uint64_t auiBytes) = 0;   // src: PC_PDB_2019 BSFile::DoWrite (slot 6)
public:
    uint64_t m_uiAbsoluteCurrentPos;   // 0x08
};

// src: PC_PDB_2019 NiFile (80 bytes)
class NiFile : public NiBinaryStream {
public:
    virtual void Seek(int64_t iOffset, int iWhence);   // src: PC_PDB_2019 BSFile::Seek (slot 7); src: reasoned (param names)
    virtual uint64_t GetFileSize() const;              // src: PC_PDB_2019 BSFile::GetFileSize (slot 8)

    uint64_t m_uiBufferAllocSize;     // 0x10
    uint64_t m_uiBufferReadSize;      // 0x18
    uint64_t m_uiPos;                 // 0x20
    uint64_t m_uiCurrentFilePos;      // 0x28
    char* m_pBuffer;                  // 0x30
    BSSystemFile m_kSystemFile;       // 0x38
    int m_eMode;                      // 0x48 NiFile::OpenMode
    bool m_bGood;                     // 0x4c
};

// src: PC_PDB_2019 BSFile (bssystem/bsfile.h:111)
class BSFile : public NiFile {
public:
    virtual bool Open(bool abA, bool abB);                         // src: PC_PDB_2019 BSFile::Open (slot 9); src: reasoned (param names)
    virtual bool OpenByFilePointer(BSSystemFile* apFile);           // src: PC_PDB_2019 BSFile::OpenByFilePointer (slot 10); src: reasoned (param name)
    virtual uint64_t GetSize();                                     // src: PC_PDB_2019 BSFile::GetSize (slot 11)
    virtual uint64_t ReadString(BSStringT<char, -1, DynamicMemoryManagementPol>& arString, uint64_t auiMaxLength);      // src: PC_PDB_2019 BSFile::ReadString (slot 12)
    virtual uint64_t ReadString(BSStringT<wchar_t, -1, DynamicMemoryManagementPol>& arString, uint64_t auiMaxLength);   // src: PC_PDB_2019 BSFile::ReadString (slot 13)
private:
    virtual uint64_t DoRead(void* apBuffer, uint64_t auiBytes);          // src: PC_PDB_2019 BSFile::DoRead (private, slot 5)
    virtual uint64_t DoWrite(const void* apBuffer, uint64_t auiBytes);   // src: PC_PDB_2019 BSFile::DoWrite (private, slot 6)
};

// src: PC_PDB_2019 0x141b553d0
uint64_t BSFile::ReadString(BSStringT<wchar_t, -1, DynamicMemoryManagementPol>& arString, uint64_t auiMaxLength)
{
    unsigned int uiState = m_kSystemFile.uiFlags & 0x3FFFFFFF;   // src: reasoned (the file state bits)
    if (uiState != 0 && uiState != 3)
        Open(false, false);

    wchar_t ptempBuf[260];   // src: PC_PDB_2019 0x141b553d0 local ptempBuf
    wchar_t ch;              // src: PC_PDB_2019 0x141b553d0 local ch
    uint64_t uiTotal = 0;   // src: reasoned (characters stored so far)
    uint64_t uiBytes = 0;   // src: reasoned (bytes read so far)
    uint64_t i = 0;         // src: reasoned (index in the chunk)
    for (;;) {
        uint64_t uiRead = DoRead(&ch, sizeof(ch));   // src: reasoned (bytes this read gave)
        uiBytes += uiRead;
        if (uiRead != sizeof(ch))
            ch = 0;
        if (uiBytes > auiMaxLength)
            ch = 0;
        ptempBuf[i++] = ch;
        if (i == 259 || !ch) {
            ptempBuf[i] = 0;
            if (uiTotal)
                arString += ptempBuf;
            else
                arString.Set(ptempBuf, 0);
            uiTotal += i;
            if (!ch)   // Q14: the end test sits inside the chunk flush, so the index reset follows it as in the game
                break;
            i = 0;
        }
    }
    return arString.GetLength();
}
}   // namespace f4m_141b553d0

// @f4 0x141b55500
namespace f4m_141b55500 {
class DynamicMemoryManagementPol;

template <class T, int N, class Policy>
class BSStringT
{
public:
    bool Set(const T* apString, unsigned __int64 auiLength);
    BSStringT& operator+=(const T* apString);

    unsigned int GetLength() const
    {
        if (sLen == 0xffff)
            return static_cast<unsigned int>(strlen(pString));
        return sLen;
    }

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void DoSeek(__int64 aiOffset, int aiWhence);

    unsigned __int64 uiAbsoluteCurrentPos;
};

class NiFile : public NiBinaryStream
{
public:
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2,
        READ_WRITE = 3
    };

    OpenMode GetOpenMode() const { return static_cast<OpenMode>(uiMode & 0x3fffffff); }

    void* pBuffer;
    unsigned __int64 uiBufferAllocSize;
    unsigned __int64 uiBufferReadSize;
    unsigned __int64 uiPos;
    unsigned __int64 uiLength;
    unsigned int uiMode;
};

class BSFile : public NiFile
{
public:
    virtual unsigned __int64 ReadString(BSStringT<char, -1, DynamicMemoryManagementPol>& arString, unsigned __int64 auiMaxLength);
};

// src: PC_PDB_2019 0x141b55500
unsigned __int64 BSFile::ReadString(BSStringT<char, -1, DynamicMemoryManagementPol>& arString, unsigned __int64 auiMaxLength)
{
    if (GetOpenMode() != READ_ONLY && GetOpenMode() != READ_WRITE)
        DoSeek(0, 0);

    char ptempBuf[260];
    char ch;
    unsigned __int64 uiStored = 0;
    unsigned __int64 uiTotalRead = 0;
    unsigned __int64 uiCount = 0;
    for (;;)
    {
        unsigned __int64 uiRead = DoRead(&ch, 1);
        uiTotalRead += uiRead;
        if (uiRead != 1)
            ch = 0;
        if (uiTotalRead > auiMaxLength)
            ch = 0;
        ptempBuf[uiCount++] = ch;
        if (uiCount == 259 || !ch)
        {
            ptempBuf[uiCount] = 0;
            if (uiStored)
                arString += ptempBuf;
            else
                arString.Set(ptempBuf, 0);
            uiStored += uiCount;
            if (!ch)
                break;
            uiCount = 0;
        }
    }

    return arString.GetLength();
}
}   // namespace f4m_141b55500

// @f4 0x141b55620
namespace f4m_141b55620 {
struct Cls_141b55620 {
    virtual uint64_t Read(void* out, uint32_t count);
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" uint64_t FUN_141b55620(Cls_141b55620* self, char* buf, uint64_t size, uint16_t terminator)
{
    uint64_t total = 0;
    uint64_t written = 0;
    if (size > 1) {
        uint64_t idx = 1;
        do {
            void** vtbl = *reinterpret_cast<void***>(self);
            char ch;
            uint64_t n = reinterpret_cast<uint64_t(*)(Cls_141b55620*, char*, uint32_t)>(vtbl[5])(self, &ch, 1);
            self->unk08 += n;
            total += n;
            if (n != 1) {
                break;
            }
            if (static_cast<int32_t>(ch) == static_cast<int32_t>(terminator)) {
                break;
            }
            buf[idx - 1] = ch;
            ++idx;
            ++written;
        } while (idx < size);
    }
    buf[written] = 0;
    return total;
}
}   // namespace f4m_141b55620

// @f4 0x141b556d0
namespace f4m_141b556d0 {
extern "C" char DAT_142e0f314;

struct Cls_141b556d0 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x170];
    uint64_t unk180;
};

struct Arg_141b556d0 {
    void* data;
    uint16_t unk08;
};

extern "C" uint64_t FUN_141b556d0(Cls_141b556d0* self, Arg_141b556d0* arg, uint8_t flag)
{
    uint16_t ax = arg->unk08;
    uint32_t count;
    if (ax == 0xFFFF) {
        void* r9 = arg->data;
        uint64_t rax = 0xFFFFFFFFFFFFFFFFULL;
        do {
            ++rax;
        } while (*reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(r9) + rax * 2) != 0);
        count = static_cast<uint32_t>(rax);
    } else {
        count = ax;
    }
    void* rcx = arg->data;
    uint64_t* r9 = *reinterpret_cast<uint64_t**>(self);
    void* rdx = &DAT_142e0f314;
    if (rcx != nullptr) {
        rdx = rcx;
    }
    uint64_t r8 = (flag != 0) ? 1ULL : 0ULL;
    r8 += count;
    r8 += r8;
    typedef uint64_t (*Fn)(Cls_141b556d0*, void*, uint64_t);
    uint64_t rax = reinterpret_cast<Fn>(r9[6])(self, rdx, r8);
    self->unk08 += rax;
    self->unk180 += rax;
    return rax >> 1;
}
}   // namespace f4m_141b556d0

// @f4 0x141b55750
namespace f4m_141b55750 {
// src: PC_PDB_2019 0x141b55750

class DynamicMemoryManagementPol {};

template <typename CharT, int MaxLen, class MemoryPolicy>
class BSStringT {
public:
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    size_t QLength() const {
        if (sLen == 0xffff) {
            size_t len = (size_t)-1;
            do {
                len++;
            } while (pString[len] != '\0');
            return len;
        }
        return sLen;
    }

    operator const char*() const {
        return pString ? pString : "";
    }
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes);

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

class NiFile : public NiBinaryStream {
public:
    char pad10[0x50 - 0x10];
};

class BSFile : public NiFile {
public:
    char pad50[0x180 - 0x50];
    unsigned __int64 uiTrueFilePos;

    virtual unsigned __int64 WriteString(BSStringT<char, -1, DynamicMemoryManagementPol> const& arString, bool abBinary);
};

unsigned __int64 BSFile::WriteString(BSStringT<char, -1, DynamicMemoryManagementPol> const& arString, bool abBinary)
{
    unsigned __int64 written = DoWrite(arString, (unsigned __int64)(abBinary ? 1 : 0) + (unsigned int)arString.QLength());
    m_uiAbsoluteCurrentPos += written;
    uiTrueFilePos += written;
    return written;
}
}   // namespace f4m_141b55750

// @f4 0x141b557d0
namespace f4m_141b557d0 {
// src: PC_PDB_2019 0x141b557d0

class BSFixedStringWCS {
public:
    unsigned int QLength() const;
    wchar_t const* QString() const;
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes);

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

class NiFile : public NiBinaryStream {
public:
    char pad10[0x50 - 0x10];
};

class BSFile : public NiFile {
public:
    char pad50[0x180 - 0x50];
    unsigned __int64 uiTrueFilePos;

    unsigned __int64 WriteString(BSFixedStringWCS const& arString, bool abBinary);
};

unsigned __int64 BSFile::WriteString(BSFixedStringWCS const& arString, bool abBinary)
{
    unsigned __int64 size = (unsigned __int64)(arString.QLength() + (abBinary ? 1 : 0)) * sizeof(wchar_t);
    const wchar_t* str = arString.QString();
    unsigned __int64 written = DoWrite(str, size);
    m_uiAbsoluteCurrentPos += written;
    uiTrueFilePos += written;
    return written / sizeof(wchar_t);
}
}   // namespace f4m_141b557d0

// @f4 0x141b55840
namespace f4m_141b55840 {
// src: PC_PDB_2019 0x141b55840
class BSFixedStringCS
{
public:
    unsigned int QLength() const;
    const char* QString() const;
    void* pData;
};

class BSFile
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual unsigned __int64 V6(const void* apBuffer, unsigned __int64 auiBytes); // slot 6
    unsigned __int64 Write(const void* apBuffer, unsigned __int64 auiBytes)
    {
        unsigned __int64 uiWritten = V6(apBuffer, auiBytes);
        uiPos += uiWritten;
        return uiWritten;
    }
    unsigned __int64 WriteString(const BSFixedStringCS& arString, bool abBinary);
    unsigned __int64 uiPos; // 0x08
    char pad[0x170];
    unsigned __int64 uiTrueLength; // 0x180
};

unsigned __int64 BSFile::WriteString(const BSFixedStringCS& arString, bool abBinary)
{
    unsigned __int64 uiWritten = Write(arString.QString(), arString.QLength() + (abBinary ? 1 : 0));
    uiTrueLength += uiWritten;
    return uiWritten;
}
}   // namespace f4m_141b55840

// @f4 0x141b558b0
namespace f4m_141b558b0 {
extern "C" int (*DAT_142c17ab8)(const char*, int);

struct FUN_141b558b0_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
    uint8_t unk3c[0x30];
    char path[0x100];
};

extern "C" bool FUN_141b558b0(FUN_141b558b0_Struct* self)
{
    uint32_t state = self->unk38 & 0x3FFFFFFF;
    if (state == 0 || state == 3) {
        return true;
    }
    return DAT_142c17ab8(self->path, 0) != -1;
}
}   // namespace f4m_141b558b0

// @f4 0x141b558f0
namespace f4m_141b558f0 {
extern "C" int DAT_142e0f0b0;   // NiFile seek origin: set
extern "C" int DAT_142e0f0b4;   // NiFile seek origin: current
extern "C" int DAT_142e0f0b8;   // NiFile seek origin: end

class NiFile {
public:
    enum OpenMode { READ_ONLY, WRITE_ONLY, APPEND_ONLY };

    virtual ~NiFile();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Seek(__int64 aiOffset, int aiWhence);
    virtual void Unk0A();
    virtual unsigned __int64 GetFileSize() const;

protected:
    bool Flush();

    unsigned __int64 m_uiAbsoluteCurrentPos;
    unsigned __int64 m_uiBufferAllocSize;
    __int64 m_uiBufferReadSize;
    __int64 m_uiPos;
    unsigned __int64 m_uiFilePos;
    void* m_pBuffer;
    void* m_pFile;
    void* m_pDirectBuffer;
    OpenMode m_eMode;
    bool m_bGood;
};

class BSFile : public NiFile {
public:
    virtual void Seek(__int64 aiOffset, int aiWhence);

    bool bUseAuxBuffer;
    char* m_pAuxBuffer;
    int iAuxTrueFilePos;
    unsigned int iAuxBufferMinIndex;
    unsigned int iAuxBufferMaxIndex;
    char pFileName[260];
    unsigned __int64 uiResult;
    unsigned __int64 uiIOSize;
    unsigned __int64 uiTrueFilePos;
    unsigned __int64 uiFileSize;
    bool bVirtualAlloc;
    void* spPageCache;
    unsigned int PathID;
    unsigned int uiStreamerPriority;
    unsigned char BasePageOffset;
    bool bReadThroughStreamer;
};

// src: PC_PDB_2019 0x141b558f0
void BSFile::Seek(__int64 aiOffset, int aiWhence)
{
    unsigned __int64 uiSize = 0;
    unsigned __int64 uiNewPos;
    if (aiWhence == DAT_142e0f0b0) {
        uiNewPos = aiOffset;
        if (m_eMode == READ_ONLY) {
            aiWhence = DAT_142e0f0b4;
            aiOffset -= uiTrueFilePos;
        }
    } else if (aiWhence == DAT_142e0f0b4) {
        uiNewPos = uiTrueFilePos + aiOffset;
    } else if (aiWhence == DAT_142e0f0b8) {
        uiSize = GetFileSize();
        uiNewPos = uiSize - aiOffset;
    } else {
        uiNewPos = uiTrueFilePos;
    }

    if (uiNewPos == uiTrueFilePos)
        return;
    uiTrueFilePos = uiNewPos;

    if (!bReadThroughStreamer && !spPageCache) {
        NiFile::Seek(aiOffset, aiWhence);
        return;
    }

    if (aiWhence == DAT_142e0f0b4) {
        __int64 iNewPos = m_uiPos + aiOffset;
        if (iNewPos >= 0 && iNewPos < m_uiBufferReadSize) {
            m_uiPos = iNewPos;
            m_uiAbsoluteCurrentPos += aiOffset;
            return;
        }
        m_uiFilePos += m_uiPos - m_uiBufferReadSize + aiOffset;
    } else if (aiWhence == DAT_142e0f0b0) {
        m_uiFilePos = (unsigned int)aiOffset;
    } else {
        m_uiFilePos = (unsigned int)(uiSize - aiOffset);
    }
    Flush();
}
}   // namespace f4m_141b558f0

// @f4 0x141b55a20
namespace f4m_141b55a20 {
struct FUN_141b55a20_Struct {
    uint64_t unk00[0x31];
    void* unk188;
};

extern "C" void* FUN_141b55a20(FUN_141b55a20_Struct* self)
{
    if (self->unk188 == nullptr) {
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void* (*GetFunc)(FUN_141b55a20_Struct*);
        GetFunc func = reinterpret_cast<GetFunc>(vtable[0x58 / 8]);
        func(self);
    }
    return self->unk188;
}
}   // namespace f4m_141b55a20

// @f4 0x141b55a60
namespace f4m_141b55a60 {
uint64_t FUN_141b55c30(uint64_t, uint64_t, uint64_t);
uint64_t FUN_141b3ea30(uint64_t, uint64_t, uint64_t);
class DispatchInterface141b55a60_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke(uint32_t, uint32_t) = 0;
};

uint64_t FUN_141b55a60(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    if (!(((value151 & 0x3fffffff) == 0) || ((value151 & 0x3fffffff) == 3))) {
        const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg1);
        reinterpret_cast<DispatchInterface141b55a60_2f*>(arg1)->Invoke(0, 0);
    }
    const uint8_t value501 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1a9);
    if ((value501 != 0) || ((*reinterpret_cast<const uint64_t*>(arg1 + 0x198)) != 0)) {
        const uint64_t callResult941 = FUN_141b55c30(arg1, arg2, arg3);
        *reinterpret_cast<uint64_t*>(arg1 + 0x180) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x180) + callResult941);
        return callResult941;
    } else {
        const uint64_t callResult781 = FUN_141b3ea30(arg1, arg2, arg3);
        *reinterpret_cast<uint64_t*>(arg1 + 0x180) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x180) + callResult781);
        return callResult781;
    }
}
}   // namespace f4m_141b55a60

// @f4 0x141b55ae0
namespace f4m_141b55ae0 {
unsigned long long FUN_141b3eb20(void* object);

// src: reasoned layout: a running total at +0x180
struct Object_141b55ae0 {
    char unk000[0x180];
    unsigned long long total;  // 180
};

// src: reasoned; adds FUN_141b3eb20's result to the running total. Name unknown.
void FUN_141b55ae0(Object_141b55ae0* object)
{
    object->total += FUN_141b3eb20(object);
}
}   // namespace f4m_141b55ae0

// @f4 0x141b55b10
namespace f4m_141b55b10 {
struct Object;

struct Member38_Object
{
	char data[0x160];
};

struct Member1a0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
	unsigned __int64 u198;
	Member1a0_Object k1a0;
	unsigned char u1a8;
	unsigned char u1a9;
};

unsigned char FUN_141b48030();
void FUN_141b54900(unsigned __int64, void*, unsigned int, void*, unsigned __int64, unsigned __int64, unsigned int);
unsigned char FUN_141b48150(void*, void*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
void FUN_141b48050();

unsigned char FUN_141b55b10(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	unsigned char r0 = FUN_141b48030();
	if ((unsigned char)r0)
	{
	if (apThis->u1a9)
	{
	unsigned __int64 v0 = apThis->u198;
	if (v0)
	{
	FUN_141b54900(v0, &apThis->k38, apThis->u1a8, &apThis->k1a0, auiArg2, auiArg1, (unsigned int)auiArg3);
	return 1;
	}
	unsigned char r2 = FUN_141b48150(&apThis->k38, &apThis->k1a0, auiArg2, auiArg1, (unsigned int)auiArg3, 0);
	unsigned int v1 = (unsigned char)r2;
	if ((unsigned char)r2)
	{
	FUN_141b48050();
	}
	return (unsigned char)(unsigned char)v1;
	}
	}
	return 0;
}
}   // namespace f4m_141b55b10

// @f4 0x141b55bd0
namespace f4m_141b55bd0 {
struct Object;

struct Member198_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x198];
	Member198_Object k198;
	unsigned char u1a8;
};

unsigned __int64 FUN_141b561f0(void*);

void FUN_141b55bd0(Object* apThis, void*, unsigned char auiArg2)
{
	unsigned __int64 r0 = FUN_141b561f0(&apThis->k198);
	unsigned __int64 v0 = r0;
	apThis->u1a8 = (unsigned char)((unsigned char)auiArg2);
}
}   // namespace f4m_141b55bd0

// @f4 0x141b55c30
namespace f4m_141b55c30 {
// BFBase layout stand-in: the fields this function touches.
class NiFile
{
public:
    unsigned char reserved0[0x10];       // 0x00
    unsigned __int64 uiIOSize;            // 0x10
    unsigned __int64 uiAuxWritePos;       // 0x18
    unsigned __int64 uiAuxReadPos;        // 0x20
    unsigned __int64 uiTrueFilePos;       // 0x28
    char* m_pAuxBuffer;                   // 0x30
    unsigned char reserved38[0x14];      // 0x38
    bool bUseAuxBuffer;                   // 0x4c

protected:
    bool Flush();                         // 0x141b3ed00
};

class BSFile : public NiFile
{
public:
    unsigned char reserved50[0x154];      // 0x50
    unsigned int uiStreamerPriority;      // 0x1a4

    bool Prefetch(unsigned __int64, unsigned __int64, unsigned int); // 0x141b55b10

protected:
    // src: PC_PDB_2019 0x141b55c30
    unsigned __int64 ReadUsingExtraFeatures(void* pBuffer, unsigned __int64 uiBytes);
};

extern "C" unsigned __int64 FUN_141b56010(void* pClosure, void* pBuffer, unsigned __int64 uiBytes);

struct DiskReadClosure
{
    BSFile* file;
};

unsigned __int64 BSFile::ReadUsingExtraFeatures(void* pBuffer, unsigned __int64 uiBytes)
{
    if (bUseAuxBuffer)
    {
        DiskReadClosure fnDiskRead = { this };

        unsigned __int64 uiCopied = 0;
        unsigned __int64 uiAvailable = uiAuxWritePos - uiAuxReadPos;
        if (uiBytes > uiAvailable)
        {
            if (uiAvailable)
            {
                memcpy_s(pBuffer, uiAvailable, m_pAuxBuffer + uiAuxReadPos, uiAvailable);
                pBuffer = (char*)pBuffer + uiAvailable;
                uiBytes -= uiAvailable;
                uiCopied = uiAvailable;
            }
            Flush();
            if (uiBytes > uiIOSize)
            {
                unsigned __int64 uiResult = uiCopied + FUN_141b56010(&fnDiskRead, pBuffer, uiBytes);
                Prefetch(uiTrueFilePos, uiIOSize, uiStreamerPriority + 1);
                return uiResult;
            }
            unsigned __int64 uiRead = FUN_141b56010(&fnDiskRead, m_pAuxBuffer, uiIOSize);
            uiBytes = uiRead < uiBytes ? uiRead : uiBytes;
            uiAuxWritePos = uiRead;
            Prefetch(uiTrueFilePos, uiIOSize, uiStreamerPriority + 1);
        }
        memcpy_s(pBuffer, uiBytes, m_pAuxBuffer + uiAuxReadPos, uiBytes);
        uiAuxReadPos += uiBytes;
        return uiCopied + uiBytes;
    }
    return 0;
}
}   // namespace f4m_141b55c30

// @f4 0x141b55d50
namespace f4m_141b55d50 {
struct FileHandle
{
    uint32_t state;
    void* resource;
};

struct NiFile
{
    const void* dispatch;
    size_t streamPosition;
    void* buffer;
    size_t bufferPosition;
    size_t bufferLength;
    size_t bufferCapacity;
    void* file;
    FileHandle handle;
    uint32_t errorCode;
    bool swapBytes;
};

struct BSFile : NiFile
{
    bool writable;
    void* stream;
    int32_t fileIndex;
    uint32_t readOffset;
    uint32_t writeOffset;
    char path[260];
    uint64_t fileSize;
    uint64_t bufferSize;
    uint64_t bytesProcessed;
    void* streamContext;
    bool useArchive;
    void* archive;
    int64_t archiveOffset;
    bool archiveOpen;
    bool hasError;
};

extern const void* DAT_142e0f708[];
NiFile* FUN_141b3eca0(NiFile* file);
FileHandle* FUN_141b473c0(FileHandle* temporary, FileHandle* source);
void FUN_141b46fa0(FileHandle* handle);

BSFile* FUN_141b55d50(BSFile* file)
{
    FUN_141b3eca0(file);
    file->useArchive = false;
    file->dispatch = DAT_142e0f708;
    void*& archive = file->archive;
    archive = 0;
    int64_t& archiveOffset = file->archiveOffset;
    archiveOffset = -1;
    file->hasError = false;
    file->errorCode = 0;
    file->buffer = 0;
    file->bufferPosition = 0;
    file->bufferLength = 0;
    file->file = 0;

    FileHandle previousHandle;
    FUN_141b473c0(&previousHandle, &file->handle);
    FUN_141b46fa0(&previousHandle);

    file->path[0] = '\0';
    file->bufferSize = 0;
    file->fileSize = 0;
    file->bytesProcessed = 0;
    file->writable = false;
    file->stream = 0;
    file->fileIndex = -1;
    file->readOffset = 0;
    file->writeOffset = 0;
    file->swapBytes = false;
    return file;
}
}   // namespace f4m_141b55d50

// @f4 0x141b55ef0
namespace f4m_141b55ef0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x18];
	unsigned __int64 u30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_141b55ef0(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u30;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u30 = 0;
	}
	apThis->u10 = auiArg1;
	if (auiArg1)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r3 = (unsigned __int64)DAT_1438cc980.Allocate(auiArg1, 0, false);
	apThis->u30 = r3;
	}
}
}   // namespace f4m_141b55ef0

// @f4 0x141b55fa0
namespace f4m_141b55fa0 {
// Forward declarations from DECLS.txt
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState(FreeList*, unsigned int*) // src: PDB 1.10.155
void __fastcall FUN_141b0f450(void* cbuffer, unsigned int* uiinitFence);

// MemoryManager::Deallocate(FreeList*, void* ptr, bool) // src: PDB 1.10.155
void __fastcall FUN_141b0f2e0(void* cbuffer, void* ptr, bool flag);

// NiBinaryStream: vftable@0, m_uiAbsoluteCurrentPos@8 (16 bytes total) // src: PDB 1.10.155
// NiFile: extends NiBinaryStream with m_uiBufferAllocSize@16, m_uiBufferReadSize@24,
//   m_uiPos@32, m_uiCurrentFilePos@40, m_pBuffer@48 (0x30) // src: PDB 1.10.155
struct NiFile
{
    void* __vftable;
    unsigned __int64 m_uiAbsoluteCurrentPos;
    unsigned __int64 m_uiBufferAllocSize;
    unsigned __int64 m_uiBufferReadSize;
    unsigned __int64 m_uiPos;
    unsigned __int64 m_uiCurrentFilePos;
    char* m_pBuffer;
};

// BSFile::FreeBuffer // src: PDB 1.10.155
void __fastcall FUN_141b55fa0(NiFile* file)
{
    char* m_pBuffer = file->m_pBuffer;
    if (m_pBuffer != nullptr)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, m_pBuffer, false);
        file->m_pBuffer = nullptr;
    }
}
}   // namespace f4m_141b55fa0
