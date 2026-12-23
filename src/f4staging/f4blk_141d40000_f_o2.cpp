// src/f4staging/f4blk_141d40000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141d4f0c0
namespace f4m_141d4f0c0 {
struct LockFreeQueue_141d4f0c0 {
    void* items[0x2000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* FUN_141d4f0c0();
};

// src: reasoned name
void* LockFreeQueue_141d4f0c0::FUN_141d4f0c0() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x1fff];
            items[head & 0x1fff] = nullptr;
            _mm_mfence();
            long tail = readTail;
            if (!items[readTail & 0x1fff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x1fff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_141d4f0c0

// @f4 0x141d4f180
namespace f4m_141d4f180 {
// Lock-free ring of 64 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing141d4f180 {
    void* slots[64];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_141d4f180(LockFreePointerRing141d4f180* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x3f];
    ring->slots[reserved & 0x3f] = 0;
    _mm_mfence();
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x3f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_141d4f180

// @f4 0x141d4f240
namespace f4m_141d4f240 {
// A single-reader ring of 0x8000 pointers.
struct Ring_141d4f240
{
    void* FUN_141d4f240(); // pop

    void*             items[0x8000]; // 0x00000
    volatile uint32_t read;          // 0x40000
    uint8_t           unk40004[0x7c];
    volatile uint32_t write;         // 0x40080
};

void* Ring_141d4f240::FUN_141d4f240()
{
    uint32_t w = write;
    if (read == w)
    {
        return NULL;
    }
    void* item = items[read];
    read = (read + 1) & 0x7fff;
    _mm_mfence();
    return item;
}
}   // namespace f4m_141d4f240

// @f4 0x141d4f280
namespace f4m_141d4f280 {
struct Object;

struct Object
{
    uint8_t pad0[0x38000];
    unsigned char m38000; // +0x38000
};

void FUN_141d4d780(void*);

void FUN_141d4f280(Object* apArg1)
{
    FUN_141d4d780(&apArg1->m38000);
}
}   // namespace f4m_141d4f280

// @f4 0x141d4f290
namespace f4m_141d4f290 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_141d4d850(void*);

void FUN_141d4f290(Object* apArg1)
{
    FUN_141d4d850(&apArg1->m200);
}
}   // namespace f4m_141d4f290

// @f4 0x141d4f2a0
namespace f4m_141d4f2a0 {
struct Object_141d4f2a0
{
    uint8_t unk00[0x50];
    uint32_t value; // 0x50
};

// Returns the 32-bit field at offset 0x50.
uint32_t FUN_141d4f2a0(const Object_141d4f2a0* object)
{
    return object->value;
}
}   // namespace f4m_141d4f2a0

// @f4 0x141d4f2b0
namespace f4m_141d4f2b0 {
struct Object141d4f2b0 {
    char pad00[0x54];
    uint32_t packed;  // 54 (low 29 bits: value, top 3 bits: flags)

    uint32_t FUN_141d4f2b0() const;
};

// The low 29 bits of the packed word at +0x54.
uint32_t Object141d4f2b0::FUN_141d4f2b0() const
{
    return packed & 0x1fffffff;
}
}   // namespace f4m_141d4f2b0

// @f4 0x141d4f2c0
namespace f4m_141d4f2c0 {
__int64 FUN_141d4f2c0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d4f2c0

// @f4 0x141d4f2d0
namespace f4m_141d4f2d0 {
// mov rax, qword ptr [rcx + 0x20]. // src: reasoned name

void* FUN_141d4f2d0(void* self, void* a2)
{
    return *(void**)((char*)self + 0x20);
}
}   // namespace f4m_141d4f2d0

// @f4 0x141d4f2e0
namespace f4m_141d4f2e0 {
__int64 FUN_141d4f2e0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d4f2e0

// @f4 0x141d4f2f0
namespace f4m_141d4f2f0 {
int FUN_141d4f2f0()
{
    return -1;
}
}   // namespace f4m_141d4f2f0

// @f4 0x141d4f300
namespace f4m_141d4f300 {
// Always returns -1.
int32_t FUN_141d4f300()
{
    return -1;
}
}   // namespace f4m_141d4f300

// @f4 0x141d4f310
namespace f4m_141d4f310 {
void* FUN_141d4f310(void* value)
{
    return value;
}
}   // namespace f4m_141d4f310

// @f4 0x141d4f320
namespace f4m_141d4f320 {
void* FUN_141d4f320(void* value)
{
    return value;
}
}   // namespace f4m_141d4f320

// @f4 0x141d4f330
namespace f4m_141d4f330 {
// lea rax, [rcx + 0x20]. // src: reasoned name

void* FUN_141d4f330(void* self)
{
    return (char*)self + 0x20;
}
}   // namespace f4m_141d4f330

// @f4 0x141d4f340
namespace f4m_141d4f340 {
// lea rax, [rcx + 0x20]. // src: reasoned name

void* FUN_141d4f340(void* self)
{
    return (char*)self + 0x20;
}
}   // namespace f4m_141d4f340

// @f4 0x141d4f350
namespace f4m_141d4f350 {
// Answers the block's secondary link.
void* FUN_141d4f350(void** block)
{
    return block[1];
}
}   // namespace f4m_141d4f350

// @f4 0x141d4f360
namespace f4m_141d4f360 {
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* FUN_141d4f360(void* self, void* a2)
{
    return *(void**)((char*)self + 0x28);
}
}   // namespace f4m_141d4f360

// @f4 0x141d4f370
namespace f4m_141d4f370 {
__int64 FUN_141d4f370(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d4f370

// @f4 0x141d4f380
namespace f4m_141d4f380 {
// mov rax, qword ptr [rcx + 0x20]. // src: reasoned name

void* FUN_141d4f380(void* self, void* a2)
{
    return *(void**)((char*)self + 0x20);
}
}   // namespace f4m_141d4f380

// @f4 0x141d4f390
namespace f4m_141d4f390 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt18ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[3]) & 0xfffffffffffffffe;
}
}   // namespace f4m_141d4f390

// @f4 0x141d4f3a0
namespace f4m_141d4f3a0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt38ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[7]) & 0xfffffffffffffffe;
}
}   // namespace f4m_141d4f3a0

// @f4 0x141d4f3b0
namespace f4m_141d4f3b0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt18ByFFFFFFFFFFFFFFFE_141d4f3b0(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[3]) & 0xfffffffffffffffe;
}
}   // namespace f4m_141d4f3b0

// @f4 0x141d4f3c0
namespace f4m_141d4f3c0 {
// Answers the block's secondary link.
void* FUN_141d4f3c0(void** block)
{
    return block[1];
}
}   // namespace f4m_141d4f3c0

// @f4 0x141d4f3d0
namespace f4m_141d4f3d0 {
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* FUN_141d4f3d0(void* self, void* a2)
{
    return *(void**)((char*)self + 0x28);
}
}   // namespace f4m_141d4f3d0

// @f4 0x141d4f3e0
namespace f4m_141d4f3e0 {
// Answers the block's secondary link.
void* FUN_141d4f3e0(void** block)
{
    return block[1];
}
}   // namespace f4m_141d4f3e0

// @f4 0x141d4f3f0
namespace f4m_141d4f3f0 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* FUN_141d4f3f0(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_141d4f3f0

// @f4 0x141d4f400
namespace f4m_141d4f400 {
// mov rax, qword ptr [rcx + 0x30]. // src: reasoned name

void* FUN_141d4f400(void* self, void* a2)
{
    return *(void**)((char*)self + 0x30);
}
}   // namespace f4m_141d4f400

// @f4 0x141d4f410
namespace f4m_141d4f410 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* FUN_141d4f410(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_141d4f410

// @f4 0x141d4f420
namespace f4m_141d4f420 {
struct Object_141d4f420
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_141d4f420(const Object_141d4f420* object)
{
    return object->value;
}
}   // namespace f4m_141d4f420

// @f4 0x141d4f430
namespace f4m_141d4f430 {
// mov rax, qword ptr [rcx + 0x20]. // src: reasoned name

void* FUN_141d4f430(void* self, void* a2)
{
    return *(void**)((char*)self + 0x20);
}
}   // namespace f4m_141d4f430

// @f4 0x141d4f440
namespace f4m_141d4f440 {
// Answers the block's secondary link.
void* FUN_141d4f440(void** block)
{
    return block[1];
}
}   // namespace f4m_141d4f440

// @f4 0x141d4f450
namespace f4m_141d4f450 {
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* FUN_141d4f450(void* self, void* a2)
{
    return *(void**)((char*)self + 0x28);
}
}   // namespace f4m_141d4f450

// @f4 0x141d4f460
namespace f4m_141d4f460 {
struct TaggedRBNode_141d4f460 {
    TaggedRBNode_141d4f460* left;
    TaggedRBNode_141d4f460* right;
    TaggedRBNode_141d4f460** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_141d4f460* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141d4f460*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141d4f460* p) {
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

extern bool FUN_141d4bd70(TaggedRBNode_141d4f460** rootPtr, TaggedRBNode_141d4f460*& x, TaggedRBNode_141d4f460*& xParent);
extern bool FUN_141d4c060(TaggedRBNode_141d4f460** rootPtr, TaggedRBNode_141d4f460*& x, TaggedRBNode_141d4f460*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_141d4f460(TaggedRBNode_141d4f460* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_141d4f460** rootPtr = node->rootPtr;
    TaggedRBNode_141d4f460* x;
    TaggedRBNode_141d4f460* xParent;
    TaggedRBNode_141d4f460* y = node;
    TaggedRBNode_141d4f460* cx;
    TaggedRBNode_141d4f460* cp;

    TaggedRBNode_141d4f460* left = node->left;
    TaggedRBNode_141d4f460* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_141d4f460* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_141d4bd70(rootPtr, x, xParent);
            } else {
                done = FUN_141d4c060(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_141d4f460

// @f4 0x141d4f5f0
namespace f4m_141d4f5f0 {
struct TaggedRBNode_141d4f5f0 {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    TaggedRBNode_141d4f5f0* left;
    TaggedRBNode_141d4f5f0* right;
    TaggedRBNode_141d4f5f0** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_141d4f5f0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141d4f5f0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141d4f5f0* p) {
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

extern bool FUN_141d4bf20(TaggedRBNode_141d4f5f0** rootPtr, TaggedRBNode_141d4f5f0*& x, TaggedRBNode_141d4f5f0*& xParent);
extern bool FUN_141d4c210(TaggedRBNode_141d4f5f0** rootPtr, TaggedRBNode_141d4f5f0*& x, TaggedRBNode_141d4f5f0*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_141d4f5f0(TaggedRBNode_141d4f5f0* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_141d4f5f0** rootPtr = node->rootPtr;
    TaggedRBNode_141d4f5f0* x;
    TaggedRBNode_141d4f5f0* xParent;
    TaggedRBNode_141d4f5f0* y = node;
    TaggedRBNode_141d4f5f0* cx;
    TaggedRBNode_141d4f5f0* cp;

    TaggedRBNode_141d4f5f0* left = node->left;
    TaggedRBNode_141d4f5f0* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_141d4f5f0* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_141d4bf20(rootPtr, x, xParent);
            } else {
                done = FUN_141d4c210(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_141d4f5f0

// @f4 0x141d4f790
namespace f4m_141d4f790 {
struct ID3D11Buffer;
namespace {
    class StoreBlockAlloc;
    struct StoreBlock {
        unsigned char activeTreeNode[0x20];
        StoreBlock* left;
        StoreBlock* right;
        StoreBlock** tree;
        uintptr_t parentAndColor;
        StoreBlock* previous;
        StoreBlock* next;
        unsigned int offset;
        unsigned int sizeAndFlags;
        enum { sizeMask = 0x1fffffff, inFreeTree = 0x40000000 };
        StoreBlock* Parent() const {
            return reinterpret_cast<StoreBlock*>(parentAndColor & ~uintptr_t(1));
        }
        void SetParent(StoreBlock* parent) {
            parentAndColor = (parentAndColor & 1) | reinterpret_cast<uintptr_t>(parent);
        }
    };
}
class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        class D3DBufferHeap {
        public:
            void RemoveFreeBlock(StoreBlock* apFreeBlock);
            StoreBlock* pSmallBlockA[16];
            unsigned int SmallBlockFreeeCountA[16], SmallBlockMaxFreeCountA[16];
            StoreBlockAlloc* pStoreBlockAllocator;
            StoreBlock* pFreeList;
            StoreBlock* pActiveList;
            StoreBlock* pLastBlock;
            ID3D11Buffer* pBuffer;
            unsigned int TotalFree, TotalAllocated;
        };
    };
};
extern "C" void FUN_141d4f5f0(StoreBlock*);

// src: PC_PDB_2019 0x141d4f790
void BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::RemoveFreeBlock(StoreBlock* apFreeBlock)
{
    const unsigned int bucket = ((apFreeBlock->sizeAndFlags & StoreBlock::sizeMask) >> 8) - 1;
    if (bucket < 16) {
        StoreBlock* next = apFreeBlock->next;
        if (next == apFreeBlock) {
            pSmallBlockA[bucket] = 0;
        } else {
            next->previous = apFreeBlock->previous;
            apFreeBlock->previous->next = apFreeBlock->next;
            if (pSmallBlockA[bucket] == apFreeBlock)
                pSmallBlockA[bucket] = next;
        }
        --SmallBlockFreeeCountA[bucket];
    } else if (apFreeBlock->sizeAndFlags & StoreBlock::inFreeTree) {
        StoreBlock* next = apFreeBlock->next;
        if (next != apFreeBlock) {
            StoreBlock** root = &pFreeList;

            next->parentAndColor = (apFreeBlock->parentAndColor & 1)
                ? next->parentAndColor | 1 : next->parentAndColor & ~uintptr_t(1);
            StoreBlock* parent = apFreeBlock->Parent();
            next->SetParent(parent);
            if (!parent)
                *root = next;
            else if (parent->left == apFreeBlock)
                parent->left = next;
            else
                parent->right = next;
            next->left = apFreeBlock->left;
            if (next->left)
                next->left->SetParent(next);
            next->right = apFreeBlock->right;
            if (next->right)
                next->right->SetParent(next);
            next->tree = root;
            next->sizeAndFlags |= StoreBlock::inFreeTree;
            next->previous = apFreeBlock->previous;
            apFreeBlock->previous->next = next;
        } else {
            FUN_141d4f5f0(apFreeBlock);
        }
        apFreeBlock->sizeAndFlags &= ~StoreBlock::inFreeTree;
    } else {
        apFreeBlock->next->previous = apFreeBlock->previous;
        apFreeBlock->previous->next = apFreeBlock->next;
    }
}
}   // namespace f4m_141d4f790

// @f4 0x141d4fc20
namespace f4m_141d4fc20 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void FUN_141d4fc20(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d4fc20

// @f4 0x141d4fc50
namespace f4m_141d4fc50 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void FUN_141d4fc50(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d4fc50

// @f4 0x141d4fc80
namespace f4m_141d4fc80 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void FUN_141d4fc80(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d4fc80

// @f4 0x141d4fcb0
namespace f4m_141d4fcb0 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void FUN_141d4fcb0(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d4fcb0

// @f4 0x141d4fce0
namespace f4m_141d4fce0 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void FUN_141d4fce0(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d4fce0

// @f4 0x141d4fd30
namespace f4m_141d4fd30 {
struct Block_141d4fd30
{
    char pad00[0x50];
    uint32_t field50;           // 0x50
    uint32_t sizeAndFlags;      // 0x54
};

struct Request_141d4fd30
{
    void* owner;                // 0x00
    char pad08[0x28];
    uint32_t size;              // 0x30
    char pad34[0x14];
    uint32_t field48;           // 0x48
    char pad4c;
    bool flag4d;                // 0x4d
};

struct Pool_141d4fd30
{
    char pad00[0x120];
    void* current;              // 0x120
    uint32_t limit;             // 0x128

    void FUN_141d4dcc0();
    Block_141d4fd30* FUN_141d4db40(uint32_t size, uint32_t alignment);
    bool FUN_141d4fd30(Request_141d4fd30* req);
};

bool Pool_141d4fd30::FUN_141d4fd30(Request_141d4fd30* req)
{
    bool result = false;
    if (req->size < 0x8000000 && limit >= req->size)
    {
        if (!current)
            FUN_141d4dcc0();
        Block_141d4fd30* block = FUN_141d4db40(req->size, 0x10);
        if (block)
        {
            req->owner = current;
            req->flag4d = true;
            req->size = block->sizeAndFlags & 0x1fffffff;
            req->field48 = block->field50;
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141d4fd30

// @f4 0x141d4fdc0
namespace f4m_141d4fdc0 {
namespace BSGraphics
{
    class Buffer
    {
    public:
        void* pBuffer;
        void* pData;
        Buffer* pNext;
        void* pShaderResource;
        void* pUnorderedAccess;
        void* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        unsigned int SRAcquire;
        unsigned int UAVAcquire;
        unsigned int PendingRequests;
        unsigned int DataOffset;
    };
}

struct StoreBlock
{
    StoreBlock* pLeft;
    StoreBlock* pRight;
    void* unk10[8];
    unsigned int uiOffset;
};

namespace BSD3DResourceCreator
{
    namespace BufferAllocator
    {
        class D3DBufferHeap
        {
        public:
            bool TryFree(BSGraphics::Buffer* apBuffer);
            void FUN_141d4e200(StoreBlock* apBlock);

            StoreBlock* pSmallBlockA[16];
            unsigned int SmallBlockFreeeCountA[16];
            unsigned int SmallBlockMaxFreeCountA[16];
            void* pStoreBlockAllocator;
            StoreBlock* pFreeList;
            StoreBlock* pActiveList;
            StoreBlock* pLastBlock;
            void* pBuffer;
            unsigned int TotalFree;
            unsigned int TotalAllocated;
        };

        // src: PC_PDB_2019 0x141d4fdc0
        bool D3DBufferHeap::TryFree(BSGraphics::Buffer* apBuffer)
        {
            bool bOwned = apBuffer->pBuffer == pBuffer;
            if (bOwned)
            {
                StoreBlock* pNode = pActiveList;
                unsigned int uiKey = apBuffer->DataOffset;
                StoreBlock* pBest = 0;
                unsigned int uiBestKey = 0xFFFFFFFF;
                while (pNode)
                {
                    if (uiBestKey == uiKey)
                        break;
                    unsigned int uiNodeKey = pNode->uiOffset;
                    if (uiNodeKey >= uiKey)
                    {
                        if (uiNodeKey < uiBestKey)
                        {
                            pBest = pNode;
                            uiBestKey = uiNodeKey;
                        }
                    }
                    if (uiKey < uiNodeKey)
                        pNode = pNode->pLeft;
                    else if (uiKey > uiNodeKey)
                        pNode = pNode->pRight;
                }
                if (pBest)
                    FUN_141d4e200(pBest);
            }
            return bOwned;
        }
    }
}
}   // namespace f4m_141d4fdc0

// @f4 0x141d4fe40
namespace f4m_141d4fe40 {
// Creates the renderer's blend states: for each of seven blend modes, without and with alpha-to-coverage, one state
// per colour write mask.

typedef int BOOL;
typedef unsigned int UINT;
typedef unsigned char UINT8;

extern "C" __declspec(dllimport) void __stdcall DebugBreak();

// src: Windows SDK (d3d11.h)
enum D3D11_BLEND
{
    D3D11_BLEND_ZERO = 1,
    D3D11_BLEND_ONE = 2,
    D3D11_BLEND_SRC_ALPHA = 5,
    D3D11_BLEND_INV_SRC_ALPHA = 6,
    D3D11_BLEND_DEST_COLOR = 9,
};

// src: Windows SDK (d3d11.h)
enum D3D11_BLEND_OP
{
    D3D11_BLEND_OP_ADD = 1,
};

// The blend settings of one render target.  src: Windows SDK (d3d11.h)
struct D3D11_RENDER_TARGET_BLEND_DESC
{
    BOOL BlendEnable;             // 00
    D3D11_BLEND SrcBlend;         // 04
    D3D11_BLEND DestBlend;        // 08
    D3D11_BLEND_OP BlendOp;       // 0C
    D3D11_BLEND SrcBlendAlpha;    // 10
    D3D11_BLEND DestBlendAlpha;   // 14
    D3D11_BLEND_OP BlendOpAlpha;  // 18
    UINT8 RenderTargetWriteMask;  // 1C
};

// src: Windows SDK (d3d11.h)
struct D3D11_BLEND_DESC
{
    BOOL AlphaToCoverageEnable;                        // 00
    BOOL IndependentBlendEnable;                       // 04
    D3D11_RENDER_TARGET_BLEND_DESC RenderTarget[8];    // 08
};

struct ID3D11BlendState;

// The start of the Direct3D 11 device interface, up to CreateBlendState.  src: Windows SDK (d3d11.h)
class ID3D11Device
{
public:
    virtual long __stdcall QueryInterface(const void* riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall CreateBuffer(const void* desc, const void* initialData, void** buffer) = 0;
    virtual long __stdcall CreateTexture1D(const void* desc, const void* initialData, void** texture) = 0;
    virtual long __stdcall CreateTexture2D(const void* desc, const void* initialData, void** texture) = 0;
    virtual long __stdcall CreateTexture3D(const void* desc, const void* initialData, void** texture) = 0;
    virtual long __stdcall CreateShaderResourceView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateUnorderedAccessView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateRenderTargetView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateDepthStencilView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateInputLayout(const void* elements, UINT count, const void* bytecode, size_t length,
                                             void** layout) = 0;
    virtual long __stdcall CreateVertexShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateGeometryShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateGeometryShaderWithStreamOutput(const void* bytecode, size_t length,
                                                                const void* entries, UINT entryCount,
                                                                const UINT* strides, UINT strideCount,
                                                                UINT rasterizedStream, void* linkage,
                                                                void** shader) = 0;
    virtual long __stdcall CreatePixelShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateHullShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateDomainShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateComputeShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateClassLinkage(void** linkage) = 0;
    virtual long __stdcall CreateBlendState(const D3D11_BLEND_DESC* desc, ID3D11BlendState** state) = 0;
};

// The renderer's device data; only the device is used here.
struct RendererDevices_141d4fe40
{
    uint8_t unk00[0x48];
    ID3D11Device* device;   // 48
};

extern RendererDevices_141d4fe40* DAT_14609bf80;
extern ID3D11BlendState* DAT_14609cc20[7][2][13];

// Gives the first four render targets the same colour write mask.
static inline void SetWriteMasks(D3D11_BLEND_DESC& desc, UINT8 mask)
{
    desc.RenderTarget[0].RenderTargetWriteMask = mask;
    desc.RenderTarget[1].RenderTargetWriteMask = mask;
    desc.RenderTarget[2].RenderTargetWriteMask = mask;
    desc.RenderTarget[3].RenderTargetWriteMask = mask;
}

void FUN_141d4fe40()
{
    D3D11_BLEND_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    desc.IndependentBlendEnable = false;
    desc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;

    for (UINT mode = 0; mode < 7; ++mode) {
        D3D11_RENDER_TARGET_BLEND_DESC& target = desc.RenderTarget[0];
        switch (mode) {
        case 0:
            target.BlendEnable = false;
            target.SrcBlend = D3D11_BLEND_ONE;
            target.SrcBlendAlpha = D3D11_BLEND_ONE;
            target.DestBlend = D3D11_BLEND_ZERO;
            target.DestBlendAlpha = D3D11_BLEND_ZERO;
            break;
        case 1:
            target.SrcBlend = D3D11_BLEND_SRC_ALPHA;
            target.SrcBlendAlpha = D3D11_BLEND_SRC_ALPHA;
            target.BlendEnable = true;
            target.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
            target.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
            break;
        case 2:
            target.SrcBlend = D3D11_BLEND_SRC_ALPHA;
            target.SrcBlendAlpha = D3D11_BLEND_SRC_ALPHA;
            target.BlendEnable = true;
            target.DestBlend = D3D11_BLEND_ONE;
            target.DestBlendAlpha = D3D11_BLEND_ONE;
            break;
        case 3:
            target.BlendEnable = true;
            target.SrcBlend = D3D11_BLEND_DEST_COLOR;
            target.SrcBlendAlpha = D3D11_BLEND_ONE;
            target.DestBlend = D3D11_BLEND_ZERO;
            target.DestBlendAlpha = D3D11_BLEND_ZERO;
            break;
        case 4:
            target.SrcBlend = D3D11_BLEND_ONE;
            target.SrcBlendAlpha = D3D11_BLEND_ONE;
            target.BlendEnable = true;
            target.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
            target.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
            break;
        case 5:
            target.SrcBlend = D3D11_BLEND_ONE;
            target.SrcBlendAlpha = D3D11_BLEND_ONE;
            target.BlendEnable = true;
            target.DestBlend = D3D11_BLEND_ONE;
            target.DestBlendAlpha = D3D11_BLEND_ONE;
            break;
        case 6:
            desc.IndependentBlendEnable = true;
            target.BlendEnable = true;
            target.SrcBlend = D3D11_BLEND_DEST_COLOR;
            target.SrcBlendAlpha = D3D11_BLEND_ONE;
            target.DestBlend = D3D11_BLEND_ZERO;
            target.DestBlendAlpha = D3D11_BLEND_ZERO;
            for (int i = 1; i < 8; ++i) {
                D3D11_RENDER_TARGET_BLEND_DESC& other = desc.RenderTarget[i];
                other.BlendEnable = true;
                other.SrcBlend = D3D11_BLEND_SRC_ALPHA;
                other.SrcBlendAlpha = D3D11_BLEND_SRC_ALPHA;
                other.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
                other.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
                other.BlendOp = D3D11_BLEND_OP_ADD;
                other.BlendOpAlpha = D3D11_BLEND_OP_ADD;
            }
            break;
        default:
            DebugBreak();
            break;
        }

        for (UINT alphaToCoverage = 0; alphaToCoverage < 2; ++alphaToCoverage) {
            switch (alphaToCoverage) {
            case 0:
                desc.AlphaToCoverageEnable = false;
                break;
            case 1:
                desc.AlphaToCoverageEnable = true;
                break;
            default:
                DebugBreak();
                break;
            }

            for (UINT writeMask = 0; writeMask < 13; ++writeMask) {
                switch (writeMask) {
                case 0: SetWriteMasks(desc, 0); break;
                case 2: SetWriteMasks(desc, 15); break;
                case 1: SetWriteMasks(desc, 7); break;
                case 3: SetWriteMasks(desc, 3); break;
                case 4: SetWriteMasks(desc, 12); break;
                case 5: SetWriteMasks(desc, 1); break;
                case 6: SetWriteMasks(desc, 2); break;
                case 7: SetWriteMasks(desc, 4); break;
                case 8: SetWriteMasks(desc, 8); break;
                case 9:
                case 10:
                case 11:
                case 12:
                    desc.IndependentBlendEnable = true;
                    SetWriteMasks(desc, 7);
                    desc.RenderTarget[writeMask - 9].RenderTargetWriteMask = 8;
                    break;
                default:
                    DebugBreak();
                    break;
                }

                DAT_14609bf80->device->CreateBlendState(&desc, &DAT_14609cc20[mode][alphaToCoverage][writeMask]);
                if (writeMask >= 9 && writeMask <= 12)
                    desc.IndependentBlendEnable = false;
            }
        }

        if (mode == 6)
            desc.IndependentBlendEnable = false;
    }
}
}   // namespace f4m_141d4fe40
