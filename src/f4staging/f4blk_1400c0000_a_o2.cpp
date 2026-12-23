// src/f4staging/f4blk_1400c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x1400ca4e0
namespace f4m_1400ca4e0 {
struct CallbackContext;
struct PhysicsAttachment;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1401cc960(PhysicsAttachment* attachment);
void FUN_1401cc5b0(PhysicsAttachment* attachment);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

uint32_t FUN_1400ca4e0(CallbackContext* context, PhysicsAttachment** entry)
{
    FUN_1401cc960(*entry);
    PhysicsAttachment* attachment = *entry;
    if (attachment)
    {
        FUN_1401cc5b0(attachment);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, attachment, false);
    }
    return 1;
}
}   // namespace f4m_1400ca4e0

// @f4 0x1400ca540
namespace f4m_1400ca540 {
extern "C" {
void FUN_1401cc960(void* object);
void FUN_1401cc5b0(void* object);
void FUN_141b0f450(void* manager, uint32_t* state);
void FUN_141b0f2e0(void* manager, void* object, uint32_t flags);

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
}

// src: reasoned name from object cleanup and manager release
int ReleaseManagedObject(void** slot)
{
    FUN_1401cc960(*slot);

    void* object = *slot;
    if (object) {
        FUN_1401cc5b0(object);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return 1;
}
}   // namespace f4m_1400ca540

// @f4 0x1400ca5b0
namespace f4m_1400ca5b0 {
struct ArrayOwner;
struct EntryArray;
struct FixedString;
struct CleanupContext {};

const FixedString* FUN_1404b3570(const ArrayOwner* owner);
uint32_t FUN_141b42170(const FixedString* name);
uint32_t FUN_1400ce340(EntryArray* entries, CleanupContext* context);
EntryArray* FUN_1400d5580(EntryArray* entries, uint32_t deleteFlags);

struct ArrayCleanupVisitor
{
    uint32_t FUN_1400ca5b0(const ArrayOwner* owner, EntryArray* entries);
};

uint32_t ArrayCleanupVisitor::FUN_1400ca5b0(const ArrayOwner* owner, EntryArray* entries)
{
    if (owner && entries && FUN_141b42170(FUN_1404b3570(owner)))
    {
        CleanupContext context;
        FUN_1400ce340(entries, &context);
        FUN_1400d5580(entries, 1);
    }
    return 1;
}
}   // namespace f4m_1400ca5b0

// @f4 0x1400ca610
namespace f4m_1400ca610 {
extern void* FUN_1404b3570(void*);
extern int FUN_141b42170(void*);
extern void FUN_1400ce340(void*, void*);
extern void FUN_1400d5580(void*, int);

int FUN_1400ca610(void* p1, void* p2)
{
    if (p1 && p2) {
        int v = FUN_141b42170(FUN_1404b3570(p1));
        if (v) {
            uint64_t out;
            FUN_1400ce340(p2, &out);
            FUN_1400d5580(p2, 1);
        }
    }
    return 1;
}
}   // namespace f4m_1400ca610

// @f4 0x1400ca670
namespace f4m_1400ca670 {
struct MemoryManager;
struct ObjectVisitor;
struct ManagedAttachment;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_1401cc960(ManagedAttachment* attachment);
void FUN_1401cc5b0(ManagedAttachment* attachment);

int FUN_1400ca670(ObjectVisitor* visitor, ManagedAttachment* attachment)
{
    if (attachment)
    {
        FUN_1401cc960(attachment);
        FUN_1401cc5b0(attachment);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, attachment, false);
    }
    return 1;
}
}   // namespace f4m_1400ca670

// @f4 0x1400ca6d0
namespace f4m_1400ca6d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct ListedItem;

void FUN_1401cc960(ListedItem* item);
void FUN_1401cc5b0(ListedItem* item);

// Per-item callback: tears the item down and frees it; always continues (1).
uint32_t FUN_1400ca6d0(ListedItem* item)
{
    if (item)
    {
        FUN_1401cc960(item);
        FUN_1401cc5b0(item);
        GameHeapFree(item);
    }
    return 1;
}
}   // namespace f4m_1400ca6d0

// @f4 0x1400ca740
namespace f4m_1400ca740 {
// One 0x18-byte entry of the table's bucket chains.  src: reasoned name
struct HashEntry
{
    unsigned long long key;    // 0x00
    unsigned long long value;  // 0x08
    HashEntry* next;           // 0x10
};

// The object this timer ticks.  src: reasoned name
struct TickedObject
{
    void* m_job;                       // 0x00
    unsigned long long m_key;          // 0x08
    unsigned long long m_field10;      // 0x10
    unsigned long long m_field18;      // 0x18
    bool m_field20;                    // 0x20
};

extern "C" unsigned long long DAT_145b5b6d8;
extern "C" HashEntry* DAT_1436d2f08;
extern "C" unsigned int DAT_1436d2eec;
extern "C" HashEntry* DAT_1436d2ef8;

extern "C" void FUN_1401cca40(void* job);
extern "C" void FUN_1401cc960(void* job);
extern "C" void FUN_141b10830(unsigned int* hash, unsigned long long key, unsigned int seed);
extern "C" void FUN_1400d7d30(void* value, TickedObject* self);

// Finds the entry with the key inside the bucket the hash selects.
static inline bool FindEntry(HashEntry* data, unsigned int bucketCount, HashEntry* chainEnd,
                             const unsigned long long* key, unsigned int hash, HashEntry** out)
{
    HashEntry* result = 0;
    if (data != 0)
    {
        HashEntry* entry = &data[(bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0)
        {
            unsigned long long lookupKey = *key;
            do
            {
                if (entry->key == lookupKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != chainEnd);
        }
    }
    bool found = result != 0;
    if (found)
        *out = result;
    return found;
}

// Ticks one entry of the update list, running its job and dispatch when its
// time has come.
int FUN_1400ca740(void* unused, TickedObject* self, bool* out)
{
    if (self->m_field10 <= DAT_145b5b6d8)
    {
        *out = true;
        if (self->m_job)
        {
            FUN_1401cca40(self->m_job);
            FUN_1401cc960(self->m_job);
        }

        unsigned int hash;
        FUN_141b10830(&hash, self->m_key, 0);

        HashEntry* entry;
        if (FindEntry(DAT_1436d2f08, DAT_1436d2eec, DAT_1436d2ef8, &self->m_key, hash, &entry)
            && entry->value != 0)
            FUN_1400d7d30((void*)entry->value, self);
    }
    else
    {
        if (!self->m_field20 && self->m_field18 <= DAT_145b5b6d8)
        {
            self->m_field20 = true;
            if (self->m_job)
                FUN_1401cca40(self->m_job);
        }
    }
    return 1;
}
}   // namespace f4m_1400ca740

// @f4 0x1400ca860
namespace f4m_1400ca860 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class NiNode;
class BGSMaterialType {
public:
  static BGSMaterialType *GetMaterialFromID(unsigned);
};
class BSMagicShaderParticles {
public:
  void Apply(NiNode *, unsigned);
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
namespace BreakableFXManager {
struct ActiveFX {
  BSMagicShaderParticles *pBreakableParticles;
  const BGSMaterialType *pMaterialType;
  unsigned __int64 ullExpireTime, ullStopTime;
  bool bStopped;
};
} // namespace BreakableFXManager
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

typedef BSTSmallArray<BSMagicShaderParticles *, 5> ParticlePool;
struct EffectBucket {
  const BGSMaterialType *key;
  ParticlePool *effects;
  EffectBucket *next;
};
extern unsigned DAT_1436d2eec;
extern EffectBucket *DAT_1436d2ef8, *DAT_1436d2f08;
inline bool FindEffects(const BGSMaterialType *const &key,
                        ParticlePool *&result) {
  unsigned hash;
  BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
  EffectBucket *found = 0;
  if (DAT_1436d2f08) {
    EffectBucket *entry = DAT_1436d2f08 + ((DAT_1436d2eec - 1) & hash);
    if (entry && entry->next) {
      do {
        if (entry->key == key) {
          found = entry;
          break;
        }
        entry = entry->next;
      } while (entry && entry != DAT_1436d2ef8);
    }
  }
  bool present = found != 0;
  if (present)
    result = found->effects;
  return present;
}
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Append(const BreakableFXManager::ActiveFX &effect) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, capacity, sizeof(effect));
    new (static_cast<BreakableFXManager::ActiveFX *>(data) + index)
        BreakableFXManager::ActiveFX(effect);
  }
};
extern long DAT_1458d0710;
extern EffectArray DAT_1458d0718;
extern unsigned __int64 DAT_145b5b6d8;
extern float DAT_1436d2eb8, DAT_1436d2ed0;
namespace BreakableFXManager {
// src: PC_PDB_2019 0x1400ca860
void RequestParticleFX(unsigned auiMaterialType, NiNode &arNode) {
  const BGSMaterialType *material =
      BGSMaterialType::GetMaterialFromID(auiMaterialType);
  if (!material)
    return;
  unsigned spins = 0;
  while (_InterlockedCompareExchange(&DAT_1458d0710, 1, 0)) {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else
      Sleep(1);
  }
  _mm_mfence();
  ParticlePool *pool;
  if (FindEffects(material, pool) && pool) {
    unsigned count = pool->size;
    if (count && pool->data()[count - 1]) {
      BreakableFXManager::ActiveFX effect;
      effect.pBreakableParticles = pool->back();
      effect.pMaterialType = material;
      effect.ullExpireTime = DAT_145b5b6d8 + static_cast<unsigned __int64>(
                                                 DAT_1436d2eb8 * 1000.0f);
      effect.ullStopTime = DAT_145b5b6d8 + static_cast<unsigned __int64>(
                                               DAT_1436d2ed0 * 1000.0f);
      effect.bStopped = false;
      DAT_1458d0718.Append(effect);
      effect.pBreakableParticles->Apply(&arNode, 0);
      --pool->size;
    }
  }
  _mm_mfence();
  _InterlockedExchange(&DAT_1458d0710, 0);
}
} // namespace BreakableFXManager
}   // namespace f4m_1400ca860

// @f4 0x1400caaf0
namespace f4m_1400caaf0 {
struct Key
{
    explicit Key(uint32_t id) : value(id) {}

    bool operator==(const Key& other) const { return value == other.value; }

    uint32_t value;
};

struct KeySource
{
    Key FUN_141d7f7c0() const;
};

struct KeyArray;
struct ArrayAllocator;

extern ArrayAllocator DAT_14382a4d0;
void FUN_1414d7200(ArrayAllocator* allocator, KeyArray* array, uint32_t elementSize);

struct KeyArray
{
    Key* entries;
    int32_t count;
    int32_t capacityAndFlags;

    int32_t Find(const Key& key) const
    {
        for (int32_t index = 0; index < count; ++index)
        {
            if (entries[index] == key)
            {
                return index;
            }
        }
        return -1;
    }

    void Append(ArrayAllocator& allocator, const Key& key)
    {
        if (count == (capacityAndFlags & 0x3fffffff))
        {
            FUN_1414d7200(&allocator, this, sizeof(Key));
        }

        new (&entries[count]) Key(key);
        ++count;
    }
};

struct KeyCollector
{
    const KeyArray* filter;
    KeyArray* matches;
};

int32_t FUN_1400caaf0(KeyCollector* collector, const KeySource* source)
{
    const Key key = source->FUN_141d7f7c0();
    if (collector->filter->Find(key) != -1)
    {
        collector->matches->Append(DAT_14382a4d0, key);
    }
    return 0;
}
}   // namespace f4m_1400caaf0

// @f4 0x1400cabc0
namespace f4m_1400cabc0 {
struct hknpBodyId
{
    uint32_t value;
};

struct hkMemoryAllocator;

struct bhkNPCollisionObject;

struct CollisionWorldArray
{
    void* data;
    int count;
    int capacityAndFlags;
    char pad14[4];
};

struct CollisionWorldHolder
{
    CollisionWorldArray* array;
};

struct Lambda1400cabc0
{
    CollisionWorldHolder* worldHolder;
    CollisionWorldArray* bodyIds;

    int operator()(bhkNPCollisionObject* apColObj);
};

extern hkMemoryAllocator DAT_14382a4d0;

extern "C" void* FUN_141d7f880(bhkNPCollisionObject* obj);
extern "C" hknpBodyId* FUN_141d7f7c0(const bhkNPCollisionObject* obj, hknpBodyId* result);
extern "C" void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elemSize);

// src: PC_PDB_2019 0x1400cabc0
int Lambda1400cabc0::operator()(bhkNPCollisionObject* apColObj)
{
    if (apColObj)
    {
        CollisionWorldHolder* holder = worldHolder;
        if (*(void**)holder == nullptr)
        {
            void* world = FUN_141d7f880(apColObj);
            CollisionWorldHolder* target = worldHolder;
            *(void**)target = world;
        }

        hknpBodyId bodyId;
        hknpBodyId* id = FUN_141d7f7c0(apColObj, &bodyId);

        CollisionWorldArray* array = bodyIds;
        int capacity = array->capacityAndFlags & 0x3fffffff;
        if (array->count == capacity)
        {
            FUN_1414d7200(DAT_14382a4d0, array, 4);
        }

        uint32_t* dest = (uint32_t*)array->data + array->count;
        if (dest)
        {
            *dest = id->value;
        }
        ++array->count;
    }
    return 0;
}
}   // namespace f4m_1400cabc0

// @f4 0x1400cac70
namespace f4m_1400cac70 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t);
void FUN_14019b3e0(uint64_t, uint32_t, uint8_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_1400cac70(uint64_t *argument1,int64_t *argument2)

{
  char value1;
  
  if ((argument2 != (int64_t *)0x0) && (*(char *)((int64_t)argument2 + 0x1a) == '\x11')) {
    FUN_14019b3e0((uint64_t)(argument2),(uint32_t)(2),(uint8_t)(0),(uint64_t)(0),(uint64_t)(*argument1),(uint64_t)(argument1[1]));
    value1 = (char)((*reinterpret_cast<const StoredCallback1*>((*argument2 + 0xe8)))((uint64_t)(argument2), (uint64_t)(0)));
    if (value1 != '\0') {
      FUN_14019b3e0((uint64_t)(argument2),(uint32_t)(2),(uint8_t)(1),(uint64_t)(0),(uint64_t)(*argument1),(uint64_t)(argument1[1]));
    }
  }
  return 1;
}
}   // namespace f4m_1400cac70

// @f4 0x1400cad10
namespace f4m_1400cad10 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x18];
	unsigned __int64 u18;
};

extern unsigned __int64 DAT_1458d0770;
void FUN_14160ee10(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int FUN_1400cad10(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14160ee10(DAT_1458d0770, auiArg1, apThis->p0->u18);
	return 1;
}
}   // namespace f4m_1400cad10

// @f4 0x1400cad50
namespace f4m_1400cad50 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400cad50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400cad50

// @f4 0x1400cadd0
namespace f4m_1400cadd0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400cadd0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400cadd0

// @f4 0x1400cae50
namespace f4m_1400cae50 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400cae50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400cae50

// @f4 0x1400caf00
namespace f4m_1400caf00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400caf00(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400caf00

// @f4 0x1400caf50
namespace f4m_1400caf50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400caf50(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400caf50

// @f4 0x1400cafd0
namespace f4m_1400cafd0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1400cafd0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400cafd0

// @f4 0x1400caff0
namespace f4m_1400caff0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1400caff0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400caff0
