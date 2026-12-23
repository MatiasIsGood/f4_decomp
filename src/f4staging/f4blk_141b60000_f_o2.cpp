// src/f4staging/f4blk_141b60000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b6f0e0
namespace f4m_141b6f0e0 {
namespace BSResource // src: PDB 1.10.155
{
struct ID // src: PDB 1.10.155
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
    ID(const char* apPath);
};
}

extern "C" void FUN_141b6f1e0(BSResource::ID* id, const char* apPath);

BSResource::ID::ID(const char* apPath) // src: PDB 1.10.155
{
    uiFile = 0;
    uiExt = 0;
    uiDir = 0;
    if (apPath != nullptr)
        FUN_141b6f1e0(this, apPath);
}
}   // namespace f4m_141b6f0e0

// @f4 0x141b6f110
namespace f4m_141b6f110 {
struct StringPool;
struct PathKey
{
	uint32_t m_lo;  // 00
	uint32_t m_hi;  // 04
};

StringPool* FUN_14125a350();
void FUN_141b106b0(uint32_t* a_handle, const char* a_text, uint32_t a_length, StringPool* a_pool, uint32_t a_flags);
PathKey* FUN_141b6efc0(PathKey* a_result, const char* a_text);

// A path entry: a key and the pooled text of a directory path without its trailing separator.
struct PathEntry
{
	PathEntry* FUN_141b6f110(const char* a_path, const char* a_keyText);

	PathKey m_key;      // 00
	uint32_t m_handle;  // 08
};

PathEntry* PathEntry::FUN_141b6f110(const char* a_path, const char* a_keyText)
{
	m_key.m_lo = 0;
	m_key.m_hi = 0;
	m_handle = 0;
	if (a_path) {
		const char* scan = a_path;
		int last = 0;
		int c = *scan;
		while (c) {
			++scan;
			last = c;
			c = *scan;
		}
		bool separator = last == '\\' || last == '/';
		FUN_141b106b0(&m_handle, a_path, static_cast<uint32_t>((separator ? ((scan - 1 == a_path) ? scan : scan - 1) : scan) - a_path), FUN_14125a350(), 0);
	}
	if (a_keyText) {
		PathKey key;
		const PathKey& result = *FUN_141b6efc0(&key, a_keyText);
		m_key.m_lo = result.m_lo;
		m_key.m_hi = result.m_hi;
	}
	return this;
}
}   // namespace f4m_141b6f110

// @f4 0x141b6f1e0
namespace f4m_141b6f1e0 {
struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : FileID {
    uint32_t uiDir;
};

const char* FUN_14125a350();
uint32_t FUN_141b106b0(uint32_t& value, const char* __restrict path, uint64_t length, const char* __restrict remap, uint32_t flags);

void FUN_141b6f1e0(ID& aResult, const char* __restrict apPath)
{
    int c = static_cast<signed char>(*apPath);
    const char* pFile = apPath;
    const char* pSeparator = apPath;
    const char* pExtension = apPath;

    if ((&c)[0] != 0) {
        do {
            switch (c) {
            case '.':
                pExtension = pFile;
                break;
            case '/':
            case '\\':
                pSeparator = pFile;
                break;
            }
            c = static_cast<signed char>(pFile[1]);
            ++pFile;
        } while (c != 0);

        if (pFile > apPath) {
            uint32_t uifile = 0;
            uint32_t uiExt = 0;
            const char* remap = FUN_14125a350();

            c = static_cast<signed char>(*pSeparator);
            if (c == '\\' || c == '/') {
                FUN_141b106b0(aResult.uiDir, apPath, static_cast<uint32_t>(pSeparator - apPath), remap, 0);
                c = static_cast<signed char>(pSeparator[1]);
                ++pSeparator;
            }

            if (c != '.' && c != 0) {
                uint32_t end = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pFile));
                if (pExtension > pSeparator) {
                    end = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pExtension));
                }
                FUN_141b106b0(uifile, pSeparator,
                    static_cast<uint32_t>(end - static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pSeparator))),
                    remap, 0);
            }

            c = static_cast<signed char>(*pExtension);
            ++pExtension;
            if (c == '.' && pExtension < pFile) {
                uiExt = static_cast<uint32_t>(static_cast<int32_t>(
                    static_cast<signed char>(remap[static_cast<signed char>(*pExtension)])));
                ++pExtension;
                if (pExtension < pFile) {
                    uiExt |= static_cast<uint32_t>(static_cast<int32_t>(
                        static_cast<signed char>(remap[static_cast<signed char>(*pExtension)]))) << 8;
                    ++pExtension;
                    if (pExtension < pFile) {
                        uiExt |= static_cast<uint32_t>(static_cast<int32_t>(
                            static_cast<signed char>(remap[static_cast<signed char>(*pExtension)]))) << 16;
                        ++pExtension;
                        if (pExtension < pFile) {
                            uiExt |= static_cast<uint32_t>(static_cast<int32_t>(
                                static_cast<signed char>(remap[static_cast<signed char>(*pExtension)]))) << 24;
                        }
                    }
                }
            }

            aResult.uiExt = uiExt;
            aResult.uiFile = uifile;
        }
    }
}
}   // namespace f4m_141b6f1e0

// @f4 0x141b6f360
namespace f4m_141b6f360 {
void* FUN_141b106b0(void* a, void* b, void* c, void* d, unsigned int e);

// src: reasoned; FUN_141b106b0 with a zero fifth argument. Name unknown.
void* FUN_141b6f360(void* a, void* b, void* c, void* d)
{
    return FUN_141b106b0(a, b, c, d, 0);
}
}   // namespace f4m_141b6f360

// @f4 0x141b6f3f0
namespace f4m_141b6f3f0 {
extern char* DAT_145c05fe8;

void* FUN_141b7c250(void* part, void* value);

// src: reasoned; FUN_141b7c250 on the +0x1cc0 part of the global manager with the value. Name unknown.
void* FUN_141b6f3f0(void* value)
{
    return FUN_141b7c250(DAT_145c05fe8 + 0x1cc0, value);
}
}   // namespace f4m_141b6f3f0

// @f4 0x141b6f410
namespace f4m_141b6f410 {
void FUN_141b73810(__int64, __int64);

void FUN_141b6f410(__int64 a0)
{
    __int64 v1001;
    {
      __int64 v_lh1;
      v1001 = (__int64)((__int64)&v_lh1);
    }
    FUN_141b73810((__int64)((__int64)(a0)), (__int64)(v1001));
    return;
}
}   // namespace f4m_141b6f410

// @f4 0x141b6f420
namespace f4m_141b6f420 {
void FUN_141b73810(__int64, __int64);

void FUN_141b6f420(__int64 a0)
{
    __int64 v1001;
    {
      __int64 v_lh1;
      v1001 = (__int64)((__int64)&v_lh1);
    }
    FUN_141b73810((__int64)((__int64)(a0)), (__int64)(v1001));
    return;
}
}   // namespace f4m_141b6f420

// @f4 0x141b6f430
namespace f4m_141b6f430 {
void FUN_141b736b0(__int64, __int64);

void FUN_141b6f430(__int64 a0)
{
    __int64 v1001;
    {
      __int64 v_lh1;
      v1001 = (__int64)((__int64)&v_lh1);
    }
    FUN_141b736b0((__int64)((__int64)(a0)), (__int64)(v1001));
    return;
}
}   // namespace f4m_141b6f430

// @f4 0x141b6f440
namespace f4m_141b6f440 {
// src: PC_PDB_2019 0x141b6f440
class BSFixedString {
public:
    BSFixedString(BSFixedString&& arString);
    void* pData;
};

namespace BSResource {
namespace Archive2 {

// src: PC_PDB_2019 0x141b6f440
class StreamOpenedEvent {
public:
    StreamOpenedEvent(BSFixedString&& amStreamName, BSFixedString&& amSourceName, unsigned __int64 aStartOffset,
                      unsigned int aSizeInArchive);

    const BSFixedString StreamName;
    const BSFixedString SourceName;
    const unsigned __int64 StartOffset;
    const unsigned int SizeInArchive;
};

StreamOpenedEvent::StreamOpenedEvent(BSFixedString&& amStreamName, BSFixedString&& amSourceName,
                                     unsigned __int64 aStartOffset, unsigned int aSizeInArchive)
    : StreamName(static_cast<BSFixedString&&>(amStreamName)),
      SourceName(static_cast<BSFixedString&&>(amSourceName)),
      StartOffset(aStartOffset),
      SizeInArchive(aSizeInArchive)
{
}

}
}
}   // namespace f4m_141b6f440

// @f4 0x141b6f490
namespace f4m_141b6f490 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_141b6f490(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_141b6f490

// @f4 0x141b6f5f0
namespace f4m_141b6f5f0 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSResource {

enum ErrorCode {
    kErrorSuccess = 0,
    kErrorGeneric = 1,
};

class Stream;

namespace Archive2 {

class DataReader {
public:
    struct DataLoader {
        unsigned char reserved[0x10];
        const void* readBegin;
        const void* readPos;
        const void* writeEnd;
        const void* bufferEnd;
    };

    struct StringLoader {
        unsigned char reserved0[0x10];
        const void* readBegin;
        const void* readPos;
        const void* writeEnd;
        const void* bufferEnd;
        unsigned char reserved1[0x108];
        uint32_t stringCount;
        uint16_t stringFlags;

        ErrorCode NextString(const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& stream);
    };

    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    DataLoader* pDataLoader;
    StringLoader* pStringLoader;
    uint32_t TotalFiles;

    // src: PC_PDB_2019 0x141b6f5f0
    ErrorCode Reset() const;
};

// src: PC_PDB_2019 0x141b6f5f0
ErrorCode DataReader::Reset() const
{
    DataLoader* loader = pDataLoader;
    loader->writeEnd = loader->bufferEnd;
    loader->readPos = loader->readBegin;
    StringLoader* strings = pStringLoader;
    if (strings) {
        strings->writeEnd = strings->bufferEnd;
        strings->readPos = strings->readBegin;
        strings->stringCount = 0;
        strings->stringFlags = 0;
        return strings->NextString(spStream);
    }
    return kErrorSuccess;
}

} // namespace Archive2
} // namespace BSResource
}   // namespace f4m_141b6f5f0

// @f4 0x141b6f640
namespace f4m_141b6f640 {
void* FUN_141b78970(void* owner, void* object, void* a, void* b);

struct Object_141b6f640 {
    void* unk00;   // 00
    void* owner;   // 08
};

// src: reasoned; FUN_141b78970 on the owner with this object and the two values. Name unknown.
void* FUN_141b6f640(Object_141b6f640* object, void* a, void* b)
{
    return FUN_141b78970(object->owner, object, a, b);
}
}   // namespace f4m_141b6f640

// @f4 0x141b6f660
namespace f4m_141b6f660 {
int FUN_141b796f0(void* resource, void* object);

struct Object_141b6f660 {
    void* unk00;      // 00
    void* unk08;      // 08
    void* resource;   // 10
};

// src: reasoned; FUN_141b796f0 on the resource with this object, or 8 without a resource. Name unknown.
int FUN_141b6f660(Object_141b6f660* object)
{
    void* resource = object->resource;
    if (resource) {
        return FUN_141b796f0(resource, object);
    }
    return 8;
}
}   // namespace f4m_141b6f660

// @f4 0x141b6f680
namespace f4m_141b6f680 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x30.  src: reasoned name
struct Part {
    char unknown000[0x30];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* FUN_141b6f680() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_141b6f680() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_141b6f680

// @f4 0x141b6f6a0
namespace f4m_141b6f6a0 {
// src: reasoned; the resource keeps a 16-bit value at +0x13c
struct Resource_141b6f6a0 {
    char unk000[0x13c];
    unsigned short value;  // 13c
};

struct Object_141b6f6a0 {
    void* unk00;                   // 00
    void* unk08;                   // 08
    Resource_141b6f6a0* resource;  // 10
};

// src: reasoned; the resource 16-bit value, or 0 without a resource. Name unknown.
unsigned int FUN_141b6f6a0(const Object_141b6f6a0* object)
{
    Resource_141b6f6a0* resource = object->resource;
    return resource ? resource->value : 0;
}
}   // namespace f4m_141b6f6a0
