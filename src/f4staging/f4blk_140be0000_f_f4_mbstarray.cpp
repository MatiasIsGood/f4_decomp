// src/f4staging/f4blk_140be0000_f_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <memory>
#include <new>

// @f4 0x140bef1e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140bef1e0 {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" long _InterlockedDecrement(long volatile *value);
extern "C" int atexit(void (*)(void));

class BSFixedString {
public:
    BSFixedString(const char *apString);
    ~BSFixedString();
    BSFixedString &operator=(const BSFixedString &aRhs);
    void *pData;
};

class SWFToCodeFunctionHandler {
    unsigned refs;

public:
    virtual ~SWFToCodeFunctionHandler();
};
class InputEvent;
class BSInputEventUser {
public:
    bool enabled;
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual ~BSInputEventUser() {}
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    char state[0x20];
    void *uiMovie;
    char menuState[0x10];
    unsigned menuFlags;
    char inputState[8];
    unsigned char depthPriority;
    unsigned menuContext;
};
class BSGFxShaderFXTarget;
class GameMenuBase : public IMenu {
public:
    char shaderFXObjects[0x18];
    BSGFxShaderFXTarget *menuObj;
    char menuData[0x50];

protected:
    GameMenuBase();
    virtual ~GameMenuBase();
};
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual unsigned ProcessEvent(const Event &, void *) = 0;
};
template <class Event> class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event> *apSink);
};

class UserEventEnabledEvent;
struct PickRefUpdateEvent;
namespace Workshop {
struct BuildableAreaEvent;
struct PlacementStatusEvent;
}
extern void FUN_1401f40a0(BSTEventSink<Workshop::BuildableAreaEvent> *apSink);
extern void FUN_1401f4100(BSTEventSink<PickRefUpdateEvent> *apSink);
extern void FUN_1401f4220(BSTEventSink<Workshop::PlacementStatusEvent> *apSink);

// generic BSTArray: inline clear, the base and allocator destructors stay calls
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        T *item = static_cast<T *>(this->data);
        if (item) {
            const unsigned int count = this->size;
            for (unsigned int index = 0; index < count; ++index) {
                item->~T();
                ++item;
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BSTAlignedHeapArrayAllocatorBase {
public:
    void Deallocate();
    void *data;
    unsigned int capacity;

protected:
    ~BSTAlignedHeapArrayAllocatorBase();
};
struct UIShaderFXInfo {
    unsigned int flags;
};

class BaseLoadedInventoryModel {
public:
    ~BaseLoadedInventoryModel();
    void *model[11];
};
struct DisplayItemModel : BaseLoadedInventoryModel {};
class TESObjectREFR;
template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    virtual ~NewInventoryMenuItemLoadTask();
    long DecRefCount() { return _InterlockedDecrement(&refCount); }

private:
    unsigned char taskState[0x28];
    long refCount;
};
}
template <class T> class NiPointer {
public:
    ~NiPointer() {
        T *task = ptr;
        if (task) {
            const long newRefCount = task->DecRefCount();
            if (newRefCount == 0)
                delete task;
        }
    }

private:
    T *ptr;
};
typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadEntry;
template <> class BSTArray<LoadEntry, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray();
};

struct NiPoint2 {
    float x, y;
};
struct NiMatrix3 {
    float entry[3][4];
};
struct NiQuaternion {
    float w, x, y, z;
};
struct LoadedInventoryModel {
    void *model[12];
};
class ExtraDataList;
class TESForm;
struct BGSInventoryItem {
    TESForm *pObject;
    void *pStackList;
};
struct BSTSetOfNames {
    void *buckets[6];
};

class Inventory3DManager : public BSInputEventUser {
public:
    bool bUseBoundForScale : 1;
    bool bStartedZoomThisFrame : 1;
    bool bUseStoredModelPosition : 1;
    bool bRotating : 1;
    bool bModelPositionInScreenCoords : 1;
    bool bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    NiPoint3 ModelScaleOffset;
    BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> LoadedModelsA;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
    NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> spLoadTask;
    TESObjectREFR *pTempRef;
    ExtraDataList *spOriginalExtra;
    BSFixedString str3DRendererName;
    BGSInventoryItem QueuedDisplayItem;
    unsigned int uiItemExtraIndex;
    TESForm *pItemBase;
    unsigned char DisableInputUserCount;
    BSTSetOfNames DisableRendererUsers;
    float fStoredXRotation;
    float fZoomDirection;
    float fZoomProgress;
    float MinZoomModifier;
    float MaxZoomModifier;
    unsigned int uiHightlightedPart;
    bool bQueueShowItem;
    bool bMouseRotation;
    bool bPrevUsesCursorFlag;
    bool bPrevUpdateUsesCursorFlag;
    bool AddedLightsToScene;

    virtual ~Inventory3DManager();
    void End3D();
};

class BGSListForm {
public:
    virtual ~BGSListForm();
    char data[0x40];
};

class BSInputEnableLayer {
public:
    unsigned int DecRef();
    void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
};
class BSInputEnableManager {
public:
    void UnregisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent> *apSink);
};
template <class T> class BSTSmartPointer {
public:
    T *pObject;
    ~BSTSmartPointer() {
        T *pold = pObject;
        if (pold && pold->DecRef() == 0)
            delete pold;
    }
    void Reset() {
        T *pold = pObject;
        if (pold) {
            pObject = 0;
            if (pold->DecRef() == 0)
                delete pold;
        }
    }
};
class WorkshopMenuGeometry {
public:
    virtual ~WorkshopMenuGeometry();
    long DecRef() { return _InterlockedDecrement(&refCount); }
    void *geometryData[2];
    long refCount;
};
class FXWorkshopMenu {
public:
    virtual ~FXWorkshopMenu();
};

namespace Interface3D {
class Renderer {
public:
    static Renderer *GetByName(const BSFixedString &astrName);
    void Disable();
    void Release();
};
}
class HUDModeType;
namespace HUDMode {
const HUDModeType &QWorkshopMode();
}
extern void FUN_140ae2030(const HUDModeType &arHUDMode);
namespace UIUtils {
void PlayMenuSound(const char *apSoundNameA);
}
class ExamineConfirmMenu {
public:
    class ICallback;
    static void SetConfirmCallback(ICallback *apCallback);
};
class Actor {
public:
    void SetCommandState(bool abFlag, bool abWorkShopCommandMode);
};
class BGSSaveLoadManager {
public:
    enum QUEUED_TASK { QUEUED_TASK_NONE };
    void QueueSaveLoadTask(QUEUED_TASK aeQueuedTask);
};
namespace UserEvents {
enum INPUT_CONTEXT_ID { INPUT_CONTEXT_NONE };
}
class ControlMap {
public:
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
};
enum DifficultyLevel { DIFFICULTY_LEVEL_NONE };
struct MotionBlurState {
    char pad[8];
    bool bDisabled;
};
struct ImageSpaceEffects {
    char pad[0x50];
    MotionBlurState *pMotionBlur;
};
struct ImageSpaceManagerData {
    char pad[0x18];
    ImageSpaceEffects *pEffects;
};
class PlayerCharacter {
public:
    char playerData[0x5d0];
    BSTEventSource<PickRefUpdateEvent> PickRefUpdateEventSource;
    DifficultyLevel GetDifficultyLevel() const;
    Actor *GetActorDoingPlayerCommand();
};

extern BSTSmartPointer<BSInputEnableLayer> DAT_145a69178;
extern BSFixedString DAT_145a69168;
extern unsigned int DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern void DAT_142b57d10();
extern PlayerCharacter *DAT_145aa4388;
extern bool DAT_143783700;
extern BGSSaveLoadManager *DAT_145a735c8;
extern ImageSpaceManagerData *DAT_1467220e8;
extern ControlMap *DAT_1459da210;
extern BSInputEnableManager *DAT_1458d0780;

struct GlassInterpolator {
    float state[6];
};

class WorkshopMenu : public GameMenuBase,
                     public BSTEventSink<UserEventEnabledEvent>,
                     public BSTEventSink<Workshop::BuildableAreaEvent>,
                     public BSTEventSink<PickRefUpdateEvent>,
                     public BSTEventSink<Workshop::PlacementStatusEvent> {
public:
    BSTArray<NiPoint3, BSTArrayHeapAllocator> Item3DPositions[4];
    BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator> DisplayItemModelsA;
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocatorBase> IconBG_CachedColorFXInfosA;
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocatorBase> IconBG_CachedBackgroundFXInfosA;
    unsigned __int64 IconBG_CachedQuadsLock;
    Inventory3DManager _3DModelManager;
    BSTArray<LoadEntry, BSTArrayHeapAllocator> spLoadTaskA;
    GlassInterpolator UpDownGlassAnimationInterpolator;
    GlassInterpolator LeftRightGlassAnimationInterpolator[4];
    BSTSmartPointer<WorkshopMenuGeometry> spDisplayGeometry;
    BSFixedString DPadInput;
    BGSListForm IncludeList;
    BGSListForm ExcludeList;
    double LastBudget;
    unsigned short uiTopMenuCount;
    bool bInputAdjustMode;
    bool bVerticalAdjustment;
    bool bDisableAdjustOnThumbEvent;
    bool bInitialized;
    bool bInEditMode;
    bool bElectricalDevice;
    bool bUseMovementAsDirectional;
    bool bMotionBlurActive;
    bool bExitDebounce;
    std::unique_ptr<FXWorkshopMenu> pWorkshopMenuBase;

    virtual ~WorkshopMenu();
    virtual unsigned ProcessEvent(const UserEventEnabledEvent &, void *);
    virtual unsigned ProcessEvent(const Workshop::BuildableAreaEvent &, void *);
    virtual unsigned ProcessEvent(const PickRefUpdateEvent &, void *);
    virtual unsigned ProcessEvent(const Workshop::PlacementStatusEvent &, void *);
};

// src: PC_PDB_2019 0x140bef1e0
WorkshopMenu::~WorkshopMenu() {
    DAT_145a69178.Reset();
    Interface3D::Renderer *prenderer = Interface3D::Renderer::GetByName(DAT_145a69168);
    if (prenderer) {
        prenderer->Disable();
        prenderer->Release();
    }
    FUN_140ae2030(HUDMode::QWorkshopMode());
    _3DModelManager.bUseBoundForScale = false;
    _3DModelManager.End3D();
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(DAT_142b57d10);
    }
    _3DModelManager.str3DRendererName = DAT_1458d4170;
    DAT_145aa4388->PickRefUpdateEventSource.UnregisterSink(static_cast<BSTEventSink<PickRefUpdateEvent> *>(this));
    FUN_1401f40a0(static_cast<BSTEventSink<Workshop::BuildableAreaEvent> *>(this));
    FUN_1401f4100(static_cast<BSTEventSink<PickRefUpdateEvent> *>(this));
    FUN_1401f4220(static_cast<BSTEventSink<Workshop::PlacementStatusEvent> *>(this));
    if (DAT_143783700 && DAT_145aa4388->GetDifficultyLevel() != 6)
        DAT_145a735c8->QueueSaveLoadTask(static_cast<BGSSaveLoadManager::QUEUED_TASK>(1));
    UIUtils::PlayMenuSound("UIWorkshopModeExit");
    Actor *pactor = DAT_145aa4388->GetActorDoingPlayerCommand();
    if (pactor)
        pactor->SetCommandState(false, false);
    DAT_1467220e8->pEffects->pMotionBlur->bDisabled = bMotionBlurActive;
    DAT_1459da210->PopInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(0x14));
    spDisplayGeometry.Reset();
    DAT_1458d0780->UnregisterForUserEventEnabled(static_cast<BSTEventSink<UserEventEnabledEvent> *>(this));
    ExamineConfirmMenu::SetConfirmCallback(0);
}
}   // namespace f4m_140bef1e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
