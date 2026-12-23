// src/f4staging/f4blk_142740000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142743070
namespace f4m_142743070 {
// src: PC_PDB_2019 0x142743070

struct RingQueue {
    uint8_t u00[0x1000];
    volatile uint32_t head;
    uint8_t u1004[0xfc];
    volatile uint32_t tail;

    int size() const {
        uint32_t t = tail;
        uint32_t h = head;
        int32_t hb = static_cast<uint8_t>(h);
        int32_t tb = static_cast<uint8_t>(t);
        if (tb >= hb) {
            return static_cast<uint32_t>(tb - hb);
        }
        return static_cast<uint32_t>(tb - hb + 0x100);
    }
};

struct QueueHolder {
    uint8_t u00[0x1c80];
    RingQueue* q;
};

struct CountHolder {
    uint8_t u00[0x10];
    uint32_t count;
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

namespace BSScript {
namespace Internal {
struct VirtualMachine {
    uint8_t u00[0x240];
    BSSpinLock lock4;
    uint8_t u248[0x82b8 - 0x248];
    uint32_t dw82b8;
    uint8_t u82bc[0xbd30 - 0x82bc];
    BSSpinLock lock3;
    QueueHolder* pbd38;
    CountHolder* pbd40;
    QueueHolder* pbd48;
    CountHolder* pbd50;
    BSSpinLock lock2;
    uint8_t ubd60[0xc];
    uint32_t dwbd6c;
    uint32_t dwbd70;
    uint8_t ubd74[0x28];
    uint32_t dwbd9c;
    uint32_t dwbda0;
    uint8_t ubda4[0x20];
    BSSpinLock lock1;
    uint8_t ubdcc[0x24];
    uint32_t dwbdf0;

    bool AllStacksFrozen() const;
};

bool VirtualMachine::AllStacksFrozen() const {
    LockGuard g1(const_cast<BSSpinLock*>(&lock1));
    LockGuard g2(const_cast<BSSpinLock*>(&lock2));
    LockGuard g3(const_cast<BSSpinLock*>(&lock3));
    LockGuard g4(const_cast<BSSpinLock*>(&lock4));

    uint32_t c1 = pbd38->q->size();
    uint32_t c2 = pbd40->count;
    uint32_t c3 = pbd48->q->size();
    uint32_t frozen = pbd50->count - dwbda0 + dwbdf0 + dwbd9c + dw82b8 + c3;
    return (frozen + c1 + c2) >= (dwbd6c - dwbd70);
}
}
}
}   // namespace f4m_142743070

// @f4 0x142743240
namespace f4m_142743240 {
// src: PC_PDB_2019 0x142743240

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSScript {
namespace Internal {
class VirtualMachine;
struct FunctionMessage {
    FunctionMessage& operator=(const FunctionMessage& arkOther);

    uint32_t eType;
    void* pStack;
    void* pFuncQuery;
};
}
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    friend class BSScript::Internal::VirtualMachine;
public:
    // Destroys every item and frees the block.
    void ClearAndFree()
    {
        if (Allocator::data) {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

    // Copies the last item out and removes it.
    void Pop(T& arItem)
    {
        arItem = static_cast<T*>(Allocator::data)[size - 1];
        DestructItems(size - 1, 1);
        --size;
    }

private:
    void DestructItems(uint32_t auiStart, uint32_t auiCount);
};

// A message queue; TryPop takes the oldest message if there is one.
template <class T>
class BSTCommonLLMessageQueue {
public:
    virtual ~BSTCommonLLMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    unsigned char unknown8[0x20];
};

namespace BSScript {
namespace Internal {
class VirtualMachine {
private:
    bool PopNextFunctionMessage(FunctionMessage& arkMessage);

    unsigned char unknown0[0x8260];
    BSTCommonLLMessageQueue<FunctionMessage> kFuncMsgQueue;                    // 0x8260
    BSTArray<FunctionMessage, BSTArrayHeapAllocator> kOverflowFuncMsgArray;    // 0x8288
    BSTArray<void*, BSTArrayHeapAllocator> VMTaskA;                            // 0x82a0
    uint32_t uiWaitingFunctionMessages;                                        // 0x82b8
};

bool VirtualMachine::PopNextFunctionMessage(FunctionMessage& arkMessage)
{
    MemoryContextScope Context(0x12);
    bool bResult = kFuncMsgQueue.TryPop(arkMessage);
    if (!bResult) {
        if (kOverflowFuncMsgArray.size > 0) {
            bResult = true;
            kOverflowFuncMsgArray.Pop(arkMessage);
            if (kOverflowFuncMsgArray.size == 0) {
                kOverflowFuncMsgArray.ClearAndFree();
            }
        }
    }
    if (bResult) {
        --uiWaitingFunctionMessages;
    }
    return bResult;
}
}
}
}   // namespace f4m_142743240
