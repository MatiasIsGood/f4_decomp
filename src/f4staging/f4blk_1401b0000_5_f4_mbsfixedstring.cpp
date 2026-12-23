// src/f4staging/f4blk_1401b0000_5_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x1401b5780
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1401b5780 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : unsigned { Success = 0 };
enum class SeekMode : unsigned;
struct Info;
class StreamBase {
  public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual unsigned long long DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info &) const;
    unsigned totalSize;
    long flags;
};
class Stream : public StreamBase {
  public:
    virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual ErrorCode DoRead(void *, size_t, size_t &) const = 0;
    virtual ErrorCode DoReadAt(void *, size_t, size_t, size_t &) const;
    virtual ErrorCode DoWrite(const void *, size_t, size_t &) const = 0;
    virtual ErrorCode DoSeek(long long, SeekMode, size_t &) const = 0;
    bool Open(bool eager) {
        long mode = eager ? 14 : 10;
        long before;
        do {
            before = flags;
        } while (_InterlockedCompareExchange(&flags, before | mode, before) != before);
        return DoOpen() == ErrorCode::Success;
    }
    bool Read(void *destination, size_t length, size_t &actual) {
        return !(flags & 1) && DoRead(destination, length, actual) == ErrorCode::Success && actual == length;
    }
    void Close() {
        long before;
        do {
            before = flags;
        } while (_InterlockedCompareExchange(&flags, before & ~14L, before) != before);
        DoClose();
    }
    void Release() {
        long observed = flags, previous, next;
        do {
            previous = observed;
            next = previous - 0x1000;
            observed = _InterlockedCompareExchange(&flags, next, previous);
        } while (observed != previous);
        if (!(next & 0xfffff000u))
            delete this;
    }
};
} // namespace BSResource
template <> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
  public:
    BSResource::Stream *stream;
    BSTSmartPointer() : stream(0) {}
    void reset() {
        BSResource::Stream *old = stream;
        if (old) {
            stream = 0;
            old->Release();
        }
    }
    ~BSTSmartPointer() {
        if (stream)
            stream->Release();
    }
};
namespace BSResource {
class Location;
ErrorCode GetOrCreateStream(const char *, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> &, bool,
                            Location *);
}

extern const char DAT_142c5d008[];
extern int BSsprintf(char *, size_t, const char *, ...);
extern const char *DAT_1436d4b40, *DAT_1436d9520;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern const char DAT_142c4bb83[];
inline const BSFixedString &BSShaderDataEmptyPath() {
    static BSFixedString empty(DAT_142c4bb83);
    return empty;
}
class BSFixedStringCS {
  public:
    BSFixedStringCS();
    BSFixedStringCS(const BSFixedStringCS &);
    ~BSFixedStringCS();
    BSFixedStringCS &operator=(const BSFixedStringCS &);
    BSFixedStringCS &operator<<(const char *);
    BSStringPool::Entry *pData;
};
extern bool FUN_1401b4490(BSFixedStringCS &, unsigned);
extern bool DAT_1436d95f8;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}
struct StringEntry {
    unsigned key;
    BSFixedStringCS value;
    StringEntry *next;
    StringEntry(unsigned id, const BSFixedStringCS &text, StringEntry *successor)
        : key(id), value(text), next(successor) {}
};
extern StringEntry DAT_1436d9610;
struct StringScatterTable {
    unsigned allocatorState, capacity, freeCount, freeIndex;
    StringEntry *sentinel;
    void *allocator;
    StringEntry *entries;
    void FUN_1401b7880(unsigned);
    void FUN_1401b7540();
    StringScatterTable() : capacity(0), freeCount(0), freeIndex(0), sentinel(&DAT_1436d9610), entries(0) {}
    static __forceinline void construct(StringEntry &entry, unsigned key, const BSFixedStringCS &value,
                                        StringEntry *next) {
        new (&entry) StringEntry(key, value, next);
    }
    static __forceinline unsigned Hash(const unsigned &key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }
    __forceinline unsigned HashToIndex(unsigned auiHashValue) const { return auiHashValue & (capacity - 1u); }
    __forceinline StringEntry *HashToEntry(StringEntry *apTable, unsigned auiHashValue) const {
        return &apTable[HashToIndex(auiHashValue)];
    }
    __forceinline bool SetAtImpl(const unsigned &aKey, const BSFixedStringCS &aValue) {
        const unsigned hashValue = Hash(aKey);
        while (!SetAt(entries, hashValue, aKey, aValue))
            FUN_1401b7540();
        return true;
    }
    __forceinline bool SetAt(StringEntry *table, unsigned hashValue, const unsigned &key,
                             const BSFixedStringCS &value) {
        if (table) {
            const unsigned mask = capacity - 1;
            StringEntry *bucket = HashToEntry(table, hashValue);
            if (!bucket->next) {
                construct(*bucket, key, value, sentinel);
                --freeCount;
                return true;
            }
            StringEntry *entry = bucket;
            do {
                if (entry->key == key) {
                    entry->value = value;
                    return true;
                }
                entry = entry->next;
            } while (entry != sentinel);
            StringEntry *freeEntry = 0;
            const unsigned available = freeCount;
            if (!available)
                return false;
            while (!freeEntry) {
                freeIndex = (freeIndex - 1) & mask;
                if (!table[freeIndex].next)
                    freeEntry = &table[freeIndex];
            }
            freeCount = available - 1;
            StringEntry *previous = HashToEntry(table, Hash(bucket->key));
            if (bucket == previous) {
                construct(*freeEntry, key, value, bucket->next);
                bucket->next = freeEntry;
            } else {
                while (previous->next != bucket)
                    previous = previous->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                previous->next = freeEntry;
                construct(*bucket, key, value, sentinel);
            }
            return true;
        }
        return false;
    }
};
namespace {
struct PersistentStringInfo {
    void *owner;
    StringScatterTable strings;
    BSFixedString fileName;
    PersistentStringInfo(const char *apFilename, const char *apStringsFileExt);
};
}
struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 97; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
};
struct StringDirectoryEntry {
    unsigned id, offset;
};

// src: PC_PDB_2019 0x1401b5780
PersistentStringInfo::PersistentStringInfo(const char *apFilename, const char *apStringsFileExt)
    : fileName(BSShaderDataEmptyPath()) {
    const char *language = DAT_1436d4b40;
    ScopedMemoryContext context;
    char stem[260], path[260];
    const char *stemName = apFilename;
    const char *dot = strrchr(stemName, '.');
    if (dot) {
        size_t length = dot - apFilename;
        strncpy_s(stem, length + 1, apFilename, length);
        stem[length] = 0;
        stemName = stem;
    }
    BSsprintf(path, sizeof(path), DAT_142c5d008, DAT_1436d9520, stemName, language, apStringsFileExt);
    fileName << path;
    unsigned count = 0, size = 0;
    size_t actual = 0;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> handle;
    if (BSResource::GetOrCreateStream(path, handle, false, 0) == BSResource::ErrorCode::Success &&
        handle.stream->Open(true) && handle.stream->Read(&count, sizeof(count), actual))
        handle.stream->Read(&size, sizeof(size), actual);
    strings.FUN_1401b7880(count);
    unsigned directorySize = count * unsigned(sizeof(StringDirectoryEntry));
    MemoryManager::AutoScrapBuffer directoryBuffer(directorySize, 8);
    StringDirectoryEntry *directory = static_cast<StringDirectoryEntry *>(directoryBuffer.pPtr);
    handle.stream->Read(directory, directorySize, actual);
    MemoryManager::AutoScrapBuffer textBuffer(size, 8);
    const char *text = static_cast<const char *>(textBuffer.pPtr);
    handle.stream->Read(textBuffer.pPtr, size, actual);
    handle.stream->Close();
    handle.reset();
    for (unsigned i = 0; i < count; ++i) {
        unsigned id = directory[i].id;
        unsigned offset = directory[i].offset;
        BSFixedStringCS value;
        value << (text + offset);
        if (DAT_1436d95f8)
            FUN_1401b4490(value, id);
        strings.SetAtImpl(id, value);
    }
}
}   // namespace f4m_1401b5780
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
