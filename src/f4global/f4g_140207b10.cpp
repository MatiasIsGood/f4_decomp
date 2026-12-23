#include "f4_common.h"
#include "TESObjectREFR.h"
#include "ActorValue.h"
#include "ActorValueOwner.h"
#include "BSTSingletonImplicit.h"
#include "BSTEventSource.h"
#include "Workshop_ContextData.h"
#include "Workshop_ExtraData.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"

class HandleManager;
class BGSKeyword;
class BGSLocation;
class BGSLocationRefType;
class ExtraDataList;
class TESForm;

#include "NiPointer.h"

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer() {}
    using NiPointer<TESObjectREFR>::operator=;
};

template <class TObject, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<TObject>& arSmartPointer);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<TObject>& arSmartPointer);
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefrSmartPointer;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

class TESContainer
{
public:
    static bool ContainerCanHoldForm(const TESForm* apForm);
};

class BGSLocation
{
public:
    void AddNewSpecialRef(TESObjectREFR* apRef, BGSLocationRefType* apType);
};

namespace UIUtils { void PlayMenuSound(const char* apSound); }
namespace SendHUDMessage { void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning); }

// TESObjectREFR members (called by address)
BSExtraData* FUN_140045ee0(const TESObjectREFR* apRefr, unsigned char aeType);
bool FUN_1403f4070(const TESObjectREFR* apRefr);
class TESObjectREFRCalls : public TESObjectREFR
{
public:
    RefrHandle FUN_140411410();
};
inline void ShowWorkshopMessage(const char* apMessage)
{
    if (apMessage && *apMessage)
        SendHUDMessage::ShowHUDMessage(apMessage, 0, true, true);
}
TESObjectREFR* FUN_140481000(TESObjectREFR* apRefr, BGSKeyword* apKeyword);
void FUN_140481020(TESObjectREFR* apRefr, TESObjectREFR* apLinked, BGSKeyword* apKeyword);
int FUN_1403fb4e0(const TESObjectREFR* apRefr, bool abUseDataHandlerInventory, bool abUseMergedInventory);
void FUN_1403fe6d0(TESObjectREFR* apRefr, TESObjectREFR* apTarget, int aeReason);
void FUN_1403f9380(TESObjectREFR* apRefr, TESObjectREFR* apItem, int aiCount);
BGSLocation* FUN_14040eff0(const TESObjectREFR* apRefr);
BGSLocationRefType* FUN_140480c40(const TESObjectREFR* apRefr);
short FUN_14008b350(const ExtraDataList* apList);
bool FUN_140201210(TESObjectREFR* apRefr);
bool FUN_140201250(TESObjectREFR* apRefr);

extern RefrHandle DAT_1458dfdbc;
extern bool DAT_1458df615;
extern BGSKeyword* DAT_1458dffe8;
extern BGSKeyword* DAT_1458dff40;
extern const char* DAT_1436dc098;
extern const char* DAT_1436dc0b0;

typedef void* (*RefrGetter)(TESObjectREFR*);

namespace Workshop
{
    struct ItemDestroyedEvent
    {
        ItemDestroyedEvent(TESObjectREFR* apWorkshop, TESObjectREFR* apItem) : spWorkshop(apWorkshop), spItem(apItem) {}
        NiPointer<TESObjectREFR> spWorkshop;
        NiPointer<TESObjectREFR> spItem;
    };

    template <class T> BSTEventSource<T>& QSource();
    bool IsMannequin(const TESObjectREFR* apRefr);
    bool IsWorkshopItem(const TESObjectREFR& arRefr);
    void RefillSharedWorkshopContainer();
    void RecalculateResources(TESObjectREFR& arWorkshop);
    void CalculatePowerRating(const TESObjectREFR& arWorkshop);
    void DeleteWorkshopItem(TESObjectREFR* apRefr);
    void FinishDestroyItem(const ContextData& arContext, RefrSmartPointer& arspRefr, bool aRemovingAttachedWire);
    namespace Budget { void RemoveObject(TESObjectREFR& arRefr); }
}

void FUN_140245ac0(BSTEventSource<Workshop::ItemDestroyedEvent>* apSource, const Workshop::ItemDestroyedEvent& arEvent);


inline float GetPowerAV(const ActorValueOwner& arOwner) { return arOwner.GetBaseActorValue(*ActorValue::QInstance().pPOWER_REQUIRED); }
inline short GetStackCount(TESObjectREFR* apRefr) { return FUN_14008b350(apRefr->spExtraList.pPtr); }
inline short GetStackCount2(const TESObjectREFR& arRefr) { return FUN_14008b350(arRefr.spExtraList.pPtr); }
__forceinline float GetPowerAV2(TESObjectREFR* apRefr) { ActorValue& rAV = ActorValue::QInstance(); return apRefr->GetBaseActorValue(*rAV.pPOWER_REQUIRED); }
namespace Workshop
{
    // src: PC_PDB_2019 0x140207b10
    void DestroyItem(const ContextData& arContext, RefrSmartPointer& arspRefr, bool aPreExisting, bool aRemovingAttachedWire, bool aBatch)
    {
        TESObjectREFR* pRefr = (TESObjectREFR*)arspRefr;
        if (!pRefr)
            return;

        bool bNotActor = (*(RefrGetter*)(*(void***)pRefr + 181))(pRefr) == 0;
        bool bStoreInWorkshop = TESContainer::ContainerCanHoldForm((const TESForm*)pRefr->data.pObjectReference) && bNotActor;

        RefrSmartPointer spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdbc, spworkshop);
        bool bSpline = FUN_1403f4070((TESObjectREFR*)arspRefr);
        if (aPreExisting && !bStoreInWorkshop && !bSpline && spworkshop)
        {
            ExtraData* pExtra = (ExtraData*)FUN_140045ee0(spworkshop, 0xbf);
            if (pExtra)
            {
                DAT_1458df615 = true;
                pExtra->AddDeletedItem(*arspRefr);
                if (!aBatch)
                    UIUtils::PlayMenuSound("UIWorkshopModeItemStore");
            }
        }

        FinishDestroyItem(arContext, arspRefr, aRemovingAttachedWire);

        RefrSmartPointer spworkshopContainer;
        if (spworkshop)
        {
            if (((const TESForm*)spworkshop->data.pObjectReference)->cFormType == 0x1f)
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(static_cast<TESObjectREFRCalls*>((TESObjectREFR*)spworkshop)->FUN_140411410(), spworkshopContainer);
            else
                spworkshopContainer = FUN_140481000(spworkshop, DAT_1458dffe8);

            if (spworkshopContainer)
            {
                TESObjectREFR* pMannequin = arspRefr->cFormType == 0x41 ? (TESObjectREFR*)arspRefr : 0;
                if (aPreExisting)
                {
                    if (FUN_1403fb4e0(arspRefr, true, false) > 0 && (!pMannequin || IsMannequin(arspRefr)))
                    {
                        FUN_1403fe6d0(arspRefr, spworkshopContainer, 0);
                        if (!aBatch)
                            ShowWorkshopMessage(DAT_1436dc098);
                        RefillSharedWorkshopContainer();
                    }
                    else if (bStoreInWorkshop)
                    {
                        ExtraDataList* pList = arspRefr->spExtraList.pPtr;
                        short sCount = FUN_14008b350(pList);
                        FUN_1403f9380(spworkshop, arspRefr, sCount);
                        if (!aBatch)
                            ShowWorkshopMessage(DAT_1436dc0b0);
                        RefillSharedWorkshopContainer();
                    }
                }
            }
        }

        if (IsWorkshopItem(*arspRefr))
        {
            TESObjectREFR* pItem = (TESObjectREFR*)arspRefr;
            FUN_140481020(pItem, 0, DAT_1458dff40);
            if (spworkshop && FUN_140480c40(pItem))
                FUN_14040eff0(spworkshop)->AddNewSpecialRef(pItem, 0);
        }

        if (aPreExisting)
        {
            if (spworkshop)
            {
                if (FUN_1403f4070(arspRefr)
                    || GetPowerAV2(arspRefr) > 0.0f
                    || FUN_140201250(arspRefr)
                    || FUN_140201210(arspRefr))
                {
                    CalculatePowerRating(*spworkshop);
                    RecalculateResources(*spworkshop);
                }
            }
            {
                ItemDestroyedEvent kEvent(spworkshop, arspRefr);
                FUN_140245ac0(&QSource<ItemDestroyedEvent>(), kEvent);
            }
            Budget::RemoveObject(*arspRefr);
        }
        DeleteWorkshopItem(arspRefr);
    }
}
