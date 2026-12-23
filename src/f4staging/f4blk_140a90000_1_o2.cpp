// src/f4staging/f4blk_140a90000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include <type_traits>
#include <xmmintrin.h>

// @f4 0x140a91080
namespace f4m_140a91080 {
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }

private:
    const char* entry;
};

class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;
};

class BSInputEnableManager {
public:
    bool UserEventEnabled(unsigned int flags) const;
};

class UI {
public:
    bool IsMenuMode() const { return menuModeCount > 0; }

private:
    char beforeMenuModeCount[0x1e0];
    unsigned int menuModeCount;
};

namespace UserEvents {
enum { kActivate = 4 };
const BSFixedString& QQCTakeItem();
const BSFixedString& QQCOpenTransferMenu();
const BSFixedString& QQuickContainerUp();
const BSFixedString& QQuickContainerDown();
const BSFixedString& QQuickContainerPerk();
}

extern "C" BSInputEnableManager* DAT_1458d0780;
extern "C" UI* DAT_1458d0898;

template <size_t Bytes>
class BSTSmallArrayHeapAllocator {
    unsigned int capacity;
    union {
        void* heap;
        uint64_t local[Bytes / sizeof(uint64_t)];
    };
};

template <class T, class Allocator>
class BSTArray : private Allocator, public BSTArrayBase {};

class InventoryItemDisplayData;

struct QuickContainerStateData {
    BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>> items;
    char remainingData[0x30];
};

class QuickContainerStateEvent {
public:
    typedef QuickContainerStateData Value;
};

template <class Event>
class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();

    bool QHasValue() const
    {
        BSAutoLock<BSSpinLock> lock(valueLock);
        return hasValue;
    }

    typename Event::Value value;

private:
    bool hasValue;
    char valuePadding[7];
    mutable BSSpinLock valueLock;
};

class HUDQuickContainerDataModel {
    virtual bool ShouldHandleEvent(const InputEvent* event);
    bool GetPipboyActive() const;

    char beforeQuickContainerState[0x38];
    BSTValueEventSource<QuickContainerStateEvent> quickContainerState;
};

// src: PC_PDB_2019 0x140a91080
bool HUDQuickContainerDataModel::ShouldHandleEvent(const InputEvent* event)
{
    return quickContainerState.QHasValue() && !GetPipboyActive() &&
           DAT_1458d0780->UserEventEnabled(UserEvents::kActivate) &&
           !DAT_1458d0898->IsMenuMode() &&
           (event->QUserEvent() == UserEvents::QQCTakeItem() ||
            event->QUserEvent() == UserEvents::QQCOpenTransferMenu() ||
            (quickContainerState.value.items.size != 0 && event->QUserEvent() == UserEvents::QQuickContainerUp()) ||
            (quickContainerState.value.items.size != 0 && event->QUserEvent() == UserEvents::QQuickContainerDown()) ||
            event->QUserEvent() == UserEvents::QQuickContainerPerk());
}
}   // namespace f4m_140a91080

// @f4 0x140a91570
namespace f4m_140a91570 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// A pooled string: equal strings share one entry.  src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const char* pData;
};

// Sent when a menu opens or closes.  src: PC_PDB_2019 (MenuOpenCloseEvent)
class MenuOpenCloseEvent {
public:
    BSFixedString MenuName;
    bool bOpening;
};

class HUDModeEvent;
class OpenContainerMenuEventData;
class TESContainerChangedEvent;
class ClearQuickContainerEvent;
class MenuModeChangeEvent;

// The input event user base.  src: PC_PDB_2019 (BSInputEventUser)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();

    bool bInputEventHandlingEnabled;
};

// A BSTArray<BSFixedString,BSTArrayHeapAllocator>.
class Unknown140a91570MenuArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // The index of a menu name in the array, or -1.
    int32_t GetItemIndex(const BSFixedString& arName) const
    {
        int32_t index = -1;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && index == -1; ++i) {
            if (static_cast<const BSFixedString*>(data)[i] == arName) {
                index = i;
            }
        }
        return index;
    }
};

// The HUD's quick container data.  src: PC_PDB_2019 (HUDQuickContainerDataModel); the members before
// OverridingMenusA are not modelled
class HUDQuickContainerDataModel : public BSInputEventUser,
                                   public BSTEventSink<MenuOpenCloseEvent>,
                                   public BSTEventSink<HUDModeEvent>,
                                   public BSTEventSink<OpenContainerMenuEventData>,
                                   public BSTEventSink<TESContainerChangedEvent>,
                                   public BSTEventSink<ClearQuickContainerEvent>,
                                   public BSTEventSink<MenuModeChangeEvent> {
private:
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>*);

    void UpdateRolloverSuppressed();

    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    Unknown140a91570MenuArray OverridingMenusA;
    uint64_t LastRepeatTime;
    int32_t TopItemIndex;
    int32_t SelectedItemIndex;
    int32_t TotalItemCount;
    int32_t ExcludingMenusOpenCounter;
    bool RefreshContainerSize;
    bool ReceivedActivatePress;
    bool NextContainerActivated;
};

// Counts the open menus that hide the quick container; a closing one also asks for the container size again.
// src: PC_PDB_2019 0x140a91570
BSEventNotifyControl HUDQuickContainerDataModel::ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>*)
{
    if (OverridingMenusA.GetItemIndex(arEvent.MenuName) != -1) {
        if (!arEvent.bOpening) {
            --ExcludingMenusOpenCounter;
            RefreshContainerSize = true;
        } else {
            ++ExcludingMenusOpenCounter;
        }
        UpdateRolloverSuppressed();
    }
    return BSEventNotify_Continue;
}
}   // namespace f4m_140a91570

// @f4 0x140a91600
namespace f4m_140a91600 {
// src: reasoned name. The fields this function touches.
struct Record_140a91600 {
    char unk0[0x218];
    void* collection;  // 218
};

void FUN_140a4f390(void* collection, void* item);  // adds the item
void FUN_140a91950(void* owner);  // the follow-up on the containing object

// src: reasoned name. Adds the held item to the collection at +0x218, runs the follow-up on the containing object (-0x18) and returns 0.
uint32_t FUN_140a91600(Record_140a91600* record, void* const* item)
{
    FUN_140a4f390(&record->collection, *item);
    FUN_140a91950(reinterpret_cast<char*>(record) - 0x18);
    return 0;
}
}   // namespace f4m_140a91600

// @f4 0x140a918f0
namespace f4m_140a918f0 {
struct Source;

// src: reasoned name
struct Part {
    char unknown000[1];
};

// src: reasoned name
struct Manager {
    char unknown000[0x10];
    Part part;
};

// src: reasoned name
struct Heap {
    char unknown000[0x10];
    Part pool;
};

// src: reasoned name
struct Event {
    char unknown000[8];
    bool handled;
};

// src: reasoned name
struct Request {
    bool first;
    bool second;
};

extern Manager* DAT_145a65b10;
extern Heap* DAT_1458cec18;
extern char DAT_145a65bc0[];

Manager* FUN_140a9bd90(char* storage, Part* pool);
void FUN_140aa34e0(Part* part, Request* request);

// On an unhandled event, sends a request to the manager (created on first use); always continues.
int FUN_140a918f0(Source* source, Event* event)
{
    if (!event->handled) {
        Request request = { true, true };
        Manager* manager = DAT_145a65b10;
        if (!manager) {
            manager = FUN_140a9bd90(DAT_145a65bc0, &DAT_1458cec18->pool);
            DAT_145a65b10 = manager;
        }
        FUN_140aa34e0(&manager->part, &request);
    }
    return 0;
}
}   // namespace f4m_140a918f0

// @f4 0x140a91a40
namespace f4m_140a91a40 {
// src: PC_PDB_2019 0x140a91a40 (reference handle types)
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle&);
};

template <class T>
class NiPointer {
public:
    ~NiPointer() {
        if (object) {
            object->DecRefCount();
        }
    }

private:
    T* object;
};

// src: reasoned from the deferred values passed to the visibility predicate
template <class Value>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional() { Reset(); }

    void Reset() {
        if (hasValue) {
            reinterpret_cast<Value*>(&storage)->~Value();
        }
        hasValue = false;
    }

    typename std::aligned_storage<sizeof(Value), __alignof(Value)>::type storage;
    bool hasValue;
};

template <class Value, class Capture>
struct DeferredValue {
    explicit DeferredValue(const Capture& capture) : compute(capture) {}

    BSTOptional<Value> result;
    Capture compute;
};

class HUDQuickContainerDataModel;

// src: reasoned from the query dependencies
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef NiPointer<TESObjectREFR> ObjectRefPtr;

struct ResolvePickedRef {
    const ObjectRefHandle* handle;
};

typedef DeferredValue<ObjectRefPtr, ResolvePickedRef> PickedRef;

struct PickedRefQuery {
    PickedRef* pickedRef;
};

struct DataModelQuery {
    HUDQuickContainerDataModel* model;
};

typedef DeferredValue<bool, PickedRefQuery> RefTest;
typedef DeferredValue<bool, DataModelQuery> ModelTest;

enum ENUM_FORM_ID : int;
typedef DeferredValue<ENUM_FORM_ID, PickedRefQuery> PickedFormType;

struct PowerArmorWorkbenchTest {
    RefTest* isFurniture;
    PickedRefQuery* getIsPowerArmorWorkBench;
};

typedef DeferredValue<bool, PowerArmorWorkbenchTest> PowerArmorWorkbench;

struct BusyPowerArmorTest {
    PickedRef* pickedRef;
    PowerArmorWorkbench* isPowerArmorWorkbench;
};

typedef DeferredValue<bool, BusyPowerArmorTest> BusyPowerArmor;

struct FormTypeTest {
    PickedFormType* etype;
    PickedRef* pickedRef;
};

struct PassesFormTypeTest {
    FormTypeTest* getPassesFormTypeTest;
};

typedef DeferredValue<bool, PassesFormTypeTest> FormTest;

struct SuppressQuickContainerTest {
    SuppressQuickContainerTest(BSTOptional<bool>& usePerkButton, BSTOptional<bool>& useCommandModeInstead,
                               RefTest& isDestroyed, RefTest& isActivateParentOnly, ModelTest& canBeVisible,
                               BusyPowerArmor& isBusyPowerArmor, RefTest& isActivationBlocked,
                               RefTest& passesContainerFilter, ModelTest& multiActivateMenuActive,
                               ModelTest& rolloverSuppressed)
        : usePerkButton(&usePerkButton), useCommandModeInstead(&useCommandModeInstead),
          isDestroyed(&isDestroyed), isActivateParentOnly(&isActivateParentOnly),
          canBeVisible(&canBeVisible), isBusyPowerArmor(&isBusyPowerArmor),
          isActivationBlocked(&isActivationBlocked), passesContainerFilter(&passesContainerFilter),
          multiActivateMenuActive(&multiActivateMenuActive), rolloverSuppressed(&rolloverSuppressed) {}

    BSTOptional<bool>* usePerkButton;
    BSTOptional<bool>* useCommandModeInstead;
    RefTest* isDestroyed;
    RefTest* isActivateParentOnly;
    ModelTest* canBeVisible;
    BusyPowerArmor* isBusyPowerArmor;
    RefTest* isActivationBlocked;
    RefTest* passesContainerFilter;
    ModelTest* multiActivateMenuActive;
    ModelTest* rolloverSuppressed;
};

struct SuppressionTest {
    explicit SuppressionTest(const SuppressQuickContainerTest& capture) : compute(capture) {}

    BSTOptional<bool> result;
    SuppressQuickContainerTest compute;
};

inline SuppressQuickContainerTest BindSuppressQuickContainerTest(BSTOptional<bool>& usePerkButton, BSTOptional<bool>& useCommandModeInstead, RefTest& isDestroyed, RefTest& isActivateParentOnly, ModelTest& canBeVisible, BusyPowerArmor& isBusyPowerArmor, RefTest& isActivationBlocked, RefTest& passesContainerFilter, ModelTest& multiActivateMenuActive, ModelTest& rolloverSuppressed) {
    return SuppressQuickContainerTest(usePerkButton, useCommandModeInstead, isDestroyed, isActivateParentOnly, canBeVisible, isBusyPowerArmor, isActivationBlocked, passesContainerFilter, multiActivateMenuActive, rolloverSuppressed);
}

struct ShowQuickContainerTest {
    ShowQuickContainerTest(PickedRef& pickedRef, ModelTest& excludingMenuGoingToShow, RefTest& hasContainer,
                           SuppressionTest& suppressQuickContainer, BSTOptional<bool>& playerIsGrabbing,
                           BSTOptional<bool>& inIronSights, FormTest& passesFormTypeTest)
        : pickedRef(&pickedRef), excludingMenuGoingToShow(&excludingMenuGoingToShow), hasContainer(&hasContainer),
          suppressQuickContainer(&suppressQuickContainer), playerIsGrabbing(&playerIsGrabbing),
          inIronSights(&inIronSights), passesFormTypeTest(&passesFormTypeTest) {}

    PickedRef* pickedRef;
    ModelTest* excludingMenuGoingToShow;
    RefTest* hasContainer;
    SuppressionTest* suppressQuickContainer;
    BSTOptional<bool>* playerIsGrabbing;
    BSTOptional<bool>* inIronSights;
    FormTest* passesFormTypeTest;
};

extern "C" bool FUN_140a957a0(const ShowQuickContainerTest*);

struct ContainerVisibility {
    explicit ContainerVisibility(const ShowQuickContainerTest& capture) : compute(capture) {}

    bool Get() { return FUN_140a957a0(&compute); }

    struct SingleEvaluation {
        SingleEvaluation() : hasValue(false) {}

        bool value;
        bool hasValue;
    } result;
    ShowQuickContainerTest compute;
};

inline ShowQuickContainerTest BindShowQuickContainerTest(PickedRef& pickedRef, ModelTest& excludingMenuGoingToShow, RefTest& hasContainer, SuppressionTest& suppressQuickContainer, BSTOptional<bool>& playerIsGrabbing, BSTOptional<bool>& inIronSights, FormTest& passesFormTypeTest) {
    return ShowQuickContainerTest(pickedRef, excludingMenuGoingToShow, hasContainer, suppressQuickContainer, playerIsGrabbing, inIronSights, passesFormTypeTest);
}

class HUDQuickContainerDataModel {
    bool ShouldOpenQuickContainer(ObjectRefHandle ahPickRef);
};

// src: PC_PDB_2019 0x140a91a40
bool HUDQuickContainerDataModel::ShouldOpenQuickContainer(ObjectRefHandle ahPickRef) {
    const ResolvePickedRef resolvePickedRef = {&ahPickRef};
    PickedRef sppickRef(resolvePickedRef);
    BSTOptional<bool> useCommandModeInstead;

    const DataModelQuery modelQuery = {this};
    ModelTest excludingMenuGoingToShow(modelQuery);
    const PickedRefQuery pickedRefQuery = {&sppickRef};
    RefTest hasContainer(pickedRefQuery);
    BSTOptional<bool> usePerkButton;
    RefTest isDestroyed(pickedRefQuery);
    RefTest isActivateParentOnly(pickedRefQuery);
    ModelTest canBeVisible(modelQuery);
    RefTest isFurniture(pickedRefQuery);
    PickedRefQuery getIsPowerArmorWorkBench = {&sppickRef};
    const PowerArmorWorkbenchTest workbenchTest = {&isFurniture, &getIsPowerArmorWorkBench};
    PowerArmorWorkbench isPowerArmorWorkbench(workbenchTest);
    const BusyPowerArmorTest busyTest = {&sppickRef, &isPowerArmorWorkbench};
    BusyPowerArmor isBusyPowerArmor(busyTest);
    RefTest isActivationBlocked(pickedRefQuery);
    RefTest passesContainerFilter(pickedRefQuery);
    ModelTest multiActivateMenuActive(modelQuery);
    ModelTest rolloverSuppressed(modelQuery);
    BSTOptional<bool> playerIsGrabbing;
    BSTOptional<bool> inIronSights;

    SuppressionTest suppressQuickContainer(BindSuppressQuickContainerTest(
        usePerkButton, useCommandModeInstead, isDestroyed, isActivateParentOnly,
        canBeVisible, isBusyPowerArmor, isActivationBlocked, passesContainerFilter,
        multiActivateMenuActive, rolloverSuppressed));
    PickedFormType etype(pickedRefQuery);
    FormTypeTest getPassesFormTypeTest = {&etype, &sppickRef};
    const PassesFormTypeTest formTypeTest = {&getPassesFormTypeTest};
    FormTest passesFormTypeTest(formTypeTest);

    ContainerVisibility showQuickContainer(BindShowQuickContainerTest(sppickRef, excludingMenuGoingToShow, hasContainer,
                                            suppressQuickContainer, playerIsGrabbing, inIronSights,
                                            passesFormTypeTest));
    return showQuickContainer.Get();
}
}   // namespace f4m_140a91a40

// @f4 0x140a91cd0
namespace f4m_140a91cd0 {
class Actor;
class BGSKeyword;
class TBO_InstanceData;
class ExtraDataList {
public:
    bool GetOwnedNoCrime() const;
};

class TESForm {
public:
    enum FormType : uint8_t { kActorReference = 0x41 };
    virtual ~TESForm();

    void* formData;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};
class TESBoundObject : public TESForm {};

struct OBJ_REFR {
    __m128 angle;
    __m128 location;
    TESBoundObject* objectReference;
};

class TESObjectREFR : public TESForm {
    unsigned char referenceState[0xc0 - sizeof(TESForm)];

public:
    bool IsFurniture() const;
    bool IsAnOwner(const Actor*, bool, bool) const;

    OBJ_REFR data;
    void* loadedData;
    void* inventoryList;
    ExtraDataList* extraList;
    unsigned short refScale;
    unsigned char modelState;
    bool predestroyed;
};

class Actor : public TESObjectREFR {
    unsigned char actorState[0x2d0 - sizeof(TESObjectREFR)];
    uint32_t actorFlags;

public:
    bool IsPlayerTeammate() const { return (actorFlags >> 26) & 1; }
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class TESObjectACTI : public TESBoundObject {
    unsigned char activatorState[0xd8 - sizeof(TESBoundObject)];
};

class TESFurniture : public TESObjectACTI, public IKeywordFormBase {

public:
    enum WorkbenchType : uint8_t { kPowerArmor = 8 };
    bool IsWorkbench(const TESObjectREFR*) const;

    unsigned char furnitureState[0x178 - 0xe0];
    WorkbenchType workbenchType;
};

extern "C" const Actor* FUN_140154ec0(const TESForm*);
extern "C" const BGSKeyword* FUN_1401e29d0();
extern Actor* DAT_145aa4388;

namespace Workshop {
bool IsWorkshopActi(const TESObjectREFR&);
}

enum QuickContainerMode {
    kContainer = 0,
    kTeammate = 1,
    kOwnedFurnitureContainer = 2,
    kFurniture = 3,
    kWorkshop = 4,
    kWorkbench = 5,
    kSteal = 6,
    kStealFurniture = 7
};

class HUDQuickContainerDataModel {
    QuickContainerMode CalculateMode(const TESObjectREFR& reference) const;
};

// src: PC_PDB_2019 0x140a91cd0
QuickContainerMode HUDQuickContainerDataModel::CalculateMode(const TESObjectREFR& reference) const {
    QuickContainerMode mode = kContainer;
    const Actor* actor = FUN_140154ec0(&reference);
    if (Workshop::IsWorkshopActi(reference)) {
        mode = kWorkshop;
    } else if (reference.IsFurniture()) {
        const TESFurniture* furniture = static_cast<const TESFurniture*>(reference.data.objectReference);
        if (furniture->HasKeyword(FUN_1401e29d0(), nullptr)) {
            const bool owns = reference.IsAnOwner(DAT_145aa4388, true, false);
            mode = !owns ? kStealFurniture : kOwnedFurnitureContainer;
        } else {
            mode = (furniture->IsWorkbench(nullptr) || furniture->workbenchType == TESFurniture::kPowerArmor)
                ? kWorkbench : kFurniture;
        }
    } else if (actor) {
        if (actor->IsPlayerTeammate())
            mode = kTeammate;
    } else if (!reference.IsAnOwner(DAT_145aa4388, true, false) && !reference.extraList->GetOwnedNoCrime()) {
        mode = kSteal;
    }
    return mode;
}
}   // namespace f4m_140a91cd0
