// src/f4staging/f4blk_140de0000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140de67e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140de67e0 {
// src: PC_PDB_2019 0x140de67e0
#define BSTARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
class TESBoundObject;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

extern "C" BSPointerHandle<TESObjectREFR> DAT_1438cce04;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
    long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    NiPointer(const NiPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject) {
            _InterlockedIncrement(&pObject->uiRefCount);
        }
    }
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
    void SetContainerReferenceHandle(BSPointerHandle<TESObjectREFR> aHandle);
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0), bLocal(1) {}
    void* QBuffer() { return bLocal ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeapBuffer;
        char cLocalBuffer[SIZE];
    };
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
};

template <uint32_t SIZE>
void BSTSmallArrayHeapAllocator<SIZE>::Deallocate()
{
    reinterpret_cast<BSTSmallArrayHeapAllocatorCore*>(this)->Deallocate();
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (Allocator::QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }
    T* data() { return static_cast<T*>(Allocator::QBuffer()); }
    void PushBack(const T& arValue)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::uiCapacity, sizeof(T));
        if (uiIndex != (uint32_t)-1) {
            T* p = data() + uiIndex;
            if (p) {
                *p = arValue;
            }
        }
    }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

enum ITEM_REMOVE_REASON { ITEM_REMOVE_REASON_STORE_CONTAINER = 4 };

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void AddChange(uint32_t auiChangeFlags);
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    struct RemoveItemData {
        RemoveItemData(TESBoundObject* apObject, int aiCount, ITEM_REMOVE_REASON aeReason, TESObjectREFR* apOtherContainer)
            : pObject(apObject), iCount(aiCount), eReason(aeReason), pOtherContainer(apOtherContainer), pDropLoc(0), pRotate(0)
        {
        }
        BSTSmallArray<uint32_t, 4> StackIndices;
        TESBoundObject* pObject;
        int iCount;
        ITEM_REMOVE_REASON eReason;
        TESObjectREFR* pOtherContainer;
        const void* pDropLoc;
        const void* pRotate;
    };
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& arData);
    char pad30[0x100 - 0x30];
    ExtraDataList* pExtraList;
    uint32_t GetInventoryObjectCount(const TESBoundObject* apObject) const;
};

namespace BSContainer {
    enum ForEachResult { FER_STOP = 0, FER_CONTINUE = 1 };
}

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

class BGSInventoryItem
{
public:
    struct Stack {
        void* vtable;
        uint32_t uiRefCount;
        Stack* pNextStack;
        ExtraDataList* pExtra;
    };
    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::CreateHandle
BSPointerHandle<TESObjectREFR> FUN_14000a8a0(TESObjectREFR* apRef);
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRef);

inline NiPointer<TESObjectREFR> GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRef;
    FUN_14000ac90(arHandle, spRef);
    return spRef;
}

inline BSPointerHandle<TESObjectREFR> MakeRefHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->uiRefCount & 0x3FF) == 0) {
        return DAT_1438cce04;
    }
    return FUN_14000a8a0(apRef);
}

class PutItemInReferenceFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    TESObjectREFR& rSourceRef;
    TESObjectREFR* pTargetRef;
    TESBoundObject* pObj;
    int iNumber;
};

BSContainer::ForEachResult PutItemInReferenceFunctor::operator()(const BGSInventoryItem& arItem)
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    if (arItem.pObject == pObj) {
        ExtraDataList* pExtra = arItem.spStackData->pExtra;
        NiPointer<TESObjectREFR> spref = GetSmartPointer(pExtra->GetOriginalReferenceHandle());
        if (spref) {
            spref->pExtraList->SetContainerReferenceHandle(MakeRefHandle(pTargetRef));
            spref->AddChange(0x400);
        }
        while (iNumber > 0) {
            uint32_t uiBefore = rSourceRef.GetInventoryObjectCount(pObj);
            TESObjectREFR::RemoveItemData data(pObj, iNumber, ITEM_REMOVE_REASON_STORE_CONTAINER, pTargetRef);
            data.StackIndices.PushBack(0);
            rSourceRef.RemoveItem(data);
            iNumber += rSourceRef.GetInventoryObjectCount(pObj) - uiBefore;
        }
        eResult = BSContainer::FER_STOP;
    }
    return eResult;
}
}   // namespace f4m_140de67e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
