// src/f4staging/f4blk_1402b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1402b6f20
namespace f4m_1402b6f20 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  void set(float a, float b, float c) {
    x = a;
    y = b;
    z = c;
  }
  void assign(const Point &p) { set(p.x, p.y, p.z); }
};

struct Row {
  float x, y, z, w;
  void assign(const Row &r) {
    x = r.x;
    y = r.y;
    z = r.z;
    w = r.w;
  }
};
struct __declspec(align(16)) Transform {
  Row rotation[3];
  Point translate;
  float scale;
  Transform() : scale(1.0f) {}
  void assign(const Transform &t) {
    rotation[0].assign(t.rotation[0]);
    rotation[1].assign(t.rotation[1]);
    rotation[2].assign(t.rotation[2]);
    translate.assign(t.translate);
    scale = t.scale;
  }
};

struct ShaderProperty {
  char propertyState[0x30];
  unsigned __int64 flags;
};
struct Geometry;
struct GeometryMethods {
  void *baseMethods[45];
  void (*setState)(Geometry *, unsigned);
  void *geometryMethods[13];
  void *(*getData)(Geometry *);
};
struct Geometry {
  GeometryMethods *methods;
  char sceneState[0x130];
  ShaderProperty *shader;
};
struct AlignedPoint {
  float x, y, z, w;
  operator Point() const { return Point(x, y, z); }
};
struct Entry {
  Geometry *geometry;
  Transform first, second;
  AlignedPoint start, end;
  bool active;
};
struct SceneState {
  char sceneData[0x8440];
  Point start;
  float unused;
  Point end;
};
struct Settings {
  char data[0x84];
  float nearValue, farValue;
};
struct Context {
  Point *location;
  SceneState *scene;
  Point *dimensions;
  Settings *settings;
  void **material;
  void **destination;
};
struct Instance {
  Transform first, second;
  Point start, location, end, sceneStart, sceneEnd;
  void *material;
  float radius, nearValue, farValue;
  bool enabled;
};
struct Visitor {
  Instance *instance;
  bool *active;
  Settings *settings;
};
extern void FUN_1402bad70(Geometry *, Visitor *);
extern void FUN_141b9cd00(void *);
extern void FUN_1402b1c20(Geometry *, void *);
int FUN_1402b6f20(Context *context, Entry *entry) {
  Geometry *geometry = entry->geometry;
  unsigned __int64 flags = geometry->shader->flags;
  if ((flags & (1ULL << 47)) > 0 || (flags & (1ULL << 40)) > 0) {
    Instance instance;
    instance.start = entry->start;
    instance.location =
        Point(context->location->x, context->location->y, context->location->z);
    instance.end = Point(entry->end.x, entry->end.y, entry->end.z);
    instance.sceneStart =
        Point(context->scene->start.x, context->scene->start.y,
              context->scene->start.z);
    instance.sceneEnd = Point(context->scene->end.x, context->scene->end.y,
                              context->scene->end.z);
    instance.radius = (context->dimensions->y + context->dimensions->z) * 0.5f;
    instance.nearValue = context->settings->nearValue;
    instance.material = *context->material;
    instance.farValue = context->settings->farValue;
    instance.first.assign(entry->first);
    instance.second.assign(entry->second);
    instance.enabled = true;
    bool active = entry->active;
    if (entry->geometry) {
      Visitor visitor = {&instance, &active, context->settings};
      FUN_1402bad70(entry->geometry, &visitor);
    }
  }
  entry->geometry->methods->setState(entry->geometry, 0);
  FUN_141b9cd00(entry->geometry->methods->getData(entry->geometry));
  FUN_1402b1c20(entry->geometry, *context->destination);
  return 1;
}
}   // namespace f4m_1402b6f20
