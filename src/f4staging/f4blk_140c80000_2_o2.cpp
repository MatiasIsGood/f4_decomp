// src/f4staging/f4blk_140c80000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x140c82010
namespace f4m_140c82010 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140c82010(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c82010

// @f4 0x140c82090
namespace f4m_140c82090 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c82090(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c82090

// @f4 0x140c82120
namespace f4m_140c82120 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c82120(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c82120

// @f4 0x140c82140
namespace f4m_140c82140 {
struct GlobalManager;
struct ManagedItem;

extern GlobalManager* DAT_1438ccfd8;

void FUN_140004050(GlobalManager* manager, ManagedItem* item);

// Hands the item to the global manager; always succeeds.
bool FUN_140c82140(ManagedItem* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140c82140

// @f4 0x140c82190
namespace f4m_140c82190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c82190(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c82190

// @f4 0x140c821e0
namespace f4m_140c821e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c821e0(ManagedObject* const& object)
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
}   // namespace f4m_140c821e0

// @f4 0x140c82280
namespace f4m_140c82280 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c82280(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c82280

// @f4 0x140c822d0
namespace f4m_140c822d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c822d0(ManagedObject* const& object)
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
}   // namespace f4m_140c822d0

// @f4 0x140c82330
namespace f4m_140c82330 {
struct SceneObject;
struct ResourceEntry {
  unsigned name[3];
  volatile unsigned control;
  unsigned state() const { return control & 0x70000000; }
};
extern bool FUN_141b6e100(ResourceEntry *);
struct ReleaseQueue {
  void *lock, *head, *tail;
};
extern void FUN_1400f06c0(ReleaseQueue *, ResourceEntry *);
struct ReleaseBuckets {
  ReleaseQueue releases[64];
  volatile unsigned step;
  void enqueue(ResourceEntry *entry, unsigned bucket) {
    FUN_1400f06c0(&releases[bucket % 64], entry);
  }
  void release(ResourceEntry *entry) { enqueue(entry, step + 63); }
};
struct ModelDatabase {
  char entryStorage[0x22700];
  ReleaseBuckets pending;
};
extern ModelDatabase *DAT_1458d0800;
extern void FUN_141c979c0(SceneObject *&, ResourceEntry *const &);
struct PendingModel {
  ResourceEntry *entry;
  SceneObject **output;
  bool ready() const {
    if (!entry)
      return false;
    unsigned state = entry->state();
    return state == 0x30000000 || state == 0x40000000;
  }
  bool failed() const {
    bool failed = false;
    if (entry) {
      unsigned state = entry->state();
      failed = state == 0x50000000 || state == 0;
    }
    return failed;
  }
  void release() {
    ResourceEntry *old = entry;
    if (old) {
      ModelDatabase *db = DAT_1458d0800;
      if (FUN_141b6e100(old))
        db->pending.release(old);
    }
  }
};
struct PendingModels;
struct ModelIterator {
  PendingModel *item;
  ModelIterator(PendingModels &models, unsigned index);
  ModelIterator(const ModelIterator &other) : item(other.item) {}
  ~ModelIterator() {}
  ModelIterator &operator=(const ModelIterator &other) {
    if (this != &other)
      item = other.item;
    return *this;
  }
  bool operator!=(const ModelIterator &other) const {
    return item != other.item;
  }
};
struct PendingModels {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  PendingModel *entries() const {
    return static_cast<PendingModel *>(storage.data);
  }
  bool empty() const { return count.size == 0; }
  void FUN_140c82c90(unsigned, unsigned);
};

inline ModelIterator::ModelIterator(PendingModels &models, unsigned index) {
  item = models.empty() ? 0 : models.entries() + index;
}
struct ModelVisitor {
  unsigned *completed;
  int operator()(PendingModel &item, bool &remove) const {
    remove = false;
    if (item.ready()) {
      if (!*item.output)
        FUN_141c979c0(*item.output, item.entry);
      ++*completed;
    } else
      remove = item.failed();
    return 1;
  }
};
void FUN_140c82330(PendingModels &models, const ModelVisitor &visit,
                   bool unordered) {
  ModelIterator it(models, 0);
  int action = 1;
  while (it != ModelIterator(models, models.count.size) && action == 1) {
    bool remove;
    action = visit(*it.item, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.item - models.entries());
        unsigned remaining = models.count.size - index - 1;
        unsigned moved = remaining < 1 ? remaining : 1;
        models.entries()[index].release();
        unsigned source = models.count.size - moved;
        models.count.MoveItems(models.entries(), index, source, moved,
                               sizeof(PendingModel));
        --models.count.size;
        it = ModelIterator(models, index);
      } else {
        unsigned index = static_cast<unsigned>(it.item - models.entries());
        models.FUN_140c82c90(index, 1);
        it = ModelIterator(models, index);
      }
    } else {
      ++it.item;
    }
  }
}
}   // namespace f4m_140c82330

// @f4 0x140c82570
namespace f4m_140c82570 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140c82570(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140c82570

// @f4 0x140c82590
namespace f4m_140c82590 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140c82590(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140c82590

// @f4 0x140c82630
namespace f4m_140c82630 {
void FUN_14072e470(uint8_t kind, void* object);
extern char DAT_142d32118[];

// src: reasoned name (a constructor body written out: stores the vtable DAT_142d32118, then registers the object with
// FUN_14072e470 under kind 10).
void** FUN_140c82630(void** object)
{
    object[0] = DAT_142d32118;
    FUN_14072e470(10, object);
    return object;
}
}   // namespace f4m_140c82630

// @f4 0x140c82680
namespace f4m_140c82680 {
void FUN_140c829e0(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_140c82680(void* apArg1)
{
    FUN_140c829e0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_140c82680

// @f4 0x140c826d0
namespace f4m_140c826d0 {
struct EntryNode_140c826d0 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_140c826d0* apEntry);
extern "C" void FUN_1400f06c0(void* apQueue, EntryNode_140c826d0* apEntry);

struct QueueSlot_140c826d0 {
    EntryNode_140c826d0* pHead;
    EntryNode_140c826d0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_140c826d0* apEntry) {
        FUN_1400f06c0(this, apEntry);
    }
};

struct BucketQueue_140c826d0 {
    QueueSlot_140c826d0 Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_140c826d0* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_140c826d0 {
    uint64_t aHeader[17632];
    BucketQueue_140c826d0 ReleaseQueue;
};

extern "C" EntryDBMgr_140c826d0* DAT_1458d0800;

struct RHandle_140c826d0 {
    EntryNode_140c826d0* pEntry;
    ~RHandle_140c826d0();
};

// src: PC_PDB_2019 0x140c826d0
RHandle_140c826d0::~RHandle_140c826d0() {
    EntryNode_140c826d0* entry = pEntry;
    if (entry) {
        EntryDBMgr_140c826d0* db = DAT_1458d0800;
        if (FUN_141b6e100(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_140c826d0

// @f4 0x140c82730
namespace f4m_140c82730 {
class ShaderReferenceEffect;

void FUN_14072e4d0(uint8_t effectType);

class ITempEffectFactory
{
public:
    virtual ~ITempEffectFactory() throw() {}
};

template <class Effect, int Type>
class ConcreteTempEffectFactory : public ITempEffectFactory
{
public:
    virtual ~ConcreteTempEffectFactory() throw() { FUN_14072e4d0(Type); }
    void FUN_140c82730();
};

template <>
void ConcreteTempEffectFactory<ShaderReferenceEffect, 10>::FUN_140c82730()
{
    this->ConcreteTempEffectFactory::~ConcreteTempEffectFactory();
}
}   // namespace f4m_140c82730

// @f4 0x140c827b0
namespace f4m_140c827b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458d0800;

void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
unsigned char FUN_141b6e100(void*);
void FUN_1400f06c0(void*, void*);

struct Tuple {
    void* entry;
};

struct DB {
    uint8_t pad0[0x22700];
    uint8_t queues[1];
    uint8_t pad22701[0x5ff];
    uint32_t counter;
};

void* FUN_140c827b0(Tuple* apArg1, uint32_t apArg2)
{
    void* entry = apArg1->entry;
    if (entry != 0)
    {
        DB* db = (DB*)DAT_1458d0800;
        if (FUN_141b6e100(entry) != 0)
        {
            uint32_t c = db->counter;
            const uint32_t& q = c + 0x3f;
            uint64_t idx = q % 64;
            uint64_t offset = (idx + idx * 2) * 8;
            FUN_1400f06c0((uint8_t*)db + 0x22700 + offset, entry);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c827b0

// @f4 0x140c82860
namespace f4m_140c82860 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142d32118[];
extern unsigned char DAT_1438cc980[];
void* FUN_14072e4d0(unsigned char, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140c82860(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d32118;
    FUN_14072e4d0(0xa, apArg2);
    apArg1->m0 = DAT_142c5afb8;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c82860

// @f4 0x140c828d0
namespace f4m_140c828d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ShaderReferenceEffect;

void FUN_140c80250(ShaderReferenceEffect* object);  // ShaderReferenceEffect's destructor

// src: RTTI (slot 0 of ShaderReferenceEffect's vtable, .?AVShaderReferenceEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ShaderReferenceEffect* object, unsigned int flags)
{
    FUN_140c80250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c828d0

// @f4 0x140c82930
namespace f4m_140c82930 {
// src: PC_PDB_2019 0x140c82930
struct Handle { uint64_t h; };
struct Tuple { Handle a; void* b; };
struct Functor { void** vtbl; void* allocator; };
struct Array { void* data; uint32_t capacity; uint32_t pad; BSTArrayBase base; };
extern void* DAT_142c4a948[];
uint32_t FUN_141b10d80(BSTArrayBase* self, Functor* f, uint32_t capacity, uint32_t itemSize);
uint32_t Add(Array* self, Tuple* value) {
    void** pb = &value->b;
    Functor f; f.vtbl = DAT_142c4a948; f.allocator = self;
    uint32_t index = FUN_141b10d80(&self->base, &f, self->capacity, 16);
    Tuple* dst = (Tuple*)((char*)self->data + (uint64_t)index * 16);
    if (dst) {
        uint64_t ha = value->a.h;
        dst->a.h = ha;
        value->a.h = 0;
        dst->b = *pb;
    }
    return index;
}
}   // namespace f4m_140c82930

// @f4 0x140c829a0
namespace f4m_140c829a0 {
struct BSTTupleBSResource_RHandleTypeBSResource_EntryNiPointerNiTextureBSResource_EntryDBTraitsBSTextureDB_DBTraitsBSResource_EntryDBBSTextureDB_DBTraits_CArgsBSResource_EntryDBBSTextureDB_DBTraitsNiPointerNiTexture;  // BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits>>,NiPointer<NiTexture>*>

// BSTArray<BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits>>,NiPointer<NiTexture>*>, BSTArrayHeapAllocator>
struct BSTTupleBSResource_RHandleTypeBSResource_EntryNiPointerNiTextureBSResource_EntryDBTraitsBSTextureDB_DBTraitsBSResource_EntryDBBSTextureDB_DBTraits_CArgsBSResource_EntryDBBSTextureDB_DBTraitsNiPointerNiTextureArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSResource_RHandleTypeBSResource_EntryNiPointerNiTextureBSResource_EntryDBTraitsBSTextureDB_DBTraitsBSResource_EntryDBBSTextureDB_DBTraits_CArgsBSResource_EntryDBBSTextureDB_DBTraitsNiPointerNiTextureArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits>>,NiPointer<NiTexture>*>) */);
}
}   // namespace f4m_140c829a0

// @f4 0x140c829e0
namespace f4m_140c829e0 {
extern unsigned __int64 DAT_1458d0800;

extern bool FUN_141b6e100(void* entry);               // ReleaseEntryAction
extern void FUN_1400f06c0(void* bucket, void* entry); // EntryQueue::Push

// A 16-byte element of the array: a handle to the entry and a texture pointer.
struct TextureElement {
    void* entry;
    void* texture;
};

// A 24-byte release-queue bucket.
struct ReleaseBucket {
    char data[24];
};

// The texture entry database singleton.  // src: PDB 1.10.155
struct EntryDbSingleton {
    char pad[0x22700];
    ReleaseBucket buckets[64];
    volatile unsigned int uiStep;
};

struct TextureArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTArray<BSTTuple<...>, BSTArrayHeapAllocator>::Clear  // src: PDB 1.10.155
extern "C" void FUN_140c829e0(TextureArray* self, bool abFreeMemory)
{
    TextureElement* pBuffer = (TextureElement*)self->data;
    if (pBuffer == nullptr)
        return;
    uint32_t iSize = self->size;
    if (iSize != 0)
    {
        unsigned __int64 i = iSize;
        do
        {
            void* entry = pBuffer->entry;
            if (entry != nullptr)
            {
                EntryDbSingleton* db = (EntryDbSingleton*)DAT_1458d0800;
                if (FUN_141b6e100(entry))
                {
                    unsigned int uiIndex = db->uiStep + 63;
                    uiIndex &= 0x3F;
                    ReleaseBucket* bucket = &db->buckets[uiIndex];
                    FUN_1400f06c0(bucket, entry);
                }
            }
            ++pBuffer;
        } while (--i != 0);
    }
    if (abFreeMemory)
        self->Deallocate();
    self->size = 0;
}
}   // namespace f4m_140c829e0

// @f4 0x140c82a90
namespace f4m_140c82a90 {
class MemoryManager;
class ShaderReferenceEffect;
enum class TEMP_EFFECT_TYPE : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern ShaderReferenceEffect* FUN_140c7ffb0(void* storage);

template <class Effect, TEMP_EFFECT_TYPE Type>
class ConcreteTempEffectFactory;

template <>
class ConcreteTempEffectFactory<ShaderReferenceEffect, static_cast<TEMP_EFFECT_TYPE>(10)> {
public:
    virtual ~ConcreteTempEffectFactory();
    virtual ShaderReferenceEffect* Create();
};

// src: RTTI identifies the factory specialization. Create describes the guarded construction.
ShaderReferenceEffect* ConcreteTempEffectFactory<ShaderReferenceEffect, static_cast<TEMP_EFFECT_TYPE>(10)>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x120;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140c7ffb0(storage);
    }
    return nullptr;
}
}   // namespace f4m_140c82a90

// @f4 0x140c82ae0
namespace f4m_140c82ae0 {
template<class T> class NiPointer;
class NiTexture;
namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
    template<class T, class Args> class Entry;
    template<class Traits> class EntryDB {
    public:
        struct ReleaseQueue { size_t lock; void* head; void** tail; };
        struct EntryBucketQueue {
            ReleaseQueue buckets[64];
            volatile unsigned step;
            template<class T> void enqueue(T* entry, unsigned bucket) {
                FUN_1400f06c0(&buckets[bucket % 64], entry);
            }
            template<class T> void release(T* entry) { enqueue(entry, step + 63); }
        };
        unsigned char state[0x22700];
        EntryBucketQueue releaseQueue;
    };
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class T, class DB> class RHandleType {
    public:
        T* entry;
        ~RHandleType();
    };
}
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;
extern TextureDB* DAT_1458d0800;
extern bool FUN_141b6e100(TextureEntry*);
extern void FUN_1400f06c0(TextureDB::ReleaseQueue*, TextureEntry*);

template<> inline TextureHandle::~RHandleType() {
    if (entry) {
        TextureDB* db = DAT_1458d0800;
        TextureEntry* released = entry;
        if (FUN_141b6e100(released))
            db->releaseQueue.release(released);
    }
}

template<class A, class B> struct BSTTuple { A first; B second; };
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSTTuple<TextureHandle, NiPointer<NiTexture>*> Item;

template<>
// src: PC_PDB_2019 0x140c82ae0
void BSTArray<Item, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace f4m_140c82ae0

// @f4 0x140c82ba0
namespace f4m_140c82ba0 {
struct NiRTTI;
extern const NiRTTI DAT_145a6ada0;

class ShaderReferenceEffect {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* ShaderReferenceEffect::GetRTTI() const
{
    return &DAT_145a6ada0;
}
}   // namespace f4m_140c82ba0

// @f4 0x140c82bb0
namespace f4m_140c82bb0 {
struct Obj { char m_pad[1]; };
Obj* FUN_140c82bb0(Obj* self) { return (Obj*)((char*)self + 0xf8); }
}   // namespace f4m_140c82bb0

// @f4 0x140c82bc0
namespace f4m_140c82bc0 {
class ShaderReferenceEffect;

unsigned int FUN_140c82bc0(const ShaderReferenceEffect*)
{
    return 0xau;
}
}   // namespace f4m_140c82bc0

// @f4 0x140c82bd0
namespace f4m_140c82bd0 {
// Reasoned: a flag word at 0x118 tested by bit index.
struct FUN_140c82bd0_Object
{
    bool FUN_140c82bd0(uint32_t bit) const;

    uint8_t  unk000[0x118];
    uint32_t flags; // 0x118
};

bool FUN_140c82bd0_Object::FUN_140c82bd0(uint32_t bit) const
{
    return ((flags & (1 << bit)) != 0) ? true : false;
}
}   // namespace f4m_140c82bd0

// @f4 0x140c82be0
namespace f4m_140c82be0 {
// src: reasoned name (a flag test: bit 1 of the uint32_t at offset 0x118; its real name is not known yet).
uint8_t FUN_140c82be0(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x118) & 0x2) != 0;
}
}   // namespace f4m_140c82be0

// @f4 0x140c82bf0
namespace f4m_140c82bf0 {
struct BSTTupleBSResource_RHandleTypeBSResource_EntryNiPointerNiTextureBSResource_EntryDBTraitsBSTextureDB_DBTraitsBSResource_EntryDBBSTextureDB_DBTraits_CArgsBSResource_EntryDBBSTextureDB_DBTraitsNiPointerNiTexture;  // BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits>>,NiPointer<NiTexture>*>

// BSTArray<BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits>>,NiPointer<NiTexture>*>, BSTArrayHeapAllocator>
struct BSTTupleBSResource_RHandleTypeBSResource_EntryNiPointerNiTextureBSResource_EntryDBTraitsBSTextureDB_DBTraitsBSResource_EntryDBBSTextureDB_DBTraits_CArgsBSResource_EntryDBBSTextureDB_DBTraitsNiPointerNiTextureArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBSResource_RHandleTypeBSResource_EntryNiPointerNiTextureBSResource_EntryDBTraitsBSTextureDB_DBTraitsBSResource_EntryDBBSTextureDB_DBTraits_CArgsBSResource_EntryDBBSTextureDB_DBTraitsNiPointerNiTextureArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits>>,NiPointer<NiTexture>*>) */);
}
}   // namespace f4m_140c82bf0

// @f4 0x140c82c90
namespace f4m_140c82c90 {
extern bool FUN_141b6e100(void *apEntry);
extern void FUN_1400f06c0(void *self, void *apEntry);

template<class T> class NiPointer;
class NiTexture;
namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
    template<class T, class Args> class Entry;
    template<class Traits> class EntryDB {
    public:
        struct ReleaseQueue { size_t lock; void* head; void** tail; };
        struct EntryBucketQueue {
            ReleaseQueue buckets[64];
            volatile unsigned step;
            template<class T> void enqueue(T* entry, unsigned bucket) {
                FUN_1400f06c0(&buckets[bucket % 64], entry);
            }
            template<class T> void release(T* entry) { enqueue(entry, step + 63); }
        };
        unsigned char state[0x22700];
        EntryBucketQueue releaseQueue;
    };
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class T, class DB> class RHandleType {
    public:
        T* entry;
        ~RHandleType();
    };
}
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;
extern TextureDB* DAT_1458d0800;

template<> inline TextureHandle::~RHandleType() {
    if (entry) {
        TextureDB* db = DAT_1458d0800;
        TextureEntry* released = entry;
        if (FUN_141b6e100(released))
            db->releaseQueue.release(released);
    }
}

template<class A, class B> struct BSTTuple { A first; B second; };
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};
typedef BSTTuple<TextureHandle, NiPointer<NiTexture>*> Item;

extern void FUN_140c82ae0(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x140c82c90
void BSTArray<Item, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        Item* next = static_cast<Item*>(data);
        if (next) {
            for (unsigned i = 0, count = size; i < count; ++i, ++next)
                next->~Item();
            size = 0;
        }
    } else {
        FUN_140c82ae0(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140c82c90

// @f4 0x140c82d70
namespace f4m_140c82d70 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator FUN_140c82d70(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void FUN_140c82c90(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::FUN_140c82d70(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    FUN_140c82c90(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140c82d70

// @f4 0x140c82de0
namespace f4m_140c82de0 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator FUN_140c82de0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void FUN_140c82e50(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::FUN_140c82de0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    FUN_140c82e50(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140c82de0

// @f4 0x140c82e50
namespace f4m_140c82e50 {
// Stand-in for the array owner (Q5 flagged until include/ has the class).
class Array140c82e50 {
public:
    void* items;         // +0x00
    uint64_t unk08;      // +0x08
    BSTArrayBase base;   // +0x10

    void FUN_140c82e50(int a2, int a3);
};

extern void FUN_140c82ae0(Array140c82e50*, int, int);

void Array140c82e50::FUN_140c82e50(int a2, int a3)
{
    uint32_t t = base.size;
    uint32_t n = (uint32_t)a3;
    t = t - (uint32_t)a2 - (uint32_t)a3;
    if (t < (uint32_t)a3) {
        n = t;
    }
    FUN_140c82ae0(this, a2, a3);
    base.MoveItems(items, a2, base.size - n, n, 0x10);
    base.size -= a3;
}
}   // namespace f4m_140c82e50

// @f4 0x140c82f00
namespace f4m_140c82f00 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt118Mask2(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[70] |= 0x2;
    } else {
        fields[70] &= ~0x2;
    }
}
}   // namespace f4m_140c82f00

// @f4 0x140c82f20
namespace f4m_140c82f20 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void FUN_140c82f20(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace f4m_140c82f20

// @f4 0x140c82f30
namespace f4m_140c82f30 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140c82f30 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140c82f30(Owner_140c82f30* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140c82f30

// @f4 0x140c82f50
namespace f4m_140c82f50 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140c82f50(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace f4m_140c82f50

// @f4 0x140c82f70
namespace f4m_140c82f70 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140c82f70(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140c82f70

// @f4 0x140c82f90
namespace f4m_140c82f90 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140c82f90(void **item);
};

bool HolderStub::FUN_140c82f90(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140c82f90

// @f4 0x140c82fd0
namespace f4m_140c82fd0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140c82fd0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c82fd0

// @f4 0x140c82fe0
namespace f4m_140c82fe0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c82fe0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c82fe0
