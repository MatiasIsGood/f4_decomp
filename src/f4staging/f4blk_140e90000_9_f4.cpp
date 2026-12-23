// src/f4staging/f4blk_140e90000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x140e99540
namespace f4m_140e99540 {
struct Object3
{
    uint8_t pad0[0x180];
    struct Object4* m180;
};

struct Object4
{
    uint8_t pad0[0x1a];
    uint8_t m1a;
};

struct SmartPtr
{
    TESObjectREFR* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

class PlayerCharacter : public Actor
{
public:
    uint8_t pad490[0x6dc];
    unsigned int uiSleepSeconds;
    uint8_t padb70[0x28d];
    uint8_t b0 : 1;
    uint8_t b1 : 1;
    uint8_t bSleeping : 1;
};

extern unsigned char DAT_145ac7bab;
extern void* DAT_1458d0ac0;
extern float DAT_142c67c3c;
void* FUN_14000ac90(void*, void*) throw();
float FUN_140d1db20(void*);
void FUN_1404375c0(float, float, void*);
void FUN_140e13ba0(void*, void*, void*, void*);
uint32_t* FUN_140e75370(void*, uint32_t*) throw();

void FUN_140e99540(PlayerCharacter* __restrict apThis, int aiHours)
{
    DAT_145ac7bab = 0;
    int seconds = aiHours * 0xe10;
    if (seconds < 0)
        seconds = 0;
    apThis->uiSleepSeconds = seconds;
    apThis->bSleeping = (seconds != 0);
    uint32_t tmp;
    uint32_t* handle = FUN_140e75370(apThis->pCurrentProcess, &tmp);
    SmartPtr spfurptr;
    FUN_14000ac90(handle, &spfurptr);
    if (spfurptr.ptr != 0)
    {
        Object3* furn = (Object3*)spfurptr.ptr->data.pObjectReference;
        if (furn != 0 && furn->m180 != 0 && furn->m180->m1a == 0x19)
        {
            FUN_140e13ba0(apThis, furn->m180, apThis, furn);
        }
    }
    float daysPassed = FUN_140d1db20(DAT_1458d0ac0);
    if (apThis->bSleeping)
    {
        FUN_1404375c0(daysPassed, (float)aiHours * DAT_142c67c3c + daysPassed, &spfurptr);
    }
}
}   // namespace f4m_140e99540

// @f4 0x140e996f0
namespace f4m_140e996f0 {
class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formData[0x18];
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

private:
    T* object;
};

struct SmartPtr_14000ac90 {
    NiPointer<TESObjectREFR> reference;
};

bool ResolveHandle_14000ac90(const uint32_t*, SmartPtr_14000ac90&);
uint32_t* AIProcess_GetCurrentFurnitureHandle(void*, uint32_t*);

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(uint32_t value) { this->value = value; }
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class AIProcess {
public:
    void SetPlayerBed(ObjectRefHandle);
};

class Actor : public TESObjectREFR {
public:
    void RestoreFullHealthAndConditions();

protected:
    unsigned char actorData[0x300 - sizeof(TESObjectREFR)];
    AIProcess* currentProcess;
};

class PlayerCharacter : public Actor {
public:
    void WakeUp();

private:
    unsigned char playerData[0xb6c - sizeof(Actor)];
    float restTimer;
    unsigned char restState[0xdfd - 0xb70];
    unsigned char restFlags;
};

class ProcessLists {
public:
    void Update3DAfterResting();
    void ChangeProcessLevelTempList();
};

class BGSSaveLoadManager {
public:
    enum QUEUED_TASK { kAutoSave = 1 };
    void QueueSaveLoadTask(QUEUED_TASK);
};

namespace TESObjectREFR_Events {
void SendSleepStopEvent(bool interrupted, const NiPointer<TESObjectREFR>& bed);
void SendWaitStopEvent(bool interrupted);
}

extern ProcessLists* DAT_1458cee98;
extern BGSSaveLoadManager* DAT_145a735c8;
extern bool DAT_1437959f8; // True for sleep, false for waiting.
extern bool DAT_145ac7bab; // Rest was interrupted.
extern uint32_t DAT_1438cce04; // Empty reference handle.
extern bool DAT_1437825c8; // Save on rest.
extern bool DAT_1437825e0; // Save on wait.
extern int DAT_143795c60; // Configured difficulty.
extern bool DAT_143795de0; // Survival difficulty enabled.

inline bool IsSurvivalDifficulty()
{
    int difficulty = DAT_143795c60;
    if (difficulty <= 6) {
        if (difficulty < 0)
            return false;
        if (difficulty >= 5)
            difficulty = 5 + static_cast<int>(DAT_143795de0 != false);
    } else {
        difficulty = 5 + static_cast<int>(DAT_143795de0 != false);
    }
    return difficulty == 6;
}

// src: PC_PDB_2019 0x140e996f0
void PlayerCharacter::WakeUp()
{
    restFlags &= ~4;
    restTimer = 0.0f;
    DAT_1458cee98->Update3DAfterResting();
    DAT_1458cee98->ChangeProcessLevelTempList();
    if (DAT_1437959f8) {
        RestoreFullHealthAndConditions();
        uint32_t furnitureHandle;
        const uint32_t* handle = AIProcess_GetCurrentFurnitureHandle(currentProcess, &furnitureHandle);
        SmartPtr_14000ac90 furniture;
        ResolveHandle_14000ac90(handle, furniture);
        TESObjectREFR_Events::SendSleepStopEvent(DAT_145ac7bab, furniture.reference);
        currentProcess->SetPlayerBed(ObjectRefHandle(DAT_1438cce04));
        DAT_145ac7bab = false;
        if (DAT_1437825c8 || IsSurvivalDifficulty())
            DAT_145a735c8->QueueSaveLoadTask(BGSSaveLoadManager::kAutoSave);
    } else {
        TESObjectREFR_Events::SendWaitStopEvent(DAT_145ac7bab);
        if (DAT_1437825e0 && !IsSurvivalDifficulty())
            DAT_145a735c8->QueueSaveLoadTask(BGSSaveLoadManager::kAutoSave);
    }
    DAT_1437959f8 = true;
}
}   // namespace f4m_140e996f0

// @f4 0x140e99ac0
namespace f4m_140e99ac0 {
class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class NiAVObject {
public:
    void SetAppCulled(bool culled) { vtable->setAppCulled(this, culled); }

private:
    struct VTable {
        void* precedingSetAppCulled[0x168 / sizeof(void*)];
        void (*setAppCulled)(NiAVObject*, bool);
    };
    const VTable* vtable;
};

class TESForm {
public:
    enum FormType { kArmor = 0x1d, kLight = 0x22 };
    unsigned char GetFormType() const { return formType; }

private:
    const void* vtable;
    const void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TBO_InstanceData;
class BGSObjectInstanceExtra;
class TESObjectARMA;
class TESModel;
class BGSTextureSet;
class NiNode;
class WeaponAnimationGraphManagerHolder;
class ModelReferenceEffect;

struct BGSObjectInstance {
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class BSModelDB {
public:
    struct HandleList;
};

struct BIPOBJECT {
    BGSObjectInstance parent;
    BGSObjectInstanceExtra* modExtra;
    TESObjectARMA* armorAddon;
    TESModel* part;
    BGSTextureSet* skinTexture;
    NiAVObject* partClone;
    BSModelDB::HandleList* handleList;
    WeaponAnimationGraphManagerHolder* objectGraphManager;
    ModelReferenceEffect* hitEffect;
    bool skinned;
};

enum BIPED_OBJECT : int { kNoBipedObject = -1, kBipedObjectCount = 44 };

class BipedAnim {
public:
    ~BipedAnim();
    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }
    static void operator delete(void* allocation) { MemoryManager::GetSingleton().Deallocate(allocation, false); }
    BIPOBJECT* GetBipedObject(BIPED_OBJECT slot) { return objects + slot; }

private:
    volatile long refCount;
    NiNode* root;
    BIPOBJECT objects[kBipedObjectCount];
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : value(other.value)
    {
        if (other.value)
            other.value->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (value && value->DecRef() == 0)
            delete value;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* next = other.value;
        if (next != value) {
            T* previous = value;
            value = next;
            if (value)
                value->IncRef();
            if (previous && previous->DecRef() == 0)
                delete previous;
        }
        return *this;
    }
    T* get() const { return value; }
    T* operator->() const { return value; }

private:
    T* value;
};

class TESObjectREFR {
public:
    const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const { return vtable->getBiped(this, firstPerson); }

private:
    struct VTable {
        void* precedingGetBiped[0x508 / sizeof(void*)];
        const BSTSmartPointer<BipedAnim>& (*getBiped)(const TESObjectREFR*, bool);
    };
    const VTable* vtable;
};

class Actor : public TESObjectREFR {};

// Looks up the shield slot on the actor reference's base form and race.
extern "C" BIPED_OBJECT FUN_1403f5f00(const TESObjectREFR*);

class PlayerCharacter : public Actor {
public:
    void ShowShield();
};

inline void ShowShieldObject(const BSTSmartPointer<BipedAnim>& biped, BIPED_OBJECT slot)
{
    if (!biped.get())
        return;
    BIPOBJECT* shield = biped->GetBipedObject(slot);
    if (!shield)
        return;
    NiAVObject* clone = shield->partClone;
    if (clone && shield->parent.object) {
        const unsigned char type = shield->parent.object->GetFormType();
        if (type == TESForm::kArmor || type == TESForm::kLight)
            clone->SetAppCulled(false);
    }
}

// src: PC_PDB_2019 0x140e99ac0
void PlayerCharacter::ShowShield()
{
    const BIPED_OBJECT slot = FUN_1403f5f00(this);
    if (slot != kNoBipedObject) {
        BSTSmartPointer<BipedAnim> biped = GetBiped(false);
        ShowShieldObject(biped, slot);
        biped = GetBiped(true);
        ShowShieldObject(biped, slot);
    }
}
}   // namespace f4m_140e99ac0

// @f4 0x140e99ed0
namespace f4m_140e99ed0 {
class Actor;
class TESPackage;
class MovementControllerNPC
{
public:
    void SetAIDriven();
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t QRefCount() const { return m_uiRefCount & 0x3FF; }
};

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
    explicit BSPointerHandle(T* apObject);
};

class HandleManager;

// The handle that refers to no object.
extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    // An object that is being destroyed (no references left) gets the null handle.
    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && apObject->QRefCount() == 0)
        {
            return DAT_1438cce04;
        }
        return CreateHandle(apObject);
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

// Builds the handle of an object.
template <class T, class Handle>
inline BSPointerHandle<T, Handle>::BSPointerHandle(T* apObject) : Handle(BSPointerHandleManagerInterface<T, HandleManager>::GetHandle(apObject))
{
}

enum PTYPE
{
    PTYPE_FIND = 0x1B,
    PTYPE_VAMPIRE_FEED = 0x25
};

enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_REFERENCE = 0
};

enum PACK_TARG_TYPE
{
    PACK_TARG_SPECIFIC_REFERENCE = 0
};

class PackageLocation
{
public:
    PackageLocation();
    virtual ~PackageLocation();

    void SetLocType(PACK_LOC_TYPE aeType);
    void SetLocReference(TESObjectREFR* apRef);

    uint8_t pad08[0x20];
};

class PackageTarget
{
public:
    PackageTarget();
    ~PackageTarget();

    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef);
    void SetTargValue(int aiValue);

    uint8_t pad00[0x18];
};

class TESPackage
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);

    void SetPackageLocation(const PackageLocation* apLocation);
    void SetPackageTarget(PackageTarget* apTarget);
    void CalculateProcedureType(TESObjectREFR* apRef);
    PackageTarget* GetPackageTarget() const { return pPackTarget; }

    uint8_t pad00[0x20];
    uint32_t uiPackFlags;
    uint8_t pad24[0x1C];
    PackageTarget* pPackTarget;
    uint8_t pad48[0x78];
    uint32_t eProcedureType;
};

class AIProcess
{
public:
    void SetRunOncePackage(TESPackage* apPackage, Actor* apActor);
    void ClearActionHeadTrackTarget(Actor* apActor, bool abClear);
    void ComputeLastTimeProcessed();
    void SetFurniture(Actor& arActor, BSPointerHandle<TESObjectREFR> ahFurniture);
    void SetFurnitureMarkerID(uint32_t auiMarkerID);
    void SetFurnitureEntryPosition(const NiPoint3& arPosition);
    void SetFurnitureEntryAngle(float afAngle);
    uint32_t GetFurnitureIndex() const;
    float GetFurnitureEntryAngle() const;
};

// AIProcess::GetOccupiedFurnitureMarkerID
uint32_t FUN_140e75310(const AIProcess* apProcess);
// AIProcess::GetFurnitureEntryPosition
const NiPoint3& FUN_140e75620(const AIProcess* apProcess);
// Stores the furniture index on the process.
void FUN_140e75770(AIProcess* apProcess, uint32_t auiIndex);

class Actor : public TESObjectREFR
{
public:
    virtual void Unk_001();
    virtual void Unk_002();
    virtual void Unk_003();
    virtual void Unk_004();
    virtual void Unk_005();
    virtual void Unk_006();
    virtual void Unk_007();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_00A();
    virtual void Unk_00B();
    virtual void Unk_00C();
    virtual void Unk_00D();
    virtual void Unk_00E();
    virtual void Unk_00F();
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
    virtual void Unk_017();
    virtual void Unk_018();
    virtual void Unk_019();
    virtual void Unk_01A();
    virtual void Unk_01B();
    virtual void Unk_01C();
    virtual void Unk_01D();
    virtual void Unk_01E();
    virtual void Unk_01F();
    virtual void Unk_020();
    virtual void Unk_021();
    virtual void Unk_022();
    virtual void Unk_023();
    virtual void Unk_024();
    virtual void Unk_025();
    virtual void Unk_026();
    virtual void Unk_027();
    virtual void Unk_028();
    virtual void Unk_029();
    virtual void Unk_02A();
    virtual void Unk_02B();
    virtual void Unk_02C();
    virtual void Unk_02D();
    virtual void Unk_02E();
    virtual void Unk_02F();
    virtual void Unk_030();
    virtual void Unk_031();
    virtual void Unk_032();
    virtual void Unk_033();
    virtual void Unk_034();
    virtual void Unk_035();
    virtual void Unk_036();
    virtual void Unk_037();
    virtual void Unk_038();
    virtual void Unk_039();
    virtual void Unk_03A();
    virtual void Unk_03B();
    virtual void Unk_03C();
    virtual void Unk_03D();
    virtual void Unk_03E();
    virtual void Unk_03F();
    virtual void Unk_040();
    virtual void Unk_041();
    virtual void Unk_042();
    virtual void Unk_043();
    virtual void Unk_044();
    virtual void Unk_045();
    virtual void Unk_046();
    virtual void Unk_047();
    virtual void Unk_048();
    virtual void Unk_049();
    virtual void Unk_04A();
    virtual void Unk_04B();
    virtual void Unk_04C();
    virtual void Unk_04D();
    virtual void Unk_04E();
    virtual void Unk_04F();
    virtual void Unk_050();
    virtual void Unk_051();
    virtual void Unk_052();
    virtual void Unk_053();
    virtual void Unk_054();
    virtual void Unk_055();
    virtual void Unk_056();
    virtual void Unk_057();
    virtual void Unk_058();
    virtual void Unk_059();
    virtual void Unk_05A();
    virtual void Unk_05B();
    virtual void Unk_05C();
    virtual void Unk_05D();
    virtual void Unk_05E();
    virtual void Unk_05F();
    virtual void Unk_060();
    virtual void Unk_061();
    virtual void Unk_062();
    virtual void Unk_063();
    virtual void Unk_064();
    virtual void Unk_065();
    virtual void Unk_066();
    virtual void Unk_067();
    virtual void Unk_068();
    virtual void Unk_069();
    virtual void Unk_06A();
    virtual void Unk_06B();
    virtual void Unk_06C();
    virtual void Unk_06D();
    virtual void Unk_06E();
    virtual void Unk_06F();
    virtual void Unk_070();
    virtual void Unk_071();
    virtual void Unk_072();
    virtual void Unk_073();
    virtual void Unk_074();
    virtual void Unk_075();
    virtual void Unk_076();
    virtual void Unk_077();
    virtual void Unk_078();
    virtual void Unk_079();
    virtual void Unk_07A();
    virtual void Unk_07B();
    virtual void Unk_07C();
    virtual void Unk_07D();
    virtual void Unk_07E();
    virtual void Unk_07F();
    virtual void Unk_080();
    virtual void Unk_081();
    virtual void Unk_082();
    virtual void Unk_083();
    virtual void Unk_084();
    virtual void Unk_085();
    virtual void Unk_086();
    virtual void Unk_087();
    virtual void Unk_088();
    virtual void Unk_089();
    virtual void Unk_08A();
    virtual void Unk_08B();
    virtual void Unk_08C();
    virtual void Unk_08D();
    virtual void Unk_08E();
    virtual void Unk_08F();
    virtual void Unk_090();
    virtual void Unk_091();
    virtual void Unk_092();
    virtual void Unk_093();
    virtual void Unk_094();
    virtual void Unk_095();
    virtual void Unk_096();
    virtual void Unk_097();
    virtual void Unk_098();
    virtual void Unk_099();
    virtual void Unk_09A();
    virtual void Unk_09B();
    virtual void Unk_09C();
    virtual void Unk_09D();
    virtual void Unk_09E();
    virtual void Unk_09F();
    virtual void Unk_0A0();
    virtual void Unk_0A1();
    virtual void Unk_0A2();
    virtual void Unk_0A3();
    virtual void Unk_0A4();
    virtual void Unk_0A5();
    virtual void Unk_0A6();
    virtual void Unk_0A7();
    virtual void Unk_0A8();
    virtual void Unk_0A9();
    virtual void Unk_0AA();
    virtual void Unk_0AB();
    virtual void Unk_0AC();
    virtual void Unk_0AD();
    virtual void Unk_0AE();
    virtual void Unk_0AF();
    virtual void Unk_0B0();
    virtual void Unk_0B1();
    virtual void Unk_0B2();
    virtual void Unk_0B3();
    virtual void Unk_0B4();
    virtual void Unk_0B5();
    virtual void Unk_0B6();
    virtual void Unk_0B7();
    virtual void Unk_0B8();
    virtual void Unk_0B9();
    virtual void Unk_0BA();
    virtual void Unk_0BB();
    virtual void Unk_0BC();
    virtual void Unk_0BD();
    virtual void Unk_0BE();
    virtual void Unk_0BF();
    virtual void Unk_0C0();
    virtual void Unk_0C1();
    virtual void Unk_0C2();
    virtual void Unk_0C3();
    virtual void Unk_0C4();
    virtual void Unk_0C5();
    virtual void Unk_0C6();
    virtual void Unk_0C7();
    virtual void Unk_0C8();
    virtual void Unk_0C9();
    virtual void Unk_0CA();
    virtual void Unk_0CB();
    virtual void Unk_0CC();
    virtual void Unk_0CD();
    virtual void Unk_0CE();
    virtual void Unk_0CF();
    virtual void Unk_0D0();
    virtual void Unk_0D1();
    virtual void Unk_0D2();
    virtual void Unk_0D3();
    virtual void Unk_0D4();
    virtual void Unk_0D5();
    virtual void Unk_0D6();
    virtual void Unk_0D7();
    virtual void Unk_0D8();
    virtual void Unk_0D9();
    virtual void Unk_0DA();
    virtual void Unk_0DB();
    virtual void Unk_0DC();
    virtual void Unk_0DD();
    virtual void Unk_0DE();
    virtual void Unk_0DF();
    virtual void Unk_0E0();
    virtual void Unk_0E1();
    virtual void Unk_0E2(bool abValue);
    virtual void InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apFurniture);
    virtual void Unk_0E4();
    virtual void Unk_0E5();
    virtual void Unk_0E6();
    virtual void Unk_0E7();
    virtual void Unk_0E8();
    virtual void Unk_0E9();
    virtual void Unk_0EA();
    virtual void Unk_0EB();
    virtual void Unk_0EC();
    virtual void Unk_0ED();
    virtual void Unk_0EE();
    virtual void Unk_0EF();
    virtual void Unk_0F0();
    virtual void Unk_0F1();
    virtual void Unk_0F2();
    virtual void Unk_0F3();
    virtual void Unk_0F4();
    virtual void Unk_0F5();
    virtual void Unk_0F6();
    virtual void Unk_0F7();
    virtual void Unk_0F8();
    virtual void Unk_0F9();
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreated, bool abAllowFromFurniture);

    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    void StopSprinting();

    uint8_t pad30[0x2D0];
    AIProcess* pCurrentProcess;
};

class PlayerCharacter : public Actor
{
public:
    virtual void InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apFurniture);

    uint8_t pad308[0x748];
    int iVampireFeedDetection;
    uint8_t padA54[0x3AA];
    uint8_t ucPlayerFlags;
};

class PlayerCamera
{
public:
    void StartTempForced3rdPerson();
};

// The player camera singleton.
extern PlayerCamera* DAT_1458ceb28;

class PlayerControls
{
public:
    uint8_t pad00[0x88];
    bool bControlsEnabled;
    uint8_t pad89[0x1C8];
    // Set while the player runs a vampire feed; blocks starting another one.
    bool bVampireFeeding;
};

// The player controls singleton.
extern PlayerControls* DAT_1459da218;

// Starts a vampire feed on apTarget: the player gets a feed package aimed at the target and takes over the
// target's furniture slot, the target gets a find package, and the camera switches to third person.
// src: PC_PDB_2019 0x140e99ed0
void PlayerCharacter::InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apFurniture)
{
    if (!DAT_1459da218->bVampireFeeding)
    {
        BSPointerHandle<TESObjectREFR> ahTarget(apTarget);
        iVampireFeedDetection = 0;
        QMovementControllerNPC()->SetAIDriven();
        StopSprinting();
        DAT_1459da218->bControlsEnabled = false;
        ucPlayerFlags |= 2;
        pCurrentProcess->SetRunOncePackage(nullptr, this);
        pCurrentProcess->ClearActionHeadTrackTarget(this, false);
        TESPackage* pFeedPackage = TESPackage::CreatePackage(PTYPE_VAMPIRE_FEED);
        pFeedPackage->uiPackFlags |= 6;
        PackageLocation loc;
        loc.SetLocType(PACK_LOC_NEAR_REFERENCE);
        loc.SetLocReference(this);
        pFeedPackage->SetPackageLocation(&loc);
        PackageTarget newPTarget;
        pFeedPackage->SetPackageTarget(&newPTarget);
        pFeedPackage->eProcedureType = 0x1B;
        pFeedPackage->GetPackageTarget()->SetTargType(PACK_TARG_SPECIFIC_REFERENCE);
        pFeedPackage->GetPackageTarget()->SetTargReference(ahTarget);
        pFeedPackage->GetPackageTarget()->SetTargValue(0);
        pCurrentProcess->ComputeLastTimeProcessed();
        Unk_0E2(true);
        pCurrentProcess->SetFurniture(*this, RefHandleManager::GetHandle(apFurniture));
        uint32_t uiMarkerID = FUN_140e75310(apTarget->pCurrentProcess);
        pCurrentProcess->SetFurnitureMarkerID(uiMarkerID);
        const NiPoint3& kEntryPosition = FUN_140e75620(apTarget->pCurrentProcess);
        pCurrentProcess->SetFurnitureEntryPosition(kEntryPosition);
        float fEntryAngle = apTarget->pCurrentProcess->GetFurnitureEntryAngle();
        pCurrentProcess->SetFurnitureEntryAngle(fEntryAngle);
        uint32_t uiIndex = apTarget->pCurrentProcess->GetFurnitureIndex();
        FUN_140e75770(pCurrentProcess, uiIndex);
        PutCreatedPackage(pFeedPackage, false, true, false);
        TESPackage* pFindPackage = TESPackage::CreatePackage(PTYPE_FIND);
        pFindPackage->uiPackFlags |= 4;
        pFindPackage->CalculateProcedureType(nullptr);
        apTarget->PutCreatedPackage(pFindPackage, true, true, false);
        DAT_1458ceb28->StartTempForced3rdPerson();
        DAT_1459da218->bVampireFeeding = true;
    }
}
}   // namespace f4m_140e99ed0
