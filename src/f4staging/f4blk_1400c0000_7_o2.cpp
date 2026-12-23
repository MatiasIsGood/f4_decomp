// src/f4staging/f4blk_1400c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1400c7130
namespace f4m_1400c7130 {
struct SaveBuffer;
void FUN_140d0a110(SaveBuffer* buffer, uint32_t size);

// A growable byte buffer for save data.
struct SaveBuffer {
    void WriteFloat(float value) {
        uint32_t newSize = size + 4;
        if (newSize > capacity) {
            FUN_140d0a110(this, newSize);
        }
        *reinterpret_cast<float*>(data + size) = value;
        size = newSize;
    }

    uint64_t unk00;
    char* data;
    uint32_t capacity;
    uint32_t size;
};

void FUN_140d09c70(SaveBuffer* buffer, uint32_t count);

struct FloatArray {
    float* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
};

struct FloatRecord {
    void FUN_1400c7130(SaveBuffer* buffer);

    uint8_t unk00[0x18];
    FloatArray values;
};

// Saves the record's float values with their count.
void FloatRecord::FUN_1400c7130(SaveBuffer* buffer) {
    const FloatArray* array = &values;
    uint32_t count = array ? values.size : 0;
    FUN_140d09c70(buffer, count);
    for (uint32_t i = 0; i < count; ++i) {
        buffer->WriteFloat(array->data[i]);
    }
}
}   // namespace f4m_1400c7130

// @f4 0x1400c71e0
namespace f4m_1400c71e0 {
// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer members)
class BGSLoadGameBuffer {
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// The save game buffer of one form.  src: PC_PDB_2019 0x1400c71e0 (parameter type)
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// The base of every extra data entry.  src: PC_PDB_2019 BSExtraData (layout)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

// A BSTArray<float> on the heap allocator.  src: f4decomp_symbols.json (FloatArray::SetSize)
class FloatArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiSize);

    float& operator[](uint32_t auiIndex) { return static_cast<float*>(data)[auiIndex]; }
};

// The health of each part of a breakable object.  src: PC_PDB_2019 ExtraObjectBreakable
class ExtraObjectBreakable : public BSExtraData {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    FloatArray BodyHealthA;
};

// Reads the health of each body part from a save game.  src: PC_PDB_2019 0x1400c71e0
void ExtraObjectBreakable::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    BodyHealthA.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i) {
        apLoadGameBuffer->LoadDataEndian(&BodyHealthA[i], 4, 4);
    }
}
}   // namespace f4m_1400c71e0

// @f4 0x1400c7260
namespace f4m_1400c7260 {
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46();
    virtual void* f47();
    virtual void* f48();
    virtual void* f49();
    virtual void* f50();
    virtual void* f51();
    virtual void* f52();
    virtual void* f53();
    virtual void* f54();
    virtual void* f55();
    virtual void* f56();
    virtual void* f57();
    virtual void* f58();
    virtual void* f59();
    virtual void* f60();
    virtual void* f61();
    virtual void* f62();
    virtual void* f63();
    virtual void* f64();
    virtual void* f65();
    virtual void* f66();
    virtual void* f67();
    virtual void* f68();
    virtual void* f69();
    virtual void* f70();
    virtual void* f71();
    virtual void* f72();
    virtual void* f73();
    virtual void* f74();
    virtual void* f75();
    virtual void* f76();
    virtual void* f77();
    virtual void* f78();
    virtual void* f79();
    virtual void* f80();
    virtual void* f81();
    virtual void* f82();
    virtual void* f83();
    virtual void* f84();
    virtual void* f85();
    virtual void* f86();
    virtual void* f87();
    virtual void* f88();
    virtual void* f89();
    virtual void* f90();
    virtual void* f91();
    virtual void* f92();
    virtual void* f93();
    virtual void* f94();
    virtual void* f95();
    virtual void* f96();
    virtual void* f97();
    virtual void* f98();
    virtual void* f99();
    virtual void* f100();
    virtual void* f101();
    virtual void* f102();
    virtual void* f103();
    virtual void* f104();
    virtual void* f105();
    virtual void* f106();
    virtual void* f107();
    virtual void* f108();
    virtual void* f109();
    virtual void* f110();
    virtual void* f111();
    virtual void* f112();
    virtual void* f113();
    virtual void* f114();
    virtual void* f115();
    virtual void* f116();
    virtual void* f117();
    virtual void* f118();
    virtual void* f119();
    virtual void* f120();
    virtual void* f121();
    virtual void* f122();
    virtual void* f123();
    virtual void* f124();
    virtual void* f125();
    virtual void* f126();
    virtual void* f127();
    virtual void* f128();
    virtual void* f129();
    virtual void* f130();
    virtual void* f131();
    virtual void* f132();
    virtual void* f133();
    virtual void* f134();
    virtual void* f135();
    virtual void* f136();
    virtual void* f137();
    virtual void* f138();
    virtual void* f139();
    virtual void* f140();
};
extern void FUN_1400c74d0(void*, void*);

void FUN_1400c7260(void* self, I* p)
{
    void* q = p->f140();
    if (q)
        FUN_1400c74d0(self, q);
}
}   // namespace f4m_1400c7260

// @f4 0x1400c72a0
namespace f4m_1400c72a0 {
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


class NiNode;
class BSFixedString;
class NiAVObject {
public:
  virtual void ObjectMethod0();
  virtual void ObjectMethod1();
  virtual void ObjectMethod2();
  virtual void ObjectMethod3();
  virtual void ObjectMethod4();
  virtual void ObjectMethod5();
  virtual void ObjectMethod6();
  virtual void ObjectMethod7();
  virtual void ObjectMethod8();
  virtual void ObjectMethod9();
  virtual void ObjectMethod10();
  virtual void ObjectMethod11();
  virtual void ObjectMethod12();
  virtual void ObjectMethod13();
  virtual void ObjectMethod14();
  virtual void ObjectMethod15();
  virtual void ObjectMethod16();
  virtual void ObjectMethod17();
  virtual void ObjectMethod18();
  virtual void ObjectMethod19();
  virtual void ObjectMethod20();
  virtual void ObjectMethod21();
  virtual void ObjectMethod22();
  virtual void ObjectMethod23();
  virtual void ObjectMethod24();
  virtual void ObjectMethod25();
  virtual void ObjectMethod26();
  virtual void ObjectMethod27();
  virtual void ObjectMethod28();
  virtual void ObjectMethod29();
  virtual void ObjectMethod30();
  virtual void ObjectMethod31();
  virtual void ObjectMethod32();
  virtual void ObjectMethod33();
  virtual void ObjectMethod34();
  virtual void ObjectMethod35();
  virtual void ObjectMethod36();
  virtual void ObjectMethod37();
  virtual void ObjectMethod38();
  virtual void ObjectMethod39();
  virtual void ObjectMethod40();
  virtual void ObjectMethod41();
  virtual void ObjectMethod42();
  virtual void ObjectMethod43();
  virtual void ObjectMethod44();
  virtual void ObjectMethod45();
  virtual NiAVObject *GetObjectByName(const BSFixedString &) throw();
};
class TESObjectREFR {
public:
  virtual void RefMethod0();
  virtual void RefMethod1();
  virtual void RefMethod2();
  virtual void RefMethod3();
  virtual void RefMethod4();
  virtual void RefMethod5();
  virtual void RefMethod6();
  virtual void RefMethod7();
  virtual void RefMethod8();
  virtual void RefMethod9();
  virtual void RefMethod10();
  virtual void RefMethod11();
  virtual void RefMethod12();
  virtual void RefMethod13();
  virtual void RefMethod14();
  virtual void RefMethod15();
  virtual void RefMethod16();
  virtual void RefMethod17();
  virtual void RefMethod18();
  virtual void RefMethod19();
  virtual void RefMethod20();
  virtual void RefMethod21();
  virtual void RefMethod22();
  virtual void RefMethod23();
  virtual void RefMethod24();
  virtual void RefMethod25();
  virtual void RefMethod26();
  virtual void RefMethod27();
  virtual void RefMethod28();
  virtual void RefMethod29();
  virtual void RefMethod30();
  virtual void RefMethod31();
  virtual void RefMethod32();
  virtual void RefMethod33();
  virtual void RefMethod34();
  virtual void RefMethod35();
  virtual void RefMethod36();
  virtual void RefMethod37();
  virtual void RefMethod38();
  virtual void RefMethod39();
  virtual void RefMethod40();
  virtual void RefMethod41();
  virtual void RefMethod42();
  virtual void RefMethod43();
  virtual void RefMethod44();
  virtual void RefMethod45();
  virtual void RefMethod46();
  virtual void RefMethod47();
  virtual void RefMethod48();
  virtual void RefMethod49();
  virtual void RefMethod50();
  virtual void RefMethod51();
  virtual void RefMethod52();
  virtual void RefMethod53();
  virtual void RefMethod54();
  virtual void RefMethod55();
  virtual void RefMethod56();
  virtual void RefMethod57();
  virtual void RefMethod58();
  virtual void RefMethod59();
  virtual void RefMethod60();
  virtual void RefMethod61();
  virtual void RefMethod62();
  virtual void RefMethod63();
  virtual void RefMethod64();
  virtual void RefMethod65();
  virtual void RefMethod66();
  virtual void RefMethod67();
  virtual void RefMethod68();
  virtual void RefMethod69();
  virtual void RefMethod70();
  virtual void RefMethod71();
  virtual void RefMethod72();
  virtual void RefMethod73();
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual void RefMethod77();
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void RefMethod80();
  virtual void RefMethod81();
  virtual void RefMethod82();
  virtual void RefMethod83();
  virtual void RefMethod84();
  virtual void RefMethod85();
  virtual void RefMethod86();
  virtual void RefMethod87();
  virtual void RefMethod88();
  virtual void RefMethod89();
  virtual void RefMethod90();
  virtual void RefMethod91();
  virtual void RefMethod92();
  virtual void RefMethod93();
  virtual void RefMethod94();
  virtual void RefMethod95();
  virtual void RefMethod96();
  virtual void RefMethod97();
  virtual void RefMethod98();
  virtual void RefMethod99();
  virtual void RefMethod100();
  virtual void RefMethod101();
  virtual void RefMethod102();
  virtual void RefMethod103();
  virtual void RefMethod104();
  virtual void RefMethod105();
  virtual void RefMethod106();
  virtual void RefMethod107();
  virtual void RefMethod108();
  virtual void RefMethod109();
  virtual void RefMethod110();
  virtual void RefMethod111();
  virtual void RefMethod112();
  virtual void RefMethod113();
  virtual void RefMethod114();
  virtual void RefMethod115();
  virtual void RefMethod116();
  virtual void RefMethod117();
  virtual void RefMethod118();
  virtual void RefMethod119();
  virtual void RefMethod120();
  virtual void RefMethod121();
  virtual void RefMethod122();
  virtual void RefMethod123();
  virtual void RefMethod124();
  virtual void RefMethod125();
  virtual void RefMethod126();
  virtual void RefMethod127();
  virtual void RefMethod128();
  virtual void RefMethod129();
  virtual void RefMethod130();
  virtual void RefMethod131();
  virtual void RefMethod132();
  virtual void RefMethod133();
  virtual void RefMethod134();
  virtual void RefMethod135();
  virtual void RefMethod136();
  virtual void RefMethod137();
  virtual void RefMethod138();
  virtual void RefMethod139();
  virtual NiAVObject *Get3D() const throw();
};
extern BSFixedString DAT_1458d0708;
extern __declspec(thread) bool DAT_146a8d539;
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpBSWorld;
struct CollectBodies {
  hknpBSWorld *&world;
  hkLocalArray<hknpBodyId> &bodies;
  CollectBodies(hknpBSWorld *&w, hkLocalArray<hknpBodyId> &b)
      : world(w), bodies(b) {}
};
extern void FUN_1400d0b20(NiAVObject *, const CollectBodies &) throw();
extern void FUN_141d6d890(const hknpBSWorld *) throw();
extern void FUN_141d6d8b0(const hknpBSWorld *) throw();
extern void FUN_141d6d8f0(const hknpBSWorld *) throw();
extern void FUN_141d6d850(hknpBSWorld *, const hknpBodyId *, int, int) throw();

class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  explicit WorldLock(hknpBSWorld *w, Mode access = Write) throw()
      : world(w), mode(access) {
    if (!DAT_146a8d539) {
      if (world) {
        if (mode == Write)
          FUN_141d6d890(world);
      }
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};
class BSExtraData {
public:
  virtual ~BSExtraData();
  BSExtraData *next;
  unsigned short flags;
  unsigned char type;
};
class HealthArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void clear() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
class ExtraObjectBreakable : public BSExtraData {
public:
  HealthArray BodyHealthA;
  void Revert(TESObjectREFR &arRefr) throw();
};

// src: PC_PDB_2019 0x1400c72a0
void ExtraObjectBreakable::Revert(TESObjectREFR &arRefr) throw() {
  BodyHealthA.clear();
  NiAVObject *p3d = arRefr.Get3D();
  if (p3d) {
    NiAVObject *root = p3d->GetObjectByName(DAT_1458d0708);
    hkLocalArray<hknpBodyId> bodyA(BodyHealthA.size);
    hknpBSWorld *pphysicsWorld = 0;
    FUN_1400d0b20(root, CollectBodies(pphysicsWorld, bodyA));
    if (bodyA.getSize() && pphysicsWorld) {
      WorldLock lock(pphysicsWorld);
      FUN_141d6d850(pphysicsWorld, bodyA.begin(), bodyA.getSize(), 2);
    }
  }
}
}   // namespace f4m_1400c72a0

// @f4 0x1400c74b0
namespace f4m_1400c74b0 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template<class Left, class Right>
struct ArrayEqualFunctor {
    bool operator()(const Left& left, const Right& right) const {
        return left == right;
    }
};

template<class T, class Compare, class LeftAllocator, class RightAllocator>
bool CompareArrays(const BSTArray<T, LeftAllocator>& left, const BSTArray<T, RightAllocator>& right, const Compare& compare) {
    if (left.size != right.size)
        return false;
    bool equal = true;
    for (int i = 0; i < static_cast<int>(left.size) && equal; ++i) {
        equal = compare(static_cast<const T*>(left.data)[i], static_cast<const T*>(right.data)[i]);
    }
    return equal;
}

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const = 0;
};

class ExtraObjectBreakable : public BSExtraData {
    BSTArray<float, BSTArrayHeapAllocator> BodyHealthA;
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
};

// src: PC_PDB_2019 0x1400c74b0
bool ExtraObjectBreakable::CompareImpl(const BSExtraData& arCompare) const {
    const ExtraObjectBreakable& other = static_cast<const ExtraObjectBreakable&>(arCompare);
    ArrayEqualFunctor<float, float> compare;
    return CompareArrays(other.BodyHealthA, BodyHealthA, compare);
}
}   // namespace f4m_1400c74b0

// @f4 0x1400c74d0
namespace f4m_1400c74d0 {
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


class NiNode;
class BSFixedString;
class NiAVObject {
public:
  virtual void ObjectMethod0();
  virtual void ObjectMethod1();
  virtual void ObjectMethod2();
  virtual void ObjectMethod3();
  virtual NiNode *IsNode() throw();
  virtual void ObjectMethod5();
  virtual void ObjectMethod6();
  virtual void ObjectMethod7();
  virtual void ObjectMethod8();
  virtual void ObjectMethod9();
  virtual void ObjectMethod10();
  virtual void ObjectMethod11();
  virtual void ObjectMethod12();
  virtual void ObjectMethod13();
  virtual void ObjectMethod14();
  virtual void ObjectMethod15();
  virtual void ObjectMethod16();
  virtual void ObjectMethod17();
  virtual void ObjectMethod18();
  virtual void ObjectMethod19();
  virtual void ObjectMethod20();
  virtual void ObjectMethod21();
  virtual void ObjectMethod22();
  virtual void ObjectMethod23();
  virtual void ObjectMethod24();
  virtual void ObjectMethod25();
  virtual void ObjectMethod26();
  virtual void ObjectMethod27();
  virtual void ObjectMethod28();
  virtual void ObjectMethod29();
  virtual void ObjectMethod30();
  virtual void ObjectMethod31();
  virtual void ObjectMethod32();
  virtual void ObjectMethod33();
  virtual void ObjectMethod34();
  virtual void ObjectMethod35();
  virtual void ObjectMethod36();
  virtual void ObjectMethod37();
  virtual void ObjectMethod38();
  virtual void ObjectMethod39();
  virtual void ObjectMethod40();
  virtual void ObjectMethod41();
  virtual void ObjectMethod42();
  virtual void ObjectMethod43();
  virtual void ObjectMethod44();
  virtual void ObjectMethod45();
  virtual NiAVObject *GetObjectByName(const BSFixedString &) throw();
  virtual void ObjectMethod47();
  virtual void ObjectMethod48();
  virtual void ObjectMethod49();
  virtual void ObjectMethod50();
  virtual void ObjectMethod51();
  virtual void UpdateWorldData(void *) throw();
};
class NiNode : public NiAVObject {
public:
  char nodeData[0x128 - sizeof(NiAVObject)];
  struct Child {
    NiAVObject *ptr;
    operator NiAVObject *() const { return ptr; }
  } *children;
  unsigned short capacity, childCount;
  const Child &GetChildAt(unsigned index) const { return children[index]; }
};
extern BSFixedString DAT_1458d0708;
extern __declspec(thread) bool DAT_146a8d539;
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpBSWorld;
class bhkNPCollisionObject {
public:
  char collisionData[16];
  NiAVObject *target;
  hknpBodyId GetBodyId() const throw();
};

extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern bool FUN_141b10d50(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *DAT_142c49db8[];
class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate() throw();
};
struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};
template <class T> class ArrayIterator {
  T *current;

public:
  ArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  void operator++() { ++current; }
  bool operator!=(const ArrayIterator &rhs) const {
    return current != rhs.current;
  }
};
class CollisionArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit CollisionArray(unsigned reserve) throw() {
    FUN_141b10d00(this);
    ScrapFunctor functor = {DAT_142c49db8, this};
    FUN_141b10d50(this, &functor, reserve, sizeof(bhkNPCollisionObject *));
  }
  ~CollisionArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  bool empty() const { return size == 0; }
  ArrayIterator<bhkNPCollisionObject *> begin() const {
    return empty() ? 0 : static_cast<bhkNPCollisionObject **>(data);
  }
  ArrayIterator<bhkNPCollisionObject *> end() const {
    return empty() ? 0 : static_cast<bhkNPCollisionObject **>(data) + size;
  }
};
struct CollectCollision {
  CollisionArray &objects;
  explicit CollectCollision(CollisionArray &objects) : objects(objects) {}
};
struct CollectAttached {
  bhkNPCollisionObject *&root;
  hkLocalArray<hknpBodyId> &bodies;
  CollectAttached(bhkNPCollisionObject *&r, hkLocalArray<hknpBodyId> &b)
      : root(r), bodies(b) {}
};
extern void FUN_1400d0a40(NiAVObject *, const CollectCollision &) throw();
extern void FUN_1400d06c0(NiAVObject *, const CollectCollision &) throw();
extern void FUN_1400d07a0(NiAVObject *, const CollectAttached &) throw();
enum VisitResult { Continue, Stop };
struct UpdateWorldVisitor {
  VisitResult operator()(NiAVObject *object) const {
    object->UpdateWorldData(0);
    return Continue;
  }
};
extern VisitResult FUN_1400d0610(NiAVObject *,
                                 const UpdateWorldVisitor &) throw();
extern hknpBSWorld *FUN_141d7f880(const bhkNPCollisionObject *) throw();
extern void FUN_141d6d890(const hknpBSWorld *) throw();
extern void FUN_141d6d8b0(const hknpBSWorld *) throw();
extern void FUN_141d6d8f0(const hknpBSWorld *) throw();
extern void FUN_141d6d850(hknpBSWorld *, const hknpBodyId *, int, int) throw();
extern void FUN_141d8dae0(hknpBSWorld &, hknpBodyId,
                          const hkLocalArray<hknpBodyId> &) throw();

static inline VisitResult VisitScene(NiAVObject *object,
                                     const UpdateWorldVisitor &visitor) {
  VisitResult result = Continue;
  if (object) {
    result = visitor(object);
    if (result == Stop)
      return Stop;
    NiNode *node = object->IsNode();
    if (node) {
      unsigned count = node->childCount;
      for (unsigned i = 0; i < count && result != Stop; ++i)
        result = static_cast<VisitResult>(
            FUN_1400d0610(node->GetChildAt(i), visitor));
    }
  }
  return result;
}
class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  explicit WorldLock(hknpBSWorld *w, Mode access = Write) throw()
      : world(w), mode(access) {
    if (!DAT_146a8d539) {
      if (world) {
        if (mode == Write)
          FUN_141d6d890(world);
      }
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};
class HealthArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  ArrayIterator<const float> begin() const {
    return empty() ? 0 : static_cast<const float *>(data);
  }
  ArrayIterator<const float> end() const {
    return empty() ? 0 : static_cast<const float *>(data) + size;
  }
};
class ExtraObjectBreakable {
  char extraData[24];
  HealthArray BodyHealthA;
  bool AttachBodiesBasedOnHealth(NiAVObject &ar3d) const throw();
  void BreakOffBody(bhkNPCollisionObject &) const throw();
};

// src: PC_PDB_2019 0x1400c74d0
bool ExtraObjectBreakable::AttachBodiesBasedOnHealth(NiAVObject &ar3d) const
    throw() {
  NiAVObject *root = ar3d.GetObjectByName(DAT_1458d0708);
  bool valid;
  CollisionArray colObjA(BodyHealthA.size);
  FUN_1400d0a40(root, CollectCollision(colObjA));
  valid = colObjA.size == BodyHealthA.size;
  CollisionArray rootBodyA(20);
  FUN_1400d06c0(root, CollectCollision(rootBodyA));
  for (bhkNPCollisionObject *prootBody : rootBodyA) {
    hkLocalArray<hknpBodyId> attachedBodyA(BodyHealthA.size);
    FUN_1400d07a0(prootBody->target, CollectAttached(prootBody, attachedBodyA));
    hknpBSWorld *world = FUN_141d7f880(prootBody);
    WorldLock lock(world);
    if (attachedBodyA.getSize() && world) {
      hknpBodyId firstBodyId = prootBody->GetBodyId();
      attachedBodyA.pushBack(firstBodyId);
      FUN_141d6d850(world, attachedBodyA.begin(), attachedBodyA.getSize(), 2);
      attachedBodyA.popBack();
      FUN_141d8dae0(*world, firstBodyId, attachedBodyA);
    }
  }
  if (valid) {
    unsigned index = 0;
    for (const float &health : BodyHealthA) {
      if (health <= 0.0f)
        BreakOffBody(
            *static_cast<bhkNPCollisionObject **>(colObjA.data)[index]);
      ++index;
    }
  }
  VisitScene(root, UpdateWorldVisitor());
  return valid;
}
}   // namespace f4m_1400c74d0

// @f4 0x1400c7970
namespace f4m_1400c7970 {
extern "C" {
extern uint8_t DAT_1458d0708;
void FUN_1400d0960(void* source, void** context);
void FUN_1400c74d0(void* self, void* owner);
}

// src: reasoned name
bool ValidateAndProcessEntries(void* self, void* owner)
{
    typedef void* (*GetEntrySource)(void*, const void*);
    GetEntrySource* slots = *static_cast<GetEntrySource**>(owner);
    bool valid = true;
    void* source = slots[46](owner, &DAT_1458d0708);

    void* context[2] = { self, &valid };
    FUN_1400d0960(source, context);

    if (valid && *reinterpret_cast<const uint32_t*>(
                     static_cast<const uint8_t*>(self) + 0x28) != 0) {
        valid = true;
        FUN_1400c74d0(self, owner);
        return valid;
    }

    return false;
}
}   // namespace f4m_1400c7970
