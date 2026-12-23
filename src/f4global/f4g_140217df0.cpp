// src: PC_PDB_2019 0x140217df0
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include <stddef.h>
#include "NiPointer.h"
#include "Workshop_ContextData.h"
#include "MemoryManager.h"
#include "Setting.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

struct RefHandleEntry
{
    unsigned bits;
    BSHandleRefObject* object;
};
extern RefHandleEntry DAT_1438cd030[];

// The handle lookup is an inline template in the game's headers: this unit sees its body and calls the kept copy.
// src: PC_PDB_2019 0x14000ab60
// @f4-second-body 0x14000ab60
template<> bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<TESObjectREFR>& result)
{
    if (handle.iBits)
    {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned generation = handle.iBits & 0x3e00000;
        RefHandleEntry& entry = DAT_1438cd030[index];
        result = static_cast<TESObjectREFR*>(entry.object);
        if (!(entry.bits & 0x4000000) || (entry.bits & 0x3e00000) != generation ||
            (result->m_uiRefCount >> 11) != index)
        {
            handle.iBits = 0;
            result = 0;
        }
    }
    else
    {
        result = 0;
    }
    return result != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

class PlayerCharacter : public Actor {
public:
    char unkActorEnd[0xb1c - sizeof(Actor)];
    ObjectRefHandle hWorkshopTarget;   // 0xb1c
};
static_assert(offsetof(PlayerCharacter, hWorkshopTarget) == 0xb1c, "PlayerCharacter::hWorkshopTarget");
extern NiPointer<PlayerCharacter> pPlayer;   // 0x145aa4388

class BGSKeyword;
class ExtraDataList;
class PlayerCamera {
public:
    void SetAllowAutoVanityMode(bool abAllow);   // 0x14124a850
    void Force3rdPerson();                       // 0x14124a520
};
class BSInputEnableLayer {
public:
    unsigned int DecRef();                       // 0x141b22460
};

struct ExtraDataVisitor {
    bool* pbFound;
};

namespace Workshop {
    struct WorkshopModeEvent {
        WorkshopModeEvent(TESObjectREFR* apWorkshop, bool abStart) : spWorkshop(apWorkshop), Start(abStart) {}
        NiPointer<TESObjectREFR> spWorkshop;
        bool Start;
    };
}
template<class T> class BSTEventSource;
template<> class BSTEventSource<Workshop::WorkshopModeEvent> {
public:
    void Notify(const Workshop::WorkshopModeEvent& arEvent);   // 0x1402478c0
};
namespace Workshop {
    template<class T> BSTEventSource<T>& QSource();             // 0x14022a520
}

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;   // BSUntypedPointerHandle<21,5>::hNull
extern bool DAT_1458df5f0;
extern bool DAT_1458df5eb;
extern bool DAT_1458df5ec;
extern bool DAT_1436dba81;
extern ObjectRefHandle DAT_1458df96c;
extern bool DAT_146721f54;
extern NiPoint3 DAT_1458dfe40;
extern ObjectRefHandle DAT_1458dfdbc;
extern ObjectRefHandle DAT_1458dfdb4;
extern uint32_t DAT_1458df5fc;
extern ObjectRefHandle DAT_1458dfdb8;
extern uint32_t DAT_1458df600;
extern ObjectRefHandle DAT_1458dfdac;
extern uint32_t DAT_1458df5f4;
// The placement Z rotation, a float: Workshop::RecenterPlacementRef (0x1401f4e50) reads it with a float load and adds
// the context's angle. The symbols have no entry for it. Reset here with 0.0f.
extern float DAT_1458df604;
extern bool DAT_1458df5df;
extern bool DAT_1458df5de;
extern BSInputEnableLayer* DAT_1458df738;
extern bool DAT_1458df5e5;
extern bool DAT_1458df5f2;
extern BGSKeyword* DAT_1458e0970;
extern PlayerCamera* DAT_1458ceb28;
extern Setting DAT_1436dbcd0;
extern Setting DAT_1436dbcb8;
extern Setting DAT_1436dbca0;
extern float DAT_1467230d0;
extern Setting DAT_1436dbc88;
extern Setting DAT_1436dbc40;
extern Setting DAT_1436dbc58;
extern Setting DAT_1436dbc70;
extern bool DAT_1458df5ed;
extern BSTArray<void*, BSTArrayHeapAllocator> DAT_1458e07b0;
extern BSTArray<void*, BSTArrayHeapAllocator> DAT_1458e07c8;

class ImageSpaceEffectVatsTarget {
public:
    static void SetOverrideColor(float afRed, float afGreen, float afBlue);   // 0x1428340f0
};
void ClearOverrideColor_FUN_142834180();
class VatsEffectControl {
public:
    static void Disable(bool abImmediate);   // 0x1401e82a0
};
class WorkshopMenu {
public:
    static void HideWorkshopMenu(bool abAllowReentry);   // 0x140befd70
};
// Stand-in for ExtraDataList::ForEachLinkedRefChild<lambda>(lambda&, BGSKeyword*): the lambda captures one bool by
// reference; its generated name cannot be written here, so the capture block is a named struct.
void VisitWorkshopExtraData_FUN_140226110(ExtraDataList* apList, ExtraDataVisitor* apVisitor, BGSKeyword* apKeyword);

namespace Workshop {
    namespace { void RemovePhysicsForScrappableWorkshopReferences(); }
    void CancelActiveEdit(const ContextData& arContext);                 // 0x14020b6e0
    void DestroyCurrentItem(const ContextData& arContext, bool abFlag);  // 0x14020cce0
    void DestroySharedWorkshopContainer();                               // 0x14020e1f0
    void DropUnsupportedItems(const ContextData& arContext);             // 0x14020fc00
    void ProcessExitWorkshop(const ContextData& arContext, bool aAllowReentry);
}

void Workshop::ProcessExitWorkshop(const ContextData& arContext, bool aAllowReentry)
{
    RemovePhysicsForScrappableWorkshopReferences();

    DAT_1458df5eb = false;
    DAT_1458df5ec = false;
    bool bResetSelection = !DAT_1458df5f0 && DAT_1436dba81;

    CancelActiveEdit(arContext);
    if (bResetSelection) {
        DAT_1458df96c.iBits = DAT_1438cce04.iBits;
    }
    DAT_146721f54 = true;
    DestroyCurrentItem(arContext, false);

    DAT_1458dfe40.x = NiPoint3::ZERO.x;
    DAT_1458dfe40.z = NiPoint3::ZERO.z;
    DAT_1458df96c.iBits = DAT_1438cce04.iBits;
    DAT_1458dfe40.y = 300.0f;
    DAT_1458dfdb4.iBits = DAT_1438cce04.iBits;
    DAT_1458df5fc = 0;
    DAT_1458dfdb8.iBits = DAT_1438cce04.iBits;
    DAT_1458df600 = 0;
    DAT_1458dfdac.iBits = DAT_1438cce04.iBits;
    DAT_1458df5f4 = 0;
    DAT_1458df604 = 0.0f;
    DAT_1458df5df = false;
    DAT_1458df5de = false;

    NiPointer<TESObjectREFR> spworkshop;
    ObjectRefHandleManager::GetSmartPointer(DAT_1458dfdbc, spworkshop);
    DAT_1458dfdbc.iBits = DAT_1438cce04.iBits;

    VatsEffectControl::Disable(true);
    DestroySharedWorkshopContainer();

    BSInputEnableLayer* pLayer = DAT_1458df738;
    if (pLayer) {
        DAT_1458df738 = 0;
        if (pLayer->DecRef() == 0) {
            MemoryManager::Instance().Deallocate(pLayer, false);
        }
    }

    bool bWasThirdPerson = DAT_1458df5e5;
    DAT_1436dba81 = true;
    DAT_1458df5e5 = false;
    WorkshopMenu::HideWorkshopMenu(aAllowReentry);
    DAT_1458df5f2 = false;

    if (spworkshop) {
        bool bFound = false;
        if (DAT_1458e0970) {
            ExtraDataList* pList = spworkshop->spExtraList.pPtr;
            ExtraDataVisitor kVisitor = { &bFound };
            VisitWorkshopExtraData_FUN_140226110(pList, &kVisitor, DAT_1458e0970);
        }
    }

    DAT_1458ceb28->SetAllowAutoVanityMode(true);
    // highlight for the current workshop selection
    int32_t iMode = 6;
    if (pPlayer->hWorkshopTarget.iBits != DAT_1438cce04.iBits) {
        iMode = 1;
    }
    DAT_1467230d0 = DAT_1436dbca0.uValue.b ? DAT_1436dbcb8.uValue.f : DAT_1436dbcd0.uValue.f;
    switch (iMode) {
    case 1:
        DAT_1467230d0 = DAT_1436dbca0.uValue.b ? DAT_1436dbcd0.uValue.f : DAT_1436dbcb8.uValue.f;
    case 0:
        if (DAT_1436dbc88.uValue.b) {
            ImageSpaceEffectVatsTarget::SetOverrideColor(0.49f, 0.99f, 0.42f);
            break;
        }
        ClearOverrideColor_FUN_142834180();
        break;
    case 2:
        ImageSpaceEffectVatsTarget::SetOverrideColor(DAT_1436dbc40.Float(), DAT_1436dbc58.Float(), DAT_1436dbc70.Float());
        break;
    case 4:
        ImageSpaceEffectVatsTarget::SetOverrideColor(DAT_1436dbc40.Float() - 0.1f, DAT_1436dbc58.Float() - 0.1f, DAT_1436dbc70.Float() - 0.1f);
        break;
    case 3:
        ImageSpaceEffectVatsTarget::SetOverrideColor(0.93f, 0.337f, 0.2157f);
        break;
    case 5:
        ImageSpaceEffectVatsTarget::SetOverrideColor(1.0f, 0.843f, 0.0f);
        break;
    default:
        ClearOverrideColor_FUN_142834180();
        break;
    }
    DropUnsupportedItems(arContext);
    if (bWasThirdPerson && !DAT_1458df5ed) {
        DAT_1458ceb28->Force3rdPerson();
    }

    if (DAT_1458e07b0.data) {
        DAT_1458e07b0.Deallocate();
        DAT_1458e07b0.size = 0;
    }
    if (DAT_1458e07c8.data) {
        DAT_1458e07c8.Deallocate();
        DAT_1458e07c8.size = 0;
    }

    QSource<WorkshopModeEvent>().Notify(WorkshopModeEvent(spworkshop, false));
}
