// src/f4staging/f4blk_140be0000_d_f4_mbstarray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <memory>
#include <stdlib.h>

// @f4 0x140bede90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140bede90 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class Actor;
class UIMessage;
class HUDModeType;
class BSGFxShaderFXTarget;
class BSInputEnableLayer;
struct BSTSmartPointerIntrusiveRefCount;
enum UI_MESSAGE_TYPE { UMT_HIDE = 3 };
enum HUDColorTypes { HCT_BUTTON_BAR = 2 };

// src: PC_PDB_2019 BSFixedString
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();

    const char* pData;
};

// An empty path for shader data without a texture.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

// src: PC_PDB_2019 BSReadWriteLock (bscore/bsreadwritelock.h; the lock word is volatile there)
class BSReadWriteLock
{
public:
    BSReadWriteLock();

    unsigned int uiWriterThread;     // 0x0
    volatile unsigned int uiLock;    // 0x4
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    BSTAlignedHeapArrayAllocatorBase();

    void* pBuffer;              // 0x0
    unsigned int iAllocSize;    // 0x8
};

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArray() { }
    explicit BSTArray(uint32_t auiReserve)
    {
        InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), auiReserve, sizeof(T));
    }

    template <class A1, class A2, class A3>
    void Emplace(A1 a1, A2 a2, A3 a3)
    {
        BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(a1, a2, a3);
    }

    void Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(arItem);
    }
};

// Reference counted on the object itself.
template <class T, class TPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) { }
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        if (apObject != pOld)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->iRefCount);
            pObject = apObject;
            if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
                delete pOld;
        }
        return *this;
    }

    T* pObject;
};

namespace Scaleform
{
template <class T>
class Ptr
{
public:
    T* pObject;
};

namespace GFx
{
class Movie
{
public:
    enum ScaleModeType { SM_ExactFit = 2 };
};

class Value
{
public:
    class ObjectInterface
    {
    public:
        bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
        void ObjectRelease(Value* apValue, void* apData);
    };

    Value(const char* apString) : pObjectInterface(0), uiType(6) { mValue.pString = apString; }
    Value(unsigned int auiValue) : pObjectInterface(0), uiType(4) { mValue.uiNumber = auiValue; }
    ~Value()
    {
        if (IsManaged())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool IsManaged() const { return (static_cast<unsigned char>(uiType >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (uiType & 0x8F) == 10; }
    bool SetMember(const char* apName, const Value& arValue)
    {
        return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;    // 0x00
    unsigned int uiType;                  // 0x08
    union
    {
        void* pData;
        const char* pString;
        unsigned int uiNumber;
    } mValue;                             // 0x10
    void* pDataAux;                       // 0x18
};
}
}

class UserEventEnabledEvent;
struct PickRefUpdateEvent;
namespace Workshop
{
struct BuildableAreaEvent;
struct PlacementStatusEvent;
}

class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    void* pCodeObject;
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    void* pEventData;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    void SetMenuCanBeVisible(bool abVisible);
    void SetFlags(unsigned int auiFlags) { uiMenuFlags |= auiFlags; }

protected:
    IMenu();

public:
    Scaleform::GFx::Value MenuObj;                       // 0x20
    Scaleform::Ptr<Scaleform::GFx::Movie> spMovie;       // 0x40
    BSFixedString CustomRendererName;                    // 0x48
    BSFixedString MenuName;                              // 0x50
    unsigned int uiMenuFlags;                            // 0x58
    unsigned int uiAdvanceWithoutRenderCount;            // 0x5C
    bool bPassesTopMenuTest;                             // 0x60
    bool bMenuCanBeVisible;                              // 0x61
    bool bHasQuadsForCustomRenderer;                     // 0x62
    bool bHasDoneFirstAdvanceMovie;                      // 0x63
    unsigned int uiDepthPriority;                        // 0x64
    int eInputContext;                                   // 0x68
};

class GameMenuBase : public IMenu
{
protected:
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& arParent, const char* apName, HUDColorTypes aeColor);

    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;    // 0x70
    void* pFilterHolder;                                                       // 0x88
    void* pButtonHintBar;                                                      // 0x90
    uint64_t uiCachedColorFXInfosA[3];                                         // 0x98
    uint64_t uiCachedBackgroundFXInfosA[3];                                    // 0xB0
    uint64_t uiCachedQuadsLock;                                                // 0xC8
    uint64_t uiMenuHUDMode[2];                                                 // 0xD0
};

class BSScaleformManager
{
public:
    bool LoadMovie(IMenu& arMenu, Scaleform::Ptr<Scaleform::GFx::Movie>& arspMovie, const char* apFile, const char* apRoot,
        Scaleform::GFx::Movie::ScaleModeType aeScaleMode, float afBackgroundAlpha);
};

class Inventory3DManager
{
public:
    Inventory3DManager();
    void Begin3D();

    uint64_t uiState[40];
};

class TESForm
{
public:
    virtual ~TESForm();
    void SetTemporary();

    uint64_t uiFormState[3];    // 0x08
};

class BGSListForm : public TESForm
{
public:
    BGSListForm();
    void AddScriptAddedForm(TESForm* apForm);

    uint64_t uiList[5];    // 0x20
};

// Counts references in the low bits of a word it shares with the handle index.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long iRefCount;    // 0x08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    unsigned int GetHandleIndex() const { return static_cast<unsigned int>(iRefCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// A value easing from its start to its target.
struct GlassInterpolator
{
    GlassInterpolator() : fElapsed(0.0f), fDuration(0.0f), bFinished(true) { }

    float fStart;        // 0x00
    float fTarget;       // 0x04
    float fCurrent;      // 0x08
    float fElapsed;      // 0x0C
    float fDuration;     // 0x10
    bool bFinished;      // 0x14
};

class WorkshopMenuGeometry
{
public:
    WorkshopMenuGeometry();
    virtual ~WorkshopMenuGeometry();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* pGeometry;             // 0x08
    void* pOwner;                // 0x10
    volatile long iRefCount;     // 0x18
    uint64_t uiData[2];          // 0x20
};

struct DisplayItem
{
    uint64_t uiData[12];
};

class WorkshopMenu : public GameMenuBase,
    public BSTEventSink<UserEventEnabledEvent>,
    public BSTEventSink<Workshop::BuildableAreaEvent>,
    public BSTEventSink<PickRefUpdateEvent>,
    public BSTEventSink<Workshop::PlacementStatusEvent>
{
public:
    class FXWorkshopMenu
    {
    public:
        ~FXWorkshopMenu();
    };

    WorkshopMenu(const UIMessage& arMessage);

    void CheckAndSetItemForPlacement();
    void UpdateButtonText();
    void UpdateDisplayName();

protected:
    void LoadDisplay3D(bool abReset, bool abForce);
    void UpdateRequirements(bool abForce);

    BSTArray<NiPoint3, BSTArrayHeapAllocator> Item3DPositions[4];                       // 0x100
    BSTArray<DisplayItem, BSTArrayHeapAllocator> DisplayItemModelsA;                    // 0x160
    BSTArray<uint64_t, BSTAlignedHeapArrayAllocatorBase> IconBG_CachedColorFXInfosA;       // 0x178
    BSTArray<uint64_t, BSTAlignedHeapArrayAllocatorBase> IconBG_CachedBackgroundFXInfosA;  // 0x190
    BSReadWriteLock IconBG_CachedQuadsLock;                                             // 0x1A8
    Inventory3DManager _3DModelManager;                                                 // 0x1B0
    BSTArray<uint64_t, BSTArrayHeapAllocator> spLoadTaskA;                              // 0x2F0
    GlassInterpolator UpDownGlassAnimationInterpolator;                                 // 0x308
    GlassInterpolator LeftRightGlassAnimationInterpolator[4];                           // 0x320
    BSTSmartPointer<WorkshopMenuGeometry, BSTSmartPointerIntrusiveRefCount> spDisplayGeometry;  // 0x380
    BSFixedString DPadInput;                                                            // 0x388
    BGSListForm IncludeList;                                                            // 0x390
    BGSListForm ExcludeList;                                                            // 0x3D8
    double LastBudget;                                                                  // 0x420
    unsigned short uiTopMenuCount;                                                      // 0x428
    bool bInputAdjustMode;                                                              // 0x42A
    bool bVerticalAdjustment;                                                           // 0x42B
    bool bDisableAdjustOnThumbEvent;                                                    // 0x42C
    bool bInitialized;                                                                  // 0x42D
    bool bInEditMode;                                                                   // 0x42E
    bool bElectricalDevice;                                                             // 0x42F
    bool bUseMovementAsDirectional;                                                     // 0x430
    bool bMotionBlurActive;                                                             // 0x431
    bool bExitDebounce;                                                                 // 0x432
    std::unique_ptr<FXWorkshopMenu> pWorkshopMenuBase;                                                  // 0x438
};
static_assert(sizeof(WorkshopMenu) == 0x440, "WorkshopMenu");

template <int tiIndexBits, int tiAgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class THandle>
class BSPointerHandle : public THandle
{
};

class HandleManager;

// One slot of the handle table: the age and in-use bits of its handle, and the object.
struct HandleEntry
{
    enum { INDEX_MASK = 0x1FFFFF, AGE_MASK = 0x3E00000, IN_USE = 0x4000000 };

    unsigned int uiBits;             // 0x0
    BSHandleRefObject* pObject;      // 0x8
};
extern HandleEntry DAT_1438cd030[];

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspObject)
    {
        const unsigned int uiBits = arHandle.uiBits;
        if (uiBits != 0)
        {
            const unsigned int uiIndex = uiBits & HandleEntry::INDEX_MASK;
            const unsigned int uiAge = uiBits & HandleEntry::AGE_MASK;
            const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & HandleEntry::IN_USE) || (rEntry.uiBits & HandleEntry::AGE_MASK) != uiAge
                || arspObject.m_pObject->GetHandleIndex() != uiIndex)
            {
                arHandle.uiBits = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject.m_pObject != 0;
    }
};

template <class TEvent>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<TEvent>* apSink);

    uint64_t uiState;
};

class Actor
{
public:
    void SetCommandState(bool abCommanding, bool abSilent);
};

class PlayerCharacter
{
public:
    Actor* GetActorDoingPlayerCommand();

    uint64_t uiActorState[186];                              // 0x000
    BSTEventSource<PickRefUpdateEvent> kPickRefEvents;       // 0x5D0
};

class BSInputEnableManager
{
public:
    void RegisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* apSink);
    bool AllocateNewLayer(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arspLayer, const char* apName);
};

class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
};

// The image space effect the menu turns off while it is open.
class MotionBlurEffect
{
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual bool IsActive();

    bool bActive;    // 0x08
};

struct ImageSpaceEffects
{
    void* pEffects[10];
    MotionBlurEffect* pMotionBlur;    // 0x50
};

struct ImageSpaceManager
{
    void* pState[3];
    ImageSpaceEffects* pEffects;    // 0x18
};

namespace HUDMode { const HUDModeType& QWorkshopMode(); }
namespace InterfaceStrings { const BSFixedString& QPromptMenu(); }
namespace UIUtils { void PlayMenuSound(const char* apSound); }

void FUN_140ae1ff0(const HUDModeType& arMode);
void FUN_1401f4070(BSTEventSink<Workshop::BuildableAreaEvent>* apSink);
void FUN_1401f40d0(BSTEventSink<PickRefUpdateEvent>* apSink);
void FUN_1401f41f0(BSTEventSink<Workshop::PlacementStatusEvent>* apSink);
void FUN_140bfe160(std::unique_ptr<WorkshopMenu::FXWorkshopMenu>& arpObject, Scaleform::GFx::Value& arValue);

extern BSScaleformManager* DAT_1458de410;
extern const char* DAT_1436d4b40;
extern PlayerCharacter* DAT_145aa4388;
extern bool DAT_1458df5e4;
extern UIMessageQueue* DAT_1458d0ac8;
extern ImageSpaceManager* DAT_1467220e8;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458dfdbc;
extern BSInputEnableManager* DAT_1458d0780;
extern bool DAT_1437836f0;
extern BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> DAT_145a69178;
extern TESForm* DAT_1459dd7f0;

// src: PC_PDB_2019 0x140bede90
WorkshopMenu::WorkshopMenu(const UIMessage& arMessage)
    : DisplayItemModelsA(23)
    , DPadInput(BSShaderDataEmptyPath())
    , LastBudget(0.0)
    , uiTopMenuCount(0)
    , bInputAdjustMode(false)
    , bVerticalAdjustment(false)
    , bDisableAdjustOnThumbEvent(false)
    , bInitialized(false)
    , bInEditMode(false)
    , bElectricalDevice(false)
    , bUseMovementAsDirectional(false)
    , bMotionBlurActive(false)
    , bExitDebounce(false)
{
    SetFlags(0x8100);
    SetMenuCanBeVisible(bInitialized);
    DAT_1458de410->LoadMovie(*this, spMovie, "Workshop", "root1.WorkshopBase_mc", Scaleform::GFx::Movie::SM_ExactFit, 0.0f);
    _3DModelManager.Begin3D();
    eInputContext = 16;

    Item3DPositions[0].Emplace(115.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(285.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(455.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(625.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(795.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(960.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(1125.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(1295.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(1465.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(1670.0f, 990.0f, 250.0f);
    Item3DPositions[1].Emplace(115.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(285.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(455.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(625.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(795.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(962.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(1130.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(1295.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(1465.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(1630.0f, 895.0f, 4000.0f);
    Item3DPositions[2].Emplace(115.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(285.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(455.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(625.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(795.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(962.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(1130.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(1295.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(1465.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(1630.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(1835.0f, 725.0f, 4000.0f);
    Item3DPositions[3].Emplace(115.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(285.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(455.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(625.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(795.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(960.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(1125.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(1295.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(1465.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(1630.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(1835.0f, 480.0f, 4000.0f);

    FUN_140bfe160(pWorkshopMenuBase, MenuObj);
    ShaderFXObjectsA.Add(reinterpret_cast<BSGFxShaderFXTarget*>(pWorkshopMenuBase.get()));
    SetUpButtonBar(*reinterpret_cast<BSGFxShaderFXTarget*>(pWorkshopMenuBase.get()), "ButtonBackground_mc", HCT_BUTTON_BAR);

    spDisplayGeometry = new WorkshopMenuGeometry;

    LoadDisplay3D(true, true);
    CheckAndSetItemForPlacement();
    FUN_140ae1ff0(HUDMode::QWorkshopMode());
    UpdateDisplayName();
    UpdateButtonText();
    MenuObj.SetMember("language", DAT_1436d4b40);
    UpdateRequirements(false);

    FUN_1401f4070(this);
    FUN_1401f40d0(this);
    FUN_1401f41f0(this);
    DAT_145aa4388->kPickRefEvents.RegisterSink(this);

    DAT_1458df5e4 = false;
    UIUtils::PlayMenuSound("UIWorkshopModeEnter");
    UIMessageQueue* pMessageQueue = DAT_1458d0ac8;
    pMessageQueue->AddMessage(InterfaceStrings::QPromptMenu(), UMT_HIDE);

    bMotionBlurActive = DAT_1467220e8->pEffects->pMotionBlur->IsActive();
    DAT_1467220e8->pEffects->pMotionBlur->bActive = false;

    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdbc, spworkshop);
    DAT_1458d0780->RegisterForUserEventEnabled(this);

    if (Actor* pCommanded = DAT_145aa4388->GetActorDoingPlayerCommand())
        pCommanded->SetCommandState(false, false);

    DAT_1437836f0 = true;
    DAT_1458d0780->AllocateNewLayer(DAT_145a69178, "Workshop Menu Input Layer");

    IncludeList.SetTemporary();
    ExcludeList.SetTemporary();
    IncludeList.AddScriptAddedForm(DAT_1459dd7f0);
    ExcludeList.AddScriptAddedForm(DAT_1459dd7f0);
    MenuObj.SetMember("CClubIndex", 8u);
}
}   // namespace f4m_140bede90
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
