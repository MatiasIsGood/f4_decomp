// src/f4staging/f4blk_141250000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x14125b370
namespace f4m_14125b370 {
void FUN_142110390(void*, const char*, int);

void FUN_14125b370(void* apArg1)
{
    FUN_142110390(apArg1, "executeCommand", 0);
    FUN_142110390(apArg1, "onHideComplete", 1);
}
}   // namespace f4m_14125b370

// @f4 0x14125bb30
namespace f4m_14125bb30 {
struct MemoryManager;
struct MessageQueue;
struct FixedString;

struct ConsoleMessage
{
    typedef void (*Delete)(ConsoleMessage*, uint32_t);

    const void* dispatch;
    const char* menuName;
    uint32_t messageType;
    uint32_t messageFlags;
    uint32_t action;
    const char* commandText;
    uint32_t commandId;
    void* commandContext;

    ConsoleMessage* Initialize();
    void Destroy();
};

extern const void* const DAT_142c9c148[];
extern MessageQueue* DAT_1458d0ac8;
extern bool DAT_145adb418;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern __declspec(thread) int32_t DAT_146a8c9c0;

const FixedString* FUN_14204aad0();
void FUN_14204cb90(MessageQueue* queue, const FixedString* menu, uint32_t type);
void FUN_14053c6c0(MessageQueue* queue, const FixedString* menu, uint32_t type,
                   ConsoleMessage** message);
void FUN_1420502b0(ConsoleMessage* message);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline ConsoleMessage* ConsoleMessage::Initialize()
{
    FUN_1420502b0(this);
    action = 5;
    dispatch = DAT_142c9c148;
    commandText = 0;
    commandId = 0;
    commandContext = 0;
    return this;
}

inline void ConsoleMessage::Destroy()
{
    static_cast<const Delete*>(dispatch)[0](this, 1);
}

inline void* AllocateMessage(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t replacement)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = replacement;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

void FUN_14125bb30(const uint32_t* commandId)
{
    AllocationContextScope scope;
    const bool initialized = DAT_145adb418;
    scope.Enter(0x42);

    if (!initialized)
    {
        MessageQueue* queue = DAT_1458d0ac8;
        FUN_14204cb90(queue, FUN_14204aad0(), 1);
        queue = DAT_1458d0ac8;
        FUN_14204cb90(queue, FUN_14204aad0(), 3);
        DAT_145adb418 = true;
    }

    ConsoleMessage* storage = static_cast<ConsoleMessage*>(AllocateMessage(sizeof(ConsoleMessage)));
    ConsoleMessage* command = storage ? storage->Initialize() : 0;
    command->action = 1;
    const uint32_t id = *commandId;
    ConsoleMessage* message = command;
    command->commandId = id;
    MessageQueue* queue = DAT_1458d0ac8;
    FUN_14053c6c0(queue, FUN_14204aad0(), 0, &message);
    if (message)
        message->Destroy();

    scope.Leave();
}
}   // namespace f4m_14125bb30

// @f4 0x14125bc80
namespace f4m_14125bc80 {
extern void* DAT_145adb408;

void FUN_14125bc80(void* rcx)
{
    DAT_145adb408 = rcx;
}
}   // namespace f4m_14125bc80

// @f4 0x14125bc90
namespace f4m_14125bc90 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>: the untyped handle as its base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        this->uiBits = arHandle.uiBits;
        return *this;
    }
};

class TESObjectREFR;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The test the pick list's clean-up applies to each handle (a lambda in the game; it holds no state).
struct PickRefNotActorTest
{
    PickRefNotActorTest() {}
};

// RemoveAllEqual<BSPointerHandle<TESObjectREFR>, lambda, BSTArrayHeapAllocator, int>: removes the handles whose test result equals the value
void FUN_141260c10(BSTArray<BSPointerHandle<TESObjectREFR> >& arArray, const int& aiValue, const PickRefNotActorTest& arTest) throw();

extern BSTArray<BSPointerHandle<TESObjectREFR> > DAT_145adb488;   // the references the console can pick
extern BSPointerHandle<TESObjectREFR> DAT_145adb4a8;               // the currently picked reference

// src: PC_PDB_2019 (Console)
class Console
{
public:
    static void CalculateConsolePickRefs() throw();
    static void SetTargetREFR(BSPointerHandle<TESObjectREFR> ahRef) throw();
    static BSPointerHandle<TESObjectREFR> PickNextRef(bool abActorsOnly);
};

// Picks the console reference after the current one (wrapping to the first; actors only when asked) and makes it the
// target.
// src: PC_PDB_2019 0x14125bc90
BSPointerHandle<TESObjectREFR> Console::PickNextRef(bool abActorsOnly)
{
    CalculateConsolePickRefs();
    unsigned int uiNext = 0;
    if (abActorsOnly)
        FUN_141260c10(DAT_145adb488, 0, PickRefNotActorTest());
    const unsigned int uiSize = DAT_145adb488.size;
    BSPointerHandle<TESObjectREFR> hPicked;
    if (uiSize)
    {
        const BSPointerHandle<TESObjectREFR>* pHandles = static_cast<const BSPointerHandle<TESObjectREFR>*>(DAT_145adb488.data);
        unsigned int uiCurrent = (unsigned int)-1;
        for (unsigned int i = 0; i < uiSize && uiCurrent == (unsigned int)-1; ++i)
        {
            if (pHandles[i].uiBits == DAT_145adb4a8.uiBits)
                uiCurrent = i;
        }
        if (uiCurrent < uiSize - 1)
            uiNext = uiCurrent + 1;
        hPicked = pHandles[uiNext];
        SetTargetREFR(hPicked);
    }
    return hPicked;
}
}   // namespace f4m_14125bc90

// @f4 0x14125bde0
namespace f4m_14125bde0 {
extern "C" void* DAT_1458d0ac8;
extern "C" uint8_t DAT_145adb418;
extern "C" void* FUN_14204aad0();
extern "C" void FUN_14204cb90(void* a, void* b, uint32_t c);

extern "C" void FUN_14125bde0()
{
    if (DAT_145adb418 != 0) {
        return;
    }
    void* rbx = DAT_1458d0ac8;
    void* rax = FUN_14204aad0();
    FUN_14204cb90(rbx, rax, 1);
    rbx = DAT_1458d0ac8;
    rax = FUN_14204aad0();
    FUN_14204cb90(rbx, rax, 3);
    DAT_145adb418 = 1;
}
}   // namespace f4m_14125bde0

// @f4 0x14125be50
namespace f4m_14125be50 {
// Does nothing (an empty override or callback).
void FUN_14125be50()
{
}
}   // namespace f4m_14125be50

// @f4 0x14125be60
namespace f4m_14125be60 {
// src: PC_PDB_2019 0x14125be60
extern "C" void FUN_14125e120(uint32_t unused);
extern "C" void FUN_141b0f450(void* buffer, void* fence);
extern "C" void* FUN_141b0efd0(void* buffer, uint64_t size, uint32_t align, bool zero);
extern "C" void* FUN_1404e7c90(void* self);
extern void* DAT_145adb510;
extern void* DAT_145adb520;
extern uint32_t DAT_145adb528;
extern uint32_t DAT_1438cce00;
extern void* DAT_1438cc980;
extern void* DAT_145adb420;
extern uint8_t DAT_142d85bf8[];

void FUN_14125be60()
{
    FUN_14125e120(0);
    if (!DAT_145adb510) {
        DAT_145adb528 = 0xffffffff;
        DAT_145adb520 = (void*)DAT_142d85bf8;
        DAT_145adb510 = &DAT_145adb520;
    }
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* p = FUN_141b0efd0(&DAT_1438cc980, 1, 0, false);
    DAT_145adb420 = p ? FUN_1404e7c90(p) : nullptr;
}
}   // namespace f4m_14125be60

// @f4 0x14125bf00
namespace f4m_14125bf00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1404e7ca0(char*);
extern char DAT_142d85bf8[];
extern char* DAT_145adb410;
extern char* DAT_145adb420;
extern char* DAT_145adb510;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14125bf00()
{
    char* value1 = DAT_145adb410;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*)>(value1))[3](value1);
    }
    char* value4 = DAT_145adb510;
    if (value4 != 0) {
        *reinterpret_cast<char**>(value4) = DAT_142d85bf8;
        DAT_145adb510 = 0;
    }
    char* value5 = DAT_145adb420;
    if (value5 != 0) {
        FUN_1404e7ca0(value5);
        int value7 = DAT_1438cce00;
        if (value7 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
    }
}
}   // namespace f4m_14125bf00

// @f4 0x14125bf90
namespace f4m_14125bf90 {
extern void* DAT_145a5fa60;
extern void* DAT_145adb510;
void FUN_141b2d300(void*, void*);

void FUN_14125bf90()
{
    FUN_141b2d300(DAT_145a5fa60, DAT_145adb510);
}
}   // namespace f4m_14125bf90

// @f4 0x14125bfb0
namespace f4m_14125bfb0 {
extern void* DAT_145adb410;

void* FUN_14125bfb0()
{
    return DAT_145adb410;
}
}   // namespace f4m_14125bfb0
