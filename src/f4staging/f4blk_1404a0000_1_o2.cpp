// src/f4staging/f4blk_1404a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x1404a1020
namespace f4m_1404a1020 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_1404a1020(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1404a1020

// @f4 0x1404a10c0
namespace f4m_1404a10c0 {
class TESForm;
class BGSCameraPath;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSCameraPath, 100>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(100, this);
}
}   // namespace f4m_1404a10c0

// @f4 0x1404a10f0
namespace f4m_1404a10f0 {
class TESForm;
template<class T> class NiTMallocInterface;

extern void* FUN_141b3d6c0(size_t bytes);

template<class T, class Allocator>
class NiTLargeArray {
public:
    NiTLargeArray(uint32_t initialCapacity, uint32_t growBy);
    virtual ~NiTLargeArray();

private:
    T* entries;
    uint32_t capacity;
    uint32_t size;
    uint32_t occupied;
    uint32_t growth;
};

// src: RTTI identifies the TESForm pointer array specialization; initialization identifies its constructor.
template<>
NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> >::NiTLargeArray(
    uint32_t initialCapacity, uint32_t growBy)
    : capacity(initialCapacity), size(0), occupied(0), growth(growBy) {
    if (initialCapacity)
        entries = static_cast<TESForm**>(FUN_141b3d6c0(sizeof(*entries) * initialCapacity));
    else
        entries = 0;
}
}   // namespace f4m_1404a10f0

// @f4 0x1404a1140
namespace f4m_1404a1140 {
extern "C" void* DAT_142c8b5e0;
extern "C" void* DAT_142c8b5f0;
extern "C" void* FUN_141b3d6c0(uint64_t size);

struct NiTLargePrimitiveArray_1404a1140 {
    void* vtable;
    void* data;
    uint32_t count;
    uint32_t pad14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" NiTLargePrimitiveArray_1404a1140* FUN_1404a1140(NiTLargePrimitiveArray_1404a1140* self, uint32_t count, uint32_t flags)
{
    self->vtable = &DAT_142c8b5e0;
    self->count = count;
    self->unk1c = flags;
    self->unk18 = 0;
    self->pad14 = 0;
    if (count != 0) {
        self->data = FUN_141b3d6c0(static_cast<uint64_t>(count) << 3);
    } else {
        self->data = nullptr;
    }
    self->vtable = &DAT_142c8b5f0;
    return self;
}
}   // namespace f4m_1404a1140

// @f4 0x1404a11d0
namespace f4m_1404a11d0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1404a11d0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1404a11d0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1404a11d0

// @f4 0x1404a1270
namespace f4m_1404a1270 {
class TESForm;
class BGSCameraPath;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSCameraPath, 100>::~ConcreteFormFactory()
{
    FUN_140151c30(100);
    FUN_140151af0(this);
}
}   // namespace f4m_1404a1270

// @f4 0x1404a1300
namespace f4m_1404a1300 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_1404a1aa0(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1404a1300 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls1404a1300* FUN_1404a1300(int flags);
};

Cls1404a1300* Cls1404a1300::FUN_1404a1300(int flags)
{
    FUN_1404a1aa0(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1404a1300

// @f4 0x1404a1360
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404a1360 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSCameraPath;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSCameraPath, 100>* FUN_1404a1360(ConcreteFormFactory<BGSCameraPath, 100>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSCameraPath, 100>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a1360
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a13d0
namespace f4m_1404a13d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c8b5e0[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1404a13d0(void** self, uint32_t flags) {
    self[0] = DAT_142c8b5e0;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1404a13d0

// @f4 0x1404a1440
namespace f4m_1404a1440 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c8b5e0[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1404a1440(void** self, uint32_t flags) {
    self[0] = DAT_142c8b5e0;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1404a1440

// @f4 0x1404a14b0
namespace f4m_1404a14b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14049f370(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404a14b0(void* object, uint32_t flags)
{
    FUN_14049f370(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404a14b0

// @f4 0x1404a1510
namespace f4m_1404a1510 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c8b5e0[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1404a1510(void** self, uint32_t flags) {
    self[0] = DAT_142c8b5e0;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1404a1510

// @f4 0x1404a1580
namespace f4m_1404a1580 {
struct MemoryManager;
struct ListItem;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Singly linked list node (BSSimpleList).
struct ListNode
{
    ListNode(ListItem* value) : item(value), next(0) {}

    ListItem* item;
    ListNode* next;  // 0x08
};

// Optional node factory: builds a node holding item.
typedef ListNode* (*NodeFactory)(ListItem* item, void* context);

// BSSimpleList<ListItem*> push_front: the head node is embedded, so the old head moves into a new second node.
void FUN_1404a1580(ListNode* list, ListItem* const* item, NodeFactory factory, void* context)
{
    if (*item)
    {
        if (!list->item)
        {
            list->item = *item;
        }
        else
        {
            ListNode* node;
            if (factory)
                node = factory(list->item, context);
            else
            {
                void* memory = GameHeapAlloc(sizeof(ListNode));
                node = memory ? new (memory) ListNode(list->item) : 0;
            }
            node->next = list->next;
            list->next = node;
            list->item = *item;
        }
    }
}
}   // namespace f4m_1404a1580

// @f4 0x1404a1620
namespace f4m_1404a1620 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1404a1620 {
    explicit ListNode1404a1620(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1404a1620* next;  // 08

    void FUN_1404a1620(void* const& value, ListNode1404a1620* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1404a1620::FUN_1404a1620(void* const& value, ListNode1404a1620* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1404a1620* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode1404a1620), 0, false);
        node->next = memory ? new (memory) ListNode1404a1620(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1404a1620

// @f4 0x1404a16f0
namespace f4m_1404a16f0 {
// The shared memory manager and its initialisation state.  src: shared header note
extern "C" uint8_t DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

extern "C" uint8_t DAT_142c8b388[];  // src: RTTI - BGSCameraPath vtable
extern "C" void FUN_141b0f450(void* heap, int32_t* state);
extern "C" void FUN_140151e30(void* form);
extern "C" void FUN_14072aa00(void* subobject);

// A camera path form: the form header, a subobject at +0x20 and the path data.
// src: RTTI (??_7BGSCameraPath@@6B@)
struct BGSCameraPath
{
    void* m_pVtable;           // 0x00
    uint8_t m_auGap08[0x12];   // 0x08
    uint8_t m_uFormType;       // 0x1a
    uint8_t m_auGap1b[0x05];   // 0x1b
    void* m_pSubobject20;      // 0x20
    void* m_pField28;          // 0x28
    void* m_pField30;          // 0x30
    uint8_t m_uField38;        // 0x38
    uint8_t m_auGap39[0x07];   // 0x39
    void* m_pField40;          // 0x40
    void* m_pField48;          // 0x48
    void* m_pField50;          // 0x50
};

// Allocates and constructs a camera path form, or returns NULL.
// src: RTTI (??_7BGSCameraPath@@6B@)
BGSCameraPath* FUN_1404a16f0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    BGSCameraPath* path = (BGSCameraPath*)((MemoryManager*)DAT_1438cc980)->Allocate(0x58, 0, false);

    if (path != NULL)
    {
        FUN_140151e30(path);
        path->m_pVtable = DAT_142c8b388;
        FUN_14072aa00(&path->m_pSubobject20);
        path->m_pField28 = NULL;
        path->m_pField30 = NULL;
        path->m_pField40 = NULL;
        path->m_uField38 = 0;
        path->m_pField48 = NULL;
        path->m_pField50 = NULL;
        path->m_uFormType = 0x64;
        return path;
    }

    return NULL;
}
}   // namespace f4m_1404a16f0

// @f4 0x1404a1790
namespace f4m_1404a1790 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_1404a1790(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1404a1790

// @f4 0x1404a17f0
namespace f4m_1404a17f0 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_1404a17f0(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1404a17f0

// @f4 0x1404a18c0
namespace f4m_1404a18c0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSCameraPath factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSCameraPathFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x64);
}
}   // namespace f4m_1404a18c0

// @f4 0x1404a18d0
namespace f4m_1404a18d0 {
class BGSCameraPathFactory
{
public:
    virtual ~BGSCameraPathFactory();
    virtual const char* FUN_1404a18d0() const;

private:
    const char* formName;
};

const char* BGSCameraPathFactory::FUN_1404a18d0() const
{
    return formName;
}
}   // namespace f4m_1404a18d0

// @f4 0x1404a18e0
namespace f4m_1404a18e0 {
// Returns the object itself.
void* FUN_1404a18e0(void* self) { return self; }
}   // namespace f4m_1404a18e0

// @f4 0x1404a18f0
namespace f4m_1404a18f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404a18f0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404a18f0

// @f4 0x1404a1900
namespace f4m_1404a1900 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void* FUN_1404a1900(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_1404a1900

// @f4 0x1404a1910
namespace f4m_1404a1910 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

void* FUN_1404a1910(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1404a1910

// @f4 0x1404a1920
namespace f4m_1404a1920 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* FUN_1404a1920(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_1404a1920

// @f4 0x1404a1930
namespace f4m_1404a1930 {
extern "C" uint64_t FUN_1404a1930(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1404a1930

// @f4 0x1404a1950
namespace f4m_1404a1950 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" bool FUN_1404a1950(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_1404a1950

// @f4 0x1404a1970
namespace f4m_1404a1970 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void FUN_1404a1aa0(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_1404a1970(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                FUN_1404a1aa0(second, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            FUN_1404a1aa0(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_1404a1970

// @f4 0x1404a1aa0
namespace f4m_1404a1aa0 {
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

void FUN_1404a1aa0(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    FUN_1404a1aa0(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_1404a1aa0

// @f4 0x1404a1b70
namespace f4m_1404a1b70 {
struct Container_1404a1b70 {
    uint64_t unk00;
    void** data;
    uint32_t unk10;
    uint32_t count;
    uint32_t unk18;
};

extern "C" void* FUN_1404a1b70(Container_1404a1b70* self, uint32_t index)
{
    void** data = self->data;
    if (index >= self->count) {
        return nullptr;
    }
    void** item = &data[index];
    void* value = *item;
    *item = nullptr;
    if (value != nullptr) {
        self->unk18--;
    }
    uint32_t last = self->count - 1;
    if (index == last) {
        self->count = last;
    }
    return value;
}
}   // namespace f4m_1404a1b70

// @f4 0x1404a1bb0
namespace f4m_1404a1bb0 {
struct ListNode
{
    void* value;
    ListNode* next;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1404a1aa0(ListNode* node, void* context, bool releaseValue);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

typedef void (*NodeDisposer)(ListNode*, void*);

inline void FreeNode(ListNode* node)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0f2e0(&DAT_1438cc980, node, false);
}

void FUN_1404a1bb0(ListNode* head, NodeDisposer dispose, void* context)
{
    ListNode* next = head->next;
    if (next)
    {
        head->next = next->next;
        head->value = next->value;
        next->next = 0;
        if (dispose)
        {
            return dispose(next, context);
        }

        FUN_1404a1aa0(next, 0, false);
        return FreeNode(next);
    }
    head->value = 0;
}
}   // namespace f4m_1404a1bb0

// @f4 0x1404a1ce0
namespace f4m_1404a1ce0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404a1ce0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404a1ce0

// @f4 0x1404a1d30
namespace f4m_1404a1d30 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1404a1d30(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404a1d30

// @f4 0x1404a1d80
namespace f4m_1404a1d80 {
class BGSCameraPath;

// src: RTTI (vtable ??_7NiFormArray@@6B@)
class NiFormArray
{
public:
    NiFormArray()
    {
        capacity = 0;
        growBy = 1;
        count = 0;
        forms = 0;
    }
    virtual ~NiFormArray();

    void* forms;
    void* capacity;
    uint32_t count;
    uint32_t growBy;
};

// src: RTTI (vtable ??_7?$NiTPrimitiveArray@PEAVBGSCameraPath@@@@6B@)
template <class T>
class NiTPrimitiveArray
{
public:
    NiTPrimitiveArray()
    {
        maxSize = 0;
        growBy = 1;
        size = 0;
        firstEmpty = 0;
        base = 0;
    }
    virtual ~NiTPrimitiveArray();

    T* base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t firstEmpty;
    uint16_t growBy;
};

class CameraPathCollection
{
public:
    CameraPathCollection();

    NiFormArray forms;
    NiTPrimitiveArray<BGSCameraPath*> paths;
    void* current;
};

// src: reasoned name (constructor of the holder of a NiFormArray and a camera path array)
CameraPathCollection::CameraPathCollection() : current(0)
{
}
}   // namespace f4m_1404a1d80

// @f4 0x1404a1dd0
namespace f4m_1404a1dd0 {
extern "C" void FUN_141b3d920(void* ptr);
extern "C" void* DAT_142c8b690;
extern "C" void* DAT_142c8b5e0;

struct NiTArray_1404a1dd0 {
    void* vtable;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    void* vtable20;
    void* unk28;
};

extern "C" void FUN_1404a1dd0(NiTArray_1404a1dd0* self)
{
    self->vtable20 = &DAT_142c8b690;
    FUN_141b3d920(self->unk28);
    void* ptr = self->unk08;
    self->vtable = &DAT_142c8b5e0;
    FUN_141b3d920(ptr);
}
}   // namespace f4m_1404a1dd0

// @f4 0x1404a1e10
namespace f4m_1404a1e10 {
// The singleton is a camera-path form that is looked up lazily.  src: RTTI names
// BGSCameraPath / TESForm and the string literal "DefaultCameraPath" in the image.

struct CameraPathObj {
    void* vtable;
};

struct CameraPathOwner {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};

extern "C" {
extern CameraPathObj* DAT_1459d9848;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1436cb140;
extern char DAT_1436eb6c0;

void* FUN_140152c90(int);
void* FUN_142936c62(void*, int, const void*, const void*, int);
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_14049f320(void*);
void FUN_1401e1fd0(void*, int, void*);
}

typedef void (*SetPathFn)(void*, int, bool);
typedef void (*LoadPathFn)(void*, const char*);

void FUN_1404a1e10(CameraPathOwner* owner)
{
    if (DAT_1459d9848 == nullptr) {
        CameraPathObj* path;
        void* form = FUN_140152c90(0x16);
        path = nullptr;
        CameraPathObj* cast = (CameraPathObj*)FUN_142936c62(form, 0, &DAT_1436cb140, &DAT_1436eb6c0, 0);
        DAT_1459d9848 = cast;
        if (cast == nullptr) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* found = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, 0);
            if (found != nullptr) {
                path = (CameraPathObj*)FUN_14049f320(found);
                DAT_1459d9848 = path;
            } else {
                DAT_1459d9848 = path;
            }
            void** vt = (void**)path->vtable;
            ((SetPathFn)vt[0x208 / 8])(path, 0x16, true);
            CameraPathObj* singleton = DAT_1459d9848;
            void** vt2 = (void**)singleton->vtable;
            ((LoadPathFn)vt2[0x1d8 / 8])(singleton, "DefaultCameraPath");
            FUN_1401e1fd0(owner, owner->unk14, DAT_1459d9848);
        }
    }
}
}   // namespace f4m_1404a1e10

// @f4 0x1404a1f10
namespace f4m_1404a1f10 {
extern void* DAT_1459d9848;

void* FUN_1404a1f10()
{
    return DAT_1459d9848;
}
}   // namespace f4m_1404a1f10

// @f4 0x1404a1f20
namespace f4m_1404a1f20 {
// src: PC_PDB_2019 0x1404a1f20

class BGSCameraPath;

template <class T>
class NiTMallocInterface;

// A small dynamic array owned by an engine object.
template <class T, class ALLOC>
class NiTArray {
public:
    void SetSize(uint32_t uiNewSize);

public:
    void* m_vtable;
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usNumUsed;
    uint16_t m_usGrowBy;
};

class BGSCameraPathManager {
public:
    void AddLoadedPath(BGSCameraPath* apPath);

public:
    void* m_vtable;                                                             // 0x00
    NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> m_paths;       // 0x08
    NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> m_loadedPaths; // 0x20
};

void BGSCameraPathManager::AddLoadedPath(BGSCameraPath* apPath)
{
    if (!apPath)
        return;

    NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>>& paths = m_loadedPaths;
    uint32_t uiIndex = paths.m_usSize;
    if (uiIndex >= paths.m_usMaxSize)
        paths.SetSize(uiIndex + paths.m_usGrowBy);
    if (uiIndex >= paths.m_usSize)
    {
        paths.m_usSize = static_cast<uint16_t>(uiIndex + 1);
        ++paths.m_usNumUsed;
    }
    else if (!paths.m_pBase[uiIndex])
    {
        ++paths.m_usNumUsed;
    }
    paths.m_pBase[uiIndex] = apPath;
}
}   // namespace f4m_1404a1f20
