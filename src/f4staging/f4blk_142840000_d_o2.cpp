// src/f4staging/f4blk_142840000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "NiPoint3.h"

// @f4 0x14284d120
namespace f4m_14284d120 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14284d120(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14284d120

// @f4 0x14284d140
namespace f4m_14284d140 {
extern "C" void FUN_141b45660();

extern "C" bool FUN_14284d140(void** self, void** node)
{
    void* a = *self;
    void* fn = reinterpret_cast<void*>(&FUN_141b45660);
    void* r8 = (*reinterpret_cast<void**>(a) == nullptr) ? nullptr : fn;
    void* r9 = (*node == nullptr) ? nullptr : fn;
    if (r9 == r8) {
        void** slot = reinterpret_cast<void**>(self[1]);
        *slot = node;
    }
    void** slot2 = reinterpret_cast<void**>(self[1]);
    return *slot2 == nullptr;
}
}   // namespace f4m_14284d140

// @f4 0x14284d180
namespace f4m_14284d180 {
extern uint8_t DAT_14384f650;
extern void* DAT_1461ddc58;

bool FUN_14284d180()
{
    if (DAT_1461ddc58 != 0) {
        if (DAT_14384f650 != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14284d180

// @f4 0x14284d790
namespace f4m_14284d790 {
struct View_14284d790 {
    char pad00[0x558];
    void* target;  // 558
};
extern View_14284d790* DAT_146723350;
extern View_14284d790* DAT_146723358;
extern View_14284d790* DAT_146723378;

// Points the three global views at the target.
void FUN_14284d790(void* target)
{
    DAT_146723350->target = target;
    DAT_146723358->target = target;
    DAT_146723378->target = target;
}
}   // namespace f4m_14284d790

// @f4 0x14284d7d0
namespace f4m_14284d7d0 {
// src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// A render object the draw pass holds; the class is not identified yet.
class Unknown14284d7d0Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18(int value);
};

// A render object whose pointer at +0x150 the draw pass clears; the class is not identified yet.
class Unknown14284d7d0Object2 : public Unknown14284d7d0Object
{
public:
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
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
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    void* unk150;
};

// src: PC_PDB_2019 (class name)
class BSDecalStructuredBufferManager
{
public:
    // src: PC_PDB_2019 0x1428dd8a0
    void InvalidateBuffers();
};

extern NiPointer<NiRefObject> DAT_146723350;
extern NiPointer<NiRefObject> DAT_146723358;
extern NiPointer<NiRefObject> DAT_146723360;
extern NiPointer<NiRefObject> DAT_146723368;
extern NiPointer<NiRefObject> DAT_146723370;
extern NiPointer<NiRefObject> DAT_146723378;
extern Unknown14284d7d0Object* DAT_1467232d0;
extern Unknown14284d7d0Object2* DAT_1467232d8;
extern NiPointer<NiRefObject> DAT_1467232f0;
extern NiPointer<NiRefObject> DAT_1467232f8;
extern NiPointer<NiRefObject>* DAT_1467231c0;
extern uint32_t DAT_1467231c8;
extern BSDecalStructuredBufferManager DAT_146723380;

// src: PC_PDB_2019 (namespace name)
namespace DrawWorld
{
    void Shutdown();
}

// src: PC_PDB_2019 0x14284d7d0
void DrawWorld::Shutdown()
{
    DAT_146723350 = 0;
    DAT_146723358 = 0;
    DAT_146723360 = 0;
    DAT_146723368 = 0;
    DAT_146723370 = 0;
    DAT_146723378 = 0;
    DAT_1467232d8->unk150 = 0;
    if (DAT_1467232d0)
        DAT_1467232d0->Unk18(1);
    if (DAT_1467232d8)
        DAT_1467232d8->Unk18(1);
    DAT_1467232f8 = 0;
    DAT_1467232f0 = 0;
    for (uint32_t i = 0; i < DAT_1467231c8; ++i)
        DAT_1467231c0[i] = 0;
    DAT_1467231c0 = 0;
    DAT_146723380.InvalidateBuffers();
}
}   // namespace f4m_14284d7d0

// @f4 0x14284d980
namespace f4m_14284d980 {
extern unsigned char DAT_1438c9389;
extern unsigned __int64 DAT_146723238;
extern float DAT_14672325c;
extern float DAT_146723260;
void FUN_142820430(unsigned __int64, float, float, float);
void FUN_1427d70e0(float);

void FUN_14284d980(float afArg0)
{
	if (DAT_1438c9389)
	{
	FUN_142820430(DAT_146723238, afArg0, DAT_146723260, DAT_14672325c);
	FUN_1427d70e0(afArg0);
	}
}
}   // namespace f4m_14284d980

// @f4 0x14284d9d0
namespace f4m_14284d9d0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 operator-() const {
    NiPoint3 r = {-x, -y, -z};
    return r;
  }
  NiPoint3 &operator=(const NiPoint3 &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
  }
};
struct Viewport {
  float left, right, top, bottom;
};
class NiFrustum {
  float bounds[7];
};
class NiCamera {
public:
  char transforms[160];
  NiPoint3 worldTranslate;
  char worldAndProjection[180];
  NiFrustum m_kViewFrustum;
  float m_fMinNearPlaneDist, m_fMaxFarNearRatio;
  Viewport m_kPort;
};
class BSShaderAccumulator {
public:
  char accumulationState[177];
  bool bZPrePass;
  void SetZPrePass(bool value) { bZPrePass = value; }
  void ClearDebugStats();
  char renderState[1214];
  NiPoint3 kEyePosition;
};
class ShadowSceneNode {
public:
  char sceneState[780];
  NiPoint3 kEyePosition;
};
class NiCullingProcess {
public:
  char visibleSet[24];
  NiCamera *m_pkCamera;
};
class NiAVObject {
public:
  char localRotation[96];
  NiPoint3 localTranslate;
};
class NiUpdateData {
public:
  float time;
  NiCamera *camera;
  unsigned long long flags;
  unsigned updateFlags;
  NiUpdateData(float t, NiCamera *c, unsigned long long f)
      : time(t), camera(c), flags(f), updateFlags(0) {}
};

extern char DAT_14384fd30, DAT_1461e0900, DAT_146541ef0;
extern void *DAT_1458d0aa8;
extern BSShaderAccumulator *DAT_146723350, *DAT_146723358, *DAT_146723378;
extern SettingT<INISettingCollection> bZPrePass;
extern bool DAT_1438c9389, DAT_146723279, DAT_146723278;
extern NiCamera *DAT_146723238, *DAT_146723240, *DAT_146733070;
extern NiCullingProcess *DAT_1467232d0, *DAT_1467232d8;
extern ShadowSceneNode *DAT_146721b70, *DAT_1467231b0;
extern NiAVObject *DAT_1467231d8, *DAT_1467231e0;
extern float DAT_146722010, DAT_146722014, DAT_146722018;
extern Viewport DAT_1438c50f8;
extern float DAT_1438c9380, DAT_146723260, DAT_14672325c, DAT_146723258;
extern NiPoint3 DAT_1438487e0, DAT_146733410, DAT_146733420;
extern float DAT_1438c9378, DAT_1467231bc;
extern void FUN_141d31b80(void *self, bool aUseDynamicResolutionViewport);
extern bool FUN_142809e30();
extern void FUN_142809910();
extern void FUN_1427af6c0(void *self, bool abImmediate);
extern void FUN_141d0b770(void *self, float r, float g, float b, float a);
extern void FUN_141bc4b70(NiCullingProcess *self,
                          class NiFrustum const &kFrustum);
extern void FUN_1427d6e30();
extern void FUN_142820430(class NiCamera *apCamera, float afFOV, float afFar,
                          float afNear);
extern void FUN_1427d70e0(float afFOV);
extern void FUN_141ba3be0(NiAVObject *self, class NiUpdateData &arData);
extern void FUN_141d22a10(void *self);

extern float FUN_142936d92(float, float);
namespace DrawWorld {
// src: PC_PDB_2019 0x14284d9d0
void Begin() {
  FUN_141d31b80(&DAT_14384fd30, true);
  if (FUN_142809e30())
    FUN_142809910();
  FUN_1427af6c0(DAT_1458d0aa8, false);
  DAT_146723350->SetZPrePass(bZPrePass.uValue.b);
  DAT_146723350->ClearDebugStats();
  DAT_146723358->SetZPrePass(bZPrePass.uValue.b);
  DAT_146723358->ClearDebugStats();
  DAT_146723378->ClearDebugStats();
  DAT_146723240 = DAT_146723238;
  float red = FUN_142936d92(DAT_146722010, 2.2f);
  float green = FUN_142936d92(DAT_146722014, 2.2f);
  float blue = FUN_142936d92(DAT_146722018, 2.2f);
  FUN_141d0b770(&DAT_1461e0900, red, green, blue, 1.0f);
  DAT_146721b70->kEyePosition = DAT_146723240->worldTranslate;
  DAT_146723350->kEyePosition = DAT_146723240->worldTranslate;
  DAT_1467232d0->m_pkCamera = DAT_146723240;
  FUN_141bc4b70(DAT_1467232d0, DAT_146723240->m_kViewFrustum);
  DAT_1467232d8->m_pkCamera = DAT_146723240;
  FUN_141bc4b70(DAT_1467232d8, DAT_146723240->m_kViewFrustum);
  DAT_146723238->m_kPort = DAT_1438c50f8;
  FUN_1427d6e30();
  float fov = DAT_1438c9380;
  if (DAT_1438c9389) {
    FUN_142820430(DAT_146723238, fov, DAT_146723260, DAT_14672325c);
    FUN_1427d70e0(fov);
  }
  if (DAT_146723279) {
    Viewport port = {0, 1, 1, 0};
    DAT_146723238->m_kPort = port;
  }
  DAT_1467231d8->localTranslate = DAT_146723240->worldTranslate;
  NiUpdateData SkyUpdateData(0.0f, DAT_146723240, 0);
  FUN_141ba3be0(DAT_1467231d8, SkyUpdateData);
  DAT_1467231e0->localTranslate = DAT_146723240->worldTranslate;
  NiUpdateData WeatherUpdateData(DAT_146723258, 0, 1);
  FUN_141ba3be0(DAT_1467231e0, WeatherUpdateData);
  DAT_146733070 = DAT_146723240;
  DAT_146733410 = DAT_1438487e0;
  DAT_146733420 = -DAT_1438487e0;
  DAT_1467231b0 = DAT_146721b70;
  if (DAT_146723278) {
    DAT_1438c9378 = 1.0f;
    DAT_1467231bc = 0.0f;
  } else {
    DAT_1438c9378 = 0.01f;
    DAT_1467231bc = 0.01f;
  }
  FUN_141d22a10(&DAT_146541ef0);
}
} // namespace DrawWorld
}   // namespace f4m_14284d9d0

// @f4 0x14284ddd0
namespace f4m_14284ddd0 {
class NiAVObject;
class NiNode;
class BSCullingProcess;

struct NiAVObjectVTable {
    void* precedingSlots[45];
    void (*setAppCulled)(NiAVObject*, bool);
};

struct RotationAxis {
    NiPoint3 direction;
    float padding;
};

struct NiTransform {
    RotationAxis rotate[3];
    NiPoint3 translate;
    float scale;
};

class NiAVObject {
public:
    void SetAppCulled(bool culled) { methods->setAppCulled(this, culled); }

    NiAVObjectVTable* methods;
    char pad08[0x20];
    NiNode* parent;
    NiTransform local;
    NiTransform world;
};

class NiNode : public NiAVObject {};
class NiCamera : public NiAVObject {};

class ShadowSceneNode {
public:
    static void ProcessAllQueuedLights(BSCullingProcess*);
    static bool UpdateQueuedObjectLightingStart(NiAVObject*, ShadowSceneNode*, bool, bool);
    void ComputeAverageLightPos(const NiPoint3&, const NiPoint3&);

    char pad000[0x300];
    NiPoint3 lightingOrigin;
};

extern "C" NiAVObject* DAT_146723200;
extern "C" BSCullingProcess* DAT_1467232d0;
extern "C" NiCamera* DAT_146723238;
extern "C" ShadowSceneNode* DAT_146721b70[];
extern "C" bool DAT_1438c9388;
extern "C" NiPoint3 DAT_145c08da0;

// Q14: the component-wise transfers preserve the load and store order.
static inline void CopyPoint(NiPoint3& dest, const NiPoint3& src)
{
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}

namespace DrawWorld {
// src: PC_PDB_2019 0x14284ddd0
void LightUpdate()
{
    NiAVObject*& firstPerson = DAT_146723200;
    ShadowSceneNode*& scene = DAT_146721b70[0];
    NiCamera*& camera = DAT_146723238;

    firstPerson->SetAppCulled(false);
    ShadowSceneNode::ProcessAllQueuedLights(DAT_1467232d0);

    CopyPoint(scene->lightingOrigin, camera->parent->local.translate);
    ShadowSceneNode::UpdateQueuedObjectLightingStart(firstPerson, scene, true, true);
    CopyPoint(scene->lightingOrigin, DAT_145c08da0);

    {
        NiPoint3 direction;
        CopyPoint(direction, camera->world.rotate[0].direction);
        scene->ComputeAverageLightPos(camera->world.translate, direction);
    }
    firstPerson->SetAppCulled(!DAT_1438c9388);
}
}
}   // namespace f4m_14284ddd0

// @f4 0x14284dee0
namespace f4m_14284dee0 {
extern bool DAT_1438c938b;
extern void* DAT_146721b70[];
extern void* DAT_1467232d0;
extern void (*DAT_146723280)(void* argument);

// When enabled at 0x1438c938b, runs the callback at 0x146723280 with the manager's +0x225 flag set.
void FUN_14284dee0()
{
    if (DAT_1438c938b) {
        char* manager = static_cast<char*>(DAT_146721b70[0]);
        char saved = manager[0x225];
        manager[0x225] = 1;
        DAT_146723280(DAT_1467232d0);
        manager[0x225] = saved;
    }
}
}   // namespace f4m_14284dee0
