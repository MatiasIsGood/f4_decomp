// src/f4staging/f4blk_140010000_2_f5_mbsfixedstring-bsscraparray-bstarray-nipoint3a-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <utility>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "OBJ_REFR.h"

// @f4 0x140012c70
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140012c70 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


extern float DAT_14371c308;


class Actor;
class AIProcess;
class BGSAction;
class BGSPackageDataList;
class NiAVObject;
class PackageTarget;
class TESIdleForm;
class TESObjectREFR;
class HandleManager;

enum PACK_TARG_TYPE : int
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
protected:
    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }
    void Release(T* apObject) { if (apObject) apObject->DecRefCount(); }
    T* m_pObject;
};

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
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
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<typename TManagerInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TManagerInterface::GetSmartPointer(ahHandle, *this);
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x90];
    OBJ_REFR data;
    uint8_t unknown0f0[0x20];
};

class AIProcess
{
public:
    enum HEAD_TRACK_TYPE : int
    {
    };

    HEAD_TRACK_TYPE GetCurrentHeadTrackType() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentHeadTrackTarget() const;
    TESIdleForm* GetCurrentProcessIdle() const;
    bool StopCurrentIdle(Actor& actor, bool arg2, bool arg3);

    uint8_t unknown000[0xe8];
};

class Actor : public TESObjectREFR
{
public:
    enum BOOL_FLAGS : unsigned int
    {
    };

    bool GetFlag(BOOL_FLAGS flag) const { return ((m_uFlags >> flag) & 1) != 0; }

    uint8_t unknown110[0x1c0];
    unsigned int m_uFlags;
    uint8_t unknown2d4[0x2c];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x188];
};

class NiAVObject
{
public:
    uint8_t unknown000[0x70];
    NiTransform m_localTransform;
};

class IProcedureTreeExecState
{
public:
    uint8_t unknown000[0x18];
    void* unknown018;
    unsigned int unknown020;
    uint8_t unknown024[4];
};

class BGSProcessParams
{
public:
    Actor* pActor;
    uint8_t unknown008[8];
    BGSPackageDataList* pPackageData;
};

class BGSProcessContext
{
public:
    void SetNodeSucceeded();
    void SetNodeFailed();
    Actor& QActor() const { return *rParams.pActor; }
    BGSPackageDataList& QPackageData() const { return *rParams.pPackageData; }
    IProcedureTreeExecState& QExecState() const { return rExecState; }

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class PackageTarget
{
public:
    PACK_TARG_TYPE GetTargType() const;

    unsigned char eTargType;
    uint8_t unknown001[7];
    void* unknown008;
    int iValue;
    uint8_t unknown014[4];
};

class IPackageData
{
public:
    uint8_t unknown000[0x10];
    PackageTarget* unknown010;
};

class BGSListForm : public TESForm
{
public:
    unsigned int QSizeOfArray() const;
    TESForm* GetItemAtFormListIndex(unsigned int index);

    uint8_t unknown020[0x28];
};

class BGSAction : public TESForm
{
};

class ActionInput
{
public:
    enum ACTIONPRIORITY : int
    {
    };
    struct Data
    {
        Data(float f = 0.0f) : fValue(f) {}
        float fValue;

    };

    virtual ~ActionInput();

    TESObjectREFR* unknown008;
    TESObjectREFR* unknown010;
    BGSAction* unknown018;
    ACTIONPRIORITY unknown020;
    Data unknown024;

protected:
    ActionInput(ACTIONPRIORITY priority, TESObjectREFR* refr1, BGSAction* action, TESObjectREFR* refr2, Data data);
};

// Q14: novtable drops the intermediate vtable store the game's constructor does not have
struct BGSActionDataStrings
{
    BSFixedString unknown028;
    BSFixedString unknown030;
};

class BGSActionData : public ActionInput, public BGSActionDataStrings
{
public:
    __forceinline BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* refr1, BGSAction* action, TESObjectREFR* refr2, Data data)
        : ActionInput(priority, refr1, action, refr2, data), unknown038(0), unknown040(0), unknown048(0), unknown050(0), unknown058(0)
    {
    }
    virtual ~BGSActionData() {}

    unsigned int unknown038;
    unsigned int unknown03c;
    void* unknown040;
    void* unknown048;
    unsigned int unknown050;
    unsigned int unknown054;
    unsigned int unknown058;
    unsigned int unknown05c;
};

class TESActionData : public BGSActionData
{
public:
    __forceinline TESActionData(TESObjectREFR* refr1, BGSAction* action)
        : BGSActionData(static_cast<ACTIONPRIORITY>(2), refr1, action, 0, 0.0f)
    {
    }
    virtual ~TESActionData() {}
};

namespace BGSAnimationSystemUtils
{
    bool RunActionOnActor(Actor& actor, TESActionData& actionData, bool flag);
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int maxValue);
}

// src: PDB 1.10.155 (the array's const iterator and iterator: constructors, destructor, dereference); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

template<class TMapValue, class TMapAllocator> class BSTArray : public TMapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
    TMapValue& operator[](unsigned int index) { return reinterpret_cast<TMapValue*>(data)[index]; }
    unsigned int QSize() const { return size; }
    BSTArrayIterator<TMapValue> begin() { return BSTArrayIterator<TMapValue>(size == 0 ? 0 : static_cast<TMapValue*>(this->QBuffer())); }
    BSTArrayIterator<TMapValue> end() { return BSTArrayIterator<TMapValue>(size == 0 ? 0 : static_cast<TMapValue*>(this->QBuffer()) + size); }

    void InitialSetup(unsigned int allocCount, unsigned int count)
    {
        BSTArrayAllocatorFunctor<TMapAllocator> functor(this);
        size = 0;
        if (InitialReserve(functor, allocCount < count ? allocCount : count, sizeof(TMapValue)) && count != 0)
        {
            size = count;
        }
    }
};

template<class TMapValue> class BSScrapArray : public BSTArray<TMapValue, BSScrapArrayAllocator>
{
};

NiAVObject* FUN_140e78520(AIProcess* process); // AIProcess::GetHeadNode (src: PDB 1.10.155 0x140e78520)
TESForm* FUN_140729530(PackageTarget* packageTarget); // PackageTarget::GetTargObject (src: PDB 1.10.155 0x140729530)
IPackageData* FUN_1406c09e0(const void* parameterArray, unsigned int index, BGSPackageDataList* packageData); // BGSProcedureBase::ParameterArray::GetParam (src: PDB 1.10.155 0x1406c09e0)

// Q14: the aligned point subtraction, storing its result through the SIMD store
inline NiPoint3A SubtractPoints(const NiPoint3A& a, const NiPoint3A& b)
{
    NiPoint3A kResult;
    _mm_store_ps(&kResult.x, _mm_sub_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
    return kResult;
}

class ParameterArray
{
public:
    uint8_t unknown000[0x30];
};

class BGSProcedureBase
{
public:
    uint8_t unknown000[8];
    ParameterArray params;
};

class BGSProcedurePlayIdle : public BGSProcedureBase
{
protected:
    void ProcessHigh(BGSProcessContext& arContext) const; // src: PC_PDB_2019 0x140012c70
};

// src: PC_PDB_2019 0x140012c70
void BGSProcedurePlayIdle::ProcessHigh(BGSProcessContext& arContext) const
{
    Actor& rActor = arContext.QActor();
    AIProcess* pProcess = rActor.pCurrentProcess;
    IProcedureTreeExecState& rExecState = arContext.QExecState();
    if (rExecState.unknown020 > 0)
    {
        return arContext.SetNodeSucceeded();
    }
    if (rActor.GetFlag(static_cast<Actor::BOOL_FLAGS>(31)))
    {
        return arContext.SetNodeFailed();
    }

    bool bCanPlayIdle = true; // Q14: whether the head-track check allows playing an idle, kept for the bytes (the PDB lists no such local)
    if (pProcess->GetCurrentHeadTrackType() == 4 && rActor.GetFlag(static_cast<Actor::BOOL_FLAGS>(22)))
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spheadtrackTarget(pProcess->GetCurrentHeadTrackTarget());
        if (spheadtrackTarget)
        {
            NiAVObject* pHeadNode = FUN_140e78520(pProcess);
            if (pHeadNode)
            {
                __declspec(align(16)) NiPoint3A kHeadPos(pHeadNode->m_localTransform.m_Translate); // Q14: aligned temporaries as the engine's aligned point type gives
                __declspec(align(16)) NiPoint3A kDelta = SubtractPoints(spheadtrackTarget->data.Location, kHeadPos);
                NiPoint3 vec = kDelta;
                float fangleX = 0.0f;
                float fangleY = 0.0f;
                float fangleZ = 0.0f;
                pHeadNode->m_localTransform.m_Rotate.ToEulerAnglesZXY(fangleZ, fangleX, fangleY);
                float fAngleDelta = vec.GetUnclampedZAngleFromVector() - fangleZ;
                if (fAngleDelta != 0.0f)
                {
                    if (fAngleDelta < 0.0f)
                    {
                        if (fAngleDelta > (-3.1415927f))
                        {
                            fAngleDelta = -fAngleDelta;
                        }
                        else
                        {
                            fAngleDelta += (2.0f * 3.1415927f);
                        }
                    }
                    else if (fAngleDelta > 3.1415927f)
                    {
                        fAngleDelta = (2.0f * 3.1415927f) - fAngleDelta;
                    }
                }
                if (fabsf(fAngleDelta * (180.0f / 3.1415927f)) > DAT_14371c308 * (3.1415927f / 180.0f))
                {
                    bCanPlayIdle = false;
                }
            }
        }
    }
    if (!bCanPlayIdle)
    {
        return;
    }

    if (rExecState.unknown018 != 0)
    {
        return;
    }
    if (pProcess->GetCurrentProcessIdle())
    {
        pProcess->StopCurrentIdle(rActor, false, true);
        return;
    }

    IPackageData* pPackageData = FUN_1406c09e0(&params, 0, &arContext.QPackageData());
    PackageTarget* pPackageTarget = pPackageData ? pPackageData->unknown010 : 0;
    PACK_TARG_TYPE eTargType = static_cast<PACK_TARG_TYPE>(-1);
    if (pPackageTarget)
    {
        eTargType = pPackageTarget->GetTargType();
    }
    switch (eTargType) // Q14: a switch keeps the target type in a register (decrement-and-test) instead of a threaded compare
    {
    case 1:
        {
            TESForm* pListForm = FUN_140729530(pPackageTarget);
            if (pListForm && pListForm->cFormType == 0x5e)
            {
                BGSListForm* pIdleList = static_cast<BGSListForm*>(pListForm);
                unsigned int uiCount = pIdleList->QSizeOfArray();
                BSScrapArray<unsigned int> permutation;
                permutation.InitialSetup(uiCount, uiCount);
                unsigned int i = 0;
                unsigned int& ruiValue = i;
                for (unsigned int& ruiSlot : permutation)
                {
                    ruiSlot = ruiValue++;
                }
                if (permutation.QSize() > 1)
                {
                    unsigned int* pArr = static_cast<unsigned int*>(permutation.data);
                    for (unsigned int j = permutation.QSize() - 1; j > 0; j--)
                    {
                        unsigned int uiOther = BSRandom::UnsignedInt(j + 1);
                        unsigned int& ruiSlot = permutation[j];
                        unsigned int& ruiOtherSlot = permutation[uiOther];
                        std::swap(ruiSlot, ruiOtherSlot);
                    }
                }
                for (i = 0; i < uiCount; ++i)
                {
                    TESForm* pForm = pIdleList->GetItemAtFormListIndex(permutation[i]);
                    if (!pForm || pForm->cFormType != 6)
                    {
                        continue;
                    }
                    TESActionData actionData(&rActor, static_cast<BGSAction*>(pForm));
                    if (BGSAnimationSystemUtils::RunActionOnActor(rActor, actionData, false))
                    {
                        rExecState.unknown018 = actionData.unknown048;
                        break;
                    }
                    pProcess->StopCurrentIdle(rActor, false, true);
                }
            }
        }
        break;
    default:
        rExecState.unknown018 = 0;
        break;
    }
}
}   // namespace f4m_140012c70
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
