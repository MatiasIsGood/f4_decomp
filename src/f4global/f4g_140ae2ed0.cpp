#include "f4_common.h"
#include <memory>

// src: PC_PDB_2019 0x140ae2ed0
// Queues one HUD message. The message is built out of the HUD heap (the
// thread-local heap selector picks it for the scope of the call) and handed to
// the message queue as an owned pointer.

extern unsigned int DAT_1438cce00;
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern class UIMessageQueue* DAT_1458d0ac8;

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;                    // 0x00
};

class BSFixedStringCS
{
public:
    BSFixedStringCS();

    void* pData;                    // 0x00
};

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_TYPE_ZERO = 0
};

// The memory manager and its allocation entry point; the manager initialises
// itself on the first allocation.
class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abZero);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);

    friend void* operator new(size_t uiSize);
};

extern MemoryManager DAT_1438cc980;

inline void* operator new(size_t uiSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(uiSize, 0, false);
}

// Selects the thread's heap for the duration of a scope; the previous heap id
// is put back when the scope ends.
class ThreadScrapHeapScope
{
public:
    explicit ThreadScrapHeapScope(unsigned int auiHeapID) : m_uiSavedHeapID(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiHeapID;
    }
    ~ThreadScrapHeapScope()
    {
        DAT_146a8c9c0 = m_uiSavedHeapID;
    }

private:
    unsigned int m_uiSavedHeapID;
};

// The base of everything the message queue carries: a virtual object with two
// bookkeeping words after its vftable.
class UIMessage
{
public:
    virtual ~UIMessage();

    void* pUnk08;                   // 0x08
    void* pUnk10;                   // 0x10
};

// One HUD message: the message type name, the sound to play, the text and the
// flag the caller passed.
class HUDData : public UIMessage
{
public:
    HUDData();
    virtual ~HUDData();

    BSFixedString strType;          // 0x18
    unsigned int uiPriority;        // 0x20
    BSFixedStringCS strSound;       // 0x28
    BSFixedString strText;          // 0x30
    unsigned int uiFlags;           // 0x38
    bool bFlag;                     // 0x3c
    void* pUnk40;                   // 0x40
    unsigned int uiUnk48;           // 0x48
};

class UIMessageQueue
{
public:
    static UIMessageQueue* GetSingleton()
    {
        return DAT_1458d0ac8;
    }

    // UIMessageQueue::AddMessage<HUDData> in the original; the shared headers
    // do not declare it yet.
    void FUN_140ae3520(const BSFixedString& arName, UI_MESSAGE_TYPE aeType,
                       std::unique_ptr<HUDData>&& apMessage);
};

namespace InterfaceStrings
{
    const BSFixedString& QHUDMenu();
}

namespace
{

void GenerateHUDMessage(const BSFixedString& arType, bool abFlag,
                        const BSFixedString& arFixedString)
{
    ThreadScrapHeapScope l_heapScope(0x42);

    if (UIMessageQueue::GetSingleton())
    {
        HUDData* phudData = new HUDData();
        std::unique_ptr<HUDData> spHudData(phudData);

        phudData->strType = arType;
        phudData->bFlag = abFlag;
        phudData->strText = arFixedString;

        UIMessageQueue::GetSingleton()->FUN_140ae3520(
            InterfaceStrings::QHUDMenu(), UI_MESSAGE_TYPE_ZERO,
            std::move(spHudData));
    }
}

}
