// src/f4staging/f4blk_141b40000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>

// @f4 0x141b4c6b0
namespace f4m_141b4c6b0 {
// src: PC_PDB_2019 0x141b4c6b0

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    int32_t iLock;
};

// Holds a write lock on a BSReadWriteLock for the lifetime of the scope.
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

private:
    BSReadWriteLock* pLock;
};

class BSCriticalSection {
public:
    CRITICAL_SECTION kSection;
};

// Holds a BSCriticalSection for the lifetime of the scope.
class BSAutoCriticalSection {
public:
    explicit BSAutoCriticalSection(BSCriticalSection* apSection) : pSection(apSection) {
        EnterCriticalSection(&pSection->kSection);
    }
    ~BSAutoCriticalSection() {
        if (pSection) {
            LeaveCriticalSection(&pSection->kSection);
        }
    }

private:
    BSCriticalSection* pSection;
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MIN_SIZE>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase {
protected:
    template <class T>
    bool SetAtIfNotPresentImpl(const BSFixedString& arKey, const T& arValue, T& arFoundValue);

public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
};

typedef BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    PathTableTraits;

// The hash map of registered paths; its scatter table follows an 8-byte header.
class PathHashMap : public BSTScatterTableBase<PathTableTraits> {
public:
    bool SetAtIfNotPresent(const BSFixedString& arKey, unsigned int& arValue) {
        return SetAtIfNotPresentImpl(arKey, arValue, arValue);
    }
};

class BSTArrayUInt64 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void PushBack(const uint64_t& arValue) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        const uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(uint64_t));
        if (uiIndex != 0xFFFFFFFF) {
            new (&static_cast<uint64_t*>(data)[uiIndex]) uint64_t(arValue);
        }
    }
};

namespace BSSystemFileStreamer {
struct ID {
    unsigned int uiID;
};

class Streamer {
public:
    void RegisterPath(ID& arID, const BSFixedString& arPath);

    void* pUnknown00;
    void* pUnknown08;          // 0x08 RegisteredPaths header
    PathHashMap RegisteredPaths;   // 0x10 scatter table
    BSTArrayUInt64 FileVersionA;  // 0x38
    BSReadWriteLock FileVersionProtect;  // 0x50
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    BSCriticalSection RegisterProtect;  // 0x130
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    unsigned int uiCurrentID;  // 0x268
    unsigned int ThreadEventTls;
    unsigned int HotEntryCount;
    volatile bool bRun;  // 0x274
    volatile bool bEnabled;  // 0x275
    volatile bool bSignaledForWait;
};
}  // namespace BSSystemFileStreamer

static_assert(sizeof(BSSystemFileStreamer::Streamer) == 0x278, "Streamer size");

// Gives arPath the next file ID (up to 0x8000) and a fresh version slot, unless it is already registered.
void BSSystemFileStreamer::Streamer::RegisterPath(ID& arID, const BSFixedString& arPath) {
    if (bEnabled) {
        BSAutoCriticalSection kLock(&RegisterProtect);
        const unsigned int uiID = uiCurrentID;
        if (uiID < 0x8000) {
            arID.uiID = uiID;
            if (RegisteredPaths.SetAtIfNotPresent(arPath, arID.uiID)) {
                ScopedMemoryContext kContext(0xa);
                BSAutoWriteLock kWriteLock(&FileVersionProtect);
                FileVersionA.PushBack(0xFFFFFFFFFFFFFFFF);
                ++uiCurrentID;
            }
        }
    }
}
}   // namespace f4m_141b4c6b0
