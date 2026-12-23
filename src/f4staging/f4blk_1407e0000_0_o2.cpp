// src/f4staging/f4blk_1407e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stddef.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"

// @f4 0x1407e0160
namespace f4m_1407e0160 {
extern "C" {
void FUN_1407df1d0(void* a, void* b, void* c, void* d);
void FUN_1427af590(void* global, void* item);
extern void* DAT_1458d0aa8;
}

// Object whose field at 0x28 is handed to the virtual dispatch below.
struct Holder {
    void* reserved00;
    void* reserved08;
    void* reserved10;
    void* reserved18;
    void* reserved20;
    void* watched;  // +0x28
};

// Polymorphic interface; dispatch occupies virtual slot 61 (+0x1e8).
struct Dispatcher {
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void slot13() {}
    virtual void slot14() {}
    virtual void slot15() {}
    virtual void slot16() {}
    virtual void slot17() {}
    virtual void slot18() {}
    virtual void slot19() {}
    virtual void slot20() {}
    virtual void slot21() {}
    virtual void slot22() {}
    virtual void slot23() {}
    virtual void slot24() {}
    virtual void slot25() {}
    virtual void slot26() {}
    virtual void slot27() {}
    virtual void slot28() {}
    virtual void slot29() {}
    virtual void slot30() {}
    virtual void slot31() {}
    virtual void slot32() {}
    virtual void slot33() {}
    virtual void slot34() {}
    virtual void slot35() {}
    virtual void slot36() {}
    virtual void slot37() {}
    virtual void slot38() {}
    virtual void slot39() {}
    virtual void slot40() {}
    virtual void slot41() {}
    virtual void slot42() {}
    virtual void slot43() {}
    virtual void slot44() {}
    virtual void slot45() {}
    virtual void slot46() {}
    virtual void slot47() {}
    virtual void slot48() {}
    virtual void slot49() {}
    virtual void slot50() {}
    virtual void slot51() {}
    virtual void slot52() {}
    virtual void slot53() {}
    virtual void slot54() {}
    virtual void slot55() {}
    virtual void slot56() {}
    virtual void slot57() {}
    virtual void slot58() {}
    virtual void slot59() {}
    virtual void slot60() {}
    virtual void dispatch(void* item) {}
};

void FUN_1407e0160(void* a, Holder* b, Dispatcher* c, void* d) {
    FUN_1407df1d0(a, b, c, d);
    c->dispatch(b->watched);
    FUN_1427af590(DAT_1458d0aa8, d);
}
}   // namespace f4m_1407e0160

// @f4 0x1407e01e0
namespace f4m_1407e01e0 {
extern uint8_t DAT_1438c8270;
extern uint8_t DAT_14374a5c0;

class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(uint32_t);
};

struct ArrayElement
{
    uint8_t unknown000[0x20];
    Interface* unknown020;
};

struct Object
{
    uint8_t unknown000[0x18];
    ArrayElement** elements;
    uint8_t unknown020[8];
    uint32_t count;
    uint8_t unknown02c[0x7c];
    uint8_t unknown0a8;
    uint8_t unknown0a9[9];
    uint8_t unknown0b2;
};

bool FUN_1407e01e0(Object* object)
{
    DAT_1438c8270 = 1;
    if (object->unknown0a8 == 0 && DAT_14374a5c0 != 0)
    {
        object->unknown0a8 = 1;
        object->unknown0b2 = 1;
        for (uint32_t index = 0; index < object->count; ++index)
        {
            ArrayElement* element = object->elements[index];
            element->unknown020->unknown168(0);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1407e01e0

// @f4 0x1407e0260
namespace f4m_1407e0260 {
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long m_uiRefCount;
  void DecRefCount() {
    uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *operator->() const { return m_pObject; }
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](uint32_t i) { return static_cast<T *>(data)[i]; }
  __forceinline void Clear(bool abFreeMemory) {
    if (data) {
      T *p = static_cast<T *>(data);
      uint32_t n = size;
      for (uint32_t i = 0; i < n; ++i)
        p[i].~T();
      Deallocate();
      size = 0;
    }
  }
};

class NiAVObject : public NiRefObject {
public:
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual void Slot0A();
  virtual void Slot0B();
  virtual void Slot0C();
  virtual void Slot0D();
  virtual void Slot0E();
  virtual void Slot0F();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot1A();
  virtual void Slot1B();
  virtual void Slot1C();
  virtual void Slot1D();
  virtual void Slot1E();
  virtual void Slot1F();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual void Slot27();
  virtual void Slot28();
  virtual void Slot29();
  virtual void Slot2A();
  virtual void Slot2B();
  virtual void Slot2C();
  virtual void SetAppCulled(bool abAppCulled);
};

class TESWaterObject : public NiRefObject {
public:
  char pad10[0x10];
  NiPointer<NiAVObject> spWaterGeometry;  // +0x20
};
class TESWaterReflections : public NiRefObject {};
class TESWaterNormals : public NiRefObject {};
class TESWaterDisplacement : public NiRefObject {};

extern bool DAT_1438c8270;

class TESWaterSystem {
public:
  void *vtbl;
  void *pTag;
  int iAccumulationCount;
  int iGlobalGetWaterGeometryCount;
  BSTArray<NiPointer<TESWaterObject> > WaterObjects;
  BSTArray<NiPointer<TESWaterReflections> > WaterReflections;
  BSTArray<NiPointer<TESWaterNormals> > WaterNormals;
  BSTArray<NiPointer<TESWaterDisplacement> > WaterDisplacements;
  char pad78[0xa8 - 0x78];
  bool bWaterEnabled;
  int iLODWaterObjects;
  bool bUnderWater;
  bool bPartiallyUnderWater;
  bool bWaterVisible;
  char padb3[0xc8 - 0xb3];
  int iActiveWaterGroups;

  bool DisableWaterSystem(bool abFreeMemory, bool abFinal);
};

// src: PC_PDB_2019 0x1407e0260
bool TESWaterSystem::DisableWaterSystem(bool abFreeMemory, bool abFinal) {
  if (bWaterEnabled) {
    bWaterEnabled = false;
    DAT_1438c8270 = false;
    if (abFreeMemory && abFinal) {
      WaterObjects.Clear(true);
      WaterReflections.Clear(true);
      WaterDisplacements.Clear(true);
    }
    iActiveWaterGroups = 0;
    if (!abFinal) {
      bWaterVisible = false;
      for (uint32_t i = 0; i < WaterObjects.size; ++i)
        WaterObjects[i]->spWaterGeometry->SetAppCulled(true);
    }
    bWaterEnabled = false;
  }
  return bWaterEnabled;
}
}   // namespace f4m_1407e0260

// @f4 0x1407e03f0
namespace f4m_1407e03f0 {
extern void* DAT_145a57a20;
extern bool DAT_146732cf8;
void FUN_1407d3f20(void*, bool);
struct Ctrl {
    char pad[0xb0]; bool enabled; char pad2[7]; float value;
    void FUN_1407e03f0(bool enable, float v);
};
void Ctrl::FUN_1407e03f0(bool enable, float v) {
    if (enable) value = v;
    if (enable != enabled) FUN_1407d3f20(DAT_145a57a20, enable);
    enabled = enable;
    DAT_146732cf8 = enable;
}
}   // namespace f4m_1407e03f0

// @f4 0x1407e0460
namespace f4m_1407e0460 {
// Same code as 0x1400e33f0 (matched). Original name unknown.

extern void* DAT_1458d0ab0;
void FUN_1407dd210(void*, void*);

void FUN_1407e0460(void* apArg1)
{
    FUN_1407dd210(DAT_1458d0ab0, apArg1);
}
}   // namespace f4m_1407e0460

// @f4 0x1407e0480
namespace f4m_1407e0480 {
struct Point2
{
    float x;
    float y;

    Point2() {}
    Point2(float x, float y) : x(x), y(y) {}
};

struct WorldOrigin
{
    uint8_t unk00[0xd0];
    Point2 position;
};

struct UpdateContext
{
    uint8_t unk00[0xcc];
    uint32_t pendingUpdates;
};

struct PointArray : BSTArrayHeapAllocator, BSTArrayBase
{
    inline void Append(const Point2& point)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(this);
        uint32_t slotIndex = AddUninitialized(reserve, capacity, sizeof(Point2));
        Point2* slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<Point2*>(data) + slotIndex))
            *slot = point;
    }
};

extern bool DAT_14374a890;
extern float DAT_14374a7d0;
extern WorldOrigin* DAT_145aa4388;
extern PointArray DAT_146732d90;
extern PointArray DAT_146732da8;

// Records the start and the far corner of an area around position at the two
// points queued for the next update, unless position is outside the current
// world origin's radius.
void FUN_1407e0480(UpdateContext* context, const Point2& position, float extent)
{
    if (!DAT_14374a890)
        return;

    Point2 origin;
    origin = Point2(DAT_145aa4388->position.x, DAT_145aa4388->position.y);
    const float deltaY = origin.y - position.y;
    const float deltaX = origin.x - position.x;
    if (deltaX * deltaX + deltaY * deltaY > DAT_14374a7d0 * DAT_14374a7d0)
        return;

    context->pendingUpdates = 0;
    const WorldOrigin* world = DAT_145aa4388;
    const float startX = (position.x - world->position.x - (-512.0f)) * 0.0009765625f - 0.5f;
    const float startY = (position.y - world->position.y - (-512.0f)) * 0.0009765625f - 0.5f;
    const float halfExtent = extent * 0.5f;
    Point2 end(halfExtent + startX, halfExtent + startY);
    Point2 start(startX, startY);
    DAT_146732d90.Append(end);
    DAT_146732da8.Append(start);
}
}   // namespace f4m_1407e0480

// @f4 0x1407e0980
namespace f4m_1407e0980 {
struct Cls_1407e0980 {
    uint8_t unk00[0x28];
    uint8_t flags28;
    uint8_t unk29[0x7];
    void* unk30;
    uint8_t unk38[0x28];
    void** data60;
    uint8_t unk68[0x8];
    uint32_t count70;
};

extern "C" void FUN_1407e0980(Cls_1407e0980* self)
{
    uint32_t i = 0;
    if (self->count70 > 0) {
        do {
            void* item = self->data60[i];
            void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(item) + 0x30);
            void** vtbl = *reinterpret_cast<void***>(obj);
            typedef void (*Fn)(void*, uint8_t);
            reinterpret_cast<Fn>(vtbl[0x168 / 8])(obj, 1);
            reinterpret_cast<uint8_t*>(item)[0x28] &= 0xFE;
            ++i;
        } while (i < self->count70);
    }
}
}   // namespace f4m_1407e0980

// @f4 0x1407e09e0
namespace f4m_1407e09e0 {
struct Item
{
    uint8_t unknown000[0x24];
    uint32_t unknown024;
};

struct Container
{
    uint8_t unknown000[0x60];
    Item** items;
    uint8_t unknown068[0x8];
    uint32_t count;
};

extern uint32_t DAT_145a57a94;

void FUN_1407e09e0(Container* object)
{
    uint32_t index = 0;
    DAT_145a57a94 = 0;
    if (object->count > index)
    {
        do
        {
            Item* item = object->items[index];
            item->unknown024 = 0;
            ++index;
        } while (index < object->count);
    }
}
}   // namespace f4m_1407e09e0

// @f4 0x1407e0b70
namespace f4m_1407e0b70 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *apInstanceBuffer,
                          unsigned *apuiInitFence) throw();
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize,
                           unsigned auiAlignment,
                           bool abAlignmentRequired) throw();

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() {
    _InterlockedIncrement(reinterpret_cast<long *>(&m_uiRefCount));
  }
  void DecRefCount() throw() {
    unsigned newRefCount =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (newRefCount == 0)
      DeleteThis();
  }
  unsigned m_uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer &operator=(T *p) throw() {
    if (m_pObject != p) {
      T *old = m_pObject;
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return m_pObject; }
  T *operator->() const throw() { return m_pObject; }
  T *m_pObject;
};

class NiCloningProcess;
class NiObject : public NiRefObject {};
extern NiObject *FUN_141b94be0(NiObject *self, NiCloningProcess &kCloning) throw();



class NiUpdateData {
public:
  NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
};

class NiProperty : public NiObject {};
class BSShaderProperty : public NiProperty {
public:
  char propertyData[0x70 - 0x10];
  unsigned flags;
};
class BSWaterShaderProperty : public BSShaderProperty {
public:
  char waterData[0xc0 - 0x78];
  BSWaterShaderProperty() throw();
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
  }
};

class BSGeometry;
class NiAVObject;
struct NiAVObjectMethods {
  const void *m00[8];
  BSGeometry *(*IsGeometry)(NiAVObject *);
  const void *m09[49];
  void (*AttachChild)(NiAVObject *, NiAVObject *, bool);
};

class NiAVObject : public NiObject {
public:
  char objectData[0x60 - 0x10];
  NiPoint3 kLocalTranslate;
  const NiAVObjectMethods *Methods() const {
    return *reinterpret_cast<const NiAVObjectMethods *const *>(this);
  }
  BSGeometry *IsGeometry() { return Methods()->IsGeometry(this); }
  void AttachChild(NiAVObject *apChild, bool abFirstAvail) {
    Methods()->AttachChild(this, apChild, abFirstAvail);
  }
};
extern void FUN_141ba3be0(NiAVObject *self, NiUpdateData &arData) throw();

class BSGeometry : public NiAVObject {
public:
  char geometryData[0x128 - 0x70];
  NiPointer<BSShaderProperty> spShaderProperty;
  NiPointer<NiProperty> spProperties[2];
};

extern void FUN_1401952f0(void *table) throw();
extern void FUN_140195230(void *table) throw();

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end) throw()
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase() throw();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) throw() : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() throw() {
  FUN_140195230(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() throw() {
  FUN_1401952f0(this);
}

extern const unsigned char DAT_1436d8ca8[];
extern const unsigned char DAT_1436d8cac[];
extern unsigned DAT_145c08ea0;
extern unsigned char DAT_1438488fc;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor) throw()
      : m_kCloneMap(DAT_1436d8ca8), m_kProcessMap(DAT_1436d8cac),
        m_eCopyType(DAT_145c08ea0), m_cAppendChar(DAT_1438488fc) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

class TESWaterSystem {
public:
  char pad00[0x88];
  NiPointer<NiAVObject> spWaterRoot;
  char pad90[0x120 - 0x90];
  NiPointer<NiAVObject> spDefaultDisplacementWaterObject;
  NiAVObject *CreateDisplacementGeometry(const NiPoint3 &arInitialPosition);
};

// src: PC_PDB_2019 0x1407e0b70
NiAVObject *TESWaterSystem::CreateDisplacementGeometry(const NiPoint3 &arInitialPosition) {
  NiAVObject *pdisplacement = 0;
  if (spDefaultDisplacementWaterObject) {
    {
      NiCloningProcess cloneData(1.0f);
      pdisplacement = static_cast<NiAVObject *>(
          FUN_141b94be0(spDefaultDisplacementWaterObject, cloneData));
    }
    if (pdisplacement) {
      NiAVObject *pwaterRoot = spWaterRoot;
      pdisplacement->kLocalTranslate = arInitialPosition;
      pwaterRoot->AttachChild(pdisplacement, true);
      BSGeometry *pgeometry = static_cast<BSGeometry *>(pdisplacement);
      BSShaderProperty *pshader = static_cast<BSShaderProperty *>(
          pdisplacement->IsGeometry()
              ? static_cast<NiProperty *>(pdisplacement->IsGeometry()->spProperties[1])
              : 0);
      if (!pshader) {
        pshader = new BSWaterShaderProperty;
        pgeometry->spShaderProperty = pshader;
      }
      pshader->flags |= 1;
      NiUpdateData UpdateData;
      FUN_141ba3be0(pdisplacement, UpdateData);
    }
  }
  return pdisplacement;
}
}   // namespace f4m_1407e0b70

// @f4 0x1407e0d80
namespace f4m_1407e0d80 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" uint32_t DAT_145b02960;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 DAT_142db9ea0;
extern "C" const __m128 DAT_142db9eb0;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_140060f60 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1407e0d80
void convexVsConvex_1407e0d80(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(DAT_142db9eb0, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(DAT_142db9ea0, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_140060f60
}   // namespace f4m_1407e0d80
