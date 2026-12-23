// src/f4staging/f4blk_1410c0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1410c95f0
namespace f4m_1410c95f0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSFixedString
{
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is FUN_1410cb900.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

class CombatBehaviorTreeLinkNode : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeLinkNode(const BSFixedString& linkName) : name(linkName) {}
    virtual ~CombatBehaviorTreeLinkNode();

    BSFixedString name;     // 0x28
};

CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900* FUN_1410c95f0(const char* name)
{
    return new CombatBehaviorTreeLinkNode(BSFixedString(name));
}
}   // namespace f4m_1410c95f0

// @f4 0x1410c97a0
namespace f4m_1410c97a0 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}
    Handle m_handle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};
class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

template class BSPointerHandleManagerInterface<Actor, HandleManager>;

extern BSPointerHandle<Actor> DAT_1438cce04;

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T> ahObject, T* apObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}
    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }
    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(hAttacker, pAttacker);
    }
    uint8_t pad00[0x68];
    BSPointerHandle<Actor> hAttacker;   // 68
    uint8_t pad6c[0x10c];
    Actor* pAttacker;                   // 178
};

class CombatBehaviorController
{
public:
    static Actor* GetCurrentAttacker(__int64 unusedArg1);
    uint8_t pad00[0x68];
    CombatController* pCombatController;    // 68
};

class CombatBehaviorThread
{
public:
    uint8_t pad00[0x158];
    CombatBehaviorController* pController;  // 158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 0x1410c0ca0
Actor* CombatBehaviorController::GetCurrentAttacker(__int64 unusedArg1)
{
    return DAT_146a8c8f0->pController->pCombatController->GetAttacker();
}
}   // namespace f4m_1410c97a0

// @f4 0x1410c9860
namespace f4m_1410c9860 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}
    Handle m_handle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

class TESForm
{
public:
    virtual ~TESForm();
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};
class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

template class BSPointerHandleManagerInterface<Actor, HandleManager>;

extern BSPointerHandle<Actor> DAT_1438cce04;

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T> ahObject, T* apObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}
    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }
    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtr<Actor>(hTarget, pTarget);
    }
    uint8_t unknown00[0x40];
    class CombatGroup* pCombatGroup;
    uint8_t unknown48[0x20];
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;     // 6c
    uint8_t unknown70[0x108];
    Actor* pCachedAttacker;
    Actor* pTarget;                     // 180
};

class CombatBehaviorController
{
public:
    uint8_t pad00[0x68];
    CombatController* pCombatController;    // 68
};

class CombatBehaviorThread
{
public:
    uint8_t pad00[0x158];
    CombatBehaviorController* pController;  // 158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorTree
{
public:
    class CombatBehaviorTarget
    {
    public:
        operator Actor*() const;
    };
};

// src: PC_PDB_2019 0x1410c9860
CombatBehaviorTree::CombatBehaviorTarget::operator Actor*() const
{
    return DAT_146a8c8f0->pController->pCombatController->GetTarget();
}
}   // namespace f4m_1410c9860
