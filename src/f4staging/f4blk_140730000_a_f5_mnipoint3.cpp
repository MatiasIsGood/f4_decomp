// src/f4staging/f4blk_140730000_a_f5_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x14073aee0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14073aee0 {
#define NIPOINT3_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x14073aee0

template <class T> class NiPointer {
public:
    NiPointer(T* p = 0) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(NiPointer&& o) { T* p = o.m_pObject; o.m_pObject = 0; m_pObject = p; }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* p) {
        T* pOld = m_pObject;
        if (pOld != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiMatrix3 { public: float entry[3][3]; };
class NiQuaternion { public: void ToRotation(NiMatrix3& m) const; float w, x, y, z; };

struct NiUpdateData {
    NiUpdateData() : fTime(0.0f), pCamera(0), pUnk(0), uiFlags(0) {}
    float fTime;
    void* pCamera;
    void* pUnk;
    unsigned int uiFlags;
};

class NiObjectNET : public NiRefObject { };
class NiAVObject : public NiObjectNET {
public:
    char pad10[0x30 - 0x10];
    NiMatrix3 m_kLocalRotate;   // 0x30
    char pad54[0x60 - 0x54];
    NiPoint3 m_kLocalTranslate; // 0x60
    char pad6c[0x108 - 0x6c];
    uint64_t m_uFlags;          // 0x108
};
void ProcessForwardableRequest(void* pObject, void* pData);

class NiNode : public NiAVObject {
public:
    char pad110[0x128 - 0x110];
    NiAVObject** m_pChildren;   // 0x128
    unsigned short m_usSize;
    unsigned short m_usESize;   // 0x132
};

class NiControllerSequence {
public:
    bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence* pkTimeSyncSeq, bool bTransition);
    char pad00[0x6c];
    float m_fOffset;            // 0x6c
};
class NiControllerManager {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* pObject);
    char pad00[0x50];
    NiControllerSequence** m_pSequences; // 0x50
    unsigned short m_usSize;
    unsigned short m_usESize;   // 0x5a
};

class bhkWorld : public NiRefObject { };
class TESObjectCELL {
public:
    NiNode* Get3D() const;
    bhkWorld* GetHavokWorld();
};
class TES { public: bool GetLandHeight(const NiPoint3& kPos, float& fHeight); };
enum BIPED_PART { };
class TaskQueueInterface {
public:
    void QueueHavokAdd(NiAVObject* __restrict pObject, bhkWorld* pWorld, unsigned int uiGroup, BIPED_PART ePart);
    void QueueNodeAttach(NiAVObject* __restrict pObject, NiNode* __restrict pParent, bool b1, bool b2);
};
extern TES* DAT_145aa4288;
extern TaskQueueInterface* DAT_145ac64f0;
extern NiPoint3 DAT_1438487e0;
extern float DAT_1458d08b4;

class NiObject : public NiRefObject { };
class BSTempEffect : public NiObject {
public:
    float fLifetime;            // 0x10
    TESObjectCELL* pCell;       // 0x18
    float fAge;                 // 0x20
    bool bInitialized;          // 0x24
    unsigned int uiEffectID;    // 0x28
};
template <class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct PositionPlayerEvent;

struct InstallPhysHandlerFunctor {
    InstallPhysHandlerFunctor(bhkWorld* w, unsigned int uiGroup) : spWorld(w), uiGroup(uiGroup) { spWorld.m_pObject = w; }
    NiPointer<bhkWorld> spWorld;
    unsigned int uiGroup;
};
bool FUN_14073ca90(NiAVObject* pObject, InstallPhysHandlerFunctor& kFunctor);

template <class T, class A> class BSTArray : public A, public BSTArrayBase { };

class BSTerrainEffect : public BSTempEffect, public BSTEventSink<PositionPlayerEvent> {
public:
    class BoneAdjustment;
    void BeginEffect();
private:
    void SampleAdjustments(BSTArray<BoneAdjustment, BSTArrayHeapAllocator>& kArray);
    void ApplyAdjustments();
public:
    NiQuaternion Orientation;   // 0x38
    NiPoint3 Position;          // 0x48
    BSTArray<BoneAdjustment, BSTArrayHeapAllocator> TerrainAdjustmentsA; // 0x58
    BSTArray<BoneAdjustment, BSTArrayHeapAllocator> DynamicAdjustmentsA; // 0x70
    NiPointer<NiNode> spModel;  // 0x88
    char ModelID[0xc];          // 0x90
    unsigned int hTarget;       // 0x9c
    NiPointer<bhkWorld> spPhysWorld; // 0xa0
    unsigned int uiPhysGroup;   // 0xa8
    NiPointer<NiAVObject> spFollowNode; // 0xb0
};

static inline bool operator==(const NiPoint3& a, const NiPoint3& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

void BSTerrainEffect::BeginEffect()
{
    if (pCell && pCell->Get3D() && !(DAT_1438487e0 == Position)) {
        float flandHeight;
        DAT_145aa4288->GetLandHeight(Position, flandHeight);
        spModel->m_kLocalTranslate = NiPoint3(Position.x, Position.y, flandHeight);
        Orientation.ToRotation(spModel->m_kLocalRotate);
        NiUpdateData updateData;
        ProcessForwardableRequest(spModel, &updateData);
        SampleAdjustments(TerrainAdjustmentsA);
        ApplyAdjustments();
        ProcessForwardableRequest(spModel, &updateData);
        NiControllerManager* pManager = NiControllerManager::GetNiControllerManager(spModel);
        if (pManager && 0 < pManager->m_usESize) {
            NiControllerSequence* pSequence = pManager->m_pSequences[0];
            pSequence->m_fOffset = fAge - DAT_1458d08b4;
            pSequence->Activate(0, false, 1.0f, 0.0f, 0, false);
        }
        spModel->m_uFlags &= ~8ui64;
        spPhysWorld = pCell->GetHavokWorld();
        NiNode* pParent = 0;
        NiNode* p3D = pCell->Get3D();
        if (p3D && 4 < p3D->m_usESize)
            pParent = (NiNode*)p3D->m_pChildren[4];
        if (spPhysWorld && pParent) {
            DAT_145ac64f0->QueueHavokAdd(spModel, spPhysWorld, 0, (BIPED_PART)0x20);
            DAT_145ac64f0->QueueNodeAttach(spModel, pParent, true, false);
            {
                InstallPhysHandlerFunctor physInstaller(spPhysWorld, uiPhysGroup);
                FUN_14073ca90(spModel, physInstaller);
            }
            bInitialized = true;
            return;
        }
    }
    bInitialized = false;
}
}   // namespace f4m_14073aee0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
