// src/f4staging/f4blk_141b80000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>

// @f4 0x141b82040
namespace f4m_141b82040 {
struct S_Node_141b82040 {
    S_Node_141b82040* m_o00;
    void* m_o08;
    uint32_t m_o10;
};

struct S_141b82040 {
    uint64_t m_o00;
    uint64_t m_o08;
    uint32_t m_o10;
    BSSpinLock m_o14;
    uint32_t m_o1c;
    uint64_t m_o20;
    S_Node_141b82040* m_o28;
    S_Node_141b82040* m_o30;
};

struct LockGuard_141b82040 {
    BSSpinLock* m_target;
    LockGuard_141b82040(BSSpinLock* target) : m_target(target) {
        m_target->Lock(nullptr);
    }
    ~LockGuard_141b82040() {
        if (m_target) {
            m_target->Unlock();
        }
    }
};

extern void FUN_141b826c0(S_141b82040* a1, void* a2, uint32_t a3);

void FUN_141b82040(S_141b82040* a1) {
    if (!a1->m_o28) {
        return;
    }
    LockGuard_141b82040 guard(&a1->m_o14);
    S_Node_141b82040* node = a1->m_o28;
    a1->m_o28 = nullptr;
    while (node) {
        S_Node_141b82040* next = node->m_o00;
        node->m_o00 = a1->m_o30;
        a1->m_o30 = node;
        FUN_141b826c0(a1, node->m_o08, node->m_o10);
        node = next;
    }
}
}   // namespace f4m_141b82040

// @f4 0x141b826c0
namespace f4m_141b826c0 {
struct Val {
    virtual void V0();
    virtual int32_t V8();
    uint8_t m08;
};

struct Node {
    Node() : next(0), val(0), prio((uint32_t)-1) {}
    Node* next;
    Val* val;
    uint32_t prio;
};

struct Obj {
    uint64_t m00[2];
    uint32_t m10;
    BSSpinLock lock;
    uint32_t m1C;
    Node* head;
    Node* tail;
    Node* freeList;
};

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" Node* FUN_141b0efd0(void* a, uint32_t sz, uint32_t align, uint32_t f);

void FUN_141b826c0(Obj* self, Val* val, uint32_t prio) {
    BSAutoLock<BSSpinLock> g(self->lock);
    Node** prev = &self->head;
    Node* found = 0;
    Node* cur = self->head;
    while (cur && cur->prio < prio) {
        if (cur->val == val) {
            found = cur;
            *prev = cur->next;
        } else {
            prev = &cur->next;
        }
        cur = *prev;
    }
    Node** insertPos = prev;
    if (!found) {
        while (!found) {
            cur = *prev;
            if (!cur) {
                break;
            }
            if (cur->val == val) {
                found = cur;
                *prev = cur->next;
            } else {
                prev = &cur->next;
            }
        }
        if (!found) {
            found = self->freeList;
            if (found) {
                self->freeList = found->next;
            } else {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                Node* mem = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, 0);
                found = mem ? new (mem) Node() : 0;
            }
            if (!found) {
                return;
            }
        }
    }
    if (!val->m08) {
        if (!val->V8()) {
            val->m08 = 1;
        } else {
            insertPos = &self->tail;
        }
    }
    found->val = val;
    found->prio = prio;
    found->next = *insertPos;
    *insertPos = found;
}
}   // namespace f4m_141b826c0
