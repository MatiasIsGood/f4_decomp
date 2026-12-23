// src/f4staging/f4blk_140400000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140400370
namespace f4m_140400370 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct InnerF8 {
    uint8_t unk00[0x58];
    uint8_t sub58[0x20];
    BSReadWriteLock lock78;
};

struct Obj400370 {
    uint8_t unk00[0xe0];
    void* ptrE0;
    uint8_t unkE8[0x10];
    InnerF8* innerF8;
};

struct Args400370 {
    void** pArg2;
    uint8_t* pArg3;
    uint32_t* pRes;
};

struct Pair400370 {
    void* a;
    Args400370* b;
};

extern void FUN_14041b2f0(void* sub58, Args400370* args);
extern void* FUN_140154b60(void* ptrE0, uint32_t tag);
extern void* FUN_1401a5f80();
extern void FUN_14041ee60(void* sub, Pair400370* pair);

// src: PC_PDB_2019 0x140400370
uint32_t fn_140400370(Obj400370* self, void* arg2, uint8_t arg3) {
    uint32_t res = 0;
    Args400370 args;
    args.pArg2 = &arg2;
    args.pArg3 = &arg3;
    args.pRes = &res;
    InnerF8* inner = self->innerF8;
    if (inner) {
        {
            ScopedReadLock guard(&inner->lock78);
            FUN_14041b2f0(inner->sub58, &args);
        }
        return res;
    }
    if (self->ptrE0) {
        void* sub = FUN_140154b60(self->ptrE0, 0x544e4343);
        if (sub) {
            Pair400370 pair;
            pair.a = FUN_1401a5f80();
            pair.b = &args;
            FUN_14041ee60(sub, &pair);
        }
        return res;
    }
    return 0;
}
}   // namespace f4m_140400370

// @f4 0x140400640
namespace f4m_140400640 {
struct Target {
    uint8_t pad0[0x18];
    uint8_t sub[1];
};

struct Inner {
    uint8_t pad0[0x8];
    uint8_t table[0x18];
    uint8_t lock[1];
};

void FUN_141b10930(void*);
void FUN_141b10bf0(void*);
Target* FUN_140080680(void*, uint8_t);
float* FUN_140e25ec0(void*, void*);

struct Guard {
    void* p;
    Guard(void* q) : p(q) { FUN_141b10930(p); }
    ~Guard() { if (p) FUN_141b10bf0(p); }
};

class Entity {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual float GetBase();
    float Compute(void* key);
    uint8_t pad8[0xa0];
    Inner* inner;
};

float Entity::Compute(void* key)
{
    float base = GetBase();
    Inner* in = inner;
    Target* t;
    {
        Guard g(in->lock);
        t = FUN_140080680((uint8_t*)in + 8, 0xc2);
    }
    if (t)
    {
        void* sub = t->sub;
        if (sub)
        {
            float* p = FUN_140e25ec0(sub, key);
            base = base + (p ? *p : 0.0f);
        }
    }
    return base;
}
}   // namespace f4m_140400640

// @f4 0x1404006e0
namespace f4m_1404006e0 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct InnerA8 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Entry4006e0 {
    uint8_t unk00[0x18];
    uint8_t sub18[8];
};

struct Arg4006e0 {
    uint8_t unk00[0x184];
    float f184;
};

struct Obj4006e0 {
    uint8_t unk00[0x88];
    void* ptr88;
    uint8_t unk90[0x18];
    InnerA8* innerA8;
};

extern Entry4006e0* FUN_140080680(void* sub, uint8_t key);
extern float FUN_140e25b10(void* sub18, Arg4006e0* arg);
extern void* FUN_140154b60(void* ptr88, uint32_t tag);
extern float FUN_140054d70(void* p, Arg4006e0* arg);

// src: PC_PDB_2019 0x1404006e0
float fn_1404006e0(Obj4006e0* self, Arg4006e0* arg) {
    float val = arg->f184;
    InnerA8* inner = self->innerA8;
    Entry4006e0* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = FUN_140080680(inner->sub8, 0xc2);
    }
    if (e && e->sub18) {
        val = FUN_140e25b10(e->sub18, arg);
    }
    void* p = FUN_140154b60(self->ptr88, 0x53525043);
    if (p) {
        val += FUN_140054d70(p, arg);
    }
    return val;
}
}   // namespace f4m_1404006e0

// @f4 0x140400aa0
namespace f4m_140400aa0 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockValue;
};
void FUN_141b10930(BSReadWriteLock* lock);
void FUN_141b10bf0(BSReadWriteLock* lock);

struct BSAutoReadLock {
    __forceinline explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) {
        FUN_141b10930(lock);
    }
    __forceinline ~BSAutoReadLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadWriteLock* lock;
};

struct ValueKey;
struct ValueTable;
float* FUN_140e25ec0(ValueTable* table, ValueKey* key);

struct ValueExtra {
    uint8_t unk00[0x18];
    uint8_t table[8];
};

struct BaseExtraList;
ValueExtra* FUN_140080680(BaseExtraList* list, uint8_t type);

struct ExtraDataList {
    uint64_t unk00;
    uint8_t list[0x18];
    BSReadWriteLock lock;
};

struct ValueOwner {
    float FUN_140400aa0(int32_t index, ValueKey* key);

    uint8_t unk00[0xa8];
    ExtraDataList* extraList;
};

// Reads value index of the key's table in extra data 0xC2.
float ValueOwner::FUN_140400aa0(int32_t index, ValueKey* key) {
    ExtraDataList* extras = extraList;
    ValueExtra* extra;
    {
        BSAutoReadLock locker(&extras->lock);
        extra = FUN_140080680(reinterpret_cast<BaseExtraList*>(extras->list), 0xc2);
    }
    if (extra) {
        ValueTable* table = reinterpret_cast<ValueTable*>(extra->table);
        if (table) {
            float* values = FUN_140e25ec0(table, key);
            if (values) {
                return values[index];
            }
        }
    }
    return 0.0f;
}
}   // namespace f4m_140400aa0
