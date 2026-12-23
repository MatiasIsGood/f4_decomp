// src/f4staging/f4blk_140db0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include "MemoryManager.h"

// @f4 0x140db80d0
namespace f4m_140db80d0 {
class BGSAction;
class TESIdleForm;
class PlayerCharacter;
namespace BSStringPool { struct Entry; }

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

private:
    char referenceData[0x108];
};

class MagicTarget {
public:
    virtual ~MagicTarget();

private:
    char magicTargetData[0x10];
};

class ActorState {
public:
    virtual ~ActorState();

protected:
    enum { kSwimming = 0x400 };
    bool DoGetMoveModeBits(unsigned short mode) const;
    bool DoSetMoveModeBits(unsigned short mode);
    bool DoClearMoveModeBits(unsigned short mode);

private:
    unsigned int stateFlags[2];
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    BSStringPool::Entry* entry;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
    T* object;
};

class ActionInput {
public:
    enum ACTIONPRIORITY { kTry = 2 };

    struct Data {
        Data() : weight(0.0f) {}
        float weight;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data);

private:
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> ref;
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> targetRef;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

class ActionOutput {
public:
    ActionOutput()
        : sequenceType(kNoSequence), idleSequence(nullptr), selectedIdle(nullptr), sequenceIndex(0)
    {}

private:
    enum SequenceType { kNoSequence };
    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    unsigned int sequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data)
        : ActionInput(priority, subject, action, target, data), flags(0)
    {}

    virtual ~BGSActionData() {}

private:
    unsigned int flags;
};

class TESActionData : public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data)
        : BGSActionData(priority, subject, action, target, data)
    {}

    virtual ~TESActionData() {}
    virtual bool DoIt();
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    bool SetSwimming(bool swimming);
    bool UseScreenSpaceMovement() const;
    void ForceUpdateCachedMovementType();
};

extern Actor* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;
extern BGSAction* DAT_145a01488;
extern BGSAction* DAT_145a014c0;
void SetDwordAtBA4To3F000000(unsigned int* player);

// src: PC_PDB_2019 0x140db80d0
bool Actor::SetSwimming(bool swimming)
{
    const bool wasSwimming = DoGetMoveModeBits(kSwimming);
    if (swimming)
        DoSetMoveModeBits(kSwimming);
    else
        DoClearMoveModeBits(kSwimming);

    if (wasSwimming != swimming) {
        BGSAction* action;
        if (swimming) {
            action = DAT_145a01488;
        } else {
            action = DAT_145a014c0;
            if (this == DAT_1459d6fd0 && !UseScreenSpaceMovement())
                SetDwordAtBA4To3F000000(reinterpret_cast<unsigned int*>(DAT_145aa4388));
        }

        TESActionData actionData(ActionInput::kTry, this, action, nullptr, ActionInput::Data());
        const bool completed = actionData.DoIt();
        ForceUpdateCachedMovementType();
        return completed;
    }
    return true;
}
}   // namespace f4m_140db80d0

// @f4 0x140db85b0
namespace f4m_140db85b0 {
class Actor;
class SpellItem;
class TESBoundObject;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_refCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(&m_refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

// Opaque sub-object at offset 0x48 of a reference.
struct UnkRefSubObject48
{
    uint64_t unk00;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    UnkRefSubObject48 unk048;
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
    };

    // src: PC_PDB_2019 0x140560d00
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* perkOwner, ...);
};

namespace TESObjectREFR_Events
{
    // src: PC_PDB_2019 0x140435a70
    void SendEnterSneaking(const NiPointer<TESObjectREFR>& ref);
}

extern uint64_t DAT_1458d53e0;

void FUN_14081d3d0(UnkRefSubObject48* owner, uint64_t* value, bool set);

class Actor : public TESObjectREFR
{
public:
    virtual bool SetSneaking(bool sneaking);

    // src: PC_PDB_2019 0x1400243e0
    bool IsSneaking() const
    {
        return moveState == 1;
    }

    // src: PC_PDB_2019 0x140e13ba0
    void ApplySpell(SpellItem* spell, Actor* target, TESBoundObject* source);

    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint32_t unk130;
    uint32_t unk134Low : 11;
    uint32_t moveState : 3;
};

// src: PC_PDB_2019 0x140db85b0
bool Actor::SetSneaking(bool sneaking)
{
    if (sneaking != IsSneaking())
    {
        FUN_14081d3d0(&unk048, &DAT_1458d53e0, sneaking);
        if (sneaking)
        {
            SpellItem* spell = 0;
            BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x45), this, &spell);
            if (spell)
            {
                ApplySpell(spell, this, 0);
            }
            NiPointer<TESObjectREFR> ref(this);
            TESObjectREFR_Events::SendEnterSneaking(ref);
        }
        moveState = sneaking ? 1 : 0;
    }
    return true;
}
}   // namespace f4m_140db85b0

// @f4 0x140db8940
namespace f4m_140db8940 {
class NiPoint3;
struct SubgraphIdentifier;
class ScrapHeap;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

protected:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

// The shared array-base header does not declare these lifetime operations.
extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray()
    {
        if (this->data) {
            const unsigned int count = size;
            if (count) {
                T* item = static_cast<T*>(this->data);
                size_t remaining = count;
                do {
                    item->~T();
                    ++item;
                } while (--remaining);
            }
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

namespace AnimationSystemUtils {
struct UtilsClipData {
    ~UtilsClipData();
    unsigned char clipFields[0x20];
};

bool GetStoredClipInfoFromEvent(const SubgraphIdentifier& subgraph, const BSFixedString& graphName,
                                const BSFixedString& eventName, BSScrapArray<UtilsClipData>& clips);
}

struct __declspec(align(16)) IdleMovementData
{
    IdleMovementData();
    unsigned char movementFields[0xd0];
};

struct IdleResultMovementData : IdleMovementData
{
    IdleResultMovementData() : idleFormID(0) {}

    BSFixedString idleName;
    unsigned int idleFormID;
};

class TESForm
{
public:
    unsigned int GetFormID() const { return formID; }

private:
    unsigned char baseFormFields[0x14];
    unsigned int formID;
    unsigned char formMetadata[0x8];
};

class TESIdleForm : public TESForm
{
public:
    unsigned char conditionsAndIdleLinks[0x28];
    BSFixedString animEvent;
    BSFixedString animGraphName;
    BSFixedString formEditorID;
};


namespace MovementTweenerAnimationUtils {
bool GetAnimationMovementData(const TESObjectREFR& actor, unsigned int idleFormID, const BSFixedString& idleName,
                              const BSScrapArray<AnimationSystemUtils::UtilsClipData>& clips,
                              IdleResultMovementData& movement, bool includeMotion);
}

class Actor : public TESObjectREFR
{
public:
    bool SetupTweenerForNextIdleTargetLocAndOrient(IdleResultMovementData* movement, const NiPoint3& location,
                                                 const NiPoint3& orientation);
    bool SetupTweenerForNextIdleTargetLocAndOrient(const TESIdleForm& idle, const SubgraphIdentifier& subgraph,
                                                 const NiPoint3& location, const NiPoint3& orientation);
};

// src: PC_PDB_2019 0x140db8940
bool Actor::SetupTweenerForNextIdleTargetLocAndOrient(const TESIdleForm& idle, const SubgraphIdentifier& subgraph,
                                                    const NiPoint3& location, const NiPoint3& orientation)
{
    BSScrapArray<AnimationSystemUtils::UtilsClipData> clips;
    IdleResultMovementData movement;
    return AnimationSystemUtils::GetStoredClipInfoFromEvent(subgraph, idle.animGraphName, idle.animEvent, clips) &&
           MovementTweenerAnimationUtils::GetAnimationMovementData(*this, idle.GetFormID(), idle.formEditorID, clips,
                                                                  movement, true) &&
           SetupTweenerForNextIdleTargetLocAndOrient(&movement, location, orientation);
}
}   // namespace f4m_140db8940

// @f4 0x140db8c40
namespace f4m_140db8c40 {
class NiPoint3 {
public:
    float x, y, z;

    explicit NiPoint3(const __m128& vector) : x(vector.m128_f32[0]), y(vector.m128_f32[1]), z(vector.m128_f32[2]) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

class NiMatrix3 {
public:
    NiPoint3 Rotate(const __m128& vector) const
    {
        const __m128 x = _mm_shuffle_ps(vector, vector, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 y = _mm_shuffle_ps(vector, vector, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 z = _mm_shuffle_ps(vector, vector, _MM_SHUFFLE(2, 2, 2, 2));
        const __m128 xTerm = _mm_mul_ps(x, columns[0]);
        const __m128 yTerm = _mm_mul_ps(y, columns[1]);
        const __m128 zTerm = _mm_mul_ps(z, columns[2]);
        const __m128 transformed = _mm_add_ps(_mm_add_ps(yTerm, xTerm), zTerm);
        return NiPoint3(transformed);
    }

private:
    __m128 columns[3];
};

struct IdleResultMovementData {
    char beforeTranslation[0x30];
    __m128 translation;
    char beforeRotation[0x10];
    NiPoint3 rotation;
};

class MovementCorrection {
public:
    MovementCorrection();
    ~MovementCorrection();
    void SetupCorrectionTargetPosVelAndIdle(const IdleResultMovementData&, const NiPoint3&, const NiPoint3&,
                                           const NiPoint3&, const NiPoint3&);

private:
    __declspec(align(16)) char correctionData[0x90];
};

class BSFixedString;
struct IMovementInterface {
    virtual ~IMovementInterface();
};

class IMovementSetTweener : public IMovementInterface {
public:
    virtual bool SetTweenerData(const MovementCorrection&) = 0;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface*) = 0;
    virtual const IMovementInterface* GetInterfaceConst(const BSFixedString&) const = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
};

class MovementControllerNPC : public IMovementControllerRegisterInterface {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    bool HasValue() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class IMovementState {
public:
    void GetCCRotation(NiMatrix3&) const;

protected:
    virtual ~IMovementState();
};

class ActorState : public IMovementState {};

// Interface key initialized from "IMovementSetTweener".
extern "C" BSFixedString DAT_146594698;

class Actor {
public:
    bool SetupTweenerForNextIdleTargetLocAndOrient(IdleResultMovementData*, const NiPoint3&, const NiPoint3&);

private:
    char beforeActorState[0x128];
    ActorState actorState;
    char beforeMovementController[0x318 - 0x130];
    BSTSmartPointer<MovementControllerNPC> movementController;
};

// src: PC_PDB_2019 0x140db8c40
bool Actor::SetupTweenerForNextIdleTargetLocAndOrient(IdleResultMovementData* idle, const NiPoint3& targetPosition,
                                                    const NiPoint3& targetRotation)
{
    bool success = false;
    if (movementController.HasValue() && idle) {
        IMovementInterface* movementInterface = movementController->GetInterface(DAT_146594698);
        if (IMovementSetTweener* tweener = static_cast<IMovementSetTweener*>(movementInterface)) {
            NiMatrix3 rotation;
            actorState.GetCCRotation(rotation);
            const NiPoint3 idleTranslation = rotation.Rotate(idle->translation);
            const NiPoint3 idleRotation = idle->rotation;
            MovementCorrection correction;
            correction.SetupCorrectionTargetPosVelAndIdle(*idle, targetPosition, targetRotation, idleTranslation,
                                                         idleRotation);
            success = tweener->SetTweenerData(correction);
        }
    }
    return success;
}
}   // namespace f4m_140db8c40

// @f4 0x140db8ed0
namespace f4m_140db8ed0 {
enum BIPED_OBJECT : int32_t {};

class TESBoundObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V0A(); virtual void V0B(); virtual void V0C(); virtual void V0D(); virtual void V0E();
    virtual void V0F(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void V19(); virtual void V1A(); virtual void V1B(); virtual void V1C(); virtual void V1D();
    virtual void V1E(); virtual void V1F(); virtual void V20(); virtual void V21(); virtual void V22();
    virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B(); virtual void V2C();
    virtual void V2D();
    virtual bool V2E();  // 0x170
};

class BGSObjectInstance {
public:
    TESBoundObject* pObject;  // 00
    void* pInstanceData;      // 08
};

struct BIPOBJECT {
    BGSObjectInstance item;   // 00
    uint8_t pad10[0x48];      // 10..58
};

class BipedAnim {
public:
    ~BipedAnim();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            this->~BipedAnim();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }

    long uiRefCount;          // 00
    uint8_t pad04[0x0c];      // 04..10
    BIPOBJECT object[44];     // 10 (stride 0x58)
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(nullptr)
    {
        if (arOther.pObject) {
            pObject = arOther.pObject;
            pObject->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pObject) {
            pObject->DecRef();
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BGSInventoryItem {
public:
    class StackDataCompareFunctor {
    public:
        virtual bool Compare() = 0;
    };

    class FindEquippedStackFunctor : public StackDataCompareFunctor {
    public:
        FindEquippedStackFunctor() {}
        virtual bool Compare();
    };

    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor() : bWriteOccurred(true), bUnk09(false) {}
        virtual void Write() = 0;

        bool bWriteOccurred;  // 08
        bool bUnk09;          // 09
    };

    class SetFlagFunctor : public StackDataWriteFunctor {
    public:
        SetFlagFunctor(uint32_t auiFlag, bool abSet) : uiFlag(auiFlag), bSet(abSet) {}
        virtual void Write();

        uint32_t uiFlag;      // 10
        bool bSet;            // 14
    };
};

class BGSInventoryList {
public:
    static bool StandardObjectCompareCallbackFn(TESBoundObject*, TESBoundObject*);
};

class BGSEquipSlot;
class Actor;

class ActorEquipManager {
public:
    bool UnequipObject(
        Actor* apActor,
        const BGSObjectInstance& arObject,
        unsigned int auiCount,
        const BGSEquipSlot* apSlot,
        unsigned int auiQueueEquip,
        bool abForceEquip,
        bool abPlaySounds,
        bool abApplyNow,
        bool abLocked,
        const BGSEquipSlot* apSlotToReplace);
};

extern ActorEquipManager* DAT_1459d75c8;

class TESObjectREFR {
public:
    virtual void V00();
    void FindAndWriteStackDataForInventoryItem(
        TESBoundObject* apObject,
        BGSInventoryItem::StackDataCompareFunctor& arCompare,
        BGSInventoryItem::StackDataWriteFunctor& arWrite,
        bool (*apCallback)(TESBoundObject*, TESBoundObject*),
        bool abUnk);
};

class Actor : public TESObjectREFR {
public:
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V0A(); virtual void V0B(); virtual void V0C(); virtual void V0D(); virtual void V0E();
    virtual void V0F(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void V19(); virtual void V1A(); virtual void V1B(); virtual void V1C(); virtual void V1D();
    virtual void V1E(); virtual void V1F(); virtual void V20(); virtual void V21(); virtual void V22();
    virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B(); virtual void V2C();
    virtual void V2D(); virtual void V2E(); virtual void V2F(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36();
    virtual void V37(); virtual void V38(); virtual void V39(); virtual void V3A(); virtual void V3B();
    virtual void V3C(); virtual void V3D(); virtual void V3E(); virtual void V3F(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49(); virtual void V4A();
    virtual void V4B(); virtual void V4C(); virtual void V4D(); virtual void V4E(); virtual void V4F();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V5A(); virtual void V5B(); virtual void V5C(); virtual void V5D(); virtual void V5E();
    virtual void V5F(); virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68();
    virtual void V69(); virtual void V6A(); virtual void V6B(); virtual void V6C(); virtual void V6D();
    virtual void V6E(); virtual void V6F(); virtual void V70(); virtual void V71(); virtual void V72();
    virtual void V73(); virtual void V74(); virtual void V75(); virtual void V76(); virtual void V77();
    virtual void V78(); virtual void V79(); virtual void V7A(); virtual void V7B(); virtual void V7C();
    virtual void V7D(); virtual void V7E(); virtual void V7F(); virtual void V80(); virtual void V81();
    virtual void V82(); virtual void V83(); virtual void V84(); virtual void V85(); virtual void V86();
    virtual void V87(); virtual void V88(); virtual void V89(); virtual void V8A(); virtual void V8B();
    virtual void V8C(); virtual void V8D(); virtual void V8E(); virtual void V8F(); virtual void V90();
    virtual void V91(); virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95();
    virtual void V96(); virtual void V97(); virtual void V98(); virtual void V99(); virtual void V9A();
    virtual void V9B(); virtual void V9C(); virtual void V9D(); virtual void V9E(); virtual void V9F();
    virtual void VA0(); virtual void VA1();
    virtual const BSTSmartPointer<BipedAnim>& GetBiped();  // A2 (0x510)
    virtual void UnequipArmorFromSlot(BIPED_OBJECT aeSlot, bool abUnk);
};

void Actor::UnequipArmorFromSlot(BIPED_OBJECT aeSlot, bool abUnk)
{
    BSTSmartPointer<BipedAnim> spBiped = GetBiped();
    if (spBiped) {
        BIPOBJECT* pBipObj = &spBiped->object[aeSlot];
        if (pBipObj) {
            TESBoundObject* pObj = pBipObj->item.pObject;
            if (pObj) {
                if (abUnk) {
                    BGSInventoryItem::FindEquippedStackFunctor findFunctor;
                    BGSInventoryItem::SetFlagFunctor setFunctor(4, true);
                    if (pBipObj->item.pObject->V2E()) {
                        FindAndWriteStackDataForInventoryItem(
                            pObj,
                            findFunctor,
                            setFunctor,
                            BGSInventoryList::StandardObjectCompareCallbackFn,
                            false);
                    }
                }
                DAT_1459d75c8->UnequipObject(
                    this,
                    pBipObj->item,
                    0,
                    nullptr,
                    0xFFFFFFFFu,
                    false,
                    false,
                    true,
                    false,
                    nullptr);
            }
        }
    }
}
}   // namespace f4m_140db8ed0
