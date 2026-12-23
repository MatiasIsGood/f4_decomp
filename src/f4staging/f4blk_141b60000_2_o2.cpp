// src/f4staging/f4blk_141b60000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <cstdint>
#include "MemoryManager.h"

// @f4 0x141b62060
namespace f4m_141b62060 {
namespace BTar
{
    enum Result
    {
        kOK = 0,
        kBadFormat = 1,
        kReadError = 3
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 aBytes, void* apBuffer) const;
    template <class T> __forceinline BSStorageDefs::ErrorCode ReadT(T& arOut) const
    {
        T value;
        BSStorageDefs::ErrorCode eErr = Read(sizeof(T), &value);
        if (eErr == BSStorageDefs::kSuccess)
            arOut = value;
        return eErr;
    }
};

namespace
{
// src: PC_PDB_2019 0x141b62060
BTar::Result ReadHeader(const BSStorage& aSource, unsigned short& arOutVersion, unsigned short& arOutFileCount)
{
    unsigned int uiMagic = 0;
    BTar::Result eResult = aSource.ReadT(uiMagic) ? BTar::kReadError : BTar::kOK;
    if (eResult == BTar::kOK)
    {
        if (uiMagic != 0x52415442)
            eResult = BTar::kBadFormat;
        else
        {
            if (aSource.ReadT(arOutVersion) == BSStorageDefs::kSuccess)
            {
                if (arOutVersion != 1)
                    eResult = BTar::kBadFormat;
                else
                {
                    if (aSource.ReadT(arOutFileCount))
                        eResult = BTar::kReadError;
                }
            }
            else
                eResult = BTar::kReadError;
        }
    }
    return eResult;
}
}
// Keeps the internal function referenced so it is emitted.
BTar::Result (*g_pfnReadHeader)(const BSStorage&, unsigned short&, unsigned short&) = &ReadHeader;
}   // namespace f4m_141b62060

// @f4 0x141b62120
namespace f4m_141b62120 {
// src: PC_PDB_2019 0x141b62120
// BSSystem/BSBTar.cpp

class FixedLengthMemoryManagementPol
{
};

template <int N>
class BSStaticStringT
{
public:
    BSStaticStringT() throw() : pString(0), sLen(0), sMaxLen(0) {}

    char m_buffer[N + 4];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    char m_pad[12];
};

namespace FilePathUtilities
{
    bool SplitExt(char const* apPath, BSStaticStringT<260>& arRoot, BSStaticStringT<260>& arExtension) throw();
}

class BSFixedString
{
public:
    BSFixedString() throw();
    explicit BSFixedString(char const* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& arOther) throw();
    char const* QString() const throw();

    bool operator==(BSFixedString const& arOther) const throw() { return pData == arOther.pData; }

    char const* pData;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    T const* GetData() const throw() { return static_cast<T const*>(data); }
};

extern char const DAT_142c4bb83;

namespace
{

    // True when the filename's extension is not in the blacklist (or no blacklist was given).
    bool PassesBlacklist(BSFixedString const& aFilename, BSScrapArray<BSFixedString> const* apExtensionBlacklist) throw()
    {
        bool result = true;
        if (apExtensionBlacklist)
        {
            unsigned int i = 0;
            BSStaticStringT<260> root;
            BSStaticStringT<260> extension;
            BSFixedString extensionCI;

            if (FilePathUtilities::SplitExt(aFilename.QString(), root, extension))
                extensionCI = BSFixedString(extension.pString ? extension.pString : &DAT_142c4bb83);

            unsigned int index = 0xFFFFFFFFu;
            unsigned int count = apExtensionBlacklist->size;
            for (; i < count; ++i)
            {
                if (index != 0xFFFFFFFFu)
                    break;
                if (apExtensionBlacklist->GetData()[i] == extensionCI)
                    index = i;
            }
            result = index == 0xFFFFFFFFu;
        }
        return result;
    }
}
}   // namespace f4m_141b62120

// @f4 0x141b625a0
namespace f4m_141b625a0 {
int32_t FUN_141b625a0(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_141b625a0

// @f4 0x141b625f0
namespace f4m_141b625f0 {
struct ListedObject;

// Pointer array (heap block at 0x08, count at 0x18).
struct ObjectArray
{
    void* allocatorHeader;
    ListedObject** data;  // 0x08
    uint32_t capacity;    // 0x10
    uint32_t pad14;
    uint32_t size;        // 0x18

    uint32_t FUN_141b625f0(ListedObject* const* object) const;
};

// Returns the index of the first slot holding the object, or -1.
uint32_t ObjectArray::FUN_141b625f0(ListedObject* const* object) const
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i)
    {
        if (data[i] == *object)
            index = i;
    }
    return index;
}
}   // namespace f4m_141b625f0

// @f4 0x141b62690
namespace f4m_141b62690 {
void FUN_141b41d70(void*);
void* FUN_141b62690(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_141b62690

// @f4 0x141b626c0
namespace f4m_141b626c0 {
// The engine's interned string; its copy constructor is in the shared symbol map.
// src: reasoned name (shared symbol map)
class BSFixedString {
public:
    void* data;  // +0x00
    __declspec(nothrow) BSFixedString(const BSFixedString& other);
};

// A named value: a string followed by a pointer payload.
// src: reasoned name
class NamedValue {
public:
    BSFixedString name;  // +0x00
    void* value;         // +0x08

    NamedValue(const BSFixedString& a_name, void* a_value);
};

// Stores a copy of the name and the payload.
// src: reasoned name
NamedValue::NamedValue(const BSFixedString& a_name, void* a_value)
    : name(a_name), value(a_value)
{
}
}   // namespace f4m_141b626c0

// @f4 0x141b62700
namespace f4m_141b62700 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141b62700(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b62700

// @f4 0x141b62780
namespace f4m_141b62780 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141b62780(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b62780

// @f4 0x141b627c0
namespace f4m_141b627c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_141b627c0(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_141b627c0

// @f4 0x141b62820
namespace f4m_141b62820 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t __fastcall FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall FUN_141b41d70(void* a1, void* a2);

struct Functor_141b62820 {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall FUN_141b62820(void* pThis, void* a2) {
    Functor_141b62820 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = pThis;
    uint32_t idx = FUN_141b10d80(static_cast<uint8_t*>(pThis) + 0x10, &functor, *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pThis) + 8), 0x10);
    functor.m_o0 = &DAT_142c496c8;
    uint8_t* elem = *reinterpret_cast<uint8_t**>(pThis) + static_cast<uint64_t>(idx) * 0x10;
    if (elem) {
        FUN_141b41d70(elem, a2);
        *reinterpret_cast<uint64_t*>(elem + 8) = *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(a2) + 8);
    }
    return idx;
}
}   // namespace f4m_141b62820

// @f4 0x141b628b0
namespace f4m_141b628b0 {
struct BTar_ArchiveInfo_FileInfo;  // BTar::ArchiveInfo::FileInfo

// BSTArray<BTar::ArchiveInfo::FileInfo, BSTArrayHeapAllocator>
struct BTar_ArchiveInfo_FileInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BTar_ArchiveInfo_FileInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BTar::ArchiveInfo::FileInfo) */);
}
}   // namespace f4m_141b628b0

// @f4 0x141b628f0
namespace f4m_141b628f0 {
extern "C" void FUN_141b41e60(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_141b628f0(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_141b41e60(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_141b628f0

// @f4 0x141b62960
namespace f4m_141b62960 {
void FUN_141b41e60(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void FUN_141b62960(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_141b41e60(entry);
        ++entry;
    }
}
}   // namespace f4m_141b62960

// @f4 0x141b629c0
namespace f4m_141b629c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141b629c0(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b629c0

// @f4 0x141b62a60
namespace f4m_141b62a60 {
// src: RTTI (BSSystemFileStorage vtable; BSStorage base). Opens the system file and records what the storage can
// do: read for access modes 0/1, write for modes 1/2, and whether the open succeeded (no error bits set).

class BSSystemFile;
BSSystemFile* FUN_141b46f50(BSSystemFile* file, const char* path, uint32_t accessMode, uint32_t openMode,
                            bool truncate, size_t bufferSize, bool unknown) throw();

class BSSystemFile
{
public:
    BSSystemFile(const char* path, uint32_t accessMode, uint32_t openMode, bool truncate, size_t bufferSize,
                 bool unknown)
    {
        FUN_141b46f50(this, path, accessMode, openMode, truncate, bufferSize, unknown);
    }

    uint32_t flags;   // 00: error code in the low 30 bits
    char unk04[0x10 - 0x04];
};

// src: RTTI (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class BSStreamBuffer;

template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : ptr(0) {}
    T* ptr;
};

// src: RTTI (BSStorage)
class __declspec(novtable) BSStorage : public BSIntrusiveRefCounted
{
public:
    BSStorage() : prefersStreamBuffer(false) {}
    virtual ~BSStorage();

    BSTSmartPointer<BSStreamBuffer> streamBuffer;   // 10
    bool prefersStreamBuffer;                       // 18
};

// src: RTTI (BSSystemFileStorage)
class BSSystemFileStorage : public BSStorage
{
public:
    BSSystemFileStorage(const char* path, uint32_t accessMode, uint32_t openMode);
    virtual ~BSSystemFileStorage();

    BSSystemFile file;        // 20
    bool canRead;             // 30
    bool canWrite;            // 31
    bool opened;              // 32
};

BSSystemFileStorage::BSSystemFileStorage(const char* path, uint32_t accessMode, uint32_t openMode)
    : file(path, accessMode, openMode, false, 0, false)
{
    canRead = accessMode <= 1;
    canWrite = accessMode - 1 <= 1;
    opened = (file.flags & 0x3fffffff) == 0;
}
}   // namespace f4m_141b62a60

// @f4 0x141b62ae0
namespace f4m_141b62ae0 {
struct Member20
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
};
extern void* DAT_142e10490[];
void FUN_141b46fa0(void* apThis);
void FUN_141b58ea0(Object* apThis);

void FUN_141b62ae0(Object* apThis)
{
	apThis->pVtable = DAT_142e10490;
	FUN_141b46fa0(&apThis->k20);
	FUN_141b58ea0(apThis);
}
}   // namespace f4m_141b62ae0

// @f4 0x141b62b10
namespace f4m_141b62b10 {
// src: reasoned layout from this function
struct Object_141b62b10 {
    char unk00[0x20];
    unsigned int count;  // 20
    char unk24[0xe];
    bool active;         // 32
};

// src: reasoned; true when active and the 30-bit count is zero. Name unknown.
bool FUN_141b62b10(const Object_141b62b10* object)
{
    return object->active && (object->count & 0x3fffffff) == 0;
}
}   // namespace f4m_141b62b10

// @f4 0x141b62b30
namespace f4m_141b62b30 {
struct Object
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
    uint8_t unknown024[0xe];
    uint8_t unknown032;
};

extern "C" uint32_t FUN_141b47b00(uint32_t* flags, uint64_t* result);

uint64_t FUN_141b62b30(Object* object)
{
    uint64_t result = 0;
    if (object->unknown032 != 0)
    {
        uint32_t value = FUN_141b47b00(&object->unknown020, &result);
        object->unknown020 &= 0x80000000;
        object->unknown020 |= value;
        if (value == 0)
        {
            object->unknown032 = 1;
            return result;
        }
    }
    object->unknown032 = 0;
    return result;
}
}   // namespace f4m_141b62b30

// @f4 0x141b62b90
namespace f4m_141b62b90 {
enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct ArrayHdr_141b62b90 {
    int capacityAndFlags;
};

struct Storage_141b62b90 {
    char pad0[0x20];
    ArrayHdr_141b62b90 hdr;
    char pad[0xe];
    bool active;

    void* FUN_141b62b90();
};

uint32_t FUN_141b47a60(ArrayHdr_141b62b90* array, int a, int b, void** out);

void* Storage_141b62b90::FUN_141b62b90()
{
    void* out = 0;
    if (active) {
        uint32_t n = FUN_141b47a60(&hdr, 0, 1, &out);
        hdr.capacityAndFlags &= DONT_DEALLOCATE_FLAG;
        hdr.capacityAndFlags |= n;
        if (n == 0) {
            active = true;
            return out;
        }
    }
    active = false;
    return out;
}
}   // namespace f4m_141b62b90

// @f4 0x141b62bf0
namespace f4m_141b62bf0 {
namespace BSStorageDefs
{
    enum ErrorCode { ERROR_NONE = 0, ERROR_FAILED = 1 };
    enum SeekMode { SEEK_BEGIN = 0, SEEK_CURRENT = 1, SEEK_END = 2 };
}

class BSStorage
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual BSStorageDefs::ErrorCode Seek(__int64 aOffset, BSStorageDefs::SeekMode aSeekMode) const;   // slot 3

    char pad08[0x18];
};

class BSSystemFile
{
public:
    enum ErrorCode { ERR_NONE = 0 };
    enum SeekMode { FROM_BEGIN = 0, FROM_CURRENT = 1, FROM_END = 2 };

    ErrorCode Seek(__int64 aOffset, SeekMode aMode, unsigned __int64& arNewPosition) const throw()
    {
        ErrorCode err = DoSeek(aOffset, aMode, arNewPosition);
        uiFlags = (uiFlags & 0x80000000) | err;
        return err;
    }

    mutable uint32_t uiFlags;
    void* hFile;

private:
    ErrorCode DoSeek(__int64 aOffset, SeekMode aMode, unsigned __int64& arNewPosition) const throw();
};

class BSSystemFileStorage : public BSStorage
{
public:
    virtual BSStorageDefs::ErrorCode Seek(__int64 aOffset, BSStorageDefs::SeekMode aSeekMode) const;

    BSSystemFile TheFile;               // 0x20
    const bool ReadSupported;           // 0x30
    const bool WriteSupported;          // 0x31
    mutable bool FileIsGood;            // 0x32
};

// src: PC_PDB_2019 0x141b62bf0
BSStorageDefs::ErrorCode BSSystemFileStorage::Seek(__int64 aOffset, BSStorageDefs::SeekMode aSeekMode) const
{
    BSSystemFile::SeekMode mode = BSSystemFile::FROM_BEGIN;
    switch (aSeekMode)
    {
    case BSStorageDefs::SEEK_BEGIN:
        mode = BSSystemFile::FROM_BEGIN;
        break;
    case BSStorageDefs::SEEK_CURRENT:
        mode = BSSystemFile::FROM_CURRENT;
        break;
    case BSStorageDefs::SEEK_END:
        mode = BSSystemFile::FROM_END;
        break;
    }
    unsigned __int64 newPosition = 0;
    BSSystemFile::ErrorCode err = TheFile.Seek(aOffset, mode, newPosition);
    FileIsGood = FileIsGood && err == BSSystemFile::ERR_NONE;
    return FileIsGood ? BSStorageDefs::ERROR_NONE : BSStorageDefs::ERROR_FAILED;
}
}   // namespace f4m_141b62bf0

// @f4 0x141b62c80
namespace f4m_141b62c80 {
struct FileStorage_141b62c80 {
    char pad0[0x18];
    uint32_t flags;
    char pad24[0xc];
    uint8_t enabled;
    uint8_t pad31;
    uint8_t ok;

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual uint32_t Write(uint64_t size, const void* buf);
};

uint32_t FUN_141b477e0(uint32_t* flags, const void* buf, uint64_t size, uint64_t* done);

uint32_t FileStorage_141b62c80::Write(uint64_t size, const void* buf)
{
    if (enabled) {
        uint8_t stop = 0;
        uint64_t done = 0;
        while (size != 0) {
            if (!ok || stop)
                break;
            uint32_t r = FUN_141b477e0(&flags, (const char*)buf + done, size, &done);
            flags = (flags & 0x80000000) | r;
            ok = r == 0;
            if (done == 0)
                stop = 1;
            size -= done;
        }
        if (!ok || stop)
            return 1;
        return 0;
    }
    return 2;
}
}   // namespace f4m_141b62c80

// @f4 0x141b62df0
namespace f4m_141b62df0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e10490[];
void FUN_141b46fa0(void* ptr);
void FUN_141b58ea0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141b62df0(void** self, uint32_t flags) {
    self[0] = DAT_142e10490;
    FUN_141b46fa0(reinterpret_cast<uint8_t*>(self) + 32);
    FUN_141b58ea0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b62df0

// @f4 0x141b62e60
namespace f4m_141b62e60 {
extern "C" void FUN_141b63b90(void* self);
extern "C" void* DAT_145a6bda0;

struct Cls_141b62e60 {
    uint8_t unk00[8];
    void** data;
    uint32_t count;
};

extern "C" Cls_141b62e60* FUN_141b62e60(Cls_141b62e60* self, uint32_t count)
{
    DAT_145a6bda0 = self;
    self->count = count;
    self->data = nullptr;
    FUN_141b63b90(&self->data);
    for (uint32_t i = 0; i < self->count; ++i) {
        self->data[i] = nullptr;
    }
    return self;
}
}   // namespace f4m_141b62e60

// @f4 0x141b62ec0
namespace f4m_141b62ec0 {
struct Local8;
struct Object;

struct Local8
{
	char pad00[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_145a6bda0;
void FUN_141b636e0(Object*, void*);
void FUN_141b0f450(void*, void*);

void FUN_141b62ec0(Object* apThis)
{
	Local8 kLocal8;
	FUN_141b636e0(apThis, &kLocal8);
	unsigned __int64 v0 = apThis->u8;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u8 = 0;
	DAT_145a6bda0 = 0;
	return;
	}
	DAT_145a6bda0 = 0;
}
}   // namespace f4m_141b62ec0

// @f4 0x141b62f40
namespace f4m_141b62f40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
void* FUN_141b0efd0(void* allocator, uint32_t size, uint32_t flags, uint32_t extra);
void FUN_141b0f450(void* a, void* b);
void* FUN_141b63910(void* object, uint32_t arg);
}

struct ObjectArray {
    uint32_t count;
    void** items;
};

void FUN_141b62f40(ObjectArray* array, uint32_t index, uint32_t arg) {
    void** slot = &array->items[index];
    uint32_t savedArg = arg;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* object = FUN_141b0efd0(&DAT_1438cc980, 16, 0, 0);
    if (object) {
        *slot = FUN_141b63910(object, savedArg);
    } else {
        *slot = nullptr;
    }
}
}   // namespace f4m_141b62f40

// @f4 0x141b62fc0
namespace f4m_141b62fc0 {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* event);

struct EventGroup_141b62fc0
{
    void**   events; // 0x00
    uint32_t count;  // 0x08
};

struct Owner_141b62fc0
{
    void FUN_141b62fc0();

    uint64_t               unk00;
    EventGroup_141b62fc0** groups;     // 0x08
    uint32_t               groupCount; // 0x10
};

// Resets every event of every group.
void Owner_141b62fc0::FUN_141b62fc0()
{
    for (uint32_t i = 0; i < groupCount; ++i)
    {
        EventGroup_141b62fc0* group = groups[i];
        if (group)
        {
            for (uint32_t j = 0; j < group->count; ++j)
            {
                ResetEvent(group->events[j]);
            }
        }
    }
}
}   // namespace f4m_141b62fc0
