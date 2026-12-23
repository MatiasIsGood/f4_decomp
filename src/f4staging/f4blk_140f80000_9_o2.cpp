// src/f4staging/f4blk_140f80000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140f89050
namespace f4m_140f89050 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c178[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89050(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c178;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89050

// @f4 0x140f890b0
namespace f4m_140f890b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c160[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f890b0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c160;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f890b0

// @f4 0x140f89110
namespace f4m_140f89110 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c010[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89110(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c010;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89110

// @f4 0x140f89170
namespace f4m_140f89170 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4ca48[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89170(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4ca48;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89170

// @f4 0x140f891d0
namespace f4m_140f891d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c6a0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f891d0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c6a0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f891d0

// @f4 0x140f89230
namespace f4m_140f89230 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c6b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89230(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c6b8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89230

// @f4 0x140f89290
namespace f4m_140f89290 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c9a0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89290(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c9a0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89290

// @f4 0x140f892f0
namespace f4m_140f892f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c358[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f892f0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c358;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f892f0

// @f4 0x140f89350
namespace f4m_140f89350 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c688[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89350(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c688;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89350

// @f4 0x140f893b0
namespace f4m_140f893b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c118[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f893b0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c118;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f893b0

// @f4 0x140f89410
namespace f4m_140f89410 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c448[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89410(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c448;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89410

// @f4 0x140f89470
namespace f4m_140f89470 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c430[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89470(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c430;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89470

// @f4 0x140f894d0
namespace f4m_140f894d0 {
// vtable of KnockdownHandler (src: RTTI)
extern const void* const DAT_142d4cb50[];

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// IHandlerFunctor<Actor, BSFixedString> subclass for knockdown animation events.
struct KnockdownHandler {
    const void* const* vtable; // 00
    uint32_t refCount;         // 08
};

// src: RTTI BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString>> (creates one handler)
KnockdownHandler* CreateKnockdownHandler()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    KnockdownHandler* handler =
        static_cast<KnockdownHandler*>(FUN_141b0efd0(DAT_1438cc980, sizeof(KnockdownHandler), 0, false));
    if (handler) {
        handler->refCount = 0;
        handler->vtable = DAT_142d4cb50;
        return handler;
    }
    return 0;
}
}   // namespace f4m_140f894d0

// @f4 0x140f89530
namespace f4m_140f89530 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4cb68[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89530(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4cb68;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89530

// @f4 0x140f89590
namespace f4m_140f89590 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4bf38[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89590(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4bf38;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89590

// @f4 0x140f895f0
namespace f4m_140f895f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4bef0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f895f0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4bef0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f895f0

// @f4 0x140f89650
namespace f4m_140f89650 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c8f8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89650(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c8f8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89650

// @f4 0x140f896b0
namespace f4m_140f896b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c490[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f896b0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c490;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f896b0

// @f4 0x140f89710
namespace f4m_140f89710 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c550[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89710(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c550;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89710

// @f4 0x140f89770
namespace f4m_140f89770 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c568[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89770(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c568;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89770

// @f4 0x140f897d0
namespace f4m_140f897d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c580[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f897d0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c580;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f897d0

// @f4 0x140f89830
namespace f4m_140f89830 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4cac0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89830(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4cac0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89830

// @f4 0x140f89890
namespace f4m_140f89890 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c400[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89890(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c400;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89890

// @f4 0x140f898f0
namespace f4m_140f898f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c9b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f898f0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c9b8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f898f0

// @f4 0x140f89950
namespace f4m_140f89950 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c388[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89950(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c388;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89950

// @f4 0x140f899b0
namespace f4m_140f899b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c9e8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f899b0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c9e8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f899b0

// @f4 0x140f89a10
namespace f4m_140f89a10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c730[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89a10(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c730;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89a10

// @f4 0x140f89a70
namespace f4m_140f89a70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c718[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89a70(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c718;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89a70

// @f4 0x140f89ad0
namespace f4m_140f89ad0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c0b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89ad0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c0b8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89ad0

// @f4 0x140f89b30
namespace f4m_140f89b30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c070[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89b30(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c070;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89b30

// @f4 0x140f89b90
namespace f4m_140f89b90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4cbb0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89b90(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4cbb0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89b90

// @f4 0x140f89bf0
namespace f4m_140f89bf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c100[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89bf0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c100;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89bf0

// @f4 0x140f89c50
namespace f4m_140f89c50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c7c0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89c50(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c7c0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89c50

// @f4 0x140f89cb0
namespace f4m_140f89cb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c8e0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89cb0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c8e0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89cb0

// @f4 0x140f89d10
namespace f4m_140f89d10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c088[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89d10(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c088;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89d10

// @f4 0x140f89d70
namespace f4m_140f89d70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c538[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89d70(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c538;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89d70

// @f4 0x140f89dd0
namespace f4m_140f89dd0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c4f0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89dd0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c4f0;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89dd0

// @f4 0x140f89e30
namespace f4m_140f89e30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c898[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89e30(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c898;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89e30

// @f4 0x140f89e90
namespace f4m_140f89e90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4bed8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89e90(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4bed8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89e90

// @f4 0x140f89ef0
namespace f4m_140f89ef0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c910[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89ef0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c910;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89ef0

// @f4 0x140f89f50
namespace f4m_140f89f50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c868[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89f50(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c868;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89f50

// @f4 0x140f89fb0
namespace f4m_140f89fb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d4c790[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_140f89fb0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_142d4c790;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140f89fb0
