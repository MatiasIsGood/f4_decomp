// src/f4staging/f4blk_1401a0000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <windows.h>

// @f4 0x1401ad640
namespace f4m_1401ad640 {
extern CRITICAL_SECTION DAT_1458d49b0;
extern uint32_t DAT_145aa4390;
extern float DAT_1458d4a60;

class TESObjectREFR;
class TESBoundObject;
class ExtraDataList;

template <unsigned int T_BITS, unsigned int T_AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { uiHandle = arOther.uiHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& arOther) { uiHandle = arOther.uiHandle; return *this; }
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObj(0) {}
    BSTSmartPointer(T* apObj) : pObj(apObj) {
        if (pObj) {
            pObj->IncRef();
        }
    }
    BSTSmartPointer& operator=(T* apObj) {
        T* pOld = pObj;
        if (apObj != pOld) {
            if (apObj) {
                apObj->IncRef();
            }
            pObj = apObj;
            if (pOld) {
                pOld->DecRef();
            }
        }
        return *this;
    }
    operator T*() const { return pObj; }
    T* operator->() const { return pObj; }

    T* pObj;
};

class ExtraDataList {
public:
    bool CompareListForUI(const ExtraDataList& arOther) const;
    void SetFavorite(char acIndex);
    char GetQuickkeyIndex() const;
};

class BSIntrusiveRefCounted {
public:
    int32_t iRefCount;
};

class TESBoundObject : public TESForm {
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
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        Stack(const Stack& arOther);

        static void* operator new(size_t aSize) {
            return MemoryManager::Instance().Allocate(aSize, 0, false);
        }
        static void operator delete(void* apMem) {
            MemoryManager::Instance().Deallocate(apMem, false);
        }

        void IncRef() {
            _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount));
        }
        void DecRef() {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&iRefCount)) == 0) {
                delete this;
            }
        }

        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    class StackDataWriteFunctor {
    public:
        virtual bool WriteDataImpl(TESBoundObject& arObj, Stack& arStack) = 0;

        void WriteData(TESBoundObject& arObj, Stack& arStack);

        bool bChanged;
        bool bWriteData;
    };

    class ModCountFunctor : public StackDataWriteFunctor {
    public:
        ModCountFunctor(unsigned int auiCount) {
            uiCount = auiCount;
            bChanged = false;
            bWriteData = false;
        }
        virtual bool WriteDataImpl(TESBoundObject& arObj, Stack& arStack);

        unsigned int uiCount;
    };

    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

bool FUN_1401a5900(const BGSInventoryItem::Stack* apLeft, const BGSInventoryItem::Stack* apRight);

namespace BGSInventoryListEvent {
    struct Event {
        Event(
            uint16_t ausType,
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner,
            TESBoundObject* apObj,
            unsigned int auiCount = 0,
            unsigned int auiStackID = 0)
            : usType(ausType)
            , hOwner(ahOwner)
            , pObject(apObj)
            , uiCount(auiCount)
            , uiStackID(auiStackID)
        {
        }

        uint16_t usType;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;
        TESBoundObject* pObject;
        unsigned int uiCount;
        unsigned int uiStackID;
    };
}

template <class EventT>
class BSTEventSource {
public:
    void Notify(const EventT& arEvent);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2>
    unsigned int Add(A1 a1, A2 a2);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

struct BSReadWriteLock {
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
protected:
    void AddItem_PostLock(
        TESBoundObject* apObj,
        const BGSInventoryItem::Stack& arStack,
        unsigned int* apuiOldCount,
        unsigned int* apuiNewCount);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOwner() const {
        return hOwner;
    }

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;
    BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x1401ad640
void BGSInventoryList::AddItem_PostLock(
    TESBoundObject* apObj,
    const BGSInventoryItem::Stack& arStack,
    unsigned int* apuiOldCount,
    unsigned int* apuiNewCount)
{
    bool bFound = false;
    char cQuickkey = -2;

    if (apuiOldCount) {
        *apuiOldCount = 0;
    }
    if (apuiNewCount) {
        *apuiNewCount = 0;
    }

    uint32_t uiItemIdx = 0;
    for (; !bFound && uiItemIdx < DataA.size; ++uiItemIdx) {
        if (apObj == DataA[uiItemIdx].pObject) {
            BGSInventoryItem::Stack* pStack = 0;
            uint32_t uiStackID = 0;
            do {
                pStack = pStack ? static_cast<BGSInventoryItem::Stack*>(pStack->spNextStack)
                                : static_cast<BGSInventoryItem::Stack*>(DataA[uiItemIdx].spStackData);

                if (FUN_1401a5900(pStack, &arStack)) {
                    if (apuiOldCount) {
                        *apuiOldCount = pStack->uiCount;
                    }
                    BGSInventoryItem::ModCountFunctor modCount(arStack.uiCount);
                    modCount.WriteData(*apObj, *pStack);
                    if (apuiNewCount) {
                        *apuiNewCount = pStack->uiCount;
                    }
                    bFound = true;
                    Notify(BGSInventoryListEvent::Event(1, GetOwner(), apObj, pStack->uiCount, uiStackID));
                } else if (cQuickkey == -2) {
                    if (!pStack->spExtra->CompareListForUI(*arStack.spExtra)) {
                        cQuickkey = pStack->spExtra->GetQuickkeyIndex();
                    }
                }
                ++uiStackID;
            } while (!bFound && pStack->spNextStack);

            if (!bFound) {
                EnterCriticalSection(&DAT_1458d49b0);
                pStack->spNextStack = new BGSInventoryItem::Stack(arStack);
                if (pStack->spNextStack && cQuickkey != -2) {
                    pStack->spNextStack->spExtra->SetFavorite(cQuickkey);
                }
                if (apuiNewCount) {
                    *apuiNewCount = arStack.uiCount;
                }
                bFound = true;
                Notify(BGSInventoryListEvent::Event(0, GetOwner(), apObj, 0, uiStackID));
                LeaveCriticalSection(&DAT_1458d49b0);
            }
        }
    }

    if (!bFound) {
        EnterCriticalSection(&DAT_1458d49b0);
        unsigned int uiIdx = DataA.Add(apObj, BGSInventoryItem::Stack(arStack));
        if (apuiNewCount && uiIdx < DataA.size) {
            *apuiNewCount = DataA[uiIdx].SumStackCounts();
        }
        Notify(BGSInventoryListEvent::Event(2, hOwner, apObj));
        LeaveCriticalSection(&DAT_1458d49b0);
    }

    if (hOwner.uiHandle == DAT_145aa4390 && fCachedWeight != -1.0f) {
        DAT_1458d4a60 = fCachedWeight;
    }
    fCachedWeight = -1.0f;
}
}   // namespace f4m_1401ad640
