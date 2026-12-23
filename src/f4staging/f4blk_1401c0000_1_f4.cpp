// src/f4staging/f4blk_1401c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "OBJ_REFR.h"

// @f4 0x1401c12c0
namespace f4m_1401c12c0 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;


class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class NiNode;
class NiLight;
class BSLight;
class NiRTTI;
class NiAVObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class TESFile;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void SetLight(NiLight*, BSLight*);
};

int FUN_1403f5f00(TESObjectREFR*); // TESObjectREFR::GetPipboyObject

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x14000ab60 for TESObjectREFR).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class TBO_InstanceData;
class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
class BGSObjectInstanceExtra;
struct BIPOBJECT
{
    BGSObjectInstance item;
    BGSObjectInstanceExtra* pModExtra;
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    NiPointer<NiAVObject> pPartClone; // name is a guess
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    unsigned char uiUnknown50; // meaning unknown
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
        {
            this->~BipedAnim();
            MemoryManager::GetSingleton().Deallocate(this, false);
        }
    }
    ~BipedAnim();
    void RemovePart(BIPOBJECT*, bool);
    void RemoveBipedTorch(BGSEquipIndex);
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR> hActorRef;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRefCount();
    }
    T* pPtr;
};

class PlayerCharacter
{
public:
    bool Is1stPersonBiped(const BSTSmartPointer<BipedAnim>&);
    void SetLightPointer(BSLight*, bool);
};
class ShadowSceneNode
{
public:
    void FindAndCullLight(NiNode*, bool, bool);
};

extern ShadowSceneNode* DAT_146721b70;
extern bool DAT_1459d6ee1;
extern PlayerCharacter* DAT_145aa4388;
extern BSPointerHandle<TESObjectREFR> DAT_145aa4390;

// src: PC_PDB_2019 0x1401c12c0
void BipedAnim::RemoveBipedTorch(BGSEquipIndex aEquipIndex)
{
    NiPointer<TESObjectREFR> spactorRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
    if (!spactorRef)
        return;
    int slot = aEquipIndex.uiIndex > 0 ? FUN_1403f5f00(spactorRef) : 32;
    if (slot == -1)
        return;
    if (object[slot].pPartClone)
    {
        ShadowSceneNode* pScene = DAT_146721b70;
        pScene->FindAndCullLight(object[slot].pPartClone->IsNode(), true, true);
        spactorRef->SetLight(0, 0);
    }
    if (!DAT_1459d6ee1)
        RemovePart(&object[slot], true);
    if (hActorRef.uiHandle == DAT_145aa4390.uiHandle)
    {
        BSTSmartPointer<BipedAnim> spthis(this);
        PlayerCharacter* pPlayer = DAT_145aa4388;
        pPlayer->SetLightPointer(0, pPlayer->Is1stPersonBiped(spthis));
    }
}
}   // namespace f4m_1401c12c0

// @f4 0x1401c1440
namespace f4m_1401c1440 {
// src: PC_PDB_2019 0x1401c1440 (function name, parameter names, local name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, enumerator values, bases and
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructor from a pointer, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the assignment from a value)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the default constructor and the one from a pointer, the destructor, the assignment from a pointer, the conversion,
// operator->, getPtr, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

class HandleManager;
class NiAVObject;
class NiNode;
class TBO_InstanceData;
class TESModel;
class BGSTextureSet;
class TESObjectARMA;
class BGSObjectInstanceExtra;
class ModelReferenceEffect;
class WeaponAnimationGraphManagerHolder;

// src: PDB 1.10.155 (enumerators used here, their values)
enum BIPED_OBJECT
{
    BO_NONE = -1,
    BIPED_OBJECT_EDITOR_COUNT = 0x20,
    BO_WEAPON_HAND = 0x20,
    BIPED_OBJECT_COUNT = 0x2c
};

// src: PDB 1.10.155 (member, QIndex; the size, 0x4)
class BGSEquipIndex
{
public:
    unsigned int QIndex() const { return uiIndex; }

    unsigned int uiIndex;
};

// src: PDB 1.10.155 (bases, FUN_1403f5f00 for GetShieldObject with its return; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // TESObjectREFR::GetShieldObject (src: PDB 1.10.155, with its return): the shared map does not name this copy
    BIPED_OBJECT FUN_1403f5f00();

    unsigned char unknown030[0xe0];
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters, in both overloads); GetSmartPointer as the
// engine's header defines it, with the bodies of the game's own copies of these instances (0x14000ab60 and
// 0x14000ac90): the handle's entry gives the object, kept only while the entry is in use, of the handle's age, and
// still names that entry; the non-const overload also clears a stale handle, the const overload only clears the
// smart pointer
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (the base, the constructors from a handle, in both overloads)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }

    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (base over the shared NiRefObject; the size, 0x10)
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155 (base; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    unsigned char unknown028[0xf8];
};

namespace BSModelDB
{
    // src: PDB 1.10.155 (member; the size, 0x8)
    class HandleListHead
    {
    public:
        class HandleList;

        HandleList* pHead;
    };
}

// src: PDB 1.10.155 (members; the size, 0x10)
class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (members and their offsets, the destructor; the size, 0x58)
struct BIPOBJECT
{
    ~BIPOBJECT();

    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    BSModelDB::HandleListHead HandleList;
    BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spObjectGraphManager;
    NiPointer<ModelReferenceEffect> spHitEffect;
    bool bSkinned;
    unsigned char unknown051[0x7];
};

// src: PDB 1.10.155 (base, members and their offsets, GetTorchObject and its parameters; the size, 0x1e58)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    void GetTorchObject(BGSEquipIndex aEquipIndex, NiPointer<NiAVObject>& arspTorch) const;

    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;
};

// src: PC_PDB_2019 0x1401c1440
void BipedAnim::GetTorchObject(BGSEquipIndex aEquipIndex, NiPointer<NiAVObject>& arspTorch) const
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spactorRef(hActorRef);
    if (!spactorRef)
    {
        arspTorch = (NiAVObject*)0;
        return;
    }

    BIPED_OBJECT eBipObject;
    if (aEquipIndex.QIndex() > 0)
    {
        eBipObject = spactorRef->FUN_1403f5f00();
        if (eBipObject == BO_NONE)
        {
            arspTorch = (NiAVObject*)0;
            return;
        }
    }
    else
        eBipObject = BO_WEAPON_HAND;

    arspTorch = object[eBipObject].Parent.pObject && object[eBipObject].Parent.pObject->cFormType == 0x22   // LIGH_ID
        ? NiPointer<NiAVObject>(object[eBipObject].spPartClone)
        : NiPointer<NiAVObject>();
}
}   // namespace f4m_1401c1440
