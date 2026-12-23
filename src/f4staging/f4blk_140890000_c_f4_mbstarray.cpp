// src/f4staging/f4blk_140890000_c_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Actor.h"

// @f4 0x14089cc70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14089cc70 {
#define BSTARRAY_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    T* pObject;
};

class HandleManager;

template <class T, class H = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const ActorHandle& handle, NiPointer<T>& smartPointer);
};

class CombatPtr {
public:
    void* pData;
    void* pData2;
};

void FUN_1409b3be0(CombatPtr* out, void* controller);
void FUN_140dafed0(Actor* actor);

class TESDataHandler {
public:
    unsigned char pad_0000[0x100d];
    bool bFlag100d;
};
extern TESDataHandler* DAT_1458cf080;
extern ActorHandle DAT_1438cce04;
extern uint32_t DAT_145a5ccec;
extern uint32_t DAT_145a5ccf0;

template <class T>
inline void GameDelete(T* object) {
    if (object) {
        object->~T();
        MemoryManager::Instance().Deallocate(object, false);
    }
}

class CombatGroup {
public:
    void DecrementAttackerCount(Actor* attacker);
    void RemoveMember(Actor* member);
};
class CombatState { public: ~CombatState(); };
class CombatInventory { public: ~CombatInventory(); };
class CombatBlackboard { public: ~CombatBlackboard(); };
class CombatBehaviorController { public: ~CombatBehaviorController(); };

class CombatAimController {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
};
class CombatViewController {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06();
};
class CombatArea : public NiRefObject {
public:
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
};
class CombatTargetSelector : public NiRefObject {
public:
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07();
};
class CombatObject : public NiRefObject {};
class CombatBehaviorTree;
class CombatDelegateBase;

template <class T>
struct BSTArrayTrivial {
    static const bool value = false;
};
template <class T> struct BSTArrayTrivial<T*> { static const bool value = true; };

template <class T, bool Trivial = BSTArrayTrivial<T>::value>
struct BSTArrayDestructHelper {
    static void Destruct(T* apData, uint32_t aCount) {
        for (uint32_t i = 0; i < aCount; ++i) {
            apData[i].~T();
        }
    }
};
template <class T>
struct BSTArrayDestructHelper<T, true> {
    static void Destruct(T*, uint32_t) {}
};

template <class T>
class CombatArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~CombatArray() {
        T* pBuf = static_cast<T*>(data);
        if (pBuf) {
            BSTArrayDestructHelper<T>::Destruct(pBuf, size);
            Deallocate();
            size = 0;
        }
    }
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
    void* QBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(&pHeap) : pHeap; }
    uint32_t uiCapacity;
    void* pHeap;
    unsigned char pad_0010[0x28];
};

class CombatDelegateArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~CombatDelegateArray() {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
};

struct DelegateEntry {
    uint32_t uiKey;
    CombatDelegateArray* pValue;
    DelegateEntry* pNext;
};

struct _FUN_1408a7890 {
    ~_FUN_1408a7890();
    unsigned char data[0x28];
};

struct _FUN_1408a7700 {
    ~_FUN_1408a7700();
    uint32_t uiPad;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocatorPad;
    DelegateEntry* pEntries;
    void* pPad;
};

struct DelegateMap : _FUN_1408a7700 {
    __forceinline ~DelegateMap() {
        if (pEntries) {
            DelegateEntry* entry = pEntries;
            uint32_t i = uiCapacity;
            while (i != 0) {
                --i;
                if (entry->pNext) {
                    GameDelete(entry->pValue);
                    entry->pNext = 0;
                }
                ++entry;
            }
        } else {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }
};

class CombatEventSource {
public:
    __forceinline ~CombatEventSource() {}
protected:
    void Unregister(uint32_t event, const CombatPtr& ptr);

    void* pLock;
    DelegateMap DelegateTable;
    void* pPad38;
};

template <class T>
struct CombatHandlePtrProxy {
    CombatHandlePtrProxy(T* apObj, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > aHandle)
        : pObject(apObj) {
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >* pH = apObj ? &DAT_1438cce04 : &aHandle;
        hObject.iBits = pH->iBits;
    }
    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
struct CombatHandlePtr {
    explicit CombatHandlePtr(const CombatHandlePtrProxy<T>& aProxy) : spObject() {
        if (aProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aProxy.hObject, spObject);
            pObject = spObject.pObject;
        } else {
            pObject = aProxy.pObject;
        }
    }
    T* get() const { return pObject; }
    NiPointer<T> spObject;
    T* pObject;
};

class CombatController : public CombatEventSource {
public:
    ~CombatController();
    bool UpdateStance();

    CombatHandlePtrProxy<Actor> GetAttacker() const {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.pObject, hAttacker);
    }
    CombatHandlePtrProxy<Actor> GetTarget() const {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.pObject, hTarget);
    }

    CombatGroup* pCombatGroup;                              // 0x40
    CombatState* pCombatState;                              // 0x48
    CombatInventory* pCombatInventory;                      // 0x50
    CombatBlackboard* pCombatBlackboard;                    // 0x58
    CombatBehaviorController* pBehaviorController;          // 0x60
    ActorHandle hAttacker;                                  // 0x68
    ActorHandle hTarget;                                    // 0x6c
    unsigned char pad_0070[0x28];
    CombatArray<CombatAimController*> AimControllerArray;   // 0x98
    unsigned char pad_00b0[0x10];
    CombatArray<CombatViewController*> ViewControllerArray; // 0xc0
    CombatViewController* pActiveViewController;            // 0xd8
    CombatArray<NiPointer<CombatArea> > CombatAreaArray;    // 0xe0
    CombatArea* pActiveCombatArea;                          // 0xf8
    CombatArray<CombatTargetSelector*> TargetSelectorArray; // 0x100
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;// 0x118
    CombatTargetSelector* pActiveTargetSelector;            // 0x120
    CombatArray<NiPointer<CombatObject> > CombatObjectArray;// 0x128
    void* pBehaviorTreeMapPad;                              // 0x140
    _FUN_1408a7890 BehaviorTreeMap;                         // 0x148
    uint32_t uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

// src: PC_PDB_2019 0x14089cc70
CombatController::~CombatController() {
    CombatPtr attackerPtr;
    FUN_1409b3be0(&attackerPtr, this);
    Unregister(DAT_145a5ccec, attackerPtr);
    CombatPtr targetPtr;
    FUN_1409b3be0(&targetPtr, this);
    Unregister(DAT_145a5ccf0, targetPtr);

    CombatHandlePtr<Actor> spattacker(GetAttacker());
    CombatHandlePtr<Actor> sptarget(GetTarget());

    Actor* attacker = spattacker.get();
    Actor* target = sptarget.get();

    if (attacker && target && pCombatGroup && !DAT_1458cf080->bFlag100d)
        pCombatGroup->DecrementAttackerCount(target);

    GameDelete(pBehaviorController);
    UpdateStance();

    if (attacker && pCombatGroup)
        pCombatGroup->RemoveMember(attacker);

    GameDelete(pCombatState);
    GameDelete(pCombatInventory);
    GameDelete(pCombatBlackboard);

    for (uint32_t i = 0; i < AimControllerArray.size; ++i)
        AimControllerArray[i]->v14();

    {
        CombatArray<CombatViewController*>& rViews = this ? ViewControllerArray : ViewControllerArray;
        struct Iter { CombatViewController** p; };
        Iter it = { rViews.begin() };
        Iter* pIt = &it;
        CombatViewController** end = rViews.end();
        for (; pIt->p != end; ++pIt->p)
            (*pIt->p)->v06();
    }

    for (uint32_t i = 0; i < CombatAreaArray.size; ++i)
        CombatAreaArray[i].pObject->v13();

    for (uint32_t i = 0; i < TargetSelectorArray.size; ++i)
        TargetSelectorArray[i]->v07();

    if (attacker)
        FUN_140dafed0(attacker);
}
}   // namespace f4m_14089cc70
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
