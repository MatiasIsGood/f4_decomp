// src/f4staging/f4blk_140be0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140be4600
namespace f4m_140be4600 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

class UIMessage {
public:
    virtual ~UIMessage();
    uint8_t pad08[0x10];
};

class IUIMessageData : public UIMessage {
public:
    virtual ~IUIMessageData() {}
};

extern "C" void FUN_141b10fc0(BSTArrayBase*);

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlags;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t localBuf[0x40];
    };
    __forceinline void* GetData() {
        return (capacityAndFlags & 0x80000000) ? static_cast<void*>(localBuf) : heapPtr;
    }
};

struct SmallArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
    ~SmallArray() {
        if (GetData()) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

struct __declspec(novtable) DerivedMsg : IUIMessageData {
    ~DerivedMsg();
    BSFixedString str18;
    uint64_t pad20;
    SmallArray arr28;
};

DerivedMsg::~DerivedMsg() {}
}   // namespace f4m_140be4600
