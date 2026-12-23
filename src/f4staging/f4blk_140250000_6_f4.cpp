// src/f4staging/f4blk_140250000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"

// @f4 0x140256090
namespace f4m_140256090 {
namespace hknpShapeType {
enum Enum {
  CONVEX,
  CONVEX_POLYTOPE,
  SPHERE,
  CAPSULE,
  TRIANGLE,
  COMPRESSED_MESH,
  EXTERN_MESH,
  STATIC_COMPOUND,
  DYNAMIC_COMPOUND,
  HEIGHT_FIELD,
  COMPRESSED_HEIGHT_FIELD,
  SCALED_CONVEX
};
}
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  void *m_properties;
  virtual hknpShapeType::Enum getType() const;
};
class hknpConvexShape : public hknpShape {};
class hknpCapsuleShape : public hknpConvexShape {};
class hknpCompressedMeshShape : public hknpShape {};
class hknpCompressedHeightFieldShape : public hknpShape {};
class hknpShapeInstance {
public:
  hkTransformf m_transform;
  hkVector4f m_scale;
  const hknpShape *m_shape;
  hkUint64 m_properties;
  unsigned char m_disabled;
  char m_instanceState[31];
  void getFullTransform(hkTransformf &) const;
};
class hknpCompoundShape : public hknpShape {
public:
  char m_compoundData[0x38];
  hkArray<hknpShapeInstance> m_instances;
  __forceinline void getInstanceIds(hkArray<short> &ids) const {
    const int count = m_instances.getSize();
    if (count > ids.getCapacity())
      ids.reserve(count);
    for (int i = 0; i < count; ++i) {
      short id = static_cast<short>(i);
      if (!m_instances[id].m_disabled)
        ids.pushBackUnchecked(id);
    }
  }
};
template <class T> struct hkLocalArray : hkArray<T> {
  __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }
  T *m_localMemory;
  int m_initialCapacity;
};

extern const char *FUN_14027b8e0(hknpShapeType::Enum);
extern float DAT_1436dddac;
class NiPoint3;
class NiPoint4;
union FlexCollisionGeometry;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace NVFlex {
namespace timer {
class CPU;
}
template <class Clock> class Timer {
  const char *label;
  double startTime;
  bool disabled;

public:
  Timer(const char *);
  ~Timer();
};
class PinnedArrayAllocator {
public:
  void *data;
  unsigned capacity;
};
struct CollisionObjectInfo;
struct Triangle;
struct Quaternion;
class CollisionGeometryCache {
  char objectAndMeshTables[0xa8];
  BSTArray<Triangle, PinnedArrayAllocator> triangleIndices;
  BSTArray<NiPoint3, PinnedArrayAllocator> triangleVertices;
  BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> shapeGeometries;
  BSTArray<int, PinnedArrayAllocator> shapeFlags, shapeOffsets;
  BSTArray<NiPoint4, PinnedArrayAllocator> shapeAabbMins, shapeAabbMaxs,
      shapePositions;
  BSTArray<Quaternion, PinnedArrayAllocator> shapeRotations;
  BSTArray<NiPoint4, PinnedArrayAllocator> shapePrevPositions;
  BSTArray<Quaternion, PinnedArrayAllocator> shapePrevRotations;
  int updateCounter;

public:
  void GetCollisionGeometry(const hknpShape &, float, const hkTransformf &,
                            float, bool, CollisionObjectInfo &);
};
void getConvexShape(
    CollisionGeometryCache *cache, BSTArray<NiPoint3, BSTArrayHeapAllocator> *,
    BSTArray<Triangle, BSTArrayHeapAllocator> *, NiPoint3 *, NiPoint3 *,
    const hknpConvexShape &s, const hkTransformf &trans, float scale,
    float flexRadius, bool bodyIsInCache, CollisionObjectInfo &objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator> &positions,
    BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions,
    BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
    BSTArray<int, PinnedArrayAllocator> &offsets,
    BSTArray<int, PinnedArrayAllocator> &flags, const hknpShape *parent,
    unsigned key);
void getCapsuleShape(
    const hknpCapsuleShape &s, const hkTransformf &trans, float scale,
    bool bodyIsInCache, CollisionObjectInfo &objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator> &positions,
    BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions,
    BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
    BSTArray<int, PinnedArrayAllocator> &offsets,
    BSTArray<int, PinnedArrayAllocator> &flags);
void convertConvexShapeWithCollisionRadius(
    CollisionGeometryCache *cache, const hknpShape &s,
    const hkTransformf &trans, float scale, float flexRadius,
    bool bodyIsInCache, CollisionObjectInfo &objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator> &positions,
    BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions,
    BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
    BSTArray<int, PinnedArrayAllocator> &offsets,
    BSTArray<int, PinnedArrayAllocator> &flags);
void getCollisionShapeGeometry(
    const hknpShape &s, const hkTransformf &trans, float scale,
    bool bodyIsInCache, CollisionObjectInfo &objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator> &positions,
    BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions,
    BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
    BSTArray<int, PinnedArrayAllocator> &offsets,
    BSTArray<int, PinnedArrayAllocator> &flags);
void convertCompressedHeightFieldShape(
    CollisionGeometryCache *cache, const hknpCompressedHeightFieldShape &s,
    const hkTransformf &trans, float scale, float flexRadius,
    bool bodyIsInCache, CollisionObjectInfo &objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator> &positions,
    BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions,
    BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
    BSTArray<int, PinnedArrayAllocator> &offsets,
    BSTArray<int, PinnedArrayAllocator> &flags);
void convertCompressedMeshShape(
    CollisionGeometryCache *cache, const hknpCompressedMeshShape &s,
    const hkTransformf &trans, float scale, float flexRadius,
    bool bodyIsInCache, CollisionObjectInfo &objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator> &positions,
    BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions,
    BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
    BSTArray<int, PinnedArrayAllocator> &offsets,
    BSTArray<int, PinnedArrayAllocator> &flags);

// src: PC_PDB_2019 0x140256090
void CollisionGeometryCache::GetCollisionGeometry(
    const hknpShape &s, float flexRadius, const hkTransformf &trans,
    float scale, bool bodyIsInCache, CollisionObjectInfo &objectInfo) {
  Timer<timer::CPU> t(FUN_14027b8e0(s.getType()));
  switch (s.getType()) {
  case hknpShapeType::CONVEX:
    getConvexShape(this, 0, 0, 0, 0, static_cast<const hknpConvexShape &>(s),
                   trans, scale, flexRadius, bodyIsInCache, objectInfo,
                   shapeGeometries, shapeAabbMins, shapeAabbMaxs,
                   shapePositions, shapeRotations, shapePrevPositions,
                   shapePrevRotations, shapeOffsets, shapeFlags, 0, 0);
    break;
  case hknpShapeType::CAPSULE:
    getCapsuleShape(static_cast<const hknpCapsuleShape &>(s), trans, scale,
                    bodyIsInCache, objectInfo, shapeGeometries, shapeAabbMins,
                    shapeAabbMaxs, shapePositions, shapeRotations,
                    shapePrevPositions, shapePrevRotations, shapeOffsets,
                    shapeFlags);
    break;
  case hknpShapeType::CONVEX_POLYTOPE:
    if (!(scale >= 0.999f) || scale > 1.001f) {
      convertConvexShapeWithCollisionRadius(
          this, s, trans, scale, flexRadius, bodyIsInCache, objectInfo,
          shapeGeometries, shapeAabbMins, shapeAabbMaxs, shapePositions,
          shapeRotations, shapePrevPositions, shapePrevRotations, shapeOffsets,
          shapeFlags);
      break;
    }
  case hknpShapeType::SCALED_CONVEX:
    if (scale * s.m_convexRadius * DAT_1436dddac > flexRadius * 4.0f) {
      convertConvexShapeWithCollisionRadius(
          this, s, trans, scale, flexRadius, bodyIsInCache, objectInfo,
          shapeGeometries, shapeAabbMins, shapeAabbMaxs, shapePositions,
          shapeRotations, shapePrevPositions, shapePrevRotations, shapeOffsets,
          shapeFlags);
      break;
    }
  case hknpShapeType::SPHERE:
    getCollisionShapeGeometry(
        s, trans, scale, bodyIsInCache, objectInfo, shapeGeometries,
        shapeAabbMins, shapeAabbMaxs, shapePositions, shapeRotations,
        shapePrevPositions, shapePrevRotations, shapeOffsets, shapeFlags);
    break;
  case hknpShapeType::COMPRESSED_HEIGHT_FIELD:
    convertCompressedHeightFieldShape(
        this, static_cast<const hknpCompressedHeightFieldShape &>(s), trans,
        scale, flexRadius, bodyIsInCache, objectInfo, shapeGeometries,
        shapeAabbMins, shapeAabbMaxs, shapePositions, shapeRotations,
        shapePrevPositions, shapePrevRotations, shapeOffsets, shapeFlags);
    break;
  case hknpShapeType::COMPRESSED_MESH:
    convertCompressedMeshShape(
        this, static_cast<const hknpCompressedMeshShape &>(s), trans, scale,
        flexRadius, bodyIsInCache, objectInfo, shapeGeometries, shapeAabbMins,
        shapeAabbMaxs, shapePositions, shapeRotations, shapePrevPositions,
        shapePrevRotations, shapeOffsets, shapeFlags);
    break;
  case hknpShapeType::STATIC_COMPOUND:
  case hknpShapeType::DYNAMIC_COMPOUND: {
    const hknpCompoundShape &compound =
        static_cast<const hknpCompoundShape &>(s);
    hkLocalArray<short> ids(16);
    compound.getInstanceIds(ids);
    for (const short *it = ids.begin(), *end = ids.end(); it != end; ++it) {
      const hknpShapeInstance &instance = compound.m_instances[*it];
      hkTransformf localTransform, worldTransform;
      instance.getFullTransform(localTransform);
      worldTransform.setMul(trans, localTransform);
      GetCollisionGeometry(*instance.m_shape, flexRadius, worldTransform,
                           instance.m_scale.getComponent<0>().getReal() * scale,
                           bodyIsInCache, objectInfo);
    }
    break;
  }
  }
}
} // namespace NVFlex
}   // namespace f4m_140256090

// @f4 0x140256f10
namespace f4m_140256f10 {
struct FlexTriangleMesh;

extern "C" FlexTriangleMesh* flexCreateTriangleMesh();

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019
class hknpShape : public hkReferencedObject
{
public:
    unsigned short m_flags;          // 10
    unsigned char m_numShapeKeyBits; // 12
    unsigned char m_dispatchType;    // 13
    float m_convexRadius;            // 14
    unsigned __int64 m_userData;     // 18
    void* m_properties;              // 20
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class TKey>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int Hash(const TKey& aKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiHash;
    }
};

template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry
{
    TKey key;
    TValue value;
    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    unsigned __int64 uiPad0; // 00
    TEntry* pTable;          // 08

    TEntry* GetEntries() const { return pTable; }
};

template <class TKey, class TValue, class TStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef TStorage StorageType;
    typedef THashPolicy HashPolicy;
    typedef TAllocator AllocatorType;
    typedef BSTScatterTableEntry<TKey, TValue, TStorage> EntryType;
};

template <class TTraits>
class BSTScatterTableKernel
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::HashPolicy HashPolicy;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) {}
    };

    EntryType* GetNewEntry(EntryType* apTable);

    // Coalesced hash table insertion; defined inline in the template header as in the game
    // so the compiler sees that key and value are read-only across SetAt calls.
    template <class TPrevValueFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHash, const KeyType& aKey, const ValueType& aValue,
        TPrevValueFunctor& aPrevValueFunctor)
    {
        if (!apTable)
            return false;

        EntryType* pEntry = &apTable[auiHash & (uiSize - 1)];
        if (!pEntry->pNext)
        {
            pEntry->key = aKey;
            pEntry->value = aValue;
            pEntry->pNext = pSentinel;
            --uiFree;
            return true;
        }

        EntryType* pCur = pEntry;
        do
        {
            if (pCur->key == aKey)
            {
                aPrevValueFunctor(pCur->value);
                pCur->value = aValue;
                return true;
            }
            pCur = pCur->pNext;
        } while (pCur != pSentinel);

        EntryType* pNew = GetNewEntry(apTable);
        if (!pNew)
            return false;

        EntryType* pHome = &apTable[HashPolicy::Hash(pEntry->key) & (uiSize - 1)];
        if (pEntry == pHome)
        {
            pNew->key = aKey;
            pNew->value = aValue;
            pNew->pNext = pEntry->pNext;
            pEntry->pNext = pNew;
        }
        else
        {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(EntryType), pEntry, sizeof(EntryType));
            pHome->pNext = pNew;
            pEntry->key = aKey;
            pEntry->value = aValue;
            pEntry->pNext = pSentinel;
        }
        return true;
    }

    unsigned int uiPad0;     // 00
    unsigned int uiSize;     // 04
    unsigned int uiFree;     // 08
    unsigned int uiLastFree; // 0C
    EntryType* pSentinel;    // 10
};

template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>
{
public:
    typedef BSTScatterTableKernel<TTraits> Kernel;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::HashPolicy HashPolicy;
    typedef typename TTraits::AllocatorType AllocatorType;

    void SetAt(const KeyType& aKey, const ValueType& aValue)
    {
        typename Kernel::NoOpPreviousValueFunctor functor;
        SetAtImpl(aKey, aValue, functor);
    }

    // Q14: __forceinline keeps SetAtImpl inlined into CreateTriangleMesh when Kernel::SetAt is defined in-class.
    template <class TPrevValueFunctor>
    __forceinline void SetAtImpl(const KeyType& aKey, const ValueType& aValue, TPrevValueFunctor& aPrevValueFunctor)
    {
        unsigned int uiHash = HashPolicy::Hash(aKey);
        while (!Kernel::SetAt(kAllocator.GetEntries(), uiHash, aKey, aValue, aPrevValueFunctor))
        {
            Rehash();
        }
    }

private:
    void Rehash();

    AllocatorType kAllocator; // 18
};

// Stand-in for BSTHashMap<TKey, TValue, BSTDefaultScatterTable>
template <class TKey, class TValue>
class BSTFlexHashMap
{
public:
    typedef BSTScatterTableTraits<
        TKey,
        TValue,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<TKey>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<TKey, TValue, BSTScatterTableDefaultKVStorage> >,
        8>
        Traits;

    void SetAt(const TKey& aKey, const TValue& aValue)
    {
        kTable.SetAt(aKey, aValue);
    }

    unsigned __int64 uiPad0;            // 00
    BSTScatterTableBase<Traits> kTable; // 08
};

namespace NVFlex
{
    namespace timer
    {
        class CPU
        {
        };
    }

    template <class T>
    class Timer
    {
    public:
        Timer(const char* name);
        ~Timer();

    private:
        const char* m_name; // 00
        double m_start;     // 08
        bool m_enabled;     // 10
    };

    // src: PC_PDB_2019
    class CollisionGeometryCache
    {
    public:
        struct ShapeRef
        {
            const hknpShape* shape; // 00

            bool operator==(const ShapeRef& aOther) const { return shape == aOther.shape; }
        };

        struct CachedShape
        {
            ShapeRef ref; // 00
            int lastUsed; // 08
        };

        FlexTriangleMesh* CreateTriangleMesh(hknpShape const* parent, unsigned int key);

    private:
        unsigned __int64 unk00;  // 000: objectInfoArray
        unsigned __int64 unk08;
        unsigned __int64 unk10;
        unsigned __int64 unk18;  // 018: objectMap
        unsigned __int64 unk20;
        unsigned __int64 unk28;
        unsigned __int64 unk30;
        unsigned __int64 unk38;
        unsigned __int64 unk40;
        BSTFlexHashMap<ShapeRef, FlexTriangleMesh*> meshMap;      // 048
        BSTFlexHashMap<FlexTriangleMesh*, CachedShape> meshUsage; // 078
        unsigned __int64 unkA8;  // 0A8: triangleIndices .. shapePrevRotations
        unsigned __int64 unkB0;
        unsigned __int64 unkB8;
        unsigned __int64 unkC0;
        unsigned __int64 unkC8;
        unsigned __int64 unkD0;
        unsigned __int64 unkD8;
        unsigned __int64 unkE0;
        unsigned __int64 unkE8;
        unsigned __int64 unkF0;
        unsigned __int64 unkF8;
        unsigned __int64 unk100;
        unsigned __int64 unk108;
        unsigned __int64 unk110;
        unsigned __int64 unk118;
        unsigned __int64 unk120;
        unsigned __int64 unk128;
        unsigned __int64 unk130;
        unsigned __int64 unk138;
        unsigned __int64 unk140;
        unsigned __int64 unk148;
        unsigned __int64 unk150;
        unsigned __int64 unk158;
        unsigned __int64 unk160;
        unsigned __int64 unk168;
        unsigned __int64 unk170;
        unsigned __int64 unk178;
        unsigned __int64 unk180;
        unsigned __int64 unk188;
        unsigned __int64 unk190;
        unsigned __int64 unk198;
        unsigned __int64 unk1A0;
        unsigned __int64 unk1A8;
        int updateCounter; // 1B0
    };
}

// src: PC_PDB_2019 0x140256f10
FlexTriangleMesh* NVFlex::CollisionGeometryCache::CreateTriangleMesh(hknpShape const* parent, unsigned int key)
{
    Timer<timer::CPU> t("CreateTriangleMesh");

    ShapeRef ref;
    ref.shape = parent;

    FlexTriangleMesh* mesh = flexCreateTriangleMesh();
    meshMap.SetAt(ref, mesh);

    CachedShape c;
    c.ref = ref;
    c.lastUsed = updateCounter;
    meshUsage.SetAt(mesh, c);

    parent->addReference();
    return mesh;
}
}   // namespace f4m_140256f10
