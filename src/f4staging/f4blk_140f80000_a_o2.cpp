// src/f4staging/f4blk_140f80000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x140f8a010
namespace f4m_140f8a010 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c778[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a010(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c778;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a010

// @f4 0x140f8a070
namespace f4m_140f8a070 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c4d8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a070(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c4d8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a070

// @f4 0x140f8a0d0
namespace f4m_140f8a0d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4bf50[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a0d0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4bf50;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a0d0

// @f4 0x140f8a130
namespace f4m_140f8a130 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4bf08[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a130(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4bf08;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a130

// @f4 0x140f8a190
namespace f4m_140f8a190 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4cb38[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a190(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4cb38;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a190

// @f4 0x140f8a1f0
namespace f4m_140f8a1f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c7a8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a1f0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c7a8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a1f0

// @f4 0x140f8a250
namespace f4m_140f8a250 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c8c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a250(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c8c8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a250

// @f4 0x140f8a2b0
namespace f4m_140f8a2b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c040[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a2b0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c040;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a2b0

// @f4 0x140f8a310
namespace f4m_140f8a310 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c5f8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a310(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c5f8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a310

// @f4 0x140f8a370
namespace f4m_140f8a370 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4cb08[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a370(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4cb08;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a370

// @f4 0x140f8a3d0
namespace f4m_140f8a3d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c610[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a3d0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c610;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a3d0

// @f4 0x140f8a430
namespace f4m_140f8a430 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c3e8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a430(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c3e8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a430

// @f4 0x140f8a490
namespace f4m_140f8a490 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4cb80[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a490(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4cb80;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a490

// @f4 0x140f8a4f0
namespace f4m_140f8a4f0 {
// BSTDerivedCreator<SyncEarlyExitHandler,IHandlerFunctor<Actor,BSFixedString>>::Create  // src: PDB 1.10.155
// Allocates a SyncEarlyExitHandler and sets its reference count and vtable.

extern int DAT_1438cce00;     // MemoryManager init fence
extern char DAT_1438cc980[];  // MemoryManager instance buffer
extern void* DAT_142d4cb98;   // SyncEarlyExitHandler vftable

void FUN_141b0f450(char* buffer, int* fence);  // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* FUN_141b0efd0(char* buffer, unsigned int size, void* a3, bool a4);  // MemoryManager::Allocate  // src: PDB 1.10.155

struct Handler
{
    void* vftable;
    int uiRefCount;
};

void* FUN_140f8a4f0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    Handler* result = (Handler*)FUN_141b0efd0(DAT_1438cc980, 0x10u, nullptr, false);
    if (result != nullptr)
    {
        result->uiRefCount = 0;
        result->vftable = &DAT_142d4cb98;
        return result;
    }
    return nullptr;
}
}   // namespace f4m_140f8a4f0

// @f4 0x140f8a550
namespace f4m_140f8a550 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c928[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a550(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c928;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a550

// @f4 0x140f8a5b0
namespace f4m_140f8a5b0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class UncullFurnitureBoneHandler {
public:
    virtual ~UncullFurnitureBoneHandler();
    UncullFurnitureBoneHandler() : referenceCount(0) {}

private:
    uint32_t referenceCount;
};

UncullFurnitureBoneHandler* FUN_140f8a5b0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(UncullFurnitureBoneHandler), 0, false);
    if (storage)
        return new (storage) UncullFurnitureBoneHandler;
    return 0;
}
}   // namespace f4m_140f8a5b0

// @f4 0x140f8a610
namespace f4m_140f8a610 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c988[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a610(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c988;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a610

// @f4 0x140f8a670
namespace f4m_140f8a670 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4cbe0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a670(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4cbe0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a670

// @f4 0x140f8a6d0
namespace f4m_140f8a6d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4ca30[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a6d0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4ca30;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a6d0

// @f4 0x140f8a730
namespace f4m_140f8a730 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d4ca18[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct UseStimpakHandler
{
    const void* vtable;
    uint32_t state;

    UseStimpakHandler()
    {
        state = 0;
        vtable = DAT_142d4ca18;
    }
};

UseStimpakHandler* FUN_140f8a730()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(UseStimpakHandler), 0, false);
    return new (storage) UseStimpakHandler;
}
}   // namespace f4m_140f8a730

// @f4 0x140f8a790
namespace f4m_140f8a790 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4bf68[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a790(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4bf68;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a790

// @f4 0x140f8a7f0
namespace f4m_140f8a7f0 {
// A voice-spell handler created through the type's factory.  src: RTTI (class key)
class VoiceSpellFireHandler {
public:
    VoiceSpellFireHandler();
    virtual void destroy();

    uint32_t flags;   // 0x08
};

inline VoiceSpellFireHandler::VoiceSpellFireHandler() : flags(0) {}

extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* heap, const void* level);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, uint32_t flags);

// Allocates a block from the engine heap (the debug check reports an unexpected heap state first).  src: reasoned name
inline void* AllocBlock(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

// Factory entry for the voice-spell fire handler.  src: RTTI (??_7VoiceSpellFireHandler@@6B@)
VoiceSpellFireHandler* createFireHandler()
{
    VoiceSpellFireHandler* handler = (VoiceSpellFireHandler*)AllocBlock(sizeof(VoiceSpellFireHandler));
    if (handler) {
        ::new (handler) VoiceSpellFireHandler();
        return handler;
    }
    return 0;
}
}   // namespace f4m_140f8a7f0

// @f4 0x140f8a850
namespace f4m_140f8a850 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4cad8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a850(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4cad8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a850

// @f4 0x140f8a8b0
namespace f4m_140f8a8b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4bf80[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a8b0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4bf80;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a8b0

// @f4 0x140f8a910
namespace f4m_140f8a910 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4bf98[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a910(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4bf98;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a910

// @f4 0x140f8a970
namespace f4m_140f8a970 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4caf0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a970(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4caf0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a970

// @f4 0x140f8a9d0
namespace f4m_140f8a9d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4bfb0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8a9d0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4bfb0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8a9d0

// @f4 0x140f8aa30
namespace f4m_140f8aa30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c760[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8aa30(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c760;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8aa30

// @f4 0x140f8aa90
namespace f4m_140f8aa90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4bfc8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8aa90(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4bfc8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8aa90

// @f4 0x140f8aaf0
namespace f4m_140f8aaf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4be78[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8aaf0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4be78;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8aaf0

// @f4 0x140f8ab50
namespace f4m_140f8ab50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c748[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f8ab50(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c748;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f8ab50

// @f4 0x140f8abb0
namespace f4m_140f8abb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ActionActivateDoneHandler;

class Actor;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8abb0

// @f4 0x140f8abd0
namespace f4m_140f8abd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AddRagdollHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8abd0

// @f4 0x140f8abf0
namespace f4m_140f8abf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AlertStateChangeHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AlertStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AlertStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8abf0

// @f4 0x140f8ac10
namespace f4m_140f8ac10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AllowRotationHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ac10

// @f4 0x140f8ac30
namespace f4m_140f8ac30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimatedCameraDeltaStartHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ac30

// @f4 0x140f8ac50
namespace f4m_140f8ac50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimatedCameraEndHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ac50

// @f4 0x140f8ac70
namespace f4m_140f8ac70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimatedCameraStartHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ac70

// @f4 0x140f8ac90
namespace f4m_140f8ac90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimationDrivenHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ac90

// @f4 0x140f8acb0
namespace f4m_140f8acb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimationObjectDrawHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8acb0

// @f4 0x140f8acd0
namespace f4m_140f8acd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimationObjectLoadHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8acd0

// @f4 0x140f8acf0
namespace f4m_140f8acf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnticipateAttackHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8acf0

// @f4 0x140f8ad10
namespace f4m_140f8ad10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class ArrowAttachHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ad10

// @f4 0x140f8ad30
namespace f4m_140f8ad30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class ArrowDetachHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ad30

// @f4 0x140f8ad50
namespace f4m_140f8ad50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttachReferenceHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ad50

// @f4 0x140f8ad70
namespace f4m_140f8ad70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler0;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ad70

// @f4 0x140f8ad90
namespace f4m_140f8ad90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler1;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ad90

// @f4 0x140f8adb0
namespace f4m_140f8adb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler2;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8adb0

// @f4 0x140f8add0
namespace f4m_140f8add0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler3;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8add0

// @f4 0x140f8adf0
namespace f4m_140f8adf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler4;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8adf0

// @f4 0x140f8ae10
namespace f4m_140f8ae10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ae10

// @f4 0x140f8ae30
namespace f4m_140f8ae30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStopHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ae30

// @f4 0x140f8ae50
namespace f4m_140f8ae50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackWinEndHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ae50

// @f4 0x140f8ae70
namespace f4m_140f8ae70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackWinStartHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ae70

// @f4 0x140f8ae90
namespace f4m_140f8ae90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundFadeHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ae90

// @f4 0x140f8aeb0
namespace f4m_140f8aeb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundPauseHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8aeb0

// @f4 0x140f8aed0
namespace f4m_140f8aed0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundResumeHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8aed0

// @f4 0x140f8aef0
namespace f4m_140f8aef0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundStopHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8aef0

// @f4 0x140f8af10
namespace f4m_140f8af10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BedEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8af10

// @f4 0x140f8af30
namespace f4m_140f8af30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BedFurnitureExitHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8af30

// @f4 0x140f8af50
namespace f4m_140f8af50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowDrawnHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8af50

// @f4 0x140f8af70
namespace f4m_140f8af70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowReleaseHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8af70

// @f4 0x140f8af90
namespace f4m_140f8af90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowZoomStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8af90

// @f4 0x140f8afb0
namespace f4m_140f8afb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowZoomStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8afb0

// @f4 0x140f8afd0
namespace f4m_140f8afd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CameraOverrideStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8afd0

// @f4 0x140f8aff0
namespace f4m_140f8aff0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CameraOverrideStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8aff0
