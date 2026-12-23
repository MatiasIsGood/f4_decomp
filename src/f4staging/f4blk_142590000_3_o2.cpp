// src/f4staging/f4blk_142590000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include <utility>
#include <xutility>

// @f4 0x142593050
namespace f4m_142593050 {
extern "C" {
    extern void* DAT_14303b6e0;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_142593050 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142593050() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142593050 : public CallbackBase_142593050 {
    ~Callback_142593050() {
        vftable = &DAT_14303b6e0;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593050
void* scalar_dtor_142593050(Callback_142593050* p, unsigned int flags) {
    p->~Callback_142593050();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593050

// @f4 0x1425930e0
namespace f4m_1425930e0 {
extern "C" {
    extern void* DAT_14303b4d8;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425930e0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425930e0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425930e0 : public CallbackBase_1425930e0 {
    ~Callback_1425930e0() {
        vftable = &DAT_14303b4d8;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425930e0
void* scalar_dtor_1425930e0(Callback_1425930e0* p, unsigned int flags) {
    p->~Callback_1425930e0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425930e0

// @f4 0x142593170
namespace f4m_142593170 {
extern "C" {
    extern void* DAT_14303b438;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_142593170 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142593170() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142593170 : public CallbackBase_142593170 {
    ~Callback_142593170() {
        vftable = &DAT_14303b438;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593170
void* scalar_dtor_142593170(Callback_142593170* p, unsigned int flags) {
    p->~Callback_142593170();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593170

// @f4 0x142593200
namespace f4m_142593200 {
extern "C" {
    extern void* DAT_14303b380;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_142593200 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142593200() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142593200 : public CallbackBase_142593200 {
    ~Callback_142593200() {
        vftable = &DAT_14303b380;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593200
void* scalar_dtor_142593200(Callback_142593200* p, unsigned int flags) {
    p->~Callback_142593200();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593200

// @f4 0x142593290
namespace f4m_142593290 {
extern "C" {
    extern void* DAT_14303b270;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_142593290 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142593290() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142593290 : public CallbackBase_142593290 {
    ~Callback_142593290() {
        vftable = &DAT_14303b270;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593290
void* scalar_dtor_142593290(Callback_142593290* p, unsigned int flags) {
    p->~Callback_142593290();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593290

// @f4 0x142593320
namespace f4m_142593320 {
extern "C" {
    extern void* DAT_14303b780;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_142593320 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142593320() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142593320 : public CallbackBase_142593320 {
    ~Callback_142593320() {
        vftable = &DAT_14303b780;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593320
void* scalar_dtor_142593320(Callback_142593320* p, unsigned int flags) {
    p->~Callback_142593320();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593320

// @f4 0x1425933b0
namespace f4m_1425933b0 {
extern "C" {
    extern void* DAT_14303b608;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425933b0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425933b0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425933b0 : public CallbackBase_1425933b0 {
    ~Callback_1425933b0() {
        vftable = &DAT_14303b608;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425933b0
void* scalar_dtor_1425933b0(Callback_1425933b0* p, unsigned int flags) {
    p->~Callback_1425933b0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425933b0

// @f4 0x142593440
namespace f4m_142593440 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143038348[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142593440(void** self, uint32_t flags) {
    *self = DAT_143038348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593440

// @f4 0x142593490
namespace f4m_142593490 {
extern "C" {
    extern void* DAT_14303b820;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_142593490 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142593490() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142593490 : public CallbackBase_142593490 {
    ~Callback_142593490() {
        vftable = &DAT_14303b820;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593490
void* scalar_dtor_142593490(Callback_142593490* p, unsigned int flags) {
    p->~Callback_142593490();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593490

// @f4 0x142593520
namespace f4m_142593520 {
extern "C" {
    extern void* DAT_14303b6e0;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_142593520 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142593520() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142593520 : public CallbackBase_142593520 {
    ~Callback_142593520() {
        vftable = &DAT_14303b6e0;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593520
void* scalar_dtor_142593520(Callback_142593520* p, unsigned int flags) {
    p->~Callback_142593520();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593520

// @f4 0x1425935b0
namespace f4m_1425935b0 {
extern "C" {
    extern void* DAT_14303b4d8;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425935b0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425935b0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425935b0 : public CallbackBase_1425935b0 {
    ~Callback_1425935b0() {
        vftable = &DAT_14303b4d8;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425935b0
void* scalar_dtor_1425935b0(Callback_1425935b0* p, unsigned int flags) {
    p->~Callback_1425935b0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425935b0

// @f4 0x142593640
namespace f4m_142593640 {
extern "C" {
    extern void* DAT_14303b438;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_142593640 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142593640() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142593640 : public CallbackBase_142593640 {
    ~Callback_142593640() {
        vftable = &DAT_14303b438;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593640
void* scalar_dtor_142593640(Callback_142593640* p, unsigned int flags) {
    p->~Callback_142593640();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593640

// @f4 0x1425936d0
namespace f4m_1425936d0 {
extern "C" {
    extern void* DAT_14303b380;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425936d0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425936d0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425936d0 : public CallbackBase_1425936d0 {
    ~Callback_1425936d0() {
        vftable = &DAT_14303b380;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425936d0
void* scalar_dtor_1425936d0(Callback_1425936d0* p, unsigned int flags) {
    p->~Callback_1425936d0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425936d0

// @f4 0x142593760
namespace f4m_142593760 {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
};
extern char DAT_1438cc980[];       // MemoryManager singleton buffer
extern uint32_t DAT_1438cce00;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSPlatform { class BSModsManager; }
namespace bnet {
class HttpResponseInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
};
class UgcCreationResult;
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    UniquePtr(UniquePtr&& o) : m_ptr(o.m_ptr), m_deleter(o.m_deleter) { o.m_ptr = 0; o.m_deleter = 0; }
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;          // 00
    Deleter m_deleter; // 08
};
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    T&& MoveData();
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

namespace bnet {
template <class CB, class L>
class CallbackBind : public CB {
public:
    static void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    void* FUN_142593760(unsigned int auiFlags);
    L* m_listener;   // 458
    void* m_fct;     // 460
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>, bnet::HttpResponseInfo>, BSPlatform::BSModsManager> UgcCallbackBind;

// src: PC_PDB_2019 0x142593760 (CallbackBind::`scalar deleting destructor')
template <>
void* UgcCallbackBind::FUN_142593760(unsigned int auiFlags) {
    this->UgcCallbackBind::~CallbackBind();
    if (auiFlags & 1)
        UgcCallbackBind::operator delete(this);
    return this;
}
}   // namespace f4m_142593760

// @f4 0x1425937f0
namespace f4m_1425937f0 {
extern "C" {
    extern void* DAT_14303b780;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425937f0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425937f0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425937f0 : public CallbackBase_1425937f0 {
    ~Callback_1425937f0() {
        vftable = &DAT_14303b780;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425937f0
void* scalar_dtor_1425937f0(Callback_1425937f0* p, unsigned int flags) {
    p->~Callback_1425937f0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425937f0

// @f4 0x142593880
namespace f4m_142593880 {
extern "C" {
    extern void* DAT_14303b608;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_142593880 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142593880() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142593880 : public CallbackBase_142593880 {
    ~Callback_142593880() {
        vftable = &DAT_14303b608;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593880
void* scalar_dtor_142593880(Callback_142593880* p, unsigned int flags) {
    p->~Callback_142593880();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593880

// @f4 0x142593910
namespace f4m_142593910 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Container_142593910 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" Container_142593910* FUN_142593910(Container_142593910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(Container_142593910*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142593910

// @f4 0x142593990
namespace f4m_142593990 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Container_142593910 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" Container_142593910* FUN_142593990(Container_142593910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(Container_142593910*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142593990

// @f4 0x142593a10
namespace f4m_142593a10 {
extern void (__cdecl* DAT_1465a34c0)(void* pBlock);   // allocator's deallocate entry
extern unsigned char DAT_1438cc980[];                 // memory manager instance
extern unsigned DAT_1438cce00;                        // memory manager init fence

void FUN_141b0f2e0(void* pManager, void* pBlock, bool bFree);
void FUN_141b0f450(void* pManager, unsigned* pFence);

namespace std {

// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};

}  // namespace std

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
struct DynamicBuffer : std::_Container_base0
{
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

// src: PDB 1.10.155
template <unsigned int Size, unsigned int FlagA, unsigned int FlagB, class Allocator>
class FixedString
{
public:
    DynamicBuffer m_dynamicBuffer;

    FixedString* FUN_142593a10(int a2);
};

}  // namespace _impl
}  // namespace bnet

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator> FixedString64;

// bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >::`scalar deleting destructor'
FixedString64* FixedString64::FUN_142593a10(int a2)
{
    if (m_dynamicBuffer._Myfirst != nullptr)
    {
        m_dynamicBuffer._Orphan_all();
        DAT_1465a34c0(m_dynamicBuffer._Myfirst);
        m_dynamicBuffer._Myfirst = nullptr;
        m_dynamicBuffer._Mylast = nullptr;
        m_dynamicBuffer._Myend = nullptr;
    }
    if ((a2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142593a10

// @f4 0x142593a90
namespace f4m_142593a90 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Container_142593910 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" Container_142593910* FUN_142593a90(Container_142593910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(Container_142593910*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142593a90

// @f4 0x142593b10
namespace f4m_142593b10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b9b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142593b10(void** self, uint32_t flags) {
    *self = DAT_14303b9b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593b10

// @f4 0x142593b60
namespace f4m_142593b60 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_14303b978[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink142593b60 {
    const void* const* vftable;

    EventSink142593b60* FUN_142593b60(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink142593b60* EventSink142593b60::FUN_142593b60(uint32_t flags)
{
    vftable = DAT_14303b978;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142593b60

// @f4 0x142593bb0
namespace f4m_142593bb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b938[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142593bb0(void** self, uint32_t flags) {
    *self = DAT_14303b938;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593bb0

// @f4 0x142593c00
namespace f4m_142593c00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8f8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142593c00(void** self, uint32_t flags) {
    *self = DAT_14303b8f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593c00

// @f4 0x142593c50
namespace f4m_142593c50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142593c50(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593c50

// @f4 0x142593ca0
namespace f4m_142593ca0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b9b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142593ca0(void** self, uint32_t flags) {
    *self = DAT_14303b9b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593ca0

// @f4 0x142593cf0
namespace f4m_142593cf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b978[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142593cf0(void** self, uint32_t flags) {
    *self = DAT_14303b978;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593cf0

// @f4 0x142593d40
namespace f4m_142593d40 {
struct UserContentCallback
{
    const void* const* vtable;
};

struct MemoryManager;
extern const void* const DAT_14303b938[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

UserContentCallback* FUN_142593d40(UserContentCallback* callback, uint32_t deletionFlags)
{
    callback->vtable = DAT_14303b938;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, callback, false);
    }
    return callback;
}
}   // namespace f4m_142593d40

// @f4 0x142593d90
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142593d90 {
#define _VARIADIC_MAX 10

struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

namespace BSPlatform
{
    enum BNetResult
    {
    };
}

// The stored callable of a std::function<void(BSPlatform::BNetResult, uint64_t)> that lives on the game heap.
class NetResultCallback : public std::_Func_base<void, BSPlatform::BNetResult, uint64_t>
{
public:
    NetResultCallback* FUN_142593d90(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
NetResultCallback* NetResultCallback::FUN_142593d90(uint32_t flags)
{
    this->std::_Func_base<void, BSPlatform::BNetResult, uint64_t>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_142593d90
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142593de0
namespace f4m_142593de0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8f8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142593de0(void** self, uint32_t flags) {
    *self = DAT_14303b8f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593de0

// @f4 0x142593e30
namespace f4m_142593e30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8f8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142593e30(void** self, uint32_t flags) {
    *self = DAT_14303b8f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593e30

// @f4 0x142593f00
namespace f4m_142593f00 {
template<class T,int Limit> class DynamicMemoryManagementPol {};
template<class T,int Limit,template<class,int> class Policy> class BSStringT : public Policy<T,Limit> {
public:
    T* pString;
    unsigned short sLen,sMaxLen;
    ~BSStringT();
};
template<class T,class Allocator=BSTArrayHeapAllocator> class BSTArray : public Allocator,public BSTArrayBase {
public:
    unsigned int Add(T&& amValue);
};
struct HeapAllocatorFunctorABI {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];
namespace BSPlatform {
class BNetImage { public: BSStringT<char,-1,DynamicMemoryManagementPol> sImageURL; unsigned __int64 uiImageSize; };
enum BNetPlatform { UNKNOWN_PLATFORM };
class BSUserContent {
public:
    enum DLC { UNKNOWN_DLC };
    struct ReleaseNote;
    bool bIsBrief;
    BSStringT<char,-1,DynamicMemoryManagementPol> sTitle,sDescription,sAuthorName,sAuthorId,sContentId;
    int iContentId,iEntitlementId;
    bool bIsPublished,bIsPublic,bIsWIP;
    BSStringT<char,-1,DynamicMemoryManagementPol> sLastUpdated;
    int iProjectId,iBranchId,iVersion;
    unsigned __int64 uiFileSize;
    float fRating;
    int iRatingCount,iViewCount,iLikeCount,iFollowerCount,iTotalDownloadCount,iWeekDownloadCount;
    BNetImage PreviewImage;
    BSTArray<BNetImage> DetailedImages;
    BSTArray<BNetPlatform> Platforms;
    BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol> > Categories,RequiredMods;
    BSTArray<DLC> RequiredDLC;
    BSTArray<ReleaseNote> ReleaseNotes;
    BSUserContent(const BSUserContent& other);
    ~BSUserContent();
};
}
// src: PC_PDB_2019 0x142593f00
template<>
unsigned int BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::Add(BSPlatform::BSUserContent&& amValue) {
    HeapAllocatorFunctorABI allocator;
    allocator.vtable=DAT_142c4a948;
    allocator.allocator=this;
    unsigned int index=AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator),capacity,sizeof(BSPlatform::BSUserContent));
    allocator.vtable=DAT_142c496c8;
    BSPlatform::BSUserContent* ploc=static_cast<BSPlatform::BSUserContent*>(data)+index;
    new(ploc) BSPlatform::BSUserContent(static_cast<BSPlatform::BSUserContent&&>(amValue));
    return index;
}

}   // namespace f4m_142593f00

// @f4 0x142593f90
namespace f4m_142593f90 {
// src: reasoned names for the logging controls and string length routine
extern "C"
{
extern void (*DAT_142c176f8)(std::_Container_base0*); // src: CRT container iterator invalidation
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern void (*DAT_1465a34c0)(void*);
size_t FUN_14259b740(const char* text);
}

namespace bnet
{
// src: PC_PDB_2019 0x142577820
class BdkMemoryLogT;
enum LoggerSeverity
{
    kWarning = 4 // src: reasoned name for the null-string diagnostic severity
};

class Logger
{
public:
    template <class Sink>
    static void Log(LoggerSeverity severity, const char* format, ...);
};

namespace _impl
{
// src: PC_PDB_2019 0x142593f90
template <class T>
class StdAllocator;

namespace _detail
{
// src: PC_PDB_2019 0x142594c00
template <class Char, size_t Capacity, bool AllowOverflow, bool LogNull, class Allocator>
class FixedString : private std::_Container_base0
{
public:
    explicit FixedString(const Char* text)
    {
        m_begin = nullptr;
        m_end = nullptr;
        m_capacityEnd = nullptr;
        m_length = 0;
        m_buffer[0] = Char();
        Clear();
        Append(text);
    }

    ~FixedString()
    {
        if (m_begin)
        {
            DAT_142c176f8(this);
            DAT_1465a34c0(m_begin);
        }
    }

private:
    void Append(const Char* text)
    {
        if (!text)
        {
            if (LogNull && DAT_1465a22c8 && DAT_1438b09d4 <= kWarning && DAT_1438b09d8 >= 0)
                Logger::Log<BdkMemoryLogT>(kWarning, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        else
        {
            Append(text, FUN_14259b740(text));
        }
    }

    void Clear()
    {
        DAT_142c176f8(this);
        m_end = m_begin;
    }

    void Append(const Char* text, size_t length);

    // src: reasoned names for the string bounds, overflow state and inline buffer
    Char* m_begin;
    Char* m_end;
    Char* m_capacityEnd;
    size_t m_length;
    Char m_buffer[Capacity];
};
}

template <size_t Capacity, bool AllowOverflow, bool LogNull, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, AllowOverflow, LogNull, Allocator>
{
    typedef _detail::FixedString<char, Capacity, AllowOverflow, LogNull, Allocator> Base;

public:
    explicit FixedString(const char* text) : Base(text) {}
};

// src: PC_PDB_2019 0x14259a530
template <class T, size_t Capacity, bool AllowOverflow, class Allocator>
class FixedVector
{
public:
    void push_back(T&& value);

private:
    // src: reasoned names for the vector bounds, overflow state and inline storage
    T* m_begin;
    T* m_end;
    T* m_capacityEnd;
    void* m_allocation;
    typename std::aligned_storage<sizeof(T) * Capacity, __alignof(T)>::type m_buffer;
};
}

enum Platform : int; // src: PC_PDB_2019 0x142593f90

template <class T, bool>
class Optional
{
    // src: reasoned names for the presence flag and value
    bool m_hasValue;
    T m_value;
};

// src: PC_PDB_2019 0x142593f90
class UgcCreationInfo
{
public:
    void AddCategory(const char* category);

private:
    typedef _impl::StdAllocator<char> CharAllocator;
    typedef _impl::FixedString<64, true, true, CharAllocator> CategoryString;
    typedef _impl::FixedString<10, true, true, CharAllocator> ModString;
    typedef _impl::FixedString<32, true, true, CharAllocator> DlcString;

    _impl::FixedString<128, true, true, CharAllocator> m_title;
    _impl::FixedString<512, true, false, CharAllocator> m_description;
    bool m_notesSet;
    _impl::FixedString<256, true, true, CharAllocator> m_notes;
    _impl::FixedVector<CategoryString, 40, true, _impl::StdAllocator<CategoryString>> m_categories;
    bool m_langSet;
    _impl::FixedString<50, true, true, CharAllocator> m_lang;
    bool m_productNameSet;
    _impl::FixedString<128, true, true, CharAllocator> m_productName;
    _impl::FixedVector<Platform, 10, true, _impl::StdAllocator<Platform>> m_platforms;
    _impl::FixedVector<ModString, 16, true, _impl::StdAllocator<ModString>> m_requiredMods;
    _impl::FixedVector<DlcString, 16, true, _impl::StdAllocator<DlcString>> m_requiredDlcs;
    Optional<bool, true> m_wip;
    Optional<bool, true> m_cc_isCreationClubContent;
    Optional<bool, true> m_isBundle;
    _impl::FixedString<96, true, true, CharAllocator> m_cc_authorEmail;
};

// src: PC_PDB_2019 0x142593f90
void UgcCreationInfo::AddCategory(const char* category)
{
    m_categories.push_back(CategoryString(category));
}
}
}   // namespace f4m_142593f90
