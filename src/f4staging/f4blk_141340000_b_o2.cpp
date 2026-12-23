// src/f4staging/f4blk_141340000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x14134b750
namespace f4m_14134b750 {
// src: PC_PDB_2019 0x14134b750

class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

namespace BSScript {
class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
};
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->iRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pPtr;
};

class GameVM
{
public:
    char pad[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};
extern GameVM* DAT_1458d3308; // GameVM::pinstanceS

namespace BSStorageDefs { enum ErrorCode { kSuccess = 0 }; }

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, char* apBytes) const; // slot 4
    template <class T> BSStorageDefs::ErrorCode Load(T& arValue) const
    {
        T kTmp;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), (char*)&kTmp);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kTmp;
        return eResult;
    }
    BSStorageDefs::ErrorCode Load(bool& arValue) const
    {
        unsigned char cValue = 0;
        unsigned char cTmp;
        BSStorageDefs::ErrorCode eResult = Read(1, (char*)&cTmp);
        if (eResult == BSStorageDefs::kSuccess)
            cValue = cTmp;
        arValue = cValue != 0;
        return eResult;
    }
};

namespace GameScript {
namespace {

class ScriptWithStage
{
public:
    bool Load(const BSStorage& akStorage);
    bool bFlag;                                       // +0x00
    unsigned int uiA;                                 // +0x04
    unsigned int uiB;                                 // +0x08
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;  // +0x10
};

bool ScriptWithStage::Load(const BSStorage& akStorage)
{
    spVM = DAT_1458d3308->spVM;
    if (akStorage.Load(bFlag) != BSStorageDefs::kSuccess)
        return false;
    if (akStorage.Load(uiA) != BSStorageDefs::kSuccess)
        return false;
    if (akStorage.Load(uiB) != BSStorageDefs::kSuccess)
        return false;
    return true;
}

}
}
}   // namespace f4m_14134b750

// @f4 0x14134bc40
namespace f4m_14134bc40 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };

    // The buffer a streaming storage writes into (its write position at 0x10; name assumed).
    struct StreamBuffer
    {
        char cData00[0x10];
        char* pPos;   // 0x10
    };
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned __int64 auiNumBytes, const void* apBuffer);   // slot 5 (name assumed)

    // Writes one value: straight into the stream buffer when streaming, else through the storage.
    template <class T>
    BSStorageDefs::ErrorCode WriteValue(const T& arValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pPos) = arValue;
                pBuffer->pPos += sizeof(T);
            }
        }
        else
        {
            eError = WriteBytes(sizeof(T), &arValue);
        }
        return eError;
    }

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;                       // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                          // 0x18
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// A hash map from a key to a value: entries are 16 bytes, a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap<unsigned int,bool>, 48 bytes; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x04
        Entry* pNext;     // 0x08
    };

    class const_iterator
    {
    public:
        const_iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        const_iterator& operator++()
        {
            ++pEntry;
            while (!IsValid())
                ++pEntry;
            return *this;
        }
        const Entry* operator->() const { return pEntry; }

        const Entry* pEntry;
        const Entry* pEnd;
    };

    unsigned int size() const { return uiCapacity - uiFree; }

    const_iterator begin() const
    {
        const_iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }

    const_iterator end() const
    {
        const_iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Visits the entries until the functor stops.
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        const_iterator it = begin();
        const const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (; it != itEnd && eResult == BSContainer::Continue; ++it)
            eResult = arFunctor(it->key, it->value);
        return eResult;
    }

    unsigned __int64 uiPad00;   // 0x00
    unsigned int uiPad08;       // 0x08
    unsigned int uiCapacity;    // 0x0c
    unsigned int uiFree;        // 0x10
    unsigned int uiGood;        // 0x14
    const Entry* pSentinel;     // 0x18
    unsigned __int64 uiPad20;   // 0x20
    Entry* pEntries;            // 0x28
};

namespace GameScript
{
    struct SuspendedScript;

    bool SaveSuspendedScriptArray(BSStorage& arStorage, const BSTArray<SuspendedScript>& arArray);

    namespace
    {
        // Writes each finished item and whether it is done; remembers whether every write worked.
        struct SaveItemsDoneFunctor
        {
            SaveItemsDoneFunctor(BSStorage& arStorage) : bSuccess(true), pStorage(&arStorage) {}

            BSContainer::ForEachResult operator()(unsigned int auiItem, bool abDone);

            bool bSuccess;          // 0x00
            BSStorage* pStorage;    // 0x08
        };

        // src: PC_PDB_2019 (WaitingOnQuestStageItemScripts; layout from its use)
        class WaitingOnQuestStageItemScripts
        {
        public:
            bool Save(BSStorage& arkStorage) const;

            char cData00[8];
            BSTArray<SuspendedScript> SuspendedScripts;   // 0x08
            BSTHashMap<unsigned int, bool> ItemsDone;     // 0x20
            unsigned int uiStage;                         // 0x50 (name assumed)
        };

        // Saves the waiting scripts, which items are done, and the stage.
        // src: PC_PDB_2019 0x14134bc40
        bool WaitingOnQuestStageItemScripts::Save(BSStorage& arkStorage) const
        {
            if (SaveSuspendedScriptArray(arkStorage, SuspendedScripts))
            {
                const unsigned int uiCount = ItemsDone.size();
                if (arkStorage.WriteValue(uiCount) == BSStorageDefs::kSuccess)
                {
                    SaveItemsDoneFunctor kfunctor(arkStorage);
                    ItemsDone.ForEach(kfunctor);
                    if (!kfunctor.bSuccess || arkStorage.Write(uiStage) != BSStorageDefs::kSuccess)
                        return false;
                    return true;
                }
            }
            return false;
        }
    }
}
}   // namespace f4m_14134bc40

// @f4 0x14134bd90
namespace f4m_14134bd90 {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
    enum SeekMode : int;
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t, uint8_t*) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t, const uint8_t*);

    // Reads into raw storage first, so a failed read leaves the destination alone.
    template <class T> BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        __declspec(align(8)) uint8_t aucBuffer[sizeof(T)];
        const BSStorageDefs::ErrorCode eResult = Read(sizeof(T), aucBuffer);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = *reinterpret_cast<T*>(aucBuffer);
        return eResult;
    }
    BSStorageDefs::ErrorCode Read(bool& arValue) const
    {
        uint8_t ucValue;
        const BSStorageDefs::ErrorCode eResult = Read(sizeof(ucValue), &ucValue);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = ucValue != 0;
        return eResult;
    }

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

struct NoOpPreviousValueFunctor
{
};

// The insert and the rehash of BSTScatterTable<unsigned int, bool>.
bool FUN_1401227b0(void* apTable, void* apEntries, unsigned int auiHash, const unsigned int* apKey, const bool* apValue,
                   const NoOpPreviousValueFunctor* apFunctor);
void FUN_14012b300(void* apTable);

// Which items of which quest stage are done: BSTScatterTable<unsigned int, bool>.
struct ItemsDoneTable
{
    uint8_t unknown000[0x20];
    void* pEntries;

    // Adds or replaces an entry, growing the table until the entry fits.
    void SetAt(unsigned int auiHashKey, const unsigned int& arKey, const bool& arValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, auiHashKey, 0);
        const unsigned int uiHash = uiCRC;
        NoOpPreviousValueFunctor kFunctor;
        while (!FUN_1401227b0(this, pEntries, uiHash, &arKey, &arValue, &kFunctor))
            FUN_14012b300(this);
    }
};

bool FUN_141358f50(const BSStorage& akStorage, void* apScripts);

namespace GameScript
{
    namespace
    {
        struct WaitingOnQuestStageItemScripts
        {
            uint8_t unknown000[8];
            uint8_t kScripts[0x20];
            ItemsDoneTable kItemsDone;
            unsigned int uiItemsLeft;

            bool Load(BSStorage const& akStorage);
        };

        // Reads back the waiting scripts, the state of each stage item and the number of items left.
        // src: PC_PDB_2019 0x14134bd90
        bool WaitingOnQuestStageItemScripts::Load(BSStorage const& akStorage)
        {
            unsigned int uiNumItems = 0;
            unsigned int uistageNum;
            bool bSuccess;
            if (FUN_141358f50(akStorage, kScripts) && akStorage.Read(uiNumItems) == BSStorageDefs::kSuccess)
                bSuccess = true;
            else
                bSuccess = false;

            for (unsigned int uiIndex = 0; uiIndex < uiNumItems && bSuccess; ++uiIndex)
            {
                unsigned int uiKey;
                bool bItemDone;
                bSuccess = akStorage.Read(uistageNum) == BSStorageDefs::kSuccess &&
                           (uiKey = uistageNum, akStorage.Read(bItemDone) == BSStorageDefs::kSuccess);
                if (bSuccess)
                    kItemsDone.SetAt(uistageNum, uiKey, bItemDone);
            }

            if (bSuccess && akStorage.Read(uiItemsLeft) == BSStorageDefs::kSuccess)
                return true;
            return false;
        }
    }
}
}   // namespace f4m_14134bd90

// @f4 0x14134bf40
namespace f4m_14134bf40 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// A hash table from a number to a flag, with its entries kept in one block.
class FlagTable {
public:
    struct Entry;
    struct NoOpPreviousValueFunctor {
    };

    bool FUN_1401227b0(Entry* apEntries, unsigned int auiHash, const unsigned int& akKey, const bool& akValue, NoOpPreviousValueFunctor& arFunctor);
    void FUN_14012b300();

    static unsigned int GetHash(const unsigned int& akKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        return uiHash;
    }

    void SetAt(const unsigned int& akKey, const bool& akValue)
    {
        const unsigned int uiHash = GetHash(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!FUN_1401227b0(m_pEntries, uiHash, akKey, akValue, kFunctor)) {
            FUN_14012b300();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Entry* m_pEntries;
};

// The object the callback belongs to.
struct CallbackOwner {
    char unk00[0x28];
    FlagTable m_Flags;
    unsigned int m_uiCount;
};

// What is visited; only the byte used as the key is named.
struct VisitedItem {
    char unk00[0x15];
    unsigned char m_ucIndex;
};

// Stands for the unnamed function object of the game: counts the item and records its index with the flag off.
struct RecordItemFunctor {
    int operator()(const VisitedItem* apItem) const;

    CallbackOwner* m_pOwner;
};

// src: PC_PDB_2019 0x14134bf40
int RecordItemFunctor::operator()(const VisitedItem* apItem) const
{
    ++m_pOwner->m_uiCount;
    m_pOwner->m_Flags.SetAt(apItem->m_ucIndex, false);
    return 1;
}
}   // namespace f4m_14134bf40
