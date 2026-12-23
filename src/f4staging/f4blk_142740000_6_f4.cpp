// src/f4staging/f4blk_142740000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1427464e0
namespace f4m_1427464e0 {
// BSScript::Internal::VirtualMachine::LoadStructTable (0x1427464e0): reads the save's struct handle table and creates
// an empty struct of the named type for every handle.

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && !_InterlockedDecrement(&p->uiRefCount))
            delete p;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (arRhs.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRhs.pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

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
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;    // 0x04

    // reads one value; the value is left alone when the read fails
    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& arValue) const
    {
        __declspec(align(8)) T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), &kValue);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult;
    }
};

// the vftables of the error messages built in LoadStructTable
extern const void* const DAT_142d8dce0[];   // CachedErrorMessageImpl<const char*>
extern const void* const DAT_14307fb30[];   // CachedErrorMessageImpl<lambda>: the struct could not be created
extern const void* const DAT_14307fb18[];   // CachedErrorMessageImpl<lambda>: the handle is already in use

extern const char DAT_14307f088[];         // the read failure text

// the message lambdas: each captures the struct handle
struct StructHandleLambda
{
    explicit StructHandleLambda(const unsigned __int64& arHandle) : rHandle(arHandle) {}

    const unsigned __int64& rHandle;
};

namespace BSScript
{
    class Struct
    {
    public:
        ~Struct();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        volatile long uiRefCount;    // 00
    };

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    namespace Internal
    {
        // the ICachedErrorMessage whose vftable is set by hand
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        // CachedErrorMessageImpl<const char*>
        class __declspec(novtable) TextMessage : public CachedErrorMessageBase
        {
        public:
            explicit TextMessage(const char* apText) : CachedErrorMessageBase(DAT_142d8dce0), pText(apText) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const char* pText;       // +0x08
            BSFixedString sMessage;  // +0x10
        };

        // CachedErrorMessageImpl<lambda>
        class __declspec(novtable) HandleMessage : public CachedErrorMessageBase
        {
        public:
            HandleMessage(const void* const* apVftable, const StructHandleLambda& arFunctor) : CachedErrorMessageBase(apVftable), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const StructHandleLambda& rFunctor;    // +0x08
            BSFixedString sMessage;                // +0x10
        };

        class ReadableStringTable
        {
        public:
            bool ReadString(const BSStorage& aStorage, BSFixedString& arString) const;

            char cPad00[0x18];
        };
    }

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual bool CreateStruct(const BSFixedString& asTypeName, BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& arspNewStruct);    // 0x18
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void Unk3C();
        virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity) const;    // 0x3d
    };

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine
        {
        private:
            bool LoadStructTable(const BSStorage& aStorage, unsigned int& aruiStructCount, bool& arbDataValid);

        public:
            char cPad0008[0xbec8 - 0x8];
            BSSpinLock LoadTableLock;                                                                                     // bec8
            char cPad0bed0[0xbf30 - 0xbed0];
            BSTHashMap<unsigned __int64, BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> > StructLoadTable;   // bf30
            char cPad0bf60[0xc010 - 0xbf60];
            ReadableStringTable kReadableStringTable;                                                                     // c010
        };

        // src: PC_PDB_2019 0x1427464e0
        bool VirtualMachine::LoadStructTable(const BSStorage& aStorage, unsigned int& aruiStructCount, bool& arbDataValid)
        {
            MemoryContextScope kContext(0x14);
            bool bResult = aStorage.ReadValue(aruiStructCount) == BSStorageDefs::kSuccess;
            unsigned __int64 uiscriptHandle = 0;
            BSFixedString sstructTypeName;
            BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> pnewStruct;
            BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> spexistingStruct;
            for (unsigned int i = 0; i < aruiStructCount && bResult; ++i)
            {
                bResult = aStorage.ReadValue(uiscriptHandle) == BSStorageDefs::kSuccess && kReadableStringTable.ReadString(aStorage, sstructTypeName);
                if (bResult)
                {
                    if (CreateStruct(sstructTypeName, pnewStruct) && pnewStruct.pPtr)
                    {
                        BSAutoLock<BSSpinLock> kLock(LoadTableLock);
                        if (StructLoadTable.GetValue(uiscriptHandle, spexistingStruct) && spexistingStruct.pPtr)
                        {
                            StructHandleLambda kFunctor(uiscriptHandle);
                            PostError(HandleMessage(DAT_14307fb18, kFunctor), ErrorLogger::kError);
                            arbDataValid = false;
                        }
                        else
                            StructLoadTable.SetAt(uiscriptHandle, pnewStruct);
                    }
                    else
                    {
                        StructHandleLambda kFunctor(uiscriptHandle);
                        PostError(HandleMessage(DAT_14307fb30, kFunctor), ErrorLogger::kError);
                        arbDataValid = false;
                    }
                }
                else
                    PostError(TextMessage(DAT_14307f088), ErrorLogger::kError);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_1427464e0

// @f4 0x142746990
namespace f4m_142746990 {
// src: PC_PDB_2019 0x142746990

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace BSStorageDefs {
enum ErrorCode {
    kNone = 0
};

struct StreamBuffer {
    void* pBuffer;      // 0x00
    uint64_t uiSize;    // 0x08
    char* pCurrent;     // 0x10
};
}

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
    uint32_t uiPad;
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual BSStorageDefs::ErrorCode Write(size_t auiSize, const void* apData); // +0x28

    BSIntrusiveRefCounted kRefCount;             // 0x08
    BSStorageDefs::StreamBuffer* upStreamBuffer; // 0x10
    bool UseStreamBuffer;                        // 0x18

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiSize);

public:
    template <class T>
    BSStorageDefs::ErrorCode Write(T akData) {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kNone) {
                BSStorageDefs::StreamBuffer* pBuf = upStreamBuffer;
                memcpy(pBuf->pCurrent, &akData, sizeof(T));
                pBuf->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), &akData);
        }
        return eResult;
    }
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* apPtr) : pPtr(apPtr) {}
        const T& operator*() const { return *pPtr; }
        const_iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const const_iterator& aRhs) const { return pPtr != aRhs.pPtr; }
        const T* pPtr;
    };

    const_iterator begin() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size);
    }

    template <class Functor>
    void ForEach(Functor& akFunctor) const {
        const_iterator kIt = begin();
        const_iterator kEnd = end();
        for (; kIt != kEnd; ++kIt) {
            if (akFunctor(*kIt) != BSContainer::kContinue) {
                break;
            }
        }
    }
};

namespace BSScript {
class Array;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void ConvertToString(BSFixedString& arOut) const = 0;
};

class IVirtualMachine {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60();
    virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t aeSeverity) const; // +0x1e8
    uint64_t uiVMPad; // brings size to 16
};

class IVMObjectBindInterface {
public:
    virtual ~IVMObjectBindInterface();
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMsg) : kMessage(aMsg), kCachedString() {}
    virtual void ConvertToString(BSFixedString& arOut) const;

    T kMessage;                  // 0x08
    BSFixedString kCachedString; // 0x10
};

class VirtualMachine;

class WriteArrayTableFunctor {
public:
    WriteArrayTableFunctor(BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoad, const VirtualMachine& akVM)
        : rkStorage(akStorage), rkSaveLoad(akSaveLoad), rkVM(akVM), bSuccess(true) {}

    BSContainer::ForEachResult operator()(const BSTSmartPointer<Array>& akArray);

    BSStorage& rkStorage;
    const IVMSaveLoadInterface& rkSaveLoad;
    const VirtualMachine& rkVM;
    bool bSuccess;
};

class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface {
public:
    uint8_t kPadToArrays[0xbe90 - 0x20];
    BSTArray<BSTSmartPointer<Array>> kArrays; // 0xbe90
    uint8_t kPadToCount[0xbff4 - 0xbea8];
    uint32_t uiSaveArrayCount;                // 0xbff4

private:
    bool SaveArrayTable(BSStorage& akStorage) const;
};

// src: PC_PDB_2019 0x142746990
bool VirtualMachine::SaveArrayTable(BSStorage& akStorage) const {
    bool bSuccess = akStorage.Write(uiSaveArrayCount) == BSStorageDefs::kNone;
    if (bSuccess) {
        WriteArrayTableFunctor kwriteFunctor(akStorage, *this, *this);
        kArrays.ForEach(kwriteFunctor);
        bSuccess = kwriteFunctor.bSuccess;
    }
    if (!bSuccess) {
        CachedErrorMessageImpl<const char*> kMessage("Unable to write array table to save game");
        PostError(kMessage, 2);
    }
    return bSuccess;
}

} // namespace Internal
} // namespace BSScript
}   // namespace f4m_142746990

// @f4 0x142746af0
namespace f4m_142746af0 {
// BSScript::Internal::VirtualMachine::LoadArrayTable (0x142746af0): reads the save's array handle table and creates
// an empty array of the saved element type and size for every handle.

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arRhs);

    void* pData;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T::Release(pPtr);
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (arRhs.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRhs.pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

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
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;    // 0x04

    // reads one value; the value is left alone when the read fails
    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& arValue) const
    {
        __declspec(align(8)) T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), &kValue);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult;
    }
};

namespace BSScript
{
    class Array;
}

// the copy assignment of array pointers is not inlined in the game
template <>
__declspec(noalias) const BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>& BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>::operator=(const BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>& arRhs);

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

extern const char DAT_142c4bb83[];   // ""

// the engine's shared empty string
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty(DAT_142c4bb83);
    return empty;
}

// the vftables of the error messages built in LoadArrayTable
extern const void* const DAT_142d8dce0[];   // CachedErrorMessageImpl<const char*>
extern const void* const DAT_142d8dfc8[];   // CachedErrorMessageImpl<char*>
extern const void* const DAT_14307fb60[];   // CachedErrorMessageImpl<lambda>: the array could not be created
extern const void* const DAT_14307fb48[];   // CachedErrorMessageImpl<lambda>: the handle is already in use

// the message lambdas: each captures the array handle
struct ArrayHandleLambda
{
    explicit ArrayHandleLambda(const unsigned __int64& arHandle) : rHandle(arHandle) {}

    const unsigned __int64& rHandle;
};

namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();
        static __forceinline void Release(ObjectTypeInfo*& rp) { ObjectTypeInfo* p = rp; if (p && !_InterlockedDecrement(&p->uiRefCount)) delete p; }

        long uiRefCount;    // 08
    };

    class StructTypeInfo
    {
    public:
        virtual ~StructTypeInfo();
        static __forceinline void Release(StructTypeInfo*& rp) { StructTypeInfo* p = rp; if (p && !_InterlockedDecrement(&p->uiRefCount)) delete p; }

        long uiRefCount;    // 08
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kArrayStart = 11,
            kArrayEnd = 17
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arspType, bool abArray);
        TypeInfo(const BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>& arspType, bool abArray);

        static bool IsArrayRawType(unsigned char aucType) { return aucType >= kArrayStart && aucType <= kArrayEnd; }
        static bool IsValidRawType(unsigned char aucType) { return aucType <= kStruct || IsArrayRawType(aucType); }

        void SetRawType(RawType aeType) { *reinterpret_cast<unsigned int*>(&uiData) = aeType; }

        unsigned __int64 uiData;
    };

    class Array
    {
    public:
        ~Array();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
        static __forceinline void Release(Array*& rp) { if (rp && !_InterlockedDecrement(&rp->uiRefCount)) { Array* p = rp; p->~Array(); Array::operator delete(p); } }

        unsigned int size() const { return uiSize; }

        long uiRefCount;    // 00
        char cPad04[0x24];
        unsigned int uiSize;         // 28
    };

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    namespace Internal
    {
        // the ICachedErrorMessage whose vftable is set by hand
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        // CachedErrorMessageImpl<const char*> and CachedErrorMessageImpl<char*>
        class __declspec(novtable) TextMessage : public CachedErrorMessageBase
        {
        public:
            TextMessage(const void* const* apVftable, const char* apText) : CachedErrorMessageBase(apVftable), pText(apText) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const char* pText;       // +0x08
            BSFixedString sMessage;  // +0x10
        };

        // CachedErrorMessageImpl<lambda>
        class __declspec(novtable) HandleMessage : public CachedErrorMessageBase
        {
        public:
            HandleMessage(const void* const* apVftable, const ArrayHandleLambda& arFunctor) : CachedErrorMessageBase(apVftable), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const ArrayHandleLambda& rFunctor;    // +0x08
            BSFixedString sMessage;               // +0x10
        };

        class ReadableStringTable
        {
        public:
            bool ReadString(const BSStorage& aStorage, BSFixedString& arString) const;

            char cPad00[0x18];
        };
    }

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual bool GetScriptObjectType(const BSFixedString& asTypeName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arspType);    // 0x08
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual bool GetScriptStructType(const BSFixedString& asTypeName, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>& arspType);    // 0x13
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void Unk3C();
        virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity) const;    // 0x3d
    };

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine
        {
        public:
            struct LoadedArrayEntry
            {
                LoadedArrayEntry() : uiElementCount(0) {}
                LoadedArrayEntry(const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arspArray, unsigned int auiElementCount) : spArray(arspArray), uiElementCount(auiElementCount) {}
                explicit LoadedArrayEntry(const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arspArray) : spArray(arspArray), uiElementCount(arspArray.pPtr->size()) {}

                BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> spArray;
                unsigned int uiElementCount;
            };

        private:
            __declspec(noalias) bool CreateArrayImpl(const TypeInfo& aElementType, unsigned int auiElementCount, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arspNewArray);
            bool LoadArrayTable(const BSStorage& aStorage, unsigned int& aruiArrayCount, bool& arbDataValid);

        public:
            char cPad0008[0xbec8 - 0x8];
            BSSpinLock LoadTableLock;                                                       // bec8
            char cPad0bed0[0xbf60 - 0xbed0];
            BSTHashMap<unsigned __int64, LoadedArrayEntry> ArrayLoadTable;                  // bf60
            char cPad0bf90[0xc010 - 0xbf90];
            ReadableStringTable kReadableStringTable;                                       // c010
        };

        // src: PC_PDB_2019 0x142746af0
        bool VirtualMachine::LoadArrayTable(const BSStorage& aStorage, unsigned int& aruiArrayCount, bool& arbDataValid)
        {
            MemoryContextScope kContext(0x14);
            bool bResult = aStorage.ReadValue(aruiArrayCount) == BSStorageDefs::kSuccess;
            unsigned __int64 uiscriptHandle = 0;
            BSFixedString sobjTypeName;
            BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> newArray;
            unsigned char ucType = 0;
            for (unsigned int i = 0; i < aruiArrayCount && bResult; ++i)
            {
                bool bReadOK = aStorage.ReadValue(uiscriptHandle) == BSStorageDefs::kSuccess && aStorage.ReadValue(ucType) == BSStorageDefs::kSuccess;
                TypeInfo::RawType eType;
                if (TypeInfo::IsValidRawType(ucType))
                    eType = (TypeInfo::RawType)ucType;
                else
                {
                    char serrorString[1024];
                    FormatTextBuffer(serrorString, sizeof(serrorString), "Loaded invalid type %u for array 0x%016I64X", ucType, uiscriptHandle);
                    PostError(TextMessage(DAT_142d8dfc8, serrorString), ErrorLogger::kError);
                    eType = TypeInfo::kNone;
                    arbDataValid = false;
                }

                if (eType == TypeInfo::kObject || eType == TypeInfo::kStruct)
                    bReadOK = bReadOK && kReadableStringTable.ReadString(aStorage, sobjTypeName);
                else
                    sobjTypeName = BSShaderDataEmptyPath();

                unsigned int uiCount;
                bResult = bReadOK && aStorage.ReadValue(uiCount) == BSStorageDefs::kSuccess;
                if (bResult)
                {
                    TypeInfo newType;
                    newType.SetRawType(eType);
                    bool bTypeOK;
                    if (eType == TypeInfo::kObject)
                    {
                        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType;
                        bTypeOK = GetScriptObjectType(sobjTypeName, pobjType) && pobjType.pPtr;
                        if (bTypeOK)
                            newType = TypeInfo(pobjType, false);
                    }
                    else if (eType == TypeInfo::kStruct)
                    {
                        BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> pstructType;
                        bTypeOK = GetScriptStructType(sobjTypeName, pstructType) && pstructType.pPtr;
                        if (bTypeOK)
                            newType = TypeInfo(pstructType, false);
                    }
                    else
                        bTypeOK = true;

                    if (bTypeOK && CreateArrayImpl(newType, uiCount, newArray) && newArray.pPtr)
                    {
                        BSAutoLock<BSSpinLock> kLock(LoadTableLock);
                        LoadedArrayEntry tempEntry;
                        if (ArrayLoadTable.GetValue(uiscriptHandle, tempEntry) && tempEntry.spArray.pPtr)
                        {
                            ArrayHandleLambda kFunctor(uiscriptHandle);
                            PostError(HandleMessage(DAT_14307fb48, kFunctor), ErrorLogger::kError);
                            arbDataValid = false;
                        }
                        else
                            ArrayLoadTable.SetAt(uiscriptHandle, LoadedArrayEntry(newArray));
                    }
                    else
                    {
                        ArrayLoadTable.SetAt(uiscriptHandle, LoadedArrayEntry(BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>(), uiCount));
                        ArrayHandleLambda kFunctor(uiscriptHandle);
                        PostError(HandleMessage(DAT_14307fb60, kFunctor), ErrorLogger::kError);
                        arbDataValid = false;
                    }
                }
                else
                    PostError(TextMessage(DAT_142d8dce0, "Unable to load array table entry from save game"), ErrorLogger::kError);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_142746af0
