// src/f4staging/f4blk_140050000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "NiPointer.h"

// @f4 0x14005a250
namespace f4m_14005a250 {
// src: PC_PDB_2019 0x14005a250 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class InitActionI
{
public:
    InitActionI() : unk08(0) {}
    virtual ~InitActionI();

    uint64_t unk08;   // 08
};

struct hkRefPtr_BGSMotorAction_Action
{
    hkRefPtr_BGSMotorAction_Action() : unk00(0) {}

    uint64_t unk00;   // 00
};

class BSFixedString
{
public:
    BSFixedString(BSFixedString const&);
    ~BSFixedString();

    uint8_t data[0x8];
};

struct hkVector4f
{
    hkVector4f(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

namespace BGSMotorAction {
class FanMotor : public InitActionI
{
public:
    FanMotor(BSFixedString const&, hkVector4f const&, bool);

    hkRefPtr_BGSMotorAction_Action spAction;   // 10 hkRefPtr<BGSMotorAction::Action>
    BSFixedString Target;   // 18
    hkVector4f VelForce;   // 20 hkVector4f
    bool bOn;   // 30
};
}


BGSMotorAction::FanMotor::FanMotor(BSFixedString const& arTarget, hkVector4f const& arVelForce, bool abOn)
    : spAction(), Target(arTarget), VelForce(*(const __m128*)((const uint8_t*)&arVelForce + 0x0)), bOn(abOn)
{
}
}   // namespace f4m_14005a250

// @f4 0x14005aaa0
namespace f4m_14005aaa0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// BSFixedString::BSFixedString  // src: modding community (Buffout 4 PDB)
void FUN_141b41ca0(void* string);

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSFixedString {
    BSFixedString() { FUN_141b41ca0(this); }

    const char* data;
};

// An action run when an object is set up.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class InitActionI {
public:
    InitActionI() : owner(0) {}
    virtual ~InitActionI();

    void* owner;
};

// The default spin axis and speed.  src: reasoned (.rdata)
extern const __m128 DAT_142c4cb10;

namespace BGSMotorAction {
// Spins a fan part of an object.  src: RTTI (vtable name); layout src: reasoned
class FanMotor : public InitActionI {
public:
    FanMotor() : node(0), axis(DAT_142c4cb10), running(false)
    {
    }
    ~FanMotor();

    void* node;
    BSFixedString nodeName;
    __m128 axis;
    bool running;
};
}

// Allocates and constructs a new BGSMotorAction::FanMotor.  src: modding community (Buffout 4 PDB)
template <>
InitActionI* BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x40, 0, false);  // sizeof(BGSMotorAction::FanMotor)
    return memory ? new (memory) BGSMotorAction::FanMotor : 0;
}
}   // namespace f4m_14005aaa0

// @f4 0x14005acd0
namespace f4m_14005acd0 {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if (AtomicDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : iIndex(-1) {}
    NiPointer<NiAVObject> spBone;
    int iIndex;
};

class BSFlattenedBoneTree {
public:
    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arRef);
};

class hknpBSWorld;

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
};

hknpBSWorld* FUN_141d7f880(bhkNPCollisionObject* apCollisionObject);   // bhkNPCollisionObject::AccessWorld

class TESObjectREFR {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual NiAVObject* Get3D() const;   // slot 0x460/8
};

namespace BGSMotorAction {

class Action : public hkReferencedObject {
public:
    bool Detach(hknpBSWorld* apWorld);
};

class InitActionI {
public:
    virtual ~InitActionI();
    virtual unsigned int OnAttach(TESObjectREFR& arReference);
    virtual unsigned int OnDetach(TESObjectREFR& arReference);
    char pad08[0x8];
};

class FanMotor : public InitActionI {
public:
    virtual unsigned int OnDetach(TESObjectREFR& arReference);

    hkRefPtr<Action> spAction;   // 0x10
    BSFixedString Target;        // 0x18
};

// src: PC_PDB_2019 0x14005acd0
unsigned int FanMotor::OnDetach(TESObjectREFR& arReference)
{
    unsigned int uiresult = 5;
    if (spAction) {
        NiAVObject* p3D = arReference.Get3D();
        if (p3D) {
            BSFlattenedBoneRef refData;
            if (BSFlattenedBoneTree::GetBoneByName(p3D, Target, refData)) {
                bhkNPCollisionObject* pcollisionObject =
                    refData.spBone ? bhkNPCollisionObject::GetbhkNPCollisionObject(refData.spBone) : 0;
                if (pcollisionObject) {
                    hknpBSWorld* pworld = FUN_141d7f880(pcollisionObject);
                    if (pworld) {
                        spAction->Detach(pworld);
                        spAction = 0;
                        uiresult = 0;
                    }
                } else {
                    uiresult = 3;
                }
            } else {
                uiresult = 2;
            }
        } else {
            uiresult = 1;
        }
    }
    return uiresult;
}

}
}   // namespace f4m_14005acd0

// @f4 0x14005ae00
namespace f4m_14005ae00 {
class NiAVObject : public NiRefObject {};
class hknpBSWorld;
struct hknpBodyId {
    unsigned int value;
};
class BSFlattenedBoneRef {
public:
    NiPointer<NiAVObject> spBone;
    int index;
    BSFlattenedBoneRef() : index(-1) {}
};
class BSFlattenedBoneTree {
public:
    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arRef);
};
class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    hknpBodyId GetBodyId() const;
};
hknpBSWorld* FUN_141d7f880(bhkNPCollisionObject* apCollision);

class hknpAction : public hkReferencedObject {
public:
    void* m_world;
    hknpAction() : m_world(0) {}
};

class hknpUnaryAction : public hknpAction {
public:
    hknpBodyId m_bodyId;
    hknpUnaryAction(hknpBodyId aId) : m_bodyId(aId) {}
};

namespace BGSMotorAction {
class Action : public hknpUnaryAction {
public:
    Action(hknpBodyId aId, const hkVector4f& arVel)
        : hknpUnaryAction(aId), VelForce(arVel), bOn(false), bAttached(false) {}
    bool Attach(hknpBSWorld* apWorld);
    hkVector4f VelForce;
    bool bOn;
    bool bAttached;
};
class InitActionI {
public:
    virtual ~InitActionI();
    virtual unsigned int OnInit(TESObjectREFR& arReference) = 0;
    void* pOwner;
};
class FanMotor : public InitActionI {
public:
    virtual unsigned int OnInit(TESObjectREFR& arReference);
    hkRefPtr<Action> spAction;
    BSFixedString Target;
    hkVector4f VelForce;
    bool bOn;
};

// src: PC_PDB_2019 0x14005ae00
unsigned int FanMotor::OnInit(TESObjectREFR& arReference)
{
    // Q4: the shared TESObjectREFR layout omits the Get3D virtual slot.
    typedef NiAVObject* (*Get3DFn)(TESObjectREFR*);
    unsigned int result = 1;
    NiAVObject* root = (*reinterpret_cast<Get3DFn**>(&arReference))[140](&arReference);
    if (root) {
        BSFlattenedBoneRef refData;
        if (BSFlattenedBoneTree::GetBoneByName(root, Target, refData) && refData.spBone) {
            bhkNPCollisionObject* col = bhkNPCollisionObject::GetbhkNPCollisionObject(refData.spBone);
            if (col) {
                hknpBSWorld* world = FUN_141d7f880(col);
                if (world) {
                    if (!spAction) {
                        hknpBodyId id = col->GetBodyId();
                        spAction = new Action(id, VelForce);
                        spAction->bOn = bOn;
                    } else {
                        spAction->VelForce = VelForce;
                        spAction->bOn = bOn;
                    }
                    result = spAction->Attach(world) ? 0 : 4;
                } else {
                    result = 3;
                }
            } else {
                result = 2;
            }
        } else {
            result = 2;
        }
    }
    return result;
}
}
}   // namespace f4m_14005ae00
