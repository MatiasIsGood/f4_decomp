// src/f4staging/f4blk_1427d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x1427d7000
namespace f4m_1427d7000 {
extern void* DAT_146721ab0;

void FUN_1427d7000(void* rcx)
{
    DAT_146721ab0 = rcx;
}
}   // namespace f4m_1427d7000

// @f4 0x1427d7010
namespace f4m_1427d7010 {
struct FloatTarget_1427d7010
{
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
    uint8_t field08[0xc4];           
    float value;                   
};

struct Holder_1427d7010
{
    uint8_t unk00[0x138];          
    FloatTarget_1427d7010* target; 
};

struct Parent_1427d7010
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Holder_1427d7010* unk40();
    uint8_t field08[0x120];          
    Parent_1427d7010** children;   
    uint8_t unk130[2];             
    uint16_t childCount;           
};

extern uint8_t DAT_146721908;
extern uint8_t DAT_146722d90;

void FUN_1427d7010(Parent_1427d7010* parent, float value)
{
    Holder_1427d7010* holder = parent->unk40();
    if (holder)
    {
        FloatTarget_1427d7010* target = holder->target;
        if (target)
        {
            if (target->unk10() == &DAT_146721908 || target->unk10() == &DAT_146722d90)
                target->value = value;
        }
    }

    if (parent->unk20())
    {
        for (uint32_t index = 0; index < parent->childCount; ++index)
        {
            Parent_1427d7010* child = parent->children[index];
            if (child)
                FUN_1427d7010(child, value);
        }
    }
}
}   // namespace f4m_1427d7010

// @f4 0x1427d70d0
namespace f4m_1427d70d0 {
// Does nothing (an empty override or callback).
void FUN_1427d70d0()
{
}
}   // namespace f4m_1427d70d0

// @f4 0x1427d70e0
namespace f4m_1427d70e0 {
extern float DAT_143086c84;  // degrees to radians
extern float DAT_143086c8c;  // reference half angle, radians
extern float DAT_1438caf6c;  // field-of-view scale

// Tangent from sine and cosine.
inline float TangentOf(float angle) {
    return sinf(angle) / cosf(angle);
}

// Sets the field-of-view scale: tan of half the new angle relative to the reference half angle.
void FUN_1427d70e0(float fieldOfView) {
    float halfAngle = fieldOfView * 0.5f * DAT_143086c84;
    DAT_1438caf6c = TangentOf(halfAngle) / TangentOf(DAT_143086c8c);
}
}   // namespace f4m_1427d70e0

// @f4 0x1427d7270
namespace f4m_1427d7270 {
extern char DAT_1438c50c8[];
void* FUN_1427d7ca0(void* object, void** value);

// Calls FUN_1427d7ca0 with the address of the global at 0x1438c50c8.
void* FUN_1427d7270(void* object)
{
    void* value = DAT_1438c50c8;
    return FUN_1427d7ca0(object, &value);
}
}   // namespace f4m_1427d7270

// @f4 0x1427d72a0
namespace f4m_1427d72a0 {
// src: PC_PDB_2019 0x1427d72a0

struct InstancingEntry
{
    void* m_a;              // 0x00
    void* m_b;              // 0x08
    void* m_instancing;     // 0x10
};

struct InstancingCounts
{
    int m_count;            // 0x00
    int m_active;           // 0x04
    int m_total;            // 0x08
};

class BSShaderManager
{
public:
    static void FinishInstancing();
};

extern InstancingEntry* DAT_1438c50f0;
extern InstancingCounts DAT_1438c50d4;

extern "C" void FUN_1427d7460(void* self, void* a, void* b);

void BSShaderManager::FinishInstancing()
{
    if (DAT_1438c50f0 != 0)
    {
        int count = DAT_1438c50d4.m_count;
        if (count != 0)
        {
            InstancingEntry* entry = DAT_1438c50f0;
            while (count)
            {
                --count;
                if (entry->m_instancing != 0)
                {
                    char closure;
                    FUN_1427d7460(&closure, entry->m_a, entry->m_b);
                    entry->m_instancing = 0;
                }
                ++entry;
            }
            DAT_1438c50d4.m_active = DAT_1438c50d4.m_count;
            DAT_1438c50d4.m_total = DAT_1438c50d4.m_count;
        }
        else
        {
            DAT_1438c50d4.m_active = DAT_1438c50d4.m_count;
            DAT_1438c50d4.m_total = DAT_1438c50d4.m_count;
        }
    }
    else
    {
        DAT_1438c50d4.m_count = 0;
        DAT_1438c50d4.m_active = 0;
        DAT_1438c50d4.m_total = 0;
    }
}
}   // namespace f4m_1427d72a0

// @f4 0x1427d7350
namespace f4m_1427d7350 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;
    void IncRefCount(){_InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));}
    void DecRefCount(){unsigned int remaining=_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));if(remaining==0)DeleteThis();}
};
class NiTexture:public NiRefObject {};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer& operator=(T* object){T* old=m_pObject;if(old!=object){if(object)object->IncRefCount();m_pObject=object;if(old)old->DecRefCount();}return *this;}
};
class NiColor {public:float r,g,b;};
class BSShaderManager {
    BSShaderManager();
public:static void SetFlatAmbientColor(const NiColor&);
};
extern void* DAT_146721ac0;
extern bool DAT_146721abc,DAT_146721abd,DAT_146721aca,DAT_146721c19;
extern unsigned int DAT_146721acc;
extern NiPointer<NiTexture> DAT_146721f60[13];
extern const float DAT_143086c88,DAT_143086c8c;
extern float DAT_1438caf6c;
extern void* DAT_146721ae0;
extern void* DAT_1467220e8;
extern const NiColor DAT_143848c20;
// src: PC_PDB_2019 0x1427d7350
BSShaderManager::BSShaderManager() {
    DAT_146721ac0=0;
    DAT_146721abc=false;
    for(int i=0;i<13;++i)DAT_146721f60[i]=static_cast<NiTexture*>(0);
    DAT_146721c19=false;
    DAT_146721abd=true;
    DAT_146721acc=0;
    DAT_146721aca=false;
    DAT_1438caf6c=(sinf(DAT_143086c88)/cosf(DAT_143086c88))/(sinf(DAT_143086c8c)/cosf(DAT_143086c8c));
    DAT_146721ae0=0;
    DAT_1467220e8=0;
    SetFlatAmbientColor(DAT_143848c20);
}
}   // namespace f4m_1427d7350

// @f4 0x1427d7460
namespace f4m_1427d7460 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline void* Unknown1427d7460Allocate(MemoryManager& manager, size_t size, uint32_t alignment, bool aligned)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&manager, &DAT_1438cce00);
    }
    return manager.Allocate(size, alignment, aligned);
}

inline void Unknown1427d7460Deallocate(MemoryManager& manager, void* block)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&manager, &DAT_1438cce00);
    }
    manager.Deallocate(block, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1427d7460Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The out-of-line destructors of the BSTArray bases.  src: f4decomp_symbols.json
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

class BSGeometry;
class NiAVObject;

// A group of geometry drawn as instances.  src: f4decomp_symbols.json (BSInstanceGroup)
class BSInstanceGroup {
public:
    BSInstanceGroup() throw();
    virtual ~BSInstanceGroup();
    virtual void DeleteThis();

    void Add(BSGeometry* geometry);

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
    char unk0c[0xbc - 0x0c];
    float unkbc;
    char unkc0[0x108 - 0xc0];
    uint64_t flags;
};

// A counted reference to an instance group.
class Unknown1427d7460Ptr {
public:
    explicit Unknown1427d7460Ptr(BSInstanceGroup* object) : object(object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    Unknown1427d7460Ptr& operator=(BSInstanceGroup* newObject)
    {
        BSInstanceGroup* old = object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    BSInstanceGroup* operator->() const { return object; }

    BSInstanceGroup* object;
};

// A BSTArray of instance groups on the heap allocator.
class Unknown1427d7460Groups : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1427d7460Ptr& operator[](uint32_t index) { return static_cast<Unknown1427d7460Ptr*>(data)[index]; }

    uint32_t Add()
    {
        Unknown1427d7460Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1427d7460Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1427d7460Ptr* slot = static_cast<Unknown1427d7460Ptr*>(data) + index;
            if (slot) {
                new (slot) Unknown1427d7460Ptr(nullptr);
            }
        }
        return index;
    }
};

// A BSTArray of geometry on the heap allocator.
class Unknown1427d7460GeometryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSGeometry*& operator[](int64_t index) { return static_cast<BSGeometry**>(data)[index]; }

    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// The graph of rooms and portals.  src: f4decomp_symbols.json (BSPortalGraph)
static const size_t kBSInstanceGroupSize = 0x55f0;

// The graph of rooms and portals.  src: f4decomp_symbols.json (BSPortalGraph)
class BSPortalGraph {
public:
    void AttachAlwaysRenderChild(NiAVObject* child);
};

// The object that holds the portal graph.
class Unknown1427d7460Scene {
public:
    char unk00[0x238];
    BSPortalGraph* portalGraph;
};

extern Unknown1427d7460Groups DAT_146721b40;
extern Unknown1427d7460Scene* DAT_146721b70;

// The visitor of BSShaderManager that turns a list of geometry into one instance group: the group is kept, attached
// to the portal graph as always rendered, and the list is freed.
// src: PC_PDB_2019 0x1427d7460
class Unknown1427d7460Visitor {
public:
    uint32_t FUN_1427d7460(void* parameter0, Unknown1427d7460GeometryArray* apGArray);
};

uint32_t Unknown1427d7460Visitor::FUN_1427d7460(void* parameter0, Unknown1427d7460GeometryArray* apGArray)
{
    uint32_t count = apGArray->size;
    if (static_cast<int32_t>(count) > 1) {
        uint32_t index = DAT_146721b40.Add();
        DAT_146721b40[index] = new (Unknown1427d7460Allocate(DAT_1438cc980, kBSInstanceGroupSize, 16, true)) BSInstanceGroup;
        BSInstanceGroup* created = DAT_146721b40[index].object;
        created->flags |= 0x800;
        created->unkbc = 1.0f;
        BSInstanceGroup* group = DAT_146721b40[index].object;
        for (int64_t i = 0; i < count; ++i) {
            group->Add((*apGArray)[i]);
        }
        DAT_146721b70->portalGraph->AttachAlwaysRenderChild(reinterpret_cast<NiAVObject*>(DAT_146721b40[index].object));
        apGArray->Destroy();
        Unknown1427d7460Deallocate(DAT_1438cc980, apGArray);
    }
    return 1;
}
}   // namespace f4m_1427d7460

// @f4 0x1427d7680
namespace f4m_1427d7680 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1427d7680(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1427d7680

// @f4 0x1427d7710
namespace f4m_1427d7710 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1427d7710(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1427d7710

// @f4 0x1427d7730
namespace f4m_1427d7730 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1427d7730(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1427d7730

// @f4 0x1427d77f0
namespace f4m_1427d77f0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_1427d77f0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1427d77f0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1427d77f0

// @f4 0x1427d7860
namespace f4m_1427d7860 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_1427d7860(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1427d7860

// @f4 0x1427d7920
namespace f4m_1427d7920 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_1427d7920(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1427d7920

// @f4 0x1427d79e0
namespace f4m_1427d79e0 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_1427d79e0
{
    void* key;                      // 0x00
    uint64_t value;                 // 0x08
    MapEntry_1427d79e0* next;       // 0x10
};

// src: reasoned name
struct HashMap_1427d79e0
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry_1427d79e0* buckets;    // 0x20
};

// The object that receives each entry.  src: reasoned name
struct EntryOwner_1427d79e0;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1427d7460(EntryOwner_1427d79e0* owner, void* key, uint64_t value);
void FUN_141b0f450(uint64_t* global, int* flag);
struct OwnedObject;
void FUN_141b0f2e0(uint64_t* global, OwnedObject* block, int mode);

// Hands every chained entry to the owner, then frees the bucket block when asked to.
void FUN_1427d79e0(HashMap_1427d79e0* map, EntryOwner_1427d79e0* owner, bool freeBuckets)
{
    MapEntry_1427d79e0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1427d7460(owner, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1427d79e0

// @f4 0x1427d7aa0
namespace f4m_1427d7aa0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_1427d93e0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_1427d7aa0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_1427d7aa0(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_1427d93e0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427d7aa0

// @f4 0x1427d7c10
namespace f4m_1427d7c10 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1427d9580(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1427d7aa0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1427d7c10(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427d7aa0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1427d9580(table);
    }
}
}   // namespace f4m_1427d7c10

// @f4 0x1427d7ca0
namespace f4m_1427d7ca0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_1427d8720(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1427d7ca0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1427d8720(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1427d7ca0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427d7ca0

// @f4 0x1427d7d70
namespace f4m_1427d7d70 {
struct Node_1427d7d70;
struct Leaf_1427d7d70;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1427d7d70 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1427d7d70* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1427d7d70* AsLeaf();
};

struct Node_1427d7d70 {
    uint8_t unk00[0x128];
    Object_1427d7d70** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1427d8b30(void* visitor, Leaf_1427d7d70* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1427d7d70(Object_1427d7d70* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1427d7d70* leaf = object->AsLeaf()) {
            result = FUN_1427d8b30(visitor, leaf);
        } else if (Node_1427d7d70* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1427d7d70* child = node->children[i];
                result = FUN_1427d7d70(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1427d7d70

// @f4 0x1427d7e30
namespace f4m_1427d7e30 {
struct Node_1427d7e30;
struct Leaf_1427d7e30;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1427d7e30 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1427d7e30* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1427d7e30* AsLeaf();
};

struct Node_1427d7e30 {
    uint8_t unk00[0x128];
    Object_1427d7e30** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1427d8b90(void* visitor, Leaf_1427d7e30* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1427d7e30(Object_1427d7e30* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1427d7e30* leaf = object->AsLeaf()) {
            result = FUN_1427d8b90(visitor, leaf);
        } else if (Node_1427d7e30* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1427d7e30* child = node->children[i];
                result = FUN_1427d7e30(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1427d7e30

// @f4 0x1427d7f10
namespace f4m_1427d7f10 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1427d7f10: construct the array allocator and base, then return it.
void* FUN_1427d7f10(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427d7f10

// @f4 0x1427d7f30
namespace f4m_1427d7f30 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1427d7f30: construct the array allocator and base, then return it.
void* FUN_1427d7f30(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427d7f30

// @f4 0x1427d7f50
namespace f4m_1427d7f50 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1427d7f50: construct the array allocator and base, then return it.
void* FUN_1427d7f50(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427d7f50
