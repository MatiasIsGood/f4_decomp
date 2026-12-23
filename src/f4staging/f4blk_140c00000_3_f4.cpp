// src/f4staging/f4blk_140c00000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140c03860
namespace f4m_140c03860 {
class HandleManager;
class BGSKeyword;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (BGSLocation: TESForm at 0; only the function used here)
class BGSLocation : public TESForm
{
public:
    // src: PC_PDB_2019 0x14037f0b0
    BGSLocation* FindLocationWithKeyword(const BGSKeyword* apKeyword);
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040eff0
    BGSLocation* GetCurrentLocation() const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (holds the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    BSScopedHandleRef() {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (namespace Workshop; only the functions used here)
namespace Workshop
{
    // src: PC_PDB_2019 0x1401f5800
    TESObjectREFR* GetWorkshop(TESObjectREFR& arRef);
    // src: PC_PDB_2019 0x1401f2ce0
    bool IsWorkshopActi(const TESObjectREFR& arRef);
    // src: PC_PDB_2019 0x1401f65e0
    const BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>& QAllWorkshopsArray();
}

// src: reasoned name (the null reference handle)
extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;
// src: reasoned name (the keyword that marks the workshop location of a settlement)
extern BGSKeyword* DAT_1458dffb0;

// src: PC_PDB_2019 (IUIMessageData, the base of menu messages; 0x18 bytes)
// src: modding-community layout (the members)
class IUIMessageData
{
public:
    virtual ~IUIMessageData();  // 00

    void* menuName;             // 08
    uint32_t type;              // 10
};

namespace nsWS_Caravan
{
    // src: PC_PDB_2019 (nsWS_Caravan::MessageData; only the members used here)
    class MessageData : public IUIMessageData
    {
    public:
        BSPointerHandle<TESObjectREFR> hScriptRef;  // 18
    };

    template <class F>
    void ForEachValidWorkshop(MessageData& arData, F arFunc);
}

// src: PC_PDB_2019 (the closure handed to ForEachValidWorkshop; its captures are not used here)
// src: reasoned name (two captures: a closure of more than eight bytes is passed by address)
struct lambda_830a8caa0c7b4d97ea59150812389743
{
    void* pFirstCapture;
    void* pSecondCapture;
};

// src: PC_PDB_2019 (the closure that tests one workshop and hands a valid one on; it captures by reference)
struct lambda_48aeedab92ba05d92af2b3787a010dd6
{
    nsWS_Caravan::MessageData& arData;
    BGSLocation*& pNPCAssignedWSLoc;
    BSPointerHandle<TESObjectREFR>& arhComparisonWorkshop;
    lambda_830a8caa0c7b4d97ea59150812389743& arFunc;
    NiPointer<TESObjectREFR>& spscriptNPCRef;
};

// src: PC_PDB_2019 0x140c02750 (<lambda_48aeedab92ba05d92af2b3787a010dd6>::operator())
int FUN_140c02750(const lambda_48aeedab92ba05d92af2b3787a010dd6* apLambda,
    const BSPointerHandle<TESObjectREFR>* aphWorkshop);

// Hands every workshop that is valid for the caravan message to the function, until it asks to stop.
// src: PC_PDB_2019 0x140c03860
template <>
void nsWS_Caravan::ForEachValidWorkshop<lambda_830a8caa0c7b4d97ea59150812389743>(MessageData& arData,
    lambda_830a8caa0c7b4d97ea59150812389743 arFunc)
{
    // Look up the reference the script named.
    BSPointerHandle<TESObjectREFR> arhComparisonWorkshop = DAT_1438cce04;
    BSScopedHandleRef<TESObjectREFR> spscriptNPCRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arData.hScriptRef, spscriptNPCRef);

    // Find the workshop location the reference is assigned to.
    TESObjectREFR* pWorkshop = spscriptNPCRef ? Workshop::GetWorkshop(*spscriptNPCRef) : 0;
    BGSLocation* pNPCAssignedWSLoc = 0;
    if (pWorkshop && pWorkshop->GetCurrentLocation())
        pNPCAssignedWSLoc = pWorkshop->GetCurrentLocation()->FindLocationWithKeyword(DAT_1458dffb0);

    lambda_48aeedab92ba05d92af2b3787a010dd6 lambda = { arData, pNPCAssignedWSLoc, arhComparisonWorkshop, arFunc,
        spscriptNPCRef };

    // A workshop itself is compared against its own handle.
    if (Workshop::IsWorkshopActi(*spscriptNPCRef))
        arhComparisonWorkshop = arData.hScriptRef;

    // Test every workshop of the game until the test asks to stop.
    const BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>& rWorkshops = Workshop::QAllWorkshopsArray();
    // Q14: begin and end are each written as a conditional on the count; setting both inside one if on the count
    // keeps fewer saved registers and is 14 bytes shorter.
    const BSPointerHandle<TESObjectREFR>* it =
        rWorkshops.size == 0 ? 0 : static_cast<const BSPointerHandle<TESObjectREFR>*>(rWorkshops.data);
    const BSPointerHandle<TESObjectREFR>* itEnd = rWorkshops.size == 0 ? 0
        : static_cast<const BSPointerHandle<TESObjectREFR>*>(rWorkshops.data) + rWorkshops.size;
    while (it != itEnd) {
        if (FUN_140c02750(&lambda, it) != BSContainer::kContinue)
            break;
        ++it;
    }
}
}   // namespace f4m_140c03860

// @f4 0x140c03f60
namespace f4m_140c03f60 {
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
class Workshop_CaravanMenu : public IMenu {
public:
    // Workshop_CaravanMenu::Workshop_CaravanMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    Workshop_CaravanMenu* FUN_140c00ab0(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pWorkshop_CaravanMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a Workshop_CaravanMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<Workshop_CaravanMenu, &g_pWorkshop_CaravanMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x148);  // sizeof(Workshop_CaravanMenu)
    if (memory) {
        return static_cast<Workshop_CaravanMenu*>(memory)->FUN_140c00ab0(message);
    }
    return 0;
}
}   // namespace f4m_140c03f60
