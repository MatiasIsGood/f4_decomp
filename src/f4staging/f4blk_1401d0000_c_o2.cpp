// src/f4staging/f4blk_1401d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <stdint.h>

// @f4 0x1401dc060
namespace f4m_1401dc060 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* FUN_141b138a0(SlotQueue* queue, unsigned long long size);

void** FUN_1401dc060(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(FUN_141b138a0(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1401dc060

// @f4 0x1401dc0f0
namespace f4m_1401dc0f0 {
struct TreeKey
{
	uint64_t high;
	uint64_t low;
};

struct TreeNode
{
	TreeKey key;
	TreeNode* left;
	TreeNode* right;
	TreeNode* parent;
	uint64_t color;
};

// Shared sentinel node that stands in for null children.
extern TreeNode DAT_1436cb6c0;

void FUN_1401da510(TreeNode** root, TreeNode* node, TreeNode** inserted);

struct NodePtr
{
	TreeNode* node;

	NodePtr(TreeNode* n) : node(n) {}
};

inline bool KeyLess(const NodePtr& lhs, const NodePtr& rhs)
{
	bool sameHigh = lhs.node->key.high == rhs.node->key.high;
	bool lowLess = lhs.node->key.low < rhs.node->key.low;
	bool highLess = lhs.node->key.high < rhs.node->key.high;
	return (lowLess & sameHigh) | highLess;
}

inline NodePtr NilIfNull(TreeNode* n)
{
	return n ? NodePtr(n) : NodePtr(&DAT_1436cb6c0);
}

// Inserts a node into the owner's tree and keeps the cached smallest node current.
void FUN_1401dc0f0(char* owner, TreeNode* node)
{
	TreeNode** first = reinterpret_cast<TreeNode**>(owner + 0x2490);
	if (KeyLess(NilIfNull(node), NilIfNull(*first)))
		*first = node;
	TreeNode* inserted;
	FUN_1401da510(reinterpret_cast<TreeNode**>(owner + 0x2488), node, &inserted);
}
}   // namespace f4m_1401dc0f0

// @f4 0x1401dc180
namespace f4m_1401dc180 {
struct TreeNode_1401dc180 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_1401dc180* next;
};

struct NodePtr_1401dc180 {
    TreeNode_1401dc180* p;
    NodePtr_1401dc180(TreeNode_1401dc180* x) : p(x) {}
    NodePtr_1401dc180(const NodePtr_1401dc180& o) : p(o.p) {}
};

extern TreeNode_1401dc180 DAT_1436cb6c0;
extern "C" void FUN_1401da510(void* tree, TreeNode_1401dc180* node, TreeNode_1401dc180** outInserted);

struct Owner_1401dc180 {
    uint8_t headerBlock[0x2488];
    void* treeRoot;
    TreeNode_1401dc180* minNode;
};

static inline bool KeyLess_1401dc180(const TreeNode_1401dc180* a, const TreeNode_1401dc180* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x2488)
void SpliceListToTree_1401dc180(Owner_1401dc180* owner, TreeNode_1401dc180** listHead) {
    TreeNode_1401dc180* node = *listHead;
    while (node != 0) {
        TreeNode_1401dc180* next = node->next;
        NodePtr_1401dc180 curMin = owner->minNode ? NodePtr_1401dc180(owner->minNode) : NodePtr_1401dc180(&DAT_1436cb6c0);
        if (KeyLess_1401dc180(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_1401dc180* inserted;
        FUN_1401da510(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_1401dc180

// @f4 0x1401dc240
namespace f4m_1401dc240 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey DAT_1436cb6c0;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_1401dc240(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436cb6c0);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436cb6c0);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_1401dc240

// @f4 0x1401dc370
namespace f4m_1401dc370 {
struct HashKey_1401dc370
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1401dc370** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1401dc370* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1401dc370** FUN_1401dc370(HashTable* table, const HashKey_1401dc370* key, HashKey_1401dc370* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1401dc370** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1401dc370** slot = &table->entries[index];
        HashKey_1401dc370* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_1401dc370

// @f4 0x1401dc5e0
namespace f4m_1401dc5e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct AtomicValue
{
    volatile uint32_t value;

    AtomicValue(uint32_t v) : value(v) {}
};

struct UpgradeLock
{
    uint32_t value;

    uint32_t CompareExchange(uint32_t newValue, uint32_t expected)
    {
        AtomicValue exchange(newValue);
        AtomicValue comparand(expected);
        return _InterlockedCompareExchange(reinterpret_cast<long*>(&value), exchange.value, comparand.value);
    }

    bool FUN_1401dc5e0(uint32_t& spinCount);
};

bool UpgradeLock::FUN_1401dc5e0(uint32_t& spinCount)
{
    bool acquired = CompareExchange(0x80000000, 1) == 1;
    if (!acquired)
    {
        _InterlockedDecrement(reinterpret_cast<long*>(&value));
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    else
        _mm_mfence();
    return acquired;
}
}   // namespace f4m_1401dc5e0

// @f4 0x1401dc6a0
namespace f4m_1401dc6a0 {
class CachedObject;

class Container
{
public:
    void FUN_1401dc6a0(CachedObject* object);

    uint8_t unknown000[0x2490];
    CachedObject* unknown2490;
};

CachedObject* FUN_1401d7e40(CachedObject* object);
void FUN_1401db4d0(CachedObject* object);

void Container::FUN_1401dc6a0(CachedObject* object)
{
    if (object == unknown2490)
        unknown2490 = FUN_1401d7e40(object);
    FUN_1401db4d0(object);
}
}   // namespace f4m_1401dc6a0

// @f4 0x1401dc710
namespace f4m_1401dc710 {
class LipSynchAnimEntryDB
{
public:
    int FUN_1401dc710() const;
};

int LipSynchAnimEntryDB::FUN_1401dc710() const
{
    return 0;
}
}   // namespace f4m_1401dc710

// @f4 0x1401dc720
namespace f4m_1401dc720 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1401dc720(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1401dc720

// @f4 0x1401dc740
namespace f4m_1401dc740 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1401dc740(void **item);
};

bool HolderStub::FUN_1401dc740(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1401dc740

// @f4 0x1401dc780
namespace f4m_1401dc780 {
struct FormHandle {
    uint32_t id;

    FormHandle* FUN_1401dc780(const FormHandle& source);
};

FormHandle* FormHandle::FUN_1401dc780(const FormHandle& source)
{
    id = source.id;
    return this;
}
}   // namespace f4m_1401dc780

// @f4 0x1401dc790
namespace f4m_1401dc790 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401dc790(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401dc790

// @f4 0x1401dc7e0
namespace f4m_1401dc7e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401dc7e0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401dc7e0

// @f4 0x1401dcb10
namespace f4m_1401dcb10 {
// FUN_1401dcb10: calls virtual function 9 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1401dcb10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();  // 48
};

struct Object_1401dcb10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1401dcb10* inner;  // 28

    void FUN_1401dcb10();
};

void Object_1401dcb10::FUN_1401dcb10()
{
    inner->Unk09();
}
}   // namespace f4m_1401dcb10

// @f4 0x1401dcb30
namespace f4m_1401dcb30 {
// Height offset added to the stored z coordinate.
extern float DAT_1436da5c8;

struct Point3
{
    float x;
    float y;
    float z;
};

struct WorldPoint
{
    char pad00[0x28];
    float x;
    float y;
    float z;
};

struct PointHolder
{
    char pad00[0x50];
    WorldPoint* point;
};

// Copies a position onto the holder's point, lifting z by the stored offset.
void FUN_1401dcb30(PointHolder* holder, const Point3* source)
{
    WorldPoint* point = holder->point;
    __m128 x = _mm_load_ss(&source->x);
    float z = DAT_1436da5c8 + source->z;
    float y = source->y;
    _mm_store_ss(&point->x, x);
    point->z = z;
    point->y = y;
}
}   // namespace f4m_1401dcb30

// @f4 0x1401dcb60
namespace f4m_1401dcb60 {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct Offset010
{
    uint8_t unknown000[0x28];
    Vector3 position;
    Vector3 delta;
};

struct Object
{
    uint8_t unknown000[0x50];
    Offset010* offset010;
};

void FUN_1401dcb60(Object* object, const Vector3* source)
{
    Offset010* offset010 = object->offset010;
    float dz = source->z - offset010->position.z;
    float dx = source->x - offset010->position.x;
    float dy = source->y - offset010->position.y;
    offset010->delta.z = dz;
    offset010->delta.x = dx;
    offset010->delta.y = dy;
}
}   // namespace f4m_1401dcb60

// @f4 0x1401dcba0
namespace f4m_1401dcba0 {
extern const __m128 DAT_142c5aed0;
extern const __m128 DAT_142c5af30;

class NiCamera;
class NiExtraDataContainer;
class NiNode;
class NiTimeController;
class TESCameraState;
class NiUpdateData;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;

    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject
{
};

template <class T>
class BSTPointDefaultOps;

template <class T, class Ops>
class BSTPoint2
{
public:
    T x;
    T y;
};

template <class T, class Ops>
class BSTPoint3
{
public:
    T x;
    T y;
    T z;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class TESCamera
{
public:
    virtual ~TESCamera();

    BSTPoint2<float, BSTPointDefaultOps<float> > RotationInput;
    BSTPoint3<float, BSTPointDefaultOps<float> > TranslationInput;
    float fZoomInput;
    NiPointer<NiNode> spCameraRoot;
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spCurrentState;
    bool bEnabled;
};

class LocalMapCamera : public TESCamera
{
public:
    void SetZRotation(float afRot);

    class DefaultState;
    NiPoint3 MaxExtent;
    NiPoint3 MinExtent;
    BSTSmartPointer<DefaultState, BSTSmartPointerIntrusiveRefCount> spDefaultState;
    NiPointer<NiCamera> spCamera;
    float fZRotation;
};

class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

namespace DirectX
{
    void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

static inline void MakeZRotationMatrix(NiMatrix3& arOut, float afAngle)
{
    float fSin;
    float fCos;
    DirectX::XMScalarSinCos(&fSin, &fCos, -afAngle);
    __m128 vSin = _mm_set_ss(fSin);
    __m128 vCos = _mm_set_ss(fCos);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    _mm_store_ps(arOut.m_pEntry[0].m_pt, vCos);
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DAT_142c5af30);
    _mm_store_ps(arOut.m_pEntry[1].m_pt, vCos);
    _mm_store_ps(arOut.m_pEntry[2].m_pt, DAT_142c5aed0);
}

// src: PC_PDB_2019 0x1401dcba0
void LocalMapCamera::SetZRotation(float afRot)
{
    fZRotation = afRot;

    // Q14: camRotation and updateData share stack slot [rbp-0x50] in the original binary.
    union
    {
        NiMatrix3 camRotation;
        NiUpdateData updateData;
    };

    __m128 zero = _mm_setzero_ps();
    _mm_store_ps(camRotation.m_pEntry[0].m_pt, zero);
    _mm_store_ps(camRotation.m_pEntry[1].m_pt, zero);
    _mm_store_ps(camRotation.m_pEntry[2].m_pt, zero);
    camRotation.m_pEntry[0].v.x = 0.0f;
    camRotation.m_pEntry[1].v.x = 0.0f;
    camRotation.m_pEntry[2].v.x = 1.0f;
    camRotation.m_pEntry[0].v.y = 0.0f;
    camRotation.m_pEntry[1].v.y = 1.0f;
    camRotation.m_pEntry[2].v.y = 0.0f;
    camRotation.m_pEntry[0].v.z = -1.0f;
    camRotation.m_pEntry[1].v.z = 0.0f;
    camRotation.m_pEntry[2].v.z = 0.0f;

    NiMatrix3 zRot;
    MakeZRotationMatrix(zRot, afRot);
    __m128 rot0 = _mm_load_ps(zRot.m_pEntry[0].m_pt);
    __m128 rot1 = _mm_load_ps(zRot.m_pEntry[1].m_pt);
    __m128 rot2 = _mm_load_ps(zRot.m_pEntry[2].m_pt);

    // Q14: match the inlined NiMatrix3::operator* SIMD schedule and NiMatrix3::operator= lane stores.
    __m128 col0 = _mm_load_ps(camRotation.m_pEntry[0].m_pt);
    __m128 col1 = _mm_load_ps(camRotation.m_pEntry[1].m_pt);
    NiPoint4 col0X;
    _mm_store_ps(col0X.m_pt, _mm_mul_ps(_mm_shuffle_ps(col0, col0, 0x00), rot0));
    __m128 out0 = _mm_add_ps(
        _mm_add_ps(_mm_load_ps(col0X.m_pt), _mm_mul_ps(_mm_shuffle_ps(col0, col0, 0x55), rot1)),
        _mm_mul_ps(_mm_shuffle_ps(col0, col0, 0xaa), rot2));
    __m128 out1 = _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(col1, col1, 0x00), rot0), _mm_mul_ps(_mm_shuffle_ps(col1, col1, 0x55), rot1)),
        _mm_mul_ps(_mm_shuffle_ps(col1, col1, 0xaa), rot2));
    __m128 col2 = _mm_load_ps(camRotation.m_pEntry[2].m_pt);
    __m128 out2 = _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(col2, col2, 0x00), rot0), _mm_mul_ps(_mm_shuffle_ps(col2, col2, 0x55), rot1)),
        _mm_mul_ps(_mm_shuffle_ps(col2, col2, 0xaa), rot2));

    NiMatrix3& localRotate = spCameraRoot.m_pObject->m_kLocal.m_Rotate;
    _mm_store_ss(&localRotate.m_pEntry[0].v.x, out0);
    _mm_store_ss(&localRotate.m_pEntry[1].v.x, out1);
    _mm_store_ss(&localRotate.m_pEntry[0].v.y, _mm_shuffle_ps(out0, out0, 0x55));
    _mm_store_ss(&localRotate.m_pEntry[0].v.z, _mm_shuffle_ps(out0, out0, 0xaa));
    _mm_store_ss(&localRotate.m_pEntry[0].v.w, _mm_shuffle_ps(out0, out0, 0xff));
    _mm_store_ss(&localRotate.m_pEntry[1].v.y, _mm_shuffle_ps(out1, out1, 0x55));
    _mm_store_ss(&localRotate.m_pEntry[1].v.z, _mm_shuffle_ps(out1, out1, 0xaa));
    _mm_store_ss(&localRotate.m_pEntry[1].v.w, _mm_shuffle_ps(out1, out1, 0xff));
    _mm_store_ss(&localRotate.m_pEntry[2].v.x, out2);
    _mm_store_ss(&localRotate.m_pEntry[2].v.y, _mm_shuffle_ps(out2, out2, 0x55));
    _mm_store_ss(&localRotate.m_pEntry[2].v.z, _mm_shuffle_ps(out2, out2, 0xaa));
    _mm_store_ss(&localRotate.m_pEntry[2].v.w, _mm_shuffle_ps(out2, out2, 0xff));

    updateData.fTime = 0.0f;
    updateData.pCamera = 0;
    updateData.Flags = 0;
    updateData.RenderObjects = 0;
    updateData.FadeNodeDepth = 0;
    spCameraRoot.m_pObject->Update(updateData);
}
}   // namespace f4m_1401dcba0

// @f4 0x1401dcd60
namespace f4m_1401dcd60 {
extern float DAT_1436da5c8;

uint32_t FUN_1401dcd60(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg3 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4c) = value11;
    const float value13 = DAT_1436da5c8;
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x40);
    *reinterpret_cast<float*>(arg1 + 0x40) = (value13 + value14);
    return value11;
}
}   // namespace f4m_1401dcd60

// @f4 0x1401dcda0
namespace f4m_1401dcda0 {
struct Object;
struct Type1_50;

struct Object
{
	char pad00[0x50];
	Type1_50* p50;
};

struct Type1_50
{
	char pad00[0x44];
	float f44;
	float f48;
};



void FUN_1401dcda0(Object* apThis, float afArg1, float afArg2)
{
	Type1_50* v0 = apThis->p50;
	apThis->p50->f44 = afArg1 * 0.5f;
	v0->f48 = afArg2 * 0.5f;
}
}   // namespace f4m_1401dcda0

// @f4 0x1401dcdd0
namespace f4m_1401dcdd0 {
// FUN_1401dcdd0: sets the float at +0x40 of the object held at +0x50.
// src: reasoned (name unknown)
struct Inner_1401dcdd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    float    value;  // 40
};

struct Object_1401dcdd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    Inner_1401dcdd0* inner;  // 50

    void FUN_1401dcdd0(float a_value);
};

void Object_1401dcdd0::FUN_1401dcdd0(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_1401dcdd0
