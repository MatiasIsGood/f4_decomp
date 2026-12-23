// src/f4staging/f4blk_141340000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>

// @f4 0x14134b5e0
namespace f4m_14134b5e0 {
// Reference count carried inside the reference-counted engine objects.
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;    // 0x08, behind the virtual table
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kErrorNone = 0
    };

    // Buffer that collects small writes before they reach the file.
    class StreamBuffer
    {
    public:
        unsigned __int64 uiSize;     // 0x00
        unsigned __int8* pBegin;     // 0x08
        unsigned __int8* pHead;      // 0x10
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(__int64 a_offset, int a_mode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 a_size, unsigned __int8* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 a_size, const unsigned __int8* apData);

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;    // 0x10
    bool UseStreamBuffer;                                           // 0x18
};

// BSStorage::PrepareStreamBuffer
BSStorageDefs::ErrorCode FUN_140466520(BSStorage* apStorage, unsigned __int64 a_size);

namespace BSScript
{
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
    };
}

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(0)
    {
        if (arOther.pPtr != 0)
        {
            pPtr = arOther.pPtr;
            _InterlockedIncrement(&pPtr->uiRefCount);
        }
    }
    ~BSTSmartPointer()
    {
        if (pPtr != 0 && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
            delete pPtr;
    }

    T* pPtr;
};

class GameVM
{
public:
    BSTSmartPointer<BSScript::IVirtualMachine> GetVM() const { return impl; }

    char reserved000[0xB0];                                 // 0x00
    BSTSmartPointer<BSScript::IVirtualMachine> impl;        // 0xB0
};

extern GameVM* DAT_1458d3308;

namespace GameScript
{
    class ScriptWithStage
    {
    public:
        bool Save(BSStorage& arkStorage) const;     // src: PC_PDB_2019 0x14134b5e0
        bool Load(const BSStorage& arkStorage);

        unsigned __int8 bSetStageOnStart;                   // 0x00, written as a flag
        unsigned int uiStageToSet;                          // 0x04
        unsigned int uiStackID;                             // 0x08
        BSTSmartPointer<BSScript::IVirtualMachine> vm;      // 0x10
    };
}

bool GameScript::ScriptWithStage::Save(BSStorage& arkStorage) const
{
    BSTSmartPointer<BSScript::IVirtualMachine> vm = DAT_1458d3308->GetVM();

    if (vm.pPtr != this->vm.pPtr)
        return false;

    bool bStageOnStart = bSetStageOnStart != 0;
    if (arkStorage.UseStreamBuffer && arkStorage.upStreamBuffer.get() != 0)
    {
        if (FUN_140466520(&arkStorage, sizeof(bool)) != BSStorageDefs::kErrorNone)
            return false;
        BSStorageDefs::StreamBuffer* pBuffer = arkStorage.upStreamBuffer.get();
        *reinterpret_cast<bool*>(pBuffer->pHead) = bStageOnStart;
        pBuffer->pHead += sizeof(bool);
    }
    else if (arkStorage.Write(sizeof(bool), reinterpret_cast<const unsigned __int8*>(&bStageOnStart)) != BSStorageDefs::kErrorNone)
    {
        return false;
    }

    unsigned int uiStageToSet = this->uiStageToSet;
    if (arkStorage.UseStreamBuffer && arkStorage.upStreamBuffer.get() != 0)
    {
        if (FUN_140466520(&arkStorage, sizeof(uiStageToSet)) != BSStorageDefs::kErrorNone)
            return false;
        BSStorageDefs::StreamBuffer* pBuffer = arkStorage.upStreamBuffer.get();
        *reinterpret_cast<unsigned int*>(pBuffer->pHead) = uiStageToSet;
        pBuffer->pHead += sizeof(uiStageToSet);
    }
    else if (arkStorage.Write(sizeof(uiStageToSet), reinterpret_cast<const unsigned __int8*>(&uiStageToSet)) != BSStorageDefs::kErrorNone)
    {
        return false;
    }

    unsigned int uiStackID = this->uiStackID;
    if (arkStorage.UseStreamBuffer && arkStorage.upStreamBuffer.get() != 0)
    {
        if (FUN_140466520(&arkStorage, sizeof(uiStackID)) != BSStorageDefs::kErrorNone)
            return false;
        BSStorageDefs::StreamBuffer* pBuffer = arkStorage.upStreamBuffer.get();
        *reinterpret_cast<unsigned int*>(pBuffer->pHead) = uiStackID;
        pBuffer->pHead += sizeof(uiStackID);
    }
    else if (arkStorage.Write(sizeof(uiStackID), reinterpret_cast<const unsigned __int8*>(&uiStackID)) != BSStorageDefs::kErrorNone)
    {
        return false;
    }

    return true;
}
}   // namespace f4m_14134b5e0
