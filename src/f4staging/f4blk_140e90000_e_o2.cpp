// src/f4staging/f4blk_140e90000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e9e490
namespace f4m_140e9e490 {
extern void* DAT_1458e2a30;
void FUN_140ea2710(void*);
void FUN_140ea3060(void*, int, int);
void FUN_140fe23e0(void*);

void FUN_140e9e490(void* apArg1)
{
    FUN_140fe23e0(DAT_1458e2a30);
    FUN_140ea3060(apArg1, 0, 0);
    FUN_140ea2710(apArg1);
}
}   // namespace f4m_140e9e490

// @f4 0x140e9e4d0
namespace f4m_140e9e4d0 {
// src: Reasoned layout for subobjects outside the fields used here.
#pragma pack(push, 1)
template <size_t Size>
struct UnmappedLayout {
    UnmappedLayout<Size / 2> first;
    UnmappedLayout<Size - Size / 2> second;
};

template <>
struct UnmappedLayout<1> {
    unsigned char opaque;
};
#pragma pack(pop)

// src: PC_PDB_2019 camera and audio declarations.
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct NiMatrix3 {
    float entry[3][4];

    NiPoint3 GetRow(unsigned int row) const
    {
        return NiPoint3(entry[row][0], entry[row][1], entry[row][2]);
    }
};

class NiCamera {
public:
    UnmappedLayout<0x70> objectAndLocalTransform;
    NiMatrix3 worldRotate;
};

class SceneGraph {
public:
    UnmappedLayout<0x140> sceneRoot;
    NiCamera* camera;
};

class BGSCameraShot {
public:
    bool IsInitialized() const;
};

class VATS {
public:
    BGSCameraShot* GetCurrentCamera() const;
};

class PlayerCamera {
public:
    bool IsInVATSState() const;
    void UpdateCamera();
    bool GetCameraPosition(NiPoint3& position, bool includeOffset);
};

class BSAudioManager {
public:
    void PositionListener(const NiPoint3& position);
    void OrientListener(const NiPoint3& forward, const NiPoint3& up);
};

BSAudioManager* FUN_141ac9a70();
extern VATS* DAT_1458e2a30;
extern PlayerCamera* DAT_1458ceb28;
extern SceneGraph* DAT_145aa4358;
extern float DAT_145b5b6d0;

class PlayerRegionState {
public:
    UnmappedLayout<0x58> regionData;
    float accurateOcclusionThreshold;  // src: Reasoned from the threshold setter.
};

extern PlayerRegionState* DAT_1458d3300;

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 allocation declarations.
class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence) throw();

public:
    void Deallocate(void* block, bool aligned) throw();

    static MemoryManager& GetSingleton() throw()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980;
    }
};

// src: PC_PDB_2019 visibility declarations.
namespace BSPrecomputedVisibility {
class CellVisibilityData {
public:
    long refCount;

    ~CellVisibilityData() throw();
    bool CheckPointInTome(const NiPoint3& position) const throw();

    void DecRef() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
        {
            this->~CellVisibilityData();
            MemoryManager::GetSingleton().Deallocate(this, false);
        }
    }
};

class MultiCellVisibilityData {
public:
    void Update(bool force);
    void TrySwapTomes();
    bool IsCellVisibilityActive(unsigned int cellID) const;
};
}

void FUN_1427b0310(float threshold);
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;

// src: PC_PDB_2019 GetPrecomputedVisibilityData parameter.
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        if (ptr)
            ptr->DecRef();
    }
    operator bool() const { return ptr != 0; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class TESObjectCELL;

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& position) const;
};

// src: Modding community cell layout and PC_PDB_2019 visibility declaration.
class TESObjectCELL {
public:
    enum { kInterior = 1 };

    UnmappedLayout<0x14> formHeader;
    unsigned int formID;
    UnmappedLayout<0x28> formData;
    unsigned short cellFlags;
    UnmappedLayout<0x86> cellData;
    TESWorldSpace* worldSpace;
    UnmappedLayout<0x1c> exteriorData;
    unsigned short visibilityDataCount;  // src: Reasoned from the visibility data guard.

    void GetPrecomputedVisibilityData(BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData>& result) throw();
};

// src: Modding community handle reference count and deletion slot.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

// src: PC_PDB_2019 GetMount parameter.
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

// src: Modding community reference layout and PC_PDB_2019 GetMount declaration.
class TESObjectREFR {
public:
    UnmappedLayout<0x20> form;
    BSHandleRefObject handleRefObject;
    UnmappedLayout<0x88> referenceData;
    TESObjectCELL* parentCell;

    void DecRefCount() throw() { handleRefObject.DecRefCount(); }
};

class Actor : public TESObjectREFR {
public:
    bool GetMount(NiPointer<Actor>& mount) const throw();
};

class PlayerCharacter : public Actor {
public:
    enum { kDisablePrecomputedVisibility = 0x10 };  // src: Reasoned from the visibility data guard.

    UnmappedLayout<0xba4 - 0xc0> actorAndPlayerData;
    float fPivotToFaceCamera;  // src: PC_PDB_2019 PlayerCharacter layout.
    UnmappedLayout<0xe00 - 0xba8> playerData;
    unsigned char playerFlags;  // src: Reasoned from the visibility data guard.

    void UpdateCamera();
};

// src: PC_PDB_2019 preculling declarations.
namespace BSPreCulledObjects {
bool QEnabled();
void SetTempDisabled(bool disabled, bool immediate);
}

bool FUN_142809e60();

// src: PC_PDB_2019 0x140e9e4d0
void PlayerCharacter::UpdateCamera()
{
    if (DAT_1458ceb28->IsInVATSState())
    {
        BGSCameraShot* shot = DAT_1458e2a30->GetCurrentCamera();
        if (!shot || !shot->IsInitialized())
            return;
    }

    const float pivotTime = fPivotToFaceCamera - DAT_145b5b6d0;
    fPivotToFaceCamera = pivotTime > 0.0f ? pivotTime : 0.0f;

    NiCamera* camera = DAT_145aa4358->camera;
    DAT_1458ceb28->UpdateCamera();

    NiPoint3 cameraPos;
    DAT_1458ceb28->GetCameraPosition(cameraPos, true);
    FUN_141ac9a70()->PositionListener(cameraPos);

    FUN_141ac9a70()->OrientListener(camera->worldRotate.GetRow(0), camera->worldRotate.GetRow(1));
    FUN_1427b0310(DAT_1458d3300->accurateOcclusionThreshold);

    TESObjectCELL* cell = parentCell;
    if (!cell)
        return;
    if (!(cell->cellFlags & TESObjectCELL::kInterior))
        cell = cell->worldSpace->GetCellFromWorldCoord(cameraPos);
    if (!cell || !FUN_142809e60())
        return;

    const bool wasEnabled = BSPreCulledObjects::QEnabled();
    bool enabled;
    if (cell->visibilityDataCount && !(playerFlags & kDisablePrecomputedVisibility))
    {
        BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData> spvis;
        cell->GetPrecomputedVisibilityData(spvis);
        if (spvis && spvis->CheckPointInTome(cameraPos))
        {
            NiPointer<Actor> spmount;
            enabled = !GetMount(spmount);
        }
        else
        {
            enabled = false;
        }
    }
    else
    {
        enabled = false;
    }

    if (enabled != wasEnabled)
    {
        if (enabled)
        {
            DAT_1458d0aa8->Update(false);
            DAT_1458d0aa8->TrySwapTomes();
            enabled = DAT_1458d0aa8->IsCellVisibilityActive(cell->formID);
        }
        BSPreCulledObjects::SetTempDisabled(!enabled, true);
    }
}
}   // namespace f4m_140e9e4d0

// @f4 0x140e9e910
namespace f4m_140e9e910 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x = other.x + x;
        y = other.y + y;
        z = other.z + z;
        return *this;
    }
};

class NiPoint2 {
public:
    float x, y;
};

class BGSEquipIndex {
    unsigned int index;
};
class AimModel {
public:
    void ApplyAimAdjust(NiPoint2& adjustment);
};

class BSFixedString;
struct IMovementInterface {
    virtual ~IMovementInterface();
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface*) = 0;
    virtual const IMovementInterface* GetInterfaceConst(const BSFixedString&) const = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
};

class MovementControllerNPC : public IMovementControllerRegisterInterface {};

class IMovementMotionDrivenControl : public IMovementInterface {
public:
    virtual void SetAnimationDriven() = 0;
    virtual void SetMotionDriven() = 0;
    virtual void ResetMotionDrivenControls() = 0;
    virtual bool IsMotionDriven() const = 0;
    virtual bool IsAnimationRotationDriven() const = 0;
    virtual bool AllowsPitchAdjustment() const = 0;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

enum SIT_SLEEP_STATE { kNormal };

class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return dispatch->doGetSitSleepState(this); }

private:
    struct Dispatch {
        const void* precedingEntries[36];
        SIT_SLEEP_STATE (*doGetSitSleepState)(const ActorState*);
    };
    const Dispatch* dispatch;
};

extern "C" const BGSEquipIndex DAT_1458e2998;
extern "C" const NiPoint2 DAT_145c08fd8;
extern "C" BSFixedString DAT_1465946b8;

class Actor {
public:
    AimModel* GetAimModel(BGSEquipIndex) const;
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

protected:
    virtual void ModifyMovementData(float, NiPoint3&, NiPoint3&);

    char beforeActorState[0x128 - sizeof(void*)];
    ActorState actorState;
    char actorFields[0x490 - 0x130];
};

class PlayerCharacter : public Actor {
public:
    NiPoint3 UpdateMagnetism(const NiPoint3& translation, const NiPoint3& rotation);
    virtual void ModifyMovementData(float, NiPoint3&, NiPoint3&);

private:
    enum { kRestPitchLock = 0x80, kPitchLock = 1, kSecondaryPitchLock = 2 };
    char playerFields[0xdfd - sizeof(Actor)];
    uint8_t restFlags;
    uint8_t movementFlags;
};

// src: PC_PDB_2019 0x140e9e910
void PlayerCharacter::ModifyMovementData(float deltaTime, NiPoint3& translation, NiPoint3& rotation)
{
    if ((movementFlags & kPitchLock) || (restFlags & kRestPitchLock) || (movementFlags & kSecondaryPitchLock)) {
        rotation.x = 0.0f;
    } else {
        if (actorState.GetSitSleepState() == kNormal)
            rotation += UpdateMagnetism(translation, rotation);

        if (AimModel* model = GetAimModel(DAT_1458e2998)) {
            NiPoint2 adjustment = DAT_145c08fd8;
            model->ApplyAimAdjust(adjustment);
            rotation.x = adjustment.y + rotation.x;
            rotation.z = adjustment.x + rotation.z;
        }

        IMovementMotionDrivenControl* control = static_cast<IMovementMotionDrivenControl*>(
            QMovementControllerNPC()->GetInterface(DAT_1465946b8));
        if (control && control->IsAnimationRotationDriven() && !control->AllowsPitchAdjustment())
            rotation.x = 0.0f;
    }
    Actor::ModifyMovementData(deltaTime, translation, rotation);
}
}   // namespace f4m_140e9e910

// @f4 0x140e9eb70
namespace f4m_140e9eb70 {
struct Node_140e9eb70 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t unk1a;
    uint8_t unk1b;
    uint8_t unk1c;
    uint8_t unk1d;
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t unk20[0x60];
    Node_140e9eb70* unk80;
};

extern uint8_t* DAT_145aa4388;
extern uint8_t* DAT_145a69a68;
extern uint8_t* DAT_1458cec18;
extern uint8_t DAT_145a69a70;

Node_140e9eb70* FUN_140152c90(int id);
void FUN_140da6200(void* a, Node_140e9eb70* node, int zero);
void* FUN_140c3e6e0(void* a, void* b);
void FUN_140eebef0(void* a, uint8_t* b);

void FUN_140e9eb70(void* self, int id, uint32_t depth)
{
    Node_140e9eb70* node = FUN_140152c90(id);
    if (!node || node->unk1a != 0x5f)
        return;

    for (uint32_t i = 0; node && i < depth; ++i)
        node = node->unk80;

    if (!node)
        return;

    FUN_140da6200(self, node, 0);

    uint8_t remaining = (uint8_t)(DAT_145aa4388[0xcf1] - 1);
    ((uint8_t*)self)[0xcf1] = remaining;

    uint8_t* cache = DAT_145a69a68;
    if (!cache) {
        cache = (uint8_t*)FUN_140c3e6e0(&DAT_145a69a70, DAT_1458cec18 + 0x10);
        DAT_145a69a68 = cache;
    }
    FUN_140eebef0(cache + 0x10, &remaining);
}
}   // namespace f4m_140e9eb70

// @f4 0x140e9ec40
namespace f4m_140e9ec40 {
extern float DAT_14372d7d8; // the minimum value

void    FUN_140e10bc0(void* player);
int32_t FUN_140e44ad0(void* state);

// src: RTTI
class PlayerCharacter
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void Unk214();
    virtual void Unk215();
    virtual void Unk216();
    virtual void Unk217();
    virtual void Unk218();
    virtual void Unk219();
    virtual void Unk220();
    virtual void Unk221();
    virtual void Unk222();
    virtual void Unk223();
    virtual void Unk224();
    virtual void Unk225();
    virtual void Unk226();
    virtual void Unk227();
    virtual void Unk228();
    virtual void Unk229();
    virtual void Unk230();
    virtual void Unk231();
    virtual void Unk232();
    virtual void Unk233();
    virtual void Unk234();
    virtual void Unk235();
    virtual void Unk236();
    virtual void Unk237();
    virtual void Unk238();
    virtual void Unk239();
    virtual void Unk240();
    virtual void Unk241();
    virtual void Unk242();
    virtual void Unk243();
    virtual void Unk244();
    virtual void Unk245();
    virtual void Unk246();
    virtual void Unk247();
    virtual void Unk248();
    virtual void Unk249();
    virtual void Unk250();
    virtual void  FUN_140e9ec40();      // slot 251
    virtual void  SetValue(float value); // slot 252
    virtual float GetValue();            // slot 253

    uint8_t unk008[0x2F8];
    void*   state; // 0x300
};

// Virtual slot 251: refreshes, then (when the state allows) clamps the value to the minimum.
void PlayerCharacter::FUN_140e9ec40()
{
    FUN_140e10bc0(this);
    if (FUN_140e44ad0(state) == 0)
    {
        float value = GetValue();
        if (!(value >= DAT_14372d7d8))
            value = DAT_14372d7d8;
        SetValue(value);
    }
}
}   // namespace f4m_140e9ec40
