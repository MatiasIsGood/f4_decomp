// src/f4staging/f4blk_141c80000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstring>
#include <intrin.h>

// @f4 0x141c821b0
namespace f4m_141c821b0 {
extern "C" void FUN_141b6efb0(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_141c82220(void* self, void* a, uint32_t b, uint8_t c);
extern "C" uint32_t DAT_145c0c3fc;

struct Cls_141c821b0 {
    uint32_t unk00;
    uint32_t unk04;
};

struct Local_141c821b0 {
    uint8_t unk00[8];
    uint32_t unk08;
};

extern "C" void FUN_141c821b0(Cls_141c821b0* self, void* a, uint32_t b, uint8_t c)
{
    uint32_t ebx = self->unk00;
    uint32_t edx = self->unk04;
    Local_141c821b0 local;
    FUN_141b6efb0(&local, edx, DAT_145c0c3fc);
    local.unk08 = ebx;
    FUN_141c82220(&local, a, b, c);
}
}   // namespace f4m_141c821b0

// @f4 0x141c82220
namespace f4m_141c82220 {
struct BSStaticTriShapeStream {
    virtual ~BSStaticTriShapeStream() throw();
    uint32_t unk8;
    volatile long refCount;
};

struct BSStaticTriShapeReqItem {
    uint64_t a;
    uint64_t b;
};

struct BSStaticTriShapeReqCtx {
    BSStaticTriShapeReqItem items[3];
    uint32_t flags[3];
    uint32_t count;
    uint64_t unk40;
    uint32_t unk48;
    uint32_t pad4c;
    BSStaticTriShapeStream* stream;
    uint64_t unk58;
    uint64_t unk60;
    uint8_t* db;
};

extern "C" {
extern uint8_t* DAT_145c0c418;
void FUN_141b10930(void* lock);
uint32_t FUN_141c84200(BSStaticTriShapeReqCtx* ctx, const void* id, void* handle, uint32_t flags, bool flag4);
void FUN_141b10bf0(void* lock);
}

// Acquires the BSStaticTriShapeDB lock, dispatches the request, clears temporary items, and releases the stream.
// src: PC_PDB_2019 0x141c82220
uint32_t BSStaticTriShapeDB_Request(const void* id, void* handle, uint32_t flags, bool flag4) {
    BSStaticTriShapeReqCtx ctx;
    ctx.items[0].a = 0;
    ctx.items[0].b = 0;
    ctx.items[1].a = 0;
    ctx.items[1].b = 0;
    ctx.items[2].a = 0;
    ctx.items[2].b = 0;
    ctx.flags[2] = 0;
    ctx.count = 0;
    memset(ctx.flags, 0, 8);
    ctx.unk40 = 0;
    ctx.unk48 = 0;
    ctx.stream = nullptr;
    uint8_t* db = DAT_145c0c418 + 0x10;
    ctx.db = db;
    FUN_141b10930(db + 0x20);
    uint32_t res = FUN_141c84200(&ctx, id, handle, flags, flag4);
    if (ctx.count != 0) {
        uint32_t i = ctx.count - 1;
        do {
            ctx.items[i].b = 0;
            ctx.flags[i] = 0;
        } while (i-- != 0);
        ctx.count = 0;
    }
    FUN_141b10bf0(ctx.db + 0x20);
    BSStaticTriShapeStream* s = ctx.stream;
    if (s) {
        long cur = s->refCount;
        long old;
        long next;
        do {
            old = cur;
            next = cur - 0x1000;
            cur = _InterlockedCompareExchange(&s->refCount, next, old);
        } while (cur != old);
        if ((next & 0xFFFFF000) == 0) {
            delete s;
        }
    }
    return res;
}
}   // namespace f4m_141c82220

// @f4 0x141c82350
namespace f4m_141c82350 {
extern void* DAT_1438ccfd8;

void FUN_141c8a8c0(void*, uint32_t);

void FUN_141c82350(uint8_t value)
{
    FUN_141c8a8c0(DAT_1438ccfd8, value);
}
}   // namespace f4m_141c82350

// @f4 0x141c82370
namespace f4m_141c82370 {
extern uint32_t DAT_145c0c3fc;

namespace BSResource {
struct FileID {
    uint32_t low;
    uint32_t high;
    FileID() {}
    FileID(uint32_t a, uint32_t b);
};
}

struct ShapeID {
    uint32_t fileID;
    uint32_t offset;
};

struct ResourceID {
    BSResource::FileID fileID;
    uint32_t uiDir;
};

void FUN_141c82370(ResourceID& outID, const ShapeID& shapeID) {
    uint32_t dir = shapeID.fileID;
    uint32_t offset = shapeID.offset;
    uint32_t base = DAT_145c0c3fc;

    ResourceID tmp;
    tmp.fileID.FileID::FileID(offset, base);
    uint64_t value = (uint64_t(tmp.fileID.high) << 32) | uint64_t(tmp.fileID.low);
    outID.fileID.low = uint32_t(value);
    outID.fileID.high = uint32_t(value >> 32);
    outID.uiDir = dir;
}
}   // namespace f4m_141c82370

// @f4 0x141c82450
namespace f4m_141c82450 {
extern "C" {
    extern uint64_t DAT_145c0c418;
    extern void FUN_141c8be60(void* rcx, void* rdx);
}

void FUN_141c82450(void* rcx, void* rdx) {
    void* target_rcx = (void*)((uintptr_t)DAT_145c0c418 + 0x38);
    void* target_rdx = rcx;

    FUN_141c8be60(target_rcx, target_rdx);
}
}   // namespace f4m_141c82450

// @f4 0x141c82470
namespace f4m_141c82470 {
extern "C" {
    extern uint64_t DAT_145c0c418;
    extern void FUN_141c8d3a0(void* rcx, void* rdx);
}

void FUN_141c82470(void* rcx, void* rdx) {
    void* target_rcx = (void*)((uintptr_t)DAT_145c0c418 + 0x38);
    void* target_rdx = rcx;

    FUN_141c8d3a0(target_rcx, target_rdx);
}
}   // namespace f4m_141c82470

// @f4 0x141c82490
namespace f4m_141c82490 {
// BSStaticTriShapeDB::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSStaticTriShapeDB_QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of BSStaticTriShapeDB::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const DAT_142e2dac8[];
extern const void* const DAT_142e2db80[];
extern const void* const DAT_142e2dba8[];
extern const void* const DAT_142e2dc60[];
// base-class constructor
void FUN_141ca8880(BSStaticTriShapeDB_QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void FUN_141b10d00(uint32_t* arrayBase);

// src: RTTI: constructor of BSStaticTriShapeDB::QueuedHandles (BSQueuedResourceCollection constructor inlined)
BSStaticTriShapeDB_QueuedHandles* ConstructBSStaticTriShapeDB_QueuedHandles(BSStaticTriShapeDB_QueuedHandles* handles, void* arg1, void* arg2)
{
    FUN_141ca8880(handles, arg1, arg2, false);
    handles->vtable = DAT_142e2dac8;
    handles->postFlushNotifyVtable = DAT_142e2db80;
    handles->queueState = 0x80000000;
    FUN_141b10d00(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = DAT_142e2dba8;
    handles->postFlushNotifyVtable = DAT_142e2dc60;
    return handles;
}
}   // namespace f4m_141c82490

// @f4 0x141c82500
namespace f4m_141c82500 {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSStaticTriShapeDB::QueuedHandles
extern void* DAT_142e2dba8[];
extern void* DAT_142e2dc60[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void FUN_141ca7c70(QueueBase* base) throw();
void FUN_141b6d090(LockBase* lock) throw();
void FUN_141c89220(HandleArray* array, bool freeMemory) throw();
void FUN_141b10fc0(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { FUN_141ca7c70(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { FUN_141b6d090(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { FUN_141b10fc0(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { FUN_141c89220(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSStaticTriShapeDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142e2dba8;
        LockBase::vtable = DAT_142e2dc60;
    }
    HandleArray handles;
};

void FUN_141c82500(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace f4m_141c82500

// @f4 0x141c82df0
namespace f4m_141c82df0 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// A task queue whose queued count sits at +0xc0.  src: STRING "Queued %u static tri shapes."
struct StaticTriShapeQueue {
    char unknown000[0xc0];
    unsigned int queuedCount;

    bool FUN_141c82df0(char* buffer, unsigned int bufferSize);
};

// Writes the queue's status line.
bool StaticTriShapeQueue::FUN_141c82df0(char* buffer, unsigned int bufferSize)
{
    FormatTextBuffer(buffer, bufferSize, "Queued %u static tri shapes.", queuedCount);
    return true;
}
}   // namespace f4m_141c82df0

// @f4 0x141c82e20
namespace f4m_141c82e20 {
extern char DAT_142e2dc80;  // vtable of BSStaticTriShapeDB::Builder (src: RTTI)

struct Block_141c82e20 {
    uint8_t unk00[0x320];
    uint64_t unk320;
    uint8_t unk328[0xa0];
    uint32_t unk3c8;
};

Block_141c82e20* FUN_141b13790(void* owner, uint32_t size, uint8_t flag);

struct Vector3_141c82e20 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct Chain_141c82e20 {
    void* unk00;
    void* self;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;

    inline Chain_141c82e20()
    {
        unk00 = 0;
        self = this;
        unk10 = 0;
        unk18 = 0;
        unk20 = 0;
        unk28 = 0;
        unk30 = 0;
    }
};

struct Pool_141c82e20 {
    uint32_t count;             // 0x00
    uint32_t capacity;          // 0x04
    Block_141c82e20* block;     // 0x08
    void* unk10;

    inline void Init(uint8_t flag)
    {
        count = 0;
        capacity = 0x14;
        block = 0;
        unk10 = 0;
        Block_141c82e20* allocated = FUN_141b13790(this, 0x400, flag);
        allocated->unk3c8 = 0;
        allocated->unk320 = 0;
        block = allocated;
    }
};

struct Builder_141c82e20 {
    const void* vtable;         // 0x00
    Chain_141c82e20 chain;      // 0x08
    uint8_t unk40[8];
    Pool_141c82e20 pool;        // 0x48
    Vector3_141c82e20 unk60;
    uint32_t unk6c;
    void* unk70;
    void* unk78;
    void* unk80;
    uint8_t unk88;
    uint8_t unk89;
};

Builder_141c82e20* FUN_141c82e20(Builder_141c82e20* self, const Vector3_141c82e20* origin, uint8_t flag)
{
    self->vtable = &DAT_142e2dc80;
    self->chain.Chain_141c82e20::Chain_141c82e20();
    self->pool.Init(flag);
    self->unk60 = *origin;
    self->unk70 = 0;
    self->unk78 = 0;
    self->unk80 = 0;
    self->unk88 = flag;
    self->unk89 = 0;
    return self;
}
}   // namespace f4m_141c82e20
