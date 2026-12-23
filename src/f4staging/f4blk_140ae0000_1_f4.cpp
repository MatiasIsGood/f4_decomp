// src/f4staging/f4blk_140ae0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140ae1380
namespace f4m_140ae1380 {
class TESBoundObject;
class ExtraDataList;

class BGSInventoryItem {
public:
    static const char* GetDisplayFullName(TESBoundObject& arObject, const ExtraDataList& arExtra);
};

class BSFixedStringCS {
public:
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();

    const char* pData;
};

struct HUDInventoryChangeMessageEvent {
    TESBoundObject* pObject;
    BSFixedStringCS DisplayName;
    unsigned int uiCount;
    unsigned int uiType;

private:
    static bool MatchesDisplayName(const HUDInventoryChangeMessageEvent& arA, const HUDInventoryChangeMessageEvent& arB);
    friend class ScopedHUDInventoryChangeMessageHelper;
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(Data.cLocal) : Data.pHeap; }

    unsigned int uiCapacity;
    union {
        void* pHeap;
        char cLocal[N];
    } Data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& arElement);
    T& operator[](unsigned int aIndex) { return static_cast<T*>(this->QBuffer())[aIndex]; }

    template <class Compare>
    int GetIndex(const T& value, Compare equal) {
        int found = -1;
        const unsigned int count = this->size;
        for (unsigned int i = 0; i < count && found == -1; ++i) {
            if (equal((*this)[i], value)) {
                found = i;
            }
        }
        return found;
    }
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

class ScopedHUDInventoryChangeMessageHelper {
public:
    void HandleRemoveFromStack(const ExtraDataList& arExtra, unsigned int aNumRemoved);

    TESBoundObject* pBoundObject;
    BSTSmallArray<HUDInventoryChangeMessageEvent, 4> RemoveItemDataA;
};

// src: PC_PDB_2019 0x140ae1380
void ScopedHUDInventoryChangeMessageHelper::HandleRemoveFromStack(const ExtraDataList& arExtra, unsigned int aNumRemoved)
{
    if (aNumRemoved) {
        const char* name = BGSInventoryItem::GetDisplayFullName(*pBoundObject, arExtra);
        HUDInventoryChangeMessageEvent newData = {pBoundObject, name, aNumRemoved, 1};
        int iFound = RemoveItemDataA.GetIndex(newData, HUDInventoryChangeMessageEvent::MatchesDisplayName);
        if (iFound == -1) {
            RemoveItemDataA.Add(newData);
        } else {
            RemoveItemDataA[iFound].uiCount += aNumRemoved;
        }
    }
}
}   // namespace f4m_140ae1380

// @f4 0x140ae1890
namespace f4m_140ae1890 {
// src: PDB 1.10.155

extern "C" void* DAT_142d08be0[];
extern "C" void* DAT_142c496c8[];

class BSFixedStringCS {
public:
    const char* s;
    BSFixedStringCS(const BSFixedStringCS& o);
};

struct HUDInventoryChangeMessageEvent {
    uint64_t f00;
    BSFixedStringCS name;
    uint32_t f10;
    uint32_t f14;
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[SIZE];
    } storage;
    __forceinline uint32_t GetCapacity() const { return capacity & 0x7fffffffu; }
    __forceinline void* GetData() { return (capacity & 0x80000000u) ? static_cast<void*>(storage.local) : storage.heap; }
};

struct LocalFunctor_140ae1890 {
    void* vftable;
    BSTSmallArrayHeapAllocator<96>* allocator;
    __forceinline LocalFunctor_140ae1890(BSTSmallArrayHeapAllocator<96>* a) : vftable(DAT_142d08be0), allocator(a) {}
    __forceinline ~LocalFunctor_140ae1890() { vftable = DAT_142c496c8; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_140ae1890(const T& item);
};

template <>
uint32_t BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::Add_140ae1890(const HUDInventoryChangeMessageEvent& item) {
    uint32_t idx;
    {
        LocalFunctor_140ae1890 func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), GetCapacity(), sizeof(HUDInventoryChangeMessageEvent));
    }
    if (idx != 0xffffffffu) {
        ::new (static_cast<HUDInventoryChangeMessageEvent*>(GetData()) + idx) HUDInventoryChangeMessageEvent(item);
    }
    return idx;
}
}   // namespace f4m_140ae1890

// @f4 0x140ae1e90
namespace f4m_140ae1e90 {
struct OwnerData_140ae26e0;

// src: PC_PDB_2019 0x140ae1e90
struct BSFixedString {
    void* data;                 
    ~BSFixedString();
};

struct Output_140ae1e90 {
    BSFixedString first;     
    BSFixedString second;    
    uint64_t unk10;          
    uint64_t unk18;          
};

extern OwnerData_140ae26e0* DAT_1458cec18;
extern "C" {
    extern uint8_t* DAT_145a620d8;
    extern uint8_t DAT_145a62150;
}

void* FUN_140a2df00(Output_140ae1e90* output, void* arg1, void* arg2, uint8_t arg3, uint8_t arg4, uint8_t zero);
uint8_t* FUN_140a4a710(uint8_t* context, uint8_t* source);
void FUN_140ae48b0(uint8_t* target, void* value);

void FUN_140ae1e90(void* arg1, void* arg2, uint8_t arg3, uint8_t arg4)
{
    Output_140ae1e90 output;
    void* value = FUN_140a2df00(&output, arg1, arg2, arg3, arg4, 0);
    uint8_t* instance = DAT_145a620d8;
    if (!instance) {
        instance = FUN_140a4a710(&DAT_145a62150, (*reinterpret_cast<uint8_t**>(&DAT_1458cec18)) + 0x10);
        DAT_145a620d8 = instance;
    }
    FUN_140ae48b0(instance + 0x10, value);
}
}   // namespace f4m_140ae1e90

// @f4 0x140ae1f10
namespace f4m_140ae1f10 {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void FUN_14204cb90(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* DAT_1458d0ac8;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QHUDMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& FUN_14204b4f0();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace SendHUDMessage {

// Asks the HUDMenu to open.  src: modding community (Buffout 4 PDB)
void ShowHUD()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->FUN_14204cb90(InterfaceStrings::FUN_14204b4f0(), kShow);
}
}
}   // namespace f4m_140ae1f10

// @f4 0x140ae1f80
namespace f4m_140ae1f80 {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void FUN_14204cb90(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* DAT_1458d0ac8;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QHUDMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& FUN_14204b4f0();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace SendHUDMessage {

// Asks the HUDMenu to close.  src: modding community (Buffout 4 PDB)
void CloseHUD()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->FUN_14204cb90(InterfaceStrings::FUN_14204b4f0(), kHide);
}
}
}   // namespace f4m_140ae1f80
