// src/f4staging/f4blk_141b10000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141b14580
namespace f4m_141b14580 {
extern "C" void FUN_141b14970(void* self, void* node);
extern "C" void* FUN_141b14840(void* self, void* node);
extern "C" void FUN_141b14870(void* self, void* node);
extern "C" void FUN_141b14740(void* self);

struct Cls_141b14580 {
    uint8_t unk00[0x40];
    void* unk40;
    void* unk48;
    void* unk50;
    uint8_t unk58[0x18];
    uint64_t unk70;
    uint8_t unk78[0xc];
    uint32_t unk84;
};

extern "C" void FUN_141b14580(Cls_141b14580* self, void* ptr)
{
    if (ptr == nullptr) {
        return;
    }
    if (ptr < self->unk48 || ptr > self->unk50) {
        return;
    }
    self->unk84--;
    uint8_t* node = static_cast<uint8_t*>(ptr) - 0x10;
    uint64_t header = *reinterpret_cast<uint64_t*>(node);
    self->unk70 -= header & 0x3fffffffffffffffULL;
    void* next = *reinterpret_cast<void**>(node + 8);
    while (next != nullptr) {
        if ((*reinterpret_cast<uint64_t*>(next) & 0x8000000000000000ULL) != 0) {
            break;
        }
        FUN_141b14970(self, next);
        uint64_t h = *reinterpret_cast<uint64_t*>(node) & 0x3fffffffffffffffULL;
        *reinterpret_cast<uint64_t*>(next) += h + 0x10;
        if (node == self->unk40) {
            self->unk40 = next;
        }
        node = static_cast<uint8_t*>(next);
        next = *reinterpret_cast<void**>(static_cast<uint8_t*>(next) + 8);
    }
    void* rbx;
    if (node == self->unk40) {
        rbx = nullptr;
    } else {
        uint64_t h = *reinterpret_cast<uint64_t*>(node) & 0x3fffffffffffffffULL;
        rbx = node + 0x10 + h;
        while (rbx != nullptr) {
            if ((*reinterpret_cast<uint64_t*>(rbx) & 0x8000000000000000ULL) != 0) {
                break;
            }
            FUN_141b14970(self, rbx);
            if (rbx == self->unk40) {
                self->unk40 = node;
            }
            uint64_t h2 = *reinterpret_cast<uint64_t*>(rbx) & 0x3fffffffffffffffULL;
            *reinterpret_cast<uint64_t*>(node) += h2 + 0x10;
            rbx = FUN_141b14840(self, node);
        }
    }
    *reinterpret_cast<uint64_t*>(node) &= 0x7fffffffffffffffULL;
    FUN_141b14870(self, node);
    if (rbx != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(rbx) + 8) = node;
    } else {
        self->unk40 = node;
    }
    FUN_141b14740(self);
}
}   // namespace f4m_141b14580

// @f4 0x141b146d0
namespace f4m_141b146d0 {
class ScrapHeap;

void FUN_141b146d0(ScrapHeap*)
{
}
}   // namespace f4m_141b146d0

// @f4 0x141b146e0
namespace f4m_141b146e0 {
// src: reasoned; the 62-bit value of the word (the two top bits are flags). Name unknown.
unsigned long long FUN_141b146e0(void* unused, const unsigned long long* word)
{
    return *word & 0x3fffffffffffffff;
}
}   // namespace f4m_141b146e0

// @f4 0x141b14700
namespace f4m_141b14700 {
struct TargetStruct
{
    uint8_t unk00[0x48];
    uint64_t min;
    uint64_t max;
};

extern "C" bool FUN_141b14700(TargetStruct* self, uint64_t value)
{
    if (value >= self->min && value <= self->max)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141b14700

// @f4 0x141b14720
namespace f4m_141b14720 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
};
void FUN_141b14720(UnknownRecord* record)
{
    ++record->unk78;
}
}   // namespace f4m_141b14720

// @f4 0x141b14730
namespace f4m_141b14730 {
// A memory region whose release work is held off while the counter at +0x78 is not zero (its earlier fields are not
// known here).
struct DeferredRegion
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	int m_holdCount;  // 78

	void FUN_141b14740();
	void FUN_141b14730();
};

// Drops one hold, then lets the region do the work that was held off (it checks the counter itself).
void DeferredRegion::FUN_141b14730()
{
	--m_holdCount;
	FUN_141b14740();
}
}   // namespace f4m_141b14730

// @f4 0x141b14740
namespace f4m_141b14740 {
extern "C" __declspec(dllimport) int VirtualFree(void* address, size_t size, uint32_t type);

struct Block_141b14740
{
    uint64_t size;              // 0x00 (top bit = in use)
    Block_141b14740* next;      // 0x08
};

struct Pool_141b14740
{
    char pad00[0x40];
    Block_141b14740* freeList;  // 0x40
    uint64_t base;              // 0x48
    char pad50[8];
    uint64_t top;               // 0x58
    char pad60[8];
    uint64_t minSize;           // 0x68
    char pad70[8];
    int32_t busy;               // 0x78

    void FUN_141b14870(Block_141b14740* block);
    void FUN_141b14970(Block_141b14740* block);
    void FUN_141b14740();
};

void Pool_141b14740::FUN_141b14740()
{
    if (busy != 0)
        return;
    Block_141b14740* block = freeList;
    if (block->size & 0x8000000000000000ULL)
        return;
    uint64_t end = ((uint64_t)block + 0xffff) & 0xffffffffffff0000ULL;
    if (end >= top)
        return;
    if (end - base <= minSize)
        return;
    uint64_t gap = end - (uint64_t)block;
    if (gap == 0)
    {
        freeList = block->next;
        FUN_141b14970(block);
    }
    else if (gap >= 0x20)
    {
        FUN_141b14970(block);
        block->size = gap - 0x10;
        FUN_141b14870(block);
    }
    else
        return;
    VirtualFree((void*)end, top - end, 0x4000);
    top = end;
}
}   // namespace f4m_141b14740

// @f4 0x141b14810
namespace f4m_141b14810 {
// Does nothing (an empty override or callback).
void FUN_141b14810()
{
}
}   // namespace f4m_141b14810

// @f4 0x141b14820
namespace f4m_141b14820 {
// src: reasoned; the number of 8-byte units needed for the size, minus one. Name unknown.
unsigned long long FUN_141b14820(unsigned long long size)
{
    return ((size + 7) >> 3) - 1;
}
}   // namespace f4m_141b14820

// @f4 0x141b14840
namespace f4m_141b14840 {
struct Pool_141b14840 {
    char pad[0x40];
    char* sentinel;     // 0x40
};

// Returns the block following the one at the given address (header holds the size in its low 62 bits), or null at the end.
char* FUN_141b14840(Pool_141b14840* pool, char* block) {
    if (block == pool->sentinel)
        return 0;
    return block + 0x10 + (*(uint64_t*)block & 0x3fffffffffffffffULL);
}
}   // namespace f4m_141b14840

// @f4 0x141b14870
namespace f4m_141b14870 {
struct FreeBlock
{
    uint64_t sizeAndFlags;  // 00
    uint64_t unk08;         // 08
    FreeBlock* prev;        // 10
    FreeBlock* next;        // 18

    void InsertBefore(FreeBlock* pos)
    {
        next = pos;
        prev = pos->prev;
        pos->prev->next = this;
        pos->prev = this;
    }
};

struct FreeBlockTree
{
    uint64_t unk00;  // 00
};

void FUN_141b15370(FreeBlockTree* tree, FreeBlock* block, FreeBlock** found);

struct BlockHeap
{
    uint64_t unk00;           // 00
    FreeBlock* smallBins[6];  // 08
    FreeBlockTree largeTree;  // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint32_t unk78;           // 78
    uint32_t freeCount;       // 7C
    uint32_t smallFreeCount;  // 80

    void FUN_141b14870(FreeBlock* block);
};

void BlockHeap::FUN_141b14870(FreeBlock* block)
{
    uint32_t bin = (uint32_t)((block->sizeAndFlags + 7) >> 3) - 1;
    if (bin < 6) {
        FreeBlock** head = &smallBins[bin];
        if (*head) {
            block->next = *head;
            block->prev = (*head)->prev;
            (*head)->prev->next = block;
            (*head)->prev = block;
        } else {
            block->next = block;
            block->prev = block;
        }
        *head = block;
        ++smallFreeCount;
    } else {
        FreeBlock* found = 0;
        FUN_141b15370(&largeTree, block, &found);
        if (found == block) {
            block->next = block;
            block->prev = block;
            block->sizeAndFlags |= 0x4000000000000000ull;
        } else {
            block->InsertBefore(found);
        }
    }
    ++freeCount;
}
}   // namespace f4m_141b14870

// @f4 0x141b14970
namespace f4m_141b14970 {
// src: PC_PDB_2019 0x141b14970

struct TaggedRBNode_141b15580;
void UnlinkTaggedRBNode_141b15580(TaggedRBNode_141b15580* node);

struct FreeBlock {
    uint64_t sizeAndFlags;
    uint8_t unk08[8];
    FreeBlock* prev;
    FreeBlock* next;
    FreeBlock** rootPtr;
    FreeBlock* left;
    FreeBlock* right;
    uint64_t parentAndColor;

    inline FreeBlock* parent() const {
        return (FreeBlock*)(parentAndColor & ~1ULL);
    }
    inline void setParent(FreeBlock* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
};

struct ScrapHeap {
    uint8_t unk00[8];
    FreeBlock* smallBins[6];
    FreeBlock* largeRoot;
    uint8_t unk40[0x3c];
    uint32_t numFreeBlocks;
    uint32_t numSmallBlocks;
};

void target_141b14970(ScrapHeap* self, FreeBlock* block) {
    uint64_t sz = block->sizeAndFlags;
    uint32_t idx = (uint32_t)((sz + 7) >> 3) - 1;
    if (idx < 6) {
        FreeBlock* n = block->next;
        if (n == block) {
            self->smallBins[idx] = 0;
        } else {
            if (self->smallBins[idx] == block) {
                self->smallBins[idx] = n;
            }
            n->prev = block->prev;
            block->prev->next = n;
        }
        --self->numSmallBlocks;
        --self->numFreeBlocks;
        return;
    }

    if (sz & 0x4000000000000000ULL) {
        FreeBlock* n = block->next;
        if (n != block) {
            FreeBlock** rootPtr = &self->largeRoot;
            n->parentAndColor = (block->parentAndColor & 1) ? (n->parentAndColor | 1ULL) : (n->parentAndColor & ~1ULL);
            FreeBlock* p = block->parent();
            n->setParent(p);
            if (!p) {
                *rootPtr = n;
            } else if (p->left == block) {
                p->left = n;
            } else {
                p->right = n;
            }
            FreeBlock* l = block->left;
            n->left = l;
            if (l) {
                l->setParent(n);
            }
            FreeBlock* r = block->right;
            n->right = r;
            if (r) {
                r->setParent(n);
            }
            n->sizeAndFlags |= 0x4000000000000000ULL;
            n->rootPtr = rootPtr;
            n->prev = block->prev;
            block->prev->next = n;
            block->sizeAndFlags &= ~0x4000000000000000ULL;
            --self->numFreeBlocks;
            return;
        }
        UnlinkTaggedRBNode_141b15580((TaggedRBNode_141b15580*)block);
        block->sizeAndFlags &= ~0x4000000000000000ULL;
        --self->numFreeBlocks;
        return;
    }

    block->next->prev = block->prev;
    block->prev->next = block->next;
    --self->numFreeBlocks;
}
}   // namespace f4m_141b14970

// @f4 0x141b14b50
namespace f4m_141b14b50 {
// src: PC_PDB_2019 (ScrapHeap::Block / ScrapHeap::FreeBlock; Block's members are reasoned: a 16-byte header whose
// first word is the block size with two flag bits on top, then the previous block)
class ScrapHeap
{
public:
    struct Block
    {
        unsigned __int64 GetSize() const { return uiSizeFlags & 0x3FFFFFFFFFFFFFFFull; }
        char* GetData() { return reinterpret_cast<char*>(this + 1); }

        unsigned __int64 uiSizeFlags;  // +0x00
        Block* pPrev;                  // +0x08
    };

    struct FreeBlock : public Block
    {
        FreeBlock* pLeft;   // +0x10
        FreeBlock* pRight;  // +0x18
    };
};

namespace {
// src: PC_PDB_2019 0x141b14b50
bool GetCanService(ScrapHeap::FreeBlock* apBlock, unsigned __int64 aSize, unsigned __int64 aAlignment, char*& arpOutAlignedAddress)
{
    char* pStart = apBlock->GetData();
    char* pAligned = reinterpret_cast<char*>((reinterpret_cast<unsigned __int64>(pStart) + aAlignment - 1) & ~(aAlignment - 1));
    // A padded start leaves room for a free block in front of the aligned address.
    // Q14: the padding is tested as a difference (pAligned != pStart compiles with other registers).
    const unsigned __int64 uiPadding = pAligned - pStart;
    if (uiPadding != 0)
        pAligned = reinterpret_cast<char*>((reinterpret_cast<unsigned __int64>(pStart) + sizeof(ScrapHeap::FreeBlock) + aAlignment - 1) & ~(aAlignment - 1));
    if (pAligned + aSize <= apBlock->GetData() + apBlock->GetSize()) {
        arpOutAlignedAddress = pAligned;
        return true;
    }
    return false;
}
}
}   // namespace f4m_141b14b50

// @f4 0x141b14be0
namespace f4m_141b14be0 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt38(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[6]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[5]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[5]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[7] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[5] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[7] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_141b14be0

// @f4 0x141b14c50
namespace f4m_141b14c50 {
struct TaggedRBNode_141b14c50 {
    TaggedRBNode_141b14c50** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    TaggedRBNode_141b14c50* left;
    TaggedRBNode_141b14c50* right;
    uintptr_t parentAndColor;

    TaggedRBNode_141b14c50* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b14c50*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b14c50* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void FUN_141b151e0(TaggedRBNode_141b14c50*& root, TaggedRBNode_141b14c50* node);
extern void FUN_141b15170(TaggedRBNode_141b14c50*& root, TaggedRBNode_141b14c50* node);

static inline void RotateInline(TaggedRBNode_141b14c50*& root, TaggedRBNode_141b14c50* node) {
    TaggedRBNode_141b14c50* y = node->right;
    TaggedRBNode_141b14c50* p = node->GetParent();
    TaggedRBNode_141b14c50* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft_141b14c50(TaggedRBNode_141b14c50*& root, TaggedRBNode_141b14c50*& x, TaggedRBNode_141b14c50*& xParent) {
    TaggedRBNode_141b14c50* w = xParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->right;
    }
    TaggedRBNode_141b14c50* wl = w->left;
    TaggedRBNode_141b14c50* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            FUN_141b151e0(root, w);
            w = xParent->right;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        FUN_141b15170(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141b14c50

// @f4 0x141b14d90
namespace f4m_141b14d90 {
struct TaggedRBNode_141b14d90 {
    TaggedRBNode_141b14d90** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    TaggedRBNode_141b14d90* left;
    TaggedRBNode_141b14d90* right;
    uintptr_t parentAndColor;

    TaggedRBNode_141b14d90* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b14d90*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b14d90* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void FUN_141b15170(TaggedRBNode_141b14d90*& root, TaggedRBNode_141b14d90* node);
extern void FUN_141b151e0(TaggedRBNode_141b14d90*& root, TaggedRBNode_141b14d90* node);

static inline void RotateInline(TaggedRBNode_141b14d90*& root, TaggedRBNode_141b14d90* node) {
    TaggedRBNode_141b14d90* y = node->left;
    TaggedRBNode_141b14d90* p = node->GetParent();
    TaggedRBNode_141b14d90* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight_141b14d90(TaggedRBNode_141b14d90*& root, TaggedRBNode_141b14d90*& x, TaggedRBNode_141b14d90*& xParent) {
    TaggedRBNode_141b14d90* w = xParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->left;
    }
    TaggedRBNode_141b14d90* wl = w->right;
    TaggedRBNode_141b14d90* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            FUN_141b15170(root, w);
            w = xParent->left;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->left != 0) {
            w->left->parentAndColor |= 1;
        }
        FUN_141b151e0(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141b14d90

// @f4 0x141b14ed0
namespace f4m_141b14ed0 {
struct TaggedRBNode_141b14ed0 {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    uint64_t entryField4;
    TaggedRBNode_141b14ed0* left;
    TaggedRBNode_141b14ed0* right;
    uintptr_t parentAndColor;

    TaggedRBNode_141b14ed0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b14ed0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b14ed0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

static inline void RotateInner(TaggedRBNode_141b14ed0*& root, TaggedRBNode_141b14ed0* node) {
    TaggedRBNode_141b14ed0* y = node->right;
    TaggedRBNode_141b14ed0* p = node->GetParent();
    TaggedRBNode_141b14ed0* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(TaggedRBNode_141b14ed0*& root, TaggedRBNode_141b14ed0* node) {
    TaggedRBNode_141b14ed0* y = node->left;
    TaggedRBNode_141b14ed0* p = node->GetParent();
    TaggedRBNode_141b14ed0* yr = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, left case)
bool FixupTaggedRBInsertLeft_141b14ed0(TaggedRBNode_141b14ed0*& root, TaggedRBNode_141b14ed0*& x, TaggedRBNode_141b14ed0*& xParent, TaggedRBNode_141b14ed0* grandParent) {
    TaggedRBNode_141b14ed0* uncle = grandParent->right;
    if (uncle != 0 && uncle->IsRed()) {
        xParent->parentAndColor |= 1;
        uncle->parentAndColor |= 1;
        xParent = grandParent->GetParent();
        if (xParent == 0) {
            return true;
        }
        x = grandParent;
        grandParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        return (xParent->parentAndColor & 1) ? true : false;
    } else {
        if (x == xParent->right) {
            RotateInner(root, xParent);
            TaggedRBNode_141b14ed0* tmp = xParent;
            xParent = x;
            x = tmp;
        }
        xParent->parentAndColor |= 1;
        grandParent->SetBlackMasked(false);
        RotateOuter(root, grandParent);
        return true;
    }
}
}   // namespace f4m_141b14ed0
