// src/f4staging/f4blk_141b30000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <windows.h>

// @f4 0x141b3e0e0
namespace f4m_141b3e0e0 {
extern char DAT_142c4bc50[];
void FUN_141b3e3b0(char *path);

// src: reasoned name - builds a normalized path from a directory and a name.
size_t FUN_141b3e0e0(char *dst, size_t dstSize, const char *path)
{
    size_t pathLen = strlen(path);
    bool addSep = path[pathLen - 1] != '\\';
    size_t nameLen = strlen(dst);
    size_t total = pathLen + nameLen + (addSep ? 1 : 0) + 1;

    char buf[0x20a];
    size_t bufLen;
    if (total > 0x20a) {
        buf[0] = 0;
        bufLen = 0;
    } else {
        strcpy_s(buf, 0x20a, path);
        if (addSep)
            strcat_s(buf, 0x20a, DAT_142c4bc50);
        strcat_s(buf, 0x20a, dst);
        FUN_141b3e3b0(buf);
        bufLen = strlen(buf);
    }

    if (bufLen < dstSize) {
        strcpy_s(dst, dstSize, buf);
        return bufLen;
    }
    dst[0] = 0;
    return 0;
}
}   // namespace f4m_141b3e0e0

// @f4 0x141b3e1f0
namespace f4m_141b3e1f0 {
// Fills the buffer with the caller's request.  src: reasoned name
extern "C" bool FUN_141b3e680(char* aBuffer, unsigned int aSize);

// Feeds the buffer back through the parser.  src: reasoned name
extern "C" int FUN_141b3e0e0(void* aArg1, void* aArg2, const char* aBuffer);

// Parses the request through a stack buffer.  src: reasoned name
int FUN_141b3e1f0(void* aArg1, void* aArg2)
{
    char buffer[0x104];
    if (!FUN_141b3e680(buffer, 0x104))
        return 0;
    return FUN_141b3e0e0(aArg1, aArg2, buffer);
}
}   // namespace f4m_141b3e1f0

// @f4 0x141b3e250
namespace f4m_141b3e250 {
// src: PC_PDB_2019 0x141b3e250
//
// NiPath::ConvertToAbsolute joins a relative path onto the directory it is relative to, folds
// away its dot-dot components and reports the length of the resulting absolute path, or zero
// when the caller's buffer cannot hold it.

class NiPath
{
public:
    static void RemoveDotDots(char* apcPath);
    static unsigned __int64 ConvertToAbsolute(char* pcAbsolutePath, unsigned __int64 stAbsBytes,
                                              char const* pcRelativePath, char const* pcRelativeToHere);
};

unsigned __int64 NiPath::ConvertToAbsolute(char* pcAbsolutePath, unsigned __int64 stAbsBytes,
                                           char const* pcRelativePath, char const* pcRelativeToHere)
{
    unsigned __int64 uiHereLength = strlen(pcRelativeToHere);
    bool bNeedSeparator = pcRelativeToHere[uiHereLength - 1] != '\\';
    unsigned __int64 uiRelativeLength = strlen(pcRelativePath);

    unsigned __int64 uiTotalLength = uiHereLength + uiRelativeLength + (bNeedSeparator ? 1 : 0) + 1;
    if (stAbsBytes < uiTotalLength)
    {
        if (stAbsBytes)
            pcAbsolutePath[0] = 0;
        return 0;
    }

    strcpy_s(pcAbsolutePath, stAbsBytes, pcRelativeToHere);
    if (bNeedSeparator)
        strcat_s(pcAbsolutePath, stAbsBytes, "\\");
    strcat_s(pcAbsolutePath, stAbsBytes, pcRelativePath);

    RemoveDotDots(pcAbsolutePath);

    return strlen(pcAbsolutePath);
}
}   // namespace f4m_141b3e250

// @f4 0x141b3e340
namespace f4m_141b3e340 {
class NiPath
{
public:
    static void RemoveSlashDotSlash(char* pcPath);
};

// src: PC_PDB_2019 0x141b3e340
void NiPath::RemoveSlashDotSlash(char* pcPath)
{
    char acSlashDotSlash[4] = "\\.\\";
    char* pcFound = strstr(pcPath, acSlashDotSlash);
    while (pcFound)
    {
        strcpy_s(pcFound, strlen(pcFound), pcFound + 2);
        pcFound = strstr(pcPath, acSlashDotSlash);
    }
}
}   // namespace f4m_141b3e340

// @f4 0x141b3e3b0
namespace f4m_141b3e3b0 {
extern "C" bool FUN_141b3e620(char* path);   // NiPath::IsRelative
extern "C" char* FUN_141b3e730(char* path);  // NiPath::StripAbsoluteBase

namespace NiPath {

// NiPath::RemoveDotDots  // src: PDB 1.10.155
void RemoveDotDots(char* pcPath)
{
    // Remove any "\.\" that remain in the path.
    const char acSlashDotSlash[] = "\\.\\";
    char* pcNext = strstr(pcPath, acSlashDotSlash);
    while (pcNext)
    {
        size_t uiLen = strlen(pcNext);
        const char* pcAfterDotSlash = pcNext + 2;
        strcpy_s(pcNext, uiLen, pcAfterDotSlash);
        pcNext = strstr(pcPath, acSlashDotSlash);
    }

    char* pcPtr;
    if (FUN_141b3e620(pcPath))
    {
        pcPtr = pcPath;
        while (pcPtr && (*pcPtr == '.' || *pcPtr == '\\'))
        {
            pcPtr++;
        }
    }
    else
    {
        pcPtr = FUN_141b3e730(pcPath);
    }

    if (!pcPtr)
        return;

    size_t stLen = strlen(pcPtr);
    char* pcEndPlusOne = pcPtr + (stLen + 1);
    const char acSlashDotDot[] = "\\..";

    char* pcNextDir = strstr(pcPtr, acSlashDotDot);
    while (pcNextDir)
    {
        *pcNextDir = 0;
        char* pcLastDir = strrchr(pcPtr, '\\');
        if (pcLastDir)
        {
            pcNextDir += 3;
        }
        else
        {
            if (pcNextDir + 3)
            {
                pcNextDir += 4;
            }
            else
            {
                pcNextDir += 3;
            }
            pcLastDir = pcPtr;
        }
        for (int i = 0; i < pcEndPlusOne - pcNextDir; i++)
        {
            pcLastDir[i] = pcNextDir[i];
        }
        pcNextDir = strstr(pcPtr, acSlashDotDot);
    }
}

} // namespace NiPath
}   // namespace f4m_141b3e3b0

// @f4 0x141b3e530
namespace f4m_141b3e530 {
// Always false (a trivial override).
bool FUN_141b3e530()
{
    return false;
}
}   // namespace f4m_141b3e530

// @f4 0x141b3e540
namespace f4m_141b3e540 {
// Replaces every character that is not allowed in a file name with replacement.
void FUN_141b3e540(char* name, char replacement) {
    size_t length = strlen(name);
    char* p = name;
    for (size_t i = 0; i < length; ++i, ++p) {
        switch (*p) {
        case '"':
        case '*':
        case '/':
        case ':':
        case '<':
        case '>':
        case '?':
        case '\\':
        case '|':
            *p = replacement;
            break;
        }
    }
}
}   // namespace f4m_141b3e540

// @f4 0x141b3e610
namespace f4m_141b3e610 {
void FUN_141b3e730();

void FUN_141b3e610(void)
{
    FUN_141b3e730();
    return;
}
}   // namespace f4m_141b3e610

// @f4 0x141b3e620
namespace f4m_141b3e620 {
// src: reasoned classification of paths without a root or drive prefix.
bool IsRelativeFilePath(const char *path) {
  if (strlen(path) < 2)
    return true;
  char first = path[0];
  if (first == '\\' || first == '/')
    return false;
  int upper = toupper(first);
  if (path[1] == ':' && static_cast<uint8_t>(upper - 'A') <= 'Z' - 'A')
    return false;
  return true;
}
}   // namespace f4m_141b3e620

// @f4 0x141b3e680
namespace f4m_141b3e680 {
extern "C" __declspec(dllimport) char* __cdecl _getcwd(char* buffer, int size);

// src: CRT import (_getcwd); true when the working directory fits the buffer. Name unknown.
bool FUN_141b3e680(char* buffer, int size)
{
    return _getcwd(buffer, size) != 0;
}
}   // namespace f4m_141b3e680

// @f4 0x141b3e6a0
namespace f4m_141b3e6a0 {
// Resolves the running executable's directory into the caller's buffer.
// src: reasoned name from the routine's behaviour (module file name, strip the last path component).
extern "C" __declspec(dllimport) void* GetModuleHandleA(const char*);
extern "C" __declspec(dllimport) unsigned long GetModuleFileNameA(void*, char*, unsigned long);

void FUN_141b3e530(char* path);

bool GetExecutableDirectory(char* path, size_t capacity)
{
    void* module = GetModuleHandleA(NULL);
    size_t length = GetModuleFileNameA(module, path, (unsigned long)capacity);
    if (length == 0 || length == capacity)
        return false;

    char* separator = strrchr(path, '\\');
    if (separator == NULL)
        separator = strrchr(path, '/');
    if (separator == NULL)
        return false;

    separator[1] = '\0';
    FUN_141b3e530(path);
    return true;
}
}   // namespace f4m_141b3e6a0

// @f4 0x141b3e730
namespace f4m_141b3e730 {
class NiPath {
protected:
    static const char* StripAbsoluteBase(const char* pcAbsolutePath);
};

// src: PC_PDB_2019 0x141b3e730
const char* NiPath::StripAbsoluteBase(const char* pcAbsolutePath) {
    if (_strnicmp(pcAbsolutePath, "\\\\", 2) == 0)
        return strchr(pcAbsolutePath + 2, '\\') + 1;
    if (_strnicmp(pcAbsolutePath, "\\", 1) == 0)
        return pcAbsolutePath + 1;

    const char drive = static_cast<char>(toupper(pcAbsolutePath[0]));
    if (pcAbsolutePath[1] == ':' && drive >= 'A' && drive <= 'Z') {
        // Q14: Advance past the drive prefix before checking the optional root separator.
        pcAbsolutePath += 2;
        if (*pcAbsolutePath == '\\')
            return pcAbsolutePath + 1;
        return pcAbsolutePath;
    }
    return pcAbsolutePath;
}
}   // namespace f4m_141b3e730

// @f4 0x141b3e8f0
namespace f4m_141b3e8f0 {
extern "C" void* DAT_142e0f0c8;
extern "C" void FUN_141b3ed00(void* self);
extern "C" void FUN_141b3d920(void* self);
extern "C" void FUN_141b46fa0(void* self);
extern "C" void FUN_141b3f1a0(void* self);

struct NiFile_141b3e8f0 {
    void* vtable;
    uint8_t unk08[0x28];
    void* ptr30;
    uint8_t unk38[0x14];
    uint8_t flag4c;
};

extern "C" void FUN_141b3e8f0(NiFile_141b3e8f0* self)
{
    self->vtable = &DAT_142e0f0c8;
    if (self->flag4c != 0) {
        FUN_141b3ed00(self);
    }
    FUN_141b3d920(self->ptr30);
    FUN_141b46fa0(&self->unk38);
    FUN_141b3f1a0(self);
}
}   // namespace f4m_141b3e8f0

// @f4 0x141b3e940
namespace f4m_141b3e940 {
// src: RTTI (.?AVNiFile@@, a NiBinaryStream); fields from this function, names from the modding community (Gamebryo NiFile)
struct NiFileSeekView {
    void* vtable;                // 00
    int64_t absolutePosition;    // 08
    void* unk10;
    int64_t bufferAllocSize;     // 18 bytes held in the buffer
    int64_t bufferPos;           // 20
    int64_t bufferStart;         // 28 file offset of the buffer
    void* unk30;
    struct SystemFile {
        uint32_t status;         // low 31 bits: last system error; top bit kept
        uint32_t pad04;
    } system;                    // 38
    void* unk40;
    int32_t mode;                // 48 0 = read
    bool good;                   // 4C
};

void FUN_141b3ed00(NiFileSeekView* file);  // NiFile::Flush (modding-community name): writes or drops the buffer
uint32_t FUN_141b47a60(NiFileSeekView::SystemFile* system, int64_t offset, int whence, int64_t* newPosition);  // system seek; 0 on success

// src: modding community (NiFile::Seek(offset, whence), slot 7) and RTTI. Seeks within the buffer when it can,
// otherwise flushes and seeks the underlying file.
void Seek(NiFileSeekView* file, int64_t offset, int whence)
{
    if (!file->good) {
        return;
    }
    if (whence == 1) {
        int64_t inBuffer = file->bufferPos + offset;
        if (inBuffer >= 0 && inBuffer < file->bufferAllocSize) {
            file->bufferPos = inBuffer;
            file->absolutePosition += offset;
            return;
        }
        if (file->mode == 0) {
            offset += file->bufferPos - file->bufferAllocSize;
        }
    }
    FUN_141b3ed00(file);
    int64_t newPosition;
    uint32_t error = FUN_141b47a60(&file->system, offset, whence, &newPosition);
    file->system.status = (file->system.status & 0x80000000) | error;
    file->good = error == 0;
    if (file->good) {
        file->bufferStart = newPosition;
        file->absolutePosition = newPosition;
    }
}
}   // namespace f4m_141b3e940

// @f4 0x141b3ea00
namespace f4m_141b3ea00 {
uint64_t FUN_141b47b00(uint64_t, uint64_t);

uint64_t FUN_141b3ea00(uint64_t arg1)
{
    uint64_t outputValue1;
    const uint64_t callResult1 = FUN_141b47b00(arg1 + 0x38, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) & 0x80000000u);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) | static_cast<uint32_t>(callResult1));
    const uint64_t value4 = outputValue1;
    return value4;
}
}   // namespace f4m_141b3ea00

// @f4 0x141b3ea30
namespace f4m_141b3ea30 {
class NiFile;
void FUN_141b3ed00(NiFile* file);
uint64_t FUN_141b3ec10(NiFile* file, void* buffer, uint64_t size);

class NiFile
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual uint64_t FUN_141b3ea30(void* dst, uint64_t size);

    char pad08[0x10 - 0x08];
    uint64_t bufferSize;        // 0x10
    uint64_t bytesInBuffer;     // 0x18
    uint64_t position;          // 0x20
    char pad28[0x30 - 0x28];
    char* buffer;               // 0x30
    char pad38[0x4c - 0x38];
    bool isOpen;                // 0x4c
};

uint64_t NiFile::FUN_141b3ea30(void* dst, uint64_t size)
{
    if (isOpen) {
        char* out = (char*)dst;
        uint64_t available = bytesInBuffer - position;
        uint64_t copied = 0;
        if (size > available) {
            if (available != 0) {
                memcpy_s(out, available, buffer + position, available);
                out += available;
                size -= available;
                copied = available;
            }
            FUN_141b3ed00(this);
            if (size > bufferSize)
                return FUN_141b3ec10(this, out, size) + copied;
            uint64_t got = FUN_141b3ec10(this, buffer, bufferSize);
            bytesInBuffer = got;
            if (got < size)
                size = got;
        }
        memcpy_s(out, size, buffer + position, size);
        position += size;
        return copied + size;
    }
    return 0;
}
}   // namespace f4m_141b3ea30

// @f4 0x141b3eb20
namespace f4m_141b3eb20 {
// src: PC_PDB_2019 0x141b3eb20
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual bool GetGood() const = 0;
    virtual unsigned __int64 GetBufferAllocSize() const = 0;
    virtual unsigned __int64 GetBufferReadSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual void SetEndianSwap(bool bDoSwap) = 0;

    void* m_pvUserData;
};

class NiFile : public NiBinaryStream
{
public:
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2
    };

    // slot 6 of the vtable
    virtual unsigned __int64 DoWrite(void const* pBuffer, unsigned __int64 uiBytes);

protected:
    bool Flush();
    unsigned __int64 DiskWrite(void const* pBuffer, unsigned __int64 uiBytes);

    unsigned __int64 m_uiBufferAllocSize;
    unsigned __int64 m_uiBufferReadSize;
    unsigned __int64 m_uiPos;
    unsigned __int64 m_uiCurrentFilePos;
    char* m_pBuffer;
    void* m_kSystemFile;
    unsigned __int64 m_kSystemFileSize;
    OpenMode m_eMode;
    bool m_bGood;
};

unsigned __int64 NiFile::DoWrite(void const* pBuffer, unsigned __int64 uiBytes)
{
    if (m_bGood)
    {
        unsigned __int64 uiWritten = 0;
        unsigned __int64 uiAvail = m_uiBufferAllocSize - m_uiPos;
        if (uiBytes > uiAvail)
        {
            if (uiAvail)
            {
                memcpy_s(m_pBuffer + m_uiPos, uiAvail, pBuffer, uiAvail);
                pBuffer = (char*)pBuffer + uiAvail;
                uiBytes -= uiAvail;
                uiWritten = uiAvail;
                m_uiPos = m_uiBufferAllocSize;
            }

            if (!Flush())
                return 0;

            if (uiBytes >= m_uiBufferAllocSize)
                return uiWritten + DiskWrite(pBuffer, uiBytes);
        }

        memcpy_s(m_pBuffer + m_uiPos, uiBytes, pBuffer, uiBytes);
        m_uiPos += uiBytes;
        return uiWritten + uiBytes;
    }
    return 0;
}
}   // namespace f4m_141b3eb20

// @f4 0x141b3ec10
namespace f4m_141b3ec10 {
uint64_t FUN_141b477e0(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_141b3ec10(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = FUN_141b477e0((arg1 + 0x38), arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) & 0x80000000u);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) | static_cast<uint32_t>(callResult1));
    const uint64_t value5 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x28) + static_cast<uint64_t>(static_cast<uint32_t>(value5)));
    return value5;
}
}   // namespace f4m_141b3ec10

// @f4 0x141b3ec60
namespace f4m_141b3ec60 {
extern "C" uint32_t FUN_141b47a60(void* self, uint32_t a, uint32_t b, void* out);

extern "C" uint64_t FUN_141b3ec60(void* self)
{
    uint64_t out = 0;
    uint32_t* field = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38);
    uint32_t result = FUN_141b47a60(field, 0, 1, &out);
    *field = (*field & 0x80000000U) | result;
    return out;
}
}   // namespace f4m_141b3ec60

// @f4 0x141b3eca0
namespace f4m_141b3eca0 {
struct Object;

struct Member38_Object
{
	char data[0x10];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	Member38_Object k38;
	unsigned int u48;
	unsigned char u4c;
};

extern void* DAT_142e0f0c8[];
void FUN_141b3f180();
void FUN_141b473a0(void*);

Object* FUN_141b3eca0(Object* apThis)
{
	FUN_141b3f180();
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->pVtable = DAT_142e0f0c8;
	apThis->u30 = 0;
	FUN_141b473a0(&apThis->k38);
	apThis->u48 = 0;
	apThis->u4c = 0;
	return apThis;
}
}   // namespace f4m_141b3eca0

// @f4 0x141b3ed00
namespace f4m_141b3ed00 {
struct NiFile;

struct NiFile
{
    bool Flush();

    uint8_t unknown000[0x18];
    uint64_t m_uiBufferReadSize;
    int64_t m_uiPos;
    uint8_t unknown028[0x8];
    uint64_t unknown030;
    uint32_t unknown038;
    uint8_t unknown03c[0xc];
    int unknown048;
    uint8_t m_bGood;
};

uint32_t FUN_141b47920(uint32_t*, uint64_t, int64_t, int64_t*);

// src: PDB 1.10.155 (function name, class names, member names)
bool NiFile::Flush()
{
    uint32_t value;
    int64_t count;

    if (this->unknown048 == 0)
    {
        this->m_uiBufferReadSize = 0;
    }
    else if (this->m_uiPos != 0)
    {
        count = 0;
        value = FUN_141b47920(&this->unknown038, this->unknown030, this->m_uiPos, &count);
        this->unknown038 = this->unknown038 & 0x80000000;
        this->unknown038 = this->unknown038 | value;
        if (count != this->m_uiPos)
        {
            this->m_bGood = 0;
            return false;
        }
    }
    this->m_uiPos = 0;
    return true;
}
}   // namespace f4m_141b3ed00

// @f4 0x141b3ed80
namespace f4m_141b3ed80 {
uint64_t FUN_141b47920(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_141b3ed80(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = FUN_141b47920(arg1 + 0x38, arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) & 0x80000000u);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) | static_cast<uint32_t>(callResult1));
    const uint64_t value5 = outputValue1;
    return value5;
}
}   // namespace f4m_141b3ed80

// @f4 0x141b3edc0
namespace f4m_141b3edc0 {
extern "C" int FUN_141b56bd0();
bool FUN_141b3edc0() { return FUN_141b56bd0() == 0; }
}   // namespace f4m_141b3edc0

// @f4 0x141b3ede0
namespace f4m_141b3ede0 {
void FUN_141b56a10(void* info, void* path);
void FUN_141b56a40(void* info);

// src: reasoned; a file information block with its error code at +0x254
struct FileInfo_141b3ede0 {
    char data[0x254];
    int error;          // 254
    char rest[4];
};

// src: reasoned; true when the file information for the path loads without an error. Name unknown.
bool FUN_141b3ede0(void* path)
{
    FileInfo_141b3ede0 info;
    FUN_141b56a10(&info, path);
    int error = info.error;
    FUN_141b56a40(&info);
    return error == 0;
}
}   // namespace f4m_141b3ede0

// @f4 0x141b3ee20
namespace f4m_141b3ee20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x13];
    unsigned char m4c; // +0x4c
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e0f0c8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3d920(void*);
void* FUN_141b3ed00(Object*, int);
void* FUN_141b3f1a0(Object*);
void* FUN_141b46fa0(void*);

Object* FUN_141b3ee20(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e0f0c8;
    if (apArg1->m4c != 0)
    {
        FUN_141b3ed00(apArg1, apArg2);
    }
    FUN_141b3d920(apArg1->m30);
    FUN_141b46fa0(&apArg1->m38);
    FUN_141b3f1a0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b3ee20

// @f4 0x141b3eea0
namespace f4m_141b3eea0 {
struct PathParts {
    char dir[0x100];
    char drive[3];
    char ext[0x100];
    char fname[0x100];
    char unk303;

    PathParts(const char* path);
};

PathParts::PathParts(const char* path) {
    unk303 = 0;
    _splitpath_s(path, drive, 3, dir, 0x100, fname, 0x100, ext, 0x100);
}
}   // namespace f4m_141b3eea0

// @f4 0x141b3ef10
namespace f4m_141b3ef10 {
void FUN_141b3ef80(void* a, void* b, uint64_t value);

// Forwards with the value widened.
void FUN_141b3ef10(void* a, void* b, uint32_t value)
{
    FUN_141b3ef80(a, b, value);
}
}   // namespace f4m_141b3ef10

// @f4 0x141b3ef20
namespace f4m_141b3ef20 {
struct PathParts
{
    char directory[0x100];
    char drive[3];
    char extension[0x100];
    char filename[0x100];
};

void FUN_141b3ef20(PathParts* parts, const char* path)
{
    _splitpath_s(path, parts->drive, 3, parts->directory, 0x100, parts->filename, 0x100, parts->extension, 0x100);
}
}   // namespace f4m_141b3ef20

// @f4 0x141b3ef80
namespace f4m_141b3ef80 {
class NiFilename
{
public:
    bool Makepath(char* apcStr, unsigned __int64 auiStrLen) const;

    char m_acDir[256];
    char m_acDrive[3];
    char m_acExt[256];
    char m_acFname[256];
    char m_acSubDir[256];
};

// src: PC_PDB_2019 0x141b3ef80
bool NiFilename::Makepath(char* apcStr, unsigned __int64 auiStrLen) const
{
    if (!apcStr)
        return false;

    unsigned __int64 uiLen = m_acDrive[0] ? 3 : 1;
    if (m_acDir[0])
    {
        unsigned __int64 uiDirLen = strlen(m_acDir);
        uiLen += uiDirLen;
        char cLast = m_acDir[uiDirLen - 1];
        if (cLast != '\\' && cLast != '/')
            uiLen++;
    }
    if (m_acSubDir[0])
    {
        unsigned __int64 uiSubDirLen = strlen(m_acSubDir);
        uiLen += uiSubDirLen;
        char cLast = m_acSubDir[uiSubDirLen - 1];
        if (cLast != '\\' && cLast != '/')
            uiLen++;
    }
    if (m_acFname[0])
        uiLen += strlen(m_acFname);
    if (m_acExt[0])
    {
        if (m_acExt[0] != '.')
            uiLen++;
        uiLen += strlen(m_acExt);
    }

    if (uiLen > auiStrLen)
        return false;

    apcStr[0] = '\0';
    if (m_acDrive[0])
    {
        apcStr[0] = m_acDrive[0];
        apcStr[1] = ':';
        apcStr[2] = '\0';
    }
    if (m_acDir[0])
    {
        strcat_s(apcStr, auiStrLen, m_acDir);
        unsigned __int64 uiPathLen = strlen(apcStr);
        char cLast = apcStr[uiPathLen - 1];
        if (cLast != '\\' && cLast != '/')
            strcat_s(apcStr, auiStrLen, "\\");
    }
    if (m_acSubDir[0])
    {
        strcat_s(apcStr, auiStrLen, m_acSubDir);
        unsigned __int64 uiPathLen = strlen(apcStr);
        char cLast = apcStr[uiPathLen - 1];
        if (cLast != '\\' && cLast != '/')
            strcat_s(apcStr, auiStrLen, "\\");
    }
    if (m_acFname[0])
        strcat_s(apcStr, auiStrLen, m_acFname);
    if (m_acExt[0])
    {
        if (m_acExt[0] != '.')
            strcat_s(apcStr, auiStrLen, ".");
        strcat_s(apcStr, auiStrLen, m_acExt);
    }
    return true;
}
}   // namespace f4m_141b3ef80
