// src/f4staging/f4blk_140eb0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <float.h>

// @f4 0x140eb2070
namespace f4m_140eb2070 {
// src: PC_PDB_2019 0x140eb2070 (function name, parameter and locals; class layouts)

class Actor;
class CombatGroup;
class TESFaction;
class HandleManager;
class PlayerCharacter;

// Stand-in: the handle, with the copy constructor that makes a by-value handle go through a copy.
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { this->iBits = arHandle.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// Stand-in: the crime list node with its out-of-line destructor and the heap delete.
class Crime;
template <>
class BSSimpleList<Crime*>
{
public:
    ~BSSimpleList();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    // Q14: the list's empty test, head removal and item removal as inline members of the stand-in
    __forceinline bool IsEmpty() const { return !m_pkNext && !m_item; }

    __forceinline void RemoveHead()
    {
        BSSimpleList<Crime*>* pNext = m_pkNext;
        if (pNext)
        {
            m_pkNext = pNext->m_pkNext;
            m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            delete pNext;
        }
        else
        {
            m_item = 0;
        }
    }

    __forceinline void Remove(Crime* const& arItem)
    {
        if (!arItem)
            return;
        if (IsEmpty())
            return;
        BSSimpleList<Crime*>* pNode = this;
        BSSimpleList<Crime*>* pPrevious = this;
        for (; pNode; pPrevious = pNode, pNode = pNode->m_pkNext)
        {
            if (pNode->m_item == arItem)
            {
                if (pNode == this)
                {
                    RemoveHead();
                }
                else
                {
                    pPrevious->m_pkNext = pNode->m_pkNext;
                    pNode->m_pkNext = 0;
                    delete pNode;
                }
                return;
            }
        }
    }

    Crime* m_item;
    BSSimpleList<Crime*>* m_pkNext;
};

class Crime
{
public:
    ~Crime();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    uint64_t uiUnk00;      // 00
    ActorHandle hCriminal; // 08
    uint32_t uiUnk0C;
    uint64_t uiUnk10, uiUnk18, uiUnk20, uiUnk28, uiUnk30, uiUnk38, uiUnk40, uiUnk48, uiUnk50, uiUnk58;
    TESFaction* pFaction;  // 60
};

class TESFaction
{
public:
    void RemoveResistArrestTimeStamp();
};

class TESPackage
{
public:
    uint64_t uiUnk00, uiUnk08, uiUnk10, uiUnk18;
    uint32_t uiUnk20;
    char cPackageType;     // 24
};

class SpectatorPackage : public TESPackage
{
public:
    void RemoveActorAsThreatSourceOrTarget(Actor& arActor);
};

class FleePackage : public TESPackage
{
public:
    void RemoveAvoidedRef(ObjectRefHandle ahRef);
};


// Stand-in: Actor with the virtual slots and the members used here.
class Actor : public TESObjectREFR
{
public:
    virtual void Unk04A(); virtual void Unk04B(); virtual void Unk04C(); virtual void Unk04D(); virtual void Unk04E();
    virtual void Unk04F(); virtual void Unk050(); virtual void Unk051(); virtual void Unk052(); virtual void Unk053();
    virtual void Unk054(); virtual void Unk055(); virtual void Unk056(); virtual void Unk057(); virtual void Unk058();
    virtual void Unk059(); virtual void Unk05A(); virtual void Unk05B(); virtual void Unk05C(); virtual void Unk05D();
    virtual void Unk05E(); virtual void Unk05F(); virtual void Unk060(); virtual void Unk061(); virtual void Unk062();
    virtual void Unk063(); virtual void Unk064(); virtual void Unk065(); virtual void Unk066(); virtual void Unk067();
    virtual void Unk068(); virtual void Unk069(); virtual void Unk06A(); virtual void Unk06B(); virtual void Unk06C();
    virtual void Unk06D(); virtual void Unk06E(); virtual void Unk06F(); virtual void Unk070(); virtual void Unk071();
    virtual void Unk072(); virtual void Unk073(); virtual void Unk074(); virtual void Unk075(); virtual void Unk076();
    virtual void Unk077(); virtual void Unk078(); virtual void Unk079(); virtual void Unk07A(); virtual void Unk07B();
    virtual void Unk07C(); virtual void Unk07D(); virtual void Unk07E(); virtual void Unk07F(); virtual void Unk080();
    virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084(); virtual void Unk085();
    virtual void Unk086(); virtual void Unk087(); virtual void Unk088(); virtual void Unk089(); virtual void Unk08A();
    virtual void Unk08B(); virtual void Unk08C(); virtual void Unk08D(); virtual void Unk08E(); virtual void Unk08F();
    virtual void Unk090(); virtual void Unk091(); virtual void Unk092(); virtual void Unk093(); virtual void Unk094();
    virtual void Unk095(); virtual void Unk096(); virtual void Unk097(); virtual void Unk098(); virtual void Unk099();
    virtual void Unk09A(); virtual void Unk09B(); virtual void Unk09C(); virtual void Unk09D(); virtual void Unk09E();
    virtual void Unk09F(); virtual void Unk0A0(); virtual void Unk0A1(); virtual void Unk0A2(); virtual void Unk0A3();
    virtual void Unk0A4(); virtual void Unk0A5(); virtual void Unk0A6(); virtual void Unk0A7(); virtual void Unk0A8();
    virtual void Unk0A9(); virtual void Unk0AA(); virtual void Unk0AB(); virtual void Unk0AC(); virtual void Unk0AD();
    virtual void Unk0AE(); virtual void Unk0AF(); virtual void Unk0B0(); virtual void Unk0B1(); virtual void Unk0B2();
    virtual void Unk0B3(); virtual void Unk0B4(); virtual void Unk0B5(); virtual void Unk0B6(); virtual void Unk0B7();
    virtual void Unk0B8(); virtual void Unk0B9(); virtual void Unk0BA(); virtual void Unk0BB(); virtual void Unk0BC();
    virtual void Unk0BD(); virtual void Unk0BE(); virtual void Unk0BF(); virtual void Unk0C0(); virtual void Unk0C1();
    virtual void Unk0C2(); virtual void Unk0C3(); virtual void Unk0C4(); virtual void Unk0C5(); virtual void Unk0C6();
    virtual void Unk0C7(); virtual void Unk0C8(); virtual void Unk0C9(); virtual void Unk0CA(); virtual void Unk0CB();
    virtual void Unk0CC(); virtual void Unk0CD(); virtual void Unk0CE(); virtual void Unk0CF(); virtual void Unk0D0();
    virtual void Unk0D1(); virtual void Unk0D2(); virtual void Unk0D3(); virtual void Unk0D4(); virtual void Unk0D5();
    virtual void Unk0D6(); virtual void Unk0D7(); virtual void Unk0D8(); virtual void Unk0D9(); virtual void Unk0DA();
    virtual void Unk0DB(); virtual void Unk0DC(); virtual void Unk0DD(); virtual void Unk0DE(); virtual void Unk0DF();
    virtual void Unk0E0(); virtual void Unk0E1(); virtual void Unk0E2(); virtual void Unk0E3(); virtual void Unk0E4();
    virtual void Unk0E5(); virtual void Unk0E6(); virtual void Unk0E7(); virtual void Unk0E8(); virtual void Unk0E9();
    virtual void Unk0EA(); virtual void Unk0EB(); virtual void Unk0EC(); virtual void Unk0ED(); virtual void Unk0EE();
    virtual void Unk0EF(); virtual void Unk0F0(); virtual void Unk0F1(); virtual void Unk0F2();
    virtual void SetCombatGroup(CombatGroup* apCombatGroup);  // slot 0xf3 (+0x798)
    virtual void Unk0F4(); virtual void Unk0F5(); virtual void Unk0F6(); virtual void Unk0F7(); virtual void Unk0F8();
    virtual void Unk0F9(); virtual void Unk0FA(); virtual void Unk0FB(); virtual void Unk0FC(); virtual void Unk0FD();
    virtual void Unk0FE(); virtual void Unk0FF();
    virtual void StopCombat();                                // slot 0x100 (+0x800)

    bool GetShouldAttackActor(Actor* apOther, char acReason);
    bool IsAngryWithPlayer();
    TESPackage* GetCurrentPackage() const;
    void EvaluatePackage(bool abImmediate, bool abResetAI);
    void InitiateAlarm(Crime* apCrime, int aiAlarmType, bool abForce, Actor* apAlarmTarget);
    void AddBackCrime(Crime* apCrime);

    // Q14: the one-bit flag at 0x2d0 bit 26 read through an inline accessor
    bool IsCommandedActor() const { return ((uiFlags2D0 >> 26) & 1) != 0; }

    uint64_t uiUnk110, uiUnk118, uiUnk120, uiUnk128, uiUnk130, uiUnk138, uiUnk140, uiUnk148, uiUnk150, uiUnk158;
    uint64_t uiUnk160, uiUnk168, uiUnk170, uiUnk178, uiUnk180, uiUnk188, uiUnk190, uiUnk198, uiUnk1A0, uiUnk1A8;
    uint64_t uiUnk1B0, uiUnk1B8, uiUnk1C0, uiUnk1C8, uiUnk1D0, uiUnk1D8, uiUnk1E0, uiUnk1E8, uiUnk1F0, uiUnk1F8;
    uint64_t uiUnk200, uiUnk208, uiUnk210, uiUnk218, uiUnk220, uiUnk228, uiUnk230, uiUnk238, uiUnk240, uiUnk248;
    uint64_t uiUnk250, uiUnk258, uiUnk260, uiUnk268, uiUnk270, uiUnk278, uiUnk280, uiUnk288, uiUnk290, uiUnk298;
    uint64_t uiUnk2A0, uiUnk2A8, uiUnk2B0, uiUnk2B8, uiUnk2C0, uiUnk2C8;
    uint32_t uiFlags2D0;   // 2d0
    uint32_t uiUnk2D4;
    uint64_t uiUnk2D8;
};

struct CombatMember
{
    ActorHandle hMember;   // 00 (0xd0 bytes)
    uint32_t uiUnk04;
    uint64_t uiUnk08, uiUnk10, uiUnk18, uiUnk20, uiUnk28, uiUnk30, uiUnk38, uiUnk40, uiUnk48, uiUnk50, uiUnk58;
    uint64_t uiUnk60, uiUnk68, uiUnk70, uiUnk78, uiUnk80, uiUnk88, uiUnk90, uiUnk98, uiUnkA0, uiUnkA8, uiUnkB0;
    uint64_t uiUnkB8, uiUnkC0, uiUnkC8;
    // Q14: the handle returned by value, so the lookup takes a copy
    ActorHandle GetMemberHandle() const { return hMember; }
};

struct CombatTarget
{
    ActorHandle hTarget;   // 00 (0x18 bytes)
    uint32_t uiUnk04;
    uint64_t uiUnk08, uiUnk10;
    // Q14: the handle returned by value, so the lookup takes a copy
    ActorHandle GetTargetHandle() const { return hTarget; }
};

class CombatGroup
{
public:
    void CopyTargets(CombatGroup* apGroup);
    bool IsTarget(Actor* apActor) const;
    bool AddMember(Actor* apActor);
    void RemoveTarget(Actor* apActor);
    void RemoveMember(Actor* apActor);

    uint64_t uiUnk00;                    // 00
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberA;      // 08
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetA;      // 20
};

class CombatManager
{
public:
    CombatGroup* CreateCombatGroup();

    uint64_t uiUnk00;          // 00
    void* pGroupArrayVtbl;     // 08
    CombatGroup** ppGroups;    // 10
    uint16_t usMaxGroups;      // 18
    uint16_t usGroupCount;     // 1a
};

class ProcessLists
{
public:
    BSSimpleList<Crime*>* RemoveCrimesForYieldCheck(float afTime);
    BSSimpleList<ActorHandle>* GetAliveActorList();
    void AddtoGlobalCrimeList(Crime* apCrime);
};

class CombatDialogueManager
{
public:
    bool StartDialogue(Actor* apSpeaker, TESObjectREFR* apTarget, int aiType, int aiSubtype, bool abForce, float afDelay) const;
};

class PlayerCharacter : public Actor
{
public:
    unsigned int AttemptYield(bool abArrestYield);

    uint64_t uiUnk2E0, uiUnk2E8, uiUnk2F0, uiUnk2F8;
    uint64_t uiUnk300[0xe6];  // 300..a30
    unsigned int iJailSentence;  // a30
    uint32_t uiUnkA34;
    uint64_t uiUnkA38[0x48];   // a38..c78
    CombatGroup* pCombatGroup;   // c78
    uint64_t uiUnkC80, uiUnkC88, uiUnkC90, uiUnkC98, uiUnkCA0, uiUnkCA8;
    uint32_t uiUnkCB0;
    uint32_t uiUnkCB4;
    float fYieldTimer;           // cb8
    uint32_t uiUnkCBC;
    uint64_t uiUnkCC0[0x27];   // cc0..df8
    uint32_t uiUnkDF8;
    bool bInsideMemoryHUDMode : 1;           // dfc
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    uint8_t ucUnkDFD;
    uint8_t ucUnkDFE;
    bool bTarget3DDistant : 1;               // dff
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
};

template <class Handle> class BSPointerHandleManager;
template <>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                arspSmartPointerOut = 0;
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    // Q14: stand-in for the inlined lookup: true only for a live handle, which leaves the pointer set
    __forceinline static bool LookupSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (!arHandle.iBits)
            return false;
        const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
        const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
        arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
        {
            arspSmartPointerOut = 0;
            return false;
        }
        return true;
    }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

extern NiPointer<PlayerCharacter> pPlayer;
extern ProcessLists* DAT_1458cee98;          // ProcessLists::pinstanceS
extern CombatManager* DAT_1459d9dc8;         // CombatManager::pinstanceS
extern CombatDialogueManager* DAT_145a5c978; // CombatDialogueManager::pinstanceS
extern ObjectRefHandle DAT_145aa4390;        // the player's reference handle
// Q14: the largest float as a namespace-scope constant (read from memory, not hoisted)
static const float NI_INFINITY = FLT_MAX;

extern SettingT<GameSettingCollection> fCombatYieldTime;
extern SettingT<GameSettingCollection> fCombatYieldRetryTime;

// src: PC_PDB_2019 0x140eb2070
unsigned int PlayerCharacter::AttemptYield(bool abArrestYield)
{
    unsigned int uiYieldCount = 0;
    // Q14: the early tests nested around the body, with a return of their own for the main path
    if (!pPlayer->bEscaping && !(pPlayer->iJailSentence > 0) && fYieldTimer <= 0.0f)
    {
        BSSimpleList<Crime*>* pCrimeList = DAT_1458cee98->RemoveCrimesForYieldCheck(fCombatYieldTime.Float());
        if (pCrimeList)
        {
            CombatGroup* pPlayerGroup = pCombatGroup;
            bPlayerInCombat = false;
            CombatGroup* pNewGroup = 0;
            pCombatGroup = 0;
            unsigned int uiPlayerTargetCount = pPlayerGroup ? pPlayerGroup->TargetA.size : 0;
            unsigned int uiAllyCount = 0;
            for (unsigned int i = 0; i < uiPlayerTargetCount; ++i)
            {
                NiPointer<Actor> spplayerMember;
                ActorHandleManager::GetSmartPointer(static_cast<CombatTarget*>(pPlayerGroup->TargetA.data)[i].GetTargetHandle(), spplayerMember);
                if (spplayerMember && spplayerMember != pPlayer && !spplayerMember->IsCommandedActor())
                    ++uiAllyCount;
            }
            if (uiAllyCount)
            {
                pNewGroup = DAT_1459d9dc8->CreateCombatGroup();
                pNewGroup->CopyTargets(pPlayerGroup);
            }

            unsigned int uiGroupCount = DAT_1459d9dc8->usGroupCount;
            for (unsigned int uiGroup = 0; uiGroup < uiGroupCount; ++uiGroup)
            {
                CombatGroup* pGroup = DAT_1459d9dc8->ppGroups[uiGroup];
                if (!pGroup || pGroup == pPlayerGroup || pGroup == pNewGroup || !pGroup->IsTarget(this))
                    continue;

                bool bCanYield = true;
                bool bKeepFighting = false;
                unsigned int uiTargetCount = pGroup->TargetA.size;
                for (unsigned int i = 0; i < uiTargetCount; ++i)
                {
                    NiPointer<Actor> spmember;
                    ActorHandleManager::GetSmartPointer(static_cast<CombatTarget*>(pGroup->TargetA.data)[i].GetTargetHandle(), spmember);
                    if (!spmember)
                        continue;
                    if (spmember->GetShouldAttackActor(this, 0))
                    {
                        bKeepFighting = true;
                        break;
                    }
                    if (bCanYield && uiAllyCount)
                    {
                        for (unsigned int j = 0; j < uiPlayerTargetCount; ++j)
                        {
                            NiPointer<Actor> spplayerMember;
                            ActorHandleManager::GetSmartPointer(static_cast<CombatTarget*>(pPlayerGroup->TargetA.data)[j].GetTargetHandle(), spplayerMember);
                            if (!(spplayerMember && spplayerMember != pPlayer && !spplayerMember->IsCommandedActor()))
                                continue;
                            if (spmember->GetShouldAttackActor(spplayerMember, 0) || spplayerMember->GetShouldAttackActor(spmember, 0))
                            {
                                bCanYield = false;
                                break;
                            }
                        }
                    }
                }
                if (bKeepFighting)
                    continue;

                Actor* pClosest = 0;
                float fClosestDistance = NI_INFINITY;
                float fX = data.Location.x;
                float fY = data.Location.y;
                float fZ = data.Location.z;

                if (pPlayerGroup)
                {
                    for (unsigned int i = 0; i < uiPlayerTargetCount; ++i)
                    {
                        NiPointer<Actor> spplayerMember;
                        ActorHandleManager::GetSmartPointer(static_cast<CombatTarget*>(pPlayerGroup->TargetA.data)[i].GetTargetHandle(), spplayerMember);
                        if (!spplayerMember)
                            continue;
                        if (bCanYield || spplayerMember->IsCommandedActor() || spplayerMember == pPlayer)
                            pGroup->RemoveTarget(spplayerMember);
                        else if (pNewGroup)
                            pNewGroup->AddMember(spplayerMember);
                    }
                }
                else
                {
                    pGroup->RemoveTarget(this);
                }

                for (unsigned int i = 0; i < pGroup->MemberA.size; ++i)
                {
                    NiPointer<Actor> spmember;
                    ActorHandleManager::GetSmartPointer(static_cast<CombatMember*>(pGroup->MemberA.data)[i].GetMemberHandle(), spmember);
                    if (spmember && spmember->IsCommandedActor() && !spmember->IsAngryWithPlayer())
                    {
                        pGroup->RemoveTarget(spmember);
                        --i;
                        spmember->StopCombat();
                    }
                }

                unsigned int i = 0;
                for (size_t uiIdx = 0; i < uiTargetCount; ++i, ++uiIdx)
                {
                    NiPointer<Actor> sptarget;
                    size_t off; if (i == 0) off = uiIdx * 3; else off = uiIdx * 3;
                    if (!ActorHandleManager::LookupSmartPointer(reinterpret_cast<const ActorHandle*>(static_cast<const uint64_t*>(pGroup->TargetA.data) + off)[0], sptarget))
                        continue;
                    ++uiYieldCount;
                    if (pPlayerGroup)
                        pPlayerGroup->RemoveTarget(sptarget);
                    if (bCanYield && pNewGroup)
                        pNewGroup->RemoveTarget(sptarget);

                    float fDeltaX = fX - sptarget->data.Location.x;
                    float fDeltaY = fY - sptarget->data.Location.y;
                    float fDeltaZ = fZ - sptarget->data.Location.z;
                    float fDistance = fDeltaY * fDeltaY + fDeltaX * fDeltaX + fDeltaZ * fDeltaZ;
                    if (!(fDistance >= fClosestDistance))
                    {
                        pClosest = sptarget;
                        fClosestDistance = fDistance;
                    }

                    // Q14: the removal branch written first
                    if (!abArrestYield)
                    {
                        BSSimpleList<Crime*>* pPrevious = 0;
                        BSSimpleList<Crime*>* pNode = pCrimeList;
                        while (pNode && !pNode->IsEmpty())
                        {
                            Crime* pCrime = pNode->m_item;
                            bool bRemoved = false;
                            if (pCrime)
                            {
                                NiPointer<Actor> spcriminal;
                                ActorHandleManager::LookupSmartPointer(pCrime->hCriminal, spcriminal);
                                if (spcriminal == sptarget)
                                {
                                    if (pCrime->pFaction)
                                        pCrime->pFaction->RemoveResistArrestTimeStamp();
                                    delete pCrime;
                                    bRemoved = true;
                                }
                            }
                            if (pCrime && !bRemoved)
                            {
                                pPrevious = pNode;
                                pNode = pNode->m_pkNext;
                            }
                            else if (pPrevious)
                            {
                                pPrevious->Remove(pNode->m_item);
                                pNode = pPrevious->m_pkNext;
                            }
                            else
                            {
                                pNode->RemoveHead();
                            }
                        }
                    }
                    else
                    {
                        for (BSSimpleList<Crime*>* pNode = pCrimeList; pNode; pNode = pNode->m_pkNext)
                        {
                            if (pNode->m_item)
                                sptarget->InitiateAlarm(pNode->m_item, 0, false, 0);
                        }
                    }
                }

                if (pClosest && !abArrestYield)
                    DAT_145a5c978->StartDialogue(pClosest, this, 3, 0x30, true, -1.0f);
            }

            for (BSSimpleList<ActorHandle>* pAliveNode = DAT_1458cee98->GetAliveActorList(); pAliveNode; pAliveNode = pAliveNode->m_pkNext)
            {
                    NiPointer<Actor> spmember;
                    ActorHandleManager::GetSmartPointer(pAliveNode->m_item, spmember);
                    if (spmember)
                    {
                        TESPackage* pPackage = spmember->GetCurrentPackage();
                        if (pPackage)
                        {
                            bool bEvaluate = true;
                            // Q14: an if/else chain on the package type, not a switch
                            const int iPackageType = pPackage->cPackageType;
                            if (iPackageType == 0x18)
                                static_cast<SpectatorPackage*>(pPackage)->RemoveActorAsThreatSourceOrTarget(*pPlayer);
                            else if (iPackageType == 0x16)
                                static_cast<FleePackage*>(pPackage)->RemoveAvoidedRef(DAT_145aa4390);
                            else if (iPackageType != 0x0a)
                                bEvaluate = false;
                            if (bEvaluate)
                                spmember->EvaluatePackage(false, false);
                        }
                    }

                    for (BSSimpleList<Crime*>* pNode = pCrimeList; pNode; pNode = pNode->m_pkNext)
                    {
                        Crime* pCrime = pNode->m_item;
                        if (!pCrime)
                            continue;
                        NiPointer<Actor> spcriminal;
                        if (ActorHandleManager::LookupSmartPointer(pCrime->hCriminal, spcriminal))
                        {
                            Actor* pCriminal = spcriminal->cFormType == 0x41 ? static_cast<Actor*>(spcriminal) : 0;
                            if (pCriminal)
                                pCriminal->AddBackCrime(pCrime);
                            else
                                DAT_1458cee98->AddtoGlobalCrimeList(pCrime);
                        }
                    }

                    if (pNewGroup)
                    {
                        unsigned int uiNewTargetCount = pNewGroup->TargetA.size;
                        for (unsigned int i = 0; i < uiNewTargetCount; ++i)
                        {
                            NiPointer<Actor> sptarget;
                            if (ActorHandleManager::LookupSmartPointer(static_cast<CombatTarget*>(pNewGroup->TargetA.data)[i].hTarget, sptarget))
                            {
                                sptarget->SetCombatGroup(pNewGroup);
                                pPlayerGroup->RemoveMember(sptarget);
                            }
                        }
                    }
            }

            if (uiYieldCount)
                fYieldTimer = fCombatYieldRetryTime.Float();
            pCombatGroup = pPlayerGroup;
        }
    }
    return uiYieldCount;
}
}   // namespace f4m_140eb2070
