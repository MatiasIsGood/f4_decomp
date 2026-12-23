// src/f4staging/f4blk_141b50000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <wchar.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b56010
#pragma push_macro("RET_T")
namespace f4m_141b56010 {
#ifndef RET_T
#define RET_T uint64_t
#endif

class BSEventFlag;

class BSSystemFile
{
public:
	enum ErrorCode
	{
		EC_NONE = 0
	};

	ErrorCode ReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiOffset, uint64_t& auiRead)
	{
		const ErrorCode eError = DoReadAt(apBuffer, auiBytes, auiOffset, auiRead);
		uiFlags &= 0x80000000;
		uiFlags |= eError;
		return eError;
	}

	uint32_t uiFlags;

private:
	ErrorCode DoReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiOffset, uint64_t& auiRead) const;
};

namespace BSSystemFileStreamer
{
	struct ID
	{
		uint32_t uiID;
	};

	bool QEnabled();
	BSSystemFile::ErrorCode ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer, uint64_t auiBytes, uint64_t auiOffset, uint64_t& auiRead, uint32_t auiPriority, bool abWait, BSEventFlag* apEvent);
}

class BSFile
{
public:
	class PageCache
	{
	public:
		BSSystemFile::ErrorCode ReadAt(BSSystemFile& arFile, uint8_t aucFlag, void* apBuffer, uint64_t auiBytes, uint64_t auiOffset, uint64_t& auiRead);
	};

	uint8_t pad00[0x28];
	uint64_t uiPosition;            // 0x28
	uint8_t pad30[0x8];
	BSSystemFile kFile;             // 0x38
	uint8_t pad3c[0x198 - 0x3c];
	PageCache* pPageCache;          // 0x198
	BSSystemFileStreamer::ID kStreamerID;   // 0x1a0
	uint32_t uiPriority;            // 0x1a4
	uint8_t ucCacheFlag;            // 0x1a8
};

struct Lambda_141b56010
{
	BSFile* pThis;
	RET_T FUN_141b56010(void* apBuffer, uint64_t auiBytes) const;
};

// src: PC_PDB_2019 0x141b56010
uint64_t Lambda_141b56010::FUN_141b56010(void* apBuffer, uint64_t auiBytes) const
{
	uint64_t uiread = 0;
	BSFile::PageCache* pPageCache = pThis->pPageCache;
	uint64_t uiresult = 0;
	uint64_t uiBytesRead;
	if (pPageCache)
	{
		pPageCache->ReadAt(pThis->kFile, pThis->ucCacheFlag, apBuffer, auiBytes, pThis->uiPosition, uiresult);
		uiBytesRead = uiresult;
	}
	else if (BSSystemFileStreamer::QEnabled())
	{
		BSSystemFileStreamer::ReadAt(&pThis->kFile, pThis->kStreamerID, apBuffer, auiBytes, pThis->uiPosition, uiread, pThis->uiPriority, true, 0);
		uiBytesRead = uiread;
	}
	else
	{
		pThis->kFile.ReadAt(apBuffer, auiBytes, pThis->uiPosition, uiread);
		uiBytesRead = uiread;
	}
	pThis->uiPosition += (uint32_t)uiBytesRead;
	return uiBytesRead;
}
}   // namespace f4m_141b56010
#pragma pop_macro("RET_T")

// @f4 0x141b56110
namespace f4m_141b56110 {
// FUN_141b56110
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* addr, unsigned long long size, unsigned long type, unsigned long protect);

void* FUN_141b56110(unsigned int blocks)
{
    unsigned long long size = (unsigned long long)blocks << 16;
    void* p = VirtualAlloc(0, size, 0x2000, 4);
    if (p)
        VirtualAlloc(p, size, 0x1000, 4);
    return p;
}
}   // namespace f4m_141b56110

// @f4 0x141b56170
namespace f4m_141b56170 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned int u38;
};

void FUN_141b595c0(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

Object* FUN_141b56170(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned int auiArg5)
{
	FUN_141b595c0(apThis, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg5);
	apThis->u30 = auiArg4;
	apThis->u38 = (unsigned int)auiArg5;
	return apThis;
}
}   // namespace f4m_141b56170

// @f4 0x141b561d0
namespace f4m_141b561d0 {
void FUN_141b56840(void*, void*, int);

void* FUN_141b561d0(void* apArg1, void* apArg2)
{
    FUN_141b56840(apArg1, apArg2, 0);
    return apArg1;
}
}   // namespace f4m_141b561d0

// @f4 0x141b561f0
namespace f4m_141b561f0 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b544c0(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_141b561f0(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_141b544c0(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_141b561f0

// @f4 0x141b562d0
namespace f4m_141b562d0 {
extern "C" {
bool __fastcall FUN_141b56840(void* self, const wchar_t* str, size_t minSize);
}

struct BSStringT_141b562d0 {
    wchar_t* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(wcslen(pData));
        }
        return usLen;
    }

    BSStringT_141b562d0& Append(const wchar_t* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x141b562d0
BSStringT_141b562d0& BSStringT_141b562d0::Append(const wchar_t* apStr) {
    if (apStr) {
        size_t addLen = wcslen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            FUN_141b56840(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            wchar_t* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize * sizeof(wchar_t), apStr, addLen * sizeof(wchar_t));
            } else {
                memcpy_s(dst, dstSize * sizeof(wchar_t), apStr, addLen * sizeof(wchar_t));
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            FUN_141b56840(this, apStr, 0);
        }
    }
    return *this;
}
}   // namespace f4m_141b562d0

// @f4 0x141b56450
namespace f4m_141b56450 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFile;

void FUN_141b54da0(BSFile* object);  // BSFile's destructor

// src: RTTI (slot 0 of BSFile's vtable, .?AVBSFile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSFile* object, unsigned int flags)
{
    FUN_141b54da0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b56450

// @f4 0x141b564b0
namespace f4m_141b564b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b47090(void* object);

namespace BSFile
{
	namespace PageCache
	{
// src: RTTI (BSFile::PageCache::PhysReadType, vtable slot 0 is its scalar deleting destructor)
		class PhysReadType
		{
		public:
			virtual ~PhysReadType() { FUN_141b47090(this); }

			void* FUN_141b564b0(unsigned int flags);
		};

		void* PhysReadType::FUN_141b564b0(unsigned int flags)
		{
			this->PhysReadType::~PhysReadType();
			if (flags & 1) {
				if (DAT_1438cce00 != 2)
					FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
				FUN_141b0f2e0(&DAT_1438cc980, this, false);
			}
			return this;
		}
	}
}
}   // namespace f4m_141b564b0

// @f4 0x141b56510
namespace f4m_141b56510 {
uint64_t FUN_141b59640(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

int64_t FUN_141b56510(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4,
                      uint64_t argument5)

{
  char value1;
  int64_t alStack_18 [2];
  
  alStack_18[0] = 0;
  value1 = (char)(FUN_141b59640((uint64_t)(argument1),(uint64_t)(alStack_18),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(argument4),(uint64_t)(argument5)));
  if (value1 != '\0') {
    return ((alStack_18[0] - *(int64_t *)(argument1 + 0x18)) / 0x18) * 0x10000 +
           *(int64_t *)(argument1 + 0x30);
  }
  return 0;
}
}   // namespace f4m_141b56510

// @f4 0x141b56580
namespace f4m_141b56580 {
extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void FUN_141b0f450(void* manager, int* state);

// The 16-bit element the buffer is allocated for.  src: reasoned name
struct Element16 {
    uint16_t value;

    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
};

// Allocates a buffer for the given number of 16-bit elements and returns the element
// count, or 0 when the allocation failed.  src: reasoned name
uint64_t FUN_141b56580(void* self, uint64_t count, void** result)
{
    uint64_t elements = count > (uint64_t)-1 ? (uint64_t)-1 : count;
    Element16* memory = new Element16[elements];
    *result = memory;
    return memory != NULL ? elements : 0;
}
}   // namespace f4m_141b56580

// @f4 0x141b56660
namespace f4m_141b56660 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void FUN_141b56660(void* self, void** slot)
{
    void* node = *slot;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, node, false);
    *slot = nullptr;
}
}   // namespace f4m_141b56660

// @f4 0x141b566e0
namespace f4m_141b566e0 {
struct FUN_141b566e0_Temp
{
    uint8_t data[0x10];
};
struct FUN_141b566e0_Source
{
    uint8_t data[8];
};
void FUN_141b473c0(FUN_141b566e0_Temp* temp, FUN_141b566e0_Source* source);
void FUN_141b46fa0(FUN_141b566e0_Temp* temp);

// Reasoned: builds a temporary from the source (0x38) and processes it.
struct FUN_141b566e0_Object
{
    void FUN_141b566e0();

    uint8_t               unk00[0x38];
    FUN_141b566e0_Source  source; // 0x38
};

void FUN_141b566e0_Object::FUN_141b566e0()
{
    FUN_141b566e0_Temp temp;
    FUN_141b473c0(&temp, &source);
    FUN_141b46fa0(&temp);
}
}   // namespace f4m_141b566e0

// @f4 0x141b56770
namespace f4m_141b56770 {
struct WideString {
    const wchar_t* text;
    uint16_t length;
};

// FUN_141b56770: the cached length of a wide string, measured when it is not cached (0xffff).  src: reasoned name (placeholder kept)
size_t FUN_141b56770(WideString* self)
{
    if (self->length == 0xffff)
        return (uint32_t)wcslen(self->text);
    return self->length;
}
}   // namespace f4m_141b56770

// @f4 0x141b567a0
namespace f4m_141b567a0 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0A;
};

unsigned int FUN_141b567a0(UnkObject* self) {
    return self->unk0A;
}
}   // namespace f4m_141b567a0

// @f4 0x141b567b0
namespace f4m_141b567b0 {
struct FUN_141b567b0_Context {
    uint8_t unk00[0x18];
    uint64_t field_0x18;
    uint8_t unk20[0x8];
    uint64_t field_0x28;
    uint64_t field_0x30;
};

extern "C" uint64_t FUN_141b567b0(FUN_141b567b0_Context* self, uint64_t rdx) {
    uint64_t base = self->field_0x18;
    uint64_t offset_val = self->field_0x30;

    uint64_t diff = rdx - offset_val;
    diff >>= 16;
    
    uint64_t rdx_calc = diff + (diff << 1);
    return base + (rdx_calc << 3);
}
}   // namespace f4m_141b567b0

// @f4 0x141b567d0
namespace f4m_141b567d0 {
extern char DAT_142e0f314;

struct Holder_141b567d0 {
    const char* text;  // 00
};

// src: reasoned; the held text, or the shared empty string when it is null. Name unknown.
const char* FUN_141b567d0(const Holder_141b567d0* holder)
{
    const char* text = holder->text;
    return text ? text : &DAT_142e0f314;
}
}   // namespace f4m_141b567d0

// @f4 0x141b567f0
namespace f4m_141b567f0 {
struct Arg1;
struct Local8;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x10];
	unsigned __int64 u30;
};

unsigned __int64 FUN_141b59900(Object*, void*, unsigned __int64);

unsigned __int64 FUN_141b567f0(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	unsigned __int64 v0 = apThis->u18 + ((((apArg1->u0 - apThis->u30) >> 0x10) * 3) * 8);
	kLocal8.u0 = v0;
	unsigned __int64 r0 = FUN_141b59900(apThis, &kLocal8, v0);
	if (!kLocal8.u0)
	{
	apArg1->u0 = 0;
	}
	return r0;
}
}   // namespace f4m_141b567f0

// @f4 0x141b56840
namespace f4m_141b56840 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
size_t __fastcall FUN_141b56580(void* self, size_t minCap, wchar_t** outPtr);
void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
void __fastcall FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);
}

struct BSString_141b56840 {
    wchar_t* data;
    uint16_t len;
    uint16_t cap;

    bool Set(const wchar_t* src, size_t maxLen);
};

// Copies up to maxLen characters into a dynamically resized BSStringT buffer.
// src: PC_PDB_2019 0x141b56840
bool BSString_141b56840::Set(const wchar_t* src, size_t maxLen) {
    size_t slen = src ? wcslen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    wchar_t* oldData = data;
    if (maxLen > cap) {
        size_t newCap = FUN_141b56580(this, maxLen, &data);
        size_t clamped = static_cast<uint16_t>(newCap <= 0xffff ? newCap : 0xffff);
        cap = static_cast<uint16_t>(clamped);
        if (clamped < maxLen) {
            maxLen = clamped;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap * sizeof(wchar_t), src, slen * sizeof(wchar_t));
                } else {
                    memcpy_s(data, copyCap * sizeof(wchar_t), src, slen * sizeof(wchar_t));
                }
                data[slen] = 0;
                len = static_cast<uint16_t>(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = 0;
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
        if (oldData != data && oldData) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, oldData, false);
        }
    }
    return slen != 0;
}
}   // namespace f4m_141b56840

// @f4 0x141b56a10
namespace f4m_141b56a10 {
// Builds the file list from a search pattern and returns the error code.
// src: reasoned name (0x141b56c00, FindFirstFileA based directory scan)
extern "C" int32_t FUN_141b56c00(void* self, const char* pattern);

// A directory listing built from a search pattern.  src: reasoned name
struct FileList
{
    uint8_t unknown000[0x254];   // 0x000
    int32_t error;               // 0x254
    uint64_t totalSize;          // 0x258

    FileList(const char* pattern);
};

// src: reasoned name
FileList::FileList(const char* pattern)
{
    int32_t result = FUN_141b56c00(this, pattern);
    this->totalSize = 0;
    this->error = result;
}
}   // namespace f4m_141b56a10

// @f4 0x141b56a40
namespace f4m_141b56a40 {
void FUN_141b56ce0();

void FUN_141b56a40(void)
{
    FUN_141b56ce0();
    return;
}
}   // namespace f4m_141b56a40

// @f4 0x141b56a50
namespace f4m_141b56a50 {
// Minimal stand-in declarations for types not yet in the shared headers; only the
// members this function uses. BSSystemFile::ErrorCode values used here: 0 = no error,
// 3 = the directory already exists (Win32 ERROR_ALREADY_EXISTS, as mapped by
// BSTranslateFileError).
class BSSystemFile {
public:
    enum ErrorCode {
        kError_None = 0,
        kError_AlreadyExists = 3,
    };
};

// src: PC_PDB_2019 (symbol map: ?BSstrempty@@YA_NPEBD@Z)
bool BSstrempty(char const* apString);

class BSSystemDir {
public:
    // src: PC_PDB_2019 (symbol map: ?MakeDir@BSSystemDir@@SA?AW4ErrorCode@BSSystemFile@@PEBD@Z)
    static BSSystemFile::ErrorCode MakeDir(char const* apPath);
    static bool MakePartialDirPath(char const* apPath, unsigned __int64 aStartLoc);
};

// The separator byte the loop writes back over each null it placed ('\\', 0x5c).
extern const char DAT_142e0f798;

// src: PC_PDB_2019 0x141b56a50
// Creates every directory along apPath from aStartLoc onward, one component at a time.
// A component that already exists is not an error; a drive-root colon is skipped.
bool BSSystemDir::MakePartialDirPath(char const* apPath, unsigned __int64 aStartLoc)
{
    char buffer[260];
    bool bResult = true;

    if (aStartLoc != 0) {
        strcpy_s(buffer, 260, apPath);
    }

    char* pWrite = buffer + aStartLoc;
    apPath += aStartLoc;
    BSSystemFile::ErrorCode eError = BSSystemFile::kError_None;

    while (bResult) {
        char c = *apPath++;
        if (c == '\0') {
            break;
        }
        if (c == '/' || c == '\\') {
            *pWrite = '\0';
            if (!BSstrempty(buffer) && pWrite[-1] != ':') {
                eError = MakeDir(buffer);
            }
            if (eError == BSSystemFile::kError_None || eError == BSSystemFile::kError_AlreadyExists) {
                bResult = true;
            } else {
                bResult = false;
            }
            *pWrite = DAT_142e0f798;
        } else {
            *pWrite = c;
        }
        ++pWrite;
    }
    return bResult;
}
}   // namespace f4m_141b56a50

// @f4 0x141b56b30
namespace f4m_141b56b30 {
void FUN_141b56a50(void*, int);

void FUN_141b56b30(void* first)
{
    FUN_141b56a50(first, 0);
}
}   // namespace f4m_141b56b30

// @f4 0x141b56b40
namespace f4m_141b56b40 {
extern "C" __declspec(dllimport) int __stdcall FindNextFileA(void* handle, void* data);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError();
extern "C" uint32_t FUN_141b67c00(uint32_t code);

struct Cls_141b56b40 {
    uint8_t unk00[0x108];
    void* unk108;
    uint8_t unk110[0x140];
    uint8_t unk250;
    uint32_t unk254;
};

extern "C" uint32_t FUN_141b56b40(Cls_141b56b40* self, uint8_t* out)
{
    if (self->unk250 != 0) {
        self->unk250 = 0;
        *out = 0;
        return self->unk254;
    }
    void* handle = self->unk108;
    if (handle != reinterpret_cast<void*>(static_cast<intptr_t>(-1))) {
        int r = FindNextFileA(handle, &self->unk110);
        *out = (r == 0);
        uint32_t err = GetLastError();
        if (*out != 0 && err != 0x12) {
            self->unk254 = FUN_141b67c00(err);
        }
    }
    return self->unk254;
}
}   // namespace f4m_141b56b40

// @f4 0x141b56bd0
namespace f4m_141b56bd0 {
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char* path, void* security);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

int FUN_141b67c00(unsigned long error);

// src: Windows import (CreateDirectoryA, GetLastError); 0 on success, else the translated error. Name unknown.
int FUN_141b56bd0(const char* path)
{
    if (!CreateDirectoryA(path, 0)) {
        return FUN_141b67c00(GetLastError());
    }
    return 0;
}
}   // namespace f4m_141b56bd0

// @f4 0x141b56c00
namespace f4m_141b56c00 {
extern int (*DAT_142c17fe0)(char* dst, size_t size, const char* src);
extern void* (__stdcall *DAT_142c17568)(const char* name, void* data);
extern unsigned long (__stdcall *DAT_142c17560)();
extern const char DAT_142c4bb83[];

extern const char DAT_142c4be78[];

struct PathBuffer_141b56c00
{
    char scratch[0x108];
    const char* str;
    int length;
};

uint32_t FUN_141b67c00(uint32_t winError);
void FUN_141b456b0(const char* name, const char* pattern, PathBuffer_141b56c00* out);

struct FindContext_141b56c00
{
    char path[0x104];
    char pad104[4];
    void* handle;
    char findData[0x140];
    uint8_t first;
    char pad251[3];
    volatile uint32_t error;

    uint32_t FUN_141b56c00(const char* name);
};

uint32_t FindContext_141b56c00::FUN_141b56c00(const char* name)
{
    handle = (void*)-1;
    first = 1;
    if (!name)
    {
        error = 4;
        return error;
    }
    uint32_t result = 0;
    PathBuffer_141b56c00 buf;
    buf.str = 0;
    buf.length = 0;
    FUN_141b456b0(name, DAT_142c4be78, &buf);
    DAT_142c17fe0(path, 0x104, buf.str ? buf.str : DAT_142c4bb83);
    handle = DAT_142c17568(path, findData);
    if (handle == (void*)-1)
        result = FUN_141b67c00(DAT_142c17560());
    error = result;
    return result;
}
}   // namespace f4m_141b56c00

// @f4 0x141b56ce0
namespace f4m_141b56ce0 {
extern "C" __declspec(dllimport) int __stdcall FindClose(void* find);

struct Finder_141b56ce0 {
    char unk000[0x108];
    void* handle;       // 108
    char unk110[0x144];
    int result;         // 254
};

// src: Windows import (FindClose); closes the search handle when valid and returns the last result. Name unknown.
int FUN_141b56ce0(Finder_141b56ce0* finder)
{
    if (finder->handle != (void*)-1) {
        FindClose(finder->handle);
    }
    return finder->result;
}
}   // namespace f4m_141b56ce0

// @f4 0x141b56d10
namespace f4m_141b56d10 {
// zlib 1.2.7 inftrees.h / inflate.h, as far as the code tables.
struct code {
    unsigned char op;
    unsigned char bits;
    unsigned short val;
};

struct gz_header_s;

struct inflate_state {
    int mode;
    int last;
    int wrap;
    int havedict;
    int flags;
    unsigned dmax;
    unsigned long check;
    unsigned long total;
    gz_header_s* head;
    unsigned wbits;
    unsigned wsize;
    unsigned whave;
    unsigned wnext;
    unsigned char* window;
    unsigned long hold;
    unsigned bits;
    unsigned length;
    unsigned offset;
    unsigned extra;
    code const* lencode;
    code const* distcode;
    unsigned lenbits;
    unsigned distbits;
};

extern const code DAT_142e0f7d0[512];
extern const code DAT_142e0ffd0[32];

// src: zlib 1.2.7 inflate.c, fixedtables (point the state at the fixed literal/length and distance tables)
void fixedtables(inflate_state* state)
{
    state->lencode = DAT_142e0f7d0;
    state->lenbits = 9;
    state->distcode = DAT_142e0ffd0;
    state->distbits = 5;
}
}   // namespace f4m_141b56d10

// @f4 0x141b56d40
#pragma push_macro("Assert")
#pragma push_macro("BITS")
#pragma push_macro("BYTEBITS")
#pragma push_macro("Bytef")
#pragma push_macro("CRC2")
#pragma push_macro("CRC4")
#pragma push_macro("DEF_MEM_LEVEL")
#pragma push_macro("DEF_WBITS")
#pragma push_macro("DROPBITS")
#pragma push_macro("DYN_TREES")
#pragma push_macro("ENOUGH")
#pragma push_macro("ENOUGH_DISTS")
#pragma push_macro("ENOUGH_LENS")
#pragma push_macro("ERR_MSG")
#pragma push_macro("ERR_RETURN")
#pragma push_macro("FAR")
#pragma push_macro("F_OPEN")
#pragma push_macro("GUNZIP")
#pragma push_macro("HAVE_MEMCPY")
#pragma push_macro("INITBITS")
#pragma push_macro("LOAD")
#pragma push_macro("MAXSEG_64K")
#pragma push_macro("MAX_MATCH")
#pragma push_macro("MAX_MEM_LEVEL")
#pragma push_macro("MAX_WBITS")
#pragma push_macro("MIN_MATCH")
#pragma push_macro("MSDOS")
#pragma push_macro("NEEDBITS")
#pragma push_macro("NO_DUMMY_DECL")
#pragma push_macro("NO_MEMCPY")
#pragma push_macro("OS2")
#pragma push_macro("OS_CODE")
#pragma push_macro("PRESET_DICT")
#pragma push_macro("PULLBYTE")
#pragma push_macro("RESTORE")
#pragma push_macro("SEEK_CUR")
#pragma push_macro("SEEK_END")
#pragma push_macro("SEEK_SET")
#pragma push_macro("SMALL_MEDIUM")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("STDC")
#pragma push_macro("STDC99")
#pragma push_macro("STORED_BLOCK")
#pragma push_macro("SYS16BIT")
#pragma push_macro("TRY_FREE")
#pragma push_macro("Trace")
#pragma push_macro("Tracec")
#pragma push_macro("Tracecv")
#pragma push_macro("Tracev")
#pragma push_macro("Tracevv")
#pragma push_macro("UNALIGNED_OK")
#pragma push_macro("UPDATE")
#pragma push_macro("WIN32")
#pragma push_macro("WINDOWS")
#pragma push_macro("ZALLOC")
#pragma push_macro("ZCONF_H")
#pragma push_macro("ZEXPORT")
#pragma push_macro("ZEXPORTVA")
#pragma push_macro("ZEXTERN")
#pragma push_macro("ZFREE")
#pragma push_macro("ZLIB_H")
#pragma push_macro("ZLIB_INTERNAL")
#pragma push_macro("ZLIB_VERNUM")
#pragma push_macro("ZLIB_VERSION")
#pragma push_macro("ZLIB_VER_MAJOR")
#pragma push_macro("ZLIB_VER_MINOR")
#pragma push_macro("ZLIB_VER_REVISION")
#pragma push_macro("ZLIB_VER_SUBREVISION")
#pragma push_macro("ZSWAP32")
#pragma push_macro("ZUTIL_H")
#pragma push_macro("Z_ARG")
#pragma push_macro("Z_ASCII")
#pragma push_macro("Z_BEST_COMPRESSION")
#pragma push_macro("Z_BEST_SPEED")
#pragma push_macro("Z_BINARY")
#pragma push_macro("Z_BLOCK")
#pragma push_macro("Z_BUF_ERROR")
#pragma push_macro("Z_DATA_ERROR")
#pragma push_macro("Z_DEFAULT_COMPRESSION")
#pragma push_macro("Z_DEFAULT_STRATEGY")
#pragma push_macro("Z_DEFLATED")
#pragma push_macro("Z_ERRNO")
#pragma push_macro("Z_FILTERED")
#pragma push_macro("Z_FINISH")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_FULL_FLUSH")
#pragma push_macro("Z_HAVE_STDARG_H")
#pragma push_macro("Z_HAVE_UNISTD_H")
#pragma push_macro("Z_HUFFMAN_ONLY")
#pragma push_macro("Z_LARGE64")
#pragma push_macro("Z_LFS64")
#pragma push_macro("Z_MEM_ERROR")
#pragma push_macro("Z_NEED_DICT")
#pragma push_macro("Z_NO_COMPRESSION")
#pragma push_macro("Z_NO_FLUSH")
#pragma push_macro("Z_NULL")
#pragma push_macro("Z_OK")
#pragma push_macro("Z_PARTIAL_FLUSH")
#pragma push_macro("Z_RLE")
#pragma push_macro("Z_STREAM_END")
#pragma push_macro("Z_STREAM_ERROR")
#pragma push_macro("Z_SYNC_FLUSH")
#pragma push_macro("Z_TEXT")
#pragma push_macro("Z_TREES")
#pragma push_macro("Z_U4")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("Z_VERSION_ERROR")
#pragma push_macro("Z_WANT64")
#pragma push_macro("_PTRDIFF_T_DEFINED")
#pragma push_macro("adler32_combine")
#pragma push_macro("const")
#pragma push_macro("crc32_combine")
#pragma push_macro("deflateInit")
#pragma push_macro("deflateInit2")
#pragma push_macro("fdopen")
#pragma push_macro("gzgetc")
#pragma push_macro("gzoffset")
#pragma push_macro("gzopen")
#pragma push_macro("gzseek")
#pragma push_macro("gztell")
#pragma push_macro("inflateBackInit")
#pragma push_macro("inflateInit")
#pragma push_macro("inflateInit2")
#pragma push_macro("local")
#pragma push_macro("z_adler32_combine")
#pragma push_macro("z_const")
#pragma push_macro("z_crc32_combine")
#pragma push_macro("z_gzgetc")
#pragma push_macro("z_gzoffset")
#pragma push_macro("z_gzopen")
#pragma push_macro("z_gzseek")
#pragma push_macro("z_gztell")
#pragma push_macro("z_off64_t")
#pragma push_macro("z_off_t")
#pragma push_macro("zlib_version")
#pragma push_macro("zmemcmp")
#pragma push_macro("zmemcpy")
#pragma push_macro("zmemzero")
namespace f4m_141b56d40 {
// inflate  // src: zlib 1.2.7 inflate.c (version string "1.2.7" in the executable)
 

#ifndef ZUTIL_H
#define ZUTIL_H

#ifdef HAVE_HIDDEN
#  define ZLIB_INTERNAL __attribute__((visibility ("hidden")))
#else
#  define ZLIB_INTERNAL
#endif

#ifndef ZLIB_H
#define ZLIB_H

#ifndef ZCONF_H
#define ZCONF_H

#if defined(__MSDOS__) && !defined(MSDOS)
#  define MSDOS
#endif
#if (defined(OS_2) || defined(__OS2__)) && !defined(OS2)
#  define OS2
#endif
#if defined(_WINDOWS) && !defined(WINDOWS)
#  define WINDOWS
#endif
#if defined(_WIN32) || defined(_WIN32_WCE) || defined(__WIN32__)
#  ifndef WIN32
#    define WIN32
#  endif
#endif
#if (defined(MSDOS) || defined(OS2) || defined(WINDOWS)) && !defined(WIN32)
#  if !defined(__GNUC__) && !defined(__FLAT__) && !defined(__386__)
#    ifndef SYS16BIT
#      define SYS16BIT
#    endif
#  endif
#endif

#ifdef SYS16BIT
#  define MAXSEG_64K
#endif
#ifdef MSDOS
#  define UNALIGNED_OK
#endif

#ifdef __STDC_VERSION__
#  ifndef STDC
#    define STDC
#  endif
#  if __STDC_VERSION__ >= 199901L
#    ifndef STDC99
#      define STDC99
#    endif
#  endif
#endif
#if !defined(STDC) && (defined(__STDC__) || defined(__cplusplus))
#  define STDC
#endif
#if !defined(STDC) && (defined(__GNUC__) || defined(__BORLANDC__))
#  define STDC
#endif
#if !defined(STDC) && (defined(MSDOS) || defined(WINDOWS) || defined(WIN32))
#  define STDC
#endif
#if !defined(STDC) && (defined(OS2) || defined(__HOS_AIX__))
#  define STDC
#endif

#if defined(__OS400__) && !defined(STDC)     
#  define STDC
#endif

#ifndef STDC
#  ifndef const  
#    define const        
#  endif
#endif

#if defined(ZLIB_CONST) && !defined(z_const)
#  define z_const const
#else
#  define z_const
#endif

#if defined(__MWERKS__)||defined(applec)||defined(THINK_C)||defined(__SC__)
#  define NO_DUMMY_DECL
#endif

#ifndef MAX_MEM_LEVEL
#  ifdef MAXSEG_64K
#    define MAX_MEM_LEVEL 8
#  else
#    define MAX_MEM_LEVEL 9
#  endif
#endif

#ifndef MAX_WBITS
#  define MAX_WBITS   15  
#endif

#ifndef OF  
#  ifdef STDC

#  else

#  endif
#endif

#ifndef Z_ARG  
#  if defined(STDC) || defined(Z_HAVE_STDARG_H)
#    define Z_ARG(args)  args
#  else
#    define Z_ARG(args)  ()
#  endif
#endif

#ifdef SYS16BIT
#  if defined(M_I86SM) || defined(M_I86MM)
      
#    define SMALL_MEDIUM
#    ifdef _MSC_VER
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#  if (defined(__SMALL__) || defined(__MEDIUM__))
      
#    define SMALL_MEDIUM
#    ifdef __BORLANDC__
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#endif

#if defined(WINDOWS) || defined(WIN32)
    
#  ifdef ZLIB_DLL
#    if defined(WIN32) && (!defined(__BORLANDC__) || (__BORLANDC__ >= 0x500))
#      ifdef ZLIB_INTERNAL
#        define ZEXTERN extern __declspec(dllexport)
#      else
#        define ZEXTERN extern __declspec(dllimport)
#      endif
#    endif
#  endif   
    
#  ifdef ZLIB_WINAPI
#    ifdef FAR
#      undef FAR
#    endif

#    define ZEXPORT WINAPI
#    ifdef WIN32
#      define ZEXPORTVA WINAPIV
#    else
#      define ZEXPORTVA FAR CDECL
#    endif
#  endif
#endif

#if defined (__BEOS__)
#  ifdef ZLIB_DLL
#    ifdef ZLIB_INTERNAL
#      define ZEXPORT   __declspec(dllexport)
#      define ZEXPORTVA __declspec(dllexport)
#    else
#      define ZEXPORT   __declspec(dllimport)
#      define ZEXPORTVA __declspec(dllimport)
#    endif
#  endif
#endif

#ifndef ZEXTERN
#  define ZEXTERN extern
#endif
#ifndef ZEXPORT
#  define ZEXPORT
#endif
#ifndef ZEXPORTVA
#  define ZEXPORTVA
#endif

#ifndef FAR
#  define FAR
#endif

#if !defined(__MACTYPES__)
typedef unsigned char  Byte;   
#endif
typedef unsigned int   uInt;   
typedef unsigned long  uLong;  

#ifdef SMALL_MEDIUM
    
#  define Bytef Byte FAR
#else
   typedef Byte  FAR Bytef;
#endif
typedef char  FAR charf;
typedef int   FAR intf;
typedef uInt  FAR uIntf;
typedef uLong FAR uLongf;

#ifdef STDC
   typedef void const *voidpc;
   typedef void FAR   *voidpf;
   typedef void       *voidp;
#else
   typedef Byte const *voidpc;
   typedef Byte FAR   *voidpf;
   typedef Byte       *voidp;
#endif

#if !defined(Z_U4) && !defined(Z_SOLO) && defined(STDC)
#  if (UINT_MAX == 0xffffffffUL)
#    define Z_U4 unsigned
#  else
#    if (ULONG_MAX == 0xffffffffUL)
#      define Z_U4 unsigned long
#    else
#      if (USHRT_MAX == 0xffffffffUL)
#        define Z_U4 unsigned short
#      endif
#    endif
#  endif
#endif

#ifdef Z_U4
   typedef Z_U4 z_crc_t;
#else
   typedef unsigned long z_crc_t;
#endif

#ifdef HAVE_UNISTD_H     
#  define Z_HAVE_UNISTD_H
#endif

#ifdef HAVE_STDARG_H     
#  define Z_HAVE_STDARG_H
#endif

#ifdef STDC
#endif

#ifdef _WIN32
#endif

#if defined(LARGEFILE64_SOURCE) && -_LARGEFILE64_SOURCE - -1 == 1
#  undef _LARGEFILE64_SOURCE
#endif

#if defined(__WATCOMC__) && !defined(Z_HAVE_UNISTD_H)
#  define Z_HAVE_UNISTD_H
#endif
#  if defined(Z_HAVE_UNISTD_H) || defined(LARGEFILE64_SOURCE)
#    ifdef VMS
#    endif
#    ifndef z_off_t
#      define z_off_t off_t
#    endif
#  endif

#if defined(_LFS64_LARGEFILE) && _LFS64_LARGEFILE-0
#  define Z_LFS64
#endif

#if defined(_LARGEFILE64_SOURCE) && defined(Z_LFS64)
#  define Z_LARGE64
#endif

#if defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS-0 == 64 && defined(Z_LFS64)
#  define Z_WANT64
#endif

#if !defined(SEEK_SET) && !defined(Z_SOLO)
#  define SEEK_SET        0        
#  define SEEK_CUR        1        
#  define SEEK_END        2        
#endif

#ifndef z_off_t
#  define z_off_t long
#endif

#if !defined(_WIN32) && defined(Z_LARGE64)
#  define z_off64_t off64_t
#else
#  if defined(_WIN32) && !defined(__GNUC__) && !defined(Z_SOLO)
#    define z_off64_t __int64
#  else
#    define z_off64_t z_off_t
#  endif
#endif

#if defined(__MVS__)
#endif

#endif  

#ifdef __cplusplus
extern "C" {
#endif

#define ZLIB_VERSION "1.2.7"
#define ZLIB_VERNUM 0x1270
#define ZLIB_VER_MAJOR 1
#define ZLIB_VER_MINOR 2
#define ZLIB_VER_REVISION 7
#define ZLIB_VER_SUBREVISION 0

typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    z_const Bytef *next_in;      
    uInt     avail_in;   
    uLong    total_in;   

    Bytef    *next_out;  
    uInt     avail_out;  
    uLong    total_out;  

    z_const char *msg;   
    struct internal_state FAR *state;  

    alloc_func zalloc;   
    free_func  zfree;    
    voidpf     opaque;   

    int     data_type;   
    uLong   adler;       
    uLong   reserved;    
} z_stream;

typedef z_stream FAR *z_streamp;

typedef struct gz_header_s {
    int     text;        
    uLong   time;        
    int     xflags;      
    int     os;          
    Bytef   *extra;      
    uInt    extra_len;   
    uInt    extra_max;   
    Bytef   *name;       
    uInt    name_max;    
    Bytef   *comment;    
    uInt    comm_max;    
    int     hcrc;        
    int     done;        
} gz_header;

typedef gz_header FAR *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT    
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#define Z_NULL  0   

#define zlib_version zlibVersion()

ZEXTERN const char * ZEXPORT zlibVersion (void);

ZEXTERN int ZEXPORT deflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT deflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT inflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT inflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT deflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT deflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT deflateReset (z_streamp strm);

ZEXTERN int ZEXPORT deflateParams (z_streamp strm,
                                      int level,
                                      int strategy);

ZEXTERN int ZEXPORT deflateTune (z_streamp strm,
                                    int good_length,
                                    int max_lazy,
                                    int nice_length,
                                    int max_chain);

ZEXTERN uLong ZEXPORT deflateBound (z_streamp strm,
                                       uLong sourceLen);

ZEXTERN int ZEXPORT deflatePending (z_streamp strm,
                                       unsigned *pending,
                                       int *bits);

ZEXTERN int ZEXPORT deflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN int ZEXPORT deflateSetHeader (z_streamp strm,
                                         gz_headerp head);

ZEXTERN int ZEXPORT inflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT inflateSync (z_streamp strm);

ZEXTERN int ZEXPORT inflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT inflateReset (z_streamp strm);

ZEXTERN int ZEXPORT FUN_141b58920 (z_streamp strm,
                                      int windowBits);

ZEXTERN int ZEXPORT inflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN long ZEXPORT inflateMark (z_streamp strm);

ZEXTERN int ZEXPORT inflateGetHeader (z_streamp strm,
                                         gz_headerp head);

typedef unsigned (*in_func) (void FAR *, unsigned char FAR * FAR *);
typedef int (*out_func) (void FAR *, unsigned char FAR *, unsigned);

ZEXTERN int ZEXPORT inflateBack (z_streamp strm,
                                    in_func in, void FAR *in_desc,
                                    out_func out, void FAR *out_desc);

ZEXTERN int ZEXPORT inflateBackEnd (z_streamp strm);

ZEXTERN uLong ZEXPORT zlibCompileFlags (void);

ZEXTERN int ZEXPORT compress (Bytef *dest,   uLongf *destLen,
                                 const Bytef *source, uLong sourceLen);

ZEXTERN int ZEXPORT compress2 (Bytef *dest,   uLongf *destLen,
                                  const Bytef *source, uLong sourceLen,
                                  int level);

ZEXTERN uLong ZEXPORT compressBound (uLong sourceLen);

ZEXTERN int ZEXPORT uncompress (Bytef *dest,   uLongf *destLen,
                                   const Bytef *source, uLong sourceLen);

typedef struct gzFile_s *gzFile;     

ZEXTERN gzFile ZEXPORT gzdopen (int fd, const char *mode);

ZEXTERN int ZEXPORT gzbuffer (gzFile file, unsigned size);

ZEXTERN int ZEXPORT gzsetparams (gzFile file, int level, int strategy);

ZEXTERN int ZEXPORT gzread (gzFile file, voidp buf, unsigned len);

ZEXTERN int ZEXPORT gzwrite (gzFile file,
                                voidpc buf, unsigned len);

ZEXTERN int ZEXPORTVA gzprintf Z_ARG((gzFile file, const char *format, ...));

ZEXTERN int ZEXPORT gzputs (gzFile file, const char *s);

ZEXTERN char * ZEXPORT gzgets (gzFile file, char *buf, int len);

ZEXTERN int ZEXPORT gzputc (gzFile file, int c);

ZEXTERN int ZEXPORT gzgetc (gzFile file);

ZEXTERN int ZEXPORT gzungetc (int c, gzFile file);

ZEXTERN int ZEXPORT gzflush (gzFile file, int flush);

ZEXTERN int ZEXPORT    gzrewind (gzFile file);

ZEXTERN int ZEXPORT gzeof (gzFile file);

ZEXTERN int ZEXPORT gzdirect (gzFile file);

ZEXTERN int ZEXPORT    gzclose (gzFile file);

ZEXTERN int ZEXPORT gzclose_r (gzFile file);
ZEXTERN int ZEXPORT gzclose_w (gzFile file);

ZEXTERN const char * ZEXPORT gzerror (gzFile file, int *errnum);

ZEXTERN void ZEXPORT gzclearerr (gzFile file);

ZEXTERN uLong ZEXPORT FUN_141b67f40 (uLong adler, const Bytef *buf, uInt len);

ZEXTERN uLong ZEXPORT FUN_141b68310   (uLong crc, const Bytef *buf, uInt len);

ZEXTERN int ZEXPORT deflateInit_ (z_streamp strm, int level,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateInit_ (z_streamp strm,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT deflateInit2_ (z_streamp strm, int  level, int  method,
                                      int windowBits, int memLevel,
                                      int strategy, const char *version,
                                      int stream_size);
ZEXTERN int ZEXPORT inflateInit2_ (z_streamp strm, int  windowBits,
                                      const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateBackInit_ (z_streamp strm, int windowBits,
                                         unsigned char FAR *window,
                                         const char *version,
                                         int stream_size);
#define deflateInit(strm, level) deflateInit_((strm), (level), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))
#define deflateInit2(strm, level, method, windowBits, memLevel, strategy) deflateInit2_((strm),(level),(method),(windowBits),(memLevel), (strategy), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit2(strm, windowBits) inflateInit2_((strm), (windowBits), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateBackInit(strm, windowBits, window) inflateBackInit_((strm), (windowBits), (window), ZLIB_VERSION, (int)sizeof(z_stream))

struct gzFile_s {
    unsigned have;
    unsigned char *next;
    z_off64_t pos;
};
ZEXTERN int ZEXPORT gzgetc_ (gzFile file);   
#ifdef Z_PREFIX_SET
#  undef z_gzgetc
#  define z_gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#else
#  define gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#endif

#ifdef Z_LARGE64
   ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
   ZEXTERN z_off64_t ZEXPORT gzseek64 (gzFile, z_off64_t, int);
   ZEXTERN z_off64_t ZEXPORT gztell64 (gzFile);
   ZEXTERN z_off64_t ZEXPORT gzoffset64 (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off64_t);
   ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off64_t);
#endif

#if !defined(ZLIB_INTERNAL) && defined(Z_WANT64)
#  ifdef Z_PREFIX_SET
#    define z_gzopen z_gzopen64
#    define z_gzseek z_gzseek64
#    define z_gztell z_gztell64
#    define z_gzoffset z_gzoffset64
#    define z_adler32_combine z_adler32_combine64
#    define z_crc32_combine z_crc32_combine64
#  else
#    define gzopen gzopen64
#    define gzseek gzseek64
#    define gztell gztell64
#    define gzoffset gzoffset64
#    define adler32_combine adler32_combine64
#    define crc32_combine crc32_combine64
#  endif
#  ifndef Z_LARGE64
     ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
     ZEXTERN z_off_t ZEXPORT gzseek64 (gzFile, z_off_t, int);
     ZEXTERN z_off_t ZEXPORT gztell64 (gzFile);
     ZEXTERN z_off_t ZEXPORT gzoffset64 (gzFile);
     ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
     ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#  endif
#else
   ZEXTERN gzFile ZEXPORT gzopen (const char *, const char *);
   ZEXTERN z_off_t ZEXPORT gzseek (gzFile, z_off_t, int);
   ZEXTERN z_off_t ZEXPORT gztell (gzFile);
   ZEXTERN z_off_t ZEXPORT gzoffset (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine (uLong, uLong, z_off_t);
   ZEXTERN uLong ZEXPORT crc32_combine (uLong, uLong, z_off_t);
#endif

#if !defined(ZUTIL_H) && !defined(NO_DUMMY_DECL)
    struct internal_state {int dummy;};
#endif

ZEXTERN const char   * ZEXPORT zError           (int);
ZEXTERN int            ZEXPORT inflateSyncPoint (z_streamp);
ZEXTERN const z_crc_t FAR * ZEXPORT get_crc_table    (void);
ZEXTERN int            ZEXPORT inflateUndermine (z_streamp, int);
ZEXTERN int            ZEXPORT FUN_141b589f0 (z_streamp);
ZEXTERN int            ZEXPORT deflateResetKeep (z_streamp);
#if defined(_WIN32) && !defined(Z_SOLO)
ZEXTERN gzFile         ZEXPORT gzopen_w (const wchar_t *path,
                                            const char *mode);
#endif

#ifdef __cplusplus
}
#endif

#endif  

#if defined(STDC) && !defined(Z_SOLO)
#  if !(defined(_WIN32_WCE) && defined(_MSC_VER))
#  endif
#endif

#ifndef local
#  define local static
#endif

typedef unsigned char  uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned long  ulg;

extern const char * const z_errmsg[10];  

#define ERR_MSG(err) z_errmsg[Z_NEED_DICT-(err)]

#define ERR_RETURN(strm,err) return (strm->msg = (char*)ERR_MSG(err), (err))

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#if MAX_MEM_LEVEL >= 8
#  define DEF_MEM_LEVEL 8
#else
#  define DEF_MEM_LEVEL  MAX_MEM_LEVEL
#endif

#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#define MIN_MATCH  3
#define MAX_MATCH  258

#define PRESET_DICT 0x20  

#if defined(MSDOS) || (defined(WINDOWS) && !defined(WIN32))
#  define OS_CODE  0x00
#    if defined(__TURBOC__) || defined(__BORLANDC__)
#      if (__STDC__ == 1) && (defined(__LARGE__) || defined(__COMPACT__))
          
         void _Cdecl farfree( void *block );
         void *_Cdecl farmalloc( unsigned long nbytes );
#      else
#      endif
#    else  
#    endif
#endif

#ifdef AMIGA
#  define OS_CODE  0x01
#endif

#if defined(VAXC) || defined(VMS)
#  define OS_CODE  0x02
#  define F_OPEN(name, mode) fopen((name), (mode), "mbc=60", "ctx=stm", "rfm=fix", "mrs=512")
#endif

#if defined(ATARI) || defined(atarist)
#  define OS_CODE  0x05
#endif

#ifdef OS2
#  define OS_CODE  0x06
#  if defined(M_I86) && !defined(Z_SOLO)
#  endif
#endif

#if defined(MACOS) || defined(TARGET_OS_MAC)
#  define OS_CODE  0x07
#    if defined(__MWERKS__) && __dest_os != __be_os && __dest_os != __win32_os
#    else
#      ifndef fdopen
#        define fdopen(fd,mode) NULL  
#      endif
#    endif
#endif

#ifdef TOPS20
#  define OS_CODE  0x0a
#endif

#ifdef WIN32
#  ifndef __CYGWIN__   
#    define OS_CODE  0x0b
#  endif
#endif

#ifdef __50SERIES  
#  define OS_CODE  0x0f
#endif

#if defined(_BEOS_) || defined(RISCOS)
#  define fdopen(fd,mode) NULL  
#endif

#if (defined(_MSC_VER) && (_MSC_VER > 600)) && !defined __INTERIX
#  if defined(_WIN32_WCE)
#    define fdopen(fd,mode) NULL  
#    ifndef _PTRDIFF_T_DEFINED
       typedef int ptrdiff_t;
#      define _PTRDIFF_T_DEFINED
#    endif
#  else
#    define fdopen(fd,type)  _fdopen(fd,type)
#  endif
#endif

#if defined(__BORLANDC__) && !defined(MSDOS)
#endif

#if !defined(_WIN32) && (!defined(_LARGEFILE64_SOURCE) || _LFS64_LARGEFILE-0 == 0)
    ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
    ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#endif

#ifndef OS_CODE
#  define OS_CODE  0x03   
#endif

#ifndef F_OPEN
#  define F_OPEN(name, mode) fopen((name), (mode))
#endif

#if defined(pyr) || defined(Z_SOLO)
#  define NO_MEMCPY
#endif
#if defined(SMALL_MEDIUM) && !defined(_MSC_VER) && !defined(__SC__)
  
#  define NO_MEMCPY
#endif
#if defined(STDC) && !defined(HAVE_MEMCPY) && !defined(NO_MEMCPY)
#  define HAVE_MEMCPY
#endif
#ifdef HAVE_MEMCPY
#  ifdef SMALL_MEDIUM  
#    define zmemcpy _fmemcpy
#    define zmemcmp _fmemcmp
#    define zmemzero(dest, len) _fmemset(dest, 0, len)
#  else
#    define zmemcpy memcpy
#    define zmemcmp memcmp
#    define zmemzero(dest, len) memset(dest, 0, len)
#  endif
#else
   void ZLIB_INTERNAL zmemcpy (Bytef* dest, const Bytef* source, uInt len);
   int ZLIB_INTERNAL zmemcmp (const Bytef* s1, const Bytef* s2, uInt len);
   void ZLIB_INTERNAL zmemzero (Bytef* dest, uInt len);
#endif

#  define Assert(cond,msg)
#  define Trace(x)
#  define Tracev(x)
#  define Tracevv(x)
#  define Tracec(c,x)
#  define Tracecv(c,x)

   voidpf ZLIB_INTERNAL FUN_141b68c00 (voidpf opaque, unsigned items,
                                    unsigned size);
   void ZLIB_INTERNAL FUN_141b68c10  (voidpf opaque, voidpf ptr);

#define ZALLOC(strm, items, size) (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define ZSWAP32(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

#endif  

typedef struct {
    unsigned char op;            
    unsigned char bits;          
    unsigned short val;          
} code;

#define ENOUGH_LENS 852
#define ENOUGH_DISTS 592
#define ENOUGH (ENOUGH_LENS+ENOUGH_DISTS)

typedef enum {
    CODES,
    LENS,
    DISTS
} codetype;

int ZLIB_INTERNAL FUN_141b68c40 (codetype type, unsigned short FAR *lens,
                             unsigned codes, code FAR * FAR *table,
                             unsigned FAR *bits, unsigned short FAR *work);

#  define GUNZIP

typedef enum {
    HEAD,        
    FLAGS,       
    TIME,        
    OS,          
    EXLEN,       
    EXTRA,       
    NAME,        
    COMMENT,     
    HCRC,        
    DICTID,      
    DICT,        
        TYPE,        
        TYPEDO,      
        STORED,      
        COPY_,       
        COPY,        
        TABLE,       
        LENLENS,     
        CODELENS,    
            LEN_,        
            LEN,         
            LENEXT,      
            DIST,        
            DISTEXT,     
            MATCH,       
            LIT,         
    CHECK,       
    LENGTH,      
    DONE,        
    BAD,         
    MEM,         
    SYNC         
} inflate_mode;

struct inflate_state {
    inflate_mode mode;           
    int last;                    
    int wrap;                    
    int havedict;                
    int flags;                   
    unsigned dmax;               
    unsigned long check;         
    unsigned long total;         
    gz_headerp head;             
         
    unsigned wbits;              
    unsigned wsize;              
    unsigned whave;              
    unsigned wnext;              
    unsigned char FAR *window;   
         
    unsigned long hold;          
    unsigned bits;               
         
    unsigned length;             
    unsigned offset;             
         
    unsigned extra;              
         
    code const FAR *lencode;     
    code const FAR *distcode;    
    unsigned lenbits;            
    unsigned distbits;           
         
    unsigned ncode;              
    unsigned nlen;               
    unsigned ndist;              
    unsigned have;               
    code FAR *next;              
    unsigned short lens[320];    
    unsigned short work[288];    
    code codes[ENOUGH];          
    int sane;                    
    int back;                    
    unsigned was;                
};

void ZLIB_INTERNAL FUN_141b690a0 (z_streamp strm, unsigned start);

local void fixedtables (struct inflate_state FAR *state);
int FUN_141b58da0 (z_streamp strm, unsigned out);
unsigned FUN_141b58d30 (unsigned FAR *have, unsigned char FAR *buf,
                              unsigned len);

local void fixedtables(struct inflate_state FAR *state)
{

    extern const code DAT_142e0f7d0[512];

    extern const code DAT_142e0ffd0[32];

    state->lencode = DAT_142e0f7d0;
    state->lenbits = 9;
    state->distcode = DAT_142e0ffd0;
    state->distbits = 5;
}

#ifdef GUNZIP
#  define UPDATE(check, buf, len) (state->flags ? FUN_141b68310(check, buf, len) : FUN_141b67f40(check, buf, len))
#else
#  define UPDATE(check, buf, len) FUN_141b67f40(check, buf, len)
#endif

#ifdef GUNZIP
#  define CRC2(check, word) do { hbuf[0] = (unsigned char)(word); hbuf[1] = (unsigned char)((word) >> 8); check = FUN_141b68310(check, hbuf, 2); } while (0)

#  define CRC4(check, word) do { hbuf[0] = (unsigned char)(word); hbuf[1] = (unsigned char)((word) >> 8); hbuf[2] = (unsigned char)((word) >> 16); hbuf[3] = (unsigned char)((word) >> 24); check = FUN_141b68310(check, hbuf, 4); } while (0)
#endif

#define LOAD() do { put = strm->next_out; left = strm->avail_out; next = strm->next_in; have = strm->avail_in; hold = state->hold; bits = state->bits; } while (0)

#define RESTORE() do { strm->next_out = put; strm->avail_out = left; strm->next_in = next; strm->avail_in = have; state->hold = hold; state->bits = bits; } while (0)

#define INITBITS() do { hold = 0; bits = 0; } while (0)

#define PULLBYTE() do { if (have == 0) goto inf_leave; have--; hold += (unsigned long)(*next++) << bits; bits += 8; } while (0)

#define NEEDBITS(n) do { while (bits < (unsigned)(n)) PULLBYTE(); } while (0)

#define BITS(n) ((unsigned)hold & ((1U << (n)) - 1))

#define DROPBITS(n) do { hold >>= (n); bits -= (unsigned)(n); } while (0)

#define BYTEBITS() do { hold >>= bits & 7; bits -= bits & 7; } while (0)

int ZEXPORT inflate(z_streamp strm, int flush)

{
    struct inflate_state FAR *state;
    unsigned char FAR *next;     
    unsigned char FAR *put;      
    unsigned have, left;         
    unsigned long hold;          
    unsigned bits;               
    unsigned in, out;            
    unsigned copy;               
    unsigned char FAR *from;     
    code here;                   
    code last;                   
    unsigned len;                
    int ret;                     
#ifdef GUNZIP
    unsigned char hbuf[4];       
#endif
    extern const unsigned short DAT_142e0f7a0[19];

    if (strm == Z_NULL || strm->state == Z_NULL || strm->next_out == Z_NULL ||
        (strm->next_in == Z_NULL && strm->avail_in != 0))
        return Z_STREAM_ERROR;

    state = (struct inflate_state FAR *)strm->state;
    if (state->mode == TYPE) state->mode = TYPEDO;       
    LOAD();
    in = have;
    out = left;
    ret = Z_OK;
    for (;;)
        switch (state->mode) {
        case HEAD:
            if (state->wrap == 0) {
                state->mode = TYPEDO;
                break;
            }
            NEEDBITS(16);
#ifdef GUNZIP
            if ((state->wrap & 2) && hold == 0x8b1f) {   
                state->check = FUN_141b68310(0L, Z_NULL, 0);
                CRC2(state->check, hold);
                INITBITS();
                state->mode = FLAGS;
                break;
            }
            state->flags = 0;            
            if (state->head != Z_NULL)
                state->head->done = -1;
            if (!(state->wrap & 1) ||    
#else
            if (
#endif
                ((BITS(8) << 8) + (hold >> 8)) % 31) {
                strm->msg = (char *)"incorrect header check";
                state->mode = BAD;
                break;
            }
            if (BITS(4) != Z_DEFLATED) {
                strm->msg = (char *)"unknown compression method";
                state->mode = BAD;
                break;
            }
            DROPBITS(4);
            len = BITS(4) + 8;
            if (state->wbits == 0)
                state->wbits = len;
            else if (len > state->wbits) {
                strm->msg = (char *)"invalid window size";
                state->mode = BAD;
                break;
            }
            state->dmax = 1U << len;
            Tracev((stderr, "inflate:   zlib header ok\n"));
            strm->adler = state->check = FUN_141b67f40(0L, Z_NULL, 0);
            state->mode = hold & 0x200 ? DICTID : TYPE;
            INITBITS();
            break;
#ifdef GUNZIP
        case FLAGS:
            NEEDBITS(16);
            state->flags = (int)(hold);
            if ((state->flags & 0xff) != Z_DEFLATED) {
                strm->msg = (char *)"unknown compression method";
                state->mode = BAD;
                break;
            }
            if (state->flags & 0xe000) {
                strm->msg = (char *)"unknown header flags set";
                state->mode = BAD;
                break;
            }
            if (state->head != Z_NULL)
                state->head->text = (int)((hold >> 8) & 1);
            if (state->flags & 0x0200) CRC2(state->check, hold);
            INITBITS();
            state->mode = TIME;
        case TIME:
            NEEDBITS(32);
            if (state->head != Z_NULL)
                state->head->time = hold;
            if (state->flags & 0x0200) CRC4(state->check, hold);
            INITBITS();
            state->mode = OS;
        case OS:
            NEEDBITS(16);
            if (state->head != Z_NULL) {
                state->head->xflags = (int)(hold & 0xff);
                state->head->os = (int)(hold >> 8);
            }
            if (state->flags & 0x0200) CRC2(state->check, hold);
            INITBITS();
            state->mode = EXLEN;
        case EXLEN:
            if (state->flags & 0x0400) {
                NEEDBITS(16);
                state->length = (unsigned)(hold);
                if (state->head != Z_NULL)
                    state->head->extra_len = (unsigned)hold;
                if (state->flags & 0x0200) CRC2(state->check, hold);
                INITBITS();
            }
            else if (state->head != Z_NULL)
                state->head->extra = Z_NULL;
            state->mode = EXTRA;
        case EXTRA:
            if (state->flags & 0x0400) {
                copy = state->length;
                if (copy > have) copy = have;
                if (copy) {
                    if (state->head != Z_NULL &&
                        state->head->extra != Z_NULL) {
                        len = state->head->extra_len - state->length;
                        zmemcpy(state->head->extra + len, next,
                                len + copy > state->head->extra_max ?
                                state->head->extra_max - len : copy);
                    }
                    if (state->flags & 0x0200)
                        state->check = FUN_141b68310(state->check, next, copy);
                    have -= copy;
                    next += copy;
                    state->length -= copy;
                }
                if (state->length) goto inf_leave;
            }
            state->length = 0;
            state->mode = NAME;
        case NAME:
            if (state->flags & 0x0800) {
                if (have == 0) goto inf_leave;
                copy = 0;
                do {
                    len = (unsigned)(next[copy++]);
                    if (state->head != Z_NULL &&
                            state->head->name != Z_NULL &&
                            state->length < state->head->name_max)
                        state->head->name[state->length++] = len;
                } while (len && copy < have);
                if (state->flags & 0x0200)
                    state->check = FUN_141b68310(state->check, next, copy);
                have -= copy;
                next += copy;
                if (len) goto inf_leave;
            }
            else if (state->head != Z_NULL)
                state->head->name = Z_NULL;
            state->length = 0;
            state->mode = COMMENT;
        case COMMENT:
            if (state->flags & 0x1000) {
                if (have == 0) goto inf_leave;
                copy = 0;
                do {
                    len = (unsigned)(next[copy++]);
                    if (state->head != Z_NULL &&
                            state->head->comment != Z_NULL &&
                            state->length < state->head->comm_max)
                        state->head->comment[state->length++] = len;
                } while (len && copy < have);
                if (state->flags & 0x0200)
                    state->check = FUN_141b68310(state->check, next, copy);
                have -= copy;
                next += copy;
                if (len) goto inf_leave;
            }
            else if (state->head != Z_NULL)
                state->head->comment = Z_NULL;
            state->mode = HCRC;
        case HCRC:
            if (state->flags & 0x0200) {
                NEEDBITS(16);
                if (hold != (state->check & 0xffff)) {
                    strm->msg = (char *)"header crc mismatch";
                    state->mode = BAD;
                    break;
                }
                INITBITS();
            }
            if (state->head != Z_NULL) {
                state->head->hcrc = (int)((state->flags >> 9) & 1);
                state->head->done = 1;
            }
            strm->adler = state->check = FUN_141b68310(0L, Z_NULL, 0);
            state->mode = TYPE;
            break;
#endif
        case DICTID:
            NEEDBITS(32);
            strm->adler = state->check = ZSWAP32(hold);
            INITBITS();
            state->mode = DICT;
        case DICT:
            if (state->havedict == 0) {
                RESTORE();
                return Z_NEED_DICT;
            }
            strm->adler = state->check = FUN_141b67f40(0L, Z_NULL, 0);
            state->mode = TYPE;
        case TYPE:
            if (flush == Z_BLOCK || flush == Z_TREES) goto inf_leave;
        case TYPEDO:
            if (state->last) {
                BYTEBITS();
                state->mode = CHECK;
                break;
            }
            NEEDBITS(3);
            state->last = BITS(1);
            DROPBITS(1);
            switch (BITS(2)) {
            case 0:                              
                Tracev((stderr, "inflate:     stored block%s\n",
                        state->last ? " (last)" : ""));
                state->mode = STORED;
                break;
            case 1:                              
                fixedtables(state);
                Tracev((stderr, "inflate:     fixed codes block%s\n",
                        state->last ? " (last)" : ""));
                state->mode = LEN_;              
                if (flush == Z_TREES) {
                    DROPBITS(2);
                    goto inf_leave;
                }
                break;
            case 2:                              
                Tracev((stderr, "inflate:     dynamic codes block%s\n",
                        state->last ? " (last)" : ""));
                state->mode = TABLE;
                break;
            case 3:
                strm->msg = (char *)"invalid block type";
                state->mode = BAD;
            }
            DROPBITS(2);
            break;
        case STORED:
            BYTEBITS();                          
            NEEDBITS(32);
            if ((hold & 0xffff) != ((hold >> 16) ^ 0xffff)) {
                strm->msg = (char *)"invalid stored block lengths";
                state->mode = BAD;
                break;
            }
            state->length = (unsigned)hold & 0xffff;
            Tracev((stderr, "inflate:       stored length %u\n",
                    state->length));
            INITBITS();
            state->mode = COPY_;
            if (flush == Z_TREES) goto inf_leave;
        case COPY_:
            state->mode = COPY;
        case COPY:
            copy = state->length;
            if (copy) {
                if (copy > have) copy = have;
                if (copy > left) copy = left;
                if (copy == 0) goto inf_leave;
                zmemcpy(put, next, copy);
                have -= copy;
                next += copy;
                left -= copy;
                put += copy;
                state->length -= copy;
                break;
            }
            Tracev((stderr, "inflate:       stored end\n"));
            state->mode = TYPE;
            break;
        case TABLE:
            NEEDBITS(14);
            state->nlen = BITS(5) + 257;
            DROPBITS(5);
            state->ndist = BITS(5) + 1;
            DROPBITS(5);
            state->ncode = BITS(4) + 4;
            DROPBITS(4);
            if (state->nlen > 286 || state->ndist > 30) {
                strm->msg = (char *)"too many length or distance symbols";
                state->mode = BAD;
                break;
            }
            Tracev((stderr, "inflate:       table sizes ok\n"));
            state->have = 0;
            state->mode = LENLENS;
        case LENLENS:
            while (state->have < state->ncode) {
                NEEDBITS(3);
                state->lens[DAT_142e0f7a0[state->have++]] = (unsigned short)BITS(3);
                DROPBITS(3);
            }
            while (state->have < 19)
                state->lens[DAT_142e0f7a0[state->have++]] = 0;
            state->next = state->codes;
            state->lencode = (code const FAR *)(state->next);
            state->lenbits = 7;
            ret = FUN_141b68c40(CODES, state->lens, 19, &(state->next),
                                &(state->lenbits), state->work);
            if (ret) {
                strm->msg = (char *)"invalid code lengths set";
                state->mode = BAD;
                break;
            }
            Tracev((stderr, "inflate:       code lengths ok\n"));
            state->have = 0;
            state->mode = CODELENS;
        case CODELENS:
            while (state->have < state->nlen + state->ndist) {
                for (;;) {
                    here = state->lencode[BITS(state->lenbits)];
                    if ((unsigned)(here.bits) <= bits) break;
                    PULLBYTE();
                }
                if (here.val < 16) {
                    DROPBITS(here.bits);
                    state->lens[state->have++] = here.val;
                }
                else {
                    if (here.val == 16) {
                        NEEDBITS(here.bits + 2);
                        DROPBITS(here.bits);
                        if (state->have == 0) {
                            strm->msg = (char *)"invalid bit length repeat";
                            state->mode = BAD;
                            break;
                        }
                        len = state->lens[state->have - 1];
                        copy = 3 + BITS(2);
                        DROPBITS(2);
                    }
                    else if (here.val == 17) {
                        NEEDBITS(here.bits + 3);
                        DROPBITS(here.bits);
                        len = 0;
                        copy = 3 + BITS(3);
                        DROPBITS(3);
                    }
                    else {
                        NEEDBITS(here.bits + 7);
                        DROPBITS(here.bits);
                        len = 0;
                        copy = 11 + BITS(7);
                        DROPBITS(7);
                    }
                    if (state->have + copy > state->nlen + state->ndist) {
                        strm->msg = (char *)"invalid bit length repeat";
                        state->mode = BAD;
                        break;
                    }
                    while (copy--)
                        state->lens[state->have++] = (unsigned short)len;
                }
            }

            if (state->mode == BAD) break;

            if (state->lens[256] == 0) {
                strm->msg = (char *)"invalid code -- missing end-of-block";
                state->mode = BAD;
                break;
            }

            state->next = state->codes;
            state->lencode = (code const FAR *)(state->next);
            state->lenbits = 9;
            ret = FUN_141b68c40(LENS, state->lens, state->nlen, &(state->next),
                                &(state->lenbits), state->work);
            if (ret) {
                strm->msg = (char *)"invalid literal/lengths set";
                state->mode = BAD;
                break;
            }
            state->distcode = (code const FAR *)(state->next);
            state->distbits = 6;
            ret = FUN_141b68c40(DISTS, state->lens + state->nlen, state->ndist,
                            &(state->next), &(state->distbits), state->work);
            if (ret) {
                strm->msg = (char *)"invalid distances set";
                state->mode = BAD;
                break;
            }
            Tracev((stderr, "inflate:       codes ok\n"));
            state->mode = LEN_;
            if (flush == Z_TREES) goto inf_leave;
        case LEN_:
            state->mode = LEN;
        case LEN:
            if (have >= 6 && left >= 258) {
                RESTORE();
                FUN_141b690a0(strm, out);
                LOAD();
                if (state->mode == TYPE)
                    state->back = -1;
                break;
            }
            state->back = 0;
            for (;;) {
                here = state->lencode[BITS(state->lenbits)];
                if ((unsigned)(here.bits) <= bits) break;
                PULLBYTE();
            }
            if (here.op && (here.op & 0xf0) == 0) {
                last = here;
                for (;;) {
                    here = state->lencode[last.val +
                            (BITS(last.bits + last.op) >> last.bits)];
                    if ((unsigned)(last.bits + here.bits) <= bits) break;
                    PULLBYTE();
                }
                DROPBITS(last.bits);
                state->back += last.bits;
            }
            DROPBITS(here.bits);
            state->back += here.bits;
            state->length = (unsigned)here.val;
            if ((int)(here.op) == 0) {
                Tracevv((stderr, here.val >= 0x20 && here.val < 0x7f ?
                        "inflate:         literal '%c'\n" :
                        "inflate:         literal 0x%02x\n", here.val));
                state->mode = LIT;
                break;
            }
            if (here.op & 32) {
                Tracevv((stderr, "inflate:         end of block\n"));
                state->back = -1;
                state->mode = TYPE;
                break;
            }
            if (here.op & 64) {
                strm->msg = (char *)"invalid literal/length code";
                state->mode = BAD;
                break;
            }
            state->extra = (unsigned)(here.op) & 15;
            state->mode = LENEXT;
        case LENEXT:
            if (state->extra) {
                NEEDBITS(state->extra);
                state->length += BITS(state->extra);
                DROPBITS(state->extra);
                state->back += state->extra;
            }
            Tracevv((stderr, "inflate:         length %u\n", state->length));
            state->was = state->length;
            state->mode = DIST;
        case DIST:
            for (;;) {
                here = state->distcode[BITS(state->distbits)];
                if ((unsigned)(here.bits) <= bits) break;
                PULLBYTE();
            }
            if ((here.op & 0xf0) == 0) {
                last = here;
                for (;;) {
                    here = state->distcode[last.val +
                            (BITS(last.bits + last.op) >> last.bits)];
                    if ((unsigned)(last.bits + here.bits) <= bits) break;
                    PULLBYTE();
                }
                DROPBITS(last.bits);
                state->back += last.bits;
            }
            DROPBITS(here.bits);
            state->back += here.bits;
            if (here.op & 64) {
                strm->msg = (char *)"invalid distance code";
                state->mode = BAD;
                break;
            }
            state->offset = (unsigned)here.val;
            state->extra = (unsigned)(here.op) & 15;
            state->mode = DISTEXT;
        case DISTEXT:
            if (state->extra) {
                NEEDBITS(state->extra);
                state->offset += BITS(state->extra);
                DROPBITS(state->extra);
                state->back += state->extra;
            }
            Tracevv((stderr, "inflate:         distance %u\n", state->offset));
            state->mode = MATCH;
        case MATCH:
            if (left == 0) goto inf_leave;
            copy = out - left;
            if (state->offset > copy) {          
                copy = state->offset - copy;
                if (copy > state->whave) {
                    if (state->sane) {
                        strm->msg = (char *)"invalid distance too far back";
                        state->mode = BAD;
                        break;
                    }
#ifdef INFLATE_ALLOW_INVALID_DISTANCE_TOOFAR_ARRR
                    Trace((stderr, "inflate.c too far\n"));
                    copy -= state->whave;
                    if (copy > state->length) copy = state->length;
                    if (copy > left) copy = left;
                    left -= copy;
                    state->length -= copy;
                    do {
                        *put++ = 0;
                    } while (--copy);
                    if (state->length == 0) state->mode = LEN;
                    break;
#endif
                }
                if (copy > state->wnext) {
                    copy -= state->wnext;
                    from = state->window + (state->wsize - copy);
                }
                else
                    from = state->window + (state->wnext - copy);
                if (copy > state->length) copy = state->length;
            }
            else {                               
                from = put - state->offset;
                copy = state->length;
            }
            if (copy > left) copy = left;
            left -= copy;
            state->length -= copy;
            do {
                *put++ = *from++;
            } while (--copy);
            if (state->length == 0) state->mode = LEN;
            break;
        case LIT:
            if (left == 0) goto inf_leave;
            *put++ = (unsigned char)(state->length);
            left--;
            state->mode = LEN;
            break;
        case CHECK:
            if (state->wrap) {
                NEEDBITS(32);
                out -= left;
                strm->total_out += out;
                state->total += out;
                if (out)
                    strm->adler = state->check =
                        UPDATE(state->check, put - out, out);
                out = left;
                if ((
#ifdef GUNZIP
                     state->flags ? hold :
#endif
                     ZSWAP32(hold)) != state->check) {
                    strm->msg = (char *)"incorrect data check";
                    state->mode = BAD;
                    break;
                }
                INITBITS();
                Tracev((stderr, "inflate:   check matches trailer\n"));
            }
#ifdef GUNZIP
            state->mode = LENGTH;
        case LENGTH:
            if (state->wrap && state->flags) {
                NEEDBITS(32);
                if (hold != (state->total & 0xffffffffUL)) {
                    strm->msg = (char *)"incorrect length check";
                    state->mode = BAD;
                    break;
                }
                INITBITS();
                Tracev((stderr, "inflate:   length matches trailer\n"));
            }
#endif
            state->mode = DONE;
        case DONE:
            ret = Z_STREAM_END;
            goto inf_leave;
        case BAD:
            ret = Z_DATA_ERROR;
            goto inf_leave;
        case MEM:
            return Z_MEM_ERROR;
        case SYNC:
        default:
            return Z_STREAM_ERROR;
        }

  inf_leave:
    RESTORE();
    if (state->wsize || (out != strm->avail_out && state->mode < BAD &&
            (state->mode < CHECK || flush != Z_FINISH)))
        if (FUN_141b58da0(strm, out)) {
            state->mode = MEM;
            return Z_MEM_ERROR;
        }
    in -= strm->avail_in;
    out -= strm->avail_out;
    strm->total_in += in;
    strm->total_out += out;
    state->total += out;
    if (state->wrap && out)
        strm->adler = state->check =
            UPDATE(state->check, strm->next_out - out, out);
    strm->data_type = state->bits + (state->last ? 64 : 0) +
                      (state->mode == TYPE ? 128 : 0) +
                      (state->mode == LEN_ || state->mode == COPY_ ? 256 : 0);
    if (((in == 0 && out == 0) || flush == Z_FINISH) && ret == Z_OK)
        ret = Z_BUF_ERROR;
    return ret;
}
}   // namespace f4m_141b56d40
#pragma pop_macro("Assert")
#pragma pop_macro("BITS")
#pragma pop_macro("BYTEBITS")
#pragma pop_macro("Bytef")
#pragma pop_macro("CRC2")
#pragma pop_macro("CRC4")
#pragma pop_macro("DEF_MEM_LEVEL")
#pragma pop_macro("DEF_WBITS")
#pragma pop_macro("DROPBITS")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("ENOUGH")
#pragma pop_macro("ENOUGH_DISTS")
#pragma pop_macro("ENOUGH_LENS")
#pragma pop_macro("ERR_MSG")
#pragma pop_macro("ERR_RETURN")
#pragma pop_macro("FAR")
#pragma pop_macro("F_OPEN")
#pragma pop_macro("GUNZIP")
#pragma pop_macro("HAVE_MEMCPY")
#pragma pop_macro("INITBITS")
#pragma pop_macro("LOAD")
#pragma pop_macro("MAXSEG_64K")
#pragma pop_macro("MAX_MATCH")
#pragma pop_macro("MAX_MEM_LEVEL")
#pragma pop_macro("MAX_WBITS")
#pragma pop_macro("MIN_MATCH")
#pragma pop_macro("MSDOS")
#pragma pop_macro("NEEDBITS")
#pragma pop_macro("NO_DUMMY_DECL")
#pragma pop_macro("NO_MEMCPY")
#pragma pop_macro("OS2")
#pragma pop_macro("OS_CODE")
#pragma pop_macro("PRESET_DICT")
#pragma pop_macro("PULLBYTE")
#pragma pop_macro("RESTORE")
#pragma pop_macro("SEEK_CUR")
#pragma pop_macro("SEEK_END")
#pragma pop_macro("SEEK_SET")
#pragma pop_macro("SMALL_MEDIUM")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("STDC")
#pragma pop_macro("STDC99")
#pragma pop_macro("STORED_BLOCK")
#pragma pop_macro("SYS16BIT")
#pragma pop_macro("TRY_FREE")
#pragma pop_macro("Trace")
#pragma pop_macro("Tracec")
#pragma pop_macro("Tracecv")
#pragma pop_macro("Tracev")
#pragma pop_macro("Tracevv")
#pragma pop_macro("UNALIGNED_OK")
#pragma pop_macro("UPDATE")
#pragma pop_macro("WIN32")
#pragma pop_macro("WINDOWS")
#pragma pop_macro("ZALLOC")
#pragma pop_macro("ZCONF_H")
#pragma pop_macro("ZEXPORT")
#pragma pop_macro("ZEXPORTVA")
#pragma pop_macro("ZEXTERN")
#pragma pop_macro("ZFREE")
#pragma pop_macro("ZLIB_H")
#pragma pop_macro("ZLIB_INTERNAL")
#pragma pop_macro("ZLIB_VERNUM")
#pragma pop_macro("ZLIB_VERSION")
#pragma pop_macro("ZLIB_VER_MAJOR")
#pragma pop_macro("ZLIB_VER_MINOR")
#pragma pop_macro("ZLIB_VER_REVISION")
#pragma pop_macro("ZLIB_VER_SUBREVISION")
#pragma pop_macro("ZSWAP32")
#pragma pop_macro("ZUTIL_H")
#pragma pop_macro("Z_ARG")
#pragma pop_macro("Z_ASCII")
#pragma pop_macro("Z_BEST_COMPRESSION")
#pragma pop_macro("Z_BEST_SPEED")
#pragma pop_macro("Z_BINARY")
#pragma pop_macro("Z_BLOCK")
#pragma pop_macro("Z_BUF_ERROR")
#pragma pop_macro("Z_DATA_ERROR")
#pragma pop_macro("Z_DEFAULT_COMPRESSION")
#pragma pop_macro("Z_DEFAULT_STRATEGY")
#pragma pop_macro("Z_DEFLATED")
#pragma pop_macro("Z_ERRNO")
#pragma pop_macro("Z_FILTERED")
#pragma pop_macro("Z_FINISH")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_FULL_FLUSH")
#pragma pop_macro("Z_HAVE_STDARG_H")
#pragma pop_macro("Z_HAVE_UNISTD_H")
#pragma pop_macro("Z_HUFFMAN_ONLY")
#pragma pop_macro("Z_LARGE64")
#pragma pop_macro("Z_LFS64")
#pragma pop_macro("Z_MEM_ERROR")
#pragma pop_macro("Z_NEED_DICT")
#pragma pop_macro("Z_NO_COMPRESSION")
#pragma pop_macro("Z_NO_FLUSH")
#pragma pop_macro("Z_NULL")
#pragma pop_macro("Z_OK")
#pragma pop_macro("Z_PARTIAL_FLUSH")
#pragma pop_macro("Z_RLE")
#pragma pop_macro("Z_STREAM_END")
#pragma pop_macro("Z_STREAM_ERROR")
#pragma pop_macro("Z_SYNC_FLUSH")
#pragma pop_macro("Z_TEXT")
#pragma pop_macro("Z_TREES")
#pragma pop_macro("Z_U4")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("Z_VERSION_ERROR")
#pragma pop_macro("Z_WANT64")
#pragma pop_macro("_PTRDIFF_T_DEFINED")
#pragma pop_macro("adler32_combine")
#pragma pop_macro("const")
#pragma pop_macro("crc32_combine")
#pragma pop_macro("deflateInit")
#pragma pop_macro("deflateInit2")
#pragma pop_macro("fdopen")
#pragma pop_macro("gzgetc")
#pragma pop_macro("gzoffset")
#pragma pop_macro("gzopen")
#pragma pop_macro("gzseek")
#pragma pop_macro("gztell")
#pragma pop_macro("inflateBackInit")
#pragma pop_macro("inflateInit")
#pragma pop_macro("inflateInit2")
#pragma pop_macro("local")
#pragma pop_macro("z_adler32_combine")
#pragma pop_macro("z_const")
#pragma pop_macro("z_crc32_combine")
#pragma pop_macro("z_gzgetc")
#pragma pop_macro("z_gzoffset")
#pragma pop_macro("z_gzopen")
#pragma pop_macro("z_gzseek")
#pragma pop_macro("z_gztell")
#pragma pop_macro("z_off64_t")
#pragma pop_macro("z_off_t")
#pragma pop_macro("zlib_version")
#pragma pop_macro("zmemcmp")
#pragma pop_macro("zmemcpy")
#pragma pop_macro("zmemzero")
