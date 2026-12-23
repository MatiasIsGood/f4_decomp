// src/f4staging/f4blk_141b80000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>

// @f4 0x141b83860
namespace f4m_141b83860 {
namespace BSResource
{
// src: PC_PDB_2019 (BSResource::Location, 0x10 bytes: vtable, bMounted); slots 1 and 2 named from the GlobalLocations
// vtable 0x142e13858 (DoMount 0x141b81d70, DoUnmount 0x141b81fc0)
class Location
{
public:
    virtual ~Location();
    virtual int DoMount();      // slot 1 (+0x08)
    virtual void DoUnmount();   // slot 2 (+0x10)

    bool bMounted;              // 0x08
};

namespace
{
// src: PC_PDB_2019 (GlobalLocations; the list node type is GlobalLocations::Entry, from ClearList 0x141b81540);
// only the members used here are named
class GlobalLocations : public Location
{
public:
    // src: reasoned layout (a registered location and the next entry)
    struct Entry
    {
        Entry* pNext;           // 0x00
        Location* pLocation;    // 0x08
    };

    void Unregister(Location* apLocation);

    unsigned char pad_0010[0x4];
    BSSpinLock kLock;           // 0x14
    unsigned char pad_001c[0x4];
    Entry* pEntries;            // 0x20 (reasoned name: the registered list)
    Entry* pPending;            // 0x28 (reasoned name)
    Entry* pFreeEntries;        // 0x30 (reasoned name: removed entries are kept for reuse)
};

// Removes a location from the registered list, keeps its entry on the free list and unmounts it when it is mounted.
// src: PC_PDB_2019 0x141b83860
void GlobalLocations::Unregister(Location* apLocation)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    // Q14: the done flag is tested first in the loop condition (keeps the game's top-tested walk)
    bool bDone = false;
    Entry** ppLink = &pEntries;
    while (!bDone && *ppLink)
    {
        Entry* pEntry = *ppLink;
        if (pEntry->pLocation == apLocation)
        {
            *ppLink = pEntry->pNext;
            pEntry->pNext = pFreeEntries;
            pFreeEntries = pEntry;
            if (pEntry->pLocation->bMounted)
                pEntry->pLocation->DoUnmount();
            bDone = true;
        }
        else
        {
            ppLink = &pEntry->pNext;
        }
    }
}
}
}
}   // namespace f4m_141b83860

// @f4 0x141b83bb0
namespace f4m_141b83bb0 {
// src: PC_PDB_2019 0x141b83bb0

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();
    const char* QString() const;

    const char* pData;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apObject);

    T* pPtr;
};

namespace BSResource {

enum ErrorCode {
    RC_OK = 0,
    RC_NOT_EXIST = 1
};

class Stream {
public:
    virtual ~Stream();
};

class Location {
public:
    virtual ~Location();

    bool bMounted;
};

class LooseFileLocation;

// The stream over one loose file.
class LooseFileStream_FUN_141b85410 : public Stream {
public:
    LooseFileStream_FUN_141b85410(const BSFixedString& arPrefix, const BSFixedString& arDirName, const BSFixedString& arFileName, uint32_t auiTotalSize, bool abWritable, Location* apLocation);

    char pad08[0x58];
};

class LooseFileLocation : public Location {
public:
    ErrorCode CreateStreamFromNames(const char* apDirName, const char* apFileName, BSTSmartPointer<Stream>& apResult, Location*& arpLocation, bool abWritable);

protected:
    static bool FileExists(const char* apPath, uint32_t& auiSize);

public:
    BSFixedString Prefix;
    uint32_t uiMinimumAsyncPacketSize;
    bool bAsyncSupported;
};

ErrorCode LooseFileLocation::CreateStreamFromNames(const char* apDirName, const char* apFileName, BSTSmartPointer<Stream>& apResult, Location*& arpLocation, bool abWritable)
{
    uint32_t uitotalSize = 0;
    char path[260];
    const char* pPrefix = Prefix.QString();
    path[0] = '\0';
    if (pPrefix)
        strcat_s(path, sizeof(path), pPrefix);
    if (apDirName)
        strcat_s(path, sizeof(path), apDirName);
    if (apFileName)
        strcat_s(path, sizeof(path), apFileName);
    ErrorCode eResult = RC_NOT_EXIST;
    if (abWritable || FileExists(path, uitotalSize)) {
        MemoryContextScope context(9);
        Stream* pStream = new (MemoryManager::GetSingleton().Allocate(sizeof(LooseFileStream_FUN_141b85410), 0, false))
            LooseFileStream_FUN_141b85410(BSFixedString(Prefix), BSFixedString(apDirName), BSFixedString(apFileName), uitotalSize, abWritable, this);
        apResult = pStream;
        arpLocation = this;
        eResult = RC_OK;
    }
    return eResult;
}

}
}   // namespace f4m_141b83bb0

// @f4 0x141b83dd0
namespace f4m_141b83dd0 {
// src: PC_PDB_2019 0x141b83dd0

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();
    const char* QString() const;

    const char* pData;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apObject);

    T* pPtr;
};

namespace BSResource {

enum ErrorCode {
    RC_OK = 0,
    RC_NOT_EXIST = 1,
    RC_UNSUPPORTED = 8
};

class Stream {
public:
    virtual ~Stream();
};

class AsyncStream {
public:
    virtual ~AsyncStream();
};

class Location {
public:
    virtual ~Location();

    bool bMounted;
};

class LooseFileLocation;

// The asynchronous stream over one loose file.
class LooseFileAsyncStream_FUN_141b85220 : public AsyncStream {
public:
    LooseFileAsyncStream_FUN_141b85220(const BSFixedString& arPrefix, const BSFixedString& arDirName, const BSFixedString& arFileName, uint32_t auiTotalSize, bool abWritable, Location* apLocation);

    char pad08[0xb8];
};

class LooseFileLocation : public Location {
public:
    ErrorCode CreateAsyncStreamFromNames(const char* apDirName, const char* apFileName, BSTSmartPointer<AsyncStream>& arspResult, Location*& arpLocation, bool abWritable);

protected:
    static bool FileExists(const char* apPath, uint32_t& auiSize);

public:
    BSFixedString Prefix;
    uint32_t uiMinimumAsyncPacketSize;
    bool bAsyncSupported;
};

ErrorCode LooseFileLocation::CreateAsyncStreamFromNames(const char* apDirName, const char* apFileName, BSTSmartPointer<AsyncStream>& arspResult, Location*& arpLocation, bool abWritable)
{
    ErrorCode eResult = RC_UNSUPPORTED;
    if (bAsyncSupported) {
        uint32_t uitotalSize = 0;
        char path[260];
        const char* pPrefix = Prefix.QString();
        path[0] = '\0';
        if (pPrefix)
            strcat_s(path, sizeof(path), pPrefix);
        if (apDirName)
            strcat_s(path, sizeof(path), apDirName);
        if (apFileName)
            strcat_s(path, sizeof(path), apFileName);
        bool bexists = true;
        if (!abWritable)
            bexists = FileExists(path, uitotalSize);
        if (bexists != true) {
            if (!bexists)
                eResult = RC_NOT_EXIST;
        } else {
            MemoryContextScope context(9);
            AsyncStream* pStream = new (MemoryManager::GetSingleton().Allocate(sizeof(LooseFileAsyncStream_FUN_141b85220), 0, false))
                LooseFileAsyncStream_FUN_141b85220(BSFixedString(Prefix), BSFixedString(apDirName), BSFixedString(apFileName), uitotalSize, abWritable, this);
            arspResult = pStream;
            arpLocation = this;
            eResult = RC_OK;
        }
    }
    return eResult;
}

}
}   // namespace f4m_141b83dd0
