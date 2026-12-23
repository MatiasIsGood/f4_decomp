// src/f4staging/f4blk_1426e0000_3_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1426e3e90
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1426e3e90 {
// src: PC_PDB_2019 0x1426e3e90
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};

struct StreamBuffer
{
    void* pStart;
    void* pEnd;
    char* pCurrent;
};
}

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual void v3();
    virtual void v4();
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiNumBytes, const char* apBytes);

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

    template <class T>
    __forceinline BSStorageDefs::ErrorCode WriteValue(T aValue)
    {
        BSStorageDefs::ErrorCode error;
        if (UseStreamBuffer && upStreamBuffer)
        {
            error = PrepareStreamBuffer(sizeof(T));
            if (error == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* buffer = upStreamBuffer;
                memcpy(buffer->pCurrent, &aValue, sizeof(T));
                buffer->pCurrent += sizeof(T);
            }
        }
        else
            error = Write(sizeof(T), reinterpret_cast<const char*>(&aValue));
        return error;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t auiNumBytes);

public:
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

namespace BSScript
{
class BoundScript
{
public:
    void FUN_1426ff320();

    ~BoundScript() { FUN_1426ff320(); }

    volatile long iRefCount;
    BSFixedString sClassName;
};
}

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
        {
            p->~T();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) { pItem[0] = apItem; }
        T& operator*() const { return *pItem[0]; }
        iterator& operator++()
        {
            ++pItem[0];
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem[0] != arOther.pItem[0]; }

        T* pItem[1];
    };

    __forceinline ~BSTArray()
    {
        if (this->data)
        {
            T* items = static_cast<T*>(this->data);
            const uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
            {
                items->~T();
                ++items;
            }
            Allocator::Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size ? static_cast<T*>(this->data) + size : 0); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    __forceinline ~BSScrapArray() {}
};

namespace BSScript
{
struct IHandleReaderWriter
{
    virtual ~IHandleReaderWriter();
    virtual uint16_t GetHandleVersion() const;
};

class IObjectHandlePolicy
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual uint64_t EmptyHandle() const;
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() const;
};

class IVMObjectBindInterface;

class ObjectBindPolicy
{
public:
    virtual ~ObjectBindPolicy();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void FillAdditionalBoundInfo(uint64_t auiCObjHandle, const IHandleReaderWriter& akHandleReaderWriter, BSStorage& arkStorage) const;

    void FillBoundInfoBuffer(uint64_t auiCObjHandle, const IHandleReaderWriter& akHandleReaderWriter, BSStorage& arkStorage) const;
    void GetBoundInfoDiff(uint64_t auiCObjHandle, BSScrapArray<BSTSmartPointer<BoundScript> >& arBoundScripts) const;

protected:
    static bool WriteBoundInfo(BSStorage& arkStorage, const IHandleReaderWriter& akHandleReaderWriter, const BoundScript* apBoundScript);

public:
    IVirtualMachine* pVM;
    IVMObjectBindInterface* pBindInterface;
};

void ObjectBindPolicy::FillBoundInfoBuffer(uint64_t auiCObjHandle, const IHandleReaderWriter& akHandleReaderWriter, BSStorage& arkStorage) const
{
    if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle() && arkStorage.GetSize())
    {
        MemoryContextScope scope(0x16);
        BSScrapArray<BSTSmartPointer<BoundScript> > kboundScripts;
        GetBoundInfoDiff(auiCObjHandle, kboundScripts);
        arkStorage.WriteValue<uint16_t>(6);
        arkStorage.Write<uint16_t>(akHandleReaderWriter.GetHandleVersion());
        arkStorage.Write<uint16_t>((uint16_t)kboundScripts.size);
        for (BSScrapArray<BSTSmartPointer<BoundScript> >::iterator it = kboundScripts.begin(), itEnd = kboundScripts.end(); it != itEnd; ++it)
            WriteBoundInfo(arkStorage, akHandleReaderWriter, (*it).pPtr);
        if (arkStorage.GetPosition() < arkStorage.GetSize())
            FillAdditionalBoundInfo(auiCObjHandle, akHandleReaderWriter, arkStorage);
    }
}
}
}   // namespace f4m_1426e3e90
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
