// src/f4staging/f4blk_141300000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141307000
namespace f4m_141307000 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_141307000(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 48;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_141307000

// @f4 0x141307050
namespace f4m_141307050 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_141307050(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 96;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_141307050

// @f4 0x1413070a0
namespace f4m_1413070a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1413070a0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1413070a0

// @f4 0x1413070f0
namespace f4m_1413070f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1413070f0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 48;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1413070f0

// @f4 0x141307140
namespace f4m_141307140 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_141307140(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 96;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_141307140

// @f4 0x141307210
namespace f4m_141307210 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141307210(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141307210

// @f4 0x141307260
namespace f4m_141307260 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141307260(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141307260

// @f4 0x1413072b0
namespace f4m_1413072b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_1413072b0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_1413072b0

// @f4 0x141307300
namespace f4m_141307300 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141307300(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141307300

// @f4 0x141307350
namespace f4m_141307350 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141307350(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141307350

// @f4 0x1413073a0
namespace f4m_1413073a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_1413073a0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_1413073a0

// @f4 0x141307560
namespace f4m_141307560 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141307560(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141307560

// @f4 0x1413075b0
namespace f4m_1413075b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413075b0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413075b0

// @f4 0x141307600
namespace f4m_141307600 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_141307600(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_141307600

// @f4 0x141307630
namespace f4m_141307630 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_141307630(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_141307630

// @f4 0x141307660
namespace f4m_141307660 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct TerminalMenuItemRunEvent;
struct TESPackageEvent;
struct TESPerkEntryRunEvent;
struct TESQuestStageEvent;
struct TESSceneActionEvent;
struct TESSceneEvent;
struct TESScenePhaseEvent;
struct TESTopicInfoEvent;

template <class Event>
class __declspec(novtable) BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const Event* event, void* source) = 0;
};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        volatile long refCount;     // 0x08
    };
}

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer& operator=(T* p)
    {
        T* old = ptr;
        if (p != old)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            ptr = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
    T* ptr;
};

namespace GameScript
{
    class FragmentSystem;
    class HandlePolicy;
    class FragmentEventHandler;
}

class GameVM
{
public:
    char pad00[0xb0];
    BSScript::IVirtualMachine* pImpl;           // 0xb0
    char padb8[0x1e0 - 0xb8];
    char kHandlePolicy[0x368 - 0x1e0];          // 0x1e0
    char kFragmentSystem[1];                    // 0x368
};
extern GameVM* DAT_1458d3308;       // GameVM* pinstanceS
extern GameScript::FragmentEventHandler* DAT_145adcc80;    // FragmentEventHandler* pinstanceS

template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { DAT_145adcc80 = static_cast<T*>(this); }
    char pad;
};

namespace GameScript
{
    class FragmentEventHandler
        : public BSTEventSink<TerminalMenuItemRunEvent>,
          public BSTEventSink<TESPackageEvent>,
          public BSTEventSink<TESPerkEntryRunEvent>,
          public BSTEventSink<TESQuestStageEvent>,
          public BSTEventSink<TESSceneActionEvent>,
          public BSTEventSink<TESSceneEvent>,
          public BSTEventSink<TESScenePhaseEvent>,
          public BSTEventSink<TESTopicInfoEvent>,
          public BSTSingletonSDM<FragmentEventHandler>
    {
    public:
        FragmentEventHandler(GameVM* apGameVM);
        virtual void ProcessEvent(const TerminalMenuItemRunEvent* event, void* source);
        virtual void ProcessEvent(const TESPackageEvent* event, void* source);
        virtual void ProcessEvent(const TESPerkEntryRunEvent* event, void* source);
        virtual void ProcessEvent(const TESQuestStageEvent* event, void* source);
        virtual void ProcessEvent(const TESSceneActionEvent* event, void* source);
        virtual void ProcessEvent(const TESSceneEvent* event, void* source);
        virtual void ProcessEvent(const TESScenePhaseEvent* event, void* source);
        virtual void ProcessEvent(const TESTopicInfoEvent* event, void* source);

        GameVM& rGameVM;                            // 0x48
        FragmentSystem& rFragmentSystem;            // 0x50
        HandlePolicy& rHandlePolicy;                // 0x58
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 0x60
    };

    // src: PC_PDB_2019 0x141307660
    FragmentEventHandler::FragmentEventHandler(GameVM* apGameVM)
        : rGameVM(*apGameVM),
          rFragmentSystem(*(FragmentSystem*)apGameVM->kFragmentSystem),
          rHandlePolicy(*(HandlePolicy*)apGameVM->kHandlePolicy)
    {
        spVM = DAT_1458d3308->pImpl;
    }
}
}   // namespace f4m_141307660

// @f4 0x141307720
namespace f4m_141307720 {
extern char DAT_142d8ee98[];
extern char DAT_142d8eeb0[];
extern char DAT_142d8eec8[];
extern char DAT_142d8eee0[];
extern char DAT_142d8eef8[];
extern char DAT_142d8ef10[];
extern char DAT_142d8ef28[];
extern char DAT_142d8ef40[];
extern char DAT_142d8ef58[];
extern char DAT_142d8ef70[];
extern char DAT_142d8ef88[];
extern char DAT_142d8efa0[];
extern char DAT_142d8efb8[];
extern char DAT_142d8efd0[];
extern char DAT_142d8efe8[];
extern char DAT_142d8f000[];
extern char* DAT_145adcc80;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141307720(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d8ef58;
    *reinterpret_cast<char**>((arg0 + 0x8)) = DAT_142d8ef70;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d8ef88;
    *reinterpret_cast<char**>((arg0 + 0x18)) = DAT_142d8efa0;
    *reinterpret_cast<char**>((arg0 + 0x20)) = DAT_142d8efb8;
    *reinterpret_cast<char**>((arg0 + 0x28)) = DAT_142d8efd0;
    *reinterpret_cast<char**>((arg0 + 0x30)) = DAT_142d8efe8;
    *reinterpret_cast<char**>((arg0 + 0x38)) = DAT_142d8f000;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x60));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>((arg0 + 0x38)) = DAT_142d8ef40;
    *reinterpret_cast<char**>((arg0 + 0x30)) = DAT_142d8ef28;
    *reinterpret_cast<char**>((arg0 + 0x28)) = DAT_142d8ef10;
    *reinterpret_cast<char**>((arg0 + 0x20)) = DAT_142d8eef8;
    *reinterpret_cast<char**>((arg0 + 0x18)) = DAT_142d8eee0;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d8eec8;
    *reinterpret_cast<char**>((arg0 + 0x8)) = DAT_142d8eeb0;
    *reinterpret_cast<char**>(arg0) = DAT_142d8ee98;
    DAT_145adcc80 = 0;
}
}   // namespace f4m_141307720

// @f4 0x141307810
namespace f4m_141307810 {
struct Obj_141307810 {
    char b0[8];
    char m8[8];
    char m10[8];
    char m18[8];
    char m20[8];
    char m28[8];
    char m30[8];
    char m38[8];
};

void FUN_140436bd0(void* p) throw();
void FUN_140436ca0(void* p) throw();
void FUN_140436f00(void* p) throw();
void FUN_140437230(void* p) throw();
void FUN_1404372f0(void* p) throw();
void FUN_1404373c0(void* p) throw();
void FUN_140434840(void* p) throw();
void* FUN_140437810(void* p) throw();

void* FUN_141307810(Obj_141307810* self) {
    FUN_140436bd0(self ? self->m8 : 0);
    FUN_140436ca0(self ? self->m10 : 0);
    FUN_140436f00(self ? self->m18 : 0);
    FUN_140437230(self ? self->m28 : 0);
    FUN_1404372f0(self ? self->m20 : 0);
    FUN_1404373c0(self ? self->m30 : 0);
    FUN_140434840(self);
    return FUN_140437810(self ? self->m38 : 0);
}
}   // namespace f4m_141307810

// @f4 0x1413078b0
namespace f4m_1413078b0 {
extern "C" void FUN_140436c00(void* self);
extern "C" void FUN_140436cd0(void* self);
extern "C" void FUN_140436f30(void* self);
extern "C" void FUN_140437260(void* self);
extern "C" void FUN_140437320(void* self);
extern "C" void FUN_1404373f0(void* self);
extern "C" void FUN_140434870(void* self);
extern "C" void FUN_140437840(void* self);

struct Cls_1413078b0 {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10[8];
    uint8_t unk18[8];
    uint8_t unk20[8];
    uint8_t unk28[8];
    uint8_t unk30[8];
    uint8_t unk38[8];
};

extern "C" void FUN_1413078b0(Cls_1413078b0* self)
{
    void* rcx;
    if (self != nullptr) {
        rcx = self->unk08;
    } else {
        rcx = nullptr;
    }
    FUN_140436c00(rcx);

    if (self != nullptr) {
        rcx = self->unk10;
    } else {
        rcx = nullptr;
    }
    FUN_140436cd0(rcx);

    if (self != nullptr) {
        rcx = self->unk18;
    } else {
        rcx = nullptr;
    }
    FUN_140436f30(rcx);

    if (self != nullptr) {
        rcx = self->unk28;
    } else {
        rcx = nullptr;
    }
    FUN_140437260(rcx);

    if (self != nullptr) {
        rcx = self->unk20;
    } else {
        rcx = nullptr;
    }
    FUN_140437320(rcx);

    if (self != nullptr) {
        rcx = self->unk30;
    } else {
        rcx = nullptr;
    }
    FUN_1404373f0(rcx);

    FUN_140434870(self);

    void* rdi;
    if (self != nullptr) {
        rdi = self->unk38;
    } else {
        rdi = nullptr;
    }
    FUN_140437840(rdi);
}
}   // namespace f4m_1413078b0
