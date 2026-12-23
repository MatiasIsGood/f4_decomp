// src/f4staging/f4blk_140110000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x140119e10
namespace f4m_140119e10 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140119e10
{
    uint32_t saved;
    ScopedMemoryContext_140119e10(uint32_t v) throw() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~ScopedMemoryContext_140119e10() throw() { DAT_146a8c9c0 = saved; }
};

class TESForm;

class IFormFactory
{
public:
    virtual void Slot0();
    virtual TESForm* CreateForm();
    static IFormFactory* GetFormFactory(unsigned char aType) throw();
};

enum ENUM_FORM_ID
{
    ENUM_FORM_ID_NONE = 0
};

class TESDataHandler
{
public:
    static TESForm* CreateFormOfType(ENUM_FORM_ID aType);
};

// src: PC_PDB_2019 0x140119e10
TESForm* TESDataHandler::CreateFormOfType(ENUM_FORM_ID aType)
{
    ScopedMemoryContext_140119e10 scope(0x62);
    TESForm* result = 0;
    IFormFactory* factory = IFormFactory::GetFormFactory((unsigned char)aType);
    if (factory)
        result = factory->CreateForm();
    return result;
}
}   // namespace f4m_140119e10

// @f4 0x140119fe0
namespace f4m_140119fe0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
    long uiRefCount;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

class TESForm;
class TESBoundObject;
class TESObjectCELL;
class BGSKeyword;

class TESForm
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4a0();
    virtual void Unk4a8();
    virtual void Unk4b0();
    virtual void Unk4b8();
    virtual void Unk4c0();
    virtual void Unk4c8();
    virtual void Unk4d0();
    virtual void Unk4d8();
    virtual void Unk4e0();
    virtual void Unk4e8();
    virtual void Unk4f0();
    virtual void Unk4f8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void SetNoRespawn(bool abNoRespawn);
    void SetTemporary();
    uint8_t unk08[0x12];
    uint8_t cFormType;
    uint8_t unk1b[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }
    TESObjectREFR();
    void CopyInventoryList(TESObjectREFR* apTarget, bool abA, bool abB) const;
    BSPointerHandle<TESObjectREFR> GetHandle();
    void SetItemOriginalReference(BSPointerHandle<TESObjectREFR> ahRef, bool abFlag, TESForm* apForm);
    bool GetRefRespawns() const;
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
    void IncRefCount() { BSHandleRefObject::IncRefCount(); }
    void DecRefCount() { BSHandleRefObject::DecRefCount(); }
    uint8_t unk30[0x88];
    TESObjectCELL* pParentCell;
    uint8_t unkc0[0x10];
    NiPoint3 kLocation;
    uint8_t unkdc[0x34];
};

class BGSListForm
{
public:
    uint32_t QSizeOfArray() const;
    TESForm* GetItemAtFormListIndex(uint32_t auiIndex);
};

class PackageLocation
{
public:
    TESObjectREFR* GetLocReference() const;
    TESForm* FUN_140726790() const;
};

class TESFaction
{
public:
    bool TryResetVendorContainer();
    uint8_t unk00[0xac];
    uint32_t uiVendorRadius;
    uint8_t unkb0[8];
    PackageLocation* pVendorLocation;
    uint8_t unkc0[0x10];
    TESObjectREFR* pVendorContainer;
};

class Actor : public TESObjectREFR
{
public:
    uint8_t unk110[0x220];
    TESFaction* pVendorFaction;
};

template <class T>
class NiPointer
{
public:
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

extern NiPointer<TESObjectREFR> DAT_1458d31b8;
extern TESBoundObject* DAT_1458d3068;
extern BGSListForm* DAT_1458d3198;
extern float DAT_142c57a78;

class TESDataHandler
{
public:
    void ClearBarterContainer();
    void EnumReferencesCloseToPoint(TESObjectCELL* apCell, const NiPoint3& arPos, float afRadius, const NiPoint3& arPos2, float afRadius2, bool (*apFunc)(TESObjectREFR*, __int64), __int64 aiData);
    void EnumReferencesCloseToRef(TESObjectREFR* apRef, float afRadius, const NiPoint3& arPos, float afRadius2, bool (*apFunc)(TESObjectREFR*, __int64), __int64 aiData);
    static bool FillBarterContainer(TESObjectREFR* apRef, __int64 aiData);
    BSPointerHandle<TESObjectREFR> CreateBarterContainer(TESObjectREFR* apVendor);
};

// src: PC_PDB_2019 0x140119fe0 (Shared/FileIO/TESDataHandler.cpp)
BSPointerHandle<TESObjectREFR> TESDataHandler::CreateBarterContainer(TESObjectREFR* apVendor)
{
    MemoryContextScope scope(0x5f);
    ClearBarterContainer();
    DAT_1458d31b8 = new TESObjectREFR;
    DAT_1458d31b8->SetTemporary();
    DAT_1458d31b8->SetObjectReference(DAT_1458d3068);
    apVendor->CopyInventoryList(DAT_1458d31b8, true, false);
    DAT_1458d31b8->SetItemOriginalReference(apVendor->GetHandle(), false, 0);
    Actor* pActor = apVendor->cFormType == 0x41 ? static_cast<Actor*>(apVendor) : 0;
    if (pActor)
    {
        TESFaction* pFaction = pActor->pVendorFaction;
        if (pFaction)
        {
            TESObjectREFR* pContainer = pFaction->pVendorContainer;
            BGSListForm* pList = DAT_1458d3198;
            uint32_t uiCount = 0;
            uint32_t uiIndex = 0;
            if (pList)
            {
                uiCount = pList->QSizeOfArray();
                if (!pContainer && uiCount)
                {
                    BGSKeyword* pKeyword = (BGSKeyword*)pList->GetItemAtFormListIndex(0);
                    if (pKeyword)
                        pContainer = pActor->GetLinkedRef(pKeyword);
                    uiIndex = 1;
                }
            }
            bool bReset = pFaction->TryResetVendorContainer();
            for (;;)
            {
                if (pContainer)
                {
                    if (bReset && pContainer != pFaction->pVendorContainer)
                        pContainer->SetNoRespawn(!pContainer->GetRefRespawns());
                    pContainer->CopyInventoryList(DAT_1458d31b8, false, true);
                    DAT_1458d31b8->SetItemOriginalReference(pContainer->GetHandle(), false, 0);
                }
                if (!pList || uiIndex >= uiCount)
                    break;
                BGSKeyword* pKeyword = (BGSKeyword*)pList->GetItemAtFormListIndex(uiIndex);
                pContainer = pKeyword ? pActor->GetLinkedRef(pKeyword) : 0;
                ++uiIndex;
            }
            if (pFaction->pVendorLocation)
            {
                TESObjectREFR* pRef = pFaction->pVendorLocation->GetLocReference();
                if (pFaction->pVendorLocation->FUN_140726790())
                    EnumReferencesCloseToRef(apVendor, DAT_142c57a78, apVendor->kLocation, DAT_142c57a78, FillBarterContainer, (__int64)apVendor);
                else if (pRef)
                {
                    float fRadius = (float)pFaction->uiVendorRadius;
                    EnumReferencesCloseToPoint(pRef->pParentCell, pRef->kLocation, fRadius, pRef->kLocation, fRadius, FillBarterContainer, (__int64)apVendor);
                }
            }
        }
    }
    return DAT_1458d31b8->GetHandle();
}
}   // namespace f4m_140119fe0
