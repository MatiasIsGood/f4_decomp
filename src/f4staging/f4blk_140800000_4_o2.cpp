// src/f4staging/f4blk_140800000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140804140
namespace f4m_140804140 {
class TrackedElement;

bool FUN_14161c4c0(TrackedElement* element, void* first, void* second);  // the test run on the element

// src: reasoned name. The test's arguments and where its answer goes.
struct KindTestArguments {
    bool* answer;   // 00
    void* first;    // 08
    void* second;   // 10
};

// src: reasoned name (one instance of a visitor template). Runs the test on the element with the stored
// arguments, stores the answer and stops (returns 0).
uint32_t FUN_140804140(KindTestArguments* arguments, TrackedElement* element)
{
    *arguments->answer = FUN_14161c4c0(element, arguments->first, arguments->second);
    return 0;
}
}   // namespace f4m_140804140

// @f4 0x140804170
namespace f4m_140804170 {
struct Actor;
void FUN_14034e150(Actor* actor);

template <class T>
struct Array {
    struct It {
        __forceinline It() : position(0) {}
        __forceinline bool operator!=(const It& other) const {
            return position != other.position;
        }
        __forceinline It& operator++() {
            ++position;
            return *this;
        }
        __forceinline T& operator*() const {
            return *position;
        }
        T* position;
    };
    __forceinline It begin() const {
        It it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline It end() const {
        It it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }

    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

struct ProcessLists {
    uint8_t unk000[0x470];
    Array<Actor*> actors;
};

extern ProcessLists* DAT_1458cf080;

// Updates every actor in the list.
void FUN_140804170() {
    Array<Actor*>& actors = DAT_1458cf080->actors;
    for (Array<Actor*>::It it = actors.begin(), last = actors.end(); it != last; ++it) {
        Actor* actor = *it;
        if (actor) {
            FUN_14034e150(actor);
        }
    }
}
}   // namespace f4m_140804170

// @f4 0x1408041d0
namespace f4m_1408041d0 {
void FUN_14034e150(void*, void*);

int FUN_1408041d0(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14034e150(apArg2, apArg2);
    }
    return 1;
}
}   // namespace f4m_1408041d0

// @f4 0x140804200
namespace f4m_140804200 {
void FUN_14034e150(void*);

int FUN_140804200(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_14034e150(apArg1);
    }
    return 1;
}
}   // namespace f4m_140804200

// @f4 0x140804240
namespace f4m_140804240 {
struct Object_140804240;
struct Object2_140804240;

struct Object_140804240
{
    Object2_140804240* m0; // +0x0
};

struct Object2_140804240
{
    unsigned char m0; // +0x0
};

extern void* DAT_1458d0770;
extern void* DAT_145a58570;
unsigned char FUN_14160ed40(void*, void*);
unsigned char FUN_14160ee10(void*, void*, void*);

int FUN_140804240(Object_140804240* apArg1, void* apArg2)
{
    if ((FUN_14160ed40(DAT_1458d0770, apArg2)) == 0)
    {
        int value;
        if ((FUN_14160ee10(DAT_1458d0770, apArg2, DAT_145a58570)) == 0 && apArg1->m0->m0 == 0)
        {
            value = 0;
        }
        else
        {
            value = 1;
        }
        apArg1->m0->m0 = value;
    }
    return 1;
}
}   // namespace f4m_140804240

// @f4 0x1408042c0
namespace f4m_1408042c0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408042c0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408042c0

// @f4 0x140804340
namespace f4m_140804340 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140804340(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140804340

// @f4 0x1408043d0
namespace f4m_1408043d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408043d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1408043d0

// @f4 0x140804420
namespace f4m_140804420 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140804420(ManagedObject* const& object)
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
}   // namespace f4m_140804420

// @f4 0x1408044a0
namespace f4m_1408044a0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1408044a0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1408044a0

// @f4 0x1408044c0
namespace f4m_1408044c0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1408044c0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1408044c0

// @f4 0x1408044f0
namespace f4m_1408044f0 {
class ClipGeneratorData;
class BoundAnimationData;

struct UtilsClipData_1408044f0
{
    UtilsClipData_1408044f0(const ClipGeneratorData* clip, const BoundAnimationData* anim)
        : clipData(clip), animData(anim), weight(1.0f), speed(1.0f), offset(0.0f) {}

    const ClipGeneratorData* clipData;      // 0x00
    const BoundAnimationData* animData;     // 0x08
    float weight;                           // 0x10
    float speed;                            // 0x14
    float offset;                           // 0x18
    uint32_t pad1c;
};

class BSScrapArrayAllocator
{
public:
    void* heap;                             // 0x00
    UtilsClipData_1408044f0* data;          // 0x08
    uint32_t capacity;                      // 0x10
};

class ScrapArray_1408044f0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;                      // 0x18
};

uint32_t FUN_1408044f0(ScrapArray_1408044f0* array, const ClipGeneratorData* clip, const BoundAnimationData* anim)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(UtilsClipData_1408044f0));
    if (index != 0xffffffff)
        new (array->data + index) UtilsClipData_1408044f0(clip, anim);
    return index;
}
}   // namespace f4m_1408044f0

// @f4 0x140804570
namespace f4m_140804570 {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	float f10;
	float f14;
	float f18;
	char pad1c[0x4];
};



unsigned int FUN_140804570(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, float afArg3, float afArg4, float afArg5)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm28(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm28, v0, 0x20);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f10 = afArg3;
	v1->u0 = auiArg1;
	v1->u8 = auiArg2;
	v1->f14 = afArg4;
	v1->f18 = afArg5;
	}
	}
	return r0;
}
}   // namespace f4m_140804570

// @f4 0x140804610
namespace f4m_140804610 {
struct Node140804610 {
    uint8_t unk00[0x30];
    Node140804610* next;
};

struct Pool140804610 {
    void* allocator;
    uint32_t count;
    uint8_t unk0C[0x4];
    uint8_t table[0x8];
    Node140804610* head;
};

void FUN_140804670(Pool140804610* pool, void* table, void* key, bool freeNodes);
void FUN_141b138c0(Pool140804610* pool, Node140804610* node);

// Clears the pool; with freeNodes set, every node in its list is released too.
void FUN_140804610(Pool140804610* pool, void* key, bool freeNodes)
{
    FUN_140804670(pool, pool->table, key, freeNodes);
    if (freeNodes) {
        Node140804610* node = pool->head;
        while (node) {
            Node140804610* current = node;
            node = node->next;
            FUN_141b138c0(pool, current);
        }
    }
    pool->count = 0;
}
}   // namespace f4m_140804610

// @f4 0x140804670
namespace f4m_140804670 {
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
void FUN_140804670(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                FUN_140804670(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            FUN_140804670(owner, child, context, release);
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
}   // namespace f4m_140804670

// @f4 0x140804750
namespace f4m_140804750 {
void FUN_141b41d70(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void FUN_140804750(ElementArray* object, uint32_t index, uint32_t count, void* argument)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            FUN_141b41d70(current, argument);
        ++current;
    }
}
}   // namespace f4m_140804750

// @f4 0x140804850
namespace f4m_140804850 {
// src: reasoned name. One 0x20-byte entry of the walked array.
struct WalkedEntry20 {
    char bytes[0x20];
};

// src: reasoned name. The visitor each entry is handed to; it returns 1 to go on.
class EntryWalker20 {
public:
    uint32_t FUN_140803cc0(WalkedEntry20* entry);
};

// src: reasoned name. A scrap-allocator array of 0x20-byte entries (block at +8, count at +0x18).
struct WalkedEntryArray20 {
    void* heap;              // 00
    WalkedEntry20* entries;  // 08
    uint32_t capacity;       // 10
    uint32_t pad14;          // 14
    uint32_t count;          // 18
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each entry to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t FUN_140804850(WalkedEntryArray20* array, EntryWalker20* walker)
{
    WalkedEntry20* end = 0;
    WalkedEntry20* it = 0;
    if (array->count) {
        it = array->entries;
        end = it + array->count;
    }
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->FUN_140803cc0(it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140804850

// @f4 0x1408048c0
namespace f4m_1408048c0 {
extern "C" {
    void FUN_140804bd0(void* param_rcx, void* param_rdx);
}

void FUN_1408048c0(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        FUN_140804bd0(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace f4m_1408048c0

// @f4 0x140804900
namespace f4m_140804900 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_145b02e50;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void** FUN_1416269a0(void* element);
int FUN_140805d10(void* visitor, void* element);

struct ContextSave_FUN_140804900
{
    explicit ContextSave_FUN_140804900(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct LockGuard_FUN_140804900
{
    explicit LockGuard_FUN_140804900(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140804900
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void FUN_140804900(Owner_FUN_140804900* owner, void** visitor)
{
    ContextSave_FUN_140804900 save(0x73);
    LockGuard_FUN_140804900 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50)
            result = FUN_140805d10(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140804900

// @f4 0x140804a20
namespace f4m_140804a20 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_145b02e50;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void** FUN_1416269a0(void* element);
int FUN_140805e10(void* visitor, void* element);

struct ContextSave_FUN_140804a20
{
    explicit ContextSave_FUN_140804a20(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct LockGuard_FUN_140804a20
{
    explicit LockGuard_FUN_140804a20(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140804a20
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void FUN_140804a20(Owner_FUN_140804a20* owner, void** visitor)
{
    ContextSave_FUN_140804a20 save(0x73);
    LockGuard_FUN_140804a20 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50)
            result = FUN_140805e10(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140804a20

// @f4 0x140804b40
namespace f4m_140804b40 {
class TESForm;

void FUN_14034e150(TESForm* form);

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

class TESDataHandler {
public:
    void FUN_140804b40(int32_t formType);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

void TESDataHandler::FUN_140804b40(int32_t formType)
{
    BSTFormArray& forms = formArrays[formType];
    for (TESForm* form : forms) {
        if (form) {
            FUN_14034e150(form);
        }
    }
}
}   // namespace f4m_140804b40

// @f4 0x140804bd0
namespace f4m_140804bd0 {
struct FormKey
{
    uint64_t value;
};

struct Database;
struct Filter;

// Node of an order-7 search tree: up to six keys and seven children.
struct TreeNode
{
    FormKey keys[6];
    TreeNode* children[7];  // 0x30
    uint32_t count;         // 0x68
};

// Shared state of a visit: the flag that is raised when any key matches.
struct MatchState
{
    bool* matched;
};

// What the tree walk applies to every key.
struct KeyVisitor
{
    MatchState* state;
};

extern Database* DAT_1458d0770;
extern Filter* DAT_145a58570;

bool FUN_14160ed40(Database* database, FormKey* key);
bool FUN_14160ee10(Database* database, FormKey* key, Filter* filter);

// Walks the subtree in key order; each key that the database does not skip raises the flag when it passes the filter.
// Returns 1 to continue, or the first other value a subtree returned.
int FUN_140804bd0(TreeNode* node, KeyVisitor* visitor)
{
    uint32_t count = node->count;
    if (count)
    {
        TreeNode** child = node->children;
        FormKey* key = node->keys;
        do
        {
            if (*child)
            {
                int result = FUN_140804bd0(*child, visitor);
                if (result != 1)
                    return result;
            }
            MatchState* state = visitor->state;
            if (!FUN_14160ed40(DAT_1458d0770, key))
                *state->matched = FUN_14160ee10(DAT_1458d0770, key, DAT_145a58570) || *state->matched;
            ++child;
            ++key;
        } while (--count);
        int result = 1;
        if (*child)
            result = FUN_140804bd0(*child, visitor);
        return result;
    }
    return 1;
}
}   // namespace f4m_140804bd0

// @f4 0x140804cb0
namespace f4m_140804cb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void FUN_140005f30(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void FUN_140804cb0(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        FUN_140005f30(sink->target, node, index);
    }
}
}   // namespace f4m_140804cb0
