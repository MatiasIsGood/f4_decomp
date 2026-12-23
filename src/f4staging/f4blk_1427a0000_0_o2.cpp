// src/f4staging/f4blk_1427a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x1427a04a0
namespace f4m_1427a04a0 {
// A string from the global string pool: one pointer to its pool entry.
class BSFixedString {
public:
    const char* QString() const;

    void* pData;
};

// The engine's dynamic array: the allocator's block at +0, the element count at +0x10.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }
};

// Exchanges two 8-byte elements bit for bit, without copying them as objects.
template <class T>
inline void ArraySwap(T& arA, T& arB) {
    static_assert(sizeof(T) == sizeof(uint64_t), "ArraySwap exchanges 8-byte elements");
    uint64_t* pA = reinterpret_cast<uint64_t*>(&arA);
    uint64_t* pB = reinterpret_cast<uint64_t*>(&arB);
    uint64_t temp = *pA;
    *pA = *pB;
    *pB = temp;
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex,
                                     unsigned int aiHighIndex);

// BSScriptObjectTypeInfo sorts names case-insensitively.
static auto CompareNames = [](const BSFixedString& arA, const BSFixedString& arB) {
    return _stricmp(arA.QString(), arB.QString());
};

// src: PC_PDB_2019 0x1427a04a0
template <>
unsigned int ArrayPartitionRecursive<BSFixedString, decltype(CompareNames), BSScrapArrayAllocator>(
    BSTArray<BSFixedString, BSScrapArrayAllocator>& arArray, const decltype(CompareNames)& arFunctor,
    unsigned int aiLowIndex, unsigned int aiHighIndex) {
    const BSFixedString& pivot = arArray[aiLowIndex];
    unsigned int low = aiLowIndex;
    unsigned int high = aiHighIndex;
    while (low < high) {
        while (low < high && arFunctor(arArray[high], pivot) > 0) {
            --high;
        }
        while (low < high && arFunctor(arArray[low], pivot) <= 0) {
            ++low;
        }
        if (low < high) {
            ArraySwap(arArray[low], arArray[high]);
        }
    }
    ArraySwap(arArray[aiLowIndex], arArray[high]);
    return high;
}
}   // namespace f4m_1427a04a0

// @f4 0x1427a05a0
namespace f4m_1427a05a0 {
struct CaseInsensitiveStringArray {
    const void* unknown00;
    const void* strings;
    uint32_t unknown10;
    uint32_t unknown14;
    uint32_t size;
};

uint32_t FUN_1427a04a0(CaseInsensitiveStringArray* strings, void* sortContext,
                      uint32_t first, uint32_t last);

// src: reasoned name from the partition and its case-insensitive string comparison.
void QuickSortCaseInsensitiveStrings(CaseInsensitiveStringArray* strings, void* sortContext,
                                     uint32_t first, uint32_t last)
{
    while (first < last) {
        uint32_t pivot = FUN_1427a04a0(strings, sortContext, first, last);
        if (pivot != 0) {
            QuickSortCaseInsensitiveStrings(strings, sortContext, first, pivot - 1);
        }
        if (pivot >= strings->size - 1) {
            break;
        }
        first = pivot + 1;
    }
}
}   // namespace f4m_1427a05a0

// @f4 0x1427a06f0
namespace f4m_1427a06f0 {
// Private stand-ins for the engine types the shared headers do not carry yet.
// The owning object holds a name table at offset 0x08.

class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// One 24-byte entry of the table.
struct NameEntry {
    BSFixedString name;   // 0x00
    uint32_t      unk08;  // 0x08
    uint32_t      unk0c;  // 0x0c
    void*         ptr10;  // 0x10
};

struct NameTable {
    uint32_t   unk08;    // 0x08
    uint32_t   count;    // 0x0c
    uint32_t   unk10;    // 0x10
    uint32_t   unk14;    // 0x14
    void*      unk18;    // 0x18
    void*      heap;     // 0x20
    NameEntry* entries;  // 0x28
};

struct NameOwner {
    uint64_t  unk00;  // 0x00
    NameTable table;  // 0x08
};

void FUN_142793690(NameEntry* entry, void* value);
void FUN_141b14580(void* heap, void* memory);
void FUN_1427a0d00(NameTable* table, NameOwner** owner);

// src: FUN_1427a06f0
void FUN_1427a06f0(NameOwner* self, NameOwner* other)
{
    if (self == other)
        return;

    NameEntry* entry = other->table.entries;
    if (entry != 0) {
        uint32_t count = other->table.count;
        while (count > 0) {
            --count;
            if (entry->ptr10 != 0) {
                FUN_142793690(entry, &entry->unk08);
                entry->ptr10 = 0;
                entry->name.~BSFixedString();
            }
            ++entry;
        }
        FUN_141b14580(other->table.heap, other->table.entries);
        other->table.count = 0;
        other->table.entries = 0;
    } else {
        other->table.count = 0;
    }

    other->table.unk10 = 0;
    other->table.unk14 = 0;
    NameOwner* source = other;
    FUN_1427a0d00(&self->table, &source);
}
}   // namespace f4m_1427a06f0

// @f4 0x1427a07a0
namespace f4m_1427a07a0 {
// Installs the stored callback of a script functor.  src: RTTI (the target's
// vtable is std::_Func_impl<_Callable_obj<lambda_193429bc9a476f2b0613b82566cacb70>,
// BSTThreadScrapSTLAllocator<void>, BSFixedString, ...>).

extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_1430834f8[];
void FUN_141b0f450(void* manager, uint32_t* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, unsigned int bytes, unsigned int align);
}

// The per-thread scrap allocator for the stored callable.  src: RTTI
struct ScrapAllocator {
    ScrapAllocator() {}
    ~ScrapAllocator() {}
};

// The two words captured by the lambda.
struct CapturedState {
    void* first;
    void* second;
};

// One allocated _Func_impl: vptr, the captured lambda and the empty allocator.
struct StoredCallback {
    StoredCallback(const CapturedState& value, const ScrapAllocator& alloc)
        : vtable(DAT_1430834f8), captured(value), allocator(alloc)
    {
    }
    void* vtable;
    CapturedState captured;
    ScrapAllocator allocator;
};

// The owning functor; the installed callback lives at offset 0x18.
struct ScriptFunctor {
    void* eventSource;
    void* argumentList;
    void* resultSlot;
    StoredCallback* callback;
};

// src: RTTI (lambda_193429bc9a476f2b0613b82566cacb70)
ScriptFunctor* BindScriptCallback(ScriptFunctor* self, const CapturedState* captured)
{
    __declspec(align(16)) CapturedState value = *captured;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b13f70(FUN_141b0e470(DAT_1438cc980),
                                 (unsigned int)sizeof(StoredCallback),
                                 (unsigned int)__alignof(StoredCallback));
    if (memory)
        self->callback = new (memory) StoredCallback(value, ScrapAllocator());
    else
        self->callback = 0;
    return self;
}
}   // namespace f4m_1427a07a0

// @f4 0x1427a0910
namespace f4m_1427a0910 {
struct VisitedItema0910;

// The visitor call for one element; it returns 1 to go on.
int FUN_14279ebe0(void* a_visitor, VisitedItema0910** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArraya0910
{
	void*               unk00;       // 00
	VisitedItema0910**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItema0910** begin() { return empty() ? 0 : m_data; }
	VisitedItema0910** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_1427a0910(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArraya0910::FUN_1427a0910(void* a_visitor)
{
	int result = 1;
	for (VisitedItema0910*& item : *this) {
		result = FUN_14279ebe0(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_1427a0910

// @f4 0x1427a0a00
namespace f4m_1427a0a00 {
extern "C" int FUN_1427a1d80(void* a, void** b);
extern "C" int FUN_14279df40(void* a, void* b);

struct Cls_1427a0a00 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

extern "C" void FUN_1427a0a00(Cls_1427a0a00* self, void* value)
{
    uint8_t* rsi = self->unk10;
    void* local = value;
    if (rsi == nullptr) {
        return;
    }
    uint32_t edi = *reinterpret_cast<uint32_t*>(rsi + 0x68);
    if (edi == 0) {
        return;
    }
    uint8_t* rbx = rsi + 0x30;
    ptrdiff_t off = rsi - rbx;
    do {
        void* rcx = *reinterpret_cast<void**>(rbx);
        if (rcx != nullptr) {
            if (FUN_1427a1d80(rcx, &local) != 1) {
                return;
            }
        }
        if (FUN_14279df40(local, rbx + off) != 1) {
            return;
        }
        rbx += 8;
        --edi;
    } while (edi != 0);
    void* rcx = *reinterpret_cast<void**>(rbx);
    if (rcx != nullptr) {
        FUN_1427a1d80(rcx, &local);
    }
}
}   // namespace f4m_1427a0a00

// @f4 0x1427a0b80
namespace f4m_1427a0b80 {
struct VisitedItema0b80;

// The visitor call for one element; it returns 1 to go on.
int FUN_14279f0d0(void* a_visitor, VisitedItema0b80** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArraya0b80
{
	void*               unk00;       // 00
	VisitedItema0b80**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItema0b80** begin() { return empty() ? 0 : m_data; }
	VisitedItema0b80** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_1427a0b80(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArraya0b80::FUN_1427a0b80(void* a_visitor)
{
	int result = 1;
	for (VisitedItema0b80*& item : *this) {
		result = FUN_14279f0d0(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_1427a0b80

// @f4 0x1427a0bf0
namespace f4m_1427a0bf0 {
struct VisitedItema0bf0;

// The visitor call for one element; it returns 1 to go on.
int FUN_14279e010(void* a_visitor, VisitedItema0bf0** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArraya0bf0
{
	void*               unk00;       // 00
	VisitedItema0bf0**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItema0bf0** begin() { return empty() ? 0 : m_data; }
	VisitedItema0bf0** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_1427a0bf0(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArraya0bf0::FUN_1427a0bf0(void* a_visitor)
{
	int result = 1;
	for (VisitedItema0bf0*& item : *this) {
		result = FUN_14279e010(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_1427a0bf0

// @f4 0x1427a0c70
namespace f4m_1427a0c70 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_14279dc20(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_1427a0c70(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_1427a0c70(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_14279dc20(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1427a0c70

// @f4 0x1427a0d00
namespace f4m_1427a0d00 {
struct HashKey {
    uint32_t value;
};

struct HashEntry {
    uint64_t key;
    uint64_t value;
    uint64_t link;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* entries;
};

struct VisitState {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

struct VisitOwner {
    uint64_t field_00;
    VisitState state;
};

void FUN_141b10830(HashKey* hash, uint64_t key, uint32_t flags);
bool FUN_1427276d0(VisitState* state, void* context, uint32_t hash, HashEntry* entry, uint64_t* value, void* out);
void FUN_14272e430(VisitState* state);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end) {
    return current < end && current->link == 0;
}

static inline void VisitEntry(VisitState* state, HashEntry* current, uint64_t* value) {
    HashKey hash;
    FUN_141b10830(&hash, current->key, 0);
    uint32_t hashValue = hash.value;
    uint8_t discarded;
    if (!FUN_1427276d0(state, state->field_20, hashValue, current, value, &discarded)) {
        do {
            FUN_14272e430(state);
        } while (!FUN_1427276d0(state, state->field_20, hashValue, current, value, &discarded));
    }
}

// Walks the occupied entries of a table, visiting each one.
void FUN_1427a0d00(HashTable* table, VisitOwner** ownerRef) {
    HashEntry* last = 0;
    HashEntry* current = 0;
    HashEntry* end = 0;
    if (table->entries != 0) {
        current = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(current, end)) {
            ++current;
        }
    }
    if (table->entries != 0) {
        last = table->entries + table->capacity;
    }
    while (current != last) {
        VisitEntry(&(*ownerRef)->state, current, &current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
}
}   // namespace f4m_1427a0d00

// @f4 0x1427a0e20
namespace f4m_1427a0e20 {
// BSFixedString: an interned string, one pointer wide.  src: PDB 1.10.155
struct BSFixedString {
    const void* pData;
};

// An entry in the scatter table.  src: PDB 1.10.155
struct ScatterEntry {
    BSFixedString Key;
    uint8_t Value[0x10];
    void* pNext;
};

// The scatter table header.  src: PDB 1.10.155
struct ScatterTable {
    uint8_t pad0[4];
    uint32_t uiSize;
    uint8_t pad1[0x18];
    ScatterEntry* pTable;
};

// A node of the B-tree used by the already-handled set.  src: PDB 1.10.155
struct HandledNode {
    BSFixedString Entries[1];
    uint8_t pad0[0x28];
    HandledNode* pNodes[1];
    uint8_t pad1[0x30];
    uint32_t uiUsedEntries;
};

// The already-handled set wrapper.  src: PDB 1.10.155
struct HandledSet {
    uint8_t pad0[0x10];
    HandledNode* pRoot;
};

// The functor passed to ForEach.  src: PDB 1.10.155
struct ForEachFunctor {
    HandledSet* alreadyHandledVars;
    void* addVarFunctor;
};

extern "C" const char* FUN_141b41fe0(const BSFixedString* str);  // BSFixedString::QString
extern "C" void FUN_14279e940(void* addVar, const BSFixedString* key, const void* value);

// BSTScatterTableBase::ForEachImpl  src: PDB 1.10.155
void FUN_1427a0e20(ScatterTable* table, ForEachFunctor* functor)
{
    ForEachFunctor* aFunctor = functor;
    ScatterEntry* pTable = table->pTable;
    ScatterEntry* end;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;
    if (pTable != nullptr)
    {
        current = table->pTable;
        scanEnd = pTable + table->uiSize;
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (table->pTable != nullptr)
        end = pTable + table->uiSize;
    else
        end = nullptr;
    while (current != end)
    {
        HandledNode* pRoot = aFunctor->alreadyHandledVars->pRoot;
        if (pRoot == nullptr)
            goto call_add;

        while (true)
        {
            uint32_t used = pRoot->uiUsedEntries;
            uint32_t low = 0;
            uint32_t high = used;
            if (used != 0)
            {
                do
                {
                    uint32_t mid = (low + high) >> 1;
                    const char* keyStr = FUN_141b41fe0(&current->Key);
                    const char* elemStr = FUN_141b41fe0(&pRoot->Entries[mid]);
                    if (keyStr <= elemStr)
                        high = mid;
                    else
                        low = mid + 1;
                } while (low < high);
                if (high < used && pRoot->Entries[high].pData == current->Key.pData)
                    goto advance;
            }
            pRoot = pRoot->pNodes[high];
            if (pRoot == nullptr)
                goto call_add;
        }

    call_add:
        FUN_14279e940(aFunctor->addVarFunctor, &current->Key, &current->Value);
    advance:
        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace f4m_1427a0e20

// @f4 0x1427a0f70
namespace f4m_1427a0f70 {
// FUN_1427a0f70
// Iterates occupied entries in a scatter table and inserts each BSFixedString key into a BSTScrapSet B-tree.
// src: PC_PDB_2019 0x1427a0f70


extern "C" {
    void* FUN_141b138a0(const void* alloc, uint32_t size);
    void FUN_141b41ca0(BSFixedString* self);
    void FUN_141b41d70(BSFixedString* self, const BSFixedString* other);
    void FUN_141b41e60(BSFixedString* self);
    bool FUN_1427001f0(
        void* tree,
        void* node,
        uint32_t* split,
        void* accum,
        const BSFixedString* key,
        const BSFixedString* val,
        void* detect,
        bool replace);
}

struct ScatterEntry {
    BSFixedString key;
    uint8_t value[0x40];
    ScatterEntry* next;
};

struct BTreeNode {
    BSFixedString entries[6];
    BTreeNode* children[7];
    uint32_t count;
    uint8_t pad6C[0x14];
};

struct EntryAccum {
    BSFixedString entry;
    BTreeNode* rightChild;
};

struct NoOpFunctor {
    uint8_t dummy;
};

struct PreviousValueInvokedDetect {
    NoOpFunctor* functor;
    uint32_t added;
};

struct BTree {
    uint64_t allocBase;
    uint32_t size;
    uint32_t capacity;
    BTreeNode* root;
    BTreeNode* freeList;

    BTreeNode* AllocNode()
    {
        BTreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = static_cast<BTreeNode*>(FUN_141b138a0(this, 0x80));
            capacity += 6;
        }
        return node;
    }

    void Insert(const BSFixedString& key, const BSFixedString& val)
    {
        if (!root) {
            BTreeNode* node = AllocNode();
            node->count = 0;
            root = node;
            node->children[0] = NULL;
        }
        EntryAccum accum;
        FUN_141b41ca0(&accum.entry);
        BTreeNode* oldRoot = root;
        NoOpFunctor noOp;
        PreviousValueInvokedDetect detect;
        detect.functor = &noOp;
        accum.rightChild = NULL;
        uint32_t split = 0;
        detect.added = 1;
        FUN_1427001f0(this, oldRoot, &split, &accum, &key, &val, &detect, false);
        if (split) {
            BTreeNode* newRoot = AllocNode();
            newRoot->children[0] = NULL;
            newRoot->count = 1;
            newRoot->children[0] = oldRoot;
            FUN_141b41d70(&newRoot->entries[0], &accum.entry);
            newRoot->children[1] = accum.rightChild;
            root = newRoot;
        }
        size += detect.added;
        FUN_141b41e60(&accum.entry);
    }
};

struct InsertFunctor {
    BTree* tree;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    ScatterEntry* entries;

    void ForEachImpl_1427a0f70(InsertFunctor* functor);
};

void ScatterTable::ForEachImpl_1427a0f70(InsertFunctor* functor)
{
    ScatterEntry* cur = NULL;
    ScatterEntry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    ScatterEntry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        functor->tree->Insert(cur->key, cur->key);
        ++cur;
        bool go2 = true;
        while (go2) {
            if (cur >= end || cur->next) {
                go2 = false;
            } else {
                ++cur;
            }
        }
    }
}
}   // namespace f4m_1427a0f70
