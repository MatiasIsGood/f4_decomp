// src/f4staging/f4blk_141b40000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <utility>
#include <windows.h>
#include <intrin.h>

// @f4 0x141b47030
namespace f4m_141b47030 {
// Moves the file pointer.  src: traced callee (SetFilePointerEx wrapper)
extern "C" int32_t FUN_141b47a60(void* pFile, int64_t iDistance,
                                 uint32_t uMethod, int64_t* pNewPosition);

// Truncates the file at the current position.  src: traced callee
extern "C" int32_t FUN_141b47ad0(void* pFile);

// Seeks the given distance back from the end and truncates there.
// src: reasoned name
//
// Keeping the result in a local makes cl reuse eax across the second call:
// `test eax, eax; jne done; ... call FUN_141b47ad0; done: ret`.  The unused
// out-parameter lives in the second parameter's home slot.
int32_t FUN_141b47030(void* self, int64_t iDistance)
{
    int64_t iNewPosition;

    int32_t iResult = FUN_141b47a60(self, -iDistance, 2, &iNewPosition);
    if (iResult == 0)
        iResult = FUN_141b47ad0(self);

    return iResult;
}
}   // namespace f4m_141b47030

// @f4 0x141b47070
namespace f4m_141b47070 {
struct Object
{
	unsigned int u0;
};
void FUN_141b47d80(Object* apThis);

void FUN_141b47070(Object* apThis)
{
	apThis->u0 = 1;
	FUN_141b47d80(apThis);
}
}   // namespace f4m_141b47070

// @f4 0x141b47090
namespace f4m_141b47090 {
// The destructor of BSSystemFileAsyncFunctor: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSSystemFileAsyncFunctor {
public:
    virtual ~BSSystemFileAsyncFunctor();
};

BSSystemFileAsyncFunctor::~BSSystemFileAsyncFunctor()
{
}
}   // namespace f4m_141b47090

// @f4 0x141b470b0
namespace f4m_141b470b0 {
class BSSystemFileAsyncFunctor;

void FUN_141b470b0(BSSystemFileAsyncFunctor*)
{
}
}   // namespace f4m_141b470b0

// @f4 0x141b472f0
namespace f4m_141b472f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSSystemFileAsyncFunctor@@)
class BSSystemFileAsyncFunctor {
public:
    virtual ~BSSystemFileAsyncFunctor() {}
};

// src: RTTI (slot 0 of BSSystemFileAsyncFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSystemFileAsyncFunctor* object, unsigned int flags)
{
    object->BSSystemFileAsyncFunctor::~BSSystemFileAsyncFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b472f0

// @f4 0x141b47340
namespace f4m_141b47340 {
// Async file-read request object.  The high bit of status marks a usable handle,
// the remaining bits carry the result of the most recent read.  src: reasoned name
// from the ReadFileEx call in the callee at 0x141b47b80.
struct AsyncFileRead {
    uint32_t status;      // +0x00
    uint32_t reserved;    // +0x04
    void* handle;         // +0x08
};

// Overlapped I/O block used with ReadFileEx; the extra tail fields are request
// bookkeeping written by the callee.  src: reasoned name from the ReadFileEx call.
struct ReadOverlapped {
    uintptr_t internal;        // +0x00
    uintptr_t internalHigh;    // +0x08
    uint32_t offset;           // +0x10
    uint32_t offsetHigh;       // +0x14
    void* hEvent;              // +0x18
    uint32_t bytesTransferred; // +0x20
    uint32_t offsetTail;       // +0x24
    ReadOverlapped* self;      // +0x28
};

uint32_t FUN_141b47b80(AsyncFileRead* request, void* buffer, uint32_t bytes, uint64_t offset, ReadOverlapped* overlapped);

uint32_t FUN_141b47340(AsyncFileRead* request, void* buffer, uint32_t bytes, uint64_t offset, ReadOverlapped* overlapped) {
    uint32_t result = FUN_141b47b80(request, buffer, bytes, offset, overlapped);
    request->status = (request->status & 0x80000000u) | result;
    return result;
}
}   // namespace f4m_141b47340

// @f4 0x141b47370
namespace f4m_141b47370 {
struct Object;

struct Object
{
	unsigned int u0;
};

unsigned __int64 FUN_141b47c40(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_141b47370(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	unsigned __int64 r0 = FUN_141b47c40(apThis, auiArg1, auiArg2, auiArg3, auiArg4);
	unsigned __int64 v0 = r0;
	apThis->u0 = apThis->u0 & 0x80000000;
	apThis->u0 = apThis->u0 | (unsigned int)v0;
}
}   // namespace f4m_141b47370

// @f4 0x141b473a0
namespace f4m_141b473a0 {
// src: reasoned
struct Entry_141b473a0
{
    Entry_141b473a0();

    uint32_t count; // 0x00
    uint32_t unk04;
    int64_t  index; // 0x08, -1 when unset
};

// Constructor.
Entry_141b473a0::Entry_141b473a0() : count(1), index(-1)
{
}
}   // namespace f4m_141b473a0

// @f4 0x141b473c0
namespace f4m_141b473c0 {
extern "C" {
    void FUN_141b47070(void* param_rdx);
}

struct TargetData {
    uint32_t unk_field_0;
    uint64_t unk_field_8;
};

struct SourceData {
    uint32_t unk_field_0;
    uint64_t unk_field_8;
};

TargetData* FUN_141b473c0(TargetData* self, SourceData* source) {
    self->unk_field_0 = source->unk_field_0;
    self->unk_field_8 = source->unk_field_8;
    FUN_141b47070(source);
    return self;
}
}   // namespace f4m_141b473c0

// @f4 0x141b473f0
namespace f4m_141b473f0 {
extern "C" {
    void FUN_141b47070(void* param_rdx);
}

struct TargetData {
    uint32_t unk_field_0;
    uint64_t unk_field_8;
};

struct SourceData {
    uint32_t unk_field_0;
    uint64_t unk_field_8;
};

TargetData* FUN_141b473f0(TargetData* self, SourceData* source) {
    self->unk_field_0 = source->unk_field_0;
    self->unk_field_8 = source->unk_field_8;
    FUN_141b47070(source);
    return self;
}
}   // namespace f4m_141b473f0

// @f4 0x141b47420
namespace f4m_141b47420 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" void FUN_141b47070(void* self);

struct Handle_141b47420 {
    uint32_t unk00;
    uint32_t pad04;
    void* handle;
};

extern "C" Handle_141b47420* FUN_141b47420(Handle_141b47420* self, Handle_141b47420* other)
{
    void* handle = self->handle;
    if (handle != reinterpret_cast<void*>(-1)) {
        CloseHandle(handle);
    }
    self->unk00 = other->unk00;
    self->handle = other->handle;
    FUN_141b47070(other);
    return self;
}
}   // namespace f4m_141b47420

// @f4 0x141b47470
namespace f4m_141b47470 {
// Reasoned: swaps the contents with another (id, pointer); returns this.
struct FUN_141b47470_Handle
{
    FUN_141b47470_Handle* FUN_141b47470(FUN_141b47470_Handle* other);

    uint32_t id;    // 0x00
    void*    value; // 0x08
};

FUN_141b47470_Handle* FUN_141b47470_Handle::FUN_141b47470(FUN_141b47470_Handle* other)
{
    std::swap(id, other->id);
    std::swap(value, other->value);
    return this;
}
}   // namespace f4m_141b47470

// @f4 0x141b474a0
namespace f4m_141b474a0 {
// src: reasoned layout: a handle at +8
struct Handle_141b474a0 {
    void* unk00;   // 00
    void* value;   // 08
};

// src: reasoned; true when both handles hold the same value. Name unknown.
bool FUN_141b474a0(const Handle_141b474a0* a, const Handle_141b474a0* b)
{
    return a->value == b->value;
}
}   // namespace f4m_141b474a0

// @f4 0x141b474c0
namespace f4m_141b474c0 {
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char* fileName);

// src: Windows import (DeleteFileA); 0 when the file was deleted, else error 6. Name unknown.
int FUN_141b474c0(const char* fileName)
{
    return DeleteFileA(fileName) ? 0 : 6;
}
}   // namespace f4m_141b474c0

// @f4 0x141b474f0
namespace f4m_141b474f0 {
extern "C" __declspec(dllimport) int __stdcall CopyFileA(const char* from, const char* to, int failIfExists);

// src: Windows import (CopyFileA); 0 when the file was copied, else error 6. Name unknown.
int FUN_141b474f0(const char* from, const char* to, bool failIfExists)
{
    return CopyFileA(from, to, failIfExists) ? 0 : 6;
}
}   // namespace f4m_141b474f0

// @f4 0x141b47520
namespace f4m_141b47520 {
extern unsigned char DAT_142c17130[];
extern unsigned char DAT_142c17368[];
extern unsigned char DAT_142c17560[];
int FUN_141b67c00(int);

int FUN_141b47520(__int64 a0, __int64 a1, unsigned char a2)
{
    int ret_p2;
    unsigned int v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1011;
    unsigned int v1020;
    unsigned int v1021;
    __int64 v1025;
    unsigned int v1030;
    unsigned int v1039;
    unsigned int v1040;
    unsigned int v1041;
    __int64 v1042;
    __int64 v1043;
    unsigned int v1048;
    unsigned int v1061;
    unsigned int v1070;
    unsigned int v1074;
    unsigned int v1080;
    int t10;
    v1004 = (unsigned int)((unsigned char)(a2));
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a0));
    v1011 = (int)((int (*)(void))((__int64)(*(__int64*)DAT_142c17368)))();
    if (v1011 != (unsigned int)0) {
        v1020 = (unsigned int)((unsigned int)0);
        v1021 = (unsigned int)(v1020);
        { ret_p2 = (int)((int)(v1021)); goto exit_p2; }
    }
    if ((unsigned char)(v1004) == (unsigned char)0) {
        v1025 = (__int64)(v1005);
        v1030 = (int)((int (*)(__int64))((__int64)(*(__int64*)DAT_142c17130)))((__int64)(v1025));
        v1039 = (unsigned int)((unsigned int)0);
        v1040 = (unsigned int)((int)6);
        v1041 = (unsigned int)((v1030 != (unsigned int)0) ? v1039 : v1040);
        if (v1041 == (unsigned int)0) {
            v1042 = (__int64)(v1005);
            v1043 = (__int64)(v1006);
            v1048 = (int)((int (*)(__int64, __int64))((__int64)(*(__int64*)DAT_142c17368)))((__int64)(v1043), (__int64)(v1042));
            if (v1048 == (unsigned int)0) {
                v1061 = (int)((int (*)(void))((__int64)(*(__int64*)DAT_142c17560)))();
                v1070 = (unsigned int)(v1061);
                t10 = (int)FUN_141b67c00((int)((int)(v1070)));
                { ret_p2 = (int)(t10); goto exit_p2; }
            }
        }
        v1074 = (unsigned int)(v1041);
        { ret_p2 = (int)((int)(v1074)); goto exit_p2; }
    }
    v1080 = (unsigned int)((int)6);
    ret_p2 = (int)((int)(v1080));
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_141b47520

// @f4 0x141b475d0
namespace f4m_141b475d0 {
struct FileTime {
    unsigned long lo;
    unsigned long hi;
};

struct OpenedFile {
    unsigned int status;
    void* handle;
};

extern "C" __declspec(dllimport) int __stdcall SetFileTime(void* file, const FileTime* created, const FileTime* accessed, const FileTime* written);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

void FUN_141b46f50(OpenedFile* out, const char* path, int create, int share, bool a, void* b, bool c);
void FUN_141b46fa0(OpenedFile* file);
unsigned int FUN_141b67c00(unsigned long err);

unsigned int FUN_141b475d0(const char* path, const FileTime* created, const FileTime* accessed, const FileTime* written)
{
    OpenedFile file;
    FUN_141b46f50(&file, path, 1, 0, false, 0, false);
    unsigned int result = file.status & 0x3fffffff;
    if (result == 0) {
        if (!SetFileTime(file.handle, created, accessed, written)) {
            result = FUN_141b67c00(GetLastError());
        }
    }
    FUN_141b46fa0(&file);
    return result;
}
}   // namespace f4m_141b475d0

// @f4 0x141b47670
namespace f4m_141b47670 {
class BSSystemFile
{
public:
    // enum value names are reasoned from the Win32 values DoOpen maps them to
    enum ErrorCode { kSuccess };
    enum AccessMode { kRead, kReadWrite, kWrite };
    enum OpenMode { kOpenExisting, kAppend, kCreateAlways, kTruncate, kCreateNew };
private:
    ErrorCode DoOpen(const char* apcPath, AccessMode aeAccessMode, OpenMode aeOpenMode,
                     unsigned __int64 auiInitialSizeHint);

    unsigned int uiFlags;
    void* hFile;
};

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long error);

// src: PC_PDB_2019 0x141b47670
BSSystemFile::ErrorCode BSSystemFile::DoOpen(const char* apcPath, AccessMode aeAccessMode,
                                             OpenMode aeOpenMode, unsigned __int64 auiInitialSizeHint)
{
    DWORD access = 0;
    DWORD disposition = 0;
    switch (aeAccessMode)
    {
    case kRead:      access = GENERIC_READ; break;
    case kReadWrite: access = GENERIC_READ | GENERIC_WRITE; break;
    case kWrite:     access = GENERIC_WRITE; break;
    }

    switch (aeOpenMode)
    {
    case kOpenExisting: disposition = OPEN_EXISTING; break;
    case kAppend:       disposition = OPEN_EXISTING; break;
    case kCreateAlways: disposition = CREATE_ALWAYS; break;
    case kTruncate:     disposition = TRUNCATE_EXISTING; break;
    case kCreateNew:    disposition = CREATE_NEW; break;
    }

    DWORD attributes = FILE_FLAG_SEQUENTIAL_SCAN;
    if (uiFlags & 0x80000000)
        attributes |= FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING;
    else if (uiFlags & 0x40000000)
        attributes |= FILE_FLAG_NO_BUFFERING;

    hFile = CreateFileA(apcPath, access, FILE_SHARE_READ, NULL, disposition, attributes, NULL);
    if (hFile == INVALID_HANDLE_VALUE && aeOpenMode == kAppend)
        hFile = CreateFileA(apcPath, access, FILE_SHARE_READ, NULL, CREATE_ALWAYS, attributes, NULL);

    ErrorCode result = hFile == INVALID_HANDLE_VALUE ? BSTranslateFileError(GetLastError()) : kSuccess;
    if (result == kSuccess && aeOpenMode == kAppend && !(uiFlags & 0x80000000))
    {
        LARGE_INTEGER position;
        position.QuadPart = 0;
        ErrorCode seekError = kSuccess;
        if (!SetFilePointerEx(hFile, position, &position, FILE_END))
            seekError = BSTranslateFileError(GetLastError());
        result = seekError;
    }
    return result;
}
}   // namespace f4m_141b47670

// @f4 0x141b477e0
namespace f4m_141b477e0 {
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* file, void* buffer, uint32_t size, uint32_t* read, void* overlapped);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError(void);

int FUN_141b67c00(uint32_t error);

struct File_141b477e0
{
	uint32_t flags;
	void* handle;
};

int FUN_141b477e0(File_141b477e0* self, void* buffer, uint32_t size, uint64_t* bytesRead)
{
	int result = 6;
	*bytesRead = 0;
	if (!(self->flags & 0x80000000)) {
		uint32_t count = 0;
		if (!ReadFile(self->handle, buffer, size, &count, 0)) {
			result = FUN_141b67c00(GetLastError());
		} else {
			*bytesRead = count;
			result = 0;
		}
	}
	return result;
}
}   // namespace f4m_141b477e0

// @f4 0x141b47850
namespace f4m_141b47850 {
class BSSystemFile
{
public:
	enum ErrorCode
	{
		BSSF_NONE = 0
	};

	unsigned int uiFlags;
	void* hFile;

private:
	ErrorCode DoReadAt(void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiRead) const;
};

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long error);

// src: PC_PDB_2019 0x141b47850
BSSystemFile::ErrorCode BSSystemFile::DoReadAt(void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiRead) const
{
	DWORD dwBytesRead = 0;
	OVERLAPPED ol;
	ol.Offset = (DWORD)auiPos;
	ol.OffsetHigh = (DWORD)(auiPos >> 32);
	auiRead = 0;
	ol.hEvent = 0;
	ErrorCode eResult = BSSF_NONE;
	if (!ReadFile(hFile, apvBuffer, (DWORD)auiBytes, &dwBytesRead, &ol))
	{
		DWORD error = GetLastError();
		if (error == ERROR_IO_PENDING && GetOverlappedResult(hFile, &ol, &dwBytesRead, TRUE))
		{
			auiRead = dwBytesRead;
		}
		else
		{
			if (error == ERROR_IO_PENDING)
				error = GetLastError();
			if (error == ERROR_HANDLE_EOF)
				auiRead = dwBytesRead;
			else
				eResult = BSTranslateFileError(error);
		}
	}
	else
	{
		auiRead = dwBytesRead;
	}
	return eResult;
}
}   // namespace f4m_141b47850

// @f4 0x141b47920
namespace f4m_141b47920 {
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* file, const void* buffer, uint32_t size, uint32_t* written, void* overlapped);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError(void);

class BSSystemFile
{
public:
	enum ErrorCode { kNone = 0, kUnknown = 6 };
	uint32_t flags;
	void* handle;
	ErrorCode DoWrite(const void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWrite) const;
};

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long adwError);

// src: PC_PDB_2019 0x141b47920
BSSystemFile::ErrorCode BSSystemFile::DoWrite(const void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWrite) const
{
	ErrorCode result = kUnknown;
	auiWrite = 0;
	if (!(flags & 0x80000000)) {
		uint32_t count = 0;
		if (!WriteFile(handle, apvBuffer, (uint32_t)auiBytes, &count, 0)) {
			result = BSTranslateFileError(GetLastError());
		} else {
			auiWrite = count;
			result = kNone;
		}
	}
	return result;
}
}   // namespace f4m_141b47920

// @f4 0x141b47990
namespace f4m_141b47990 {
class BSSystemFile
{
public:
	enum ErrorCode
	{
		BSSF_NONE = 0
	};

	unsigned int uiFlags;
	void* hFile;

private:
	ErrorCode DoWriteAt(const void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiWrite) const;
};

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long error);

// src: PC_PDB_2019 0x141b47990
BSSystemFile::ErrorCode BSSystemFile::DoWriteAt(const void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiWrite) const
{
	OVERLAPPED ol;
	ol.Offset = (DWORD)auiPos;
	ol.OffsetHigh = (DWORD)(auiPos >> 32);
	DWORD dwBytesWrite = 0;
	auiWrite = 0;
	ol.hEvent = 0;
	ErrorCode eResult = BSSF_NONE;
	if (!WriteFile(hFile, apvBuffer, (DWORD)auiBytes, &dwBytesWrite, &ol))
	{
		DWORD error = GetLastError();
		if (error == ERROR_IO_PENDING && GetOverlappedResult(hFile, &ol, &dwBytesWrite, TRUE))
		{
			auiWrite = dwBytesWrite;
		}
		else
		{
			if (error == ERROR_IO_PENDING)
				error = GetLastError();
			eResult = BSTranslateFileError(error);
		}
	}
	else
	{
		auiWrite = dwBytesWrite;
	}
	return eResult;
}
}   // namespace f4m_141b47990

// @f4 0x141b47a60
namespace f4m_141b47a60 {
// A file stream: the high bit of the status word marks a closed stream, and the
// Windows file handle lives at offset 8.
struct FileStream {
    uint32_t status;
    uint32_t unk04;
    void* handle;
};

extern "C" __declspec(dllimport) int SetFilePointerEx(void* hFile, int64_t distance, int64_t* newPos, unsigned long method);
extern "C" __declspec(dllimport) unsigned long GetLastError();

int FUN_141b67c00(unsigned long error);

// Moves the stream's file position and reports the resulting offset.
// src: reasoned name from the routine's behaviour (SetFilePointerEx wrapper).
int FUN_141b47a60(FileStream* self, int64_t distance, unsigned long method, int64_t* outPos)
{
    if (!(self->status & 0x80000000u)) {
        int64_t newPos = 0;
        if (!SetFilePointerEx(self->handle, distance, &newPos, method))
            return FUN_141b67c00(GetLastError());

        *outPos = newPos;
        return 0;
    }
    return 6;
}
}   // namespace f4m_141b47a60

// @f4 0x141b47ad0
namespace f4m_141b47ad0 {
extern "C" __declspec(dllimport) int __stdcall SetEndOfFile(void* file);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

int FUN_141b67c00(unsigned long error);

struct File_141b47ad0 {
    void* unk00;   // 00
    void* handle;  // 08
};

// src: Windows import (SetEndOfFile, GetLastError); 0 on success, else the translated error (FUN_141b67c00). Name unknown.
int FUN_141b47ad0(const File_141b47ad0* file)
{
    if (SetEndOfFile(file->handle)) {
        return 0;
    }
    return FUN_141b67c00(GetLastError());
}
}   // namespace f4m_141b47ad0

// @f4 0x141b47b00
namespace f4m_141b47b00 {
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* handle, void* size);

struct File_141b47b00 {
    uint64_t unk00;
    void* handle;
};

extern "C" int FUN_141b47b00(File_141b47b00* self, uint64_t* outSize)
{
    int64_t size;
    if (GetFileSizeEx(self->handle, &size)) {
        *outSize = static_cast<uint64_t>(size);
        return 0;
    }
    *outSize = 0;
    return 6;
}
}   // namespace f4m_141b47b00

// @f4 0x141b47b50
namespace f4m_141b47b50 {
extern "C" __declspec(dllimport) int __stdcall FlushFileBuffers(void* file);

struct File_141b47b50 {
    void* unk00;   // 00
    void* handle;  // 08
};

// src: Windows import (FlushFileBuffers); 0 when the buffers were flushed, else error 6. Name unknown.
int FUN_141b47b50(const File_141b47b50* file)
{
    return FlushFileBuffers(file->handle) ? 0 : 6;
}
}   // namespace f4m_141b47b50

// @f4 0x141b47b80
namespace f4m_141b47b80 {
typedef unsigned long DWORD;
typedef void* HANDLE;

struct OverlappedOperation
{
    uintptr_t internal;
    uintptr_t internalHigh;
    DWORD Offset;
    DWORD OffsetHigh;
    HANDLE hEvent;
};

typedef void (__stdcall *ReadCompletion)(DWORD, DWORD, OverlappedOperation*);

extern "C" __declspec(dllimport) DWORD __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall ReadFileEx(
    HANDLE file, void* buffer, DWORD bytes, OverlappedOperation* operation, ReadCompletion callback);

struct AsyncRead
{
    const void* dispatch;
    volatile int32_t status;
    DWORD issuingThread;
    OverlappedOperation operation;
};

struct AsyncFile
{
    uint32_t flags;
    HANDLE file;

    int32_t FUN_141b47b80(void* destination, size_t length, uint64_t offset, AsyncRead* request);
};

void __stdcall FUN_141b47f00(DWORD error, DWORD bytesRead, OverlappedOperation* operation);
int32_t FUN_141b67c00(DWORD error);

int32_t AsyncFile::FUN_141b47b80(void* destination, size_t length, uint64_t offset, AsyncRead* request)
{
    const uint32_t asyncFlag = 0x80000000;
    if (flags & asyncFlag)
    {
        request->operation.Offset = static_cast<DWORD>(offset);
        request->operation.hEvent = request;
        request->operation.OffsetHigh = static_cast<DWORD>(offset >> 32);
        request->issuingThread = GetCurrentThreadId();
        request->status = -1;

        if (!ReadFileEx(file, destination, static_cast<DWORD>(length), &request->operation, FUN_141b47f00))
        {
            const DWORD error = GetLastError();
            request->status = 0;
            const DWORD endOfFile = 38;
            if (error != endOfFile)
                return FUN_141b67c00(error);
        }
        return 0;
    }
    return 6;
}
}   // namespace f4m_141b47b80

// @f4 0x141b47c40
namespace f4m_141b47c40 {
// src: PDB 1.10.155
struct FileOverlapped {
    unsigned __int64 Internal;      // 0x00
    unsigned __int64 InternalHigh;  // 0x08
    unsigned long Offset;           // 0x10
    unsigned long OffsetHigh;       // 0x14
    void* hEvent;                   // 0x18
};

// src: PDB 1.10.155
struct BSSystemFile {
    unsigned int uiFlags;  // 0x00
    void* hFile;           // 0x08
};

// src: PDB 1.10.155
struct BSSystemFileAsyncFunctor {
    unsigned char pad0[8];            // 0x00
    unsigned int uiState;             // 0x08
    unsigned int RequestingThread;    // 0x0c
    FileOverlapped Data;              // 0x10
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);
extern "C" __declspec(dllimport) int __stdcall WriteFileEx(
    void* hFile,
    const void* lpBuffer,
    unsigned long nNumberOfBytesToWrite,
    void* lpOverlapped,
    void (__stdcall* lpCompletionRoutine)(unsigned long, unsigned long, void*));

extern "C" int FUN_141b67c00(unsigned long error);
extern "C" void __stdcall FUN_141b47f00(unsigned long, unsigned long, void*);

// BSSystemFile::DoWriteAsync  // src: PDB 1.10.155
int FUN_141b47c40(BSSystemFile* pThis, const void* apvBuffer,
                  unsigned __int64 auiBytes, unsigned __int64 auiPos,
                  BSSystemFileAsyncFunctor* arFunctor)
{
    if ((pThis->uiFlags & 0x80000000u) != 0)
    {
        arFunctor->Data.Offset = (unsigned long)auiPos;
        arFunctor->Data.hEvent = arFunctor;
        arFunctor->Data.OffsetHigh = (unsigned long)(auiPos >> 32);
        arFunctor->RequestingThread = GetCurrentThreadId();

        if (!WriteFileEx(pThis->hFile, apvBuffer, (unsigned long)auiBytes,
                         &arFunctor->Data, FUN_141b47f00))
        {
            return FUN_141b67c00(GetLastError());
        }
        arFunctor->uiState = 0xFFFFFFFFu;
        return 0;
    }
    return 6;
}
}   // namespace f4m_141b47c40

// @f4 0x141b47cf0
namespace f4m_141b47cf0 {
struct _FILETIME
{
	unsigned long dwLowDateTime;
	unsigned long dwHighDateTime;
};

union _LARGE_INTEGER
{
	struct
	{
		unsigned long LowPart;
		long HighPart;
	};
	__int64 QuadPart;
};

extern "C" __declspec(dllimport) int __stdcall GetFileTime(void* hFile, _FILETIME* lpCreationTime, _FILETIME* lpLastAccessTime, _FILETIME* lpLastWriteTime);
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, _LARGE_INTEGER* lpFileSize);

class BSSystemFile
{
public:
	enum ErrorCode
	{
		kSuccess = 0,
		kGetInfoFailed = 6
	};

	struct Info
	{
		_FILETIME AccessTime;          // 00
		_FILETIME ModifyTime;          // 08
		_FILETIME CreateTime;          // 10
		unsigned __int64 uiFileSize;   // 18
	};

private:
	// Same steps as DoGetSize: the file size, or zero when the query fails.
	ErrorCode QueryFileSize(unsigned __int64& aruiSize) const
	{
		_LARGE_INTEGER size;
		if (GetFileSizeEx(hFile, &size))
		{
			aruiSize = size.QuadPart;
			return kSuccess;
		}
		aruiSize = 0;
		return kGetInfoFailed;
	}
	ErrorCode DoGetInfo(Info& arInfo) const;

	unsigned int uiFlags;   // 00
	void* hFile;            // 08
};

// src: PC_PDB_2019 0x141b47cf0
BSSystemFile::ErrorCode BSSystemFile::DoGetInfo(BSSystemFile::Info& arInfo) const
{
	if (GetFileTime(hFile, &arInfo.CreateTime, &arInfo.AccessTime, &arInfo.ModifyTime))
		return QueryFileSize(arInfo.uiFileSize);
	return kGetInfoFailed;
}
}   // namespace f4m_141b47cf0

// @f4 0x141b47d60
namespace f4m_141b47d60 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

// src: reasoned layout: an OS handle at +8
struct File_141b47d60 {
    void* unk00;   // 00
    void* handle;  // 08
};

// src: Windows import (CloseHandle); closes the file handle. Name unknown.
int FUN_141b47d60(const File_141b47d60* file)
{
    return CloseHandle(file->handle);
}
}   // namespace f4m_141b47d60

// @f4 0x141b47d80
namespace f4m_141b47d80 {
// src: REASONED sets the field to the observed constant.
void SetQwordAt8ToFFFFFFFFFFFFFFFF(uint64_t* fields) {
    fields[1] = 0xffffffffffffffff;
}
}   // namespace f4m_141b47d80

// @f4 0x141b47d90
namespace f4m_141b47d90 {
class Object_141b47d90 {
public:
    virtual void Slot00();
    virtual void Slot01();
    unsigned int state;  // 08
};

// src: reasoned; vtable slot 1, then state 1. Name unknown.
void FUN_141b47d90(Object_141b47d90* object)
{
    object->Slot01();
    object->state = 1;
}
}   // namespace f4m_141b47d90

// @f4 0x141b47dc0
namespace f4m_141b47dc0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall SleepEx(unsigned long dwMilliseconds, int bAlertable);

// src: PC_PDB_2019 0x141b47dc0
struct SpinCount_141b47dc0 { unsigned int count; };

class BSSystemFileAsyncFunctor
{
public:
    virtual ~BSSystemFileAsyncFunctor();

    bool Wait(bool abBlock);

    volatile unsigned int uiState;
    unsigned int RequestingThread;
};

bool BSSystemFileAsyncFunctor::Wait(bool abBlock)
{
    bool result = uiState == 0;
    if (!result)
    {
        if (abBlock)
        {
            if (GetCurrentThreadId() == RequestingThread)
            {
                while (uiState != 1)
                    SleepEx(0xffffffff, 1);
                uiState = 0;
                return true;
            }
            SpinCount_141b47dc0 spins = { 0 };
            bool done;
            do
            {
                if (spins.count < 10000)
                {
                    ++spins.count;
                    Sleep(0);
                }
                else
                    Sleep(1);
                done = uiState == 1;
            } while (!done);
            uiState = 0;
            return done;
        }
        if (GetCurrentThreadId() == RequestingThread)
        {
            SleepEx(1, 1);
            if (uiState == 1)
            {
                uiState = 0;
                return true;
            }
        }
    }
    return result;
}
}   // namespace f4m_141b47dc0

// @f4 0x141b47ea0
namespace f4m_141b47ea0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: PC_PDB_2019 0x141b47ea0 (BSSystemFileAsyncFunctor, fields read only)
struct Functor_141b47ea0 {
    uint32_t pad00[2];                 // src: reasoned
    volatile uint32_t uiState;         // src: PC_PDB_2019 0x141b47ea0
    uint32_t RequestingThread;         // src: PC_PDB_2019 0x141b47ea0
    bool FUN_141b47ea0();
};

// src: PC_PDB_2019 0x141b47ea0 (BSSystemFileAsyncFunctor::Test)
bool Functor_141b47ea0::FUN_141b47ea0() {
    bool bResult = (uiState == 0);
    if (!bResult) {
        if (GetCurrentThreadId() == RequestingThread && uiState == 1) {
            uiState = 0;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141b47ea0

// @f4 0x141b47f00
namespace f4m_141b47f00 {
extern "C" uint32_t FUN_141b67c00(void* self);

struct Cls_141b47f00 {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" void FUN_141b47f00(Cls_141b47f00* self, uint32_t a2, Cls_141b47f00* a3)
{
    if (a3->ptr18 != nullptr) {
        uint32_t r = FUN_141b67c00(self);
        void* obj = a3->ptr18;
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, uint32_t, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[1]);
        fn(obj, r, a2);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 1;
    }
}
}   // namespace f4m_141b47f00

// @f4 0x141b47f50
namespace f4m_141b47f50 {
struct ScrapHeap;

// The game's memory manager; hands out per-thread scrap heaps.
struct MemoryManager
{
    ScrapHeap* FUN_141b0e470();
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);

// Returns the memory manager, setting it up first if needed.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

void* FUN_141b13f70(ScrapHeap* heap, uint32_t size, uint32_t alignment);

// Buffer allocated from the thread's scrap heap.
struct ScrapBuffer
{
    void* data;
    uint32_t size;  // 0x08

    void FUN_141b47f50();
};

// Allocates the buffer's block (8-byte aligned) from the scrap heap, setting the heap up first if needed.
void ScrapBuffer::FUN_141b47f50()
{
    MemoryManager* manager = GetMemoryManager();
    uint32_t count = size;
    data = FUN_141b13f70(manager->FUN_141b0e470(), count, 8);
}
}   // namespace f4m_141b47f50

// @f4 0x141b47fb0
namespace f4m_141b47fb0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void FUN_141b14580(void* self, void* ptr);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_141b47fb0 {
    void* ptr;
};

extern "C" void FUN_141b47fb0(Cls_141b47fb0* self)
{
    if (self->ptr == nullptr) {
        return;
    }
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* p = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(p, self->ptr);
}
}   // namespace f4m_141b47fb0
