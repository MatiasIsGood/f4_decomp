// src/f4staging/f4blk_140080000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x14008d460
namespace f4m_14008d460 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_DecalGroup = 0xa2
};

// src: PC_PDB_2019 (class name and destructor)
class BGSDecalGroup {
public:
    ~BGSDecalGroup();

    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name and constructor).  Reasoned field.
class ExtraDecalGroup : public BSExtraData {
public:
    ExtraDecalGroup();
    virtual ~ExtraDecalGroup();

    BGSDecalGroup* pDecalGroup;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetDecalGroup(BGSDecalGroup* apGroup);
};

// src: PC_PDB_2019 0x14008d460
void ExtraDataList::SetDecalGroup(BGSDecalGroup* apGroup)
{
    ScopedMemoryContext context(94);
    if (apGroup) {
        ExtraDecalGroup* pExtra = static_cast<ExtraDecalGroup*>(FUN_1400436a0(this, kExtraData_DecalGroup));
        if (pExtra) {
            if (pExtra->pDecalGroup) {
                delete pExtra->pDecalGroup;
            }
            pExtra->pDecalGroup = apGroup;
        } else {
            ExtraDecalGroup* pNew = new ExtraDecalGroup();
            pNew->pDecalGroup = apGroup;
            AddExtra(pNew);
        }
    } else {
        RemoveExtra(kExtraData_DecalGroup);
    }
}
}   // namespace f4m_14008d460

// @f4 0x14008dda0
namespace f4m_14008dda0 {
extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }
private:
    unsigned int uiPrevious;
};

class HandleManager;
class BGSKeyword;

template<unsigned int uiBits, unsigned int uiTagBits>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template<class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiHandle == arOther.kHandle.uiHandle; }
    Handle kHandle;
};

class TESObjectREFR
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject kHandleRef;
};

template<class T>
class NiPointer
{
public:
    NiPointer(T* apObj = 0) : m_pObject(apObj) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->kHandleRef.DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arpRef);
};

template<unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    __forceinline void* QBuffer() { return bLocal ? static_cast<void*>(ucLocal) : pHeap; }
    __forceinline const void* QBuffer() const { return bLocal ? static_cast<const void*>(ucLocal) : pHeap; }
    __forceinline unsigned int QAllocSize() const { return uiCapacity; }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        unsigned char ucLocal[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline unsigned int Find(const T& arKey) const
    {
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < size && uiIndex == 0xffffffff; ++i)
        {
            if (static_cast<const T*>(this->QBuffer())[i] == arKey)
            {
                uiIndex = i;
            }
        }
        return uiIndex;
    }

    __forceinline void Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIdx = AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
        if (uiIdx != 0xffffffff)
        {
            T* pDst = static_cast<T*>(this->QBuffer()) + uiIdx;
            if (pDst)
            {
                new (pDst) T(arItem);
            }
        }
    }
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};

class ExtraLinkedRefChildren : public BSExtraData
{
public:
    struct LinkedRefChild
    {
        LinkedRefChild() {}
        LinkedRefChild(const LinkedRefChild& arOther) : pKeyword(arOther.pKeyword), hChild(arOther.hChild) {}

        BGSKeyword* pKeyword;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hChild;

        bool operator==(const LinkedRefChild& arOther) const
        {
            return pKeyword == arOther.pKeyword && hChild == arOther.hChild;
        }
    };

    ExtraLinkedRefChildren();

    BSTArray<LinkedRefChild, BSTSmallArrayHeapAllocator<16> > kChildren;
};

class ExtraDataList;
extern "C" BSExtraData* FUN_1400436a0(ExtraDataList* apList, unsigned char aeType);

class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void AddLinkedRefChild(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arChildHandle, BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 0x14008dda0
void ExtraDataList::AddLinkedRefChild(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arChildHandle, BGSKeyword* apKeyword)
{
    {
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arChildHandle, spRef);
        if (!spRef)
            return;
    }

    ScopedMemoryContext kMemCtx(0x5e);

    ExtraLinkedRefChildren* pExtra = static_cast<ExtraLinkedRefChildren*>(FUN_1400436a0(this, 0x51));
    if (!pExtra)
    {
        pExtra = new ExtraLinkedRefChildren();
        AddExtra(pExtra);
    }

    ExtraLinkedRefChildren::LinkedRefChild kChild;
    kChild.pKeyword = apKeyword;
    kChild.hChild = arChildHandle;

    if (pExtra->kChildren.Find(kChild) == 0xffffffff)
    {
        pExtra->kChildren.Add(kChild);
    }
}
}   // namespace f4m_14008dda0
