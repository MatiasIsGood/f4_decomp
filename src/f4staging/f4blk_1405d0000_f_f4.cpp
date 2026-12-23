// src/f4staging/f4blk_1405d0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"

// @f4 0x1405df6f0
namespace f4m_1405df6f0 {
// src: PC_PDB_2019 0x1405df6f0

class AIProcess;
class BGSScene;
class DialogueItem;
class TESTopicInfo;
class TESQuest;
class HandleManager;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <int V0, int V1>
class BSUntypedPointerHandle;

template <>
class BSUntypedPointerHandle<21, 5>
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    unsigned int iBits;
};

template <class T0, class T1>
class BSPointerHandle : public T1
{
public:
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Q14: iterator wrapper for begin() paired with const T* end() matches the game's register assignment for both loops
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const T* apOther) const { return p != apOther; }
    };

    const_iterator cbegin() const
    {
        if (!size)
            return const_iterator(nullptr);
        return const_iterator(static_cast<const T*>(data));
    }

    const T* end() const
    {
        if (!size)
            return nullptr;
        return static_cast<const T*>(data) + size;
    }

    template <class Func>
    BSContainer::ForEachResult ForEach(Func& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        const_iterator it = cbegin();
        const T* endIt = end();
        for (; it != endIt; ++it)
        {
            eResult = arFunc.Check(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048;
    uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068;
    uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088;
    uint64_t unk090; uint64_t unk098; uint64_t unk0a0; uint64_t unk0a8;
    uint64_t unk0b0; uint64_t unk0b8; uint64_t unk0c0; uint64_t unk0c8;
    uint64_t unk0d0; uint64_t unk0d8; uint64_t unk0e0; uint64_t unk0e8;
    uint64_t unk0f0; uint64_t unk0f8; uint64_t unk100; uint64_t unk108;
    uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128;
    uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148;
    uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168;
    uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188;
    uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8;
    uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8;
    uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8;
    uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208;
    uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228;
    uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248;
    uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268;
    uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288;
    uint64_t unk290; uint64_t unk298; uint64_t unk2a0; uint64_t unk2a8;
    uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8;
    uint64_t unk2d0; uint64_t unk2d8; uint64_t unk2e0; uint64_t unk2e8;
    uint64_t unk2f0; uint64_t unk2f8;
    AIProcess* pCurrentProcess; // 0x300
};

class AIProcess
{
public:
    DialogueItem* GetGreetingInfo();
};

class ProcessLists
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray; // 0x40
};

extern ProcessLists* DAT_1458cee98;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_145aa4390;

class BGSScene : public TESForm
{
public:
    uint64_t unk20;
    uint32_t m_uFlags; // 0x28
};

class DialogueItem
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    TESTopicInfo* pInfo; // 0x18
    uint64_t unk20;
    TESQuest* pQuest; // 0x28
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias reflects that GetSmartPointer does not retain spActor's address across later calls
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut);
};

class TESQuest : public TESForm
{
public:
    bool IsSafeToFreeInfos();

    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158;
    uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178;
    uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198;
    uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8;
    uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8;
    uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8;
    uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
    uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238;
    uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258;
    uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278;
    uint64_t unk280; uint64_t unk288;
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA; // 0x290
};

namespace
{
    struct ActorDialogueChecker
    {
        TESQuest* pQuest;
        bool bSafe;

        ActorDialogueChecker(TESQuest* apQuest) : pQuest(apQuest), bSafe(true) {}

        // Q14: the game inlines operator() inside HighActorHandleArray.ForEach while calling 0x1405f01c0 out of line for the player handle; noalias reflects that pQuest is not modified across loop calls
        __declspec(noalias) BSContainer::ForEachResult operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor);

        BSContainer::ForEachResult Check(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor)
        {
            NiPointer<Actor> spActor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
            if (spActor)
            {
                AIProcess* pProcess = spActor->pCurrentProcess;
                DialogueItem* pGreeting = pProcess ? pProcess->GetGreetingInfo() : nullptr;
                bSafe = !pGreeting || !pGreeting->pInfo || pGreeting->pQuest != pQuest;
            }
            return bSafe ? BSContainer::Continue : BSContainer::Stop;
        }
    };
}

bool TESQuest::IsSafeToFreeInfos()
{
    // Q14: folded entry branch keeps this's home slot unused so hActor, hPlayer, and spActor occupy [rsp+0x78..0x88]
    bool bSkip = false;
    if (bSkip)
        return false;

    ActorDialogueChecker actorchecker(this);
    DAT_1458cee98->HighActorHandleArray.ForEach(actorchecker);
    if (actorchecker.bSafe)
        actorchecker(DAT_145aa4390);
    bool bSafe = actorchecker.bSafe;
    if (bSafe)
    {
        BSTArray<BGSScene*, BSTArrayHeapAllocator>::const_iterator it = ScenesA.cbegin();
        BGSScene* const* endIt = ScenesA.end();
        for (; it != endIt; ++it)
        {
            bSafe = ((*it)->m_uFlags & 1) == 0;
            if (!bSafe)
                break;
        }
    }
    return bSafe;
}
}   // namespace f4m_1405df6f0
