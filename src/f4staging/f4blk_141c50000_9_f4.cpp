// src/f4staging/f4blk_141c50000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x141c59160
namespace f4m_141c59160 {
class NiObject : public NiRefObject {};
class BSTriShape : public NiObject {};
extern void FUN_141b10830(unsigned &crc, unsigned __int64 data, unsigned initialValue);
class NiCloningProcess {
public:
  struct Node {
    NiObject *key;
    NiObject *value;
    Node *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Node *sentinel;
  void *allocStorage;
  Node *entries;

  Node *Find(NiObject *const &key) const {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key), 0);
    Node *found = 0;
    if (entries) {
      Node *node = entries + (hash & (capacity - 1));
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Lookup(NiObject *const &key, NiObject *&value) const {
    Node *found = Find(key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  bool operator==(const NiPointer &rhs) const { return m_pObject == rhs.m_pObject; }
  NiPointer &operator=(const NiPointer &rhs) {
    T *object = rhs.m_pObject;
    T *old = m_pObject;
    if (old != object) {
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
template <class T> class NiTNewInterface {};
template <class T, class Allocator> class NiTArray {
public:
  virtual ~NiTArray();
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
  void SetSize(unsigned);
};

typedef NiPointer<BSTriShape> ShapePointer;
typedef NiTNewInterface<ShapePointer> ShapeAllocator;
extern ShapePointer DAT_145c0bd78;
extern unsigned DAT_145c0bd80;
extern void FUN_142bfe240();

// SetAt receives the array as its first argument and the shape reference as its third.
// @f4-second-body 0x141c5c050
void FUN_141c5c050(NiTArray<ShapePointer, ShapeAllocator> *slots, unsigned index,
                   const ShapePointer &element) {
  if (!(DAT_145c0bd80 & 1)) {
    DAT_145c0bd80 |= 1;
    DAT_145c0bd78.m_pObject = 0;
    atexit(FUN_142bfe240);
  }
  if (index >= slots->m_usSize) {
    slots->m_usSize = static_cast<unsigned short>(index + 1);
    if (!(element == DAT_145c0bd78))
      ++slots->m_usESize;
  } else if (!(element == DAT_145c0bd78)) {
    if (slots->m_pBase[index] == DAT_145c0bd78)
      ++slots->m_usESize;
  } else if (!(slots->m_pBase[index] == DAT_145c0bd78)) {
    --slots->m_usESize;
  }
  slots->m_pBase[index] = element;
}

// AddFirstEmpty receives the array and borrows the shape reference throughout insertion.
// @f4-second-body 0x141c5b900
unsigned FUN_141c5b900(NiTArray<ShapePointer, ShapeAllocator> *slots, const ShapePointer &element) {
  if (element == 0)
    return ~0u;
  for (unsigned short i = 0; i < slots->m_usSize; ++i) {
    if (slots->m_pBase[i] == 0) {
      slots->m_pBase[i] = element;
      ++slots->m_usESize;
      return i;
    }
  }
  unsigned index = slots->m_usSize;
  if (index >= slots->m_usMaxSize)
    slots->SetSize(index + slots->m_usGrowBy);
  FUN_141c5c050(slots, index, element);
  return index;
}

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};
class NiPSysModifier : public NiObject {
public:
  virtual void ProcessClone(NiCloningProcess &);
};
class NiPSysEmitter : public NiPSysModifier {
  char emitterParameters[0x70 - sizeof(NiPSysModifier)];
};
class NiPSysMeshEmitter : public NiPSysEmitter {
  typedef BSTArray<float, BSTArrayHeapAllocator> FloatArray;
  FloatArray GeomAreaCDF;
  BSTArray<FloatArray, BSTArrayHeapAllocator> TriangleAreaCDF;
  bool bGeomListChanged;
  float fSurfaceArea;
  bool bUseEmitterSizeAdjustments;
  NiTObjectArray<NiPointer<BSTriShape>> m_kGeomEmitterArray;

  void AddGeometryEmitter(BSTriShape *shape) {
    if (shape) {
      FUN_141c5b900(&m_kGeomEmitterArray, shape);
      bGeomListChanged = true;
    }
  }

public:
  virtual void ProcessClone(NiCloningProcess &kCloning);
};

// src: PC_PDB_2019 0x141c59160
void NiPSysMeshEmitter::ProcessClone(NiCloningProcess &kCloning) {
  NiPSysModifier::ProcessClone(kCloning);
  NiObject *clone = 0;
  kCloning.Lookup(this, clone);
  NiPSysMeshEmitter *dest = static_cast<NiPSysMeshEmitter *>(clone);
  const NiTObjectArray<NiPointer<BSTriShape>> &shapes = m_kGeomEmitterArray;
  for (unsigned i = 0; i < shapes.m_usESize; ++i) {
    BSTriShape *shape = i < shapes.m_usESize ? shapes.m_pBase[i].m_pObject : 0;
    if (shape) {
      NiObject *clonedShape;
      if (kCloning.Lookup(shape, clonedShape))
        dest->AddGeometryEmitter(static_cast<BSTriShape *>(clonedShape));
      else
        dest->AddGeometryEmitter(shape);
    }
  }
}
}   // namespace f4m_141c59160

// @f4 0x141c592d0
namespace f4m_141c592d0 {
void FUN_141b10fd0(BSTArrayHeapAllocator& allocator);
void FUN_141b10d00(BSTArrayBase& array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {
        FUN_141b10fd0(*this);
        FUN_141b10d00(*reinterpret_cast<BSTArrayBase*>(&size));
    }
    ~BSTArray();
};

class NiObject : public NiRefObject {};
class NiParticleSystem;

class NiPSysModifier : public NiObject {
    BSFixedString m_kName;
    uint32_t m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiColorA {
    float r, g, b, a;
};

class NiPSysEmitter : public NiPSysModifier {
public:
    NiPSysEmitter();

private:
    float m_fSpeed;
    float m_fSpeedVar;
    float m_fDeclination;
    float m_fDeclinationVar;
    float m_fPlanarAngle;
    float m_fPlanarAngleVar;
    float m_fInitialRadius;
    NiColorA m_kInitialColor;
    float m_fLifeSpan;
    float m_fLifeSpanVar;
    float m_fRadiusVar;
    float m_fInitialRotationAngle;
    float m_fInitialRotationAngleVar;
};

class BSTriShape;
class NiGeometry;

template <class T>
class NiPointer {
    T* m_pObject;
};

template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
};

template <class T, class Allocator>
class NiTArray {
public:
    NiTArray(unsigned int initialSize, unsigned int growBy)
        : m_usMaxSize(static_cast<unsigned short>(initialSize)),
          m_usGrowBy(static_cast<unsigned short>(growBy)) {
        m_usSize = m_usESize = 0;
        m_pBase = m_usMaxSize ? Allocator::Allocate(m_usMaxSize) : nullptr;
    }
    virtual ~NiTArray();

private:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {
public:
    NiTObjectArray(unsigned int initialSize, unsigned int growBy)
        : NiTArray<T, NiTNewInterface<T>>(initialSize, growBy) {}
    virtual ~NiTObjectArray();
};

extern const NiPoint3 DAT_1438487a0; // Unit vector along X.

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

private:
    float x, y, z;
};

class NiPSysMeshEmitter : public NiPSysEmitter {
protected:
    NiPSysMeshEmitter();

private:
    enum InitialVelocityType { VELOCITY_USE_NORMALS };
    enum MeshEmissionType { EMIT_FROM_VERTICES };

    BSTArray<float> GeomAreaCDF;
    BSTArray<BSTArray<float>> TriangleAreaCDF;
    bool bGeomListChanged;
    float fSurfaceArea;
    bool bUseEmitterSizeAdjustments;
    NiTObjectArray<NiPointer<BSTriShape>> m_kGeomEmitterArray;
    NiTObjectArray<NiPointer<NiGeometry>> m_kNiGeomEmitterArray;
    InitialVelocityType m_eInitVelocityType;
    MeshEmissionType m_eEmissionType;
    NiPoint3A m_kEmitAxis;
};

// src: PC_PDB_2019 0x141c592d0
NiPSysMeshEmitter::NiPSysMeshEmitter()
    : bUseEmitterSizeAdjustments(false), m_kGeomEmitterArray(1, 2), m_kNiGeomEmitterArray(0, 1),
      m_eInitVelocityType(VELOCITY_USE_NORMALS), m_eEmissionType(EMIT_FROM_VERTICES), m_kEmitAxis(DAT_1438487a0) {
    static_assert(sizeof(NiPSysEmitter) == 0x70, "NiPSysEmitter layout");
    static_assert(sizeof(NiPSysMeshEmitter) == 0x100, "NiPSysMeshEmitter layout");
}
}   // namespace f4m_141c592d0
