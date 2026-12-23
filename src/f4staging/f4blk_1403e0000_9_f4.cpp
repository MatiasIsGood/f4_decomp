// src/f4staging/f4blk_1403e0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "OBJ_REFR.h"
#include "NiPoint3.h"
#include "NiTransform.h"

// @f4 0x1403e92b0
namespace f4m_1403e92b0 {
class NiAVObject;
class NiNode;
class NiTimeController;
class NiCollisionObject;
class NiExtraData;
class NiExtraDataContainer;
template <class T> class NiTNewInterface;

// src: PC_PDB_2019 (m_pObject and the pointer operations)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 layouts
class NiObject : public NiRefObject {};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiExtraData : public NiObject
{
public:
    BSFixedString m_kName;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

template <class Storage, class Owner>
class NiTFlags
{
public:
    Storage uiUnknown00; // meaning unknown
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int uiMaxSize);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

// The shared header omits this virtual table.
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnknownVirtual4A();
    virtual void UnknownVirtual4B();
    virtual void UnknownVirtual4C();
    virtual void UnknownVirtual4D();
    virtual void UnknownVirtual4E();
    virtual void UnknownVirtual4F();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual51();
    virtual void UnknownVirtual52();
    virtual void UnknownVirtual53();
    virtual void UnknownVirtual54();
    virtual void UnknownVirtual55();
    virtual void UnknownVirtual56();
    virtual void UnknownVirtual57();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual59();
    virtual void UnknownVirtual5A();
    virtual void UnknownVirtual5B();
    virtual void UnknownVirtual5C();
    virtual void UnknownVirtual5D();
    virtual void UnknownVirtual5E();
    virtual void UnknownVirtual5F();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual61();
    virtual void UnknownVirtual62();
    virtual void UnknownVirtual63();
    virtual void UnknownVirtual64();
    virtual void UnknownVirtual65();
    virtual void UnknownVirtual66();
    virtual void UnknownVirtual67();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual69();
    virtual void UnknownVirtual6A();
    virtual void UnknownVirtual6B();
    virtual void UnknownVirtual6C();
    virtual void UnknownVirtual6D();
    virtual void UnknownVirtual6E();
    virtual void UnknownVirtual6F();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual71();
    virtual void UnknownVirtual72();
    virtual void UnknownVirtual73();
    virtual void UnknownVirtual74();
    virtual void UnknownVirtual75();
    virtual void UnknownVirtual76();
    virtual void UnknownVirtual77();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual79();
    virtual void UnknownVirtual7A();
    virtual void UnknownVirtual7B();
    virtual void UnknownVirtual7C();
    virtual void UnknownVirtual7D();
    virtual void UnknownVirtual7E();
    virtual void UnknownVirtual7F();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual81();
    virtual void UnknownVirtual82();
    virtual void UnknownVirtual83();
    virtual void UnknownVirtual84();
    virtual void UnknownVirtual85();
    virtual void UnknownVirtual86();
    virtual void UnknownVirtual87();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual89();
    virtual void UnknownVirtual8A();
    virtual void UnknownVirtual8B();
    virtual NiAVObject* Get3D() const;
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x03e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x04000000) || (rEntry.uiBits & 0x03e00000) != uiAge ||
                (aspObject->NiRefObject::GetRefCount() >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject.getPtr() != 0;
    }
};

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

extern BSFixedString DAT_1459d6e30;

struct BSTObjectArenaHeapAlloc {};

// src: PC_PDB_2019 (arena member names from its other instantiations)
template <class T, class Allocator, unsigned int Count>
class BSTObjectArena : private Allocator
{
public:
    struct Page
    {
        char cUnknown00[sizeof(T) * Count]; // meaning unknown, used here as arena entry storage
        Page* pUnknown400; // meaning unknown
    };
    struct Iterator
    {
        T* pUnknown00; // meaning unknown
        Page* pUnknown08; // meaning unknown
        Iterator(T* apCurrPos, Page* apCurrPage) : pUnknown00(apCurrPos), pUnknown08(apCurrPage) {}
        T* operator->() const { return pUnknown00; }
        Iterator& operator++()
        {
            ++pUnknown00;
            if (pUnknown00 >= reinterpret_cast<T*>(&pUnknown08->pUnknown400))
            {
                pUnknown08 = pUnknown08->pUnknown400;
                if (pUnknown08)
                    pUnknown00 = reinterpret_cast<T*>(pUnknown08->cUnknown00);
            }
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pUnknown00 != arOther.pUnknown00; }
    };

    // src: PC_PDB_2019 0x1403eaed0
    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? Iterator(end().pUnknown00, 0) // Q14: Preserve the two iterator temporaries.
                                           : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        T* pPos = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pPos >= reinterpret_cast<T*>(&pCurr->pUnknown400) && pCurr->pUnknown400)
            pPos = reinterpret_cast<T*>(pCurr->pUnknown400->cUnknown00);
        return Iterator(pPos, pCurr);
    }

    Page* pHead;        // 0x00
    Page** ppTail;      // 0x08
    Page* pCurr;        // 0x10
    Page* pAvail;       // 0x18
    char* pCurrAddPos;  // 0x20
    char* pCurrHeadPos; // 0x28
    unsigned int Size;  // 0x30
};

namespace
{
class BSChildLockExtra : public NiExtraData
{
public:
    BSSpinLock kUnknown18; // meaning unknown

    class AutoLock
    {
    public:
        explicit AutoLock(NiNode& node) : pUnknown00(0) // src: PC_PDB_2019 0x1403e71d0
        {
            if (static_cast<unsigned char>(node.m_uFlags.uiUnknown00 >> 47) & 1) // Q14: Narrow after shifting to produce the byte test.
            {
                pUnknown00 = static_cast<BSChildLockExtra*>(node.GetExtraData(DAT_1459d6e30));
                if (pUnknown00)
                    pUnknown00->kUnknown18.Lock();
            }
        }

        ~AutoLock()
        {
            if (pUnknown00)
                pUnknown00->kUnknown18.Unlock();
        }

    private:
        BSChildLockExtra* pUnknown00; // meaning unknown
    };
};

class QueuedAttachData
{
public:
    mutable BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hUnknown00; // meaning unknown
    bool bUnknown04; // meaning unknown


    // src: PC_PDB_2019 0x1403e9220
    void PerformAttach(const NiPointer<NiNode>& aspParent,
                       void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool)) const
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spChildRef(
            hUnknown00);
        if (spChildRef.getPtr() && spChildRef->Get3D() != 0)
        {
            apPerformAttachFunc(*spChildRef.getPtr(), aspParent.getPtr(), bUnknown04);
        }
    }
};

class QueuedNodeAttaches
{
public:
    void PerformAttaches() const;

    NiPointer<NiNode> spUnknown00; // meaning unknown
    void (*pUnknown08)(TESObjectREFR&, NiNode*, bool); // meaning unknown
    BSTObjectArena<QueuedAttachData, BSTObjectArenaHeapAlloc, 128> kUnknown10; // meaning unknown
};
}

// src: PC_PDB_2019 0x1403e92b0
void QueuedNodeAttaches::PerformAttaches() const
{
    if (spUnknown00.getPtr() &&
        static_cast<unsigned int>(spUnknown00->m_kChildren.m_usMaxSize) - spUnknown00->m_kChildren.m_usESize < kUnknown10.Size)
    {
        BSChildLockExtra::AutoLock lock(*spUnknown00.getPtr());
        spUnknown00->m_kChildren.SetSize(static_cast<unsigned int>(spUnknown00->m_kChildren.m_usGrowBy) +
                                        spUnknown00->m_kChildren.m_usESize + kUnknown10.Size);
    }

    BSTObjectArena<QueuedAttachData, BSTObjectArenaHeapAlloc, 128>::Iterator iter = kUnknown10.begin();
    BSTObjectArena<QueuedAttachData, BSTObjectArenaHeapAlloc, 128>::Iterator iterEnd = kUnknown10.end();
    for (; iter != iterEnd; ++iter)
    {
        iter->PerformAttach(spUnknown00, pUnknown08);
    }
}
}   // namespace f4m_1403e92b0
