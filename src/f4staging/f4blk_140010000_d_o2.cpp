// src/f4staging/f4blk_140010000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14001d1d0
namespace f4m_14001d1d0 {
// BSTArray<uint32_t> (public modding-community layout): heap allocator, then the element count.
struct IdArray
{
    struct Allocator
    {
        uint32_t* data;
        uint32_t capacity;
    };

    Allocator allocator;
    uint32_t size;
};

// Index of the first element equal to value at or after start, or -1.
int FUN_14001d1d0(const IdArray* array, const uint32_t* value, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i)
    {
        if (array->allocator.data[i] == *value)
            index = i;
    }
    return index;
}
}   // namespace f4m_14001d1d0

// @f4 0x14001d260
namespace f4m_14001d260 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_14001d260(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_14001d260

// @f4 0x14001d2d0
namespace f4m_14001d2d0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_14001d2d0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_14001d2d0

// @f4 0x14001d340
namespace f4m_14001d340 {
struct Result {
    char pad[0x10];
    uint32_t val;
};
extern Result* FUN_1406c09e0(void*, uint32_t, void*, uint32_t);

struct Self { char pad[8]; char a; };
struct Obj { char pad[0x10]; char b; };

uint32_t FUN_14001d340(Self* self, void** pp, uint32_t arg3, uint32_t def)
{
    Obj* obj = (Obj*)*pp;
    void* x = *(void**)((char*)obj + 0x10);
    Result* r = FUN_1406c09e0((char*)self + 8, arg3, x, def);
    if (r)
        return r->val;
    return def;
}
}   // namespace f4m_14001d340

// @f4 0x14001d870
namespace f4m_14001d870 {
struct Chunk {
    char pad[0x40];
    Chunk* next;
    char pad2[0x20];
    uint32_t zero;
};
struct S {
    uint32_t a;
    uint32_t count;
    Chunk* cur;
    Chunk* free;
};
extern Chunk* FUN_141b13790(void*, uint32_t);
extern void FUN_14001d750(S*, Chunk**, void*, void*, void*, bool);

void FUN_14001d870(S* self, void* a, void* b, void* c, bool d)
{
    if (self->cur == nullptr) {
        Chunk* chunk;
        if (self->free) {
            chunk = self->free;
            self->free = chunk->next;
        } else {
            chunk = FUN_141b13790(self, 0x80);
            self->count += 4;
        }
        chunk->zero = 0;
        self->cur = chunk;
        chunk->next = nullptr;
    }
    FUN_14001d750(self, &self->cur, a, b, c, d);
}
}   // namespace f4m_14001d870

// @f4 0x14001d910
namespace f4m_14001d910 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14001d910(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14001d910

// @f4 0x14001d970
namespace f4m_14001d970 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14001d970(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14001d970

// @f4 0x14001d9d0
namespace f4m_14001d9d0 {
struct SearchArray
{
    uint32_t* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool FUN_14001d9d0(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_14001d9d0

// @f4 0x14001da30
namespace f4m_14001da30 {
struct Arr {
    int* data;
    char pad[8];
    uint32_t size;
};

bool FUN_14001da30(Arr* self, int* value)
{
    int n = (int)self->size;
    int found = -1;
    uint32_t i = 0;
    uint64_t idx = 0;
    if (n == 0)
        goto done;
    do {
        if (found != -1)
            break;
        if (self->data[idx] == *value)
            found = (int)i;
        ++i;
        ++idx;
    } while (i < (uint32_t)n);
done:
    return found != -1;
}
}   // namespace f4m_14001da30

// @f4 0x14001da90
namespace f4m_14001da90 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class SettingRef_14001da90;

class SettingTester_14001da90
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual bool Test(SettingRef_14001da90* apSetting);
};

struct SettingEntry_14001da90
{
    uint64_t key;
    SettingRef_14001da90* value;
};

struct SettingLambda_14001da90
{
    bool* pResult;
    SettingTester_14001da90* pTester;
};

struct SettingNode_14001da90
{
    SettingEntry_14001da90 entries[4];
    SettingNode_14001da90* children[5];
    uint32_t count;
};

// src: PC_PDB_2019 0x14001da90
BSContainer::ForEachResult FUN_14001da90(const SettingNode_14001da90* apNode, const SettingLambda_14001da90& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0)
    {
        SettingNode_14001da90* const* child = apNode->children;
        const SettingEntry_14001da90* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = FUN_14001da90(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            if (entry->value)
                *arFunctor.pResult &= arFunctor.pTester->Test(entry->value);
            ++entry;
            ++child;
        } while (--count);
        return *child ? FUN_14001da90(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14001da90

// @f4 0x14001db40
namespace f4m_14001db40 {
// Decides whether a key passes.
class KeyChecker {
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual bool Check(void* key);
};

// Visits keys and keeps whether all of them passed the checker.
struct AllKeysPass {
    uint32_t operator()(void* key) const
    {
        *result &= checker->Check(key);
        return 1;
    }

    bool* result;
    KeyChecker* checker;
};

// A key with its value.
struct TreeEntry {
    void* key;
    void* value;
};

// A node of a search tree: up to three entries with a child before, between and after them.
struct TreeNode {
    uint32_t FUN_14001db40(AllKeysPass& visitor);

    uint64_t unk00;
    TreeEntry entries[3];
    uint64_t unk38;
    TreeNode* children[4];
    uint64_t unk60;
    uint32_t count;
};

// Visits every key of the subtree in order.  Returns 1 when the walk ran to the end, else the value that stopped it.
uint32_t TreeNode::FUN_14001db40(AllKeysPass& visitor)
{
    uint32_t remaining = count;
    if (remaining != 0) {
        TreeNode** child = children;
        TreeEntry* entry = entries;
        do {
            if (*child) {
                uint32_t result = (*child)->FUN_14001db40(visitor);
                if (result != 1) {
                    return result;
                }
            }
            if (entry->key) {
                visitor(entry->key);
            }
            ++entry;
            ++child;
        } while (--remaining != 0);
        return *child ? (*child)->FUN_14001db40(visitor) : 1;
    }
    return 1;
}
}   // namespace f4m_14001db40

// @f4 0x14001dbf0
namespace f4m_14001dbf0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(void*, void*);
extern void FUN_141b0f2e0(void*, void*, int);

struct Elem {
    char pad[8];
    void* obj;
    void* ptr;
};
struct Self {
    uint32_t a;
    uint32_t count;
    uint32_t f8;
    uint32_t fc;
    char pad[0x10];
    Elem* list;
};

static void log_release(void* p)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, 0);
}

void FUN_14001dbf0(Self* self, void* unused, bool releaseList)
{
    Elem* e = self->list;
    if (e) {
        uint32_t n = self->count;
        if (n) {
            do {
                --n;
                if (e->ptr) {
                    log_release(e->obj);
                    e->ptr = nullptr;
                }
                ++e;
            } while (n);
        }
        if (releaseList) {
            log_release(self->list);
            self->count = 0;
            self->list = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t v = self->count;
    self->f8 = v;
    self->fc = v;
}
}   // namespace f4m_14001dbf0

// @f4 0x14001de00
namespace f4m_14001de00 {
extern bool FUN_140d06bc0(void*, uint32_t*);
extern void* FUN_140152c90(uint32_t);
extern char DAT_1436cc750;
extern char DAT_1436cb140;

bool FUN_14001de00(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = FUN_140d06bc0(self, &x);
    void* p = FUN_140152c90(x);
    void* casted = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436cc750, 0);
    *out = casted;
    return ok;
}
}   // namespace f4m_14001de00

// @f4 0x14001de60
namespace f4m_14001de60 {
extern bool FUN_140d06bc0(void*, uint32_t*);
extern void* FUN_140152c90(uint32_t);
extern void FUN_1400229c0(uint32_t*, void*);
extern char DAT_1436cc750;
extern char DAT_1436cb140;
extern uint32_t DAT_1438cce04;

struct A {
    char pad[0x28];
    uint32_t flags;
};

bool FUN_14001de60(void* self, uint32_t* out)
{
    uint32_t x = 0;
    bool ok = FUN_140d06bc0(self, &x);
    void* p = FUN_140152c90(x);
    A* actor = (A*)__RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436cc750, 0);
    uint32_t result;
    if (actor && (actor->flags & 0x3ff) == 0) {
        result = DAT_1438cce04;
    } else {
        uint32_t tmp;
        FUN_1400229c0(&tmp, actor);
        result = tmp;
    }
    *out = result;
    return ok;
}
}   // namespace f4m_14001de60

// @f4 0x14001df00
namespace f4m_14001df00 {
struct SortEntry;
struct SortOrder;

struct EntryArray
{
    SortEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;

    void FUN_14001df00(const SortOrder& order);
};

uint32_t FUN_14001c000(EntryArray* array, const SortOrder& order, uint32_t first, uint32_t last);
void FUN_14001c170(EntryArray* array, const SortOrder& order, uint32_t first, uint32_t last);

void EntryArray::FUN_14001df00(const SortOrder& order)
{
    if (size <= 1)
        return;

    const uint32_t last = size - 1;
    if (last == 0)
        return;

    const uint32_t pivot = FUN_14001c000(this, order, 0, last);
    if (pivot != 0)
        FUN_14001c170(this, order, 0, pivot - 1);
    if (pivot < size - 1)
        FUN_14001c170(this, order, pivot + 1, last);
}
}   // namespace f4m_14001df00

// @f4 0x14001dfa0
namespace f4m_14001dfa0 {
void FUN_14248b130(void* object, void* source);

bool FUN_14001dfa0(void* first, void* second)
{
    FUN_14248b130(second, first);
    return true;
}
}   // namespace f4m_14001dfa0

// @f4 0x14001dfc0
namespace f4m_14001dfc0 {
extern "C" bool FUN_14001e040(void* self, void* node, uint32_t* changed,
                             void* key, void* context);

// src: target disassembly
bool RemoveEntry(void* self, void** link, void* key, void* context)
{
    void* node = *link;
    uint32_t changed = 0;
    bool removed = FUN_14001e040(self, node, &changed, key, context);

    if (changed != 0) {
        uint8_t* nodeBytes = static_cast<uint8_t*>(node);
        uint32_t& count = *reinterpret_cast<uint32_t*>(nodeBytes + 0x68);
        if (count == 0) {
            void*& next = *reinterpret_cast<void**>(nodeBytes + 0x40);
            if (next) {
                *link = next;
                void*& freeHead =
                    *reinterpret_cast<void**>(static_cast<uint8_t*>(self) + 0x10);
                next = freeHead;
                count = 0;
                freeHead = node;
            }
        }
    }

    *static_cast<uint32_t*>(self) -= removed;
    return removed;
}
}   // namespace f4m_14001dfc0
