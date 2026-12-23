// src/f4staging/f4blk_1412a0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412a6680
namespace f4m_1412a6680 {
extern uint8_t DAT_142d8b718[];
extern uint8_t DAT_142d1ff08[];

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apVal, void* apData);
            };

            ObjectInterface* pObjectInterface;
            uint32_t Type;
            uint32_t uiPad;
            void* mValue;

            bool IsManagedValue() const
            {
                return (Type & VTC_ManagedBit) != 0;
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue);
                pObjectInterface = 0;
            }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = 0;
            }
        };
    }
}

struct BNetCallbackFuncBase
{
    void* pVtable;

    ~BNetCallbackFuncBase()
    {
        pVtable = DAT_142d1ff08;
    }
};

// src: PC_PDB_2019 0x1412a6680
struct MainMenuBNetCallbackFuncImpl : public BNetCallbackFuncBase
{
    Scaleform::GFx::Value m_callbackValue;

    ~MainMenuBNetCallbackFuncImpl();
};

// src: PC_PDB_2019 0x1412a6680
MainMenuBNetCallbackFuncImpl::~MainMenuBNetCallbackFuncImpl()
{
    pVtable = DAT_142d8b718;
}
}   // namespace f4m_1412a6680

// @f4 0x1412a6bc0
namespace f4m_1412a6bc0 {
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
class MainMenu : public IMenu {
public:
    // MainMenu::MainMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    MainMenu* FUN_14129ff30(UIMessage& message);
};

// src: reasoned (the other menus' factories use g_p<Menu>Name)
extern char* g_pMainMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a MainMenu.  src: reasoned (the TMenuFactory shape; it constructs a MainMenu)
template <>
IMenu* TMenuFactory<MainMenu, &g_pMainMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x3E8);  // sizeof(MainMenu)
    if (memory) {
        return static_cast<MainMenu*>(memory)->FUN_14129ff30(message);
    }
    return 0;
}
}   // namespace f4m_1412a6bc0
