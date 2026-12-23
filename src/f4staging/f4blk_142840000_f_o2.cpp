// src/f4staging/f4blk_142840000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <string.h>
#include <xmmintrin.h>

// @f4 0x14284f1d0
namespace f4m_14284f1d0 {
class NiCamera
{
public:
    unsigned char cameraState[0x174];
    float farPlane;
};

class NiDirectionalLight
{
public:
    unsigned char lightState[0x170];
    NiPoint3 worldDirection;
};

class BSShadowDirectionalLight
{
public:
    unsigned char shadowLightState[0xb8];
    NiDirectionalLight* light;
};

class ShadowSceneNode
{
public:
    unsigned char sceneState[0x208];
    BSShadowDirectionalLight* sunLight;
};

template <class T, class Allocator> class BSTArray;
struct BSTObjectArenaScrapAlloc;
template <class T, class Allocator, int BlockSize> class BSTObjectArena;

typedef BSTArray<unsigned int, BSTArrayHeapAllocator> VisibilityIDs;

namespace BSPreCulledObjects
{
    struct ObjectRecord;
    typedef BSTObjectArena<ObjectRecord, BSTObjectArenaScrapAlloc, 512> VisibilityObjects;

    bool QEnabled();
    VisibilityIDs& QPreCulledShadowIDs();
    VisibilityObjects* QPreCulledObjects();
    VisibilityIDs& QPreCulledRainIDs();
    VisibilityObjects* QPreCulledShadowObjects();
}

BSPreCulledObjects::VisibilityObjects* FUN_142809cd0();
VisibilityIDs& FUN_142809cc0();

namespace BSPrecomputedVisibility
{
    class MultiCellVisibilityData
    {
    public:
        bool DoQuery(NiCamera* camera, VisibilityIDs& ids, BSPreCulledObjects::VisibilityObjects* objects,
                     bool queryShadows, const NiPoint3& shadowPosition, float farPlane,
                     VisibilityIDs& rainIDs, BSPreCulledObjects::VisibilityObjects* shadowObjects,
                     bool queryRain, const NiPoint3& rainPosition, float rainDistance,
                     VisibilityIDs& thirdQueryIDs, BSPreCulledObjects::VisibilityObjects* thirdQueryObjects);
    };
}

extern NiCamera* DAT_146723240;
extern float DAT_1467333dc;
extern ShadowSceneNode* DAT_1467231b0;
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;
extern bool DAT_1438c938c;
extern bool DAT_14672327f;
extern NiPoint3 DAT_146723340;
extern float DAT_1467231d4;

namespace DrawWorld
{
    // src: PC_PDB_2019 0x14284f1d0
    void DoUmbraQuery()
    {
        if (!BSPreCulledObjects::QEnabled())
            return;

        float cameraDistance = DAT_146723240->farPlane;
        const float visibilityDistance = DAT_1467333dc;
        if (cameraDistance >= visibilityDistance)
            cameraDistance = visibilityDistance;
        float farPlane = 10000.0f;
        if (!(cameraDistance > farPlane))
            farPlane = cameraDistance;
        NiDirectionalLight* sun = DAT_1467231b0->sunLight->light;
        BSPrecomputedVisibility::MultiCellVisibilityData* visibility = DAT_1458d0aa8;
        visibility->DoQuery(DAT_146723240, BSPreCulledObjects::QPreCulledShadowIDs(),
                            BSPreCulledObjects::QPreCulledObjects(), DAT_1438c938c,
                            sun->worldDirection, farPlane, BSPreCulledObjects::QPreCulledRainIDs(),
                            BSPreCulledObjects::QPreCulledShadowObjects(), DAT_14672327f,
                            DAT_146723340, DAT_1467231d4, FUN_142809cc0(), FUN_142809cd0());
    }
}
}   // namespace f4m_14284f1d0

// @f4 0x14284fc50
namespace f4m_14284fc50 {
struct ListNode
{
    uint8_t pad00[0xb0];
    uint8_t links;
    uint8_t padB1[0x108 - 0xb1];
    uint64_t flags;

    bool IsRemoved() const { return (flags & 1) != 0; }
    bool IsPrimary() const { return !((flags >> 40) & 1); }
};

struct NodeList;
extern NodeList DAT_1467233c0;
extern NodeList DAT_146723530;

void FUN_141cccc30(NodeList* list, ListNode* node, void* links, int position);

struct NodeVisitor
{
    const bool* skipSecondary;

    int FUN_14284fc50(ListNode* node);
};

// Queue a live node on the primary list when flag bit 40 is clear, otherwise on the secondary list
// unless the visitor skips those.
int NodeVisitor::FUN_14284fc50(ListNode* node)
{
    if (node && !node->IsRemoved())
    {
        if (node->IsPrimary())
            FUN_141cccc30(&DAT_1467233c0, node, &node->links, 0);
        else if (!*skipSecondary)
            FUN_141cccc30(&DAT_146723530, node, &node->links, 0);
    }
    return 1;
}
}   // namespace f4m_14284fc50

// @f4 0x14284fcb0
namespace f4m_14284fcb0 {
struct Point3 {
  float x, y, z;
};
struct Transform {
  __m128 rotation[3];
  Point3 position;
  float scale;
};
struct ViewFrustum {
  float left, right, top, bottom, nearPlane, farPlane;
  bool orthographic;
};
struct Viewport {
  float left, right, top, bottom;
};
struct Camera {
  void *vtable;
  unsigned refCount;
  const char *name;
  void *controllers;
  void *extraData;
  void *parent;
  Transform local, world;
  Point3 boundCenter;
  float boundRadius;
  Transform previous;
  void *collision;
  unsigned long long flags, userData;
  float fade;
  unsigned char lodState[4];
  float worldToCamera[4][4];
  ViewFrustum frustum;
  float minNear, maxRatio;
  Viewport port;
};
struct SceneObject;
struct VisitState {};
extern Camera *DAT_146723238;
extern Camera *DAT_1467232f8;
extern SceneObject *DAT_146723200;
struct ObjectList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  SceneObject **items() const {
    return static_cast<SceneObject **>(storage.data);
  }
  struct Iterator {
    SceneObject **entry;
    Iterator(SceneObject **first) : entry(first) {}
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      ++entry;
      return *this;
    }
    SceneObject *operator*() const { return *entry; }
  };
  Iterator begin() const {
    SceneObject **first = items();
    if (!this->count.size)
      first = 0;
    return first;
  }
  Iterator end() const {
    return this->count.size ? items() + this->count.size : 0;
  }
};
extern ObjectList DAT_1467239c8;
struct RenderState {
  Point3 &viewPosition() {
    return *reinterpret_cast<Point3 *>(reinterpret_cast<char *>(this) + 0x30c);
  }
};
extern RenderState *DAT_146721b70;
struct CameraState {
  Point3 &viewPosition() {
    return *reinterpret_cast<Point3 *>(reinterpret_cast<char *>(this) + 0x570);
  }
};
extern CameraState *DAT_146723358;
extern Point3 DAT_1467232e0;
extern float DAT_14384e960, DAT_1438c9380, DAT_1438c9384, DAT_14672325c,
    DAT_146723260;
extern bool DAT_1438c9389;
extern void FUN_142820430(Camera *, float, float, float);
extern void FUN_1427d70e0(float);
extern int FUN_142858650(SceneObject *, const VisitState &);
extern int FUN_142858550(SceneObject *, const VisitState &);
extern void FUN_141bac520(Camera *, const ViewFrustum &);

void FUN_14284fcb0() {
  Camera *camera = DAT_146723238;
  float fov = DAT_1438c9384;
  if (DAT_1438c9389) {
    FUN_142820430(camera, fov, DAT_146723260, DAT_14672325c);
    FUN_1427d70e0(fov);
  }
  FUN_142858650(DAT_146723200, VisitState());
  ViewFrustum frustum = camera->frustum;
  frustum.nearPlane = DAT_14384e960;
  DAT_1467232f8->maxRatio = frustum.farPlane / frustum.nearPlane;
  FUN_141bac520(DAT_1467232f8, frustum);
  DAT_1467232f8->port = camera->port;
  Transform world = camera->world;
  Point3 &position = DAT_1467232f8->world.position;
  position.x = DAT_1467232e0.x;
  position.y = DAT_1467232e0.y;
  position.z = DAT_1467232e0.z;
  Camera *target = DAT_1467232f8;
  for (unsigned row = 0; row < 3; ++row) {
    const __m128 &source = world.rotation[row];
    __m128 &dest = target->world.rotation[row];
    dest.m128_f32[0] = source.m128_f32[0];
    dest.m128_f32[1] = source.m128_f32[1];
    dest.m128_f32[2] = source.m128_f32[2];
    dest.m128_f32[3] = source.m128_f32[3];
  }
  fov = DAT_1438c9380;
  if (DAT_1438c9389) {
    FUN_142820430(DAT_146723238, fov, DAT_146723260, DAT_14672325c);
    FUN_1427d70e0(fov);
  }
  {
    const Point3 &eye = DAT_1467232f8->world.position;
    Point3 &output = DAT_146721b70->viewPosition();
    memcpy(&output, &eye, sizeof(output));
  }
  {
    const Point3 &eye = DAT_1467232f8->world.position;
    Point3 &output = DAT_146723358->viewPosition();
    memcpy(&output, &eye, sizeof(output));
  }
  for (auto obj : DAT_1467239c8)
    FUN_142858550(obj, VisitState());
}
}   // namespace f4m_14284fcb0
