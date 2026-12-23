// src/f4staging/f4blk_141260000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <string.h>
#include <memory>

// @f4 0x1412620c0
namespace f4m_1412620c0 {
struct Half_FUN_1404e16f0
{
    ~Half_FUN_1404e16f0();
    char data[0x80];
};

// An array element made of two halves, each with its own destructor.
struct Element_1412620c0
{
    Half_FUN_1404e16f0 first;   // 0x00
    Half_FUN_1404e16f0 second;  // 0x80
};

struct ElementArray_1412620c0 : public BSTArrayHeapAllocator
{
    void FUN_1412620c0(bool freeMemory);

    BSTArrayBase base;          // 0x10
};

// Destroys every element and empties the array, also freeing the block when freeMemory is set.
void ElementArray_1412620c0::FUN_1412620c0(bool freeMemory)
{
    Element_1412620c0* items = (Element_1412620c0*)data;
    if (items)
    {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            items[i].~Element_1412620c0();
        if (freeMemory)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1412620c0

// @f4 0x141262220
namespace f4m_141262220 {
class TESForm {
public:
    void SetTemporary();
};

class Script;
extern void FUN_1404e1670(Script*);
class TESQuest;
extern TESQuest* DAT_145adb408;
class Script : public TESForm {
    unsigned char scriptState[0x58];
public:
    TESQuest* parentQuest;
    unsigned char runtimeState[0x20];
    Script() { FUN_1404e1670(this); }
};

struct ConsoleCommand {
    Script command;
    Script result;
    ConsoleCommand() {
        command.SetTemporary();
        result.SetTemporary();
        command.parentQuest = DAT_145adb408;
        result.parentQuest = DAT_145adb408;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141262220
void BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    ConsoleCommand* next = static_cast<ConsoleCommand*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ConsoleCommand;
}
}   // namespace f4m_141262220

// @f4 0x141262380
namespace f4m_141262380 {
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
class Console : public IMenu {
public:
    // Console::Console(UIMessage&)  // src: modding community (Buffout 4 PDB)
    Console* FUN_14125a720(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pConsoleName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a Console.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<Console, &g_pConsoleName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0xF0);  // sizeof(Console)
    if (memory) {
        return static_cast<Console*>(memory)->FUN_14125a720(message);
    }
    return 0;
}
}   // namespace f4m_141262380

// @f4 0x141262f50
namespace f4m_141262f50 {
class BSFixedString;
class DynamicMemoryManagementPol;

template <class T, int N, class Pol> class BSStringT {
public:
  bool Set(const T *apString, unsigned __int64 auiMaxLen);
  BSStringT &operator+=(const T *apString);
  const T *c_str() const { return pString ? pString : ""; }
  unsigned int Length() const { return sLen == 0xffff ? (unsigned int)strlen(pString) : sLen; }

  T *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

enum UI_MESSAGE_TYPE { UI_MESSAGE_UPDATE = 0 };

class UIMessage {
public:
  virtual ~UIMessage();
  void *menu;
  UI_MESSAGE_TYPE type;
};
class IUIMessageData : public UIMessage {};
class ConsoleData : public IUIMessageData {
public:
  int eDataType;
};

class UIMessageDataFactory {
public:
  template <class T> static std::unique_ptr<T> CreateT();
};

class UIMessageQueue {
public:
  template <class T> void AddMessage(const BSFixedString &arMenu, UI_MESSAGE_TYPE aeType, std::unique_ptr<T> &aspMessage);
};
extern UIMessageQueue *DAT_1458d0ac8;

namespace InterfaceStrings {
const BSFixedString &QConsole();
}

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

extern BSSpinLock DAT_145adb540;

class ConsoleLog {
public:
  void AddString(const char *apString);

  void *singleton;
  BSStringT<char, -1, DynamicMemoryManagementPol> Buffer;
  bool bUseConsoleOverlay;
};

// src: PC_PDB_2019 0x141262f50
void ConsoleLog::AddString(const char *apString)
{
  BSAutoLock<BSSpinLock> lock(DAT_145adb540);
  MemoryContext context(0x42);
  if (apString && *apString) {
    if (!Buffer.sLen) {
      std::unique_ptr<ConsoleData> pdata = UIMessageDataFactory::CreateT<ConsoleData>();
      pdata->eDataType = 0;
      UIMessageQueue *pQueue = DAT_1458d0ac8;
      pQueue->AddMessage(InterfaceStrings::QConsole(), UI_MESSAGE_UPDATE, pdata);
    }
    unsigned int uiLen = (unsigned int)strlen(apString);
    if (uiLen) {
      unsigned int uiTotal = Buffer.Length() + uiLen;
      if (uiTotal < 0xfffe) {
        if (uiTotal >= Buffer.sMaxLen)
          Buffer.Set(Buffer.c_str(), uiTotal * 2);
        Buffer += apString;
      }
    }
  }
}
}   // namespace f4m_141262f50
