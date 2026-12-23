// src/f4staging/f4blk_140fb0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x140fb34c0
namespace f4m_140fb34c0 {
void FUN_141ac8110(void*);
uint8_t FUN_141ac81f0(void*);

uint32_t FUN_140fb34c0(void*, void* object)
{
    if (FUN_141ac81f0(object) != 0) {
        FUN_141ac8110(object);
    }
    return 1;
}
}   // namespace f4m_140fb34c0

// @f4 0x140fb34f0
namespace f4m_140fb34f0 {
void FUN_141ac8110(void*);
uint8_t FUN_141ac81f0(void*);

uint32_t FUN_140fb34f0(void* object)
{
    if (FUN_141ac81f0(object) != 0) {
        FUN_141ac8110(object);
    }
    return 1;
}
}   // namespace f4m_140fb34f0

// @f4 0x140fb3540
namespace f4m_140fb3540 {
bool FUN_141ac81f0(void* o);
bool FUN_141ac8150(void* o);

struct Closure_140fb3540
{
    char* flag;
    bool FUN_140fb3540(void* o);
};

bool Closure_140fb3540::FUN_140fb3540(void* o)
{
    if (FUN_141ac81f0(o) && !FUN_141ac8150(o))
        *flag = 0;
    return *flag != 0;
}
}   // namespace f4m_140fb3540

// @f4 0x140fb35a0
namespace f4m_140fb35a0 {
extern "C" uint64_t FUN_141ac8600(void* self);

extern "C" uint32_t FUN_140fb35a0(void** self, void* arg)
{
    uint64_t v = FUN_141ac8600(arg);
    uint64_t* p = static_cast<uint64_t*>(*self);
    if (v > *p) {
        uint64_t v2 = FUN_141ac8600(arg);
        *static_cast<uint64_t*>(*self) = v2;
    }
    return 1;
}
}   // namespace f4m_140fb35a0

// @f4 0x140fb35f0
namespace f4m_140fb35f0 {
struct ExplodedLimb
{
    uint64_t unk00, unk08;
    float sortValue;        // 0x10
};

// Sort comparison of the limbs hit by an explosion: smallest value first.
int FUN_140fb35f0(const ExplodedLimb& left, const ExplodedLimb& right)
{
    if (left.sortValue > right.sortValue)
        return 1;
    return right.sortValue > left.sortValue ? -1 : 0;
}
}   // namespace f4m_140fb35f0

// @f4 0x140fb3680
namespace f4m_140fb3680 {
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
bool FUN_140fb3680(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140fb3680

// @f4 0x140fb3700
namespace f4m_140fb3700 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fb3700(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fb3700

// @f4 0x140fb3780
namespace f4m_140fb3780 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fb3780(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fb3780

// @f4 0x140fb3810
namespace f4m_140fb3810 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fb3810 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fb3810 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fb3810* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140fb3810* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140fb3810(void* context, Entry140fb3810** item)
{
    EntryManager140fb3810* manager = DAT_1438ccfd0;
    Entry140fb3810* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fb3810

// @f4 0x140fb3860
namespace f4m_140fb3860 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fb3860(ManagedObject* const& object)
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
}   // namespace f4m_140fb3860

// @f4 0x140fb38e0
namespace f4m_140fb38e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140fb38e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fb38e0

// @f4 0x140fb3900
namespace f4m_140fb3900 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140fb3900(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fb3900

// @f4 0x140fb3950
namespace f4m_140fb3950 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fb3950 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fb3950 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fb3950* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140fb3950* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140fb3950(void* context, Entry140fb3950** item)
{
    EntryManager140fb3950* manager = DAT_1458cd0a0;
    Entry140fb3950* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fb3950

// @f4 0x140fb39a0
namespace f4m_140fb39a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fb39a0(ManagedObject* const& object)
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
}   // namespace f4m_140fb39a0

// @f4 0x140fb3a60
namespace f4m_140fb3a60 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140fb3a60(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140fb3a60

// @f4 0x140fb3aa0
namespace f4m_140fb3aa0 {
void FUN_1400115b0(void* apArg1);

int FUN_140fb3aa0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140fb3aa0

// @f4 0x140fb3ae0
namespace f4m_140fb3ae0 {
struct Form_140fb3ae0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140fb3ae0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140fb3ae0** form);

struct Functor_140fb3ae0
{
    const uint8_t* formType;
    Collector_140fb3ae0** collector;

    uint32_t operator()(Form_140fb3ae0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140fb3ae0(Functor_140fb3ae0* self, Form_140fb3ae0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140fb3ae0

// @f4 0x140fb3b10
namespace f4m_140fb3b10 {
// twin propagate: copied from matched 0x140ec9fb0 (byte-identical normalised body), references renamed positionally

// FUN_140fb3b10: appends a pair of a 32-bit value and a float to a BSTArray.
struct PointerHandle {
    PointerHandle() : value(0) {}
    PointerHandle(const PointerHandle& rhs) : value(rhs.value) {}
    PointerHandle& operator=(const PointerHandle& rhs)
    {
        value = rhs.value;
        return *this;
    }

    uint32_t value;
};

struct ArrayElement {
    ArrayElement(const PointerHandle& a_first, float a_second)
        : first(a_first)
        , second(a_second)
    {
    }

    PointerHandle first;
    float second;
};

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

static inline void ConstructElement(ArrayElement* element, PointerHandle a_first, float a_second)
{
    if (element) {
        element->first = a_first;
        element->second = a_second;
    }
}

uint32_t FUN_140fb3b10(ElementArray* array, const PointerHandle& value, float f)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(ArrayElement));
    if (index != 0xFFFFFFFF) {
        ConstructElement(static_cast<ArrayElement*>(array->allocator.data) + index, value, f);
    }
    return index;
}
}   // namespace f4m_140fb3b10

// @f4 0x140fb3ba0
namespace f4m_140fb3ba0 {
struct TreeNode;

struct ListNode
{
	uint8_t unk00[0x20];
	ListNode* next;
};

struct NodeContainer
{
	void* vtable;
	int32_t count;
	TreeNode* root;
	ListNode* pending;
};

void FUN_140fb3c00(NodeContainer* container, TreeNode** root, void* context, bool releaseNodes);
void FUN_141b138c0(NodeContainer* container, ListNode* node);

// Clears the tree, optionally releases the pending node list, then resets the count.
void FUN_140fb3ba0(NodeContainer* container, void* context, bool releaseNodes)
{
	FUN_140fb3c00(container, &container->root, context, releaseNodes);
	if (releaseNodes)
	{
		ListNode* node = container->pending;
		while (node)
		{
			ListNode* current = node;
			node = node->next;
			FUN_141b138c0(container, current);
		}
	}
	container->count = 0;
}
}   // namespace f4m_140fb3ba0

// @f4 0x140fb3c00
namespace f4m_140fb3c00 {
struct Node;

struct Pool {
  unsigned int field_0x00;
  unsigned int field_0x04;
  unsigned int field_0x08;
  unsigned int used_bytes_0x0c;
  unsigned __int64 field_0x10;
  Node* free_head_0x18;
};

struct Node {
  unsigned __int64 field_0x00;
  unsigned __int64 field_0x08;
  unsigned __int64 field_0x10;
  unsigned __int64 field_0x18;
  Node* children_0x20[9];
  unsigned int count_0x68;
};

void FUN_141b138c0(Pool* pool, Node* node);

// Releases the node held in *slot together with its children.
int FUN_140fb3c00(Pool* pool, Node** slot, void* context, bool release) {
  Node* node = *slot;
  if (node != nullptr) {
    unsigned int count = node->count_0x68;
    if (count != 0) {
      Node** cursor = node->children_0x20;
      do {
        FUN_140fb3c00(pool, cursor, context, release);
        ++cursor;
      } while (--count != 0);
      FUN_140fb3c00(pool, cursor, context, release);
    }
    if (release) {
      FUN_141b138c0(pool, node);
      pool->used_bytes_0x0c -= 8;
      *slot = nullptr;
      return 0;
    }
    node->children_0x20[0] = pool->free_head_0x18;
    node->count_0x68 = 0;
    pool->free_head_0x18 = node;
    *slot = nullptr;
    return 0;
  }
  *slot = nullptr;
  return 0;
}
}   // namespace f4m_140fb3c00

// @f4 0x140fb3d90
namespace f4m_140fb3d90 {
class TESObjectREFR;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : iBits(arRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arRhs) : Handle(arRhs) {}
};

namespace Explosion
{
    struct Manager
    {
        struct TransientRefData
        {
            BSPointerHandle<TESObjectREFR> hRef;  // 00
            float fTime;                          // 04

            TransientRefData(const BSPointerHandle<TESObjectREFR>& ahRef, float afTime) : hRef(ahRef), fTime(afTime) {}
        };
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() { return static_cast<T*>(Allocator::data); }

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1)
    {
        T* pItem = GetData() + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i, ++pItem)
            new (pItem) T(aP0, aP1);
    }
};

// src: PC_PDB_2019 0x140fb3d90
template void BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR>, float>(
    unsigned int aiStartIndex, unsigned int aiCount, BSPointerHandle<TESObjectREFR> aP0, float aP1);
}   // namespace f4m_140fb3d90

// @f4 0x140fb3e50
namespace f4m_140fb3e50 {
struct Entry { uint8_t unknown0[8]; void* f8; uint8_t unknown10[8]; };
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
struct Key { void* f0; void* f8; };
// Finds the first entry at or after start whose key matches, returning its index or -1.
int FUN_140fb3e50(Arr* arr, Key* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        Entry* e = (Entry*)((char*)arr->data + (size_t)i * 24);
        if (e->f8 == key->f8)
            result = i;
    }
    return result;
}
}   // namespace f4m_140fb3e50

// @f4 0x140fb3ea0
namespace f4m_140fb3ea0 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class Explosion : public TESObjectREFR {};
template<unsigned IndexBits, unsigned AgeBits>
struct BSUntypedPointerHandle {
    unsigned value;
};
template<class T, class Handle>
struct BSPointerHandle : Handle {
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<Explosion, BSUntypedPointerHandle<21,5> > ExplosionHandle;
extern ExplosionHandle DAT_1438cce04;
extern ExplosionHandle FUN_140fb5cb0(Explosion* apPtr);

template<class T, class A> struct BSTArray : A, BSTArrayBase {};
static inline ExplosionHandle GetHandle(Explosion* ptr) {
    if (!(ptr->m_uiRefCount & 0x3ff))
        return DAT_1438cce04;
    return FUN_140fb5cb0(ptr);
}
template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(T handle, U ptr) const {
        return (ptr && GetHandle(ptr).value == handle.value) ||
               (!ptr && handle.value == DAT_1438cce04.value);
    }
};
template<class T, class F, class A, class U>
unsigned Find(const BSTArray<T,A>&, const U&, unsigned, const F&);
typedef ArrayEqualFunctor<ExplosionHandle, Explosion*> ExplosionEqual;
template<>
// src: PC_PDB_2019 0x140fb3ea0
unsigned Find<ExplosionHandle, ExplosionEqual, BSTArrayHeapAllocator, Explosion*>(
    const BSTArray<ExplosionHandle,BSTArrayHeapAllocator>& arArray, Explosion* const& arValue,
    unsigned aiStartIndex, const ExplosionEqual& arFunctor)
{
    unsigned found = -1;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == -1; ++i)
        if (arFunctor(static_cast<const ExplosionHandle*>(arArray.data)[i], arValue))
            found = i;
    return found;
}
}   // namespace f4m_140fb3ea0

// @f4 0x140fb3f60
namespace f4m_140fb3f60 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4FromIndex_140fb3f60(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140fb3f60

// @f4 0x140fb3fc0
namespace f4m_140fb3fc0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        const T* elements = static_cast<const T*>(this->data);
        return *(index + elements);
    }
};

class TESQuest;
class BGSRefAlias;
class TESPackage;

// src: PC_PDB_2019 BGSRefAliasInstanceData
struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<TESPackage*, BSTArrayHeapAllocator>* pInstancedPackagesA;
};

typedef int CompareAliasInstanceData(const BGSRefAliasInstanceData&, const BGSRefAliasInstanceData&);

// src: PC_PDB_2019 0x140fb3fc0
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted_140fb3fc0(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted_140fb3fc0<BGSRefAliasInstanceData, CompareAliasInstanceData,
    BSTArrayHeapAllocator, BGSRefAliasInstanceData>(
    const BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>& arArray,
    const BGSRefAliasInstanceData& arValue, CompareAliasInstanceData& arFunctor) {
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            unsigned int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_140fb3fc0
