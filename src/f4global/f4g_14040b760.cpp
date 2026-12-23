#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "TESObjectREFR.h"
#include "BSReadWriteLock.h"
#include "BSExtraData.h"
#include "BSPointerHandle.h"

template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        if (m_pObject != apObject) {
            T *pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

template <class H> class BSPointerHandleManager {
  public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager;
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry DAT_1438cd030[];

template <class T, class M> class BSPointerHandleManagerInterface {
  public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
    static HandleType CreateHandle(T *);
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;
// The static lookup takes a handle and an output reference without a manager instance.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

template <class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
  public:
    BSPointerHandleSmartPointer(const typename Interface::HandleType &aHandle) { FUN_14000ac90(aHandle, *this); }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

template <class T> struct ReadPolicy {
    static void Lock(T &lock) { lock.LockForRead(); }
    static void Unlock(T &lock) { lock.UnlockRead(); }
};
template <class T> struct WritePolicy {
    static void Lock(T &lock) { lock.LockForWrite(); }
    static void Unlock(T &lock) { lock.UnlockWrite(); }
};
class TESBoundObject : public TESForm {};
class BSFixedStringCS {
  public:
    const char *QString() const;
};
class ExtraTextDisplayData : public BSExtraData {
  public:
    char displayData[0x48 - 0x18];
    ExtraTextDisplayData();
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    const BSFixedStringCS &GetDisplayName(TESBoundObject *);
};
class BaseExtraList {
  public:
    BSExtraData *head;
    void *tail;
    void *presence;
    bool HasExtra(unsigned char) const;
    BSExtraData *AddExtra(BSExtraData *);
};
class ExtraDataList {
  public:
    long refCount;
    BaseExtraList list;
    BSReadWriteLock lock;
    ObjectHandle GetContainerReferenceHandle() const;
    ObjectHandle GetOriginalReferenceHandle() const;
    float GetHealthPerc() const;
    bool HasType(unsigned char type) {
        BSAutoLock<BSReadWriteLock, ReadPolicy> guard(lock);
        return list.HasExtra(type);
    }
    void AddExtra(BSExtraData *extra) {
        BSAutoLock<BSReadWriteLock, WritePolicy> guard(lock);
        list.AddExtra(extra);
    }
};
extern ExtraTextDisplayData *FUN_1400892e0(const ExtraDataList *);
class BGSInventoryItem {
  public:
    TESBoundObject *pObject;
    struct Stack {
        char refState[16];
        Stack *spNextStack;
        ExtraDataList *spExtra;
    };
    Stack *spStackData;
    static BGSInventoryItem &GetScratchItem();
    template <class F> __forceinline void ForEachExtraList(F &visit) const {
        int action = 1;
        for (Stack *stack = spStackData; action == 1 && stack; stack = stack->spNextStack)
            action = visit(stack->spExtra);
    }
};
class BGSInventoryList {
  public:
    BSTEventSource<BGSInventoryListEvent::Event> eventSource;
    struct Items : BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> {
        struct iterator {
            BGSInventoryItem *current;
            iterator(BGSInventoryItem *p) : current(p) {}
            iterator &operator++() {
                ++current;
                return *this;
            }
            bool operator!=(const iterator &rhs) const { return current != rhs.current; }
            BGSInventoryItem &operator*() const { return *current; }
        };
        iterator begin() const { return size == 0 ? 0 : static_cast<BGSInventoryItem *>(data); }
        iterator end() const { return size == 0 ? 0 : static_cast<BGSInventoryItem *>(data) + size; }
    } DataA;
    float fCachedWeight;
    unsigned hOwner;
    BSReadWriteLock RWLock;
};
class TESContainer : public BaseFormComponent {};
class FindTextDataFunctor;
struct ContainerVisitor {
    BGSInventoryItem &scratch;
    FindTextDataFunctor &findTextData;
};
// The container iteration call takes both captured references in a single argument.
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
extern BSContainer::ForEachResult FUN_14041edc0(TESContainer *, const ContainerVisitor &);
extern BaseFormComponent *FUN_140154b60(TESForm *, unsigned);
extern const char *FUN_1401599b0(const TESForm *);
extern unsigned DAT_1438cce04;
static __forceinline ObjectHandle GetHandle(TESObjectREFR *ref) {
    if (ref && !(ref->m_uiRefCount & 0x3ff)) {
        ObjectHandle handle;
        handle.iBits = DAT_1438cce04;
        return handle;
    }
    return RefManager::CreateHandle(ref);
}
class FindTextDataFunctor {
  public:
    TESObjectREFR *pRef;
    ExtraTextDisplayData *text;
    int result;
    __forceinline int operator()(ExtraDataList *extra) {
        unsigned handle = GetHandle(pRef).iBits;
        if (extra->GetOriginalReferenceHandle().iBits == handle) {
            text = FUN_1400892e0(extra);
            result = 0;
        }
        return result;
    }
};
static inline bool AlmostEqual(float a, float b) {
    if (a > b)
        return a - b < 0.001f;
    return b - a < 0.001f;
}
// The class has no declaration for this method. The first argument supplies the reference.
// src: PC_PDB_2019 0x14040b760
const char *GetDisplayFullName(TESObjectREFR *self) {
    ExtraTextDisplayData *text = FUN_1400892e0(self->spExtraList.pPtr);
    if (!text) {
        BSPointerHandleSmartPointer<RefManager> spref(self->spExtraList.pPtr->GetContainerReferenceHandle());
        if (spref) {
            FindTextDataFunctor findTextData = {self, 0, 1};
            BGSInventoryList *inventory = spref->pInventoryList;
            if (inventory) {
                BSAutoLock<BSReadWriteLock, ReadPolicy> guard(inventory->RWLock);
                for (auto &item : inventory->DataA) {
                    item.ForEachExtraList(findTextData);
                    if (findTextData.result != 1)
                        break;
                }
            } else if (spref->data.pObjectReference) {
                TESContainer *container =
                    static_cast<TESContainer *>(FUN_140154b60(spref->data.pObjectReference, 0x544e4343));
                if (container) {
                    BGSInventoryItem &scratch = BGSInventoryItem::GetScratchItem();
                    ContainerVisitor visit = {scratch, findTextData};
                    FUN_14041edc0(container, visit);
                }
            }
            text = findTextData.text;
        }
    }
    float health = 1.0f;
    if (self->spExtraList.pPtr->HasType(0x25))
        health = self->spExtraList.pPtr->GetHealthPerc();
    if (!text && !AlmostEqual(health, 1.0f)) {
        text = new ExtraTextDisplayData;
        self->spExtraList.pPtr->AddExtra(text);
    }
    return text ? text->GetDisplayName(self->data.pObjectReference).QString()
                : FUN_1401599b0(self->data.pObjectReference);
}
