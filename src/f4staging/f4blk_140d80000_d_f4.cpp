// src/f4staging/f4blk_140d80000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140d8dd60
namespace f4m_140d8dd60 {
class TESBoundObject;
class TESObjectREFR;
class Actor;
class TESObjectCELL;
class ExtraDataList;
class LOADED_REF_DATA;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;

namespace ActorValueEvents {
    class ActorValueChangedEvent;
}

namespace BGSInventoryListEvent {
    class Event;
}

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCur = 0) : pCur(apCur) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCur != arOther.pCur; }
    BSTArrayIterator& operator++() { ++pCur; return *this; }
    T& operator*() const { return *pCur; }
    T* operator->() const { return pCur; }

    T* pCur;
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
    typedef BSTArrayIterator<const T> const_iterator;

    bool empty() const { return this->size == 0; }
    const_iterator begin() const { return const_iterator(empty() ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(empty() ? 0 : static_cast<const T*>(this->data) + this->size); }

    template <class Func>
    BSContainer::ForEachResult ForEach(Func& aFunc) const {
        for (const auto& item : *this) {
            if (aFunc(item) != BSContainer::kContinue) {
                return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }
};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

template <class T>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<T>*> kSinks;
    BSTArray<BSTEventSink<T>*> kPendingRegisters;
    BSTArray<BSTEventSink<T>*> kPendingUnregisters;
    BSSpinLock kLock;
    bool bNotifying;
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    template <class Func>
    void ForEach(Func& aFunc) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);
        DataA.ForEach(aFunc);
    }

    BSTArray<BGSInventoryItem> DataA;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;
};

class BSHandleRefObject : public NiRefObject {
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder() {}
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() {}
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() {}
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

class Actor : public TESObjectREFR {
public:
    void EquipBestWeapon();
    void PutItemInReference(TESBoundObject* apObject, TESObjectREFR* apRef, int aiNumber, unsigned int);
};

class PutItemInReferenceFunctor {
public:
    Actor* pActor;
    TESObjectREFR* pRef;
    TESBoundObject* pObject;
    int iNumber;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);
};

// src: PC_PDB_2019 0x140d8dd60
void Actor::PutItemInReference(TESBoundObject* apObject, TESObjectREFR* apRef, int aiNumber, unsigned int) {
    if (!aiNumber) {
        aiNumber = 1;
    }
    if (pInventoryList) {
        PutItemInReferenceFunctor func = { this, apRef, apObject, aiNumber };
        pInventoryList->ForEach(func);
    }
    EquipBestWeapon();
}
}   // namespace f4m_140d8dd60
