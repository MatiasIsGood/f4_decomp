// src/f4staging/f4blk_1424f0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424fe150
namespace f4m_1424fe150 {
struct _1424fe150_Node {
    float f00;
    float f04;
    uint8_t pad08[0x18];
    _1424fe150_Node* parent;
    _1424fe150_Node** prev;
    _1424fe150_Node* next;
};

struct _1424fe150_SmallArray {
    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        _1424fe150_Node** heapData;
        _1424fe150_Node* inlineData[22];
    };
    uint32_t size;

    _1424fe150_Node** Data() {
        return (capacityFlags & 0x80000000u) ? inlineData : heapData;
    }
    void Clear() {
        if (Data()) {
            size = 0;
        }
    }
};

struct _1424fe150_SearchCtx {
    virtual void V0() = 0;
    virtual void GetNeighbors(_1424fe150_Node* n, _1424fe150_SmallArray* out) = 0;
    virtual bool IsGoal(_1424fe150_Node* n) = 0;

    uint8_t pad08[0x60];
    uint8_t bucketState68[8];
    _1424fe150_Node* buckets[20];
    _1424fe150_Node* bestNode;
    _1424fe150_Node* curNode;
    uint8_t pad120[0x18];
    _1424fe150_SmallArray arr;

    bool AdvanceSearch_1424fe150();
};

extern "C" void FUN_1424fdd60(void* ctx, _1424fe150_Node* n);

// Advances one search step over neighbors and selects the next open node.
// src: reasoned name
bool _1424fe150_SearchCtx::AdvanceSearch_1424fe150() {
    if (IsGoal(curNode)) {
        bestNode = curNode;
        curNode = 0;
        return true;
    }
    arr.Clear();
    GetNeighbors(curNode, &arr);
    for (uint32_t i = 0; i < arr.size; ++i) {
        _1424fe150_Node* n = arr.Data()[i];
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
        _1424fe150_Node* cur = curNode;
        if (cur->f00 > f0) {
            n->f00 = cur->f00;
        }
        cur = curNode;
        if (cur->parent == n) {
            curNode = 0;
            break;
        }
        n->parent = cur;
        FUN_1424fdd60(bucketState68, n);
        if (f1 < bestNode->f04) {
            bestNode = n;
        }
    }
    _1424fe150_Node* next = 0;
    uint32_t i = 0;
    _1424fe150_Node** b = buckets;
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
}   // namespace f4m_1424fe150
