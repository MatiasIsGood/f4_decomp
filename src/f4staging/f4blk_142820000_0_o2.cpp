// src/f4staging/f4blk_142820000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <new>
#include <string.h>

// @f4 0x142820140
namespace f4m_142820140 {
// src: reasoned; a two-word value passed by value
struct Pair_141b7d9d0 {
    void* first;
    void* second;
    Pair_141b7d9d0(void* first, void* second) : first(first), second(second) {}
};

void* FUN_142823c10(void* object, const Pair_141b7d9d0& pair);

// src: reasoned; FUN_142823c10 with the two values packed into a pair. Name unknown.
void* FUN_142820140(void* object, void* first, void* second)
{
    return FUN_142823c10(object, Pair_141b7d9d0(first, second));
}
}   // namespace f4m_142820140

// @f4 0x142820170
namespace f4m_142820170 {
// Second argument points at an 8-byte value the callee reads.
void FUN_142823cd0(void* owner, void* value);

void FUN_142820170(void* owner, void* value)
{
    void* saved = value;
    FUN_142823cd0(owner, &saved);
}
}   // namespace f4m_142820170

// @f4 0x142820190
namespace f4m_142820190 {
// Second argument points at an 8-byte value the callee reads.
void FUN_142823b50(void* owner, void* value);

void FUN_142820190(void* owner, void* value)
{
    void* saved = value;
    FUN_142823b50(owner, &saved);
}
}   // namespace f4m_142820190

// @f4 0x1428201b0
namespace f4m_1428201b0 {
void FUN_1428229d0();
void FUN_142823850(void*, void (*)());

void FUN_1428201b0(void* apArg1)
{
    FUN_142823850(apArg1, FUN_1428229d0);
}
}   // namespace f4m_1428201b0

// @f4 0x1428201d0
namespace f4m_1428201d0 {
class BSGeometry;

typedef uint32_t (*GeometryVisitor)(BSGeometry* geometry);

uint32_t FUN_1428229f0(BSGeometry* geometry);
uint32_t FUN_142823850(BSGeometry* root, GeometryVisitor visit);

// A piece of renderable geometry.  src: modding community (F4SE BSGeometry)
class BSGeometry {
public:
    uint32_t UpdateShaderProperty();
};

// Runs the shader property update over this geometry.  src: modding community (F4SE 0.6.23)
uint32_t BSGeometry::UpdateShaderProperty()
{
    return FUN_142823850(this, FUN_1428229f0);
}
}   // namespace f4m_1428201d0

// @f4 0x142820430
namespace f4m_142820430 {
class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
    NiFrustum(bool bOrtho = false);
};

struct NiRectF {
    float m_left, m_right, m_top, m_bottom;
};

class NiUpdateData {
public:
    float fTime;
    void* pCamera;
    void* pCuller;
    int uiFlags;
};

class NiAVObject {
public:
    // Only the base extent is known from the first NiCamera field.
    uint64_t field000, field008, field010, field018;
    uint64_t field020, field028, field030, field038;
    uint64_t field040, field048, field050, field058;
    uint64_t field060, field068, field070, field078;
    uint64_t field080, field088, field090, field098;
    uint64_t field0A0, field0A8, field0B0, field0B8;
    uint64_t field0C0, field0C8, field0D0, field0D8;
    uint64_t field0E0, field0E8, field0F0, field0F8;
    uint64_t field100, field108, field110, field118;
    void Update(NiUpdateData& kData);
};

class NiCamera : public NiAVObject {
public:
    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
    float m_fMinNearPlaneDist;
    float m_fMaxFarNearRatio;
    NiRectF m_kPort;
    float m_fLODAdjust;
    void SetViewFrustum(const NiFrustum& kFrustum);
};

extern const float DAT_1438c7bc8;  // DEG_TO_RAD
extern const float DAT_1438c7bd8;  // Reference field of view in degrees
extern unsigned int DAT_14384fd30;
extern unsigned int DAT_14384fd34;

class BSShaderUtil {
public:
    static void SetCameraFOV(NiCamera* apCamera, float afFOV, float afFar, float afNear);
};

// src: PC_PDB_2019 0x142820430
void BSShaderUtil::SetCameraFOV(NiCamera* apCamera, float afFOV, float afFar, float afNear)
{
    // Q14: Scope the independent writes and keep the paired calculations in evaluation order.
    {
        NiCamera* __restrict camera = apCamera;
        camera->m_fLODAdjust = afFOV / DAT_1438c7bd8;
    }
    float halfFov = DAT_1438c7bc8 * afFOV * 0.5f;

    NiFrustum fr;
    fr.m_fNear = afNear;
    NiRectF rect = {0, 1, 1, 0};
    {
        NiRectF* __restrict view = &apCamera->m_kPort;
        *view = rect;
    }
    fr.m_fFar = afFar;
    apCamera->m_fMaxFarNearRatio = afFar / afNear;

    // The viewport spans are vertical then horizontal. Pixel dimensions are width then height.
    float resolution[2] = {(float)DAT_14384fd30, (float)DAT_14384fd34};
    float span[2] = {
        apCamera->m_kPort.m_top - rect.m_bottom,
        apCamera->m_kPort.m_right - apCamera->m_kPort.m_left
    };
    float pixels[2] = {span[1] * resolution[0], span[0] * resolution[1]};
    float aspect = pixels[1] / pixels[0];
    float scale = 0.5625f / aspect;
    float t = tanf(halfFov);
    fr.m_fLeft = -(t * scale);
    fr.m_fRight = t * scale;
    fr.m_fBottom = -(t * aspect * scale);
    fr.m_fTop = t * aspect * scale;
    apCamera->SetViewFrustum(fr);

    NiUpdateData UpdateData = {0.0f, 0, 0, 0};
    apCamera->Update(UpdateData);
}
}   // namespace f4m_142820430

// @f4 0x1428205d0
namespace f4m_1428205d0 {
struct NiMatrix3 {
    float entry[3][4];
};

struct Matrix4 {
    float m[4][4];
};

struct RendererState {
    uint8_t unk00;
};

extern __declspec(thread) RendererState* DAT_146a8cb20;
extern RendererState* DAT_1461ddc68;

// The renderer state block of the calling thread, or the default one when the thread has none.
inline uint8_t* GetShadowState()
{
    RendererState* state = DAT_146a8cb20;
    if (state)
        return reinterpret_cast<uint8_t*>(state) + 0x1b70;
    return reinterpret_cast<uint8_t*>(DAT_1461ddc68) + 0x1b70;
}

// Builds a scaled world matrix whose translation is relative to the camera position.
void FUN_1428205d0(Matrix4* out, const NiMatrix3* rotate, const NiPoint3* position, float scale)
{
    out->m[0][0] = scale * rotate->entry[0][0];
    out->m[0][1] = scale * rotate->entry[0][1];
    out->m[0][2] = scale * rotate->entry[0][2];
    out->m[0][3] = 0.0f;
    out->m[1][0] = scale * rotate->entry[1][0];
    out->m[1][1] = scale * rotate->entry[1][1];
    out->m[1][2] = scale * rotate->entry[1][2];
    out->m[1][3] = 0.0f;
    out->m[2][0] = scale * rotate->entry[2][0];
    out->m[2][1] = scale * rotate->entry[2][1];
    out->m[2][2] = scale * rotate->entry[2][2];
    out->m[2][3] = 0.0f;
    const NiPoint3& camera = *reinterpret_cast<const NiPoint3*>(GetShadowState() + 0x6b0);
    out->m[3][0] = position->x - camera.x;
    out->m[3][1] = position->y - camera.y;
    out->m[3][2] = position->z - camera.z;
    out->m[3][3] = 1.0f;
}
}   // namespace f4m_1428205d0

// @f4 0x1428206d0
namespace f4m_1428206d0 {
struct Matrix4x4 {
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
    float m30;
    float m31;
    float m32;
    float m33;
};

struct ScaledTransform {
    float r00;
    float r01;
    float r02;
    float unk0c;
    float r10;
    float r11;
    float r12;
    float unk1c;
    float r20;
    float r21;
    float r22;
    float unk2c;
    float t0;
    float t1;
    float t2;
    float scale;
};

void FUN_1428206d0(Matrix4x4* dest, const ScaledTransform* src)
{
    float s = src->scale;
    dest->m00 = src->r00 * s;
    dest->m01 = src->r01 * s;
    dest->m02 = src->r02 * s;
    dest->m03 = 0.0f;
    dest->m10 = src->r10 * s;
    dest->m11 = src->r11 * s;
    dest->m12 = src->r12 * s;
    dest->m13 = 0.0f;
    dest->m20 = src->r20 * s;
    dest->m21 = src->r21 * s;
    dest->m22 = src->r22 * s;
    dest->m23 = 0.0f;
    dest->m30 = src->t0;
    dest->m31 = src->t1;
    dest->m32 = src->t2;
    dest->m33 = 1.0f;
}
}   // namespace f4m_1428206d0

// @f4 0x142820770
namespace f4m_142820770 {
struct Matrix4x3Scaled {
    float m00;   
    float m01;   
    float m02;   
    uint32_t unk0c; 
    float m10;   
    float m11;   
    float m12;   
    uint32_t unk1c; 
    float m20;   
    float m21;   
    float m22;   
    uint32_t unk2c; 
    float x;     
    float y;     
    float z;     
    float w;     
};

struct Vector3Float {
    float x;
    float y;
    float z;
};

struct Matrix3x3Float {
    float m00;
    float m01;
    float m02;
    float pad03;
    float m10;
    float m11;
    float m12;
    float pad13;
    float m20;
    float m21;
    float m22;
};

struct Vector3Int {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

void FUN_142820770(Matrix4x3Scaled* result, const Matrix3x3Float* matrix, const Vector3Int* translation, float scale)
{
    result->m00 = scale * matrix->m00;
    result->m01 = scale * matrix->m01;
    result->m02 = scale * matrix->m02;
    result->unk0c = 0;
    result->m10 = scale * matrix->m10;
    result->m11 = scale * matrix->m11;
    result->m12 = scale * matrix->m12;
    result->unk1c = 0;
    result->m20 = scale * matrix->m20;
    result->m21 = scale * matrix->m21;
    result->m22 = scale * matrix->m22;
    result->unk2c = 0;
    *(uint32_t*)&result->x = translation->x;
    *(uint32_t*)&result->y = translation->y;
    *(uint32_t*)&result->z = translation->z;
    result->w = 1.0f;
}
}   // namespace f4m_142820770

// @f4 0x142820810
namespace f4m_142820810 {
struct Source_142820810 {
    char pad00[0x30];
    char point[0xc];  // 30
    float radius;     // 3C
};
void* FUN_142820830(void* a, Source_142820810* source, void* point, float radius);

// Calls FUN_142820830 with the source's point (+0x30) and radius (+0x3c).
void* FUN_142820810(void* a, Source_142820810* source)
{
    return FUN_142820830(a, source, source->point, source->radius);
}
}   // namespace f4m_142820810

// @f4 0x142820830
namespace f4m_142820830 {
struct RenderState_142820830 {
    char pad00[0x6b0];
    float offset[3];            // 0x6b0
};

struct Context_142820830 {
    char pad[0x1b70];
    RenderState_142820830 state;
};

extern __declspec(thread) Context_142820830* DAT_146a8cb20;
extern Context_142820830* DAT_1461ddc68;

void FUN_142820830(float* out, const float* rotation, const float* position, float scale)
{
    RenderState_142820830& s = DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
    out[0] = scale * rotation[0];
    out[1] = scale * rotation[4];
    out[2] = scale * rotation[8];
    out[3] = position[0] - s.offset[0];
    out[4] = scale * rotation[1];
    out[5] = scale * rotation[5];
    out[6] = scale * rotation[9];
    out[7] = position[1] - s.offset[1];
    out[8] = scale * rotation[2];
    out[9] = scale * rotation[6];
    out[10] = scale * rotation[10];
    out[11] = position[2] - s.offset[2];
    out[15] = 1.0f;
}
}   // namespace f4m_142820830

// @f4 0x142820920
namespace f4m_142820920 {
// A row/column transform matrix. Rows 0-2 hold the rotation, row 3 holds the
// translation along x, y, z, and the bottom-right element holds the scale.
struct Matrix44 {
    float m[4][4];
};

void FUN_142820920(Matrix44* out, const Matrix44* in)
{
    float s = in->m[3][3];
    out->m[0][0] = in->m[0][0] * s;
    out->m[0][1] = in->m[1][0] * s;
    out->m[0][2] = in->m[2][0] * s;
    out->m[0][3] = in->m[3][0];
    out->m[1][0] = in->m[0][1] * s;
    out->m[1][2] = in->m[2][1] * s;
    out->m[1][1] = in->m[1][1] * s;
    out->m[1][3] = in->m[3][1];
    out->m[2][0] = in->m[0][2] * s;
    out->m[2][1] = in->m[1][2] * s;
    out->m[2][2] = in->m[2][2] * s;
    out->m[2][3] = in->m[3][2];
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
}
}   // namespace f4m_142820920

// @f4 0x1428209c0
namespace f4m_1428209c0 {
struct Arg1;
struct Object;
struct Arg2;

struct Arg1
{
	float f0;
	float f4;
	float f8;
	char pad0c[0x4];
	float f10;
	float f14;
	float f18;
	char pad1c[0x4];
	float f20;
	float f24;
	float f28;
};

struct Object
{
	float f0;
	float f4;
	float f8;
	unsigned int uc;
	float f10;
	float f14;
	float f18;
	unsigned int u1c;
	float f20;
	float f24;
	float f28;
	unsigned int u2c;
	unsigned __int64 u30;
	unsigned int u38;
	unsigned int u3c;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



void FUN_1428209c0(Object* apThis, Arg1* apArg1, Arg2* apArg2, float afArg3)
{
	apThis->f0 = afArg3 * apArg1->f0;
	apThis->f4 = afArg3 * apArg1->f10;
	apThis->f8 = afArg3 * apArg1->f20;
	apThis->uc = apArg2->u0;
	apThis->f10 = afArg3 * apArg1->f4;
	apThis->f18 = afArg3 * apArg1->f24;
	apThis->f14 = afArg3 * apArg1->f14;
	apThis->u1c = apArg2->u4;
	float v0 = afArg3 * apArg1->f8;
	apThis->f20 = v0;
	apThis->f24 = afArg3 * apArg1->f18;
	apThis->f28 = afArg3 * apArg1->f28;
	unsigned int v1 = apArg2->u8;
	apThis->u3c = 0x3f800000;
	apThis->u2c = v1;
	apThis->u30 = 0;
	apThis->u38 = 0;
}
}   // namespace f4m_1428209c0

// @f4 0x142820a60
namespace f4m_142820a60 {
struct ShaderProperty;
struct ShaderMethods {
  void *propertyMethods[54];
  unsigned (*getType)(ShaderProperty *);
};
struct ShaderProperty {
  ShaderMethods *methods;
};
struct Geometry {
  char sceneState[0x138];
  ShaderProperty *property;
};
struct GeometryList {
  void *allocation;
  Geometry **objects;
};
struct MaterialKey {
  unsigned textureWidth[5], textureHeight[5], textureFormat[5];
  unsigned char options[6];
  unsigned __int64 flags;
};
extern void FUN_142822a60(MaterialKey *, Geometry *);
extern void FUN_141b10740(unsigned *, const void *, unsigned, unsigned);
struct ScratchAllocator {
  void *heap;
  void FUN_141b13830();
  void *FUN_141b138a0(size_t);
};
struct GeometryGroup {
  Geometry *objects[512];
  unsigned count, hash;
  GeometryGroup() : count(0), hash(0) { memset(objects, 0, sizeof(objects)); }
  void append(Geometry *object) { objects[count++] = object; }
};
enum VisitControl { Stop, Continue };

template <class T> struct ScratchQueue : ScratchAllocator {
  struct Page {
    unsigned char storage[sizeof(T) * 32];
    Page *next;
    Page(Page **&link, Page *&last) : next(0) {
      *link = this;
      link = &next;
      last = this;
    }
    T *begin() { return reinterpret_cast<T *>(storage); }
    T *end() { return begin() + 32; }
  };
  Page *head, **appendLink, *tail, *spare;
  T *back, *front;
  unsigned size;
  ScratchQueue() {
    FUN_141b13830();
    head = 0;
    appendLink = &head;
    tail = 0;
    spare = 0;
    back = 0;
    front = 0;
    size = 0;
  }
  T *allocate() {
    if (!tail || back == tail->end()) {
      Page *page = spare;
      if (page)
        spare = page->next;
      else
        page = static_cast<Page *>(FUN_141b138a0(sizeof(Page)));
      if (page)
        new (page) Page(appendLink, tail);
      else
        tail = 0;
      back = reinterpret_cast<T *>(tail);
      if (!front)
        front = back;
    }
    ++size;
    return back++;
  }
  struct Iterator {
    T *element;
    Page *page;
    Iterator(const Iterator &it) : element(it.element), page(it.page) {}
    Iterator(T *v, Page *p) : element(v), page(p) {}
  };
  Iterator end() const {
    T *value = back;
    if (tail && value >= tail->end() && tail->next)
      value = tail->next->begin();
    return Iterator(value, 0);
  }
  Iterator begin() const {
    return front == back ? end() : Iterator(head ? front : 0, head);
  }
  template <class Visitor> void visit(Visitor &visitor) {
    Page *p = head;
    T *value = front, *end = p->end();
    VisitControl control = Continue;
    for (unsigned remaining = size; remaining-- && control == Continue;) {
      control = visitor(*value);
      if (++value >= end) {
        p = p->next;
        if (p) {
          value = p->begin();
          end = p->end();
        }
      }
    }
  }
};
struct GroupCollector {
  Geometry *const &object;
  const unsigned &hash;
  bool found;
  VisitControl operator()(GeometryGroup &group) {
    if (group.hash == hash) {
      group.append(object);
      found = true;
      return Stop;
    }
    return Continue;
  }
};
struct GeometryBatcher;
extern void FUN_142820e60(GeometryBatcher *, Geometry **, unsigned, bool);
struct GroupDispatcher {
  GeometryBatcher *const &batcher;
  const bool &mode;
  VisitControl operator()(GeometryGroup &group) {
    if (group.count)
      FUN_142820e60(batcher, group.objects, group.count, mode);
    return Continue;
  }
};
extern void FUN_141d2f2a0(ScratchQueue<Geometry *> *);
extern void FUN_142824150(ScratchQueue<GeometryGroup> *);
void FUN_142820a60(GeometryBatcher *batcher, GeometryList *list, unsigned limit,
                   bool mode, unsigned start) {
  while (limit > 512) {
    ScratchQueue<Geometry *> sublist;
    FUN_142820a60(batcher, list, 512, mode, start);
    limit -= 512;
    start += 512;
    FUN_141d2f2a0(&sublist);
  }
  ScratchQueue<GeometryGroup> groups;
  new (groups.allocate()) GeometryGroup;
  for (unsigned i = start; i < limit; ++i) {
    Geometry *geometry = list->objects[i];
    if (geometry &&
        geometry->property->methods->getType(geometry->property) == 8) {
      MaterialKey key;
      FUN_142822a60(&key, geometry);
      unsigned hash;
      FUN_141b10740(&hash, &key, sizeof(key), 0);
      GroupCollector collector = {geometry, hash, false};
      groups.visit(collector);
      if (!collector.found) {
        GeometryGroup *group = new (groups.allocate()) GeometryGroup;
        group->objects[0] = geometry;
        group->hash = hash;
        group->count = 1;
      }
    } else {
      groups.begin().element->append(geometry);
    }
  }
  GroupDispatcher dispatch = {batcher, mode};
  groups.visit(dispatch);
  FUN_142824150(&groups);
}
}   // namespace f4m_142820a60
