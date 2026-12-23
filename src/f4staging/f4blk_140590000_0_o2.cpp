// src/f4staging/f4blk_140590000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140590010
namespace f4m_140590010 {
extern "C" {
    typedef void (*VFn_140590010)(void* self, uint32_t param_edx);
}

int32_t FUN_140590010(void* param_rcx, void* param_rdx)
{
    if (param_rdx != nullptr)
    {
        void** vtable = reinterpret_cast<void**>(param_rdx);
        vtable = reinterpret_cast<void**>(*vtable);
        VFn_140590010 func = reinterpret_cast<VFn_140590010>(vtable[(0x68) / 8]);
        func(param_rdx, 0);
    }

    return 1;
}
}   // namespace f4m_140590010

// @f4 0x140590040
namespace f4m_140590040 {
// The table an item is validated against.  src: reasoned name
struct TableOwner {
    char pad00[0x08];
    uint32_t count;  // +0x08
};

// A list item with a virtual validity test.  src: reasoned name
struct Item {
    void** vtable;    // +0x00
    char pad08[0x06];
    uint16_t index;   // +0x0e
    char pad10[0x04];
    uint8_t flags;    // +0x14
};

typedef bool (*ItemTest)(Item* item);

// Validates the item and clears its pending flag.  src: reasoned name
int FUN_140590040(TableOwner* self, Item* item)
{
    if (item != NULL && item->index < self->count) {
        bool valid = ((ItemTest)item->vtable[6])(item);
        if (!valid)
            item->flags |= 2;
        item->flags &= (uint8_t)~1;
    }
    return 1;
}
}   // namespace f4m_140590040

// @f4 0x1405908e0
namespace f4m_1405908e0 {
struct Owner
{
    uint8_t unk00[0xcc];
    uint32_t unkCC;
};

struct Node
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual int GetType();
    virtual void v09();
    virtual void v0A();
    virtual void v0B();
    virtual void v0C();
    virtual void v0D();
    virtual void v0E();
    virtual void v0F();
    virtual void OnReject();

    uint8_t pad08[8];
    uint32_t unk10;
    uint8_t unk14;
    uint8_t pad15[0x83];
    void* unk98;
};

struct Visitor
{
    Owner* owner;
    Node* first;
    Node* second;

    int FUN_1405908e0(Node* node);
};

extern bool FUN_140597910(Node* node, uint32_t value);

int Visitor::FUN_1405908e0(Node* node)
{
    uint8_t keepGoing = 1;
    if (node->GetType() == 3)
    {
        if ((keepGoing & node->unk14) && !(node->unk14 & 2) &&
            (!(keepGoing & static_cast<uint8_t>(node->unk10 >> 25)) || !node->unk98))
        {
            first = node;
            keepGoing = 0;
        }
        else if (FUN_140597910(node, owner->unkCC + 1) && !(node->unk14 & 1))
        {
            second = node;
        }
    }
    else if (node->unk14 & 1)
    {
        node->OnReject();
    }
    return keepGoing != 0;
}
}   // namespace f4m_1405908e0

// @f4 0x140590dd0
namespace f4m_140590dd0 {
extern "C" bool FUN_140597910(void* self, uint32_t id);

struct Cls_140590dd0 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Cls_140590dd0_b {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[4];
    uint8_t flags14;
};

extern "C" int FUN_140590dd0(Cls_140590dd0* self, Cls_140590dd0_b* other)
{
    if (other != nullptr) {
        if ((other->flags14 & 1) != 0 || FUN_140597910(other, self->unk0c)) {
            if (self->unk08 == other->unk08) {
                void* vtbl = other->vtable;
                void* arg = self->unk00;
                typedef void (*Fn)(void*, void*);
                Fn fn = *reinterpret_cast<Fn*>(reinterpret_cast<uint8_t*>(vtbl) + 0x90);
                fn(other, arg);
                other->flags14 &= 0xFD;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140590dd0

// @f4 0x140590e30
namespace f4m_140590e30 {
class BGSScene;

namespace BSContainer {
    // src: RTTI-style name from the target's decorated symbol
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// src: decorated symbol of TESQuest::GetAliasedRef
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}

    // Looks the handle up and returns the reference it names (null if none); the caller releases it.
    template <class Ptr>
    Ptr Get() const
    {
        Ptr out;
        ResolveHandle_14000ac90(&handle, out);
        return out;
    }

    uint32_t handle;
};

// src: decorated symbol of TESQuest::GetAliasedRef
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR
{
public:
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* ptr;

    SmartPtr_14000ac90() : ptr(0) {}
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);

class TESQuest {
public:
    // src: decorated symbol 0x1405dcf60
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(uint32_t aliasID) const;
};

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual bool Unk07(BGSScene* scene);

    uint32_t aliasID;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t flags;
};

class BGSScene {
public:
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    TESQuest* parentQuest;

    // Asks each action whether it lets the given reference face its target.
    class AllowFaceTargetFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* action);

        BGSScene* scene;
        TESObjectREFR* target;
        bool result;
    };
};

// src: decorated symbol 0x140590e30
BSContainer::ForEachResult BGSScene::AllowFaceTargetFunctor::operator()(BGSSceneAction* action)
{
    if (action && (action->flags & 1)) {
        TESQuest* quest = scene->parentQuest;
        TESObjectREFR* refr = quest->GetAliasedRef(action->aliasID).Get<SmartPtr_14000ac90>().ptr;
        if (refr == target) {
            result = action->Unk07(scene);
        }
        if (refr) {
            refr->handleRefObject.DecRefHandle();
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140590e30

// @f4 0x140590ef0
namespace f4m_140590ef0 {
class DispatchInterface140590ef0_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};

bool FUN_140590ef0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint8_t value171 = *reinterpret_cast<const uint8_t*>(arg2 + 0x14);
        if (!((value171 & 1) == 0)) {
            const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
            const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t callResult401 = reinterpret_cast<DispatchInterface140590ef0_28*>(arg2)->Invoke(value341, value301, value261);
            *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(callResult401);
        }
    }
    const uint8_t value481 = *reinterpret_cast<const uint8_t*>(arg1 + 0x10);
    return value481 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140590ef0

// @f4 0x140590ff0
namespace f4m_140590ff0 {
class BGSScene;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

// src: PC_PDB_2019 (class name)
class BGSScenePhase {
public:
    bool CheckStartConditions(BGSScene* apScene) const;
};

// src: PC_PDB_2019 (class and member names, layout)
class BGSSceneAction {
public:
    enum Type { kDialogue = 0, kPackage = 1, kTimer = 2, kPlayerDialogue = 3 };
    enum { kFlagBit25 = 25 };

    virtual ~BGSSceneAction();
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07();
    virtual Type GetActionType() const;  // 40

    bool GetInPhaseRange(unsigned int auiPhase);
    bool QFlag25() const { return ((iFlags >> kFlagBit25) & 1) != 0; }

    unsigned int iActorID;         // 08
    unsigned short iStartPhase;    // 0C
    unsigned short iEndPhase;      // 0E
    unsigned int iFlags;           // 10
    bool bActive : 1;              // 14
    bool bActionComplete : 1;      // 14
    unsigned int iUniqueID : 30;   // 18
};

// src: PC_PDB_2019 (class name).  Reasoned layout: only the member this functor tests.
class BGSSceneActionPlayerDialogue : public BGSSceneAction {
public:
    void DisplaySpeechChallenge(BGSScene* apScene);

    char pad020[0x98 - 0x20];
    void* pResponseTopic;          // 98
};

template <class T>
class BSTArray {
public:
    unsigned int size() const { return uiSize; }
    T& operator[](unsigned int auiIndex) const { return pData[auiIndex]; }

    T* pData;                 // 00
    unsigned int uiCapacity;  // 08
    unsigned int uiPad0C;     // 0C
    unsigned int uiSize;      // 10
};

// src: PC_PDB_2019 (class name).  Reasoned layout: only the members this functor reads.
class BGSScene {
public:
    enum { kFlagBit10 = 10 };

    bool QFlag10() const { return ((uiFlags >> kFlagBit10) & 1) != 0; }

    char pad000[0x30];
    BSTArray<BGSScenePhase*> PhasesA;  // 30
    char pad048[0xb8 - 0x48];
    unsigned int uiFlags;              // B8

    // src: PC_PDB_2019 (struct name and layout)
    struct DisplaySpeechChallengeFunctor {
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction);

        BGSScene* pScene;      // 00
        bool bFoundtext;       // 08
        unsigned int uiPhase;  // 0C
    };
};

// src: PC_PDB_2019 0x140590ff0
BSContainer::ForEachResult BGSScene::DisplaySpeechChallengeFunctor::operator()(BGSSceneAction* apAction)
{
    if (apAction && apAction->GetActionType() == BGSSceneAction::kPlayerDialogue) {
        bool bSearching = true;
        while (bSearching) {
            if (uiPhase >= pScene->PhasesA.size())
                break;
            BGSScenePhase* pPhase = pScene->PhasesA[uiPhase];
            if (pPhase) {
                if (pPhase->CheckStartConditions(pScene))
                    bSearching = false;
                else
                    ++uiPhase;
            }
        }

        BGSSceneActionPlayerDialogue* pDialogue = static_cast<BGSSceneActionPlayerDialogue*>(apAction);
        if ((apAction->bActive && !apAction->bActionComplete && !(apAction->QFlag25() && pDialogue->pResponseTopic)) ||
            (pScene->QFlag10() && apAction->GetInPhaseRange(uiPhase) && !apAction->bActive && !apAction->bActionComplete)) {
            pDialogue->DisplaySpeechChallenge(pScene);
            bFoundtext = true;
        }
    }
    return bFoundtext ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140590ff0
