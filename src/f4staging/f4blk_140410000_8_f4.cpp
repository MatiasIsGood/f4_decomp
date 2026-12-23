// src/f4staging/f4blk_140410000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140418140
namespace f4m_140418140 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager* Instance() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    uint32_t uiThreadID;
    volatile uint32_t uiLockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : m_pLock(&arLock) { m_pLock->LockForRead(); }
    ~BSAutoReadLock() { if (m_pLock) m_pLock->UnlockRead(); }
    BSReadWriteLock* m_pLock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : m_pLock(&arLock) { m_pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (m_pLock) m_pLock->UnlockWrite(); }
    BSReadWriteLock* m_pLock;
};

class BSExtraData {
public:
    BSExtraData(uint8_t aType) : pNext(0), usFlags(0), ucType(aType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* GetExtraData(uint8_t aType) const;
    bool HasExtra(uint8_t aType) const;
};

class ExtraDataList {
public:
    uint8_t pad00[0x08];
    BaseExtraList m_ExtraData;
    uint8_t pad09[0x17];
    BSReadWriteLock m_Lock;
};

class ActorValueStorage {
public:
    ActorValueStorage() throw();
    uint8_t data[0x38];
};

class ExtraActorValueStorage : public BSExtraData {
public:
    ExtraActorValueStorage() : BSExtraData(0xC2) {}
    virtual ~ExtraActorValueStorage();

    ActorValueStorage storage;
};

class TESObjectREFR {
public:
    bool HasExtra(uint8_t aType) const {
        ExtraDataList* pkExtra = spExtraList;
        BSAutoReadLock lock(pkExtra->m_Lock);
        return pkExtra->m_ExtraData.HasExtra(aType);
    }
    BSExtraData* GetExtraData(uint8_t aType) const {
        ExtraDataList* pkExtra = spExtraList;
        BSAutoReadLock lock(pkExtra->m_Lock);
        return pkExtra->m_ExtraData.GetExtraData(aType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra) {
        ExtraDataList* pkExtra = spExtraList;
        BSAutoWriteLock lock(pkExtra->m_Lock);
        return pkExtra->m_ExtraData.AddExtra(apExtra);
    }

    uint8_t pad00[0x100];
    ExtraDataList* spExtraList;
};

namespace {

// src: PC_PDB_2019 0x140418140
ActorValueStorage* CreateActorValueStorage(TESObjectREFR& arReference) {
    if (arReference.HasExtra(0xC2)) {
        ExtraActorValueStorage* pkExtra = static_cast<ExtraActorValueStorage*>(arReference.GetExtraData(0xC2));
        if (pkExtra) {
            return &pkExtra->storage;
        }
        return 0;
    } else {
        void* pMem = MemoryManager::Instance()->Allocate(sizeof(ExtraActorValueStorage), 0, false);
        ExtraActorValueStorage* pkExtra = pMem ? new (pMem) ExtraActorValueStorage() : 0;
        arReference.AddExtra(pkExtra);
        return &pkExtra->storage;
    }
}

}
}   // namespace f4m_140418140
