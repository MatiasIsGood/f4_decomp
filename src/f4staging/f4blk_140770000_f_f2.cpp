// src/f4staging/f4blk_140770000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14077f100
namespace f4m_14077f100 {
struct _14077f100_Node {
    float f00;
    float f04;
    uint8_t pad08[0x38];
    _14077f100_Node* parent;
    _14077f100_Node** prev;
    _14077f100_Node* next;
};

struct _14077f100_SmallArray {
    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        _14077f100_Node** heapData;
        _14077f100_Node* inlineData;
    };
    uint32_t size;

    _14077f100_Node** Data() {
        return (capacityFlags & 0x80000000u) ? &inlineData : heapData;
    }
    void Clear() {
        if (Data()) {
            size = 0;
        }
    }
};

struct _14077f100_SearchCtx {
    virtual void V0() = 0;
    virtual void GetNeighbors(_14077f100_Node* n, _14077f100_SmallArray* out) = 0;
    virtual bool IsGoal(_14077f100_Node* n) = 0;

    uint8_t pad08[0x60];
    uint8_t bucketState68[8];
    _14077f100_Node* buckets[20];
    _14077f100_Node* bestNode;
    _14077f100_Node* curNode;
    uint8_t pad120[0x18];
    _14077f100_SmallArray arr;

    bool AdvanceSearch_14077f100();
};

extern "C" void FUN_14077ed10(void* ctx, _14077f100_Node* n);

// Advances one search step over neighbors and selects the next open node.
// src: reasoned name
bool _14077f100_SearchCtx::AdvanceSearch_14077f100() {
    if (IsGoal(curNode)) {
        bestNode = curNode;
        curNode = 0;
        return true;
    }
    arr.Clear();
    GetNeighbors(curNode, &arr);
    for (uint32_t i = 0; i < arr.size; ++i) {
        _14077f100_Node* n = arr.Data()[i];
        float f0 = n->f00;
        float f1 = n->f04;
        if (n->prev) {
            *n->prev = n->next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        n->prev = 0;
        n->next = 0;
        _14077f100_Node* cur = curNode;
        if (cur->f00 > f0) {
            n->f00 = cur->f00;
        }
        cur = curNode;
        if (cur->parent == n) {
            curNode = 0;
            break;
        }
        n->parent = cur;
        FUN_14077ed10(bucketState68, n);
        if (f1 < bestNode->f04) {
            bestNode = n;
        }
    }
    _14077f100_Node* next = 0;
    uint32_t i = 0;
    _14077f100_Node** b = buckets;
    for (; i < 20; ++i, ++b) {
        if (*b) {
            next = *b;
            if (next->next) {
                next->next->prev = b;
                *b = (*b)->next;
            } else {
                *b = 0;
            }
            next->prev = 0;
            next->next = 0;
            break;
        }
    }
    curNode = next;
    return false;
}
}   // namespace f4m_14077f100
