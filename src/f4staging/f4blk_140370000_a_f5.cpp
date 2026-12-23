// src/f4staging/f4blk_140370000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14037abb0
namespace f4m_14037abb0 {
class TBO_InstanceData;
class TESObjectREFR;
class HandleManager;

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
    BSPointerHandle& operator=(const BSPointerHandle& arOther)
    {
        this->iHandle = arOther.iHandle;
        return *this;
    }
};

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

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject);
};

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
    virtual void Slot013();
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
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual bool IsDead(bool abNotEssential) const;
    char pad08[0x8];
    uint32_t iFormFlags;
    uint32_t iFormID;
    char pad18[0x2];
    uint8_t cFormType;
    char pad1b[0x5];
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arOther) : pObject(arOther.pObject), pInstanceData(arOther.pInstanceData) {}
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};


class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class FindObjectIterator;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad30[0xE0 - 0x30];
    TESForm* pObjectReference;
    char pade8[0x100 - 0xE8];
    ExtraDataList* pExtraList;

    bool GetQuestObject() const;
    float GetDistanceSqFromPoint(const NiPoint3& arPoint) const;
    template <class T> void ForEachInventoryItem(T& arFunctor, bool abFlag) const;
};

class TESObjectCONT : public TESForm
{
public:
    bool CanActivate(TESObjectREFR* apContainerRef, TESObjectREFR* apActivator, bool abFlag);
};

enum { CONT_ID = 0x1F, ACHR_ID = 0x41 };

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class A1, class A2, class A3> uint32_t Add(A1 aArg1, A2 aArg2, A3 aArg3);
};

class FindObjectIterator
{
public:
    struct ObjectData;
    uint32_t eFormType;
    TESForm* pObject;
    char pad10[0x4];
    BSPointerHandle<TESObjectREFR> hFoundRef;
    float fFoundDistSq;
    BSTArray<ObjectData, BSScrapArrayAllocator> Results;
    char pad[0x40 - 0x20 - sizeof(BSTArray<ObjectData, BSScrapArrayAllocator>)];
    NiPoint3 Position;
    float fRadius;
};

// CheckCanAccess
bool FUN_14037ab10(TESObjectREFR* apRef, TESObjectREFR* apActivator);

extern "C" float DAT_142c4b1f4;

namespace BSContainer {
enum ForEachResult { FER_STOP = 0, FER_CONTINUE = 1 };
}

struct SearchList {
    void* pHead;
    TESForm** ppFirst;
};

struct FindRefVisitor {
    FindObjectIterator* pIterator;
    TESForm*& rpLastObject;
    SearchList& rList;
    TESObjectREFR*& rpActivator;
    uint32_t& ruiFlags;
    TESObjectREFR* GetActivator() const { return rpActivator; }
};

// src: PC_PDB_2019 0x14037abb0
// Q14: the match flag is an int tested through an unsigned char cast
BSContainer::ForEachResult FUN_14037abb0(FindRefVisitor& arSelf, void* apUnused, BSPointerHandle<TESObjectREFR>& arhRef)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arhRef, spRef);
    TESObjectREFR* pRef = spRef;
    if (pRef) {
        if (!static_cast<bool>((pRef->iFormFlags >> 11) & 1) && !static_cast<bool>((pRef->iFormFlags >> 5) & 1) && !pRef->GetQuestObject()
            && !static_cast<bool>((pRef->iFormFlags >> 25) & 1)) {
            FindObjectIterator* pIterator = arSelf.pIterator;
            float fDistSq;
            if (0.0f < pIterator->fRadius) {
                fDistSq = pRef->GetDistanceSqFromPoint(pIterator->Position);
            } else {
                fDistSq = DAT_142c4b1f4;
            }
            if (fDistSq < arSelf.pIterator->fRadius * arSelf.pIterator->fRadius) {
                if (arSelf.rpLastObject != *arSelf.rList.ppFirst) {
                    arSelf.pIterator->hFoundRef = arhRef;
                    arSelf.pIterator->fFoundDistSq = fDistSq;
                    TESForm* pBase = pRef->pObjectReference;
                    if (pBase->cFormType == CONT_ID) {
                        if (static_cast<TESObjectCONT*>(pBase)->CanActivate(pRef, arSelf.GetActivator(), false)
                            && ((arSelf.ruiFlags & 8) || FUN_14037ab10(pRef, arSelf.GetActivator()))) {
                            pRef->ForEachInventoryItem(*arSelf.pIterator, false);
                        }
                    } else if (pRef->cFormType == ACHR_ID ? pRef : 0) {
                        if (arSelf.ruiFlags & (pRef->IsDead(false) ? 2 : 4)) {
                            pRef->ForEachInventoryItem(*arSelf.pIterator, false);
                        }
                    }
                } else {
                    TESForm* pBase = pRef->pObjectReference;
                    int bMatch;
                    if (arSelf.pIterator->pObject) {
                        bMatch = pBase == arSelf.pIterator->pObject;
                    } else {
                        bMatch = pBase->cFormType == arSelf.pIterator->eFormType;
                    }
                    if ((unsigned char)bMatch && ((arSelf.ruiFlags & 8) || FUN_14037ab10(pRef, arSelf.GetActivator()))) {
                        TBO_InstanceData* pData = pRef->pExtraList->GetInstanceData();
                        arSelf.pIterator->Results.Add(arhRef, BGSObjectInstance(pRef->pObjectReference, pData), fDistSq);
                    }
                }
            }
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_14037abb0
