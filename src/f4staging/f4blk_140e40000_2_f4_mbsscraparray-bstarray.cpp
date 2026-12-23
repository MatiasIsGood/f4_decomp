// src/f4staging/f4blk_140e40000_2_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"

// @f4 0x140e424b0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140e424b0 {
// AIProcess::FinishLoadGame (0x140e424b0): finishes loading an actor's AI process: restores the middle-high data,
// sit/sleep furniture setup, deferred kill timer, cached pathing location and the furniture marker the actor uses.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

struct MemoryContextScope
{
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class BGSLoadFormBuffer;
class TESRace;
class ProcessLists;
class Actor;
class TESObjectREFR;
class HandleManager;

template <class T, class U>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& r) : iBits(r.iBits) {}
    bool operator==(const BSPointerHandle& r) const { return iBits == r.iBits; }
    bool operator!=(const BSPointerHandle& r) const { return iBits != r.iBits; }
    uint32_t iBits;
};
template <int A, int B> class BSUntypedPointerHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;

template <class T>
class NiPointer
{
public:
    ~NiPointer() { T* p = m_pObject; if (p) static_cast<BSHandleRefObject*>(p)->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

struct RefHolder { TESObjectREFR* pObject; };

class TESFormBase
{
public:
    virtual ~TESFormBase();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual TESRace* GetVisualsRace() const;
    unsigned char pad_0008[0x18];
};

class TESBoundObject
{
public:
    unsigned char pad_0000[0x17c];
    uint32_t uiFlags17c;
    unsigned char pad_0180[0x18];
    uint32_t uiMarkerCount;
    bool IsMarkerBlocked() const { return ((uiFlags17c >> 26) & 1) != 0; }
};

class TESObjectREFR : public TESFormBase, public BSHandleRefObject
{
public:
    unsigned char pad_0030[0xe0 - 0x30];
    TESBoundObject* pObjectReference;   // e0
    unsigned char pad_00e8[0x110 - 0xe8];
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    unsigned char pad_0008[0x10];
};

class ActorState
{
public:
    virtual ~ActorState();
    virtual void vs01();
    virtual void vs02();
    virtual void vs03();
    virtual void vs04();
    virtual void vs05();
    virtual void vs06();
    virtual void vs07();
    virtual void vs08();
    virtual void vs09();
    virtual void vs10();
    virtual void vs11();
    virtual void vs12();
    virtual void vs13();
    virtual void vs14();
    virtual void vs15();
    virtual void vs16();
    virtual void vs17();
    virtual void vs18();
    virtual void vs19();
    virtual void vs20();
    virtual void vs21();
    virtual void vs22();
    virtual void vs23();
    virtual void vs24();
    virtual void vs25();
    virtual void vs26();
    virtual void vs27();
    virtual void vs28();
    virtual void vs29();
    virtual void vs30();
    virtual void vs31();
    virtual void vs32();
    virtual void vs33();
    virtual void vs34();
    virtual void vs35();
    virtual int GetSitSleepState() const;
    uint32_t uiFlags1;          // 08
    uint32_t uiReanimating : 1; // 0c
    uint32_t nWeaponState : 3;
};

enum WEAPON_STATE { kSheathed = 0, kWantToDraw = 1, kDrawing = 2, kDrawn = 3 };
enum SEX { kMale = 0, kFemale = 1 };
enum SIT_SLEEP_STATE { kNormal = 0 };

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    ObjectRefHandle GetInteractionHandle() const;
    ActorHandle GetActorHandle();
    SEX GetAnimationSex() const;
    WEAPON_STATE GetWeaponState() const { return (WEAPON_STATE)nWeaponState; }
};

class ProcessLists
{
public:
    void AddActorToInitPackageLocationsQueue(ActorHandle ahActor);
};

class ActorPackage
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char pad[0x30];
};

class ActiveEffectList
{
public:
    void FinishLoad(BGSLoadFormBuffer* apLoadGameBuffer);
};

class BGSLoadFormData
{
public:
    Actor* GetActor();
};

class BGSLoadFormBuffer
{
public:
    unsigned char pad_0000[0x28];
    BGSLoadFormData FormData;           // 28
    unsigned char pad_0029[0x48 - 0x29];
    unsigned short usFlags;             // 48
    bool IsFlag4() const { return ((usFlags >> 4) & 1) != 0; }
};

class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();
    unsigned char pad[0x30];
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    __forceinline ~BSScrapArray()
    {
        if (data) {
            uint32_t n = size;
            T* p = static_cast<T*>(data);
            for (uint32_t i = 0; i < n; ++i)
                p[i].~T();
            Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

namespace InteractionUtils
{
    struct MarkerEntry { unsigned char pad[0x18]; void* pValue; };
    struct MarkerData
    {
        uint32_t uiIndex;
        BSScrapArray<MarkerEntry> EntryA;
    };
    bool GetAllAvailableEntryPoints(TESObjectREFR& arRef, const TESRace& arRace, SEX aeSex, bool abPlayer, bool abBlocked, TESObjectREFR& arFurniture, BSScrapArray<MarkerData>& arMarkers);
}

struct MiddleHighProcessData
{
    unsigned char pad_0000[0x60];
    ActorPackage RunOncePackage;        // 60
    unsigned char pad_0090[0x238 - 0x90];
    ActiveEffectList ActiveEffects;     // 238
    unsigned char pad_0239[0x3a4 - 0x239];
    ObjectRefHandle hCurrentFurniture;  // 3a4
    unsigned char pad_03a8[0x470 - 0x3a8];
    void* pFurnitureMarker;             // 470
    uint32_t uiSitSleepFlags;           // 478
    unsigned char pad_047c[0x4b8 - 0x47c];
    bool bQueuedInstantInteraction;     // 4b8
};

struct HighProcessData
{
    unsigned char pad_0000[0x178];
    uint32_t hHandle178;                // 178
    unsigned char pad_017c[0x220 - 0x17c];
    int iState220;                      // 220
    unsigned char pad_0224[0x4ac - 0x224];
    float fValue4ac;                    // 4ac
};

extern ProcessLists* DAT_1458cee98;
extern uint32_t DAT_1438cce04;
extern float DAT_143794d98;
extern Actor* DAT_1459d6fd0;

__declspec(noalias) bool FUN_14000ac90(const ObjectRefHandle& ahHandle, NiPointer<TESObjectREFR>& aspPtr);
__declspec(noalias) bool FUN_14000ab60(ObjectRefHandle& ahHandle, NiPointer<TESObjectREFR>& aspPtr);

__forceinline void GetSmartPointer(const ObjectRefHandle& ahHandle, NiPointer<TESObjectREFR>& aspPtr)
{
    aspPtr.m_pObject = 0;
    FUN_14000ac90(ahHandle, aspPtr);
}
__forceinline void GetSmartPointer(ObjectRefHandle& ahHandle, NiPointer<TESObjectREFR>& aspPtr)
{
    aspPtr.m_pObject = 0;
    FUN_14000ab60(ahHandle, aspPtr);
}

struct WeaponDrawnFunctor
{
    WeaponDrawnFunctor(Actor*& arActor, bool& arDrawn) : rpActor(arActor), rbDrawn(arDrawn) {}
    Actor*& rpActor;
    bool& rbDrawn;
};

class AIProcess
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    void FUN_140e677e0(WeaponDrawnFunctor& arFunctor);
    void SetupCharacterControllerForSitSleep(Actor& arActor, TESObjectREFR* apFurniture, unsigned int auiFlags);
    void SetupAnimationForSitSleep(Actor& arActor, TESObjectREFR* apFurniture);
    bool PerformInstantInteractionAnimationIfQueued(Actor& arActor, bool abForce);
    bool FUN_140e79d00();
    bool GetCachedPathingLocation(const Actor& arActor, BSPathingLocation& arLocation);
    ObjectRefHandle FUN_140e75370();
    ObjectRefHandle FUN_140e753a0();
    unsigned int GetFurnitureIndex() const;
    void ClearFurniture(Actor& arActor, SIT_SLEEP_STATE aeState);
private:
    void StartDeferredKillTimer();
public:

    void* pMiddleLow;                       // 00
    MiddleHighProcessData* pMiddleHigh;     // 08
    HighProcessData* pHigh;                 // 10
    ActorPackage CurrentPackage;            // 18
    unsigned char pad_0048[0xe6 - 0x48];
    bool InitializingPosition;              // e6
};

// src: PC_PDB_2019 0x140e424b0
void AIProcess::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CurrentPackage.FinishLoadGame(apLoadGameBuffer);
    if (pMiddleHigh) {
        MemoryContextScope kScope(0x6e);
        pMiddleHigh->RunOncePackage.FinishLoadGame(apLoadGameBuffer);
        pMiddleHigh->ActiveEffects.FinishLoad(apLoadGameBuffer);
        Actor* pactor = apLoadGameBuffer->FormData.GetActor();
        if (pactor) {
            bool bweaponDrawn = pactor->GetWeaponState() >= kDrawn;
            WeaponDrawnFunctor kFunctor(pactor, bweaponDrawn);
            FUN_140e677e0(kFunctor);
            int iSitState = pactor->GetSitSleepState();
            if ((unsigned int)(iSitState - 1) <= 3 || (unsigned int)(iSitState - 5) <= 3) {
                NiPointer<TESObjectREFR> spInteraction;
                GetSmartPointer(pactor->GetInteractionHandle(), spInteraction);
                SetupCharacterControllerForSitSleep(*pactor, spInteraction, pMiddleHigh->uiSitSleepFlags);
                SetupAnimationForSitSleep(*pactor, spInteraction);
            }
            if (pMiddleHigh->bQueuedInstantInteraction)
                PerformInstantInteractionAnimationIfQueued(*pactor, false);
            if (pHigh && (pactor->uiFlags1 & 0x1e0000) != 0xa0000 && pHigh->iState220 == 2)
                pHigh->iState220 = 1;
            if (InitializingPosition) {
                ProcessLists* pLists = DAT_1458cee98;
                pLists->AddActorToInitPackageLocationsQueue(pactor->GetActorHandle());
            }
        }
        if (pHigh && pHigh->hHandle178 != DAT_1438cce04)
            pHigh->fValue4ac = DAT_143794d98;
        if (FUN_140e79d00())
            StartDeferredKillTimer();
        if (pHigh && !apLoadGameBuffer->IsFlag4() && pactor) {
            BSPathingLocation tempPathingLocation;
            GetCachedPathingLocation(*pactor, tempPathingLocation);
        }
        if (pactor && FUN_140e75370().iBits != DAT_1438cce04 && FUN_140e75370() != FUN_140e753a0()) {
            TESRace* prace = pactor->GetVisualsRace();
            NiPointer<TESObjectREFR> spfurniture;
            GetSmartPointer(pMiddleHigh->hCurrentFurniture, spfurniture);
            TESBoundObject* pBase = spfurniture->pObjectReference;
            bool bfoundMarker = false;
            if (pBase)
                bfoundMarker = pBase->IsMarkerBlocked();
            if (prace && pBase && !bfoundMarker) {
                uint32_t uiMarkerCount = pBase->uiMarkerCount;
                BSScrapArray<InteractionUtils::MarkerData> markersA;
                markersA.InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&markersA), uiMarkerCount, sizeof(InteractionUtils::MarkerData));
                bool bPlayer = pactor == DAT_1459d6fd0;
                InteractionUtils::GetAllAvailableEntryPoints(*pactor, *prace, pactor->GetAnimationSex(), bPlayer, bfoundMarker, *spfurniture, markersA);
                unsigned int uiIndex = GetFurnitureIndex();
                uint32_t uiFound = 0xFFFFFFFF;
                uint32_t uiSize = markersA.size;
                InteractionUtils::MarkerData* pMarkers = static_cast<InteractionUtils::MarkerData*>(markersA.data);
                for (uint32_t i = 0; i < uiSize; ++i) {
                    if (uiFound != 0xFFFFFFFF)
                        break;
                    if (pMarkers[i].uiIndex == uiIndex)
                        uiFound = i;
                }
                if (uiFound != 0xFFFFFFFF && pMarkers[uiFound].EntryA.size > 0) {
                    pMiddleHigh->pFurnitureMarker = pMarkers[uiFound].EntryA[0].pValue;
                    bfoundMarker = true;
                }
            }
            if (pactor && !bfoundMarker)
                ClearFurniture(*pactor, kNormal);
        }
    }
}
}   // namespace f4m_140e424b0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
