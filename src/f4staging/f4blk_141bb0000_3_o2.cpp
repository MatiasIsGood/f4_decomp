// src/f4staging/f4blk_141bb0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiPoint3A.h"
#include <DirectXMath.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x141bb3080
namespace f4m_141bb3080 {
// Does nothing (an empty override or callback).
void FUN_141bb3080()
{
}
}   // namespace f4m_141bb3080

// @f4 0x141bb3090
namespace f4m_141bb3090 {
extern const __m128 DAT_142c48f50;
extern __declspec(align(16)) const float DAT_142c48f60[4];
extern const __m128 DAT_142e16700;
extern __declspec(align(16)) const float DAT_142e16710[4];
extern __declspec(align(16)) const float DAT_142e16720[4];
extern const __m128 DAT_142e16730;

struct __declspec(align(16)) PackedVector
{
    float values[4];
    PackedVector(__m128 v) { _mm_store_ps(values, v); }
    __m128 andNot(__m128 v) const { return _mm_andnot_ps(*this, v); }
    operator __m128() const { return _mm_load_ps(values); }
};

template <int lane> inline __m128 splat(__m128 v)
{
    return _mm_shuffle_ps(v, v, _MM_SHUFFLE(lane, lane, lane, lane));
}

inline __m128 selectComponents(__m128 mask, __m128 a, __m128 b)
{
    return _mm_or_ps(_mm_and_ps(mask, b), PackedVector(mask).andNot(a));
}

class __declspec(align(16)) NiBound
{
  public:
    NiPoint3 m_kCenter;
    float m_fRadius;
    NiBound(__m128 bound) { _mm_store_ps(&m_kCenter.x, bound); }
    __m128 packed() const { return _mm_load_ps(&m_kCenter.x); }
};

template <class Vector> static inline __m128 rotate(const NiTransform& transform, const __m128& point)
{
    __m128 x = _mm_mul_ps(splat<0>(point), _mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt));
    Vector yAxis = _mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt);
    __m128 y = _mm_mul_ps(splat<1>(point), yAxis);
    __m128 z = _mm_mul_ps(splat<2>(point), _mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

template <class Vector> static inline __m128 transformSphere(const NiTransform& transform, const __m128& sphere)
{
    __m128 factor = splat<3>(_mm_load_ps(&transform.m_Translate.x));
    __m128 center =
        _mm_add_ps(_mm_mul_ps(rotate<Vector>(transform, sphere), factor), _mm_load_ps(&transform.m_Translate.x));
    return selectComponents(DAT_142e16700, center, _mm_mul_ps(factor, sphere));
}

static inline void inverse(const NiTransform& transform, NiTransform& result)
{
    __m128 z = _mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt);
    __m128 x = _mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt);
    __m128 w = DAT_142c48f50;
    PackedVector xyLow = _mm_shuffle_ps(x, y, 0x44);
    PackedVector xyHigh = _mm_shuffle_ps(x, y, 0xee);
    __m128 translation = _mm_load_ps(&transform.m_Translate.x);
    PackedVector zwLow = _mm_shuffle_ps(z, w, 0x44);
    PackedVector zwHigh = _mm_shuffle_ps(z, w, 0xee);
    _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, _mm_shuffle_ps(xyLow, zwLow, 0x88));
    _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, _mm_shuffle_ps(xyLow, zwLow, 0xdd));
    _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, _mm_shuffle_ps(xyHigh, zwHigh, 0x88));
    __m128 inverseScale = _mm_div_ps(_mm_load_ps(DAT_142c48f60), splat<3>(translation));
    __m128 shift = _mm_mul_ps(rotate<__m128>(result, _mm_sub_ps(_mm_setzero_ps(), translation)), inverseScale);
    shift = _mm_shuffle_ps(shift, shift, 0x27);
    shift = _mm_move_ss(shift, inverseScale);
    _mm_store_ps(&result.m_Translate.x, _mm_shuffle_ps(shift, shift, 0x27));
}

inline __m128 sumSquaresXYZ(__m128 difference)
{
    __m128 sum = _mm_mul_ps(difference, difference);
    __m128 zy = _mm_shuffle_ps(sum, sum, 0x66);
    sum = _mm_add_ss(sum, zy);
    zy = splat<1>(zy);
    sum = _mm_add_ss(sum, zy);
    return splat<0>(sum);
}

// The fourth lane holds radius. If either sphere contains the other, keep the larger one.
inline __m128 mergeSpheres(__m128 a, __m128 b)
{
    __m128 comparison = splat<3>(_mm_cmple_ps(a, b));
    __m128 half = _mm_load_ps(DAT_142e16710);
    __m128 mask = _mm_load_ps(DAT_142e16720);
    __m128 one = _mm_load_ps(DAT_142c48f60);
    PackedVector difference = _mm_sub_ps(a, b);
    PackedVector distance = _mm_sqrt_ps(sumSquaresXYZ(difference));
    __m128 scaledDelta = _mm_mul_ps(_mm_add_ps(distance, difference), half);
    __m128 reciprocal = _mm_div_ps(one, distance);
    __m128 radius = _mm_mul_ps(_mm_add_ps(_mm_add_ps(distance, b), a), half);
    __m128 weight = _mm_mul_ps(scaledDelta, reciprocal);
    __m128 center = _mm_add_ps(_mm_mul_ps(splat<3>(weight), difference), b);
    __m128 merged = selectComponents(mask, center, radius);
    __m128 absolute = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), difference), difference);
    __m128 contained = splat<3>(_mm_cmple_ps(distance, absolute));
    __m128 larger = selectComponents(comparison, a, b);
    return selectComponents(contained, merged, larger);
}

template <class T> struct SkinIterator
{
    T* cursor;

    SkinIterator(T* p) : cursor(p) {}
    SkinIterator& operator++()
    {
        ++cursor;
        return *this;
    }
    T& operator*() const { return *cursor; }
    T* operator->() const { return cursor; }
    bool operator!=(const SkinIterator& other) const { return cursor != other.cursor; }
};

class NiObject : public NiRefObject
{
};
class NiAVObject : public NiObject
{
  public:
    unsigned char objectNet[24];
    NiAVObject* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

template <class T> struct SkinArray : BSTArray<T, BSTArrayHeapAllocator>
{
    T* storage() const { return static_cast<T*>(data); }
    T* begin() const { return !size ? 0 : storage(); }
    T* end() const { return !size ? 0 : storage() + size; }
};

namespace BSSkin
{
struct BoundTransform
{
    NiBound Bound;
    NiTransform Transform;
};
class BoneData : public NiObject
{
  public:
    BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> DataA;
    BoundTransform* begin() const { return !DataA.size ? 0 : static_cast<BoundTransform*>(DataA.pBuffer); }
};
class Instance : public NiObject
{
  public:
    BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
    SkinArray<const NiTransform*> BoneTransA;
    NiPointer<BoneData> spBoneData;
    const NiAVObject* pRootParent;
    void UpdateModelBound(NiBound& arBound);
};
}

// src: PC_PDB_2019 0x141bb3090
void BSSkin::Instance::UpdateModelBound(NiBound& arBound)
{
    SkinIterator<const NiTransform*> bone = BoneTransA.begin();
    SkinIterator<BSSkin::BoundTransform> entry = spBoneData->begin();
    __m128 bound =
        (*bone ? NiBound(transformSphere<PackedVector>(**bone, entry->Bound.packed())) : NiBound(DAT_142e16730)).packed();
    while (++bone != SkinIterator<const NiTransform*>(BoneTransA.end()))
    {
        ++entry;
        if (*bone)
            bound = mergeSpheres(bound, transformSphere<__m128>(**bone, entry->Bound.packed()));
    }
    NiTransform worldToRootParent;
    worldToRootParent.m_fScale = 1.0f;
    inverse(pRootParent->m_kWorld, worldToRootParent);
    _mm_store_ps(&arBound.m_kCenter.x, transformSphere<__m128>(worldToRootParent, bound));
}
}   // namespace f4m_141bb3090

// @f4 0x141bb33a0
namespace f4m_141bb33a0 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

struct Created;
struct Owner;

Created* FUN_141bb2eb0(void* a_memory);
void FUN_141bb2890(Owner* a_owner, Created* a_created, void* a_context);
void FUN_141bb38b0(Owner* a_owner, Created* a_created, void* a_context);

Created* FUN_141bb33a0(Owner* a_owner, void* a_context)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(0xC0, 0x10, true);
	Created* created = memory ? FUN_141bb2eb0(memory) : 0;
	FUN_141bb2890(a_owner, created, a_context);
	FUN_141bb38b0(a_owner, created, a_context);
	return created;
}
}   // namespace f4m_141bb33a0

// @f4 0x141bb3570
namespace f4m_141bb3570 {
struct NiMatrix3
{
    float entry[3][4];
};

struct NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiNode;

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
public:
    void* name;
    void* controllers;
    void* extraData;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    float worldBound[4];
    void* collisionObject;
    uint64_t flags;
    uint64_t unk110;
    uint64_t unk118;
};

class NiNode : public NiAVObject
{
public:
    BSTArrayHeapAllocator childrenAllocator;
    BSTArrayBase children;
    uint64_t unk138;
};

class BSFlattenedBoneTree : public NiNode
{
public:
    // One flattened bone; its world transform sits at 0x40.
    struct Bone
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        NiTransform world;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
    };

    // src: PC_PDB_2019 0x141bb3570 (callees)
    static const BSFlattenedBoneTree* Find(const NiAVObject* a_root, int a_depth);
    NiNode* GetOrCreateBoneNode(int a_index, bool& a_created);

    // Index of the bone whose world transform is a_world, or -1.  src: reasoned name
    int64_t GetBoneIndex(const NiTransform* a_world) const
    {
        const char* address = reinterpret_cast<const char*>(a_world);
        const char* first = reinterpret_cast<const char*>(bones);
        int64_t index = -1;
        if (address >= first && address < reinterpret_cast<const char*>(bones + boneCount)) {
            index = static_cast<size_t>(address - first) / sizeof(Bone);
            if (a_world != &bones[index].world) {
                index = -1;
            }
        }
        return index;
    }

    int32_t boneCount;
    Bone* bones;
};

namespace BSSkin
{
    class Instance : public NiObject
    {
    public:
        void MakeBonesReal();

        BSTArrayHeapAllocator bonesAllocator;
        BSTArrayBase bones;
        BSTArrayHeapAllocator worldTransformsAllocator;
        BSTArrayBase worldTransforms;
        void* boneData;
        NiAVObject* rootNode;
    };
}

// Replaces the skin's flattened bone references with real bone nodes.
// src: PC_PDB_2019 0x141bb3570
void BSSkin::Instance::MakeBonesReal()
{
    BSFlattenedBoneTree* tree = const_cast<BSFlattenedBoneTree*>(BSFlattenedBoneTree::Find(rootNode, 2));
    if (tree) {
        bool created = false;
        for (uint32_t i = 0; i < worldTransforms.size; ++i) {
            NiNode** boneNodes = static_cast<NiNode**>(bonesAllocator.data);
            if (!boneNodes[i]) {
                const NiTransform** transforms = static_cast<const NiTransform**>(worldTransformsAllocator.data);
                int index = static_cast<int>(tree->GetBoneIndex(transforms[i]));
                if (index != 0) {
                    NiNode* node = tree->GetOrCreateBoneNode(index, created);
                    if (node && i < worldTransforms.size) {
                        static_cast<NiNode**>(bonesAllocator.data)[i] = node;
                        static_cast<const NiTransform**>(worldTransformsAllocator.data)[i] = &node->world;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_141bb3570

// @f4 0x141bb36d0
namespace f4m_141bb36d0 {
class NiObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiTimeController;
class NiExtraDataContainer;
class NiNode;

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

namespace BSSkin {

class BoneData;

class Instance : public NiObject {
public:
    void GetWorldToSkinTransform(NiTransform& arWorldToSkin) const;

    BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
    BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;
    NiPointer<BoneData> spBoneData;
    const NiAVObject* pRootParent;
    NiPoint3A* pScaleA;
    BSSpinLock ProcessingBonesLock;
    NiTransform kPivotOriginOffset;
    void* pvBoneMatrices;
    void* pvPrevBoneMatrices;
    unsigned int uiNumMatrices;
    unsigned int uiNumRegisters;
    unsigned int uiAllocatedSize;
    unsigned int uiFrameID;
};

// src: PC_PDB_2019 0x141bb36d0
void Instance::GetWorldToSkinTransform(NiTransform& arWorldToSkin) const
{
    using namespace DirectX;

    const NiTransform& kWorld = pRootParent->m_kWorld;

    XMMATRIX mRotation(
        _mm_load_ps(kWorld.m_Rotate.m_pEntry[0].m_pt),
        _mm_load_ps(kWorld.m_Rotate.m_pEntry[1].m_pt),
        _mm_load_ps(kWorld.m_Rotate.m_pEntry[2].m_pt),
        g_XMIdentityR3.v);
    XMMATRIX mInverseRotation;

    // Q14: DirectX::XMMatrixTranspose expanded so the translation/scale load sits before the last
    // row-pair shuffle and the 4th transposed row is written, matching register coloring (xmm1-xmm3).
    XMVECTOR vTemp1 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(1, 0, 1, 0));
    XMVECTOR vTemp3 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(3, 2, 3, 2));
    XMVECTOR vTemp2 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(1, 0, 1, 0));
    XMVECTOR vTranslateScale = _mm_load_ps(&kWorld.m_Translate.x);
    XMVECTOR vTemp4 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(3, 2, 3, 2));

    mInverseRotation.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
    mInverseRotation.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
    mInverseRotation.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
    mInverseRotation.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));

    XMVECTOR vInvScale = XMVectorReciprocal(XMVectorSplatW(vTranslateScale));
    XMVECTOR vNegTranslate = XMVectorNegate(vTranslateScale);

    _mm_store_ps(arWorldToSkin.m_Rotate.m_pEntry[0].m_pt, mInverseRotation.r[0]);
    _mm_store_ps(arWorldToSkin.m_Rotate.m_pEntry[1].m_pt, mInverseRotation.r[1]);
    _mm_store_ps(arWorldToSkin.m_Rotate.m_pEntry[2].m_pt, mInverseRotation.r[2]);

    XMVECTOR vRotatedTranslate =
        XMVectorSplatX(vNegTranslate) * mInverseRotation.r[0] +
        XMVectorSplatY(vNegTranslate) * mInverseRotation.r[1] +
        XMVectorSplatZ(vNegTranslate) * mInverseRotation.r[2];
    XMVECTOR vInvTranslate = XMVectorMultiply(vRotatedTranslate, vInvScale);

    XMVECTOR vSwapped = _mm_shuffle_ps(vInvTranslate, vInvTranslate, _MM_SHUFFLE(0, 2, 1, 3));
    vSwapped = _mm_move_ss(vSwapped, vInvScale);
    _mm_store_ps(&arWorldToSkin.m_Translate.x, _mm_shuffle_ps(vSwapped, vSwapped, _MM_SHUFFLE(0, 2, 1, 3)));
}

}
}   // namespace f4m_141bb36d0

// @f4 0x141bb3860
namespace f4m_141bb3860 {
struct Object;

struct Member10_Object
{
	char data[0x18];
};

struct Member28_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member28_Object k28;
	unsigned __int64 u40;
};

void FUN_141bb5110(void*);
unsigned __int64 FUN_141bb51a0(void*, unsigned int);
void FUN_141bb5230(unsigned __int64, unsigned int);

void FUN_141bb3860(Object* apThis, unsigned int auiArg1)
{
	FUN_141bb5110(&apThis->k10);
	unsigned __int64 r1 = FUN_141bb51a0(&apThis->k28, (unsigned int)auiArg1);
	unsigned __int64 v0 = apThis->u40;
	if (v0)
	{
	unsigned __int64 v1 = r1;
	FUN_141bb5230(v0 + 0x10, (unsigned int)auiArg1);
	}
}
}   // namespace f4m_141bb3860

// @f4 0x141bb38b0
namespace f4m_141bb38b0 {
struct NiTransform {
  float rotation[3][4];
  float translation[3];
  float scale;
};
struct NiObject {
  void *dispatch;
  unsigned references;
};
struct NiAVObject : NiObject {
  const char *name;
  void *controllers;
  void *extraData;
  NiAVObject *parent;
  NiTransform local;
  NiTransform world;
  float worldBound[4];
  NiTransform previousWorld;
  void *collisionObject;
  unsigned __int64 flags;
  size_t userData;
  float fadeAmount;
  signed char multType, meshLODFadingLevel, previousMeshLODFadingLevel,
      meshLODLevel;
};
struct BoneRecord {
  NiTransform local, world;
  unsigned short hierarchy[4];
  NiAVObject *node;
  void *recordMetadata[2];
};
struct BSFlattenedBoneTree : NiAVObject {
  void *childArrayVtable;
  NiAVObject **children;
  unsigned short childCapacity, childCount, filledChildren, growth;
  unsigned dirtyState;
  float meshLODFadeAmount;
  int boneCount;
  BoneRecord *bones;
  int indexOf(NiTransform *transform) const {
    size_t address = reinterpret_cast<size_t>(transform);
    size_t begin = reinterpret_cast<size_t>(bones);
    if (address >= begin &&
        address < reinterpret_cast<size_t>(bones + boneCount)) {
      size_t index = (reinterpret_cast<unsigned char *>(transform) -
                      reinterpret_cast<unsigned char *>(bones)) /
                     sizeof(BoneRecord);
      if (transform == &bones[index].world)
        return static_cast<int>(index);
    }
    return -1;
  }
};
extern BSFlattenedBoneTree *FUN_141ba1eb0(NiAVObject *, int);
extern NiAVObject *FUN_141ba1c10(BSFlattenedBoneTree *, int);
extern void FUN_141b10830(unsigned *, NiObject *, unsigned);
struct CloneEntry {
  NiObject *original;
  NiObject *clone;
  CloneEntry *next;
};
struct CloneMap {
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  CloneEntry *sentinel;
  void *storage;
  CloneEntry *entries;
  bool lookup(NiObject *key, NiAVObject *&result) const {
    unsigned hash;
    FUN_141b10830(&hash, key, 0);
    CloneEntry *entry = entries;
    CloneEntry *match = 0;
    if (entry)
      entry += (static_cast<size_t>(capacity - 1) & hash);
    if (entry && entry->next) {
      do {
        if (entry->original == key) {
          match = entry;
          break;
        }
        entry = entry->next;
      } while (entry && entry != sentinel);
    }
    bool found = match != 0;
    if (found)
      result = static_cast<NiAVObject *>(match->clone);
    return found;
  }
};

struct NiCloningProcess {
  CloneMap cloneMap;
};
template <class T> struct SkinArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct SkinInstance : NiObject {
  SkinArray<NiAVObject *> nodes;
  SkinArray<NiTransform *> transforms;
  void *skinData;
  NiAVObject *root;
};

// src: reasoned from BSSkin::Instance RTTI and the clone construction path.
void RemapClonedSkinBones(SkinInstance *source, SkinInstance *copy,
                          NiCloningProcess &process) {
  const CloneMap &map = process.cloneMap;
  NiAVObject *root = 0;
  BSFlattenedBoneTree *oldTree = 0;
  BSFlattenedBoneTree *newTree = 0;
  bool found = map.lookup(source->root, root);
  bool treesLoaded = false;
  copy->root = found ? root : source->root;
  for (unsigned i = 0; i < source->transforms.size; ++i) {
    NiAVObject *cloned = 0;
    if (source->nodes[i]) {
      copy->nodes[i] =
          map.lookup(source->nodes[i], cloned) ? cloned : source->nodes[i];
      copy->transforms[i] = &copy->nodes[i]->world;
    } else {
      copy->nodes[i] = 0;
      copy->transforms[i] = 0;
      if (!treesLoaded) {
        oldTree = FUN_141ba1eb0(source->root, 1);
        newTree = FUN_141ba1eb0(copy->root, 1);
        treesLoaded = true;
      }
      if (!oldTree)
        continue;
      NiTransform *originalTransform = source->transforms[i];
      int index = oldTree->indexOf(originalTransform);
      if (index < 0)
        continue;
      NiAVObject *node = FUN_141ba1c10(oldTree, index);
      if (node) {
        copy->nodes[i] = map.lookup(node, cloned) ? cloned : node;
        copy->transforms[i] = &copy->nodes[i]->world;
      } else if (newTree) {
        BoneRecord &bone = newTree->bones[index];
        copy->transforms[i] = bone.node ? &bone.node->world : &bone.world;
      }
    }
  }
}
}   // namespace f4m_141bb38b0

// @f4 0x141bb3c10
namespace f4m_141bb3c10 {
class NiObject;
class NiCloningProcess;
class NiNode;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    __forceinline bool Contains(K akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound != nullptr;
    }

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

class NiAVObject;

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T>
class BSTArrayOfPointers {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : data); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : data + size); }

    T* data;
    unsigned int capacity;
    uint32_t pad0C;
    unsigned int size;
    uint32_t pad14;
};

namespace BSSkin {
    // src: PC_PDB_2019 (class and member names)
    class Instance {
    public:
        virtual ~Instance();

        bool NeedClone(NiCloningProcess& arProcess) const;

        uint64_t uiRefCount;
        BSTArrayOfPointers<const NiAVObject*> BoneA;
        BSTArrayOfPointers<const void*> BoneTransA;
        void* spBoneData;
        const NiAVObject* pRootParent;
    };
}

// src: PC_PDB_2019 0x141bb3c10
bool BSSkin::Instance::NeedClone(NiCloningProcess& arProcess) const
{
    bool bNeed = arProcess.m_kCloneMap.Contains(reinterpret_cast<NiObject*>(const_cast<NiAVObject*>(pRootParent)));
    if (!bNeed) {
        for (auto iter = BoneA.begin(), last = BoneA.end(); iter != last; ++iter) {
            bNeed = arProcess.m_kCloneMap.Contains(reinterpret_cast<NiObject*>(const_cast<NiAVObject*>(*iter)));
            if (bNeed) {
                break;
            }
        }
    }
    return bNeed;
}
}   // namespace f4m_141bb3c10

// @f4 0x141bb3d60
namespace f4m_141bb3d60 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

class BSShaderPropertyLightData : public NiRefObject {
public:
    BSShaderPropertyLightData* FUN_141bb4920(uint32_t count);

    uint8_t unk10[0x18];
};

struct LightDataPointer {
    __forceinline LightDataPointer& operator=(NiRefObject* other) {
        NiRefObject* old = object;
        if (old != other) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            object = other;
            if (old && !_InterlockedDecrement(&old->refCount)) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiRefObject* object;
};

struct LightingProperty {
    void FUN_141bb3d60();

    uint8_t unk00[0x38];
    uint32_t lightCount;
    uint32_t pad3c;
    LightDataPointer lightData;
};

// Creates the light data on first use.
void LightingProperty::FUN_141bb3d60() {
    if (!lightData.object) {
        void* memory = GetMemoryManager()->Allocate(0x28, 0, false);
        BSShaderPropertyLightData* data = memory ? static_cast<BSShaderPropertyLightData*>(memory)->FUN_141bb4920(lightCount) : 0;
        lightData = data;
    }
}
}   // namespace f4m_141bb3d60

// @f4 0x141bb3e50
namespace f4m_141bb3e50 {
void FUN_141bb2770();
void FUN_141bb2e20();
void FUN_141bba390(const char*, void (*)());

void FUN_141bb3e50()
{
    FUN_141bba390("BSSkin::BoneData", FUN_141bb2770);
    FUN_141bba390("BSSkin::Instance", FUN_141bb2e20);
}
}   // namespace f4m_141bb3e50

// @f4 0x141bb3e90
namespace f4m_141bb3e90 {
void FUN_141bba3c0(const char* name);

void FUN_141bb3e90()
{
    FUN_141bba3c0("BSSkin::BoneData");
    FUN_141bba3c0("BSSkin::Instance");
}
}   // namespace f4m_141bb3e90

// @f4 0x141bb3ee0
namespace f4m_141bb3ee0 {
struct BinaryStream;
struct ExtraData
{
    uint8_t streamFields[0x40];
};

struct ObjectRecord
{
    uint64_t headerData[2];
    ExtraData extraData;
};

struct SaveContext
{
    BinaryStream* stream;
    uint32_t FUN_141bb3ee0(ObjectRecord* record);
};

void FUN_141bb2520(ObjectRecord* record, BinaryStream* stream);
void FUN_141b90070(ExtraData* extraData, BinaryStream* stream);

uint32_t SaveContext::FUN_141bb3ee0(ObjectRecord* record)
{
    FUN_141bb2520(record, stream);
    FUN_141b90070(&record->extraData, stream);
    return 1;
}
}   // namespace f4m_141bb3ee0

// @f4 0x141bb3f30
namespace f4m_141bb3f30 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
};

void FUN_141bb2570(Arg1*, unsigned __int64);
void FUN_141b900c0(void*, unsigned __int64);

unsigned int FUN_141bb3f30(Object* apThis, Arg1* apArg1)
{
	FUN_141bb2570(apArg1, apThis->u0);
	FUN_141b900c0(&apArg1->k10, apThis->u0);
	return 1;
}
}   // namespace f4m_141bb3f30

// @f4 0x141bb3f90
namespace f4m_141bb3f90 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket_141bb3f90
{
    uint64_t key;       // 0x00
    uint64_t value;     // 0x08
    TableBucket_141bb3f90* next;  // 0x10
};

struct HashTable_141bb3f90
{
    uint8_t unk00[0xc];
    uint32_t mask;         // 0x0c
    uint8_t unk10[0x8];
    TableBucket_141bb3f90* end;      // 0x18
    uint8_t unk20[0x8];
    TableBucket_141bb3f90* buckets;  // 0x28
};

// A lookup request: where to report the result flag, the table, and where
// the found value goes.
struct LookupRequest_141bb3f90
{
    uint8_t* status;                 // 0x00
    HashTable_141bb3f90* table;      // 0x08
    uint64_t* out;                   // 0x10
};

// Hashes a key into the table's bucket index space.
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

// Looks a key up in the request's table, stores the value and a found flag.
int FUN_141bb3f90(LookupRequest_141bb3f90* request, const uint64_t* key)
{
    uint64_t keyValue = *key;
    uint64_t* out = request->out;
    HashTable_141bb3f90* table = request->table;

    uint32_t hash;
    FUN_141b10830(&hash, keyValue, 0);

    TableBucket_141bb3f90* buckets = table->buckets;
    TableBucket_141bb3f90* found = nullptr;
    if (buckets != nullptr)
    {
        TableBucket_141bb3f90* bucket = &buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == keyValue)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    *request->status = any;

    int unfound = *request->status == 0;
    return unfound;
}
}   // namespace f4m_141bb3f90
