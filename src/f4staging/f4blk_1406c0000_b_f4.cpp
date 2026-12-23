// src/f4staging/f4blk_1406c0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1406cb840
namespace f4m_1406cb840 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_1406cb840
{
    UnkArray_1406cb840()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406cb840
{
    UnkList_1406cb840() { unk18 = false; }

    UnkArray_1406cb840 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_1406cb840 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureDialogueActivate : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureDialogueActivate();
};

BGSProcedureBase* FUN_1406cb840()
{
    return new BGSProcedureDialogueActivate();
}
}   // namespace f4m_1406cb840

// @f4 0x1406cbc20
namespace f4m_1406cbc20 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}

    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

// src: RTTI (BSHandleRefObject: the reference count of a form; the low 10 bits hold the references)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    uint32_t QHandleEntryIndex() const { return (uint32_t)uiRefCount >> 11; }

    long uiRefCount;  // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: reasoned layout (numbered stand-ins for the virtual functions in front of the bound-object test in slot 2e)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d();
    virtual bool IsBoundObject() const;     // 2e  src: reasoned name

    void* pSourceFiles;         // 08
    uint32_t uiFormFlags;       // 10
    uint32_t uiFormID;          // 14
    uint16_t usInGameFormFlags; // 18
    uint8_t ucFormType;         // 1a
};


// src: PC_PDB_2019 (TESBoundObject: a TESForm at 0; its members are not used here)
class TESBoundObject : public TESForm
{
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: PC_PDB_2019 (OBJ_REFR data at c0: the angle, the location, then the base object at e0)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t pad30[0xe0 - 0x30];
    TESBoundObject* pObjectReference;   // e0  (data.objectReference)
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d8e180
    TESBoundObject* GetBestFoodItem() const;
    // src: PC_PDB_2019 0x140db8920 (Actor::GetProcessLevel; its decorated name is not in the symbol map)
    int FUN_140db8920() const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry DAT_1438cd030[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    // src: PC_PDB_2019 0x14000ac90 (inline in the engine header; the game keeps one out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPtr)
    {
        const uint32_t uiBits = arHandle.uiHandle;
        if (uiBits)
        {
            const uint32_t uiIndex = uiBits & 0x1FFFFF;
            const uint32_t uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arPtr = static_cast<T*>(rEntry.pPointer);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge || arPtr->QHandleEntryIndex() != uiIndex)
                arPtr = 0;
        }
        else
        {
            arPtr = 0;
        }
        return arPtr != 0;
    }
};

// src: PC_PDB_2019 (BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >: the object
// a handle names, looked up when it is built)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType>
{
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<typename Interface::ObjectType>& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PC_PDB_2019 (AITargetContext: the actor and the second process parameter)
class AITargetContext
{
public:
    AITargetContext(Actor* apActor, void* apTargetRef) : pActor(apActor), pTargetRef(apTargetRef) {}

    Actor* pActor;          // 00
    void* pTargetRef;       // 08  src: reasoned name
};

// src: PC_PDB_2019 (PACK_TARG_TYPE; only the values used here)
enum PACK_TARG_TYPE
{
    PACK_TARG_TYPE_FORM = 1,            // src: reasoned names
    PACK_TARG_TYPE_OBJECT_TYPE = 2,
    PACK_TARG_TYPE_SELF_FOOD = 6
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
    PACKAGE_OBJECT_TYPE_NONE = 0
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    // src: PC_PDB_2019 0x1407293f0
    BSPointerHandle<TESObjectREFR> GetRef(AITargetContext& arContext) const;
    // src: PC_PDB_2019 0x140729520
    PACK_TARG_TYPE GetTargType() const;
    // src: PC_PDB_2019 0x140729550
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
    // src: PC_PDB_2019 0x140729530 (the target's form; its decorated name is not in the symbol map)
    TESForm* FUN_140729530() const;
};

// src: reasoned layout (the package data a procedure parameter reads: a target at 10, a flag byte at 08)
class BGSPackageDataBase
{
public:
    virtual ~BGSPackageDataBase();

    // src: reasoned name (bit 1 of the flags)
    bool GetFlag() const { return (ucFlags >> 1) & 1; }

    // src: reasoned name (the package target the data holds)
    PackageTarget* GetTarget() const { return pTarget; }

    uint8_t ucFlags;                    // 08
    uint8_t pad09[7];
    PackageTarget* pTarget;             // 10
};

// src: PC_PDB_2019 (BGSProcessParams: the actor at 00, the package's data list at 10)
class BGSProcessParams
{
public:
    Actor* pActor;                      // 00
    void* pTargetRef;                   // 08  src: reasoned name
    void* pDataList;                    // 10  src: reasoned name
};

class BGSProcessContext;

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

// src: PC_PDB_2019 (BGSProcedureEatExecState: the food at 08, its object type at 10, the flag at 15)
class BGSProcedureEatExecState : public IProcedureTreeExecState
{
    friend class BGSProcedureEat;

public:

protected:
    // src: PC_PDB_2019 0x1406cc180
    void ProcessHigh(BGSProcessContext& arContext);

public:
    TESBoundObject* pFoodObject;        // 08  src: reasoned names
    PACKAGE_OBJECT_TYPE eObjectType;    // 10
    uint8_t pad14;                      // 14
    bool bEatAllowed;                   // 15
};

// src: PC_PDB_2019 (BGSProcessContext)
class BGSProcessContext
{
public:
    // src: PC_PDB_2019 0x1407170e0
    void SetNodeSucceeded();
    // src: PC_PDB_2019 0x140717100
    void SetNodeFailed();

    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

// src: PC_PDB_2019 (BGSProcedureBase::ParameterArray)
class ParameterArray
{
public:
    // src: PC_PDB_2019 0x1406c09e0 (BGSProcedureBase::ParameterArray::GetParam; its decorated name is not in the map)
    BGSPackageDataBase* FUN_1406c09e0(uint32_t auiIndex, void* apDataList) const;

    void* pParams;
};

// src: PC_PDB_2019 (BGSProcedureEat, 0x38 bytes; the parameter array at 08)
class BGSProcedureEat
{
public:
    virtual ~BGSProcedureEat();
    virtual void Process(BGSProcessContext& arContext) const;

    ParameterArray Parameters;          // 08
};

// src: PC_PDB_2019 0x1406cbc20
void BGSProcedureEat::Process(BGSProcessContext& arContext) const
{
    BGSProcedureEatExecState& rExecState = static_cast<BGSProcedureEatExecState&>(arContext.rExecState);
    if (!rExecState.pFoodObject && !rExecState.eObjectType) {
        void* pDataList = arContext.rParams.pDataList;
        BGSPackageDataBase* pTargetData = Parameters.FUN_1406c09e0(0, pDataList);
        PackageTarget* pTarget = pTargetData ? pTargetData->GetTarget() : 0;
        switch (pTarget ? pTarget->GetTargType() : -1) {
        case PACK_TARG_TYPE_FORM: {
            TESForm* pForm = pTarget->FUN_140729530();
            if (pForm && pForm->IsBoundObject())
                rExecState.pFoodObject = static_cast<TESBoundObject*>(pForm);
            break;
        }
        case PACK_TARG_TYPE_OBJECT_TYPE:
            rExecState.eObjectType = pTarget->GetTargObjectType();
            break;
        case PACK_TARG_TYPE_SELF_FOOD: {
            Actor* pActor = arContext.rParams.pActor;
            rExecState.pFoodObject = pActor->GetBestFoodItem();
            break;
        }
        default:
            if (pTarget) {
                AITargetContext targetContext(arContext.rParams.pActor, arContext.rParams.pTargetRef);
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spfoodRef(pTarget->GetRef(targetContext));
                if (spfoodRef)
                    rExecState.pFoodObject = spfoodRef->pObjectReference;
            }
            break;
        }
        if (!rExecState.pFoodObject && !rExecState.eObjectType) {
            arContext.SetNodeFailed();
            return;
        }
    }
    void* pDataList = arContext.rParams.pDataList;
    BGSPackageDataBase* pAllowData = Parameters.FUN_1406c09e0(1, pDataList);
    rExecState.bEatAllowed = pAllowData ? pAllowData->GetFlag() : true;
    Actor* pActor = arContext.rParams.pActor;
    const int iLevel = pActor->FUN_140db8920();
    if (iLevel >= 0) {
        if (iLevel > 1) {
            if (iLevel <= 3)
                arContext.SetNodeSucceeded();
        } else {
            rExecState.ProcessHigh(arContext);
        }
    }
}
}   // namespace f4m_1406cbc20
