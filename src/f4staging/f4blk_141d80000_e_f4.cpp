// src/f4staging/f4blk_141d80000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141d8e160
namespace f4m_141d8e160 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct BSTObjectArenaScrapAllocBase {
  void *heap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(const iterator &it) : cur(it.cur), page(it.page) {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->entries + N) {
        page = page->next;
        if (page)
          cur = page->entries;
      }
    }
  };
  Page *head, **tailLink, *tail, *freePages;
  T *write, *read;
  unsigned count;
  BSTObjectArena()
      : head(0), tailLink(&head), tail(0), freePages(0), write(0), read(0),
        count(0) {}
  ~BSTObjectArena();
  T *EndCursor() {
    T *e = write;
    if (tail && e >= tail->entries + N) {
      Page *n = tail->next;
      if (n)
        e = n->entries;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return read == write ? iterator(EndCursor(), 0)
                         : iterator(head ? read : 0, head);
  }
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
class hkpConstraintData : public hkReferencedObject {
public:
  virtual int getType() const;
};
class hknpConstraint {
public:
  hknpBodyId m_bodyIdA, m_bodyIdB;
  hkpConstraintData *m_data;
  hknpConstraintId m_id;
  unsigned short m_immediateId;
  unsigned char m_flags, m_type;
  void *m_atoms;
  unsigned short m_sizeOfAtoms, m_sizeOfSchemas;
  unsigned char m_numSolverResults, m_numSolverElemTemps;
  unsigned short m_runtimeSize;
  void *m_runtime;
  hkUlong m_userData;
};

class hknpConstraintManager {
public:
  class Iterator {
  public:
    hknpConstraint *buffer;
    unsigned endIndex;
    hknpConstraintId id;
    Iterator(const hknpConstraintManager &) throw();
    const hknpConstraint &getConstraint() const { return buffer[id.value()]; }
    void next() {
      while (++id.m_value < endIndex)
        if (buffer[id.value()].m_bodyIdA.value() != 0x7fffffff)
          return;
      id.m_value = 0x7fffffff;
    }
  };
};
class hknpBSWorld {
public:
  char bodyAndMotionManagers[0x120];
  hknpConstraintManager m_constraintManager;
  char worldSystems[0x690 - 0x121];
  hknpThreadSafetyCheck m_threadSafetyCheck;
};
class NiAVObject;
class bhkNPCollisionObject {
public:
  hknpBodyId GetBodyId() const throw();
};
typedef BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>
    CollisionArena;
struct CollectObjects {
  CollisionArena *arena;
  explicit CollectObjects(CollisionArena *a) : arena(a) {}
};
extern void FUN_141d92600(NiAVObject *, const CollectObjects &) throw();
extern hknpBSWorld *FUN_141d7f880(const bhkNPCollisionObject *) throw();
extern bool FUN_141d80f50(const bhkNPCollisionObject *) throw();
extern void FUN_1414c06f0(hknpBSWorld *, unsigned, int) throw();
extern void FUN_141d6d850(hknpBSWorld *, const hknpBodyId *, int, int) throw();
extern bhkNPCollisionObject *FUN_141d7f280(const hknpBSWorld *,
                                           const hknpBodyId &) throw();
extern float FUN_141d805c0(const bhkNPCollisionObject *) throw();
extern bool FUN_141d804e0(bhkNPCollisionObject *, float) throw();
namespace bhkUtilFunctions {
namespace DetachCollisionObjectsMassMode {
enum Enum { RestoreMass };
}
// src: PC_PDB_2019 0x141d8e160
void DetachCollisionObjects(
    NiAVObject *apObject,
    DetachCollisionObjectsMassMode::Enum aeDetachCollisionObjectsMassMode) {
  CollisionArena collisionObjectsA;
  FUN_141d92600(apObject, CollectObjects(&collisionObjectsA));
  if (collisionObjectsA.count > 1) {
    hknpBSWorld *world = FUN_141d7f880(*collisionObjectsA.begin());
    hkLocalArray<hknpBodyId> bodiesToDetach(collisionObjectsA.count);
    for (auto object = collisionObjectsA.begin(), end = collisionObjectsA.end();
         object != end; ++object)
      if (FUN_141d80f50(*object))
        bodiesToDetach.pushBack((*object)->GetBodyId());
    if (bodiesToDetach.getSize() > 1) {
      world->m_threadSafetyCheck.acquireReadAccess();
      hknpConstraintManager::Iterator it(world->m_constraintManager);
      world->m_threadSafetyCheck.releaseReadAccess();
      for (; it.id.value() != 0x7fffffff; it.next()) {
        if (bodiesToDetach.indexOf(it.getConstraint().m_bodyIdA) != -1 &&
            bodiesToDetach.indexOf(it.getConstraint().m_bodyIdB) != -1)
          FUN_1414c06f0(world, it.id.value(), 1);
      }
      FUN_141d6d850(world, bodiesToDetach.begin(), bodiesToDetach.getSize(), 0);
      if (aeDetachCollisionObjectsMassMode ==
          DetachCollisionObjectsMassMode::RestoreMass) {
        for (auto body = bodiesToDetach.begin(), end = bodiesToDetach.end();
             body != end; ++body) {
          bhkNPCollisionObject *object = FUN_141d7f280(world, *body);
          if (object)
            FUN_141d804e0(object, FUN_141d805c0(object));
        }
      }
    }
  }
}
} // namespace bhkUtilFunctions
}   // namespace f4m_141d8e160

// @f4 0x141d8eae0
namespace f4m_141d8eae0 {
class hknpBSWorld;

struct hknpBodyId {
  hkUint32 m_value;
  bool operator==(const hknpBodyId &other) const { return m_value == other.m_value; }
  bool operator<=(const hknpBodyId &other) const { return m_value <= other.m_value; }
};

class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase();
  void *pArena;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned int auiSize) const;
};

template <class Key> class BSTScrapSet {
public:
  struct Entry {
    Key key;
  };
};

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

template <>
class BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, false>
    : public BSTObjectArenaScrapAlloc {
public:
  typedef BSTScrapSet<hknpBodyId>::Entry Entry;
  enum { Capacity = 8 };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned int size;
  };

  BSTBTreePolicy() : uiActiveEntry(0), uiAllocatedSize(Capacity), pRoot(0), pAvailNodes(0) {
    Node *root = static_cast<Node *>(Allocate(128));
    root->size = 0;
    root->children[0] = 0;
    pRoot = root;
  }
  ~BSTBTreePolicy();

  bool SetAtImpl(const hknpBodyId &arKey, const hknpBodyId &arValue);

  bool HasKey(const hknpBodyId &arKey) const {
    if (!pRoot)
      return false;
    Node *node = pRoot;
    do {
      const unsigned int size = node->size;
      unsigned int lo = 0, hi = size;
      while (lo < hi) {
        const unsigned int mid = (lo + hi) >> 1;
        if (arKey <= node->keys[mid].key)
          hi = mid;
        else
          lo = mid + 1;
      }
      if (hi < size && node->keys[hi].key == arKey)
        return true;
      node = node->children[hi];
    } while (node);
    return false;
  }

  unsigned int uiActiveEntry;
  unsigned int uiAllocatedSize;
  Node *pRoot;
  Node *pAvailNodes;
};

extern void FUN_141d90670(const hknpBSWorld &arWorld, hknpBodyId aBodyId,
                          hkArray<hknpBodyId, hkContainerHeapAllocator> &arAttachedAndConstrainedBodies);

namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8eae0
void GatherAttachedAndConstrainedSystemBodies(const hknpBSWorld &arWorld, hknpBodyId aBodyId,
                                              hkArray<hknpBodyId, hkContainerHeapAllocator> &arAttachedAndConstrainedBodies) {
  FUN_141d90670(arWorld, aBodyId, arAttachedAndConstrainedBodies);
  BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, false> processedBodies;
  processedBodies.SetAtImpl(aBodyId, aBodyId);
  bool bAdded;
  do {
    bAdded = false;
    for (int i = 0; i < arAttachedAndConstrainedBodies.getSize() && !bAdded; ++i) {
      if (!processedBodies.HasKey(arAttachedAndConstrainedBodies[i])) {
        FUN_141d90670(arWorld, arAttachedAndConstrainedBodies[i], arAttachedAndConstrainedBodies);
        processedBodies.SetAtImpl(arAttachedAndConstrainedBodies[i], arAttachedAndConstrainedBodies[i]);
        bAdded = true;
      }
    }
  } while (bAdded);
  const int index = arAttachedAndConstrainedBodies.indexOf(aBodyId);
  if (index != -1)
    arAttachedAndConstrainedBodies.removeAt(index);
}
}
}   // namespace f4m_141d8eae0

// @f4 0x141d8eca0
namespace f4m_141d8eca0 {
template <class T>
struct hkLocalArray : hkArray<T> {
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->begin())
            this->clear();
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    __forceinline void appendInstance(const T& instance)
    {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator().get(this), this, sizeof(T));
        ::new (reinterpret_cast<hkPlacementNewArg*>(this->m_data + this->m_size))
            T(instance.m_transform, instance.m_scale, instance.m_shape,
              instance.m_idA, instance.m_idB, instance.m_padding);
        ++this->m_size;
    }

    T* m_localMemory;
    int m_initialCapacity;
};

extern __declspec(align(16)) const float DAT_142e3ed00[4];

static inline float GetScaleComponent(const hkVector4f& scale)
{
    __m128 selected = _mm_and_ps(_mm_load_ps(DAT_142e3ed00), scale.m_quad);
    selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0x4e), selected);
    selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0xb1), selected);
    return _mm_cvtss_f32(selected);
}

class hknpShape;
class hknpConvexShape;
struct hknpShapeInstance;

void FUN_141659a30(hknpShapeInstance* self, const hknpShape* shape);  // hknpShapeInstance::setShape
void FUN_141659af0(hknpShapeInstance* self, const hkTransformf& transform);  // hknpShapeInstance::setTransform
// The scale mode is passed as a 32-bit zero for every instance.
void FUN_141659bc0(hknpShapeInstance* self, const hkVector4f& scale, int mode);  // hknpShapeInstance::setScale
void* FUN_1416550c0(void* dst, int value, int n);  // fill

class hknpShape : public hkReferencedObject {
public:
    struct MassConfig;
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb() const;
    virtual const void* getMutationSignals() const;

    inline const hknpConvexShape* asConvexShape() const { return (m_flags & 1) ? reinterpret_cast<const hknpConvexShape*>(this) : 0; }
    inline const hknpConvexShape* asConvexPolytopeShape() const { return (m_flags & 2) ? reinterpret_cast<const hknpConvexShape*>(this) : 0; }

    unsigned short m_flags;
    float m_convexRadius;
    unsigned char m_pad[0x18];
};

class hknpConvexShape : public hknpShape {
public:
    struct Vertices {
        unsigned short m_size;
        unsigned short m_offset;
        const hkVector4f* begin() const
        {
            return reinterpret_cast<const hkVector4f*>(reinterpret_cast<hkUlong>(this) + m_offset);
        }
    } m_vertices;
};

class hknpSphereShape : public hknpConvexShape {};

class hknpMaskedShape : public hknpShape {
public:
    const hknpShape* m_childShape;
};

class hknpScaledConvexShape : public hknpShape {
public:
    const hknpShape* m_childShape;
    hkVector4f m_scale;
};

extern const hkTransformf DAT_143828620;
extern const hkVector4f DAT_143828480;

struct hknpShapeInstance {
    __forceinline hknpShapeInstance() : m_shape(0), m_idA(0xffff), m_idB(0xffff)
    {
        m_transform = DAT_143828620;
        m_transform.getColumn(0).m_quad.m128_u32[3] = 0x3f000040;
        m_scale = DAT_143828480;
        FUN_1416550c0(&m_padding, 0, sizeof(m_padding));
    }

    hknpShapeInstance(const hknpShapeInstance& other);

    struct InstanceData {
        unsigned char m_prefix[4];
        unsigned char m_isFree;
        unsigned char m_tail[25];
    };
    __forceinline hknpShapeInstance(const hkTransformf& transform, const hkVector4f& scale,
                                  const hkRefPtr<hknpShape>& shape, const unsigned short& idA,
                                  const unsigned short& idB, const InstanceData& padding)
        : m_transform(transform), m_scale(scale), m_shape(shape), m_idA(idA), m_idB(idB), m_padding(padding)
    {
    }

    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<hknpShape> m_shape;
    unsigned short m_idA;
    unsigned short m_idB;
    InstanceData m_padding;
};

class hknpCompoundShape : public hknpShape {
public:
    unsigned char m_pad2[0x30];
    hkArray<hknpShapeInstance> m_elements;
};

struct hknpCompoundShapeCinfo {
    unsigned char m_prefix[0x10];
    bool m_hasMutationSignals;
    unsigned char m_tail[0x1f];
};

// The allocation address goes in first. The shape constructor calls supply the return pointer directly.
hknpShape* FUN_1416e2a70(void* self, const hknpConvexShape* shape, const hkVector4f& scale, int mode);  // hknpScaledConvexShape
hknpShape* FUN_141e14310(void* self, const hknpShape* shape);  // hknpMaskedShape
void FUN_141659fa0(hknpCompoundShapeCinfo* self, const hknpShapeInstance* instances, int num, const hknpShape::MassConfig* massConfig);  // hknpCompoundShapeCinfo
hknpShape* FUN_141e14020(void* self, const hknpCompoundShapeCinfo& cinfo);  // hknpStaticCompoundShape
hknpShape* FUN_14165c4a0(void* self, const hknpCompoundShapeCinfo& cinfo);  // hknpDynamicCompoundShape
hknpSphereShape* FUN_141578260(const hkVector4f& center, float radius);  // createSphereShape

static inline void* HeapAlloc(int numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(numBytes); }

struct InstanceIterator {
    InstanceIterator(const hknpCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
    void next()
    {
        const int max = m_shape.m_elements.getSize();
        while (++m_index < max) {
            if (m_shape.m_elements[(short)m_index].m_padding.m_isFree == 0)
                return;
        }
        m_index = -1;
    }
    bool isValid() const { return m_index != -1; }
    const hknpShapeInstance& getValue() const { return m_shape.m_elements[(short)m_index]; }

    const hknpCompoundShape& m_shape;
    int m_index;
};

namespace bhkUtilFunctions {
hknpShape* ScaleShape(const hknpShape& arOldShape, const hkVector4f& aScale);
}

// src: PC_PDB_2019 0x141d8eca0
hknpShape* bhkUtilFunctions::ScaleShape(const hknpShape& arOldShape, const hkVector4f& aScale)
{
    int type = arOldShape.getType();
    hknpShape* newShape = 0;
    if (type == 11) {
        const hknpScaledConvexShape& scaled = static_cast<const hknpScaledConvexShape&>(arOldShape);
        hkVector4f newScale;
        newScale.setMul(scaled.m_scale, aScale);
        void* mem = HeapAlloc(0x70);
        newShape = mem ? FUN_1416e2a70(mem, scaled.m_childShape->asConvexShape(), newScale, 0) : 0;
    } else if (arOldShape.m_flags & 1) {
        if (type == 2) {
            const hknpConvexShape& convex = static_cast<const hknpConvexShape&>(arOldShape);
            const hkVector4f* vertices = convex.m_vertices.begin();
            float radius = GetScaleComponent(aScale) * convex.m_convexRadius;
            newShape = FUN_141578260(*vertices, radius);
        } else {
            void* mem = HeapAlloc(0x70);
            newShape = mem ? FUN_1416e2a70(mem, arOldShape.asConvexShape(), aScale, 0) : 0;
        }
    } else if (arOldShape.m_flags & 2) {
        void* mem = HeapAlloc(0x70);
        newShape = mem ? FUN_1416e2a70(mem, arOldShape.asConvexPolytopeShape(), aScale, 0) : 0;
    } else if (type == 12) {
        const hknpMaskedShape& masked = static_cast<const hknpMaskedShape&>(arOldShape);
        newShape = ScaleShape(*masked.m_childShape, aScale);
        void* mem = HeapAlloc(0x70);
        newShape = mem ? FUN_141e14310(mem, newShape) : 0;
    } else if (type == 5) {
        hknpShapeInstance instance;
        FUN_141659a30(&instance, &arOldShape);
        FUN_141659af0(&instance, DAT_143828620);
        FUN_141659bc0(&instance, aScale, 0);
        hknpCompoundShapeCinfo csCinfo;
        FUN_141659fa0(&csCinfo, &instance, 1, 0);
        void* mem = HeapAlloc(0xd0);
        newShape = mem ? FUN_141e14020(mem, csCinfo) : 0;
    } else if (type == 7 || type == 8) {
        bool isDynamic = type == 8;
        hkLocalArray<hknpShapeInstance> scaledInstanceA(10);
        const hknpCompoundShape& compound = static_cast<const hknpCompoundShape&>(arOldShape);
        for (InstanceIterator it(compound); it.isValid(); it.next()) {
            const hknpShapeInstance& instance = it.getValue();
            hknpShapeInstance scaledInst(instance);
            const hkMxVectorf<1> origin(scaledInst.m_transform.getTranslation());
            hkVector4f factors;
            factors.setMul(instance.m_scale, aScale);
            const hkMxVectorf<1> newScale(factors);
            hkTransformf scaledTransf = scaledInst.m_transform;
            hkMxVectorf<1> translation;
            translation.setMul(newScale, origin);
            scaledTransf.setTranslation(translation.getVector<0>());
            FUN_141659af0(&scaledInst, scaledTransf);
            FUN_141659bc0(&scaledInst, newScale.getVector<0>(), 0);
            scaledInstanceA.appendInstance(scaledInst);
        }
        hknpCompoundShapeCinfo csCinfo;
        FUN_141659fa0(&csCinfo, scaledInstanceA.begin(), scaledInstanceA.getSize(), 0);
        csCinfo.m_hasMutationSignals = arOldShape.getMutationSignals() != 0;
        void* mem = HeapAlloc(0xd0);
        if (isDynamic) {
            newShape = mem ? FUN_14165c4a0(mem, csCinfo) : 0;
        } else {
            newShape = mem ? FUN_141e14020(mem, csCinfo) : 0;
        }
    }
    return newShape;
}
}   // namespace f4m_141d8eca0
