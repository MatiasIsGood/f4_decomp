// src/f4staging/f4blk_140780000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140784410
namespace f4m_140784410 {
struct _140784410_Node {
    float f00;
    float f04;
    uint8_t pad08[0x40];
    _140784410_Node* parent;
    _140784410_Node** prev;
    _140784410_Node* next;
};

struct _140784410_SmallArray {
    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        _140784410_Node** heapData;
        _140784410_Node* inlineData[3];
    };
    uint32_t size;

    _140784410_Node** Data() {
        return (capacityFlags & 0x80000000u) ? inlineData : heapData;
    }
    void Clear() {
        if (Data()) {
            size = 0;
        }
    }
};

struct _140784410_SearchCtx {
    virtual void V0() = 0;
    virtual void GetNeighbors(_140784410_Node* n, _140784410_SmallArray* out) = 0;
    virtual bool IsGoal(_140784410_Node* n) = 0;

    uint8_t pad08[0x60];
    uint8_t bucketState68[8];
    _140784410_Node* buckets[20];
    _140784410_Node* bestNode;
    _140784410_Node* curNode;
    uint8_t pad120[0x18];
    _140784410_SmallArray arr;

    bool AdvanceSearch_140784410();
};

extern "C" void FUN_140783e20(void* ctx, _140784410_Node* n);

// Advances one search step over neighbors and selects the next open node.
// src: reasoned name
bool _140784410_SearchCtx::AdvanceSearch_140784410() {
    if (IsGoal(curNode)) {
        bestNode = curNode;
        curNode = 0;
        return true;
    }
    arr.Clear();
    GetNeighbors(curNode, &arr);
    for (uint32_t i = 0; i < arr.size; ++i) {
        _140784410_Node* n = arr.Data()[i];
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
        _140784410_Node* cur = curNode;
        if (cur->f00 > f0) {
            n->f00 = cur->f00;
        }
        cur = curNode;
        if (cur->parent == n) {
            curNode = 0;
            break;
        }
        n->parent = cur;
        FUN_140783e20(bucketState68, n);
        if (f1 < bestNode->f04) {
            bestNode = n;
        }
    }
    _140784410_Node* next = 0;
    uint32_t i = 0;
    _140784410_Node** b = buckets;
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
}   // namespace f4m_140784410
