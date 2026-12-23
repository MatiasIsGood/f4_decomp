// src/f4staging/f4blk_141310000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x141312bb0
namespace f4m_141312bb0 {
// src: PDB 1.10.155
extern "C" unsigned DAT_1467347b4;
extern __declspec(thread) int DAT_146a8c9c0;

namespace BSScript {
    class IVMSaveLoadInterface;
    class Object;
    class IVirtualMachine;
}

namespace GameScript {
    namespace Internal {
        class CustomEventRelay {
        public:
            void PreSave(BSScript::IVMSaveLoadInterface& arSaveLoadInterface) const;
        };
    }
}

template <class T>
struct BSTSmartPointer {
    T* pPtr;
};

struct ScatterEntry {
    BSTSmartPointer<BSScript::Object> Key;
    BSTSmartPointer<GameScript::Internal::CustomEventRelay> Value;
    ScatterEntry* pNext;
};

struct ScatterTable {
    char pad0[0x0c];
    unsigned int uiSize;
    char pad8[0x18];
    ScatterEntry* pTable;
};

struct MarkerScope {
    int saved;
    MarkerScope() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
    ~MarkerScope() { DAT_146a8c9c0 = saved; }
};

namespace GameScript {
    class CustomEventHandler {
    public:
        virtual ~CustomEventHandler();

        // src: PC_PDB_2019 0x141312bb0
        void PreSave(BSScript::IVMSaveLoadInterface& arSaveLoadInterface) const;

        char pad08[8];
        void* pVM;
        mutable BSSpinLock CustomEventLock;
        ScatterTable CustomEventRelays;
    };
}

void GameScript::CustomEventHandler::PreSave(BSScript::IVMSaveLoadInterface& arSaveLoadInterface) const
{
    MarkerScope guard;
    BSAutoLock<BSSpinLock> autoLock(CustomEventLock);

    ScatterEntry* pEntry = nullptr;
    ScatterEntry* pEnd = nullptr;
    ScatterEntry* pTable = this->CustomEventRelays.pTable;
    if (pTable != nullptr) {
        pEntry = this->CustomEventRelays.pTable;
        pEnd = &pTable[this->CustomEventRelays.uiSize];
        while (pEntry < pEnd ? pEntry->pNext == nullptr : false)
            ++pEntry;
    }
    ScatterEntry* pLast;
    if (this->CustomEventRelays.pTable != nullptr)
        pLast = &pTable[this->CustomEventRelays.uiSize];
    else
        pLast = nullptr;

    while (pEntry != pLast) {
        pEntry->Value.pPtr->PreSave(arSaveLoadInterface);
        do
            ++pEntry;
        while (pEntry < pEnd && pEntry->pNext == nullptr);
    }
}
}   // namespace f4m_141312bb0

// @f4 0x141312cc0
namespace f4m_141312cc0 {
// GameScript::CustomEventHandler::SaveGame: under CustomEventLock in the script memory context, saves the relay count
// (capacity - free), then walks the relay map with the out-of-line SaveGame lambda (0x141315ae0) until it stops.
// No exception frame in the game: builds without /EHsc. Same BSStorage::SaveData shape as LOSEventHandler::SaveGame.

enum MEM_CONTEXT { kScriptContext = 0x12 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;
// src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext {
    MEM_CONTEXT previous;
public:
    AutoMemContext(MEM_CONTEXT value) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = value;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* pObject;
};

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
    char* pBuffer;
    unsigned __int64 uiSize;
    char* pCurrent;
};
}

// src: PC_PDB_2019 (class BSStorage, 0x20: BSIntrusiveRefCounted base at +8, upStreamBuffer +0x10, UseStreamBuffer +0x18)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const char* apBytes) = 0;

    template <class T>
    BSStorageDefs::ErrorCode SaveData(const T& aData) {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && pStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = pStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aData;
                pBuffer->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const char*>(&aData));
        }
        return eResult;
    }

    volatile unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* pStreamBuffer;
    bool UseStreamBuffer;
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
};

// BSTHashMap<K, V, BSTDefaultScatterTable>: 8-byte head, then the scatter table (capacity +0x0c, free +0x10,
// entries +0x28; entry = key, value, pNext)
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };
    static bool IsEndOrValid(const Entry* p, const Entry* e) { return p >= e || p->pNext != 0; }
    unsigned int size() const { return uiCapacity - uiFree; }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const {
        const Entry* pCurrent = 0;
        const Entry* pEnd = 0;
        if (pEntries) {
            pCurrent = pEntries;
            pEnd = pEntries + uiCapacity;
            while (!IsEndOrValid(pCurrent, pEnd))
                ++pCurrent;
        }
        const Entry* pStop = pEntries ? pEntries + uiCapacity : 0;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (pCurrent != pStop && eResult == BSContainer::kContinue) {
            eResult = arFunctor(pCurrent->key, pCurrent->value);
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
        }
        return eResult;
    }

    unsigned __int64 uiHead;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const Entry* pSentinel;
    unsigned __int64 uiAllocPad;
    Entry* pEntries;
};

namespace BSScript {
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
}

namespace GameScript {
namespace Internal {
class CustomEventRelay;
}

class CustomEventHandler {
public:
    typedef BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<Internal::CustomEventRelay> > RelayMap;
    virtual ~CustomEventHandler();
    bool SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, BSStorage& arStorage) const;
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock CustomEventLock;
    RelayMap CustomEventRelays;
};

// the SaveGame lambda's closure: [&bResult, &arStorage, &aSaveLoadInterface]; its operator() is out of line (0x141315ae0)
struct SaveGameClosure_141312cc0 {
    bool& rbResult;
    BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
    BSContainer::ForEachResult FUN_141315ae0(const BSTSmartPointer<BSScript::Object>& aspObject, const BSTSmartPointer<Internal::CustomEventRelay>& aspRelay) const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object>& aspObject, const BSTSmartPointer<Internal::CustomEventRelay>& aspRelay) const {
        return FUN_141315ae0(aspObject, aspRelay);
    }
};
}

// src: PC_PDB_2019 0x141312cc0
bool GameScript::CustomEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, BSStorage& arStorage) const {
    AutoMemContext kContext(kScriptContext);
    BSAutoLock<BSSpinLock> kLocker(CustomEventLock);
    bool bResult = arStorage.SaveData(CustomEventRelays.size()) == BSStorageDefs::kSuccess;
    if (bResult) {
        SaveGameClosure_141312cc0 kSaver = { bResult, arStorage, aSaveLoadInterface };
        CustomEventRelays.ForEach(kSaver);
    }
    return bResult;
}
}   // namespace f4m_141312cc0
