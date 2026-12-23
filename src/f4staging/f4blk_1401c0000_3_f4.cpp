// src/f4staging/f4blk_1401c0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x1401c3240
#pragma push_macro("VSLOT")
namespace f4m_1401c3240 {
#define VSLOT(n) virtual void VirtualSlot##n();

// src: PC_PDB_2019 0x1401c3240

class NiAVObject;
class bhkNPCollisionObject;

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

class hknpBSWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Mark()
    {
        if (eMark == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkAutoWorldMark(bhkWorld* apWorld, MarkType aeMark) : eMark(aeMark)
    {
        if (!DAT_146a8d539)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Mark();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eMark = kNone;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (pWorld)
        {
            if (eMark == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    MarkType eMark;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern unsigned int DAT_1438cce04;   // invalid handle

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(DAT_1438cce04) {}
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // noalias: the caller keeps the smart pointer in a register after this call (NOALIAS-ON-ADDRESS-TAKER recipe)
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

enum BIPED_OBJECT
{
    BIPED_OBJECT_NONE = -1
};

class CFilter
{
public:
    CFilter() {}
    CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}
    unsigned short GetSystemGroup() const { return (unsigned short)(uiFilter >> 16); }

    unsigned int uiFilter;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BIPED_OBJECT FUN_1403f5f00() const;   // GetPipboyObject

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // B8
};

class Actor : public TESObjectREFR
{
public:
    bool GetMount(NiPointer<Actor>& arMount) const;
    CFilter GetCollisionFilter() const;
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

struct InitHavokClosure
{
    InitHavokClosure(bhkWorld* apWorld, CFilter aFilter) : pWorld(apWorld), kFilter(aFilter) {}
    bhkWorld* pWorld;
    CFilter kFilter;
};

void FUN_1401c7120(NiAVObject* apObject, const InitHavokClosure& arClosure);   // BSVisit::TraverseScenegraphNPCollision<lambda>

class BipedAnim
{
public:
    static void InitHavok(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& apBiped, BIPED_OBJECT aeBipedObject, NiAVObject* ap3d);

    BSPointerHandle<TESObjectREFR> GetActorRef() const { return ActorRef; }

    uint8_t pad0000[0x1e50];
    BSPointerHandle<TESObjectREFR> ActorRef;   // 1E50
};

void BipedAnim::InitHavok(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& apBiped, BIPED_OBJECT aeBipedObject, NiAVObject* ap3d)
{
    if (bhkUtilFunctions::FindFirstCollisionObject(ap3d))
    {
        bool bWeapon = false;
        switch (aeBipedObject)
        {
        case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39:
        case 41: case 42: case 43:
            bWeapon = true;
            break;
        default:
            break;
        }

        NiPointer<TESObjectREFR> spactorRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(), spactorRef);

        bool bPipboy = false;
        if (apBiped)
        {
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(apBiped->GetActorRef(), spactorRef);
            if (spactorRef)
            {
                BIPED_OBJECT ePipboyObject = spactorRef->FUN_1403f5f00();
                if (aeBipedObject != BIPED_OBJECT_NONE && aeBipedObject == ePipboyObject)
                    bPipboy = true;
            }
        }
        int iQuality = bPipboy ? 18 : (bWeapon ? 20 : 0);

        if (spactorRef)
        {
            TESObjectCELL* pCell = spactorRef->pParentCell;
            if (pCell)
            {
                bhkWorld* pWorld = pCell->GetHavokWorld();
                if (pWorld)
                {
                    bhkAutoWorldMark mark(pWorld, bhkAutoWorldMark::kWrite);
                    unsigned int uiGroup = 0;
                    Actor* pActor = spactorRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spactorRef)) : 0;
                    NiPointer<Actor> spmount;
                    if (pActor)
                    {
                        if (pActor->GetMount(spmount))
                            uiGroup = spmount->GetCollisionFilter().GetSystemGroup();
                        else
                            uiGroup = pActor->GetCollisionFilter().GetSystemGroup();
                    }
                    FUN_1401c7120(ap3d, InitHavokClosure(pWorld, CFilter((iQuality << 8) | 8 | (uiGroup << 16))));
                }
            }
        }
    }
}
}   // namespace f4m_1401c3240
#pragma pop_macro("VSLOT")
