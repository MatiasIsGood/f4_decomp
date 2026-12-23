// src/f4staging/f4blk_140000000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140002100
namespace f4m_140002100 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool FUN_140002100(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_140002100

// @f4 0x140002250
namespace f4m_140002250 {
struct TreeNode
{
    uintptr_t key;
    uintptr_t value;
    TreeNode* left;
    TreeNode* right;
    uintptr_t subtreeData;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct Tree
{
    TreeNode* root;
};

void FUN_140002250(Tree* tree, TreeNode* pivot)
{
    TreeNode* replacement = pivot->right;
    TreeNode* parent = pivot->Parent();
    TreeNode* transferred = replacement->left;

    replacement->left = pivot;
    pivot->SetParent(replacement);
    pivot->right = transferred;
    if (transferred)
        transferred->SetParent(pivot);

    if (!parent)
        tree->root = replacement;
    else if (parent->left == pivot)
        parent->left = replacement;
    else
        parent->right = replacement;

    replacement->SetParent(parent);
}
}   // namespace f4m_140002250

// @f4 0x1400022c0
namespace f4m_1400022c0 {
struct TaggedTreeNode {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode* left;
    TaggedTreeNode* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pivot = node->right;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace f4m_1400022c0

// @f4 0x140002330
namespace f4m_140002330 {
struct TreeNode {
    uint64_t unknown00[2];
    TreeNode* left;
    TreeNode* right;
    uint64_t unknown20;
    uintptr_t parentAndColor;
};

void RotateRight(TreeNode** root, TreeNode* node) // src: right rotation with a tagged parent pointer
{
    TreeNode* pivot = node->left;
    uintptr_t parent = node->parentAndColor;
    TreeNode* middle = pivot->right;

    pivot->right = node;
    node->parentAndColor &= 1;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    parent &= ~uintptr_t(1);
    node->left = middle;

    if (middle) {
        middle->parentAndColor &= 1;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        *root = pivot;
    } else {
        TreeNode* parentNode = reinterpret_cast<TreeNode*>(parent);
        if (parentNode->right == node) {
            parentNode->right = pivot;
        } else {
            parentNode->left = pivot;
        }
    }

    pivot->parentAndColor &= 1;
    pivot->parentAndColor |= parent;
}
}   // namespace f4m_140002330

// @f4 0x1400023a0
namespace f4m_1400023a0 {
struct TreeNode {
    uint64_t payload[2];
    TreeNode* left;
    TreeNode* right;
    uint64_t reserved;
    uintptr_t parentAndColor;
};

// src: supplied Fallout 4 1.10.163 executable disassembly
void FUN_1400023a0(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    uintptr_t parentAndColor = node->parentAndColor;
    TreeNode* transferred = pivot->right;

    pivot->right = node;
    node->parentAndColor &= 1;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);

    uintptr_t parentBits = parentAndColor & ~uintptr_t(1);
    node->left = transferred;
    if (transferred) {
        transferred->parentAndColor &= 1;
        transferred->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    TreeNode* parent = reinterpret_cast<TreeNode*>(parentBits);
    if (!parent) {
        *root = pivot;
    } else if (parent->right == node) {
        parent->right = pivot;
    } else {
        parent->left = pivot;
    }

    pivot->parentAndColor &= 1;
    pivot->parentAndColor |= parentBits;
}
}   // namespace f4m_1400023a0

// @f4 0x140002410
namespace f4m_140002410 {
class ByteWriter_140002410
{
public:
    void FUN_140002410(uint8_t value);

    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

void FUN_140d0a110(ByteWriter_140002410* writer, uint32_t newCapacity);

// Appends one byte, growing the buffer when it is full.
void ByteWriter_140002410::FUN_140002410(uint8_t value)
{
    uint32_t newSize = size + 1;
    if (newSize > capacity)
        FUN_140d0a110(this, newSize);
    data[size] = value;
    size = newSize;
}
}   // namespace f4m_140002410

// @f4 0x140002900
namespace f4m_140002900 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// src: supplied disassembly
long** AcquireSleepLock(long** guard, long* lock)
{
    unsigned int attempts = 0;
    *guard = lock;

    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        unsigned long delay;
        if (attempts < 10000) {
            ++attempts;
            delay = 0;
        } else {
            delay = 1;
        }
        Sleep(delay);
    }

    _mm_mfence();
    return guard;
}
}   // namespace f4m_140002900

// @f4 0x140002b00
namespace f4m_140002b00 {
// Slot filled from a shared text body.
struct TextSlotBody
{
    void* data;   // +0x00
};

// Object whose text slot sits at +0x08.
struct TextSlotOwner
{
    void*       unk00;   // +0x00
    TextSlotBody text;   // +0x08
};

void* FUN_1414a5c70();
void FUN_141b41d70(TextSlotBody* slot, void* source);

// Points the object's text slot at the shared body and hands the object back.
TextSlotOwner* FUN_140002b00(TextSlotOwner* self)
{
    self->unk00 = 0;
    FUN_141b41d70(&self->text, FUN_1414a5c70());
    return self;
}
}   // namespace f4m_140002b00

// @f4 0x140002b50
namespace f4m_140002b50 {
// Shared string body: the constructor points this at the interned text.
struct InternedText
{
    void* data;   // +0x00
};

// Object whose name is the shared text at +0x18.
struct NamedTextOwner
{
    void*        unk00;   // +0x00
    void*        unk08;   // +0x08
    void*        unk10;   // +0x10
    InternedText name;    // +0x18
};

void FUN_141b41ca0(InternedText* text, const char* source);

// Names the object with the given text and hands it back.
NamedTextOwner* FUN_140002b50(NamedTextOwner* self, const char* name)
{
    FUN_141b41ca0(&self->name, name);
    return self;
}
}   // namespace f4m_140002b50

// @f4 0x140002b70
namespace f4m_140002b70 {
extern "C" {
void* FUN_1414a5c70(void* self);
void FUN_141b41d70(void* member, void* value);
void FUN_141b41ca0(void* member);
}

void* FUN_Unknown(void* self)
{
    uint8_t* object = static_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(object) = 0;
    void* value = FUN_1414a5c70(self);
    FUN_141b41d70(object + 8, value);
    FUN_141b41ca0(object + 0x10);
    return self;
}
}   // namespace f4m_140002b70

// @f4 0x140002cb0
namespace f4m_140002cb0 {
struct ScopedFlag
{
    long* flag;
};

// Releases the held flag, if any: a full fence, then the flag is cleared atomically.
void FUN_140002cb0(ScopedFlag* scope)
{
    long* flag = scope->flag;
    if (flag)
    {
        _mm_mfence();
        _InterlockedExchange(flag, 0);
    }
}
}   // namespace f4m_140002cb0

// @f4 0x140002cd0
namespace f4m_140002cd0 {
// Empty function. // src: reasoned name

void __stdcall NoOp()
{
}
}   // namespace f4m_140002cd0

// @f4 0x140002ce0
namespace f4m_140002ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140002d20(void*);

void FUN_140002ce0(Object* apArg1)
{
    FUN_140002d20(&apArg1->m8);
}
}   // namespace f4m_140002ce0

// @f4 0x140002cf0
namespace f4m_140002cf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140002d20(void*);

void FUN_140002cf0(Object* apArg1)
{
    FUN_140002d20(&apArg1->m8);
}
}   // namespace f4m_140002cf0

// @f4 0x140002d00
namespace f4m_140002d00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140002d20(void*);

void FUN_140002d00(Object* apArg1)
{
    FUN_140002d20(&apArg1->m8);
}
}   // namespace f4m_140002d00

// @f4 0x140002d10
namespace f4m_140002d10 {
extern "C" void FUN_140002d20();

// src: PC_PDB_2019 0x140002d10
void FUN_140002d10()
{
    FUN_140002d20();
}
}   // namespace f4m_140002d10

// @f4 0x140002d20
namespace f4m_140002d20 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry_140002d20 {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void FUN_140004eb0(Entry_140002d20* entry, uint64_t* out);

struct Map_140002d20 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[49];
    Entry_140002d20* items;

    void FUN_140002d20();
};

void Map_140002d20::FUN_140002d20() {
    Entry_140002d20* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    FUN_140004eb0(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace f4m_140002d20

// @f4 0x140002e10
namespace f4m_140002e10 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_1427acfe0(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_140002e10(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_1427acfe0(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140002e10

// @f4 0x140002ef0
namespace f4m_140002ef0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Ref-counted block; its count word sits first and the rest is owned by the
// release helper of this unit.
struct RefCountedBlock;

// The count word itself.
struct RefCountRoot
{
    volatile long value;
};

// Object holding the block pointer at +0x20.
struct BlockHolder20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedBlock* block20;
};

void FUN_1427acfe0(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);
void FUN_141b6d030(void* object);

// Drops the held block, then runs the second half of the release.
void FUN_140002ef0(BlockHolder20* holder)
{
    {
        RefCountedBlock* object = holder->block20;
        if (object != nullptr && _InterlockedDecrement(&((RefCountRoot*)object)->value) == 0)
        {
            FUN_1427acfe0(object);

            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

            FUN_141b0f2e0(&DAT_1438cc980, object, false);
        }
    }

    void* object = holder;
    FUN_141b6d030(object);
}
}   // namespace f4m_140002ef0

// @f4 0x140002f60
namespace f4m_140002f60 {
namespace BSStaticTriShapeDB {
    struct CpuBuffer;
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::Entry<BSStaticTriShapeDB::CpuBuffer*, BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> CpuBufferEntry;

namespace BSResource {
    template <> class EntryDB<BSStaticTriShapeDB::DBTraits> {
    public:
        uint8_t unk000[0x240700];
        EntryQueue<CpuBufferEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* DAT_1438ccfd8;

// src: PC_PDB_2019 0x140002f60
template <>
BSResource::RHandleType<CpuBufferEntry, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::~RHandleType() {
    CpuBufferEntry* pEntry = this->pEntry;
    if (pEntry) {
        BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* pDB = DAT_1438ccfd8;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}
}   // namespace f4m_140002f60

// @f4 0x140002fc0
namespace f4m_140002fc0 {
// src: PC_PDB_2019 0x140002fc0

struct PendingQueue { uint8_t pad[0x18]; };
struct HandleEntry {
    uint8_t pad[0x22700];
    PendingQueue queues[0x20];
    volatile uint32_t counter;
};
extern HandleEntry* DAT_1438ccfd0;
bool FUN_141b6e100(void* entry);
void FUN_140005280(PendingQueue* queue, void* entry);
struct BlockLink { void* block; };

void FUN_140002fc0(BlockLink* link) {
    void* block = link->block;
    if (!block) return;
    HandleEntry* base = DAT_1438ccfd0;
    if (FUN_141b6e100(block)) {
        uint32_t idx = base->counter + 0x1f;
        idx &= 0x1f;
        FUN_140005280(&base->queues[idx], block);
    }
}
}   // namespace f4m_140002fc0
