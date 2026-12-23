// src/f4staging/f4blk_142620000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14262c8a0
namespace f4m_14262c8a0 {
extern "C" {
    extern void* DAT_1430542a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14262c8a0 {
    ~Member_14262c8a0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262c8a0 {
    void* vftable;
    ~Base_14262c8a0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262c8a0 : public Base_14262c8a0 {
    char unk08[0x215d0];
    Member_14262c8a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262c8a0();
};

// src: PDB 1.10.155
HttpRequest_14262c8a0::~HttpRequest_14262c8a0() {
    vftable = &DAT_1430542a8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262c8a0

// @f4 0x14262c900
namespace f4m_14262c900 {
struct TargetObject {
    uint8_t unk00[0x128];
    uint8_t flag_128;
};

extern "C" {
    void FUN_14262c960(TargetObject* self);
}

void FUN_14262c900(TargetObject* self) {
    if (self->flag_128 != 0) {
        FUN_14262c960(self);
        self->flag_128 = 0;
    }
}
}   // namespace f4m_14262c900

// @f4 0x14262c930
namespace f4m_14262c930 {
struct TargetObject {
    uint8_t unk00[0x128];
    uint8_t flag_128;
};

extern "C" {
    void FUN_14262c960(TargetObject* self);
}

void FUN_14262c930(TargetObject* self) {
    if (self->flag_128 != 0) {
        FUN_14262c960(self);
        self->flag_128 = 0;
    }
}
}   // namespace f4m_14262c930

// @f4 0x14262c960
namespace f4m_14262c960 {
extern "C" void (*DAT_1465a34c0)(void* ptr);

struct FUN_14262c960_Struct
{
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
};

extern "C" void FUN_14262c960(FUN_14262c960_Struct* self)
{
    void* ptr = reinterpret_cast<void*>(self->unkC0);
    if (ptr != nullptr) {
        DAT_1465a34c0(ptr);
        self->unkC0 = 0;
        self->unkC8 = 0;
        self->unkD0 = 0;
    }
    ptr = reinterpret_cast<void*>(self->unk60);
    if (ptr != nullptr) {
        DAT_1465a34c0(ptr);
        self->unk60 = 0;
        self->unk68 = 0;
        self->unk70 = 0;
    }
    ptr = reinterpret_cast<void*>(self->unk00);
    if (ptr != nullptr) {
        DAT_1465a34c0(ptr);
        self->unk00 = 0;
        self->unk08 = 0;
        self->unk10 = 0;
    }
}
}   // namespace f4m_14262c960

// @f4 0x14262c9e0
namespace f4m_14262c9e0 {
extern "C" {
    extern void* DAT_1430542a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14262c9e0 {
    ~Member_14262c9e0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262c9e0 {
    void* vftable;
    ~Base_14262c9e0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262c9e0 : public Base_14262c9e0 {
    char unk08[0x215d0];
    Member_14262c9e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262c9e0();
};

// src: PDB 1.10.155
HttpRequest_14262c9e0::~HttpRequest_14262c9e0() {
    vftable = &DAT_1430542a8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262c9e0

// @f4 0x14262ca40
namespace f4m_14262ca40 {
extern void(*DAT_1465a34c0)(void*);

struct Worker_14262ca40;
void FUN_14262c960(Worker_14262ca40*);

struct Block_14262ca40 {
    void Release() {
        if (data) {
            DAT_1465a34c0(data);
            data = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* data;
    void* end;
    void* capacity;
};

struct Worker_14262ca40 {
    void Stop() {
        if (active) {
            FUN_14262c960(this);
            active = false;
        }
    }

    char body[0x128];
    bool active;
};

struct Owner_14262ca40 {
    char pad0[8];
    Block_14262ca40 block;
    char pad20[0x18];
    Worker_14262ca40 worker;
};

void FUN_14262ca40(Owner_14262ca40* apOwner) {
    apOwner->worker.Stop();
    apOwner->block.Release();
}
}   // namespace f4m_14262ca40

// @f4 0x14262cab0
namespace f4m_14262cab0 {
extern "C" {
    extern void* DAT_1430542a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14262cab0 {
    ~Member_14262cab0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262cab0 {
    void* vftable;
    ~Base_14262cab0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262cab0 : public Base_14262cab0 {
    char unk08[0x215d0];
    Member_14262cab0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262cab0() {
        vftable = &DAT_1430542a8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262cab0(HttpRequest_14262cab0* p, unsigned int flags) {
    p->~HttpRequest_14262cab0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14262cab0

// @f4 0x14262cb30
namespace f4m_14262cb30 {
void FUN_14262c960(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14262cb30(void* apArg1, int apArg2)
{
    FUN_14262c960(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14262cb30

// @f4 0x14262cb60
namespace f4m_14262cb60 {
// Object layout as used by this destructor: the vtable pointer, an embedded subobject
// destroyed by FUN_14260c2a0, and a completion callback with its argument.
struct HttpRequestLayout {
    void* vtable;
    unsigned char pad0008[0x215d0];
    unsigned char subobject215d8[0x1070];
    void* callbackArg;
    void (*callbackFn)(void*);
};

extern char DAT_1430542a8;

void FUN_14260c2a0(void* subobject);
void FUN_14260c030(void* self);

void* FUN_14262cb60(HttpRequestLayout* self, unsigned int flags)
{
    try {
        self->vtable = &DAT_1430542a8;
        if (self->callbackFn) {
            self->callbackFn(self->callbackArg);
        }
        self->callbackArg = nullptr;
        FUN_14260c2a0(&self->subobject215d8);
    } catch (...) {
        FUN_14260c030(self);
        throw;
    }
    FUN_14260c030(self);
    if (flags & 1) {
        operator delete(self);
    }
    return self;
}
}   // namespace f4m_14262cb60
