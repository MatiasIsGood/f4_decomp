#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include "Workshop_ContextData.h"
#include "Workshop_ExtraData.h"
#include "Workshop_WorkshopMenuNode.h"

class HandleManager;
class NiAVObject;

template <class LockType>
struct BSAutoLockReadLockPolicy {
    static void Lock(LockType& lock) { lock.LockForRead(); }
    static void Unlock(LockType& lock) { lock.UnlockRead(); }
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t type) const;

private:
    uint8_t listState[0x18];
};

class ExtraDataList {
public:
    void SetBendableSplineInfo(const float* sagMultiplier, const float* minSlack,
                               const NiPoint3* offset, const bool* invert);

    uint8_t referenceCountState[8];
    BaseExtraList list;
    BSReadWriteLock lock;
};

enum ITEM_REMOVE_REASON : int { kRemoveItem = 0 };

// Q14: Call member functions not declared on the shared TESObjectREFR/Actor headers using the x64 calling convention.
extern "C" int GetInventoryCount_FUN_1403fb4e0(const TESObjectREFR* reference, bool includeQuestItems, bool includeEquipped);
extern "C" void RemoveAllItems_FUN_1403fe6d0(TESObjectREFR* reference, TESObjectREFR* destination, ITEM_REMOVE_REASON reason);
extern "C" void SetProcessMe_FUN_140d8c870(Actor* actor, bool process, bool update);
extern "C" void SetGhost_FUN_140d74000(Actor* actor, bool ghost);
extern "C" void SetUnconscious_FUN_140d89f50(Actor* actor, bool unconscious);

void* ResolveExtraOrBaseReferenceData(const void* reference);

inline Actor* AsActor(TESObjectREFR* reference) {
    return reference->cFormType == 0x41 ? static_cast<Actor*>(reference) : nullptr;
}

class TESBoundObject : public TESForm {};

class BGSListForm : public TESForm {
public:
    TESForm* GetItemAtIndex(unsigned int index);
};

template <class T>
class BSScrapArray;
template <class A, class B>
struct BSTTuple;

class BGSConstructibleObject : public TESForm {
public:
    bool RefHasRequiredItems(TESObjectREFR& reference,
                             BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >* items,
                             bool allowPartial) const;

    uint8_t requirements[0x40];
    TESForm* createdObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry {
    unsigned int flags;
    BSHandleRefObject* reference;
};
extern "C" HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    typedef ObjectRefHandle Handle;

    static bool GetSmartPointer(const ObjectRefHandle& handle, NiPointer<T>& pointer) {
        const unsigned indexMask = 0x1fffff;
        const unsigned ageMask = 0x3e00000;
        const unsigned activeMask = 0x4000000;
        if (handle.iBits) {
            unsigned int index = handle.iBits & indexMask;
            unsigned int age = handle.iBits & ageMask;
            HandleEntry& entry = DAT_1438cd030[index];
            pointer = static_cast<T*>(entry.reference);
            if (!(entry.flags & activeMask) || (entry.flags & ageMask) != age ||
                (pointer->m_uiRefCount >> 11) != index) {
                pointer = 0;
            }
        } else {
            pointer = 0;
        }
        return pointer != 0;
    }

    static bool GetSmartPointer(ObjectRefHandle& handle, NiPointer<T>& pointer) {
        const unsigned indexMask = 0x1fffff;
        const unsigned ageMask = 0x3e00000;
        const unsigned activeMask = 0x4000000;
        if (handle.iBits) {
            unsigned int index = handle.iBits & indexMask;
            unsigned int age = handle.iBits & ageMask;
            HandleEntry& entry = DAT_1438cd030[index];
            pointer = static_cast<T*>(entry.reference);
            if (!(entry.flags & activeMask) || (entry.flags & ageMask) != age ||
                (pointer->m_uiRefCount >> 11) != index) {
                handle.iBits = 0;
                pointer = 0;
            }
        } else {
            pointer = 0;
        }
        return pointer != 0;
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<typename Manager::Object> {
public:
    typedef typename Manager::Handle Handle;

    explicit BSPointerHandleSmartPointer(Handle& handle) { Manager::GetSmartPointer(handle, *this); }
    explicit BSPointerHandleSmartPointer(const Handle& handle) { Manager::GetSmartPointer(handle, *this); }
};

typedef BSPointerHandleSmartPointer<ObjectRefHandleManager> ObjectRefHandleSmartPointer;

class PlayerCharacter : public Actor {
public:
    static bool IsGodMode();

    uint8_t playerState[0xb1c - sizeof(Actor)];
    uint32_t workshopTargetHandle;
};
static_assert(sizeof(Actor) == 0x490, "Actor layout");

class VatsEffectControl {
public:
    static void Disable(bool disable);
};

class TaskQueueInterface {
public:
    void QueueRebuildBendableSpline(TESObjectREFR& reference, bool immediate, NiAVObject* __restrict object);
};

class ImageSpaceEffectVatsTarget {
public:
    static void SetOverrideColor(float red, float green, float blue);
};

extern NiPointer<PlayerCharacter> pPlayer;
extern uint32_t DAT_1438cce04;
extern TaskQueueInterface* DAT_145ac64f0;
extern SettingT<INISettingCollection> fWorkshopSplineMinSlack;
extern SettingT<INISettingCollection> DAT_1436dbc40;  // fWireConnectEffectColorR
extern SettingT<INISettingCollection> DAT_1436dbc58;  // fWireConnectEffectColorG
extern SettingT<INISettingCollection> DAT_1436dbc70;  // fWireConnectEffectColorB
extern SettingT<INISettingCollection> DAT_1436dbc88;  // bWorkshopForceGreenDefaultShader
extern SettingT<INISettingCollection> DAT_1436dbca0;  // bWorkshopShaderOutlineByDefault
extern SettingT<INISettingCollection> DAT_1436dbcb8;  // fWorkshopShaderOutlineBurstAmount
extern SettingT<INISettingCollection> DAT_1436dbcd0;  // fWorkshopShaderSolidBurstAmount
extern float DAT_1467230d0;
extern void FUN_142834180();  // Clears the shader override color.

inline const Workshop::ExtraData* GetWorkshopExtraData(const TESObjectREFR& ref) {
    ExtraDataList& extra = *ref.spExtraList.pPtr;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(extra.lock);
    const uint8_t kWorkshopExtraData = 0xbf;
    return static_cast<Workshop::ExtraData*>(extra.list.GetExtraData(kWorkshopExtraData));
}

template <class T>
struct BSTArrayConstIterator {
    const T* ptr;
    explicit BSTArrayConstIterator(const T* p) : ptr(p) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return ptr != other.ptr; }
    BSTArrayConstIterator& operator++() { ++ptr; return *this; }
    const T& operator*() const { return *ptr; }
};

template <class T, class A>
inline BSTArrayConstIterator<T> begin(const BSTArray<T, A>& arr) {
    return BSTArrayConstIterator<T>(arr.size == 0 ? nullptr : static_cast<const T*>(arr.data));
}

template <class T, class A>
inline BSTArrayConstIterator<T> end(const BSTArray<T, A>& arr) {
    return BSTArrayConstIterator<T>(arr.size == 0 ? nullptr : static_cast<const T*>(arr.data) + arr.size);
}

namespace Workshop {
struct DeletedItemInfo {
    uint32_t baseFormID;
};

inline unsigned int FindDeletedCreatedObject(const ExtraData& data, unsigned int formID) {
    unsigned int index = 0;
    for (DeletedItemInfo* item : data.DeletedItemA) {
        if (item->baseFormID == formID) {
            return index;
        }
        ++index;
    }
    return UINT32_MAX;
}

enum HighlightMode {
    kDefaultHighlight,
    kInverseOutlineHighlight,
    kWireHighlight,
    kInvalidHighlight,
    kDimmedWireHighlight,
    kBlockedHighlight
};

extern void DestroyCurrentItem(const ContextData& context, bool placeItem);
extern WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int depth, unsigned int& index);
extern bool FreeBuild();
extern void InitializePlacementReference(const ContextData& context, TESBoundObject& base);
extern void SetFurnitureUsed(TESObjectREFR& reference, bool inUse);
extern bool IsMannequin(const TESObjectREFR* reference);
extern void HighlightPowerConnections(TESObjectCELL* cell);
void CreateNewReference(const ContextData& arContext, bool abWire);
}

extern void FUN_1401fc580(Workshop::HighlightMode mode);
extern ObjectRefHandle DAT_1458df96c;  // current placement reference
extern ObjectRefHandle DAT_1458dfdbc;  // active workshop reference
extern ObjectRefHandle DAT_1458dfe3c;  // shared workshop inventory
extern unsigned short DAT_1458df5dc;   // selected menu depth
extern unsigned int DAT_1458df5e0;     // selected list item
extern Workshop::WorkshopMenuNode DAT_1458e08a0;
extern TESForm* DAT_1459d6fb0;  // wire connector marker
extern TESForm* DAT_1458e0480;  // workshop wire base
extern NiPoint3 DAT_1458dfe40;

namespace Workshop {
inline ObjectRefHandle QSharedWorkshopContainer() { return DAT_1458dfe3c; }
}

static void SetPlacementHighlightMode(Workshop::HighlightMode mode) {
    if (pPlayer->workshopTargetHandle != DAT_1438cce04) {
        mode = Workshop::kInverseOutlineHighlight;
    }
    const bool outline = DAT_1436dbca0.uValue.b;
    const float solidBurst = DAT_1436dbcd0.uValue.f;
    const float outlineBurst = DAT_1436dbcb8.uValue.f;
    DAT_1467230d0 = outline ? outlineBurst : solidBurst;
    switch (mode) {
    case Workshop::kInverseOutlineHighlight:
        DAT_1467230d0 = outline ? solidBurst : outlineBurst;
        // Fall through to the default highlight color.
    case Workshop::kDefaultHighlight:
        if (!DAT_1436dbc88.uValue.b) {
            FUN_142834180();
            break;
        }
        ImageSpaceEffectVatsTarget::SetOverrideColor(0.49f, 0.99f, 0.42f);
        break;
    case Workshop::kWireHighlight:
        ImageSpaceEffectVatsTarget::SetOverrideColor(
            DAT_1436dbc40.uValue.f, DAT_1436dbc58.uValue.f, DAT_1436dbc70.uValue.f);
        break;
    case Workshop::kDimmedWireHighlight:
        ImageSpaceEffectVatsTarget::SetOverrideColor(
            DAT_1436dbc40.uValue.f - 0.1f, DAT_1436dbc58.uValue.f - 0.1f, DAT_1436dbc70.uValue.f - 0.1f);
        break;
    case Workshop::kInvalidHighlight:
        ImageSpaceEffectVatsTarget::SetOverrideColor(0.93f, 0.337f, 0.2157f);
        break;
    case Workshop::kBlockedHighlight:
        ImageSpaceEffectVatsTarget::SetOverrideColor(1.0f, 0.843f, 0.0f);
        break;
    default:
        FUN_142834180();
        break;
    }
}

// src: PC_PDB_2019 0x1402071b0
void Workshop::CreateNewReference(const ContextData& arContext, bool abWire) {
    ObjectRefHandleSmartPointer spoldItem(DAT_1458df96c);
    TESBoundObject* previousBase;
    if (spoldItem) {
        TESBoundObject* oldBase = AsActor(spoldItem)
                                      ? static_cast<TESBoundObject*>(ResolveExtraOrBaseReferenceData(spoldItem))
                                      : spoldItem->data.pObjectReference;
        previousBase = oldBase;
    } else {
        previousBase = nullptr;
    }
    DestroyCurrentItem(arContext, false);

    unsigned int uicolumn = 0;
    WorkshopMenuNode* menuNode;
    if (abWire) {
        menuNode = &DAT_1458e08a0;
    } else {
        menuNode = GetSelectedWorkshopMenuNode(DAT_1458df5dc, uicolumn);
    }
    BGSConstructibleObject* recipe = menuNode ? menuNode->pRecipe : nullptr;
    TESForm* selectedForm = (menuNode && menuNode->pForm) ? menuNode->pForm : nullptr;
    if (selectedForm == DAT_1459d6fb0) {
        selectedForm = DAT_1458e0480;
    }
    if (!recipe) {
        return;
    }

    ObjectRefHandleSmartPointer spworkshop(DAT_1458dfdbc);
    const ExtraData* workshopData = spworkshop ? GetWorkshopExtraData(*spworkshop) : nullptr;
    // Q14: Combine the free-build state with wire mode after checking both build permissions.
    const bool freePlacement = (PlayerCharacter::IsGodMode() || FreeBuild()) | abWire;

    bool hasStoredItem;
    if (workshopData) {
        hasStoredItem = FindDeletedCreatedObject(*workshopData, recipe->createdObject->GetFormID()) != UINT32_MAX ||
                        (selectedForm && workshopData->FindDeletedItem(selectedForm->GetFormID()) != UINT32_MAX);
    } else {
        hasStoredItem = false;
    }

    ObjectRefHandleSmartPointer spworkshopsharedcont(QSharedWorkshopContainer());
    if (!hasStoredItem && !freePlacement &&
        (!spworkshopsharedcont || !recipe->RefHasRequiredItems(*spworkshopsharedcont, nullptr, false))) {
        return;
    }

    TESForm* base = menuNode->pForm;
    if (!base) {
        base = recipe->createdObject;
        if (base->cFormType == 0x5e) {
            DAT_1458df5e0 = 0;
            base = static_cast<BGSListForm*>(base)->GetItemAtIndex(0);
        }
    }
    const bool placingWire = base == DAT_1459d6fb0;
    if (placingWire) {
        base = DAT_1458e0480;
    }
    if (!base) {
        return;
    }
    if (base != previousBase) {
        DAT_1458dfe40 = NiPoint3::ZERO;
        DAT_1458dfe40.y = 300.0f;
    }
    InitializePlacementReference(arContext, *static_cast<TESBoundObject*>(base));
    VatsEffectControl::Disable(true);

    ObjectRefHandleSmartPointer spref(DAT_1458df96c);
    SetFurnitureUsed(*spref, true);
    if (Actor* actor = AsActor(spref)) {
        if (!IsMannequin(spref)) {
            SetProcessMe_FUN_140d8c870(actor, false, false);
        }
        SetGhost_FUN_140d74000(actor, true);
        SetUnconscious_FUN_140d89f50(actor, true);
    } else if (GetInventoryCount_FUN_1403fb4e0(spref, true, false) > 0) {
        RemoveAllItems_FUN_1403fe6d0(spref, nullptr, kRemoveItem);
    }

    if (placingWire) {
        const int kSplineChanged = static_cast<int>(0x80000000u);
        spref->AddChange(kSplineChanged);
        float fthickness = 1.5f;
        float fslack = fWorkshopSplineMinSlack.Float();
        spref->spExtraList.pPtr->SetBendableSplineInfo(&fthickness, &fslack, nullptr, nullptr);
        DAT_145ac64f0->QueueRebuildBendableSpline(*spref, true, nullptr);

        SetPlacementHighlightMode(kWireHighlight);
        HighlightPowerConnections(spref->pParentCell);
    } else {
        FUN_1401fc580(kDefaultHighlight);
    }
}
