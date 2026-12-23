// src/f4staging/f4blk_140f80000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x140f88030
namespace f4m_140f88030 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c0e8;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f88030 {
    void* vtbl;
    int refcount;
};

Handler140f88030* FUN_140f88030()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f88030* p = (Handler140f88030*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c0e8;
        return p;
    }
    return p;
}
}   // namespace f4m_140f88030

// @f4 0x140f88090
namespace f4m_140f88090 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c2c8;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f88090 {
    void* vtbl;
    int refcount;
};

Handler140f88090* FUN_140f88090()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f88090* p = (Handler140f88090*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c2c8;
        return p;
    }
    return p;
}
}   // namespace f4m_140f88090

// @f4 0x140f880f0
namespace f4m_140f880f0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c2e0;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f880f0 {
    void* vtbl;
    int refcount;
};

Handler140f880f0* FUN_140f880f0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f880f0* p = (Handler140f880f0*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c2e0;
        return p;
    }
    return p;
}
}   // namespace f4m_140f880f0

// @f4 0x140f88150
namespace f4m_140f88150 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct __declspec(novtable) CameraInputHandler
{
    virtual ~CameraInputHandler() throw();
    uint32_t flags;

    CameraInputHandler() throw() : flags(0) {}
};

class BowZoomStartHandler : public CameraInputHandler
{
public:
    virtual ~BowZoomStartHandler() throw();
};

BowZoomStartHandler* FUN_140f88150()
{
    void* memory = Allocate(sizeof(BowZoomStartHandler));
    return memory ? new (memory) BowZoomStartHandler : 0;
}
}   // namespace f4m_140f88150

// @f4 0x140f881b0
namespace f4m_140f881b0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c340;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f881b0 {
    void* vtbl;
    int refcount;
};

Handler140f881b0* FUN_140f881b0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f881b0* p = (Handler140f881b0*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c340;
        return p;
    }
    return p;
}
}   // namespace f4m_140f881b0

// @f4 0x140f88210
namespace f4m_140f88210 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4bfe0;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f88210 {
    void* vtbl;
    int refcount;
};

Handler140f88210* FUN_140f88210()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f88210* p = (Handler140f88210*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4bfe0;
        return p;
    }
    return p;
}
}   // namespace f4m_140f88210

// @f4 0x140f88270
namespace f4m_140f88270 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4bff8;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f88270 {
    void* vtbl;
    int refcount;
};

Handler140f88270* FUN_140f88270()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f88270* p = (Handler140f88270*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4bff8;
        return p;
    }
    return p;
}
}   // namespace f4m_140f88270

// @f4 0x140f882d0
namespace f4m_140f882d0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c418;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f882d0 {
    void* vtbl;
    int refcount;
};

Handler140f882d0* FUN_140f882d0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f882d0* p = (Handler140f882d0*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c418;
        return p;
    }
    return p;
}
}   // namespace f4m_140f882d0

// @f4 0x140f88330
namespace f4m_140f88330 {
struct MemoryPool;

class ChairEnterHandler
{
public:
    virtual void unknown000();
    uint32_t count;

    ChairEnterHandler() : count(0) {}
};

void FUN_141b0f450(MemoryPool* pool, int* initState);
void* FUN_141b0efd0(MemoryPool* pool, uint32_t size, uint32_t flags, uint32_t reserved);

extern MemoryPool DAT_1438cc980;
extern int DAT_1438cce00;

ChairEnterHandler* FUN_140f88330()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ChairEnterHandler), 0, 0);
    if (memory != NULL)
        return new (memory) ChairEnterHandler();
    return NULL;
}
}   // namespace f4m_140f88330

// @f4 0x140f88390
namespace f4m_140f88390 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c0d0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88390(void) {
    void** obj = static_cast<void**>(HeapAlloc(0x10));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(obj + 1) = 0;
        obj[0] = DAT_142d4c0d0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88390

// @f4 0x140f883f0
namespace f4m_140f883f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c940[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f883f0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c940;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f883f0

// @f4 0x140f88450
namespace f4m_140f88450 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c970[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88450(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c970;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88450

// @f4 0x140f884b0
namespace f4m_140f884b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c460[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f884b0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c460;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f884b0

// @f4 0x140f88510
namespace f4m_140f88510 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c3b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88510(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c3b8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88510

// @f4 0x140f88570
namespace f4m_140f88570 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4cbc8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88570(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4cbc8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88570

// @f4 0x140f885d0
namespace f4m_140f885d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c5b0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f885d0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c5b0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f885d0

// @f4 0x140f88630
namespace f4m_140f88630 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c670[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88630(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c670;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88630

// @f4 0x140f88690
namespace f4m_140f88690 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c5e0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88690(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c5e0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88690

// @f4 0x140f886f0
namespace f4m_140f886f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c3a0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f886f0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c3a0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f886f0

// @f4 0x140f88750
namespace f4m_140f88750 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4cb20[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88750(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4cb20;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88750

// @f4 0x140f887b0
namespace f4m_140f887b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c598[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f887b0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c598;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f887b0

// @f4 0x140f88810
namespace f4m_140f88810 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c658[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88810(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c658;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88810

// @f4 0x140f88870
namespace f4m_140f88870 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

// Initialises the heap the first time it is used.
void FUN_141b0f450(MemoryManager* manager, int* state);

class Actor;
class BSFixedString;

template <class Owner, class Event>
class IHandlerFunctor;

// Intrusive reference count.
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

// Animation-event handler that turns an actor's collision back on.  src: RTTI
class EnableCollisionHandler : public BSIntrusiveRefCounted {
public:
    EnableCollisionHandler() {}

    virtual ~EnableCollisionHandler();
    virtual bool ExecuteHandler(Actor& actor, const BSFixedString& event);
};

// Factory entry creating one derived handler type.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator {
    virtual ~BSTDerivedCreator();
    virtual Derived* Create();
};

// Allocates a new handler from the engine heap.
template <>
EnableCollisionHandler* BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString> >::Create()  // src: RTTI
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(EnableCollisionHandler), 0, false);
    return memory ? new (memory) EnableCollisionHandler() : 0;
}
}   // namespace f4m_140f88870

// @f4 0x140f888d0
namespace f4m_140f888d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c370[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f888d0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c370;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f888d0

// @f4 0x140f88930
namespace f4m_140f88930 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class Actor;
class BSFixedString;

// The interface of the handlers run for a target and a key; reference-counted.  src: RTTI
template <class Target, class Key>
class __declspec(novtable) IHandlerFunctor {
public:
    IHandlerFunctor() : refCount(0) {}

    virtual void Unknown0() = 0;

    void* operator new(size_t size) { return FUN_141b0efd0(GetMemoryManager(), size, 0, false); }

    uint32_t refCount;
};

// The handler for emotional facial idles.  src: RTTI
class FaceEmotionalIdleHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual void Unknown0();
};

// Creates objects of one derived type for a factory.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator {
    virtual void Unknown0();
    virtual Base* Create();
};

// src: RTTI (virtual function 1 of the creator: builds a new object of the derived type)
template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::Create()
{
    return new Derived;
}

template IHandlerFunctor<Actor, BSFixedString>*
BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString> >::Create();
}   // namespace f4m_140f88930

// @f4 0x140f88990
namespace f4m_140f88990 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c268[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88990(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c268;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88990

// @f4 0x140f889f0
namespace f4m_140f889f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c250[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f889f0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c250;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f889f0

// @f4 0x140f88a50
namespace f4m_140f88a50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c280[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88a50(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c280;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88a50

// @f4 0x140f88ab0
namespace f4m_140f88ab0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c238[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88ab0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c238;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88ab0

// @f4 0x140f88b10
namespace f4m_140f88b10 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c298;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f88b10 {
    void* vtbl;
    int refcount;
};

Handler140f88b10* FUN_140f88b10()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f88b10* p = (Handler140f88b10*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c298;
        return p;
    }
    return p;
}
}   // namespace f4m_140f88b10

// @f4 0x140f88b70
namespace f4m_140f88b70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c2b0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88b70(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c2b0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88b70

// @f4 0x140f88bd0
namespace f4m_140f88bd0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c1a8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88bd0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c1a8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88bd0

// @f4 0x140f88c30
namespace f4m_140f88c30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c1c0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88c30(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c1c0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88c30

// @f4 0x140f88c90
namespace f4m_140f88c90 {
// BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Create  // src: PDB 1.10.155
// Allocates a FlightLandEndHandler and sets its reference count and vtable.

extern int DAT_1438cce00;     // MemoryManager init fence
extern char DAT_1438cc980[];  // MemoryManager instance buffer
extern void* DAT_142d4c220;   // FlightLandEndHandler vftable

void FUN_141b0f450(char* buffer, int* fence);  // src: PDB 1.10.155 -> MemoryManager::UpdateInitState
void* FUN_141b0efd0(char* buffer, unsigned int size, void* a3, bool a4);  // src: PDB 1.10.155 -> MemoryManager::Allocate

struct Handler
{
    void* vftable;
    int uiRefCount;
};

void* FUN_140f88c90()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    Handler* result = (Handler*)FUN_141b0efd0(DAT_1438cc980, 0x10u, nullptr, false);
    if (result != nullptr)
    {
        result->uiRefCount = 0;
        result->vftable = &DAT_142d4c220;
        return result;
    }
    return nullptr;
}
}   // namespace f4m_140f88c90

// @f4 0x140f88cf0
namespace f4m_140f88cf0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class FlightLandHandler {
public:
    virtual ~FlightLandHandler();
    FlightLandHandler() : referenceCount(0) {}

private:
    uint32_t referenceCount;
};

FlightLandHandler* FUN_140f88cf0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(FlightLandHandler), 0, false);
    if (storage)
        return new (storage) FlightLandHandler;
    return nullptr;
}
}   // namespace f4m_140f88cf0

// @f4 0x140f88d50
namespace f4m_140f88d50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c1d8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88d50(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c1d8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88d50

// @f4 0x140f88db0
namespace f4m_140f88db0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c1f0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88db0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c1f0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88db0

// @f4 0x140f88e10
namespace f4m_140f88e10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c190[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88e10(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c190;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88e10

// @f4 0x140f88e70
namespace f4m_140f88e70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c520[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88e70(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c520;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88e70

// @f4 0x140f88ed0
namespace f4m_140f88ed0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c508[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88ed0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c508;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88ed0

// @f4 0x140f88f30
namespace f4m_140f88f30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c8b0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88f30(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c8b0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88f30

// @f4 0x140f88f90
namespace f4m_140f88f90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c148[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f88f90(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c148;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f88f90

// @f4 0x140f88ff0
namespace f4m_140f88ff0 {
// FUN_140f88ff0: virtual function slot 1 of ?$BSTDerivedCreator@VHeadTrackingOnHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@.
// Lazily initialises the shared heap, allocates an object, and stamps the HeadTrackingOnHandler vftable.
// src: RTTI (??_7HeadTrackingOnHandler@@6B@ vftable reference)
extern int32_t DAT_1438cce00;                 // global allocator initialisation state
extern uint8_t DAT_1438cc980;                 // global allocator storage
extern void FUN_141b0f450(void* a1, void* a2);
extern void* FUN_141b0efd0(void* allocator, size_t size, uint32_t a3, uint32_t a4);
extern void* DAT_142d4c130;                   // ??_7HeadTrackingOnHandler@@6B@

// The handler is a 16-byte object: vtable pointer at +0x00, one dword at +0x08.
struct HeadTrackingOnHandler {
    void* vtable;                             // +0x00
    uint32_t field08;                         // +0x08
};

void* FUN_140f88ff0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* object = FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (object) {
        HeadTrackingOnHandler* p = (HeadTrackingOnHandler*)object;
        p->vtable = &DAT_142d4c130;
        p->field08 = 0;
        return object;
    }
    return nullptr;
}
}   // namespace f4m_140f88ff0
