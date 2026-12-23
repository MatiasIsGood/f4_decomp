// src/f4staging/f4blk_141480000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14148d120
namespace f4m_14148d120 {
void FreeDefaultAlignedAllocation(void* memory);

// The game's std::string layout (VS2012): small buffer or heap pointer, size, reserved.
struct GameString {
    ~GameString() {
        if (reserved >= 16) {
            FreeDefaultAlignedAllocation(pointer);
        }
        reserved = 15;
        size = 0;
        buffer[0] = 0;
    }

    union {
        char buffer[16];
        char* pointer;
    };
    size_t size;
    size_t reserved;
};

struct NamedSetting {
    uint64_t unk00;
    uint64_t unk08;
    GameString name;
};

struct SettingAllocator {
};

// Destroys the settings in [first, last).
void FUN_14148d120(SettingAllocator* allocator, NamedSetting* first, NamedSetting* last) {
    for (; first != last; ++first) {
        first->~NamedSetting();
    }
}
}   // namespace f4m_14148d120

// @f4 0x14148d180
namespace f4m_14148d180 {
uint64_t FUN_140003110(uint64_t);

void FUN_14148d180(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg2 == arg3) {
        return;
    } else {
        uint64_t loopValue1 = arg2 + 0x28;
        for (;;) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(loopValue1);
            if (!(value321 < 16)) {
                const uint64_t value381 = *reinterpret_cast<const uint64_t*>(loopValue1 - 0x18);
                FUN_140003110(value381);
            }
            *reinterpret_cast<uint64_t*>(loopValue1) = 15;
            *reinterpret_cast<uint64_t*>(loopValue1 - 0x8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint8_t*>(loopValue1 - 0x18) = static_cast<uint8_t>(0);
            loopValue1 = (loopValue1 + 0x30);
            if (loopValue1 - 0x28 != arg3) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_14148d180

// @f4 0x14148d1e0
namespace f4m_14148d1e0 {
uint64_t FUN_140003110(uint64_t);

void FUN_14148d1e0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg2 == arg3) {
        return;
    } else {
        uint64_t loopValue1 = arg2;
        for (;;) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x18);
            if (!(value321 < 16)) {
                const uint64_t value391 = *reinterpret_cast<const uint64_t*>(loopValue1);
                FUN_140003110(value391);
            }
            *reinterpret_cast<uint64_t*>(loopValue1 + 0x18) = 15;
            *reinterpret_cast<uint64_t*>(loopValue1 + 0x10) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint8_t*>(loopValue1) = static_cast<uint8_t>(0);
            loopValue1 = (loopValue1 + 0x20);
            if (loopValue1 != arg3) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_14148d1e0

// @f4 0x14148d240
namespace f4m_14148d240 {
void FreeDefaultAlignedAllocation(void* p);

struct StrEntry_14148d240
{
    union { char buf[16]; char* ptr; };
    uint64_t size;      // 0x10
    uint64_t capacity;  // 0x18
    uint64_t extra;     // 0x20
};

void FUN_14148d240(void* self, StrEntry_14148d240* first, StrEntry_14148d240* last)
{
    for (; first != last; ++first)
    {
        if (first->capacity >= 0x10)
            FreeDefaultAlignedAllocation(first->ptr);
        first->capacity = 0xf;
        first->size = 0;
        first->buf[0] = 0;
    }
}
}   // namespace f4m_14148d240

// @f4 0x14148d510
namespace f4m_14148d510 {
// Frees a block through the default aligned allocator.  src: traced callee
extern "C" void FUN_140003110(void* block);

// One node of the recursively linked string list.  src: reasoned name
struct Node {
    Node* next;            // 0x00
    uint8_t pad08[0x08];   // 0x08
    Node* child;           // 0x10
    uint8_t pad18;         // 0x18
    uint8_t stop;          // 0x19
    uint8_t pad1a[0x06];   // 0x1a
    union {
        char buffer[0x10];  // 0x20
        char* heap;         // 0x20
    };
    uint64_t size;          // 0x30
    uint64_t capacity;      // 0x38
};

// Frees the child list, then the node and its string buffer, walking the
// sibling chain until the stop marker.  src: reasoned name
extern "C" void FUN_14148d510(void* context, Node* node)
{
    Node* victim = node;
    Node* current = victim;
    while (victim->stop == 0) {
        FUN_14148d510(context, current->child);
        current = current->next;

        if (victim->capacity >= 0x10)
            FUN_140003110(victim->heap);

        victim->capacity = 0xf;
        victim->size = 0;
        victim->buffer[0] = 0;
        FUN_140003110(victim);

        victim = current;
    }
}
}   // namespace f4m_14148d510

// @f4 0x14148d5a0
namespace f4m_14148d5a0 {
extern "C" {
    void FUN_140003110(void* param);
}

void FUN_14148d5a0(void** param) {
    void* ptr = param[0];
    FUN_140003110(ptr);
    param[0] = nullptr;
}
}   // namespace f4m_14148d5a0

// @f4 0x14148d710
namespace f4m_14148d710 {
// src: reasoned name — growth helper with an overflow guard.
struct GrowthArray
{
    int64_t beginOffset;
    int64_t pad;
    int64_t endOffset;
};

uint64_t FUN_14148d710(const GrowthArray* a, uint64_t minCount)
{
    uint64_t count = (uint64_t)((a->endOffset - a->beginOffset) / 48);
    uint64_t half = count / 2;
    if (((uint64_t)1 << 60) / 3 - half < count)
        count = 0;
    else
        count += half;
    if (count < minCount) count = minCount;
    return count;
}
}   // namespace f4m_14148d710

// @f4 0x14148d770
namespace f4m_14148d770 {
struct Elem { uint64_t a, b, c, d, e, f; };
struct Vec {
    Elem* first;
    Elem* last;
    Elem* endCap;
    size_t GrowTo(size_t count) const;
};
size_t Vec::GrowTo(size_t count) const {
    size_t cap = (size_t)(endCap - first);
    size_t maxSz = 0x555555555555555ULL;
    cap = (maxSz - (cap >> 1) < cap) ? 0 : (cap + (cap >> 1));
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_14148d770

// @f4 0x14148d7d0
namespace f4m_14148d7d0 {
struct Elem { char m_a[0x20]; };
struct Self { Elem* m_p0; char pad008[0x08]; Elem* m_p10; };

size_t FUN_14148d7d0(Self* self, size_t a2)
{
    size_t size = self->m_p10 - self->m_p0;
    size_t half = size / 2;
    if (0x7ffffffffffffff - half < size)
        size = 0;
    else
        size += half;
    return size < a2 ? a2 : size;
}
}   // namespace f4m_14148d7d0

// @f4 0x14148d810
namespace f4m_14148d810 {
size_t FUN_14148d810(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 40);
    const size_t maxSize = 0x666666666666666ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_14148d810

// @f4 0x14148de90
namespace f4m_14148de90 {
struct StringKey_14148de90
{
    const char* data;       // 0x00
    uint32_t lengthAndFlags;    // 0x08
};

struct TreeNode_14148de90
{
    TreeNode_14148de90* left;       // 0x00
    TreeNode_14148de90* parent;     // 0x08
    TreeNode_14148de90* right;      // 0x10
    char color;                     // 0x18
    char isNil;                     // 0x19
    char pad1a[6];
    StringKey_14148de90 key;        // 0x20
};

struct Tree_14148de90
{
    TreeNode_14148de90* head;
};

template <class T>
static const T& Min_14148de90(const T& a, const T& b)
{
    return b < a ? b : a;
}

static bool Less_14148de90(const StringKey_14148de90* lhs, const StringKey_14148de90* rhs)
{
    if (!lhs->data)
        return lhs->lengthAndFlags < rhs->lengthAndFlags;
    uint32_t a = lhs->lengthAndFlags >> 2;
    uint32_t b = rhs->lengthAndFlags >> 2;
    int cmp = memcmp(lhs->data, rhs->data, Min_14148de90(a, b));
    if (cmp < 0)
        return true;
    if (cmp > 0)
        return false;
    return a < b;
}

TreeNode_14148de90* FUN_14148de90(Tree_14148de90* tree, const StringKey_14148de90* key)
{
    TreeNode_14148de90* result = tree->head;
    TreeNode_14148de90* node = result->parent;
    while (!node->isNil)
    {
        if (Less_14148de90(&node->key, key))
            node = node->right;
        else
        {
            result = node;
            node = node->left;
        }
    }
    return result;
}
}   // namespace f4m_14148de90

// @f4 0x14148df40
namespace f4m_14148df40 {
// A short string holds its characters inline; a long one points to them.
struct StringKey {
    union {
        const char* data;
        char inlineData[16];
    };
    size_t length;
    size_t capacity;
};

struct KeyNode {
    KeyNode* branch0;
    KeyNode* initialChild;
    KeyNode* branch1;
    uint8_t color;
    uint8_t sentinel;
    uint8_t reserved[6];
    StringKey key;
};

struct KeyTreeHeader {
    KeyNode* endNode;
};

// BSTStringMapFindPredecessor: walk a string-keyed tree to the last node whose key does not exceed the search key.
// src: reasoned from the disassembly
KeyNode* BSTStringMapFindPredecessor(KeyTreeHeader* header, const StringKey* key) {
    KeyNode* found = header->endNode;
    KeyNode* node = found->initialChild;
    if (node->sentinel)
        return found;

    const size_t keyLength = key->length;
    const size_t keyCapacity = key->capacity;

    for (;;) {
        StringKey* nodeKey = &node->key;
        const char* keyText = keyCapacity >= 16 ? key->data : key->inlineData;
        const size_t nodeLength = nodeKey->length;
        const char* nodeText = nodeKey->capacity >= 16 ? nodeKey->data : nodeKey->inlineData;

        size_t common = nodeLength < keyLength ? nodeLength : keyLength;
        int cmp = (common == 0) ? 0 : memcmp(nodeText, keyText, common);
        int64_t order = cmp;
        if (order == 0) {
            if (nodeLength < keyLength)
                order = -1;
            else {
                int different = (nodeLength != keyLength);
                order = different;
            }
        }

        if ((int)order >= 0) {
            found = node;
            node = node->branch0;
        } else {
            node = node->branch1;
        }
        if (!node->sentinel)
            continue;
        break;
    }
    return found;
}
}   // namespace f4m_14148df40
