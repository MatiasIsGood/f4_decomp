// src/f4staging/f4blk_141b00000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x141b0b120
namespace f4m_141b0b120 {
typedef void* HANDLE;
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE hSemaphore, long lReleaseCount, long* lpPreviousCount);


extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, uint32_t* apState);  // MemoryManager::UpdateInitState

class BSSemaphore {
public:
    void Signal(long aiCount = 1) { ReleaseSemaphore(hSemaphore, aiCount, nullptr); }

    HANDLE hSemaphore;
};

class BSTListHeapAllocator;

template <class T, class Allocator>
class BSTList {
public:
    bool AddBack(const T& arItem);

    void* pHead;
};

class BSCompanionConnection {
public:
    enum MESSAGE_TYPE : uint8_t {  // values not needed here
    };

    class BSCompanionMessage {
    public:
        uint8_t* pMessage;
        uint64_t uiSize;
        MESSAGE_TYPE eType;
        bool bOwnsMessage;
    };

    virtual ~BSCompanionConnection();

    void QueueMessage(const uint8_t* apMessage, uint64_t aSize, MESSAGE_TYPE aType);

    uint8_t KeepAliveReceiveTimer[0x10];  // +0x08: BSPrecisionTimer
    BSSpinLock SendQueueLock;  // +0x18
    BSTList<BSCompanionMessage, BSTListHeapAllocator> SendQueue;  // +0x20
    BSSpinLock ReceptionQueueLock;  // +0x28
    void* ReceptionQueue;  // +0x30: BSTList<Json::Value, BSTListHeapAllocator>
    BSSemaphore SendSemaphore;  // +0x38
};

// src: PC_PDB_2019 0x141b0b120
void BSCompanionConnection::QueueMessage(const uint8_t* apMessage, uint64_t aSize, MESSAGE_TYPE aType)
{
    uint8_t* pBuffer = nullptr;
    if (aSize != 0 && apMessage != nullptr) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        pBuffer = static_cast<uint8_t*>(DAT_1438cc980.Allocate(aSize, 0, false));
        memcpy_s(pBuffer, aSize, apMessage, aSize);
    }
    {
        BSAutoLock<BSSpinLock> kAutoLock(SendQueueLock);
        BSCompanionMessage kMessage = { pBuffer, aSize, aType, true };
        SendQueue.AddBack(kMessage);
    }
    SendSemaphore.Signal();
}
}   // namespace f4m_141b0b120

// @f4 0x141b0b750
namespace f4m_141b0b750 {
class BSTListHeapAllocator {};

template <class T>
struct BSTListNode {
    BSTListNode* next;
    BSTListNode* prev;
    T data;
};

template <class T, class Alloc>
struct BSTList {
    BSTListNode<T>* head;
    void RemoveFirst();
};

struct MemoryManager {
    friend struct BSCompanionConnection;
    void Deallocate(void* p, bool b);
protected:
    static void UpdateInitState(char* p, unsigned int* fence);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

struct BSCompanionConnection {
    class BSCompanionMessage {
    public:
        const unsigned char* pData;
        uint64_t uiSize;
        unsigned char type;
        bool bFreeData;
    };

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void SendData(unsigned char* data, uint64_t size) = 0;

    unsigned char KeepAliveReceiveTimer[0x10];
    BSSpinLock SendQueueLock;
    BSTList<BSCompanionMessage, BSTListHeapAllocator> SendQueue;
    unsigned char unused[0x18];
    unsigned char* pSendMessageHeader;
    unsigned char tail[0x58];

private:
    bool IsSendQueueEmpty();
    void Send();
};

// The five-byte send header: a four-byte length followed by the message type.
inline void WriteMessageHeader(unsigned char* header, uint32_t size, unsigned char type)
{
    header[4] = type;
    uint32_t length = size;
    memcpy_s(header, 5, &length, sizeof(length));
}

// src: PC_PDB_2019 0x141b0b750
void BSCompanionConnection::Send()
{
    if (IsSendQueueEmpty())
        return;

    BSCompanionMessage message;
    {
        BSAutoLock<BSSpinLock> lock(SendQueueLock);
        message = SendQueue.head->next->data;
        SendQueue.RemoveFirst();
    }

    unsigned char* header = pSendMessageHeader;
    uint32_t length = static_cast<uint32_t>(message.uiSize);
    WriteMessageHeader(header, length, message.type);
    SendData(pSendMessageHeader, 5);

    if (message.uiSize)
        SendData(const_cast<unsigned char*>(message.pData), message.uiSize);

    if (message.bFreeData) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        DAT_1438cc980.Deallocate(const_cast<unsigned char*>(message.pData), false);
    }
}
}   // namespace f4m_141b0b750
