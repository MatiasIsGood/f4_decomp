// src/f4staging/f4blk_141b80000_d_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141b8d010
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141b8d010 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141b109b0, 0x141b10c00
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: reasoned name (RAII write-lock guard for BSReadWriteLock)
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) {
        pLock->LockForWrite();
    }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 0x141b10740
namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiInit);
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObj) {
        apObj->IncRef();
    }
    static void Release(T* apObj) {
        if (apObj->DecRef() == 0) {
            apObj->~T();
            MemoryManager::Instance().Deallocate(apObj, false);
        }
    }
};

template <class T, template <class> class TPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apObj = 0) : pPtr(apObj) {}

    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage {};

template <class TKey>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const TKey& arKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(TKey), 0);
        return uiHash;
    }
};

template <class TKey, class TValue, template <class, class> class TStorage>
struct BSTScatterTableEntry {};

template <class TEntry>
struct BSTScatterTableHeapAllocator {};

template <
    class TKey,
    class TValue,
    template <class, class> class TStorage,
    class THashPolicy,
    class TAllocator,
    unsigned int TInitialSize>
struct BSTScatterTableTraits {
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef THashPolicy HashPolicy;
    typedef BSTScatterTableEntry<TKey, TValue, TStorage> EntryType;
};

template <class TTraits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {};

    template <class TFunctor>
    bool SetAt(
        typename TTraits::EntryType* apEntries,
        unsigned int auiHash,
        const typename TTraits::KeyType& arKey,
        const typename TTraits::ValueType& arValue,
        TFunctor& arFunctor);
};

template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits> {
public:
    typedef BSTScatterTableKernel<TTraits> Kernel;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    __forceinline bool SetAt(const KeyType& arKey, const ValueType& arValue) {
        unsigned int uiHash = typename TTraits::HashPolicy()(arKey);
        typename Kernel::NoOpPreviousValueFunctor kNoOp;
        bool bInserted;
        while (!(bInserted = Kernel::SetAt(pEntries, uiHash, arKey, arValue, kNoOp))) {
            Rehash();
        }
        return bInserted;
    }

    uint8_t cPad00[0x20];
    EntryType* pEntries; // 0x20

private:
    void Rehash();
};

namespace BSResource {

// src: PC_PDB_2019 0x141b8d010
struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

// src: PC_PDB_2019 0x141b8d4e0
class MemoryFileBuffer {
public:
    void IncRef() {
        _InterlockedIncrement(&uiRefCount);
    }
    long DecRef() {
        return _InterlockedDecrement(&uiRefCount);
    }
    void* GetData() {
        return cData;
    }

    long uiRefCount;     // 0x00
    uint32_t uiPad04;    // 0x04
    uint64_t uiSize;     // 0x08
    BSFixedString kName; // 0x10
    uint8_t cData[1];    // 0x18
};

MemoryFileBuffer* MkBuffer(uint64_t auiSize, const BSFixedString& arName);

// src: PC_PDB_2019 0x141b8d010
class Stream {
public:
    virtual ~Stream();
    virtual uint32_t DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual uint64_t DoGetKey(void*) const = 0;
    virtual uint32_t DoGetInfo(void*) = 0;
    virtual void DoClone(BSTSmartPointer<Stream>&) const = 0;
    virtual uint32_t DoRead(void* apBuffer, uint64_t auiToRead, uint64_t& arRead) const = 0;
    virtual uint32_t DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const = 0;
    virtual uint32_t DoWrite(const void*, uint64_t, uint64_t&) const = 0;
    virtual uint32_t DoSeek(uint64_t auiOffset, uint32_t aeMode, uint64_t& arPos) const = 0;

    uint32_t uiTotalSize; // 0x08
    uint32_t uiFlags;     // 0x0c
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        ID,
        BSTSmartPointer<MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount>,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<ID>,
        BSTScatterTableHeapAllocator<
            BSTScatterTableEntry<
                ID,
                BSTSmartPointer<MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount>,
                BSTScatterTableDefaultKVStorage> >,
        8> >
    MemoryFileTable;

// src: PC_PDB_2019 0x141b8d010
class MemoryFileLocation {
public:
    bool Install(
        const ID& arID,
        const BSFixedString& arName,
        const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream);

    uint8_t cPad00[0x18];
    MemoryFileTable kTable; // 0x18
    BSReadWriteLock kLock;  // 0x40
};

// src: PC_PDB_2019 0x141b8d010
bool MemoryFileLocation::Install(
    const ID& arID,
    const BSFixedString& arName,
    const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream) {
    bool bRet = false;
    uint64_t uiTotalSize = arStream->uiTotalSize;
    if (uiTotalSize) {
        MemoryFileBuffer* pBuffer = MkBuffer(uiTotalSize, arName);
        BSTSmartPointer<MemoryFileBuffer> spBuffer(pBuffer);
        if (pBuffer) {
            pBuffer->IncRef();
        }
        uint64_t uiPos = 0;
        if (arStream->DoSeek(0, 0, uiPos) == 0 && (arStream->uiFlags & 1) == 0 &&
            arStream->DoRead(pBuffer->GetData(), uiTotalSize, uiPos) == 0) {
            BSAutoWriteLock kLockGuard(kLock);
            bRet = kTable.SetAt(arID, spBuffer);
        }
        if (pBuffer && pBuffer->DecRef() == 0) {
            pBuffer->~MemoryFileBuffer();
            MemoryManager::Instance().Deallocate(pBuffer, false);
        }
    }
    return bRet;
}

} // namespace BSResource
}   // namespace f4m_141b8d010
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
