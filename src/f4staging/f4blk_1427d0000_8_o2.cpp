// src/f4staging/f4blk_1427d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <new>

// @f4 0x1427d81b0
namespace f4m_1427d81b0 {
extern "C" {
    extern void* DAT_142c556f0[];
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void __fastcall FUN_14010a0a0();
}

struct _1427d81b0_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _1427d81b0_Coll* DAT_145b5be58;

struct _1427d81b0_Setting {
    void* vtbl;
    void* name;
    void* defVal;

    // src: reasoned name
    _1427d81b0_Setting(void* a2, void* a3);
};

_1427d81b0_Setting::_1427d81b0_Setting(void* a2, void* a3)
    : defVal(a2), name(a3), vtbl(DAT_142c556f0)
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Register(this);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_1427d81b0

// @f4 0x1427d8260
namespace f4m_1427d8260 {
struct BSGeometry;  // BSGeometry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1427d8260();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSGeometryPtrArray::FUN_1427d8260()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1427d8260

// @f4 0x1427d82a0
namespace f4m_1427d82a0 {
struct BSShaderTextureSet;  // BSShaderTextureSet
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSShaderTextureSet*, BSTArrayHeapAllocator>
struct BSShaderTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1427d82a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSShaderTextureSetPtrArray::FUN_1427d82a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1427d82a0

// @f4 0x1427d82e0
namespace f4m_1427d82e0 {
struct RefBase_1427d82e0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1427d82e0 { RefBase_1427d82e0* obj; };

struct ScrapArr_1427d82e0 {
    Elem_1427d82e0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1427d82e0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1427d82e0::FUN_1427d82e0() {
    Elem_1427d82e0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1427d82e0

// @f4 0x1427d8380
namespace f4m_1427d8380 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1427d84a0(void*);

void FUN_1427d8380(Object* apArg1)
{
    FUN_1427d84a0(&apArg1->m8);
}
}   // namespace f4m_1427d8380

// @f4 0x1427d8390
namespace f4m_1427d8390 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1427d83d0(void*);

void FUN_1427d8390(Object* apArg1)
{
    FUN_1427d83d0(&apArg1->m8);
}
}   // namespace f4m_1427d8390

// @f4 0x1427d83a0
namespace f4m_1427d83a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1427d84a0(void*);

void FUN_1427d83a0(Object* apArg1)
{
    FUN_1427d84a0(&apArg1->m8);
}
}   // namespace f4m_1427d83a0

// @f4 0x1427d83b0
namespace f4m_1427d83b0 {
void FUN_1427d83d0();

void FUN_1427d83b0(void)
{
    FUN_1427d83d0();
    return;
}
}   // namespace f4m_1427d83b0

// @f4 0x1427d83c0
namespace f4m_1427d83c0 {
void FUN_1427d84a0();

void FUN_1427d83c0(void)
{
    FUN_1427d84a0();
    return;
}
}   // namespace f4m_1427d83c0

// @f4 0x1427d83d0
namespace f4m_1427d83d0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_1427d94c0(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_1427d83d0(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_1427d94c0(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1427d83d0

// @f4 0x1427d84a0
namespace f4m_1427d84a0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1427d94d0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1427d84a0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1427d94d0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1427d84a0

// @f4 0x1427d8630
namespace f4m_1427d8630 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1427d8630(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1427d8630

// @f4 0x1427d8670
namespace f4m_1427d8670 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1427d8670(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1427d8670

// @f4 0x1427d8720
namespace f4m_1427d8720 {
void* AllocateDefaultAlignedBytes(unsigned __int64 size);
void FUN_141b10470(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void FUN_141b10740(uint32_t* out, const void* data, uint32_t size, uint32_t seed);
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
void FUN_141b10fd0(void* allocator);
void FUN_141b10d00(void* base);
extern void* DAT_146721908;

struct TextureSet {
    virtual void v00();
    virtual void DeleteThis();
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual const void* GetTexturePath(uint32_t index);
    long refCount;
};

struct Material {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual uint32_t GetType();
    char pad08[0x70];
    TextureSet* textureSet; // +0x78
};

struct ShaderProperty {
    virtual void v00(); virtual void v01();
    virtual void* GetRTTI();
    char pad08[0x28];
    uint64_t flags;     // +0x30
    char pad38[0x20];
    Material* material; // +0x58
};

struct AlphaProperty {
    char pad00[0x28];
    uint16_t flags; // +0x28
};

struct Shape {
    char pad00[0x130];
    AlphaProperty* alpha;   // +0x130
    ShaderProperty* shader; // +0x138
    void* skin;             // +0x140
    uint64_t vertexDesc;    // +0x148
};

struct Object {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07();
    virtual Shape* AsShape();
    char pad08[0x100];
    uint8_t flags; // +0x108
};

struct ShapeList : BSTArrayHeapAllocator, BSTArrayBase {};

struct MaterialKey {
    uint32_t type;
    uint32_t textures[6];
    uint32_t srcBlend;
    uint32_t dstBlend;
    bool blend;
    bool flagA;
    bool flagB;
    bool flagC;
};

inline uint32_t HashKey(const uint64_t& k)
{
    uint32_t hash;
    FUN_141b10830(&hash, k, 0);
    return hash;
}

struct BatchMap;
struct BatchMapEntry;
bool FUN_1427d7aa0(BatchMap* map, void* entries, uint32_t hash, uint64_t* key, ShapeList** value, uint8_t* out);
void FUN_1427d9580(BatchMap* map);

struct BatchMap {
    struct Entry {
        uint64_t key;
        ShapeList* value;
        Entry* next;
    };

    Entry* Find(const uint64_t& k) const
    {
        uint32_t hash = HashKey(k);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }

    bool Lookup(const uint64_t& k, ShapeList*& v) const
    {
        Entry* e = Find(k);
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};


struct BatchTable {
    uint64_t pad00;
    BatchMap map; // +0x08
};

struct Batcher {
    BatchTable* table;
};

int FUN_1427d8720(Batcher* self, Object* object)
{
    if (object->flags & 1)
        return 2;

    Shape* shape = object->AsShape();
    if (shape && !shape->skin) {
        ShaderProperty* shader = shape->shader;
        if (shader && shader->GetRTTI() == &DAT_146721908) {
            if (!((shader->flags & 0x2000000000000000ULL) > 0)) {
                AlphaProperty* alpha = shape->alpha;
                if (!alpha || !(alpha->flags & 1) || (shader->flags & 0x4000000) > 0) {
                    Material* material = shader->material;
                    TextureSet* textureSet = material->textureSet;
                    if (textureSet)
                        _InterlockedIncrement(&textureSet->refCount);

                    MaterialKey key;
                    key.type = material->GetType();
                    if (textureSet) {
                        FUN_141b10470(&key.textures[0], textureSet->GetTexturePath(0), 2, 0);
                        FUN_141b10470(&key.textures[1], textureSet->GetTexturePath(1), 2, 0);
                        FUN_141b10470(&key.textures[2], textureSet->GetTexturePath(2), 2, 0);
                        FUN_141b10470(&key.textures[3], textureSet->GetTexturePath(7), 2, 0);
                        FUN_141b10470(&key.textures[4], textureSet->GetTexturePath(4), 2, 0);
                        FUN_141b10470(&key.textures[5], textureSet->GetTexturePath(2), 2, 0);
                    } else {
                        key.textures[0] = 0;
                        key.textures[1] = 0;
                        key.textures[2] = 0;
                        key.textures[3] = 0;
                        key.textures[4] = 0;
                        key.textures[5] = 0;
                    }
                    if (alpha) {
                        key.blend = alpha->flags & 1;
                        key.srcBlend = (alpha->flags >> 1) & 0xf;
                        key.dstBlend = (alpha->flags >> 5) & 0xf;
                    } else {
                        key.blend = false;
                        key.srcBlend = 6;
                        key.dstBlend = 7;
                    }
                    key.flagA = (shader->flags & 0x4000000) > 0;
                    key.flagB = (shader->flags & 0x1000) > 0;
                    key.flagC = (shader->flags & 0x2000000000000000ULL) > 0;

                    uint32_t crc = 0;
                    FUN_141b10740(&crc, &key, sizeof(key), 0);
                    uint64_t id = ((uint64_t)crc << 32) | shape->vertexDesc;

                    uint64_t key2 = id;

                    ShapeList* list;
                    ShapeList* slot;
                    if (self->table->map.Lookup(id, slot)) {
                        list = slot;
                    } else {
                        list = (ShapeList*)AllocateDefaultAlignedBytes(sizeof(ShapeList));
                        if (list) {
                            FUN_141b10fd0(list);
                            FUN_141b10d00(static_cast<BSTArrayBase*>(list));
                            slot = list;
                        } else {
                            list = 0;
                            slot = 0;
                        }
                        BatchMap* map = &self->table->map;
                        uint32_t hash = HashKey(id);
                        uint8_t out;
                        while (!FUN_1427d7aa0(map, map->entries, hash, &key2, &slot, &out))
                            FUN_1427d9580(map);
                    }
                    uint32_t index = list->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(list), list->capacity, sizeof(Shape*));
                    if (index != (uint32_t)-1) {
                        Shape** item = &((Shape**)list->data)[index];
                        if (item)
                            *item = shape;
                    }

                    if (textureSet) {
                        if (_InterlockedDecrement(&textureSet->refCount) == 0)
                            textureSet->DeleteThis();
                    }
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_1427d8720

// @f4 0x1427d8b30
namespace f4m_1427d8b30 {
// A 12-byte integer triple.  src: reasoned name
struct Triple
{
    uint32_t m_auValue[3];
};

// The object whose virtual type is queried.  src: reasoned name
class Target
{
public:
    virtual void Slot0();        // 0x00
    virtual void Slot1();        // 0x08
    virtual void* GetType();     // 0x10

    uint8_t m_auUnk008[0x28];    // 0x18
    volatile uint32_t m_uiFlags; // 0x30
    uint8_t m_auUnk034[0x84];    // 0x34
    Triple* m_pTriple;           // 0xb8
};

// The argument that references the target.  src: reasoned name
struct Arg
{
    uint8_t m_auUnk000[0x138];
    Target* m_pTarget;           // 0x138
};

// The object that supplies the source triple.  src: reasoned name
struct Source
{
    Triple* m_pTriple;           // 0x00
};

extern "C" char DAT_146721908;

// Copies the triple into a matching target of the right type.  src: reasoned name
int32_t FUN_1427d8b30(Source* pSource, Arg* pArg)
{
    Target* pTarget = pArg->m_pTarget;
    if (pTarget != NULL)
    {
        uint64_t uiFlags = pTarget->m_uiFlags;
        if ((uiFlags & 0x20000000) > 0)
        {
            if (pTarget->GetType() == &DAT_146721908)
            {
                Triple* pDst = pTarget->m_pTriple;
                Triple* pSrc = pSource->m_pTriple;
                *pDst = *pSrc;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1427d8b30

// @f4 0x1427d8b90
namespace f4m_1427d8b90 {
namespace BSVisit
{
    enum BSVisitControl
    {
        BSVC_CONTINUE = 0,
        BSVC_STOP = 1
    };
}

class NiColor;

class NiRTTI;

class BSShaderProperty
{
public:
    virtual void v0();
    virtual void v1();
    virtual const NiRTTI* GetRTTI();    // 0x10

    void SetFlag(uint32_t flag, bool value);

    char pad08[0x2c - 0x08];
    uint32_t emitMultiple;              // 0x2c
    uint64_t flags;                     // 0x30
    char pad38[0x78 - 0x38];
    NiColor* pEmitColor;                // 0x78
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    void ReplaceEmitColor(NiColor* apColor);
};

class BSGeometry
{
public:
    char pad00[0x138];
    BSShaderProperty* shaderProperty;   // 0x138
};

extern NiRTTI DAT_146721908;
extern NiRTTI DAT_1467218f8;

class SetExternalEmittanceFunctor
{
public:
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry);

    NiColor* pEmitColor;
};

// src: PC_PDB_2019 0x1427d8b90
BSVisit::BSVisitControl SetExternalEmittanceFunctor::operator()(BSGeometry* apGeometry)
{
    BSShaderProperty* pShader = apGeometry->shaderProperty;
    if (pShader && (pShader->flags & 0x20000000) > 0)
    {
        if (pShader->GetRTTI() == &DAT_146721908)
        {
            ((BSLightingShaderProperty*)pShader)->ReplaceEmitColor(pEmitColor);
        }
        else if (pShader->GetRTTI() == &DAT_1467218f8)
        {
            NiColor* color = pEmitColor;
            pShader->pEmitColor = color;
            pShader->SetFlag(0x3e, color == 0);
            pShader->emitMultiple = 0x7fffffff;
        }
    }
    return BSVisit::BSVC_CONTINUE;
}
}   // namespace f4m_1427d8b90

// @f4 0x1427d8c30
namespace f4m_1427d8c30 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1427d8c30(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1427d8c30

// @f4 0x1427d8cb0
namespace f4m_1427d8cb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1427d8cb0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_1427d8cb0

// @f4 0x1427d8d10
namespace f4m_1427d8d10 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

struct Object1427d8d10 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object1427d8d10* FUN_1427d8d10(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object1427d8d10* Object1427d8d10::FUN_1427d8d10(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427d8d10

// @f4 0x1427d8d60
namespace f4m_1427d8d60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1427d8d60(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427d8d60

// @f4 0x1427d8dd0
namespace f4m_1427d8dd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1427d9a10(void*, int);

void* FUN_1427d8dd0(void* apArg1, int apArg2)
{
    FUN_1427d9a10(apArg1, apArg2);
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
}   // namespace f4m_1427d8dd0

// @f4 0x1427d8e50
namespace f4m_1427d8e50 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1427d8e50(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_1427d8e50(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_1427d8e50

// @f4 0x1427d8eb0
namespace f4m_1427d8eb0 {
struct BSShaderTextureSet;  // BSShaderTextureSet

// BSTArray<BSShaderTextureSet*, BSTArrayHeapAllocator>
struct BSShaderTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSShaderTextureSet* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSShaderTextureSetPtrArray::Add(BSShaderTextureSet* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSShaderTextureSet*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSShaderTextureSet**>(data)[index]) BSShaderTextureSet*(item);
    }
    return index;
}
}   // namespace f4m_1427d8eb0

// @f4 0x1427d8f10
namespace f4m_1427d8f10 {
// Append one uninitialised pair-sized element to an engine array and clear it.
// src: reasoned name (engine array append idiom, measured at 0x141041bd0).
struct PairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_1427d8f10(PairArray* array) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        void** slot = static_cast<void**>(array->allocator.data) + index;
        if (slot) {
            *slot = 0;
        }
    }
    return index;
}
}   // namespace f4m_1427d8f10

// @f4 0x1427d8f70
namespace f4m_1427d8f70 {
struct BSGeometry;  // BSGeometry

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSGeometryPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSGeometry*));
}
}   // namespace f4m_1427d8f70

// @f4 0x1427d8fb0
namespace f4m_1427d8fb0 {
struct BSShaderTextureSet;  // BSShaderTextureSet

// BSTArray<BSShaderTextureSet*, BSTArrayHeapAllocator>
struct BSShaderTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSShaderTextureSetPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSShaderTextureSet*));
}
}   // namespace f4m_1427d8fb0

// @f4 0x1427d8ff0
namespace f4m_1427d8ff0 {
struct NiPointerBSInstanceGroup;  // NiPointer<BSInstanceGroup>

// BSTArray<NiPointer<BSInstanceGroup>, BSTArrayHeapAllocator>
struct NiPointerBSInstanceGroupArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSInstanceGroupArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSInstanceGroup>) */);
}
}   // namespace f4m_1427d8ff0
