// src/f4staging/f4blk_141ad0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>

// @f4 0x141ad5010
namespace f4m_141ad5010 {
extern "C" void* FUN_141ad1eb0(void* a, void* b);
extern "C" int FUN_141ace260(void* self, void* ptr);
extern "C" void FUN_141ad1f60(void* self, void* ptr);

struct Cls_141ad5010 {
    void* field00;
    void** field08;
};

struct Node_141ad5010 {
    uint8_t unk00[0x38];
    uint32_t field38;
};

extern "C" int FUN_141ad5010(Cls_141ad5010* self, uint32_t value)
{
    void** p = self->field08;
    Node_141ad5010* node = static_cast<Node_141ad5010*>(FUN_141ad1eb0(self->field00, *p));
    node->field38 = value;
    if (FUN_141ace260(self->field00, node) != 1) {
        FUN_141ad1f60(self->field00, node);
    }
    return 1;
}
}   // namespace f4m_141ad5010

// @f4 0x141ad50f0
namespace f4m_141ad50f0 {
void FUN_141ad17c0(void* a, void* item, void* b);

struct Visitor_141ad50f0 {
    void** key;   // 00
    void* a;      // 08
    void* b;      // 10
};

// src: reasoned; FUN_141ad17c0 on items whose key matches; returns 1 (keep visiting). Name unknown.
int FUN_141ad50f0(const Visitor_141ad50f0* visitor, void* item, void* const* key)
{
    if (*visitor->key == *key) {
        FUN_141ad17c0(visitor->a, item, visitor->b);
    }
    return 1;
}
}   // namespace f4m_141ad50f0

// @f4 0x141ad5120
namespace f4m_141ad5120 {
// src: reasoned layout: a float at +0xa4
struct Sound_141ad5120 {
    char unk00[0xa4];
    float volume;  // a4
};

void FUN_141aef530(void* sound, float value);

// src: reasoned; reapplies the sound +0xa4 value through FUN_141aef530; returns 1 (a visitor, third argument). Name unknown.
int FUN_141ad5120(void* unused0, void* unused1, Sound_141ad5120* sound)
{
    FUN_141aef530(sound, sound->volume);
    return 1;
}
}   // namespace f4m_141ad5120

// @f4 0x141ad5150
namespace f4m_141ad5150 {
// src: reasoned layout: a float at +0xa4
struct Sound_141ad5150 {
    char unk00[0xa4];
    float volume;  // a4
};

void FUN_141aef530(void* sound, float value);

// src: reasoned; reapplies the sound +0xa4 value through FUN_141aef530; returns 1 (a second visitor). Name unknown.
int FUN_141ad5150(void* unused, Sound_141ad5150* sound)
{
    FUN_141aef530(sound, sound->volume);
    return 1;
}
}   // namespace f4m_141ad5150

// @f4 0x141ad51b0
namespace f4m_141ad51b0 {
struct Entry_141ad51b0 { char pad[0x38]; uint32_t value; };
struct Inner_141ad51b0 { void* p; };
struct Context_141ad51b0 { Inner_141ad51b0* inner; };
struct List_141ad51b0 { char data[8]; };
struct Obj_141ad51b0 { char data[8]; };

bool FUN_141aef820(Obj_141ad51b0* obj, Inner_141ad51b0* inner, int flags);
Entry_141ad51b0* FUN_141ad1eb0(List_141ad51b0* list, void* key);
int FUN_141ace260(List_141ad51b0* list, Entry_141ad51b0* entry);
void FUN_141ad1f60(List_141ad51b0* list, Entry_141ad51b0* entry);

struct Owner_141ad51b0 {
    Inner_141ad51b0** context;    // 0x00
    List_141ad51b0* list;           // 0x08
    void** key;         // 0x10

    int FUN_141ad51b0(uint32_t value, Obj_141ad51b0* obj);
};

int Owner_141ad51b0::FUN_141ad51b0(uint32_t value, Obj_141ad51b0* obj)
{
    if (FUN_141aef820(obj, *context, 0))
    {
        Entry_141ad51b0* entry = FUN_141ad1eb0(list, *key);
        entry->value = value;
        if (FUN_141ace260(list, entry) != 1)
            FUN_141ad1f60(list, entry);
    }
    return 1;
}
}   // namespace f4m_141ad51b0

// @f4 0x141ad5280
namespace f4m_141ad5280 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual bool Check() = 0;  // vtable +0x70
};

// An object with an optional part at +0x70.  src: reasoned name
struct Owner {
    char unknown000[0x70];
    Part* part;

    bool FUN_141ad5280() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_141ad5280() const
{
    return part && part->Check();
}
}   // namespace f4m_141ad5280

// @f4 0x141ad52d0
namespace f4m_141ad52d0 {
struct Item_141ad52d0
{
    char pad00[0x94];
    uint32_t flags;                 // 0x94
};

struct Entry_141ad52d0
{
    uint32_t key;                   // 0x00
    char pad04[4];
    Item_141ad52d0* value;          // 0x08
    Entry_141ad52d0* next;          // 0x10: null when the slot is empty
};

struct Owner_141ad52d0
{
    char pad00[0x34];
    uint32_t capacity;              // 0x34
    char pad38[8];
    Entry_141ad52d0* sentinel;      // 0x40
    char pad48[8];
    Entry_141ad52d0* entries;       // 0x50
};

struct Source_141ad52d0
{
    void* id;
};

struct Handler_141ad52d0
{
    Source_141ad52d0* source;       // 0x00
    Owner_141ad52d0* owner;         // 0x08
    uint32_t* mask;                 // 0x10

    int FUN_141ad52d0(uint32_t id, void** sender);
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed) throw();
bool FUN_141ac95d0(void* list, Item_141ad52d0* item) throw();
void FUN_141aef4f0(Item_141ad52d0* item, uint32_t arg) throw();

static Entry_141ad52d0* FindEntry(Owner_141ad52d0* table, uint32_t hash, uint32_t id)
{
    Entry_141ad52d0* result = 0;
    Entry_141ad52d0* entries = table->entries;
    if (entries)
    {
        Entry_141ad52d0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == id)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

int Handler_141ad52d0::FUN_141ad52d0(uint32_t id, void** sender)
{
    if (*sender == source->id)
    {
        Owner_141ad52d0* table = owner;
        uint32_t hash;
        FUN_141b107a0(&hash, id, 0);
        Entry_141ad52d0* found = FindEntry(table, hash, id);
        if (found)
        {
            Item_141ad52d0* item = found->value;
            if (item)
            {
                uint32_t m = *mask;
                if (m == 0 || (item->flags & m))
                {
                    if (!FUN_141ac95d0((char*)owner + 0x178, item))
                        FUN_141aef4f0(item, 0);
                }
                uint32_t flags = item->flags;
                if (flags & 0x3000)
                    item->flags = flags | 0x10;
            }
        }
    }
    return 1;
}
}   // namespace f4m_141ad52d0

// @f4 0x141ad54d0
namespace f4m_141ad54d0 {
struct IdArray_141ad54d0 {
    int32_t unk00;             
    uint32_t unk04;             
    uint32_t* unk08;            
    uint32_t count;             
};

struct IdSearchContext_141ad54d0 {
    IdArray_141ad54d0** target; 
    uint32_t id;                
};

uint32_t FUN_141ad54d0(IdSearchContext_141ad54d0* __restrict context, IdArray_141ad54d0* array)
{
    uint32_t ret_p2;
    union { uint32_t found; unsigned char pad_1[4]; }; found = UINT32_MAX;
    uint32_t count = (&array->count)[0];

    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index) {
        uint32_t* items = ((&array->unk00)[0] & 0x80000000u)
            ? reinterpret_cast<uint32_t*>(&array->unk08)
            : (&array->unk08)[0];
        if (items[index] == context->id)
            found = index;
    }

    if (found == UINT32_MAX)
        { ret_p2 = 1; goto exit_p2; }

    IdArray_141ad54d0** slot = context->target;
    found = 0;
    *slot = array;
    ret_p2 = found;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_141ad54d0

// @f4 0x141ad5560
namespace f4m_141ad5560 {
// src: RTTI
class BSGameSound
{
public:
    bool QFlag(uint32_t auiBit) const { return ((uiStateFlags >> auiBit) & 1) != 0; }
    char pad00[0x90];
    uint32_t uiSoundID;
    char pad94[4];
    uint32_t uiStateFlags;
};

// src: PC_PDB_2019 BSAudioManager
class BSAudioManager
{
public:
    // src: PC_PDB_2019 BSAudioManager::SyncedPlaybackManager
    class SyncedPlaybackManager
    {
    private:
        // src: PC_PDB_2019 0x141ac8ba0
        BSGameSound* GetSoundForID(uint32_t auiSoundID);
        friend struct Lambda_141ad5560;
        friend bool FUN_141ad5560(struct Lambda_141ad5560*, uint32_t, void*);
    };
};

struct Lambda_141ad5560
{
    const uint32_t* puiSkipID;
    BSAudioManager::SyncedPlaybackManager* pManager;
    uint32_t* puiResult;
};

// src: PC_PDB_2019 0x141ad5560
bool FUN_141ad5560(Lambda_141ad5560* apThis, uint32_t auiSoundID, void*)
{
    bool bResult = false;
    if (auiSoundID != *apThis->puiSkipID)
    {
        BSGameSound* pSound = apThis->pManager->GetSoundForID(auiSoundID);
        if (pSound->QFlag(7))
        {
            *apThis->puiResult = pSound->uiSoundID;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141ad5560

// @f4 0x141ad55f0
namespace f4m_141ad55f0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141ad55f0: hash a 64-bit value with the supplied seed.
uint32_t FUN_141ad55f0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141ad55f0

// @f4 0x141ad5610
namespace f4m_141ad5610 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_141ad5610(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_141ad5610

// @f4 0x141ad5630
namespace f4m_141ad5630 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141ad5630: hash a 64-bit value with the supplied seed.
uint32_t FUN_141ad5630(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141ad5630

// @f4 0x141ad5650
namespace f4m_141ad5650 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_141ad5650(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_141ad5650

// @f4 0x141ad5670
namespace f4m_141ad5670 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141ad5670: hash a 64-bit value with the supplied seed.
uint32_t FUN_141ad5670(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141ad5670

// @f4 0x141ad5690
namespace f4m_141ad5690 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_141ad5690(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_141ad5690

// @f4 0x141ad56b0
namespace f4m_141ad56b0 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b107a0(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t FUN_141ad56b0(const uint32_t* id, int flags)
{
    Handle handle;
    FUN_141b107a0(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_141ad56b0

// @f4 0x141ad56d0
namespace f4m_141ad56d0 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_141ad56d0(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	FUN_141b107a0(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_141ad56d0

// @f4 0x141ad56f0
namespace f4m_141ad56f0 {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor_141ad56f0 {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void FUN_141ad7040(RecordArray* array, DestroyFunctor_141ad56f0* functor);

void FUN_141ad56f0(RecordArray* array, bool freeMemory)
{
    DestroyFunctor_141ad56f0 functor;
    FUN_141ad7040(array, &functor);
    if (array->heap.data) {
        if (freeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_141ad56f0

// @f4 0x141ad5760
namespace f4m_141ad5760 {
extern void FUN_141ad5830(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_141ad5760(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_141ad5830(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_141ad5760

// @f4 0x141ad5830
namespace f4m_141ad5830 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void FUN_141b138c0(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void FUN_141ad5830(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                FUN_141ad5830(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            FUN_141ad5830(owner, child, context, release);
        }
        if (release) {
            FUN_141b138c0(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_141ad5830

// @f4 0x141ad5960
namespace f4m_141ad5960 {
struct ScatterTableEntry141ad5960
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141ad5960* next;
};

struct ScatterTable141ad5960
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ad5960* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141ad5960(ScatterTable141ad5960* table, ScatterTableEntry141ad5960* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ad5960* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ad5960* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141ad5960* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5960

// @f4 0x141ad5a30
namespace f4m_141ad5a30 {
struct ScatterTableEntry141ad5a30
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141ad5a30* next;
};

struct ScatterTable141ad5a30
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ad5a30* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141ad5a30(ScatterTable141ad5a30* table, ScatterTableEntry141ad5a30* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ad5a30* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ad5a30* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141ad5a30* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5a30

// @f4 0x141ad5b00
namespace f4m_141ad5b00 {
struct HandleMapEntry
{
    uint32_t key;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t growthLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    HandleMapEntry* chainEnd;
};

struct RemovalOutput
{
    void** destination;

    void Store(void* value) const { *destination = value; }
};

bool FUN_141ad5b00(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t& key, const RemovalOutput& output)
{
    bool removed = false;
    if (entries)
    {
        HandleMapEntry* entry = entries + ((map->capacity - 1) & hash);
        if (entry->next)
        {
            HandleMapEntry* previous = 0;
            do
            {
                if (entry->key == key)
                {
                    removed = true;
                    output.Store(entry->value);
                    HandleMapEntry* next = entry->next;
                    if (next == map->chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = map->chainEnd;
                        }
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++map->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5b00

// @f4 0x141ad5bd0
namespace f4m_141ad5bd0 {
extern "C" {
    void __fastcall FUN_141ae1100(void* p, uint32_t flags);
}

struct RefObj_141ad5bd0 {
    volatile long refCount;
};

struct SmartPtr_141ad5bd0 {
    RefObj_141ad5bd0* ptr;

    __forceinline void operator=(const SmartPtr_141ad5bd0& o) {
        RefObj_141ad5bd0* np = o.ptr;
        RefObj_141ad5bd0* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    FUN_141ae1100(op, 1);
                }
            }
        }
    }
};

struct RmEntry_141ad5bd0 {
    uint32_t key;
    uint32_t pad04;
    SmartPtr_141ad5bd0 val;
    RmEntry_141ad5bd0* next;

    __forceinline void DestroyEntry() {
        RefObj_141ad5bd0* p = val.ptr;
        next = 0;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                FUN_141ae1100(p, 1);
            }
        }
    }
};

struct OutFunctor_141ad5bd0 {
    SmartPtr_141ad5bd0* outVal;
};

struct RmTable_141ad5bd0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry_141ad5bd0* sentinel;

    // Removes a matching key from the scatter table, extracts its ref-counted pointer, and releases the entry.
    // src: PC_PDB_2019 0x141ad5bd0
    bool ConditionalRemoveAt(RmEntry_141ad5bd0* entries, uint32_t hash, const uint32_t& key, OutFunctor_141ad5bd0& out);
};

bool RmTable_141ad5bd0::ConditionalRemoveAt(RmEntry_141ad5bd0* entries, uint32_t hash, const uint32_t& key, OutFunctor_141ad5bd0& out) {
    bool removed = false;
    if (entries) {
        RmEntry_141ad5bd0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            RmEntry_141ad5bd0* prev = 0;
            do {
                if (cur->key == k) {
                    *out.outVal = cur->val;
                    RmEntry_141ad5bd0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->DestroyEntry();
                    } else {
                        cur->DestroyEntry();
                        memcpy_s(cur, sizeof(RmEntry_141ad5bd0), next, sizeof(RmEntry_141ad5bd0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5bd0

// @f4 0x141ad5d30
namespace f4m_141ad5d30 {
extern "C" {
    extern uint8_t DAT_1438cc980[];
    extern uint32_t DAT_1438cce00;
    void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
    void __fastcall FUN_141ae2e80(void* entry);
}

struct RefObj_141ad5d30 {
    volatile long refCount;
};

struct SmartPtr_141ad5d30 {
    RefObj_141ad5d30* ptr;

    __forceinline void operator=(const SmartPtr_141ad5d30& o) {
        RefObj_141ad5d30* np = o.ptr;
        RefObj_141ad5d30* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    if (DAT_1438cce00 != 2) {
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(DAT_1438cc980, op, false);
                }
            }
        }
    }
};

struct RmEntry_141ad5d30 {
    uint32_t key;
    uint32_t pad04;
    SmartPtr_141ad5d30 val;
    RmEntry_141ad5d30* next;
};

struct OutFunctor_141ad5d30 {
    SmartPtr_141ad5d30* outVal;
};

struct RmTable_141ad5d30 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry_141ad5d30* sentinel;

    // Removes a matching key from the scatter table, extracts its ref-counted value, and frees the entry.
    // src: PC_PDB_2019 0x141ad5d30
    bool ConditionalRemoveAt(RmEntry_141ad5d30* entries, uint32_t hash, const uint32_t& key, OutFunctor_141ad5d30& out);
};

bool RmTable_141ad5d30::ConditionalRemoveAt(RmEntry_141ad5d30* entries, uint32_t hash, const uint32_t& key, OutFunctor_141ad5d30& out) {
    bool removed = false;
    if (entries) {
        RmEntry_141ad5d30* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            RmEntry_141ad5d30* prev = 0;
            do {
                if (cur->key == k) {
                    *out.outVal = cur->val;
                    RmEntry_141ad5d30* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        FUN_141ae2e80(cur);
                    } else {
                        FUN_141ae2e80(cur);
                        memcpy_s(cur, sizeof(RmEntry_141ad5d30), next, sizeof(RmEntry_141ad5d30));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5d30

// @f4 0x141ad5e80
namespace f4m_141ad5e80 {
struct RefObj_141ad5e80 {
    virtual ~RefObj_141ad5e80();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_141ad5e80 {
    RefObj_141ad5e80* ptr;

    __forceinline ~NiPtr_141ad5e80() {
        RefObj_141ad5e80* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

    __forceinline NiPtr_141ad5e80& operator=(const NiPtr_141ad5e80& o) {
        RefObj_141ad5e80* old = ptr;
        RefObj_141ad5e80* np = o.ptr;
        if (old != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old) {
                long c = _InterlockedDecrement(&old->refCount);
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
};

struct ScatterEntry_141ad5e80 {
    uint32_t key;
    NiPtr_141ad5e80 value;
    ScatterEntry_141ad5e80* next;

    __forceinline ~ScatterEntry_141ad5e80() {
        next = 0;
    }
};

struct ExtractFunctor_141ad5e80 {
    NiPtr_141ad5e80* outValue;
};

struct ScatterTable_141ad5e80 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ad5e80* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_141ad5e80* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_141ad5e80* pred);
};

// src: PC_PDB_2019 0x141ad5e80
bool ScatterTable_141ad5e80::ConditionalRemoveAt(ScatterEntry_141ad5e80* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_141ad5e80* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_141ad5e80* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_141ad5e80* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_141ad5e80* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_141ad5e80();
                    } else {
                        cur->~ScatterEntry_141ad5e80();
                        memcpy_s(cur, sizeof(ScatterEntry_141ad5e80), next, sizeof(ScatterEntry_141ad5e80));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5e80

// @f4 0x141ad5fd0
namespace f4m_141ad5fd0 {
struct ScatterTableEntry141ad5fd0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141ad5fd0* next;
};

struct ScatterTable141ad5fd0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ad5fd0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_141ad5fd0(ScatterTable141ad5fd0* table, ScatterTableEntry141ad5fd0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ad5fd0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ad5fd0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141ad5fd0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5fd0
