// src/f4staging/f4blk_140110000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <string.h>
#include <windows.h>
#include "BSSimpleList.h"
#include <new>

// @f4 0x14011a350
namespace f4m_14011a350 {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    H handle;
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static void Destroy(const BSPointerHandle<T>& h);
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    char pad[0x20];
    BSHandleRefObject handleRef;
    BSPointerHandle<TESObjectREFR> GetHandle();
};

extern TESObjectREFR* DAT_1458d31b8;

struct ContextGuard
{
    uint32_t prev;
    ContextGuard(uint32_t c) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~ContextGuard() { DAT_146a8c9c0 = prev; }
};

class TESDataHandler
{
public:
    void ClearBarterContainer();
};

// src: PC_PDB_2019 0x14011a350
void TESDataHandler::ClearBarterContainer()
{
    ContextGuard g(0x5f);
    if (DAT_1458d31b8)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(DAT_1458d31b8->GetHandle());
        TESObjectREFR* r = DAT_1458d31b8;
        if (r)
        {
            DAT_1458d31b8 = 0;
            r->handleRef.DecRefCount();
        }
    }
}
}   // namespace f4m_14011a350

// @f4 0x14011a3e0
namespace f4m_14011a3e0 {
class TESContainer;
class TESFaction;
class TESObjectREFR;
struct INSTANCE_FILTER;

extern uint32_t DAT_1438cce04;         // the null handle value
extern TESObjectREFR* DAT_1458d31b8;   // the reference whose container the barter items are gathered into

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult {
    STOP = 0,
    CONTINUE = 1
};
}

// src: reasoned names (form types)
enum {
    ARMO_ID = 29,
    BOOK_ID = 30,
    CONT_ID = 31,
    INGR_ID = 33,
    LIGH_ID = 34,
    MISC_ID = 35,
    WEAP_ID = 43,
    AMMO_ID = 44,
    KEYM_ID = 47,
    ALCH_ID = 48
};

template <uint32_t BITS, uint32_t SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class BSIntrusiveRefCounted {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    long DecRefCount() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(NULL) {}

    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) {
        if (pPtr != NULL) {
            pPtr->IncRefCount();
        }
    }

    ~BSTSmartPointer() {
        T* pObject = pPtr;
        if (pObject && pObject->DecRefCount() == 0)
            delete pObject;
    }

    const BSTSmartPointer& operator=(T* apObject);

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class T, class RefCountPolicy>
const BSTSmartPointer<T, RefCountPolicy>& BSTSmartPointer<T, RefCountPolicy>::operator=(T* apObject) {
    if (pPtr != apObject) {
        T* pOld = pPtr;
        if (pOld && pOld->DecRefCount() == 0)
            delete pOld;
        pPtr = apObject;
        if (pPtr != NULL) {
            pPtr->IncRefCount();
        }
    }
    return *this;
}

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    ExtraDataList();
    ~ExtraDataList();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void DuplicateExtraListForContainer(ExtraDataList* apSource);
    void SetOriginalReferenceExtra(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    short GetCount() const;
    void RemoveOwnership();

    unsigned char unk004[0x24];
};

class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();
};

// src: PC_PDB_2019 (class name: BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<BarterFindFunctor>)
class BarterFindFunctor {
public:
    explicit BarterFindFunctor(TESObjectREFR* apRef)
        : pRef(apRef)
        , bFound(false)
        , hRef() {}

    TESObjectREFR* pRef;
    bool bFound;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
};

// The captures of the lambda TESObjectREFR::ForEachInventoryItem hands to TESContainer::ForEachContainerObject
// (the scratch item, then the caller's functor).
struct lambda_b1ab4beb7a5f150caef5d692df6a2650 {
    lambda_b1ab4beb7a5f150caef5d692df6a2650(BGSInventoryItem& aScratch, BarterFindFunctor& aFunctor)
        : rScratch(aScratch)
        , rFunctor(aFunctor) {}

    BGSInventoryItem& rScratch;
    BarterFindFunctor& rFunctor;
};

class TESContainer {
public:
    // TESContainer::ForEachContainerObject<lambda_b1ab4beb7a5f150caef5d692df6a2650> (named in the map; called by its
    // address name)
    BSContainer::ForEachResult FUN_140120d30(const lambda_b1ab4beb7a5f150caef5d692df6a2650& arFunctor);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& arFunctor) const;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

// Holds a lock for reading for its scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { arLock.LockForRead(); }

    ~BSAutoReadLock() {
        if (pLock != NULL) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};

class BGSInventoryList {
public:
    unsigned char unk00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data;   // 0x58
    float fCachedWeight;                                       // 0x70
    unsigned int hOwner;                                       // 0x74
    BSReadWriteLock rwLock;                                    // 0x78
};

// Only the member this function reads is placed.
class TESFaction : public TESForm {
public:
    unsigned char unk020[0xb0];
    TESObjectREFR* pMerchantContainer;   // 0xd0
};

class TESBoundObject : public TESForm {};

class TESObjectREFR : public TESForm {
public:
    void AddInventoryItem(
        TESBoundObject* apObject,
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra,
        unsigned int auiCount,
        TESObjectREFR* apOldOwner,
        const INSTANCE_FILTER* apFilter,
        const TESObjectREFR* apTransferTarget);
    void CopyInventoryList(TESObjectREFR* apDest, bool abCopyFlags, bool abUnknown) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    TESFaction* FUN_14047ed80();     // TESObjectREFR::GetOwnerAsFaction
    TESContainer* FUN_1404011f0();   // TESObjectREFR::HasContainer

    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    unsigned char unk020[0xc0];
    TESBoundObject* pObjectReference;   // 0xe0 (data.objectReference)
    unsigned char unk0e8[0x10];
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned char unk108[0x8];
};

// Only the member this function reads is placed.
class Actor : public TESObjectREFR {
public:
    unsigned char unk110[0x220];
    TESFaction* pVendorFaction;   // 0x330
};

class TESDataHandler {
public:
    // src: reasoned name (the reference the barter items are gathered into)
    static TESObjectREFR* GetBarterContainer() { return DAT_1458d31b8; }

    static bool FillBarterContainer(TESObjectREFR* apRef, __int64 aiFilterData);
};

// src: PC_PDB_2019 0x14011a3e0
bool TESDataHandler::FillBarterContainer(TESObjectREFR* apRef, __int64 aiFilterData) {
    if (aiFilterData != 0 && apRef != NULL) {
        if (!static_cast<bool>((apRef->iFormFlags >> 5) & 1u) &&
            !static_cast<bool>((apRef->iFormFlags >> 14) & 1u) &&
            !static_cast<bool>((apRef->iFormFlags >> 11) & 1u)) {
            TESFaction* pVendorFaction = reinterpret_cast<Actor*>(aiFilterData)->pVendorFaction;
            if (pVendorFaction != NULL &&
                apRef->FUN_14047ed80() == pVendorFaction &&
                apRef != pVendorFaction->pMerchantContainer) {
                BarterFindFunctor findRef(apRef);
                TESObjectREFR* pBarterCont = GetBarterContainer();
                BGSInventoryList* pInv = pBarterCont->pInventoryList;
                if (pInv != NULL) {
                    BSAutoReadLock lock(pInv->rwLock);
                    pInv->data.ForEach(findRef);
                } else {
                    TESContainer* pCont = pBarterCont->FUN_1404011f0();
                    if (pCont != NULL) {
                        pCont->FUN_140120d30(lambda_b1ab4beb7a5f150caef5d692df6a2650(BGSInventoryItem::GetScratchItem(), findRef));
                    }
                }

                if (!findRef.bFound) {
                    switch (apRef->pObjectReference->cFormType) {
                    case ARMO_ID:
                    case BOOK_ID:
                    case INGR_ID:
                    case LIGH_ID:
                    case MISC_ID:
                    case WEAP_ID:
                    case AMMO_ID:
                    case KEYM_ID:
                    case ALCH_ID:
                    case 143: {
                        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spnewExtra;
                        spnewExtra = new ExtraDataList();
                        spnewExtra->DuplicateExtraListForContainer(apRef->spExtraList);
                        spnewExtra->SetOriginalReferenceExtra(apRef->GetHandle());
                        spnewExtra->RemoveOwnership();
                        // Q14: the base object and the barter container are read through the
                        // inline accessors (the game reads all three after the smart-pointer argument's copy has begun).
                        GetBarterContainer()->AddInventoryItem(apRef->GetObjectReference(), spnewExtra,
                                                               apRef->spExtraList->GetCount(), NULL, NULL, NULL);
                        break;
                    }
                    case CONT_ID:
                        apRef->CopyInventoryList(GetBarterContainer(), true, true);
                        break;
                    }
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_14011a3e0

// @f4 0x14011a6f0
namespace f4m_14011a6f0 {
// The spin-then-sleep wait of the engine's spin locks (as in the verified 0x1427af460).
struct SpinWait
{
    unsigned int uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait()
    {
        if (uiSleepCount < 10000)
        {
            ++uiSleepCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019 (BSNonReentrantSpinLock, 4 bytes; Lock/Unlock as in the verified 0x1427af460)
struct BSNonReentrantSpinLock
{
    void Lock()
    {
        SpinWait spinWait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
        {
            spinWait.Wait();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    long uiLock;   // 0x00
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();
    virtual void DoOpen();
    virtual void DoClose();

    long QFlags() const { return lFlags; }

    void Close()
    {
        long current;
        do
        {
            current = lFlags;
        } while (_InterlockedCompareExchange(&lFlags, current & ~0xE, current) != current);
        DoClose();
    }

    void IncRef()
    {
        long current = lFlags;
        long previous;
        do
        {
            previous = current;
            current = _InterlockedCompareExchange(&lFlags, previous + RefCountStep, previous);
        } while (current != previous);
    }

    void DecRef()
    {
        long current = lFlags;
        long previous;
        long updated;
        do
        {
            previous = current;
            updated = previous - RefCountStep;
            current = _InterlockedCompareExchange(&lFlags, updated, previous);
        } while (current != previous);
        if (!(updated & RefCountMask))
            delete this;
    }

private:
    static const unsigned long RefCountStep = 0x1000;
    static const unsigned long RefCountMask = 0xfffff000;
    unsigned int uiTotalSize;
    long lFlags;
};
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPointer(0) {}
    ~BSTSmartPointer()
    {
        if (pPointer)
            pPointer->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPointer;
        T* pOld = pPointer;
        if (pNew != pOld)
        {
            if (pNew)
                pNew->IncRef();
            pPointer = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pPointer; }

    T* pPointer;
};

struct BSTScatterTableDefaultKVStorage
{
};
template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};
template <class E>
struct BSTScatterTableHeapAllocator
{
    unsigned __int64 uiPad;
    E* pEntries;
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class Storage, class Hash, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
    typedef Hash hasher;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::hasher
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor
    {
        AlwaysMatchExtractValueFunctor(value_type& arValue) : pValueStore(&arValue) {}
        bool operator()(const value_type& arValue)
        {
            *pValueStore = arValue;
            return true;
        }

        value_type* pValueStore;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, F& arFunctor);

    static void DestructEntry(entry_type* apEntry);

    unsigned int uiPad;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue,
                                                        const key_type& arKey, F& arFunctor)
{
    entry_type* pPrevious;
    bool bRemoved = false;
    if (apTable)
    {
        entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->pNext)
        {
            pPrevious = 0;
            do
            {
                if (pEntry->Key.pData == arKey.pData && arFunctor(pEntry->Value))
                {
                    bRemoved = true;
                    entry_type* pNext = pEntry->pNext;
                    if (pNext == pTerminator)
                    {
                        if (pPrevious)
                            pPrevious->pNext = pTerminator;
                        DestructEntry(pEntry);
                    }
                    else
                    {
                        DestructEntry(pEntry);
                        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                }
                else
                {
                    pPrevious = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}

template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // src: reasoned name (removes the key's entry and hands its value out)
    bool RemoveAt(const typename Kernel::key_type& akKey, typename Kernel::value_type& arValue)
    {
        const unsigned int uiHash = (*this)(akKey);
        typename Kernel::AlwaysMatchExtractValueFunctor kExtract(arValue);
        return Kernel::ConditionalRemoveAt(Allocator.pEntries, uiHash, akKey, kExtract);
    }

    typename Traits::allocator_type Allocator;   // 0x18
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPointer;
typedef BSTScatterTableEntry<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage> StreamEntry;
typedef BSTScatterTableTraits<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<StreamEntry>, 8>
    StreamTraits;

extern BSTScatterTable<StreamTraits> DAT_1436d5358;   // the registered archive streams
extern BSNonReentrantSpinLock DAT_1458d30a4;         // their lock

class TESDataHandler
{
public:
    void CloseRegisteredArchive(const BSFixedString& aFileName);
};

// src: PC_PDB_2019 0x14011a6f0
void TESDataHandler::CloseRegisteredArchive(const BSFixedString& aFileName)
{
    BSAutoLock<BSNonReentrantSpinLock> kLock(DAT_1458d30a4);
    StreamPointer stream;
    // The table's address is tested before the loop; without this test the
    // compiler packs the stack slots differently.
    if (&DAT_1436d5358)
    {
        while (DAT_1436d5358.RemoveAt(aFileName, stream) && (stream->QFlags() & 8) != 0)
        {
            stream->Close();
        }
    }
}
}   // namespace f4m_14011a6f0

// @f4 0x14011af30
namespace f4m_14011af30 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A case-sensitive pooled string.  src: f4decomp_symbols.json (BSFixedStringCS)
class BSFixedStringCS {
public:
    BSFixedStringCS(const char* apString);
    BSFixedStringCS(BSFixedStringCS&& arString);
    ~BSFixedStringCS();

    const char* pString;
};

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14011af30Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<BSFixedStringCS>.  src: PC_PDB_2019 0x14011af30 (parameter type)
class Unknown14011af30Names : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        BSFixedStringCS* item = static_cast<BSFixedStringCS*>(pBuffer);
        if (item) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedStringCS();
                ++item;
            }
            Deallocate();
            size = 0;
        }
    }

    void Add(BSFixedStringCS&& arName)
    {
        Unknown14011af30Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(BSFixedStringCS));
        functor.vtable = DAT_142c496c8;
        new (static_cast<BSFixedStringCS*>(pBuffer) + index) BSFixedStringCS(static_cast<BSFixedStringCS&&>(arName));
    }
};

uint32_t MaskDwordAt334By1(const uint32_t* apValue);

// A hash map of files.  src: PC_PDB_2019 (BSTHashMap<unsigned int,TESFile *,BSTDefaultScatterTable>, 48 bytes)
struct Unknown14011af30FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    void* unk20;
    void* unk28;
};

// A record header.  src: PC_PDB_2019 (FORM, 24 bytes)
struct Unknown14011af30Form {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint32_t formVersion;
};

// File times and size.  src: PC_PDB_2019 (BSSystemFile::Info, 32 bytes)
struct Unknown14011af30FileInfo {
    uint64_t accessTime;
    uint64_t modifyTime;
    uint64_t createTime;
    uint64_t fileSize;
};

// A plugin header.  src: PC_PDB_2019 (FILE_HEADER, 12 bytes)
struct Unknown14011af30FileHeader {
    float fVersion;
    uint32_t iFormCount;
    uint32_t iNextObjectID;
};

// A plugin file.  src: PC_PDB_2019 (TESFile)
class TESFile {
public:
    int32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown14011af30FileMap ThreadSafeFileMap;
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    void* m_pCurrCell;
    uint32_t m_currRefOffset;
    Unknown14011af30Form m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
    uint32_t m_filesize;
    uint32_t m_fileoffset;
    uint32_t m_formoffset;
    uint32_t m_chunkoffset;
    Unknown14011af30Form m_saveform;
    uint32_t m_saveformoffset;
    uint32_t m_savechunkoffset;
    BSSimpleList<void*> m_grouplist;
    bool bHasGroups;
    Unknown14011af30FileInfo m_FileInfo;
    Unknown14011af30FileHeader fileHeaderInfo;
    uint32_t m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<void*> listMastersData;
    uint32_t iMasterCount;
};

// A BSTArray of pointers on the heap allocator.
struct Unknown14011af30PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The event source the data handler starts with.  src: PC_PDB_2019 (BSTEventSource<BGSHotloadCompletedEvent>)
class Unknown14011af30EventSource {
public:
    BSSpinLock lock;
    Unknown14011af30PointerArray sinks;
    Unknown14011af30PointerArray pendingRegisters;
    Unknown14011af30PointerArray pendingUnregisters;
    int8_t notifying;
};

// The singleton base.  src: PC_PDB_2019 (BSTSingletonSDM<TESDataHandler,BSTSingletonSDMOpStaticBuffer>)
struct Unknown14011af30Singleton {
};

// A primitive array.  src: PC_PDB_2019 (NiTPrimitiveArray, 24 bytes)
struct Unknown14011af30PrimitiveArray {
    void* vtable;
    void* pBase;
    uint16_t usMaxSize;
    uint16_t usSize;
    uint16_t usESize;
    uint16_t usGrowBy;
};

// A pointer list.  src: PC_PDB_2019 (NiTList<TESForm *>, 24 bytes)
struct Unknown14011af30List {
    void* pHead;
    void* pTail;
    uint32_t uiCount;
};

// The game's data: forms and plugin files.  src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler {
public:
    void FUN_14011af30(Unknown14011af30Names& arFileA, bool abMasterOnly, bool abDependentOnly);

    Unknown14011af30EventSource hotloadEvents;
    Unknown14011af30Singleton singleton;
    void* pObjectList;
    Unknown14011af30PointerArray pFormArrayA[159];
    void* pRegionList;
    Unknown14011af30PrimitiveArray arrayInteriorCells;
    Unknown14011af30PrimitiveArray arrayAddonNodes;
    Unknown14011af30List listBadForms;
    uint32_t iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
};


// Fills the array with the names of the loaded files, optionally only masters and only files with dependents.
// src: PC_PDB_2019 0x14011af30
void TESDataHandler::FUN_14011af30(Unknown14011af30Names& arFileA, bool abMasterOnly, bool abDependentOnly)
{
    arFileA.Clear();
    BSSimpleList<TESFile*>* node = &listFiles;
    while (node) {
        if (!node->m_pkNext && !node->m_item) {
            break;
        }
        TESFile* file = node->m_item;
        node = node->m_pkNext;
        if (abMasterOnly && !static_cast<uint8_t>(MaskDwordAt334By1(reinterpret_cast<const uint32_t*>(file)))) {
            continue;
        }
        if (abDependentOnly && file->iMasterCount == 0) {
            continue;
        }
        arFileA.Add(BSFixedStringCS(file->m_Filename));
    }
}
}   // namespace f4m_14011af30
