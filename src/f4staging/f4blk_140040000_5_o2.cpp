// src/f4staging/f4blk_140040000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>

// @f4 0x1400450a0
namespace f4m_1400450a0 {
bool FUN_1400450a0(void* a, void* b) {
    void** vt = *(void***)b;
    void* self = b;
    void* arg = *(void**)a;
    ((void(*)(void*, void*))vt[1])(self, arg);
    return true;
}
}   // namespace f4m_1400450a0

// @f4 0x1400450d0
namespace f4m_1400450d0 {
bool FUN_1400450d0(void* a, void* b) {
    void** vt = *(void***)b;
    void* self = b;
    void* arg = *(void**)a;
    ((void(*)(void*, void*))vt[2])(self, arg);
    return true;
}
}   // namespace f4m_1400450d0

// @f4 0x140045100
namespace f4m_140045100 {
bool FUN_140045100(void* a, void* b) {
    void** vt = *(void***)b;
    void* self = b;
    void* arg = *(void**)a;
    ((void(*)(void*, void*))vt[5])(self, arg);
    return true;
}
}   // namespace f4m_140045100

// @f4 0x140045130
namespace f4m_140045130 {
// A reference-counted object: the vtable slot 0 deletes it, the count is at +0x08.
// src: reasoned name
class RefObject {
public:
    virtual void Delete(uint32_t uiFlags);   // +0x00
    long m_iRefCount;                        // +0x08
};

// An owning pointer: the release happens on destruction.  src: reasoned name
class NiPointer {
public:
    NiPointer() throw() : m_pObject(NULL) {}

    ~NiPointer() throw()
    {
        if (m_pObject != NULL)
            m_pObject->Delete(1);
    }

    NiPointer& operator=(NiPointer& other) throw()
    {
        if (this != &other)
        {
            RefObject* pOld = m_pObject;
            RefObject* pNew = other.m_pObject;
            other.m_pObject = NULL;
            if (pNew != pOld)
            {
                if (pOld != NULL)
                    pOld->Delete(1);
                m_pObject = pNew;
            }
        }
        return *this;
    }

    RefObject* m_pObject;   // +0x00
};

// The source holder: the slot the pointer is taken from.  src: reasoned name
struct SourceHolder {
    NiPointer* m_pSlot0;   // +0x00
};

// The destination holder: the pointer slot at +0x08.  src: reasoned name
struct DestHolder {
    uint8_t m_pad00[0x08];
    NiPointer m_sp8;   // +0x08
};

// Moves the source pointer into the destination slot when it is still empty.
// src: reasoned name
bool FUN_140045130(SourceHolder* pSource, DestHolder* pDest)
{
    if (pDest->m_sp8.m_pObject == NULL)
    {
        NiPointer temp;
        temp.m_pObject = pSource->m_pSlot0->m_pObject;
        pSource->m_pSlot0->m_pObject = NULL;
        pDest->m_sp8 = temp;
        return false;
    }

    return true;
}
}   // namespace f4m_140045130

// @f4 0x1400451d0
namespace f4m_1400451d0 {
// src: PC_PDB_2019 0x1400451d0
// A node of the ExtraInitActions action list. Each node owns the next one.
class InitActionI
{
public:
    virtual ~InitActionI();

    std::unique_ptr<InitActionI> m_next;  // +0x08
};

// Stand-in for the closure the original source built as a lambda. It held a
// reference to the pointer that owns the action being looked for, and when it
// met the node owning that action it unlinked the action from the list.
class InitActionMatcher
{
public:
    bool FUN_1400451d0(InitActionI* arTest);

private:
    std::unique_ptr<InitActionI>* m_action;
};

bool InitActionMatcher::FUN_1400451d0(InitActionI* arTest)
{
    if (arTest->m_next.get() == m_action->get())
    {
        std::unique_ptr<InitActionI> unlinked = std::move((*m_action)->m_next);
        arTest->m_next = std::move(unlinked);
        return false;
    }

    return true;
}
}   // namespace f4m_1400451d0

// @f4 0x140045280
namespace f4m_140045280 {
struct B {
    void** vtbl;
};

struct A {
    void* p;
    void** out;
};

bool FUN_140045280(A* a, B* b)
{
    uint32_t v = ((uint32_t (*)(B*))b->vtbl[6])(b);
    if (v == *(uint32_t*)a->p)
        *a->out = b;
    return *a->out == nullptr;
}
}   // namespace f4m_140045280

// @f4 0x1400452e0
namespace f4m_1400452e0 {
struct I {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*);
};
struct Holder { void* ptr; };
extern void FUN_unused();

bool FUN_1400452e0(Holder* a, I* b)
{
    void* x = **(void***)a;
    b->vf3(x);
    return true;
}
}   // namespace f4m_1400452e0

// @f4 0x140045320
namespace f4m_140045320 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140045320(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140045320

// @f4 0x1400453a0
namespace f4m_1400453a0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400453a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400453a0

// @f4 0x140045430
namespace f4m_140045430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140045430(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140045430

// @f4 0x140045480
namespace f4m_140045480 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140045480(ManagedObject* const& object)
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
}   // namespace f4m_140045480

// @f4 0x140045500
namespace f4m_140045500 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140045500(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140045500

// @f4 0x140045520
namespace f4m_140045520 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140045520(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140045520

// @f4 0x1400455e0
namespace f4m_1400455e0 {
struct I {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual uint32_t f6();
    I* next;
};
struct H { void* keyholder; I** out; };

void FUN_1400455e0(I* self, H* arg)
{
    while (self) {
        uint32_t v = self->f6();
        uint32_t key = *(uint32_t*)arg->keyholder;
        if (v == key)
            *arg->out = self;
        if (*arg->out != nullptr)
            break;
        self = self->next;
    }
}
}   // namespace f4m_1400455e0

// @f4 0x1400456d0
namespace f4m_1400456d0 {
// Walks a singly linked chain of listeners starting at a_first and hands each one the payload a_event points to.

struct EventPayload
{
	void* data;  // 00
};

struct ChainedListener
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Notify(void* a_data);

	ChainedListener* next;  // 08
};

void FUN_1400456d0(ChainedListener* a_first, EventPayload** a_event)
{
	for (ChainedListener* listener = a_first; listener; listener = listener->next)
		listener->Notify((*a_event)->data);
}
}   // namespace f4m_1400456d0

// @f4 0x140045720
namespace f4m_140045720 {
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
bool FUN_140045720(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_140045720

// @f4 0x140045790
namespace f4m_140045790 {
struct MapEntry_140045790 {
    void* key;       
    void* value;     
    MapEntry_140045790* next;  
};

struct HashMapWithCallbacks_140045790 {
    uint8_t unk0000[0x198];  
    MapEntry_140045790* buckets;       
};

struct ExtendedMap_140045790 {
    uint32_t unk00;     
    uint32_t count;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint8_t unk18[0x180];  
    MapEntry_140045790* buckets;     
};

typedef void (*EntryCallback_140045790)(MapEntry_140045790* entry, void** value);

void FUN_140045790(ExtendedMap_140045790* map, EntryCallback_140045790 callback, bool freeBuckets)
{
    MapEntry_140045790* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_140045790

// @f4 0x140045a90
namespace f4m_140045a90 {
struct Entry_140045a90
{
    uint64_t key;                     // 0x00
    char value[0x8];                  // 0x08
    Entry_140045a90* next;            // 0x10: null when the slot is empty
};

struct Table_140045a90
{
    uint32_t pad000;
    uint32_t capacity;                // 0x04
    uint32_t free;                    // 0x08
    uint32_t grow;                    // 0x0C
    char pad010[0x198 - 0x10];
    Entry_140045a90* entries;         // 0x198
};

void FUN_140046000(Entry_140045a90* entry, void* value);

// Destroys every used entry and resets the table to empty.
void FUN_140045a90(Table_140045a90* table)
{
    Entry_140045a90* entry = table->entries;
    if (entry)
    {
        uint32_t count = table->capacity;
        while (count--)
        {
            if (entry->next)
            {
                FUN_140046000(entry, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        table->capacity = 0;
        table->free = 0;
        table->entries = 0;
    }
    else
    {
        table->capacity = 0;
        table->free = 0;
    }
    table->grow = 0;
}
}   // namespace f4m_140045a90

// @f4 0x140045b90
namespace f4m_140045b90 {
struct I { virtual void vf0(uint32_t); };
struct S { I* ptr; };

S* FUN_140045b90(S* self, S* other)
{
    if (self == other)
        goto done;
    I* p = other->ptr;
    other->ptr = nullptr;
    I* q = self->ptr;
    if (p != q) {
        if (q)
            q->vf0(1);
        self->ptr = p;
    }
done:
    return self;
}
}   // namespace f4m_140045b90

// @f4 0x140045be0
namespace f4m_140045be0 {
struct I { virtual void vf0(uint32_t); };
struct S { I* obj; };

S* FUN_140045be0(S* self)
{
    if (self->obj) {
        self->obj->vf0(1);
        self->obj = nullptr;
    }
    return self;
}
}   // namespace f4m_140045be0

// @f4 0x140045c60
namespace f4m_140045c60 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, IBSTCreator<InitActionI>*>: one slot of the hash table.
struct UintIBSTCreatorInitActionIEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorInitActionIEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorInitActionIEntry* FUN_140045c60(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIBSTCreatorInitActionIEntry* UintIBSTCreatorInitActionIEntry::FUN_140045c60(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140045c60

// @f4 0x140045cb0
namespace f4m_140045cb0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

inline void ReleaseMemory(void* object)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}
    BSExtraData* next;
    uint8_t type;
    uint32_t flags;
};

struct InitActionList
{
    virtual ~InitActionList() throw();
};

struct OwnedInitActions
{
    InitActionList* actions;

    void Reset()
    {
        if (actions)
        {
            delete actions;
            actions = 0;
        }
    }

    __forceinline ~OwnedInitActions() throw()
    {
        delete actions;
    }
};

class ExtraInitActions : public BSExtraData
{
public:
    __forceinline virtual ~ExtraInitActions() throw()
    {
        initialActions.Reset();
    }

    ExtraInitActions* FUN_140045cb0(uint32_t flags);

private:
    OwnedInitActions initialActions;
};

ExtraInitActions* ExtraInitActions::FUN_140045cb0(uint32_t flags)
{
    this->ExtraInitActions::~ExtraInitActions();
    if (flags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
}   // namespace f4m_140045cb0

// @f4 0x140045d70
namespace f4m_140045d70 {
class BSFixedString;
class FactoryManager_140045d70;

class FactoryCreator_140045d70
{
public:
    virtual ~FactoryCreator_140045d70();
    virtual void* Create();
};

FactoryManager_140045d70* FUN_140046020();
FactoryCreator_140045d70* FUN_140045f40(FactoryManager_140045d70* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140045d70(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140045d70* creator = FUN_140045f40(FUN_140046020(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140045d70

// @f4 0x140045de0
namespace f4m_140045de0 {
// One entry of the hash map: key, value, chain link.
struct Entry140045de0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140045de0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140045de0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140045de0* sentinel;   // 10 (end of chain)

    Entry140045de0* FUN_140045de0(Entry140045de0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140045de0* ScatterTable140045de0::FUN_140045de0(Entry140045de0* entries, uint32_t hash, const uint32_t& key)
{
    Entry140045de0* result = NULL;
    if (entries != NULL)
    {
        Entry140045de0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140045de0

// @f4 0x140045e40
namespace f4m_140045e40 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140045e40 { uint32_t key; void* value; Entry_140045e40* next; };

struct Table_140045e40 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140045e40* sentinel;
    uint8_t pad18[0x180];
    Entry_140045e40* entries;

    __forceinline Entry_140045e40* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_140045e40* result = 0;
        if (entries) {
            Entry_140045e40* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet_140045e40(Table_140045e40* table, const uint32_t& key, void*& value)
{
    Entry_140045e40* entry = table->find(key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_140045e40

// @f4 0x140045f40
namespace f4m_140045f40 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140045f40 { uint32_t key; void* value; Entry_140045f40* next; };

struct Table_140045f40 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140045f40* sentinel;
    uint8_t pad18[0x180];
    Entry_140045f40* entries;

    __forceinline Entry_140045f40* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_140045f40* result = 0;
        if (entries) {
            Entry_140045f40* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140045f40 {
    uint8_t pad0[0x8];
    Table_140045f40 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140045f40(Owner_140045f40* table, const uint32_t& key)
{
    void* value = 0;
    Entry_140045f40* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140045f40
