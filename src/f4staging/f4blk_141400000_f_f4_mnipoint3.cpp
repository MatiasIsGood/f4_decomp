// src/f4staging/f4blk_141400000_f_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include <intrin.h>

// @f4 0x14140ff30
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14140ff30 {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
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

// src: PC_PDB_2019 (NiAVObject)
class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

// src: PC_PDB_2019 (NiPoint3A)
__declspec(align(16)) class NiPoint3A : public NiPoint3
{
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    void* pObjectReference;
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* pVTable;
    BSExtraData* pNext;
    unsigned char ucType;
};

// src: PC_PDB_2019 (ExtraRefrPath)
class ExtraRefrPath : public BSExtraData
{
public:
    ExtraRefrPath();
    void SetupSpline(const NiPoint3& arStartPos, const NiPoint3& arStartRot, const NiPoint3& arGoalPos, const NiPoint3& arGoalRot, float afSpeed, float afMaxRotSpeed, float afCurveFactor);

    NiPoint3 StartPos;
    NiPoint3 StartTangent;
    NiPoint3 StartEuler;
    NiPoint3 GoalPos;
    NiPoint3 GoalTangent;
    NiPoint3 GoalEuler;
    float fSpeed;
    float fMaxRotSpeed;
    float fCurrentParameter;
    int eType;
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;
    void* pPresence;
    void* pTail;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 (BSTSmartPointer<ExtraDataList>)
template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle
{
};

class TESObjectCELL;

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void AddChange(unsigned int auiChangeFlags);

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void Slot1E0();
    virtual void Slot1E8();
    virtual void Slot1F0();
    virtual void Slot1F8();
    virtual void Slot200();
    virtual void Slot208();
    virtual void Slot210();
    virtual void Slot218();
    virtual void Slot220();
    virtual void Slot228();
    virtual void Slot230();
    virtual void Slot238();
    virtual void Slot240();
    virtual void Slot248();
    virtual void Slot250();
    virtual void Slot258();
    virtual void Slot260();
    virtual void Slot268();
    virtual void Slot270();
    virtual void Slot278();
    virtual void Slot280();
    virtual void Slot288();
    virtual void Slot290();
    virtual void Slot298();
    virtual void Slot2A0();
    virtual void Slot2A8();
    virtual void Slot2B0();
    virtual void Slot2B8();
    virtual void Slot2C0();
    virtual void Slot2C8();
    virtual void Slot2D0();
    virtual void Slot2D8();
    virtual void Slot2E0();
    virtual void Slot2E8();
    virtual void Slot2F0();
    virtual void Slot2F8();
    virtual void Slot300();
    virtual void Slot308();
    virtual void Slot310();
    virtual void Slot318();
    virtual void Slot320();
    virtual void Slot328();
    virtual void Slot330();
    virtual void Slot338();
    virtual void Slot340();
    virtual void Slot348();
    virtual void Slot350();
    virtual void Slot358();
    virtual void Slot360();
    virtual void Slot368();
    virtual void Slot370();
    virtual void Slot378();
    virtual void Slot380();
    virtual void Slot388();
    virtual void Slot390();
    virtual void Slot398();
    virtual void Slot3A0();
    virtual void Slot3A8();
    virtual void Slot3B0();
    virtual void Slot3B8();
    virtual void Slot3C0();
    virtual void Slot3C8();
    virtual void Slot3D0();
    virtual void Slot3D8();
    virtual void Slot3E0();
    virtual void Slot3E8();
    virtual void Slot3F0();
    virtual void Slot3F8();
    virtual void Slot400();
    virtual void Slot408();
    virtual void Slot410();
    virtual void Slot418();
    virtual void Slot420();
    virtual void Slot428();
    virtual void Slot430();
    virtual void Slot438();
    virtual void Slot440();
    virtual void Slot448();
    virtual void Slot450();
    virtual void Slot458();
    virtual NiAVObject* Get3D() const;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    TESObjectCELL* GetParentCell() const { return pParentCell; }

    char pad30[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    void* pLoadedData;
    void* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
};

class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    static void QueueMovingRefOperation(TESObjectREFR* apRef, bool abQueue);
};

// src: PC_PDB_2019 (TESObjectREFRTranslationEvent)
struct TESObjectREFRTranslationEvent
{
    enum REFR_TRANSLATION_EVENT_TYPE
    {
        TRANSLATION_FAILED = 0
    };
};

namespace TESObjectREFR_Events
{
void SendTranslationEvent(const NiPointer<TESObjectREFR>& arspRef, TESObjectREFRTranslationEvent::REFR_TRANSLATION_EVENT_TYPE aeType);
} // namespace TESObjectREFR_Events

// DEG_TO_RAD.
extern const float DAT_14381d0f8;

// "Object reference has no 3D or no parent cell" style message.
extern const char DAT_142da96e0[];

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);
};
} // namespace BSScript

namespace GameScript
{
// src: PC_PDB_2019 0x14140ff30
void mem_ObjectReference_SplineTranslateTo(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
{
    TESObjectCELL* pParentCell = apSelf->GetParentCell();
    NiPointer<NiAVObject> sp3D = apSelf->Get3D();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hself = apSelf->GetHandle();
    NiPointer<TESObjectREFR> spself;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hself, spself);
    if (pParentCell && sp3D)
    {
        ExtraRefrPath* pPath = static_cast<ExtraRefrPath*>(apSelf->spExtraList->GetByType(0xa1));
        if (!pPath)
        {
            pPath = new ExtraRefrPath;
            apSelf->spExtraList->AddExtra(pPath);
            apSelf->AddChange(0x80000000);
        }
        pPath->SetupSpline(apSelf->data.Location, apSelf->data.Angle, NiPoint3(arg1, arg2, arg3), NiPoint3(DAT_14381d0f8 * arg4, DAT_14381d0f8 * arg5, DAT_14381d0f8 * arg6), arg7, arg8, DAT_14381d0f8 * arg9);
        TESObjectCELL::QueueMovingRefOperation(apSelf, true);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142da96e0), auiStackID, BSScript::ErrorLogger::kError);
        TESObjectREFR_Events::SendTranslationEvent(spself, TESObjectREFRTranslationEvent::TRANSLATION_FAILED);
    }
}
} // namespace GameScript
}   // namespace f4m_14140ff30
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
