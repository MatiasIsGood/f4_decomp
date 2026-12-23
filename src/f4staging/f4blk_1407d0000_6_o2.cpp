// src/f4staging/f4blk_1407d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1407d6040
namespace f4m_1407d6040 {
struct UnkTable_1407d6040
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1407d6040
{
    uint64_t unk00;
    UnkTable_1407d6040 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1407d4850(UnkTable_1407d6040* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1407d6040(UnkOwner_1407d6040* owner, uint64_t* key)
{
    UnkTable_1407d6040* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1407d4850(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1407d6040

// @f4 0x1407d6090
namespace f4m_1407d6090 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_1407d4850(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1407d6090(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_1407d4850(table, entries, count, key, &removed);
}
}   // namespace f4m_1407d6090

// @f4 0x1407d60b0
namespace f4m_1407d60b0 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class NiPoint3
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->GetData())); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1407d60b0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->GetData()) + index);
}

template BSTArrayIterator<NiPoint3> BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108 > >::RemoveAt(BSTArrayIterator<NiPoint3>);
}   // namespace f4m_1407d60b0

// @f4 0x1407d6150
namespace f4m_1407d6150 {
class NiPoint3 {
public:
    float x, y, z;
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>> PointArray;
typedef BSTArrayIterator<NiPoint3> PointIterator;

template<>
// src: PC_PDB_2019 0x1407d6150
PointIterator PointArray::RemoveFast(PointIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(NiPoint3));
    --size;
    return PointIterator(*this, index);
}
}   // namespace f4m_1407d6150

// @f4 0x1407d6230
namespace f4m_1407d6230 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSizeC(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x78);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0xc);
    entries->size -= count;
}
}   // namespace f4m_1407d6230

// @f4 0x1407d6290
namespace f4m_1407d6290 {
struct HashMap_1407d6290
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1407d4850(HashMap_1407d6290* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1407d6290(HashMap_1407d6290* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1407d4850(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1407d6290

// @f4 0x1407d62e0
namespace f4m_1407d62e0 {
struct NiPoint3;  // NiPoint3

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>
struct NiPoint3ArraySmall108 : BSTSmallArrayHeapAllocator<108>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void NiPoint3ArraySmall108::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108>> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 12  /* sizeof(NiPoint3) */);
}
}   // namespace f4m_1407d62e0

// @f4 0x1407d6330
namespace f4m_1407d6330 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1407d5bb0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1407d6330(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1407d5bb0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1407d6330

// @f4 0x1407d6480
namespace f4m_1407d6480 {
struct HashMap_1407d6480
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1407d4d40(HashMap_1407d6480* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1407d5eb0(HashMap_1407d6480* map);

void FUN_1407d6480(HashMap_1407d6480* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1407d4d40(map, map->entries, keyHash, key, value, &result))
        FUN_1407d5eb0(map);
}
}   // namespace f4m_1407d6480

// @f4 0x1407d66c0
namespace f4m_1407d66c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407d66c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407d66c0

// @f4 0x1407d6710
namespace f4m_1407d6710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407d6710(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407d6710

// @f4 0x1407d6760
namespace f4m_1407d6760 {
class NiMatrix3 {
public:
  __m128 axes[3];
};
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
class BSSoundHandle {
public:
  unsigned iSoundID;
  unsigned char bAssumeSuccess, eState;
  BSSoundHandle() : iSoundID(-1), bAssumeSuccess(0), eState(0) {}
};
class TESObjectCELL;
class NiAVObject;
class BSTempEffectParticle;
class TaskQueueInterface;
class TESWaterForm {
public:
  bool SuppressesSplashParticles() {
    typedef bool (*Predicate)(TESWaterForm *);
    return (*reinterpret_cast<Predicate **>(this))[32](this);
  }
};
struct PlayerCharacter {
  char actorData[0xb8];
  TESObjectCELL *parentCell;
  TESObjectCELL *GetParentCell() const { return parentCell; }
};
extern PlayerCharacter *DAT_145aa4388;
extern TaskQueueInterface *DAT_145ac64f0;
extern const char *DAT_14372b550;
extern const float DAT_14372b4c0, DAT_14372b4d8, DAT_14372b4f0, DAT_14372b568,
    DAT_14372b580, DAT_14372b598, DAT_142c48d60, DAT_142c4b198;
extern const __m128 DAT_142c5af30, DAT_142c5aed0;
extern class BSAudio &FUN_141ac9a70();
extern float FUN_141accf10(BSAudioManager const *self,
                           class NiPoint3 const &arEmitterPosition);
extern void FUN_141aca530(BSAudioManager *self, class BSSoundHandle &arHandle,
                          char const *apSoundName, float afDistance,
                          unsigned int auiUsageFlags, void *apData);
extern unsigned int FUN_141ac81f0(BSSoundHandle const *self);
extern bool FUN_141ac8680(BSSoundHandle *self, class NiPoint3 const &arPos);
extern bool FUN_141ac8040(BSSoundHandle *self);
extern class TESWaterForm *FUN_1403b53d0(TESObjectCELL const *self);
extern float FUN_141b12f80();
extern void FUN_14018a1b0(float *pSin, float *pCos, float Value);
extern class BSTempEffectParticle *
FUN_140734770(class TESObjectCELL *apCell, float afLifetime,
              char const *apParticleFilename, class NiMatrix3 const &aRotation,
              class NiPoint3 const &aPosition, float afScale,
              unsigned int auiFlags, class NiAVObject *apFollowObject);
extern void FUN_140d5bca0(TaskQueueInterface *self, float afSize,
                          class NiPoint3 const &aLocation);
struct RotationMatrix {
  __m128 x, y, z, w;
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    FUN_14018a1b0(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = _mm_unpacklo_ps(c, s);
    matrix.y =
        _mm_mul_ps(_mm_shuffle_ps(matrix.x, matrix.x, 0xe1), DAT_142c5af30);
    matrix.z = DAT_142c5aed0;
    matrix.w = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};

namespace BGSWaterCollisionManager {
// src: PC_PDB_2019 0x1407d6760
void PlaySplashEffects(float afSplashingBodySize,
                       const NiPoint3 &arSplashLocation) {
  BSSoundHandle waterSound;
  float scale = DAT_142c48d60;
  float distance = FUN_141accf10(&FUN_141ac9a70(), arSplashLocation);
  if (afSplashingBodySize > DAT_14372b4c0) {
    FUN_141aca530(&FUN_141ac9a70(), waterSound, "CWaterLarge", distance, 17, 0);
    scale = DAT_14372b568;
  } else if (afSplashingBodySize > DAT_14372b4d8) {
    FUN_141aca530(&FUN_141ac9a70(), waterSound, "CWaterMedium", distance, 17,
                  0);
    scale = DAT_14372b580;
  } else if (afSplashingBodySize > DAT_14372b4f0) {
    FUN_141aca530(&FUN_141ac9a70(), waterSound, "CWaterSmall", distance, 17, 0);
    scale = DAT_14372b598;
  }

  if (static_cast<unsigned char>(FUN_141ac81f0(&waterSound))) {
    FUN_141ac8680(&waterSound, arSplashLocation);
    FUN_141ac8040(&waterSound);
  }
  if (scale > 0 && DAT_145aa4388->GetParentCell() &&
      FUN_1403b53d0(DAT_145aa4388->GetParentCell()) &&
      !FUN_1403b53d0(DAT_145aa4388->GetParentCell())
           ->SuppressesSplashParticles()) {
    RotationMatrix result = RotationMatrix::aroundZ(-FUN_141b12f80());
    NiMatrix3 rotation;
    rotation.axes[0] = result.x;
    rotation.axes[1] = result.y;
    rotation.axes[2] = result.z;
    FUN_140734770(DAT_145aa4388->GetParentCell(), DAT_142c48d60, DAT_14372b550,
                  rotation, arSplashLocation, scale, 1, 0);
  }
  FUN_140d5bca0(DAT_145ac64f0, DAT_142c4b198, arSplashLocation);
}
} // namespace BGSWaterCollisionManager
}   // namespace f4m_1407d6760

// @f4 0x1407d6c80
namespace f4m_1407d6c80 {
class NodeBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
};

class Node : public NodeBase
{
public:
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x18];
    Node* next;
};

extern Node* DAT_145a57a30;

void FUN_1407d6c80(bool enable)
{
    Node* node = DAT_145a57a30;
    while (node)
    {
        if (!enable)
        {
            node->unknown00c |= 1;
            node->unknown028();
        }
        else
            node->unknown00c &= 0xfffffffe;
        node = node->next;
    }
}
}   // namespace f4m_1407d6c80
