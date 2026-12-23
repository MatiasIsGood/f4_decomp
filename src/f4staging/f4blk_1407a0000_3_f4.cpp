// src/f4staging/f4blk_1407a0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1407a38e0
namespace f4m_1407a38e0 {
struct HeapManager {
    uint32_t field_00;
};

extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(HeapManager* heap, int32_t* state);
void FUN_141b0f2e0(HeapManager* heap, void* memory, bool flag);
void FUN_14249c4f0(void* block);

struct SharedBlock {
    int32_t refCount;
};

struct SharedBlockRef {
    SharedBlock* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
    }

    ~SharedBlockRef()
    {
        SharedBlock* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            FUN_14249c4f0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, held, false);
        }
    }
};
struct CountedObject {
    virtual ~CountedObject();
    virtual uint32_t GetTypeId();
    int32_t refCount;
};

struct CountedRef {
    CountedObject* object;
};

struct Handler {
    uint32_t field_00;
};

uint32_t FUN_1407926c0();
bool FUN_14079b500(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool FUN_1407a38e0(Handler* handler, const CountedRef& request, SharedBlockRef source)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == FUN_1407926c0()) {
        CountedObject* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        handled = FUN_14079b500(&copy, &source);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace f4m_1407a38e0

// @f4 0x1407a39b0
namespace f4m_1407a39b0 {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(HeapManager* heap, int32_t* state);
void FUN_141b0f2e0(HeapManager* heap, void* memory, bool flag);
void FUN_14249c4f0(void* block);

struct SharedBlock {
    int32_t refCount;
};

struct SharedBlockRef {
    SharedBlock* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
    }

    ~SharedBlockRef()
    {
        SharedBlock* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            FUN_14249c4f0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, held, false);
        }
    }
};
struct CountedObject {
    virtual ~CountedObject();
    virtual uint32_t GetTypeId();
    int32_t refCount;
};

struct CountedRef {
    CountedObject* object;
};

struct Handler {
    uint32_t field_00;
};

uint32_t FUN_1407932a0();
bool FUN_14079bb60(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool FUN_1407a39b0(Handler* handler, const CountedRef& request, SharedBlockRef source)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == FUN_1407932a0()) {
        CountedObject* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        handled = FUN_14079bb60(&copy, &source);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace f4m_1407a39b0

// @f4 0x1407a3a80
namespace f4m_1407a3a80 {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(HeapManager* heap, int32_t* state);
void FUN_141b0f2e0(HeapManager* heap, void* memory, bool flag);
void FUN_14249c4f0(void* block);

struct SharedBlock {
    int32_t refCount;
};

struct SharedBlockRef {
    SharedBlock* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
    }

    ~SharedBlockRef()
    {
        SharedBlock* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            FUN_14249c4f0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, held, false);
        }
    }
};
struct CountedObject {
    virtual ~CountedObject();
    virtual uint32_t GetTypeId();
    int32_t refCount;
};

struct CountedRef {
    CountedObject* object;
};

struct Handler {
    uint32_t field_00;
};

uint32_t FUN_140793e60();
bool FUN_14079d1b0(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool FUN_1407a3a80(Handler* handler, const CountedRef& request, SharedBlockRef source)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == FUN_140793e60()) {
        CountedObject* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        handled = FUN_14079d1b0(&copy, &source);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace f4m_1407a3a80

// @f4 0x1407a3b50
namespace f4m_1407a3b50 {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(HeapManager* heap, int32_t* state);
void FUN_141b0f2e0(HeapManager* heap, void* memory, bool flag);
void FUN_14249c4f0(void* block);

struct SharedBlock {
    int32_t refCount;
};

struct SharedBlockRef {
    SharedBlock* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
    }

    ~SharedBlockRef()
    {
        SharedBlock* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            FUN_14249c4f0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, held, false);
        }
    }
};
struct CountedObject {
    virtual ~CountedObject();
    virtual uint32_t GetTypeId();
    int32_t refCount;
};

struct CountedRef {
    CountedObject* object;
};

struct Handler {
    uint32_t field_00;
};

uint32_t FUN_140795140();
bool FUN_14079ee80(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool FUN_1407a3b50(Handler* handler, const CountedRef& request, SharedBlockRef source)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == FUN_140795140()) {
        CountedObject* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        handled = FUN_14079ee80(&copy, &source);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace f4m_1407a3b50

// @f4 0x1407a3c20
namespace f4m_1407a3c20 {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(HeapManager* heap, int32_t* state);
void FUN_141b0f2e0(HeapManager* heap, void* memory, bool flag);
void FUN_14249c4f0(void* block);

struct SharedBlock {
    int32_t refCount;
};

struct SharedBlockRef {
    SharedBlock* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
    }

    ~SharedBlockRef()
    {
        SharedBlock* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            FUN_14249c4f0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, held, false);
        }
    }
};
struct CountedObject {
    virtual ~CountedObject();
    virtual uint32_t GetTypeId();
    int32_t refCount;
};

struct CountedRef {
    CountedObject* object;
};

struct Handler {
    uint32_t field_00;
};

uint32_t FUN_140795bd0();
bool FUN_14079db70(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool FUN_1407a3c20(Handler* handler, const CountedRef& request, SharedBlockRef source)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == FUN_140795bd0()) {
        CountedObject* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        handled = FUN_14079db70(&copy, &source);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace f4m_1407a3c20

// @f4 0x1407a3cf0
namespace f4m_1407a3cf0 {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(HeapManager* heap, int32_t* state);
void FUN_141b0f2e0(HeapManager* heap, void* memory, bool flag);
void FUN_14249c4f0(void* block);

struct SharedBlock {
    int32_t refCount;
};

struct SharedBlockRef {
    SharedBlock* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
    }

    ~SharedBlockRef()
    {
        SharedBlock* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            FUN_14249c4f0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, held, false);
        }
    }
};
struct CountedObject {
    virtual ~CountedObject();
    virtual uint32_t GetTypeId();
    int32_t refCount;
};

struct CountedRef {
    CountedObject* object;
};

struct Handler {
    uint32_t field_00;
};

uint32_t FUN_140796180();
bool FUN_14079f880(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool FUN_1407a3cf0(Handler* handler, const CountedRef& request, SharedBlockRef source)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == FUN_140796180()) {
        CountedObject* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        handled = FUN_14079f880(&copy, &source);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace f4m_1407a3cf0
