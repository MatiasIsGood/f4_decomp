// src/f4staging/f4blk_140e70000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x140e7a360
namespace f4m_140e7a360 {
// src: PC_PDB_2019 0x140e7a360  AIProcess::LoadCharController (Game/AI/AIProcess_MiddleHigh.cpp)

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
};
class CCVec4 {  // src: reasoned (stand-in for hkVector4f)
public:
    __m128 m_quad;
    CCVec4() {}
    CCVec4(const NiPoint3& p) { m_quad.m128_f32[0] = p.x; m_quad.m128_f32[1] = p.y; m_quad.m128_f32[2] = p.z; m_quad.m128_f32[3] = 0.0f; }
    CCVec4(const NiPoint3& p, float scale_) {
        const float scale = scale_;
        m_quad.m128_f32[0] = scale * p.x;
        m_quad.m128_f32[1] = scale * p.y;
        m_quad.m128_f32[2] = p.z * scale;
        m_quad.m128_f32[3] = 0.0f;
    }
};

class hknpCharacterState {
public:
    enum hknpCharacterStateType { };
};

class bhkCharacterController {
public:
    virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
    virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7();
    virtual void VSlot8(); virtual void VSlot9(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual void VSlot36(); virtual void VSlot37(); virtual void VSlot38(); virtual void VSlot39();
    virtual void VSlot40(); virtual void VSlot41(); virtual void VSlot42(); virtual void VSlot43();
    virtual void VSlot44(); virtual void VSlot45(); virtual void VSlot46(); virtual void VSlot47();
    virtual void VSlot48(); virtual void VSlot49(); virtual void VSlot50(); virtual void VSlot51();
    virtual void VSlot52(); virtual void VSlot53(); virtual void VSlot54(); virtual void VSlot55();
    virtual void VSlot56(); virtual void VSlot57();
    virtual void SetLinearVelocityImpl(const CCVec4& v);   // slot 58 (+0x1d0)  // src: reasoned

    void SetTrueState(hknpCharacterState::hknpCharacterStateType s);
    void SetPosition(const NiPoint3& p);
    void SetBumperEnabled(bool b);

    char pad008[0x160 - 8];
    char unk160[0x10];      // +0x160
    char pad170[0x10];
    char unk180[0x10];      // +0x180
    char pad190[0x1e0 - 0x190];
    CCVec4 unk1e0;      // +0x1e0
    char pad1f0[0x250 - 0x1f0];
    char unk250[0xc];       // +0x250
    char pad25c[0x300 - 0x25c];
    uint32_t flags;         // +0x300
    uint32_t wantState;     // +0x304
    char pad308[0x324 - 0x308];
    float f324;
    float f328;
    float f32c;
    float f330;
    float f334;
    float f338;
    float f33c;
};

class MiddleHighProcessData {
public:
    char pad[0x3e0];
    bhkCharacterController* pCharController;   // +0x3e0
};

class ActorStateSub {
public:
    virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
    virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7();
    virtual void VSlot8(); virtual void VSlot9(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual int GetKnockState();   // slot 36 (+0x120)  // src: reasoned
};

class Actor {
public:
    virtual void VSlot0();
    void SetChaseBip(bool b);
    char pad008[0x128 - 8];
    ActorStateSub state;    // +0x128
};

class Actor_V {   // vtable view of Actor for slot 90 (+0x2d0)
public:
    virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
    virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7();
    virtual void VSlot8(); virtual void VSlot9(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual void VSlot36(); virtual void VSlot37(); virtual void VSlot38(); virtual void VSlot39();
    virtual void VSlot40(); virtual void VSlot41(); virtual void VSlot42(); virtual void VSlot43();
    virtual void VSlot44(); virtual void VSlot45(); virtual void VSlot46(); virtual void VSlot47();
    virtual void VSlot48(); virtual void VSlot49(); virtual void VSlot50(); virtual void VSlot51();
    virtual void VSlot52(); virtual void VSlot53(); virtual void VSlot54(); virtual void VSlot55();
    virtual void VSlot56(); virtual void VSlot57(); virtual void VSlot58(); virtual void VSlot59();
    virtual void VSlot60(); virtual void VSlot61(); virtual void VSlot62(); virtual void VSlot63();
    virtual void VSlot64(); virtual void VSlot65(); virtual void VSlot66(); virtual void VSlot67();
    virtual void VSlot68(); virtual void VSlot69(); virtual void VSlot70(); virtual void VSlot71();
    virtual void VSlot72(); virtual void VSlot73(); virtual void VSlot74(); virtual void VSlot75();
    virtual void VSlot76(); virtual void VSlot77(); virtual void VSlot78(); virtual void VSlot79();
    virtual void VSlot80(); virtual void VSlot81(); virtual void VSlot82(); virtual void VSlot83();
    virtual void VSlot84(); virtual void VSlot85(); virtual void VSlot86(); virtual void VSlot87();
    virtual void VSlot88(); virtual void VSlot89();
    virtual bool IsInAir();   // slot 90 (+0x2d0)  // src: reasoned
};

class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apBuffer, unsigned int auiSize, unsigned int auiElemSize);
    char pad[40];
};

class BGSLoadFormData {
public:
    Actor* GetActor();
    char pad[40];
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};

class AIProcess {
public:
    void LoadCharController(BGSLoadFormBuffer* apLoadGameBuffer);
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

extern const float DAT_145ac7990;        // fBS2HkScaleSC
extern const CCVec4 DAT_143828470;
extern const __m128 DAT_142c66a90;

void AIProcess::LoadCharController(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor* pActor = apLoadGameBuffer->GetActor();
    if (pMiddleHigh) {
        bhkCharacterController* pController = pMiddleHigh->pCharController;
        if (pController) {
            unsigned char cstate = 0;
            apLoadGameBuffer->LoadDataEndian(&cstate, 1, 1);
            pController->SetTrueState((hknpCharacterState::hknpCharacterStateType)cstate);

            unsigned char cwantState = 0;
            apLoadGameBuffer->LoadDataEndian(&cwantState, 1, 1);
            pController->wantState = cwantState;

            uint32_t iflags = 0;
            apLoadGameBuffer->LoadDataEndian(&iflags, 4, 4);
            pController->flags &= 0x40000000;
            pController->flags |= iflags;
            if (iflags & 0x800) {
                NiPoint3 pos;
                apLoadGameBuffer->LoadDataEndian(&pos, 12, 4);
                pController->SetPosition(pos);
            }

            if (pActor && pActor->state.GetKnockState() == 0)
                pActor->SetChaseBip(false);

            apLoadGameBuffer->LoadDataEndian(pController->unk160, 16, 4);
            apLoadGameBuffer->LoadDataEndian(pController->unk180, 16, 4);
            apLoadGameBuffer->LoadDataEndian(pController->unk250, 12, 4);

            NiPoint3 linearVelocity;
            apLoadGameBuffer->LoadDataEndian(&linearVelocity, 12, 4);
            pController->SetLinearVelocityImpl(CCVec4(linearVelocity, DAT_145ac7990));

            float ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            if (pActor) {
                pController->f324 = ftemp;
                apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
                pController->f328 = ftemp;
            } else {
                pController->f330 = ftemp;
            }
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->f32c = ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->f334 = ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->f33c = ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->f338 = ftemp;

            bool btemp;
            apLoadGameBuffer->LoadDataEndian(&btemp, 1, 1);
            pController->SetBumperEnabled(btemp);

            if (pActor) {
                int knock = pActor->state.GetKnockState();
                if (knock == 3 || knock == 7) {
                    pController->SetTrueState((hknpCharacterState::hknpCharacterStateType)(((Actor_V*)pActor)->IsInAir() ? 6 : 0));
                    pController->SetLinearVelocityImpl(DAT_143828470);
                    pController->unk1e0.m_quad = DAT_142c66a90;
                }
            }
        }
    }
}
}   // namespace f4m_140e7a360

// @f4 0x140e7a7b0
namespace f4m_140e7a7b0 {
void FUN_140e85020(void* object, void* argument);

void FUN_140e7a7b0(void* unused, void* object, void* argument)
{
    if (object != NULL)
    {
        FUN_140e85020(object, argument);
    }
}
}   // namespace f4m_140e7a7b0

// @f4 0x140e7a7d0
namespace f4m_140e7a7d0 {
unsigned __int64 FUN_140e7cdf0(unsigned __int64, unsigned int);
unsigned __int64 FUN_140e7ce80(unsigned __int64, unsigned int);
unsigned char FUN_140e87780(unsigned __int64, unsigned int);

unsigned char FUN_140e7a7d0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned char auiArg2, unsigned int auiArg3)
{
	unsigned __int64 v0;
	if ((unsigned char)auiArg2)
	{
	unsigned __int64 r0 = FUN_140e7cdf0(auiArg0, (unsigned int)auiArg3);
	v0 = r0;
	}
	else
	{
	unsigned __int64 r1 = FUN_140e7ce80(auiArg0, (unsigned int)auiArg3);
	v0 = r1;
	}
	unsigned __int64 v1;
	v1 = v0;
	if ((unsigned char)v0)
	{
	unsigned char r2 = FUN_140e87780(auiArg1, (unsigned char)((unsigned char)auiArg2));
	if ((unsigned char)r2)
	{
	return 1;
	}
	v1 = r2;
	}
	return 0;
}
}   // namespace f4m_140e7a7d0

// @f4 0x140e7a830
namespace f4m_140e7a830 {
extern "C" void FUN_140e87780(void* self, uint8_t flag);

struct FUN_140e7a830_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" void FUN_140e7a830(FUN_140e7a830_Struct* self, void* param_rdx)
{
    uint8_t* ptr = self->unk08;
    uint32_t flag;
    if (ptr != nullptr && ptr[0x498] <= 0) {
        flag = 0;
    } else {
        flag = 1;
    }
    FUN_140e87780(param_rdx, (uint8_t)flag);
}
}   // namespace f4m_140e7a830

// @f4 0x140e7a870
namespace f4m_140e7a870 {
struct FUN_140e7a870_State
{
    uint8_t unk000[0x498];
    uint8_t mode;  // 0x498
    uint8_t unk499;
    uint8_t ready; // 0x49a
};

// Reasoned: resets the state to mode 2.
struct FUN_140e7a870_Owner
{
    void FUN_140e7a870();

    uint64_t             unk00;
    FUN_140e7a870_State* state; // 0x08
};

void FUN_140e7a870_Owner::FUN_140e7a870()
{
    if (state)
    {
        state->ready = 0;
        state->mode = 2;
    }
}
}   // namespace f4m_140e7a870

// @f4 0x140e7a8a0
namespace f4m_140e7a8a0 {
struct FUN_140e7a8a0_State
{
    uint8_t unk000[0x498];
    uint8_t mode; // 0x498
};

// Reasoned: whether there is no state (0x08) or its mode is nonzero.
struct FUN_140e7a8a0_Owner
{
    bool FUN_140e7a8a0() const;

    uint64_t             unk00;
    FUN_140e7a8a0_State* state; // 0x08
};

bool FUN_140e7a8a0_Owner::FUN_140e7a8a0() const
{
    if (!state || state->mode > 0)
        return true;
    return false;
}
}   // namespace f4m_140e7a8a0

// @f4 0x140e7a8c0
namespace f4m_140e7a8c0 {
struct TargetData
{
    uint8_t unk00[0x498];
    uint8_t flag;
};

struct TargetStruct
{
    uint8_t unk00[0x8];
    TargetData* data;
};

extern "C" bool FUN_140e7a8c0(TargetStruct* self)
{
    if (self->data != nullptr)
    {
        if (self->data->flag & 1)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140e7a8c0

// @f4 0x140e7a8e0
namespace f4m_140e7a8e0 {
struct ContainerStruct
{
    uint8_t unk00[8];
    void* unk08;
};

struct DataStruct
{
    uint8_t unk00[0x498];
    uint8_t unk498;
};

extern "C" uint8_t FUN_140e7a8e0(ContainerStruct* self)
{
    void* data_ptr = self->unk08;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk498;
    }

    return 1;
}
}   // namespace f4m_140e7a8e0

// @f4 0x140e7a900
namespace f4m_140e7a900 {
// src: PC_PDB_2019 0x140e7a900

class Actor;
class TESPackage;
class AIProcess;

// The two interrupt slots of a package's interrupt data list.
enum PACK_INTERRUPT_SLOT {
    kInterruptSlot_Reference = 4
};

// A typed reference handle: the raw number handed out by the handle manager.
struct BSPointerHandle {
    unsigned int iBits;
};

class BGSPackageDataList {
};

struct BGSPackageData {
    unsigned char m_pad00[8];
    BGSPackageDataList m_interruptData;
};

struct PACKAGE_DATA {
    unsigned char m_pad00[4];
    unsigned char cPackType;
};

class TESPackage {
public:
    unsigned char m_pad00[0x20];
    PACKAGE_DATA PackData;
};

class AIProcess {
public:
    unsigned char m_pad00[0x28];
    BGSPackageData* m_packageData;

    void InitiateCombatInterruptOverridePackage_MiddleHigh(Actor& arActor, TESPackage& arPackage,
                                                           TESObjectREFR* apTarget);
};

class Actor {
public:
    unsigned char m_pad00[0x300];
    AIProcess* pCurrentProcess;
    unsigned char m_pad308[0x134];
    unsigned int uiFlags;
};

extern "C" unsigned int FUN_140718fa0(TESPackage* a_package);
extern "C" void FUN_140718fb0(TESPackage* a_package, int a_type);
extern "C" void FUN_140d892e0(Actor* a_actor, bool a_end);
extern "C" void FUN_14071dfa0(TESPackage* a_package, Actor* a_actor);
extern "C" void FUN_140e438f0(AIProcess* a_this, Actor* a_actor, TESPackage* a_package);
extern "C" void FUN_140e2a5f0(AIProcess* a_this, TESPackage* a_package, Actor* a_actor);
extern "C" void FUN_14000a8a0(BSPointerHandle* a_handle, TESObjectREFR* a_refr);
extern "C" void FUN_1406a7740(BGSPackageDataList* a_list, unsigned int a_target,
                             unsigned int a_location, BSPointerHandle* a_handle);

extern unsigned int DAT_1438cce04;

// AIProcess::InitiateCombatInterruptOverridePackage_MiddleHigh  // src: PC_PDB_2019 0x140e7a900
void AIProcess::InitiateCombatInterruptOverridePackage_MiddleHigh(Actor& arActor, TESPackage& arPackage,
                                                                 TESObjectREFR* apTarget)
{
    if (FUN_140718fa0(&arPackage) != kInterruptSlot_Reference)
        FUN_140718fb0(&arPackage, kInterruptSlot_Reference);
    arActor.uiFlags &= ~1u;
    FUN_140d892e0(&arActor, false);

    if (FUN_140718fa0(&arPackage) != kInterruptSlot_Reference)
        FUN_140718fb0(&arPackage, kInterruptSlot_Reference);
    arActor.uiFlags &= ~1u;
    FUN_140d892e0(&arActor, false);

    AIProcess* pCurrentProcess = arActor.pCurrentProcess;
    if (pCurrentProcess != nullptr)
    {
        FUN_14071dfa0(&arPackage, &arActor);
        FUN_140e438f0(this, &arActor, &arPackage);
        FUN_140e2a5f0(this, &arPackage, &arActor);
        if (arPackage.PackData.cPackType == 18)
        {
            BGSPackageData* pData = pCurrentProcess->m_packageData;
            if (pData != nullptr)
            {
                BSPointerHandle htarget;
                unsigned int iBits;
                if (apTarget != nullptr && (apTarget->m_uiRefCount & 0x3FF) == 0)
                    iBits = DAT_1438cce04;
                else
                {
                    FUN_14000a8a0(&htarget, apTarget);
                    iBits = htarget.iBits;
                }
                htarget.iBits = iBits;
                FUN_1406a7740(&pData->m_interruptData, kInterruptSlot_Reference,
                              kInterruptSlot_Reference, &htarget);
            }
        }
    }
}
}   // namespace f4m_140e7a900

// @f4 0x140e7aa10
namespace f4m_140e7aa10 {
class NiAVObject;
class bhkWorld;
class TESObjectCELL;
class MiddleHighProcessData;

enum COL_LAYER { COL_LAYER_30 = 30, COL_LAYER_33 = 33 };

class CFilter {
public:
    CFilter() : uiFilter(0) {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    COL_LAYER GetLayer() const { return static_cast<COL_LAYER>(uiFilter & 0x7f); }
    unsigned int uiFilter;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const throw();
};

struct hknpMotionPropertiesId {
    enum Preset { STATIC, DYNAMIC, KEYFRAMED };
};
enum BIPED_PART { BIPED_PART_20 = 20 };

class TaskQueueInterface {
public:
    void QueueHavokMotionChange(NiAVObject *__restrict ap3D, hknpMotionPropertiesId::Preset aeType, bool abForce) throw();
    void QueueHavokCollisionFilterChange(bhkNPCollisionObject *apColObj, unsigned int auiFilter) throw();
    void QueueHavokCollisionLayerGroupChange(NiAVObject *__restrict ap3D, COL_LAYER aeLayer, unsigned int aiGroup) throw();
    void QueueHavokAdd(NiAVObject *__restrict ap3D, bhkWorld *apWorld, unsigned int auiGroup, BIPED_PART aIgnorePart) throw();
};
extern TaskQueueInterface *DAT_145ac64f0;

class RagdollFurnitureModifier {
public:
    void SetRagdollInFurnitureForScene(NiAVObject &arObject, bool abInFurniture) throw();
};
extern RagdollFurnitureModifier *DAT_1459d6df8;

namespace RagdollSystemUtils {
struct SetPhysicsWorldFunctor {
    bhkWorld *pWorld;
    bool bAdd;
};
}

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager() throw();
    template <class F> void ForEachAnimationGraph(F &arFunctor) throw();
    long refCount;
};

struct ManagerPtr {
    BSAnimationGraphManager *ptr;
    ManagerPtr() : ptr(0) {}
    BSAnimationGraphManager *operator->() const { return ptr; }
    ~ManagerPtr() {
        BSAnimationGraphManager *object = ptr;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    }
};

class IAnimationGraphManagerHolder {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr &arManager) const;
    bool GetAnimationGraphManager(ManagerPtr &arManager) const throw() {
        bool bResult = GetAnimationGraphManagerImpl(arManager);
        return bResult;
    }
};

class TESObjectREFR;
class Actor;
extern NiAVObject *FUN_140405e50(TESObjectREFR const *self) throw();
extern bhkWorld *FUN_1403b49a0(TESObjectCELL const *self) throw();

class TESObjectREFR {
public:
    char pad00[0x1a];
    unsigned char formType;
    char pad1b[0x48 - 0x1b];
    IAnimationGraphManagerHolder animHolder;
    char pad50[0xb8 - 0x50];
    TESObjectCELL *parentCell;
};

class Actor : public TESObjectREFR {
public:
    char padc0[0x43c - 0xc0];
    unsigned int uiFlags43c;
    bool GetFlag(unsigned int bit) const { return ((uiFlags43c >> bit) & 1) != 0; }
    CFilter GetCollisionFilter() const throw();
};

static __forceinline Actor *AsActor(TESObjectREFR *p) { return p->formType == 0x41 ? static_cast<Actor *>(p) : 0; }

class MiddleHighProcessData {
public:
    char pad[0x3e0];
    bhkNPCollisionObject *pCharController;
};

class AIProcess {
public:
    void *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
    bool ShouldDisableCharController(const TESObjectREFR *apFurnitureRef, unsigned int aiFurnitureNum) const throw();
    void SetupCharacterControllerForSitSleep(Actor &arActor, TESObjectREFR *apFurniture, unsigned int aiFurnitureID);
};

// src: PC_PDB_2019 0x140e7aa10
void AIProcess::SetupCharacterControllerForSitSleep(Actor &arActor, TESObjectREFR *apFurniture, unsigned int aiFurnitureID) {
    if (pMiddleHigh) {
        Actor *pFurnitureActor = apFurniture ? AsActor(apFurniture) : 0;
        bool bActorFurniture = pFurnitureActor ? pFurnitureActor->GetFlag(1) : false;
        NiAVObject *p3D = FUN_140405e50(&arActor);
        if (bActorFurniture || ShouldDisableCharController(apFurniture, aiFurnitureID)) {
            bhkWorld *pWorld = arActor.parentCell ? FUN_1403b49a0(arActor.parentCell) : 0;
            unsigned int uiGroup = arActor.GetCollisionFilter().GetSystemGroup();
            if (bActorFurniture)
                uiGroup = AsActor(apFurniture)->GetCollisionFilter().GetSystemGroup();
            if (p3D)
                DAT_1459d6df8->SetRagdollInFurnitureForScene(*p3D, true);
            RagdollSystemUtils::SetPhysicsWorldFunctor setWorldFunc;
            setWorldFunc.pWorld = 0;
            setWorldFunc.bAdd = false;
            {
                ManagerPtr spManager;
                if (arActor.animHolder.GetAnimationGraphManager(spManager))
                    spManager->ForEachAnimationGraph(setWorldFunc);
            }
            DAT_145ac64f0->QueueHavokMotionChange(p3D, hknpMotionPropertiesId::KEYFRAMED, false);
            bhkNPCollisionObject *pColObj = pMiddleHigh ? pMiddleHigh->pCharController : 0;
            if (pColObj) {
                CFilter filter = pColObj->GetCollisionFilterInfo();
                if (filter.GetLayer() == COL_LAYER_30)
                    filter.uiFilter |= 0x8000;
                DAT_145ac64f0->QueueHavokCollisionFilterChange(pColObj, filter.uiFilter);
            }
            DAT_145ac64f0->QueueHavokCollisionLayerGroupChange(p3D, COL_LAYER_33, uiGroup);
            DAT_145ac64f0->QueueHavokAdd(p3D, pWorld, 0, BIPED_PART_20);
        }
    }
}
}   // namespace f4m_140e7aa10

// @f4 0x140e7ace0
namespace f4m_140e7ace0 {
struct ContainerStruct
{
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void* FUN_140e7ace0(ContainerStruct* self)
{
    void* data_ptr = self->unk08;

    if (data_ptr != nullptr)
    {
        return (void*)((uintptr_t)data_ptr + 0x280);
    }

    return nullptr;
}
}   // namespace f4m_140e7ace0

// @f4 0x140e7ad00
namespace f4m_140e7ad00 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x288.  src: reasoned name
struct Part {
    char unknown000[0x288];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* FUN_140e7ad00() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e7ad00() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_140e7ad00
