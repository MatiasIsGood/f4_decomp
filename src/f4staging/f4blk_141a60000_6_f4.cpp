// src/f4staging/f4blk_141a60000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a66840
namespace f4m_141a66840 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4c8;
inline hkMemoryAllocator &getTempAllocator() { return DAT_14382a4c8; }

class hkbNode;
class StringBuf;
extern StringBuf &FUN_14175c4f0(StringBuf *self, const char *s0, const char *s1, const char *s2, const char *s3,
                                const char *s4, const char *s5);
extern void *FUN_1414b01e0(void *self, const char *string);

class StringBuf {
public:
  StringBuf() {
    m_data = m_inplace;
    m_capacityAndFlags = 0x80000080;
    m_size = 1;
    m_inplace[0] = 0;
  }
  ~StringBuf() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  StringBuf &appendJoin(const char *s0, const char *s1 = 0, const char *s2 = 0, const char *s3 = 0,
                        const char *s4 = 0, const char *s5 = 0) {
    return FUN_14175c4f0(this, s0, s1, s2, s3, s4, s5);
  }
  const char *cString() const { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

struct StrPtr {
  hkUlong m_stringAndFlag;
  const char *cString() const { return reinterpret_cast<const char *>(m_stringAndFlag & ~1ull); }
  StrPtr &operator=(const char *string) {
    FUN_1414b01e0(this, string);
    return *this;
  }
};

class hkbBehaviorGraph {
public:
  hkUint16 getDynamicChildNodeId(const hkbNode *parentNode);
};

class hkbCharacter {
public:
  char m_pad[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  __forceinline hkbBehaviorGraph *getRootBehavior() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};

class hkbNode : public hkReferencedObject {
public:
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  char m_pad[0x28];
  StrPtr m_name;
  hkUint16 m_id;
  char m_pad2[0x88 - 0x42];
};

class hkbGenerator : public hkbNode {};

class hkbBindable : public hkReferencedObject {
public:
  hkbBindable() : m_areBindablesCached(false), m_hasChanged(false) {}
  virtual void collectBindables();
  hkRefPtr<hkReferencedObject> m_variableBindingSet;
  hkArray<void *> m_cachedBindables;
  hkBool m_areBindablesCached;
  hkBool m_hasChanged;
};

class hkbBlenderGeneratorChild : public hkbBindable {
public:
  hkbBlenderGeneratorChild() : m_generator(0), m_boneWeights(0), m_weight(1.0f), m_worldFromModelWeight(1.0f) {}
  virtual void collectBindables();
  __declspec(align(16)) hkbGenerator *m_generator;
  hkReferencedObject *m_boneWeights;
  hkReal m_weight;
  hkReal m_worldFromModelWeight;
};

class hkbBlenderGenerator : public hkbNode {
public:
  hkbBlenderGenerator();
  enum Flags { FLAG_SYNC = 0x1, FLAG_BLEND_MOTION_OF_ADDITIVE_ANIMATIONS = 0x80 };
  char m_pad3[0x9a - 0x88];
  hkInt16 m_flags;
  char m_pad4[0xa0 - 0x9c];
  hkArray<hkbBlenderGeneratorChild *> m_children;
  char m_pad5[0xe0 - 0xb0];
};

class hkbProceduralBlenderGenerator : public hkbNode {
public:
  hkRefPtr<hkbBlenderGenerator> m_blender;
  virtual int getNumGenerators() const;
  virtual hkbGenerator *getGenerator(int generatorIdx) const;

protected:
  void createBlender(const hkbContext &context);
};

// src: PC_PDB_2019 0x141a66840
void hkbProceduralBlenderGenerator::createBlender(const hkbContext &context) {
  if (m_blender) {
    m_blender->m_id = context.getRootBehavior()->getDynamicChildNodeId(this);
    return;
  }
  m_blender.setAndDontIncrementRefCount(new hkbBlenderGenerator());
  m_blender->m_id = context.getRootBehavior()->getDynamicChildNodeId(this);
  m_blender->m_flags |= hkbBlenderGenerator::FLAG_SYNC;
  m_blender->m_flags |= hkbBlenderGenerator::FLAG_BLEND_MOTION_OF_ADDITIVE_ANIMATIONS;
  StringBuf blenderName;
  blenderName.appendJoin(m_name.cString(), " Blender");
  m_blender->m_name = blenderName.cString();
  const int numGenerators = getNumGenerators();
  for (int i = 0; i < numGenerators; i++) {
    hkbBlenderGeneratorChild *child = new hkbBlenderGeneratorChild();
    child->m_generator = getGenerator(i);
    child->m_generator->addReference();
    child->m_weight = 0.0f;
    m_blender->m_children.pushBack(child);
  }
}
}   // namespace f4m_141a66840

// @f4 0x141a66ba0
namespace f4m_141a66ba0 {
class hkbNode;
class hkbBehaviorGraph {
public:
  hkbNode *getNodeClone(hkbNode *nodeTemplate) const;
};
struct hkbCharacter {
  char m_pad[0x80];
  hkbBehaviorGraph *m_behavior;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_behavior;
};

class hkbBlenderGeneratorChild {
public:
  char m_pad[0x40];
  hkReal m_weight;
};

class hkbBlenderGenerator {
public:
  char m_pad[0xa0];
  hkArray<hkbBlenderGeneratorChild *> m_children;
};

class hkbNode {
public:
  virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20();
  virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48();
  virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70();
  virtual void v78(); virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
  virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8(); virtual void vc0();
  virtual void vc8(); virtual void vd0(); virtual void vd8(); virtual void ve0(); virtual void ve8();
  char m_pad[0x80];
};

class hkbProceduralBlenderGenerator : public hkbNode {
public:
  virtual int getNumGenerators() const = 0;
  virtual void vf8();
  virtual void computeBlendWeights(hkReal *blendWeightsOut) const = 0;
  void updateWeights(const hkbContext &context);

  hkbBlenderGenerator *m_blender;
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4c8;
inline hkMemoryAllocator &getTempAllocator() { return DAT_14382a4c8; }

class WeightBuf {
public:
  WeightBuf(int n) {
    m_size = n;
    int cap = n;
    if (cap) {
      int bytes = cap * 4;
      m_data = (hkReal *)getTempAllocator().bufAlloc(bytes);
      cap = bytes / 4;
    } else {
      m_data = 0;
    }
    m_capacityAndFlags = cap ? cap : 0x80000000;
  }
  ~WeightBuf() {
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 4);
    }
  }
  hkReal *begin() { return m_data; }
  hkReal &operator[](int i) { return m_data[i]; }
  hkReal *m_data;
  int m_size;
  int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141a66ba0
void hkbProceduralBlenderGenerator::updateWeights(const hkbContext &context) {
  hkbBehaviorGraph *behavior = context.m_behavior ? context.m_behavior : context.m_character->m_behavior;
  hkbBlenderGenerator *blender = (hkbBlenderGenerator *)behavior->getNodeClone((hkbNode *)m_blender);
  if (blender) {
    WeightBuf weights(getNumGenerators());
    computeBlendWeights(weights.begin());
    const int count = getNumGenerators();
    for (int i = 0; i < count; i++) {
      blender->m_children[i]->m_weight = weights[i];
    }
  }
}
}   // namespace f4m_141a66ba0
