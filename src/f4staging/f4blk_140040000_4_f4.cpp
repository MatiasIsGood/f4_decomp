// src/f4staging/f4blk_140040000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>

// @f4 0x140044970
namespace f4m_140044970 {
class InitActionI
{
public:
    virtual ~InitActionI();

    void SetNext(std::unique_ptr<InitActionI> aupNext)
    {
        upNext = std::move(aupNext);
    }

    template <class Func>
    void ForEach(const Func& arFunc)
    {
        for (InitActionI* pIter = this; pIter; pIter = pIter->upNext.get())
        {
            if (!arFunc(*pIter))
            {
                break;
            }
        }
    }

protected:
    static void Append(std::unique_ptr<InitActionI>& arHead, std::unique_ptr<InitActionI> aAction);

    std::unique_ptr<InitActionI> upNext;
};

// src: PC_PDB_2019 0x140044970
void InitActionI::Append(std::unique_ptr<InitActionI>& arHead, std::unique_ptr<InitActionI> aAction)
{
    if (aAction)
    {
        if (!arHead)
        {
            arHead = std::move(aAction);
        }
        else
        {
            // Hang the new action off the last one in the chain.
            arHead->ForEach([&](InitActionI& arAction) -> bool
            {
                if (!arAction.upNext)
                {
                    arAction.SetNext(std::move(aAction));
                    return false;
                }
                return true;
            });
        }
    }
}
}   // namespace f4m_140044970

// @f4 0x140044d90
namespace f4m_140044d90 {
extern char DAT_1438cc980[];       // MemoryManager cbuffer
extern uint32_t DAT_1438cce00;     // MemoryManager uiinitFence

class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAlignmentRequired);
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitFence);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

class BSExtraData {
public:
    BSExtraData(uint8_t aeType) : pNext(0), usFlags(0), eType(aeType) {}
    virtual ~BSExtraData();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);

    BSExtraData* pNext;   // 08
    uint16_t usFlags;     // 10
    uint8_t eType;        // 12
};

class InitActionI;
class TESObjectREFR;

class ExtraInitActions : public BSExtraData {
public:
    ExtraInitActions() : BSExtraData(0x16), upHead(0) {}
    ~ExtraInitActions();
    static ExtraInitActions* GetOrCreate(TESObjectREFR& arReference);

    InitActionI* upHead;   // 18
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* pHead;
    uint64_t unk08;
    uint64_t unk10;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t aeType) const {
        BSAutoReadLock lock(&ExtraRWLock);
        return ExtraData.GetExtraData(aeType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra) {
        BSAutoWriteLock lock(&ExtraRWLock);
        return ExtraData.AddExtra(apExtra);
    }

    uint32_t uiRefCount;                   // 00
    BaseExtraList ExtraData;               // 08
    mutable BSReadWriteLock ExtraRWLock;   // 20
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08();
    virtual void Unk09(); virtual void Unk10(); virtual void Unk11(); virtual void Unk12();
    virtual void AddChange(uint32_t auiChangeFlags);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESObjectREFR : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    BSTSmartPointer<ExtraDataList> spExtraList;   // 100
};

// src: PC_PDB_2019 0x140044d90
ExtraInitActions* ExtraInitActions::GetOrCreate(TESObjectREFR& arReference) {
    ExtraInitActions* pExtra = static_cast<ExtraInitActions*>(arReference.spExtraList->GetByType(0x16));
    if (!pExtra) {
        pExtra = new ExtraInitActions();
        arReference.spExtraList->AddExtra(pExtra);
        arReference.AddChange(0x80000000);
    }
    return pExtra;
}
}   // namespace f4m_140044d90
