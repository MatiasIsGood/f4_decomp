// src/f4staging/f4blk_1405a0000_b_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTSingletonSDM.h"
#include "BSFixedString.h"

// @f4 0x1405ab520
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1405ab520 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
class TESForm;
class TESIdleForm;
class BGSAction;
struct ConditionCheckParams;
struct TESConditionItem;

class TESForm
{
public:
    uint8_t unknown000[0x10];
    uint32_t iFormFlags;		// 0x10
    uint32_t iFormID;			// 0x14
    uint16_t sInGameFormFlags;	// 0x18
    uint8_t cFormType;			// 0x1a
    uint8_t unknown01b[5];
};

struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apForm);
    TESObjectREFR* pActionRef;					// 0x0
    TESObjectREFR* pTargetRef;					// 0x8
    const void* pScopeQuest;					// 0x10
    const void* pScopeEvent;					// 0x18
    void* pScopeActor;							// 0x20
    const void* pRunningPackageData;			// 0x28
    void* pObjectTemplateItem;					// 0x30
    const TESForm* pExtraForms[5];				// 0x38
    uint32_t uiExtraFormCount;					// 0x60
    bool bOutDispFailure;						// 0x64
    uint8_t unknown065[3];
};

class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;
    TESConditionItem* pHead;	// 0x0
};

class NiFormArray
{
public:
    virtual ~NiFormArray();
    TESForm* GetFormAt(uint32_t auiIndex) const;

    TESForm** pFormData;		// 0x8
    uint32_t uiAllocSize;		// 0x10
    uint32_t uiSize;			// 0x14
    uint32_t unknown018;		// 0x18
    uint32_t unknown01c;		// 0x1c
};

class IDLE_ANIM_ROOT
{
public:
    NiFormArray ActionAnimA;				// 0x0
    NiFormArray LooseAnimA;					// 0x20
    BSFixedString BehaviorGraphName;		// 0x40
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray()
    {
        InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), 17, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
    struct Iterator
    {
        T* pCur;
        Iterator(T* apCur = 0) : pCur(apCur) {}
        T& operator*() const { return *pCur; }
        Iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const Iterator& aRhs) const { return pCur != aRhs.pCur; }
    };
    Iterator begin() { return Iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    Iterator end() { return Iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
    void Clear()
    {
        if (data)
            size = 0;
    }
    uint32_t Add(const T& arItem)
    {
        uint32_t uiCapacity = capacity;
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
        }
        if (uiIndex != uint32_t(-1))
        {
            T* pSlot = static_cast<T*>(data) + uiIndex;
            if (pSlot)
                *pSlot = arItem;
        }
        return uiIndex;
    }
};

struct CollectIdleFunctor;

void FUN_1405ac6e0(const TESIdleForm* apIdleForm, CollectIdleFunctor& arFunctor);	// TESIdleForm::ForEachIdle<lambda> (src: PDB 1.10.155 0x1405ac6e0)

class TESIdleForm : public TESForm
{
public:
    bool CheckIdleEvent() const;

    TESCondition Conditions;		// 0x20
    uint8_t unknown028[8];			// 0x28
    NiFormArray* pChildIdles;		// 0x30
    TESIdleForm* pParentIdle;		// 0x38
    TESIdleForm* pPrevIdle;			// 0x40
    uint8_t unknown048[0x28];		// 0x48
};

struct CollectIdleFunctor
{
    TESObjectREFR* actionRef;
    TESObjectREFR** targetRef;
    BSScrapArray<const TESIdleForm*>* idleArray;

    bool operator()(const TESIdleForm* apIdleForm) const
    {
        ConditionCheckParams params(actionRef, *targetRef, 0);
        int result = apIdleForm->Conditions.IsTrue(params) ? 1 : 0;
        if (result == 1)
        {
            if (apIdleForm->CheckIdleEvent())
                idleArray->Add(apIdleForm);
        }
        return result == 1;
    }
};

class BGSAction
{
public:
    uint8_t unknown000[0x28];
    uint32_t uiIndex;	// 0x28
    uint8_t unknown02c[4];
};

class TESIdleManager : public BSTSingletonSDM<TESIdleManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool CollectIdles(TESObjectREFR& arActionRef, TESObjectREFR* apTargetRef, const BGSAction& arAction, BSScrapArray<const TESIdleForm*>& arIdleArray);	// src: PC_PDB_2019 0x1405ab520
    bool GetIdleAnimRootOverrides(const TESObjectREFR& arActionRef, BSScrapArray<IDLE_ANIM_ROOT*>& arAnimRootArray) const;
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const TESObjectREFR& arActionRef) const;

    uint8_t unknown008[0x28];	// 0x8 IdleArrayMap
    uint8_t unknown030[0x18];	// 0x30 LoadedIdleArray
};

bool TESIdleManager::CollectIdles(TESObjectREFR& arActionRef, TESObjectREFR* apTargetRef, const BGSAction& arAction, BSScrapArray<const TESIdleForm*>& arIdleArray)
{
    arIdleArray.Clear();

    BSScrapArray<IDLE_ANIM_ROOT*> animRootArray;
    GetIdleAnimRootOverrides(arActionRef, animRootArray);

    IDLE_ANIM_ROOT* animRoot = GetIdleAnimRoot(arActionRef);
    if (animRoot)
    {
        int32_t iRootIndex = -1;
        uint32_t i = 0;
        if (animRootArray.size > 0)
        {
            IDLE_ANIM_ROOT** pAnimRoot = static_cast<IDLE_ANIM_ROOT**>(animRootArray.data);
            for (; i < animRootArray.size && iRootIndex == -1; ++i, ++pAnimRoot)
            {
                if (*pAnimRoot == animRoot)
                    iRootIndex = static_cast<int32_t>(i);
            }
        }
        if (iRootIndex == -1)
            animRootArray.Add(animRoot);
    }

    for (IDLE_ANIM_ROOT* pAnimRoot : animRootArray)
    {
        TESIdleForm* idleForm = static_cast<TESIdleForm*>(pAnimRoot->ActionAnimA.GetFormAt(arAction.uiIndex));
        if (idleForm && ((uint8_t)(idleForm->iFormFlags >> 5) & 1) == 0)
        {
            CollectIdleFunctor functor = { &arActionRef, &apTargetRef, &arIdleArray };

            bool result = functor(idleForm);
            if (result == true)
            {
                if (idleForm->pChildIdles)
                {
                    uint32_t uiChildIndex = 0;
                    bool bFinished = false;	// Q14: loop finished flag, kept for the bytes (the PDB lists no such local)
                    do
                    {
                        if (uiChildIndex >= idleForm->pChildIdles->uiSize)
                            break;
                        TESIdleForm* childIdle = static_cast<TESIdleForm*>(idleForm->pChildIdles->pFormData[uiChildIndex]);
                        if (childIdle)
                            FUN_1405ac6e0(childIdle, functor);
                        ++uiChildIndex;
                    } while (!bFinished);
                }
            }
        }
    }

    return arIdleArray.size != 0;
}
}   // namespace f4m_1405ab520
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
