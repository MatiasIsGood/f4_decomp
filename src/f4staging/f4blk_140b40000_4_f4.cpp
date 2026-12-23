// src/f4staging/f4blk_140b40000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140b44460
namespace f4m_140b44460 {
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    const char* data;
};

enum UI_MESSAGE_TYPE { UI_MESSAGE_1 = 1, UI_MESSAGE_3 = 3 };

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
extern UIMessageQueue* DAT_1458d0ac8;

struct MemoryContextGuard {
    uint32_t previous;
    MemoryContextGuard(uint32_t c) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextGuard() { DAT_146a8c9c0 = previous; }
};

class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char acButtonPressed) = 0;
    uint32_t refCount;
};

namespace LooksMenuUtils {
class ExitConfirmCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char acButtonPressed);
    bool* pChangesCanceled;
};

// src: PC_PDB_2019 0x140b44460
void ExitConfirmCallback::operator()(char acButtonPressed)
{
    MemoryContextGuard guard(0x42);
    if (pChangesCanceled)
        *pChangesCanceled = acButtonPressed != 0;
    if ((acButtonPressed == 1 && !pChangesCanceled) || acButtonPressed == 2) {
        UIMessageQueue* queue = DAT_1458d0ac8;
        queue->AddMessage(BSFixedString("LooksMenu"), UI_MESSAGE_1);
    } else {
        UIMessageQueue* queue = DAT_1458d0ac8;
        queue->AddMessage(BSFixedString("LooksMenu"), UI_MESSAGE_3);
    }
}
}
}   // namespace f4m_140b44460

// @f4 0x140b44bd0
namespace f4m_140b44bd0 {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* DAT_146577eb0;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class LooksMenu : public IMenu {
public:
    // LooksMenu::LooksMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    LooksMenu* FUN_140b3c330(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pLooksMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a LooksMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<LooksMenu, &g_pLooksMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x218);  // sizeof(LooksMenu)
    if (memory) {
        return static_cast<LooksMenu*>(memory)->FUN_140b3c330(message);
    }
    return 0;
}
}   // namespace f4m_140b44bd0
