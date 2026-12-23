// src/f4staging/f4blk_1400e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1400e7060
namespace f4m_1400e7060 {
class TESForm;
class FormEntryArray;

struct FormEntry1400e7060 {
    TESForm* form;
};

struct FormTypeCollector1400e7060 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1400e7060* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1400e7060(FormTypeCollector1400e7060* collector, const FormEntry1400e7060& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1400e7060

// @f4 0x1400e70a0
namespace f4m_1400e70a0 {
void FUN_1400115b0(void* apArg1);

int FUN_1400e70a0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1400e70a0

// @f4 0x1400e70e0
namespace f4m_1400e70e0 {
struct Form_1400e70e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1400e70e0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1400e70e0** form);

struct Functor_1400e70e0
{
    const uint8_t* formType;
    Collector_1400e70e0** collector;

    uint32_t operator()(Form_1400e70e0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1400e70e0(Functor_1400e70e0* self, Form_1400e70e0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1400e70e0

// @f4 0x1400e71c0
namespace f4m_1400e71c0 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_1400e71c0(int* apThis, int aiValue)
{
	int iResult;
	FUN_141b107a0(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_1400e71c0

// @f4 0x1400e71e0
namespace f4m_1400e71e0 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_1400e71e0(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	FUN_141b107a0(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_1400e71e0

// @f4 0x1400e7200
namespace f4m_1400e7200 {
struct RefObj_1400e7200 {
    virtual ~RefObj_1400e7200();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr_1400e7200 {
    RefObj_1400e7200* ptr;

    __forceinline ~NiPtr_1400e7200() {
        RefObj_1400e7200* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                delete p;
            }
        }
    }

    __forceinline NiPtr_1400e7200& operator=(const NiPtr_1400e7200& o) {
        RefObj_1400e7200* old = ptr;
        RefObj_1400e7200* np = o.ptr;
        if (old != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old) {
                long c = _InterlockedDecrement(&old->refCount);
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};

struct ScatterEntry_1400e7200 {
    uint32_t key;
    NiPtr_1400e7200 value;
    ScatterEntry_1400e7200* next;

    __forceinline ~ScatterEntry_1400e7200() {
        next = 0;
    }
};

struct ExtractFunctor_1400e7200 {
    NiPtr_1400e7200* outValue;
};

struct ScatterTable_1400e7200 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1400e7200* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1400e7200* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_1400e7200* pred);
};

// src: PC_PDB_2019 0x1400e7200
bool ScatterTable_1400e7200::ConditionalRemoveAt(ScatterEntry_1400e7200* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_1400e7200* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1400e7200* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1400e7200* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_1400e7200* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1400e7200();
                    } else {
                        cur->~ScatterEntry_1400e7200();
                        memcpy_s(cur, sizeof(ScatterEntry_1400e7200), next, sizeof(ScatterEntry_1400e7200));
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
}   // namespace f4m_1400e7200

// @f4 0x1400e7360
namespace f4m_1400e7360 {
struct RefObj_1400e7360 {
    virtual ~RefObj_1400e7360();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr_1400e7360 {
    RefObj_1400e7360* ptr;

    __forceinline ~NiPtr_1400e7360() {
        RefObj_1400e7360* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }

};

struct ScatterEntry_1400e7360 {
    uint32_t key;
    NiPtr_1400e7360 value;
    ScatterEntry_1400e7360* next;

    __forceinline ~ScatterEntry_1400e7360() {
        next = 0;
    }
};

struct AlwaysMatch_1400e7360 {};

struct ScatterTable_1400e7360 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1400e7360* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1400e7360* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_1400e7360* pred);
};

// src: PC_PDB_2019 0x1400e7360
bool ScatterTable_1400e7360::ConditionalRemoveAt(ScatterEntry_1400e7360* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_1400e7360* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1400e7360* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1400e7360* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_1400e7360* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1400e7360();
                    } else {
                        cur->~ScatterEntry_1400e7360();
                        memcpy_s(cur, sizeof(ScatterEntry_1400e7360), next, sizeof(ScatterEntry_1400e7360));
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
}   // namespace f4m_1400e7360

// @f4 0x1400e75e0
namespace f4m_1400e75e0 {
// Reference-counted object whose release goes through the vtable's first slot.
struct RefObject
{
    virtual void Delete(uint32_t flags);

    uint8_t reserved08[0x28];   // 0x08 - 0x2F
    long refCount;              // +0x30
};

// One entry of the chained bucket array: key, referenced object, chain link.
struct HashEntry
{
    uint32_t key;               // +0x00
    uint32_t reserved04;        // +0x04
    RefObject* value;           // +0x08
    HashEntry* next;            // +0x10
};

// The owner of the bucket array.
struct HashTable
{
    uint32_t reserved00;        // +0x00
    uint32_t bucketCount;       // +0x04
    uint32_t reserved08;        // +0x08
    uint32_t reserved0C;        // +0x0C
    HashEntry* lastEntry;       // +0x10
};

bool FUN_1400e75e0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, RefObject** out)
{
    HashEntry* found = 0;
    if (entries)
    {
        uint64_t index = (uint64_t)(table->bucketCount - 1) & hash;
        HashEntry* entry = &entries[index];
        if (entry)
        {
            if (entry->next)
            {
                uint32_t id = *key;
                do
                {
                    if (entry->key == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != table->lastEntry);
            }
        }
    }

    bool result = found != 0;
    if (result)
    {
        RefObject* value = found->value;
        RefObject* old = *out;
        if (old != value)
        {
            if (value)
                _InterlockedIncrement(&value->refCount);
            *out = value;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Delete(1);
        }
    }
    return result;
}
}   // namespace f4m_1400e75e0

// @f4 0x1400e7680
namespace f4m_1400e7680 {
struct TreeNode
{
    uint64_t key;
    uint64_t payload;
    TreeNode* right;
    TreeNode* left;
    uint64_t subtreeState;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }
};

TreeNode* FUN_1400e7680(TreeNode* node)
{
    TreeNode* predecessor = 0;
    if (node)
    {
        TreeNode* child = node->left;
        if (child)
        {
            TreeNode* right = child->right;
            if (right)
            {
                do
                {
                    node = right;
                    right = right->right;
                }
                while (right);
                return node;
            }
            return child;
        }

        TreeNode* parent = node->Parent();
        while (parent && !predecessor)
        {
            if (parent->right == node)
                predecessor = parent;
            else
            {
                node = parent;
                parent = parent->Parent();
            }
        }
    }
    return predecessor;
}
}   // namespace f4m_1400e7680

// @f4 0x1400e76f0
namespace f4m_1400e76f0 {
// src: reasoned name
void* GetInOrderSuccessor(void* node)
{
    unsigned char* successor = 0;
    unsigned char* current = static_cast<unsigned char*>(node);
    if (current) {
        unsigned char* right = *reinterpret_cast<unsigned char**>(current + 0x18);
        if (right) {
            unsigned char* left = *reinterpret_cast<unsigned char**>(right + 0x10);
            if (left) {
                do {
                    current = left;
                    left = *reinterpret_cast<unsigned char**>(left + 0x10);
                } while (left);
                return current;
            }
            return right;
        }

        unsigned char* parent = reinterpret_cast<unsigned char*>(
            *reinterpret_cast<uintptr_t*>(current + 0x28) & ~uintptr_t(1));
        while (parent && !successor) {
            if (*reinterpret_cast<unsigned char**>(parent + 0x10) == current) {
                successor = parent;
            } else {
                current = parent;
                parent = reinterpret_cast<unsigned char*>(
                    *reinterpret_cast<uintptr_t*>(parent + 0x28) & ~uintptr_t(1));
            }
        }
    }
    return successor;
}
}   // namespace f4m_1400e76f0

// @f4 0x1400e7760
namespace f4m_1400e7760 {
struct TreeNode
{
    uint64_t unk00;
    uint64_t unk08;
    TreeNode* left;           // 10
    TreeNode* right;          // 18
    uint64_t unk20;
    uintptr_t parentAndColor; // 28 low bit is the color
};

// In-order successor of a node in a tree whose parent pointer carries a tag bit.
TreeNode* FUN_1400e7760(TreeNode* node)
{
    TreeNode* result = 0;
    if (node) {
        if (node->right) {
            TreeNode* right = node->right;
            TreeNode* next = right->left;
            if (next) {
                do {
                    node = next;
                    next = next->left;
                } while (next);
                return node;
            }
            return right;
        }
        TreeNode* parent = (TreeNode*)(node->parentAndColor & ~(uintptr_t)1);
        while (parent && !result) {
            if (parent->left == node) {
                result = parent;
            } else {
                node = parent;
                parent = (TreeNode*)(parent->parentAndColor & ~(uintptr_t)1);
            }
        }
    }
    return result;
}
}   // namespace f4m_1400e7760

// @f4 0x1400e77d0
namespace f4m_1400e77d0 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* manager, int* initState);

class Shared_FUN_1400e77d0
{
public:
	virtual void Destroy(uint32_t flags);
	uint8_t unk08[0x28];
	long refCount;
};

struct Slot_FUN_1400e77d0 {
	uint32_t key;
	Shared_FUN_1400e77d0* value;
	void* next;
};

struct Key_FUN_1400e77d0 {
	uint32_t key;
};

typedef void (*Visit_FUN_1400e77d0)(Key_FUN_1400e77d0* key, Shared_FUN_1400e77d0** value);

struct Table_FUN_1400e77d0 {
	uint32_t unk00;
	uint32_t count;
	uint32_t growSize;
	uint32_t threshold;
	uint8_t unk10[0x10];
	Slot_FUN_1400e77d0* slots;

	void FUN_1400e77d0(Visit_FUN_1400e77d0 visit, bool release);
};

void Table_FUN_1400e77d0::FUN_1400e77d0(Visit_FUN_1400e77d0 visit, bool release)
{
	Slot_FUN_1400e77d0* slot = slots;
	if (slot) {
		uint32_t n = count;
		if (n) {
			do {
				--n;
				if (slot->next) {
					Key_FUN_1400e77d0 key;
					key.key = slot->key;
					visit(&key, &slot->value);
					slot->next = 0;
					Shared_FUN_1400e77d0* value = slot->value;
					if (value) {
						if (_InterlockedDecrement(&value->refCount) == 0)
							value->Destroy(1);
					}
				}
				++slot;
			} while (n);
		}
		if (release) {
			Slot_FUN_1400e77d0* memory = slots;
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			DAT_1438cc980.Deallocate(memory, false);
			count = 0;
			slots = 0;
		}
	} else {
		count = 0;
	}
	growSize = count;
	threshold = count;
}
}   // namespace f4m_1400e77d0

// @f4 0x1400e78b0
namespace f4m_1400e78b0 {
// An entry waiting to be released.  src: PDB 1.10.155
struct ReleaseEntry {
    char payload[0x18];
    ReleaseEntry* pNext;
};

// One bucket: a non-reentrant spin lock and a singly linked queue.  src: PDB 1.10.155
struct EntryQueue {
    volatile long lock;
    unsigned int reserved;
    ReleaseEntry* pHead;
    ReleaseEntry** ppTail;
};

// 512 buckets followed by the rotating step counter.  src: PDB 1.10.155
struct EntryBucketQueue {
    EntryQueue buckets[512];
    volatile long uiStep;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
    // src: PDB 1.10.155 EntryDBBase<...>::ReleaseEntry
    void __fastcall FUN_1400f1720(void* database, ReleaseEntry* entry, unsigned int step);
}

// Drains one bucket of the release queue, releasing every entry it finds.  src: PDB 1.10.155
extern "C" void __fastcall FUN_1400e78b0(EntryBucketQueue* queue, void** database)
{
    unsigned int step;
    for (;;)
    {
        step = (unsigned int)queue->uiStep;
        long previous = (long)step;
        if (_InterlockedCompareExchange(&queue->uiStep, (long)((step + 1) & 0x1FF), previous) == previous)
            break;
    }

    EntryQueue* bucket = &queue->buckets[step];
    ReleaseEntry* entry = nullptr;
    ReleaseEntry** head = &bucket->pHead;

    unsigned int spin;
    for (;;)
    {
        spin = 0;
        while (_InterlockedCompareExchange(&bucket->lock, 1L, 0L) != 0L)
        {
            if (spin < 10000)
            {
                ++spin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();

        ReleaseEntry* current = *head;
        unsigned char tookEntry = (unsigned char)(uintptr_t)current;
        if (current != nullptr)
        {
            entry = current;
            *head = current->pNext;
            current->pNext = nullptr;
            tookEntry = 1;
            if (*head == nullptr)
                bucket->ppTail = head;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0L);

        if (tookEntry == 0)
            break;

        FUN_1400f1720(*database, entry, step);
    }
}
}   // namespace f4m_1400e78b0

// @f4 0x1400e79b0
namespace f4m_1400e79b0 {
extern "C" void* DAT_1458d0800;
extern "C" void FUN_1400ee6d0(void* db, void* handle);

struct ResourceEntry_1400e79b0 {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode_1400e79b0 {
    ResourceEntry_1400e79b0* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList_1400e79b0 {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode_1400e79b0* heapData;
        uint8_t localStorage[0x38];
    };
    uint32_t headIndex;

    __forceinline QueuedNode_1400e79b0* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode_1400e79b0*>(localStorage) : heapData;
    }

    uint32_t DrainPending_1400e79b0();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x1400e79b0
uint32_t QueuedResourceList_1400e79b0::DrainPending_1400e79b0() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry_1400e79b0* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                FUN_1400ee6d0(DAT_1458d0800, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace f4m_1400e79b0

// @f4 0x1400e7b80
namespace f4m_1400e7b80 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void FUN_1400e8c30(TreeNode** root, TreeNode* node);
extern void FUN_1400e8ae0(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool FUN_1400e7b80(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            FUN_1400e8c30(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        FUN_1400e8ae0(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1400e7b80

// @f4 0x1400e7cc0
namespace f4m_1400e7cc0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void FUN_1400e8ca0(TreeNode** root, TreeNode* node);
extern void FUN_1400e8b50(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool FUN_1400e7cc0(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            FUN_1400e8ca0(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        FUN_1400e8b50(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1400e7cc0

// @f4 0x1400e7e00
namespace f4m_1400e7e00 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void FUN_1400e8d10(TreeNode** root, TreeNode* node);
extern void FUN_1400e8bc0(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool FUN_1400e7e00(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            FUN_1400e8d10(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        FUN_1400e8bc0(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1400e7e00

// @f4 0x1400e7f40
namespace f4m_1400e7f40 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void FUN_1400e8ae0(TreeNode** root, TreeNode* node);
extern void FUN_1400e8c30(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool FUN_1400e7f40(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            FUN_1400e8ae0(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        FUN_1400e8c30(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1400e7f40
