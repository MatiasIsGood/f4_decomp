// src/f4staging/f4blk_141da0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include <new>

// @f4 0x141da6060
namespace f4m_141da6060 {
class hkRootLevelContainer {
public:
  struct NamedVariant {
    hkStringPtr m_name;
    hkStringPtr m_className;
    hkRefVariant m_variant;
  };
  __forceinline ~hkRootLevelContainer() {}
  hkArray<NamedVariant> m_namedVariants;
};

class NiStream;
namespace bhkStream {
unsigned int SaveBinary(NiStream &arStream, const hkRootLevelContainer &arRootContainer) throw();
}

class hclClothData;
class hkaSkeleton;
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct ClothDataFunctor;
struct SkeletonFunctor;
extern BSContainer::ForEachResult FUN_141da7c30(ClothDataFunctor *self, hclClothData *apData) throw();
extern BSContainer::ForEachResult FUN_141da7d80(SkeletonFunctor *self, hkaSkeleton *apSkeleton) throw();
struct ClothDataFunctor {
  hkRootLevelContainer *pContainer;
  BSContainer::ForEachResult operator()(hclClothData *apData) throw() { return FUN_141da7c30(this, apData); }
};
struct SkeletonFunctor {
  hkRootLevelContainer *pContainer;
  BSContainer::ForEachResult operator()(hkaSkeleton *apSkeleton) throw() { return FUN_141da7d80(this, apSkeleton); }
};

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct ClothArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct iterator : BSTArrayIteratorBase {
    T *ptr;
    iterator(T *p) throw() : ptr(p) {}
    T &operator*() const throw() { return *ptr; }
    void operator++() throw() { ++ptr; }
    bool operator!=(const iterator &o) const throw() { return ptr != o.ptr; }
  };
  iterator begin() throw() { T *p = 0; if (size) p = static_cast<T *>(data); return iterator(p); }
  iterator end() throw() { return iterator(!size ? 0 : static_cast<T *>(data) + size); }
  template <class F> BSContainer::ForEachResult ForEach(F &f) throw() {
    for (T &item : *this)
      if (f(item) != BSContainer::kContinue)
        return BSContainer::kStop;
    return BSContainer::kContinue;
  }
};

template <class K> struct SetEntry {
  K key;
  SetEntry *next;
};
template <class K> struct ClothSet {
  void *hashPolicy;
  unsigned traits, capacity, freeCount, lastFree;
  SetEntry<K> *sentinel;
  void *allocator;
  SetEntry<K> *entries;
  struct iterator;
  iterator begin() const throw() {
    iterator it;
    if (entries) {
      it.last = entries + capacity;
      it.cur = entries;
      it.Skip();
    }
    return it;
  }
  iterator end() const throw() {
    iterator it;
    it.cur = it.last = entries ? entries + capacity : 0;
    return it;
  }
  template <class F> __forceinline BSContainer::ForEachResult ForEach(F &f) throw() {
    iterator it = begin();
    iterator last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (it != last && result == BSContainer::kContinue) {
      result = f(it.cur->key);
      ++it;
    }
    return result;
  }
  struct iterator {
    SetEntry<K> *cur, *last;
    iterator() throw() : cur(0), last(0) {}
    bool AtEmpty() const throw() { return cur < last && !cur->next; }
    void Skip() throw() {
      while (AtEmpty())
        ++cur;
    }
    bool operator!=(const iterator &o) const throw() { return cur != o.cur; }
    void operator++() throw() {
      do
        ++cur;
      while (cur < last && !cur->next);
    }
  };
};

class NiExtraData {
public:
  virtual ~NiExtraData();
  char pad08[0x10];
};
class BSClothExtraData : public NiExtraData {
public:
  ClothArray<hkRefPtr<hclClothData> > ClothDataA;   // 18
  ClothSet<hkRefPtr<hkaSkeleton> > SkeletonSet;     // 30
  virtual void SaveBinary(NiStream &arStream);
};

// src: PC_PDB_2019 0x141da6060
void BSClothExtraData::SaveBinary(NiStream &arStream) {
  hkRootLevelContainer rootContainer;
  ClothDataFunctor clothFunctor = {&rootContainer};
  ClothDataA.ForEach(clothFunctor);
  SkeletonFunctor skeletonFunctor = {&rootContainer};
  SkeletonSet.ForEach(skeletonFunctor);
  bhkStream::SaveBinary(arStream, rootContainer);
}
}   // namespace f4m_141da6060

// @f4 0x141da62d0
namespace f4m_141da62d0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kCloth = 0x32
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;

class BSClothExtraData : public NiObject
{
public:
    __declspec(nothrow) BSClothExtraData();
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(BSClothExtraData* clone, NiCloningProcess& arCloning);

private:
    char clothData[0x70];
};

// src: PC_PDB_2019 0x141da62d0
NiObject* BSClothExtraData::CreateClone(NiCloningProcess& arCloning)
{
    AutoMemContext context(kCloth);
    BSClothExtraData* clone = new BSClothExtraData;
    CopyMembers(clone, arCloning);
    return clone;
}
}   // namespace f4m_141da62d0

// @f4 0x141da6720
namespace f4m_141da6720 {
struct Ref { virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned n):old(DAT_146a8c9c0){DAT_146a8c9c0=n;}~Tag(){DAT_146a8c9c0=old;}};
struct Array{BSTArrayHeapAllocator allocator;BSTArrayBase base;void FUN_141da9dd0(bool);void FUN_141da9d20(bool);};void FUN_141b10fc0(BSTArrayBase*);void FUN_141b11250(BSTArrayHeapAllocator*);
struct World:Ref{void FUN_141d6c650(Array*);};
struct Table{void* unk00;unsigned long long kernel00,kernel08,kernel10,kernel18,kernel20;};void FUN_141da8870(void*,void(*)(),bool);void FUN_141daa3d0();extern void* DAT_142e42e48[];
struct Object{void** vtable;unsigned long long unk08,unk10;Array clothData;Table skeletons;Array instances;World* world;void FUN_141b96670();void FUN_141da6720();};
// src: PC_PDB_2019 0x141da6720
void Object::FUN_141da6720(){vtable=DAT_142e42e48;{Tag tag(0x32);if(world&&instances.base.size){world->FUN_141d6c650(&instances);if(world)world->Drop();world=0;}}if(world)world->Drop();world=0;instances.FUN_141da9dd0(true);FUN_141b10fc0(&instances.base);FUN_141b11250(&instances.allocator);FUN_141da8870(&skeletons.kernel00,FUN_141daa3d0,true);clothData.FUN_141da9d20(true);FUN_141b10fc0(&clothData.base);FUN_141b11250(&clothData.allocator);FUN_141b96670();}
}   // namespace f4m_141da6720

// @f4 0x141da6890
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141da6890 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
class NiAVObject;
class NiMatrix3 {
public:
  __m128 rows[3];
};
class NiTransform {
public:
  NiMatrix3 rotate;
  __m128 translateAndScale;
};
class NiQuaternion {
public:
  float w, x, y, z;
};
extern void FUN_141ba94c0(NiQuaternion *, const NiMatrix3 &);
extern void FUN_1416a3850(hkRotationf *, const hkQuaternionf &);
extern __m128 DAT_142c49380;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct HeapScope {
  unsigned previous;
  HeapScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 50; }
  ~HeapScope() { DAT_146a8c9c0 = previous; }
};
class hclClothInstance : public hkReferencedObject {};
struct SimCloth {
  char simData[224];
  int runtime;
};
struct Options {
  unsigned m_initialState;
  bool m_setPose;
  unsigned m_poseIndex;
  hkTransformf m_transform;
};
class hclClothData {
public:
  char objectData[24];
  SimCloth **simCloths;
  int count;
};
struct InstantiationInput {
  void *methods;
  NiAVObject *pRoot3d;
  const void *skeletonSet;
  NiTransform InitialTransform;
};
struct InstantiationOutput {
  void *buffer;
};
struct InstantiationUtil {
  char setup[32];
  NiAVObject *pCloth3d;
  char MeshA[64];
};
extern void FUN_141e18700(Options *);
extern hclClothInstance *FUN_141e18750(const hclClothData *, Options *);
extern void FUN_141dab2e0(InstantiationInput *, NiAVObject *, void *,
                          hclClothInstance *, const NiTransform &);
extern void FUN_141dab330(InstantiationUtil *, NiAVObject *,
                          InstantiationInput *, InstantiationOutput *);
extern void FUN_141dab3c0(InstantiationUtil *);
extern void FUN_141da91c0(void *);
class hclBSClothParameterizedWindAction {
public:
  char action[88];
  bool enabled;
};
extern hclBSClothParameterizedWindAction *FUN_141d72860();
extern void FUN_141ddc850(hclClothInstance *,
                          hclBSClothParameterizedWindAction *);
extern void *DAT_142c4a948[], *DAT_142c496c8[];
struct IteratorBase {
  ~IteratorBase() {}
};
template <class T> struct ClothIter : IteratorBase {
  T *p;
  ClothIter(T *v) : p(v) {}
  T &operator*() const { return *p; }
  ClothIter &operator++() {
    ++p;
    return *this;
  }
  bool operator!=(const ClothIter &it) const { return p != it.p; }
};
template <class T> struct ClothArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  ClothIter<T> begin() {
    T *p;
    if (!count.size)
      p = 0;
    else
      p = static_cast<T *>(allocator.data);
    return p;
  }
  ClothIter<T> end() {
    T *p;
    if (!count.size)
      p = 0;
    else
      p = static_cast<T *>(allocator.data) + count.size;
    return p;
  }
  void append(T value) {
    struct Functor {
      void *vtable;
      BSTArrayHeapAllocator *allocator;
    } f = {DAT_142c4a948, &allocator};
    unsigned i = count.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        allocator.capacity, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (i != ~0u) {
      T *p = static_cast<T *>(allocator.data) + i;
      if (p) {
        if (value)
          value->addReference();
        new (p) T(value);
      }
    }
  }
};
class BSClothExtraData {
public:
  char extraData[24];
  ClothArray<hclClothData *> ClothDataA;
  char SkeletonSet[48];
  ClothArray<hclClothInstance *> ClothInstanceA;
  void *spClothWorld;
  bool CreateInstance(NiAVObject &, const NiTransform &, NiAVObject *);
};
// src: PC_PDB_2019 0x141da6890
bool BSClothExtraData::CreateInstance(NiAVObject &arCloth3d,
                                      const NiTransform &arRootTransf,
                                      NiAVObject *apRoot3d) {
  HeapScope scope;
  if (!ClothInstanceA.count.size) {
    for (auto cloth : ClothDataA) {
      NiQuaternion rotation;
      FUN_141ba94c0(&rotation, arRootTransf.rotate);
      hkQsTransformf clothTransf;
      clothTransf.m_rotation.m_vec(0) = rotation.x;
      clothTransf.m_rotation.m_vec(1) = rotation.y;
      clothTransf.m_rotation.m_vec(2) = rotation.z;
      clothTransf.m_rotation.m_vec(3) = rotation.w;
      clothTransf.m_rotation.normalize();
      clothTransf.m_translation.m_quad =
          _mm_and_ps(arRootTransf.translateAndScale, DAT_142c49380);
      clothTransf.m_scale.m_quad = _mm_shuffle_ps(
          arRootTransf.translateAndScale, arRootTransf.translateAndScale, 255);
      Options options;
      FUN_141e18700(&options);
      FUN_1416a3850(&options.m_transform.getRotation(), clothTransf.m_rotation);
      options.m_transform.setTranslation(clothTransf.m_translation);
      bool enabled = true;
      for (int i = 0; i < cloth->count && enabled; ++i)
        enabled = cloth->simCloths[i] && cloth->simCloths[i]->runtime;
      options.m_setPose = enabled;
      options.m_poseIndex = 0;
      hclClothInstance *inst = FUN_141e18750(cloth, &options);
      InstantiationOutput bufferInstOut;
      InstantiationInput bufferInstInput;
      FUN_141dab2e0(&bufferInstInput, apRoot3d, &SkeletonSet, inst,
                    arRootTransf);
      InstantiationUtil clothInstUtil;
      FUN_141dab330(&clothInstUtil, &arCloth3d, &bufferInstInput,
                    &bufferInstOut);
      FUN_141dab3c0(&clothInstUtil);
      ClothInstanceA.append(inst);
      inst->removeReference();
      hclBSClothParameterizedWindAction *wind = FUN_141d72860();
      FUN_141ddc850(inst, wind);
      wind->enabled = true;
      FUN_141da91c0(clothInstUtil.MeshA);
    }
  }
  return ClothInstanceA.count.size != 0;
}
}   // namespace f4m_141da6890
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
