// src/f4staging/f4blk_1419b0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419b11b0
namespace f4m_1419b11b0 {
// src: PC_PDB_2019 0x1419b11b0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkbProceduralBlenderGenerator : public hkReferencedObject {
public:
    virtual ~hkbProceduralBlenderGenerator();
    uint8_t unk10[0x88];
};

struct Elem16 {
    uint8_t b[16];
};

class hkbParametricMotionGenerator : public hkbProceduralBlenderGenerator {
private:
    virtual void cleanup();
public:
    virtual ~hkbParametricMotionGenerator();
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk98; // +0x98
    uint8_t unkA8[0x30];                               // +0xa8
    hkPodArray<Elem16> m_unkD8;                        // +0xd8
};

hkbParametricMotionGenerator::~hkbParametricMotionGenerator() {
    cleanup();
}
}   // namespace f4m_1419b11b0

// @f4 0x1419b1520
namespace f4m_1419b1520 {
class hkbContext;
class hkbCharacter;

struct ErrString {
  const char *m_stringAndFlag;
};
extern void FUN_1414b0100(ErrString *self) throw();
extern void FUN_1414b01c0(ErrString *self) throw();
struct LocalErrString : ErrString {
  __forceinline LocalErrString() throw() { FUN_1414b0100(this); }
  __forceinline ~LocalErrString() throw() { FUN_1414b01c0(this); }
};

class hkbNode : public hkReferencedObject {
public:
  virtual void pad0();
  virtual void pad1();
  virtual void pad2();
  virtual void activate(const hkbContext &);
  virtual void update(const hkbContext &, float);
  virtual void handleEvent(const hkbContext &, int);
  virtual void deactivate(const hkbContext &);
  virtual int getMaxNumChildren(int);
  virtual void getChildren(int, void *);
  virtual bool isValid(const hkbCharacter *, ErrString &) const;
  __forceinline bool isValidNT(const hkbCharacter *c, ErrString &e) const throw() { return isValid(c, e); }
  __forceinline void activateNT(const hkbContext &x) throw() { activate(x); }
  __forceinline void deactivateNT(const hkbContext &x) throw() { deactivate(x); }
  virtual void precompute(const hkbContext &);
};

class hkaAnimatedReferenceFrame {
public:
  virtual void pad0();
  virtual void pad1();
  virtual void pad2();
  virtual void pad3();
  virtual void pad4();
  virtual void pad5();
  virtual void pad6();
  virtual void getMotion(hkVector4f &motionOut) const;
  __forceinline void getMotionNT(hkVector4f &m) const throw() { getMotion(m); }
  char m_pad[8];
  signed char m_frameType;
};

class hkaAnimation {
public:
  char m_pad[0x14];
  float m_duration;
  char m_pad2[8];
  hkaAnimatedReferenceFrame *m_extractedMotion;
};

class hkaAnimationBinding {
public:
  char m_pad[0x18];
  hkaAnimation *m_animation;
};

class hkaDefaultAnimationControl {
public:
  char m_pad[0x38];
  hkaAnimationBinding *m_binding;
};

class hkbGenerator : public hkbNode {};

class hkbClipGenerator : public hkbGenerator {
public:
  char m_pad0[0x33];
  unsigned char m_type;
  char m_pad1[0x8c];
  hkaDefaultAnimationControl *m_animationControl;
  char m_pad2[0x10];
  void *m_binding;
};

struct hkGeometry : public hkReferencedObject {
  hkArray<hkVector4f> m_vertices;
  struct Triangle {
    int m_a, m_b, m_c, m_material;
  };
  hkArray<Triangle> m_triangles;
};

static __forceinline hkGeometry *newGeometry() throw() { return new hkGeometry(); }

class hkbParametricMotionTriangulator {
public:
  static void triangulate(const hkVector4f *points, int numPoints, hkGeometry &geometryOut, hkAabb &outParamsDomain,
                          hkArray<int> &outHullIndices) throw();
};

class hkbProceduralBlenderGenerator : public hkbGenerator {
public:
  char m_pad[0x88];
  virtual void precompute(const hkbContext &context);
  __forceinline void basePrecompute(const hkbContext &context) throw() { hkbProceduralBlenderGenerator::precompute(context); }
};

class hkbParametricMotionGenerator : public hkbProceduralBlenderGenerator {
public:
  virtual void precompute(const hkbContext &context);

protected:
  void paramToAnimationSpace(const hkVector4f &inMotionSpaceParam, hkVector4f &outAnimSpacePt) const throw();

public:
  hkArray<hkRefPtr<hkbGenerator> > m_generators;
  float m_xAxisParameterValue;
  float m_yAxisParameterValue;
  hkAabb m_paramsDomain;
  hkGeometry *m_animationSpace;
  hkArray<hkSimdFloat32> m_clipDurations;
};

// src: PC_PDB_2019 0x1419b1520
void hkbParametricMotionGenerator::precompute(const hkbContext &context) {
  basePrecompute(context);
  LocalErrString errorString;
  if (m_animationSpace != 0 || !isValidNT(0, errorString))
    return;
  const int numGenerators = m_generators.getSize();
  m_clipDurations.expandBy(numGenerators);
  hkArray<hkVector4f> points;
  hkVector4f motion;
  for (int i = 0; i < numGenerators; i++) {
    hkbClipGenerator *clip = static_cast<hkbClipGenerator *>(m_generators[i].val());
    if (clip->m_type == 4) {
      bool activated = false;
      if (clip->m_binding == 0) {
        clip->activateNT(context);
        activated = true;
      }
      hkaAnimation *animation = clip->m_animationControl->m_binding->m_animation;
      m_clipDurations[i].setFromFloat(animation->m_duration);
      hkaAnimatedReferenceFrame *frame = animation->m_extractedMotion;
      if (frame && frame->m_frameType == 2) {
        frame->getMotionNT(motion);
        hkVector4f &point = points.expandOne();
        point.setZero();
        paramToAnimationSpace(motion, point);
        point.setInt24W(i);
      }
      if (activated)
        clip->deactivateNT(context);
    }
  }
  if (points.getSize() < 3)
    return;
  m_animationSpace = newGeometry();
  hkArray<int> hullIndices;
  hkbParametricMotionTriangulator::triangulate(points.begin(), points.getSize(), *m_animationSpace,
                                               m_paramsDomain, hullIndices);
}
}   // namespace f4m_1419b1520

// @f4 0x1419b18a0
namespace f4m_1419b18a0 {
class hkbGenerator : public hkReferencedObject {};
class hkbBlenderGenerator;
class hkbProceduralBlenderGenerator {
protected:
    struct Dispatch {
        void* nodeMethods[33];
        void (*cleanup)(hkbProceduralBlenderGenerator*);
    };
    const Dispatch* methods;
    char generatorState[128];
    hkbBlenderGenerator* m_blender;
    hkbBlenderGenerator* getBlender() const;
    void setBlender(hkbBlenderGenerator*);
};
struct hkGeometry : public hkReferencedObject {
    hkArray<hkVector4f> m_vertices;
    struct Triangle { int m_a, m_b, m_c, m_material; };
    hkArray<Triangle> m_triangles;
    hkGeometry(const hkGeometry&);
};
class hkbParametricMotionGenerator : public hkbProceduralBlenderGenerator {
    signed char m_motionSpace;
    hkArray<hkRefPtr<hkbGenerator> > m_generators;
    float m_xAxisParameterValue, m_yAxisParameterValue;
    hkAabb m_paramsDomain;
    hkGeometry* m_animationSpace;
    hkArray<hkSimdFloat32> m_clipDurations;
public:
    void copyNode(const hkbParametricMotionGenerator&, bool);
};

// src: PC_PDB_2019 0x1419b18a0
void hkbParametricMotionGenerator::copyNode(const hkbParametricMotionGenerator& gen, bool shouldCleanup) {
    if (shouldCleanup) methods->cleanup(this);
    m_motionSpace = gen.m_motionSpace;
    m_xAxisParameterValue = gen.m_xAxisParameterValue;
    m_yAxisParameterValue = gen.m_yAxisParameterValue;
    setBlender(gen.getBlender());
    m_paramsDomain = gen.m_paramsDomain;
    m_animationSpace = 0;
    m_generators = gen.m_generators;
    if (gen.m_animationSpace) m_animationSpace = new hkGeometry(*gen.m_animationSpace);
    m_clipDurations = gen.m_clipDurations;
}
}   // namespace f4m_1419b18a0
