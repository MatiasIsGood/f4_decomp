// src/f4staging/f4blk_1412d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1412dc010
namespace f4m_1412dc010 {
struct SharedState
{
    volatile long referenceCount;
};

struct SharedReference
{
    void* dispatch;
    SharedState* state;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1412dca40(SharedState* state);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_1412dc010(SharedReference* reference)
{
    SharedState* state = reference->state;
    if (state && !_InterlockedDecrement(&state->referenceCount))
    {
        FUN_1412dca40(state);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0f2e0(&DAT_1438cc980, state, false);
    }
}
}   // namespace f4m_1412dc010

// @f4 0x1412dc070
namespace f4m_1412dc070 {
extern "C" void FUN_1412d9dc0(void* self, void* a, bool b);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_1412df4e0;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_1412dc070 {
    uint8_t unk00[8];
    void* ref;
};

struct Ref_1412dc070 {
    volatile long refCount;
    uint8_t unk04[12];
    uint8_t body[1];
};

extern "C" void FUN_1412dc070(Cls_1412dc070* self)
{
    Ref_1412dc070* ref = static_cast<Ref_1412dc070*>(self->ref);
    if (ref == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ref->refCount) != 0) {
        return;
    }
    FUN_1412d9dc0(ref->body, &DAT_1412df4e0, true);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ref, false);
}
}   // namespace f4m_1412dc070

// @f4 0x1412dc0d0
namespace f4m_1412dc0d0 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1412dc7f0(RefCounted* object);
void FUN_141b0f450(unsigned char* manager, int* state);
void FUN_141b0f2e0(unsigned char* manager, void* object, int flags);

void FUN_1412dc0d0(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            FUN_1412dc7f0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_1412dc0d0

// @f4 0x1412dc130
namespace f4m_1412dc130 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1426ff320(char*);
void FUN_141b41e60(void* member);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412dc130(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_1426ff320(value1);
            FUN_141b41e60((value1 + 0x8));
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_1412dc130

// @f4 0x1412dc1a0
namespace f4m_1412dc1a0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1412dc1a0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

struct Holder_1412dc1a0 {
    uint64_t unk00;
    RefCounted_1412dc1a0* ptr;
    uint64_t unk10;
};

extern "C" void FUN_1412dc1a0(Holder_1412dc1a0* self)
{
    RefCounted_1412dc1a0* p = self->ptr;
    self->unk10 = 0;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            FUN_141b41e60(reinterpret_cast<uint8_t*>(p) + 0x10);
            FUN_141b41e60(reinterpret_cast<uint8_t*>(p) + 0x8);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
    }
}
}   // namespace f4m_1412dc1a0

// @f4 0x1412dc210
namespace f4m_1412dc210 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1412dc8d0(RefCounted* object);
void FUN_141b0f450(unsigned char* manager, int* state);
void FUN_141b0f2e0(unsigned char* manager, void* object, int flags);

void FUN_1412dc210(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            FUN_1412dc8d0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_1412dc210

// @f4 0x1412dc270
namespace f4m_1412dc270 {
struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1412df4e0[];
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1412d9dc0(uint8_t* object, unsigned char* info, bool flag);
void FUN_141b0f450(unsigned char* manager, int* state);
void FUN_141b0f2e0(unsigned char* manager, void* object, int flags);

void FUN_1412dc270(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            FUN_1412d9dc0(&object->unknown010, DAT_1412df4e0, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_1412dc270

// @f4 0x1412dc2e0
namespace f4m_1412dc2e0 {
extern "C" void FUN_1412d9ee0(void* self, const void* param, uint8_t flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_1412df4f0;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1412dc2e0_RefCounted
{
    volatile long refCount;
};

struct FUN_1412dc2e0_Struct
{
    uint64_t unk00;
    FUN_1412dc2e0_RefCounted* ptr08;
    uint64_t unk10;
};

extern "C" void FUN_1412dc2e0(FUN_1412dc2e0_Struct* self)
{
    FUN_1412dc2e0_RefCounted* ptr = self->ptr08;
    self->unk10 = 0;
    if (ptr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ptr->refCount) != 0) {
        return;
    }
    FUN_1412d9ee0(reinterpret_cast<uint8_t*>(ptr) + 0x10, &DAT_1412df4f0, 1);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1412dc2e0

// @f4 0x1412dc350
namespace f4m_1412dc350 {
extern "C" void FUN_1412d9dc0(void* self, const void* param, uint8_t flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_1412df4e0;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1412dc2e0_RefCounted
{
    volatile long refCount;
};

struct FUN_1412dc2e0_Struct
{
    uint64_t unk00;
    FUN_1412dc2e0_RefCounted* ptr08;
    uint64_t unk10;
};

extern "C" void FUN_1412dc350(FUN_1412dc2e0_Struct* self)
{
    FUN_1412dc2e0_RefCounted* ptr = self->ptr08;
    self->unk10 = 0;
    if (ptr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ptr->refCount) != 0) {
        return;
    }
    FUN_1412d9dc0(reinterpret_cast<uint8_t*>(ptr) + 0x10, &DAT_1412df4e0, 1);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1412dc350

// @f4 0x1412dc3c0
namespace f4m_1412dc3c0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// Stand-in for the shared object; its destructor is FUN_1412dca40.
class Shared_FUN_1412dca40
{
public:
    ~Shared_FUN_1412dca40() throw();

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    long refCount;     // 0x00
};

class Holder_1412dc3c0
{
public:
    void FUN_1412dc3c0();

    void* unknown00;
    Shared_FUN_1412dca40* shared;   // 0x08
    uint64_t value;                 // 0x10
};

void Holder_1412dc3c0::FUN_1412dc3c0()
{
    Shared_FUN_1412dca40* p = shared;
    value = 0;
    if (p && _InterlockedDecrement((long*)&p->refCount) == 0)
        delete p;
}
}   // namespace f4m_1412dc3c0

// @f4 0x1412dc420
namespace f4m_1412dc420 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_1412df4e0;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d9dc0(void* p, void* arg, bool flag);

struct SharedBlock_FUN_1412dc420
{
    volatile long refCount;
    long pad;
    char payload[1];
};

struct Holder_FUN_1412dc420
{
    void* pad0;
    SharedBlock_FUN_1412dc420* block;
    void* second;

    void FUN_1412dc420();
};

void Holder_FUN_1412dc420::FUN_1412dc420()
{
    SharedBlock_FUN_1412dc420* b = block;
    second = 0;
    if (b && _InterlockedDecrement(&b->refCount) == 0)
    {
        FUN_1412d9dc0(b->payload + 8, &DAT_1412df4e0, true);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, b, false);
    }
}
}   // namespace f4m_1412dc420

// @f4 0x1412dc4f0
namespace f4m_1412dc4f0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_1412dc7f0(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_1412dc4f0(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_1412dc7f0(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1412dc4f0

// @f4 0x1412dc550
namespace f4m_1412dc550 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct FUN_1401b2210_Struct
{
    volatile long refCount;
    uint32_t pad04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1412dc550(FUN_1401b2210_Struct** self)
{
    FUN_1401b2210_Struct* obj = *self;
    if (obj != nullptr)
    {
        if (_InterlockedDecrement(&obj->refCount) == 0)
        {
            FUN_141b41e60((uint8_t*)obj + 0x10);
            FUN_141b41e60((uint8_t*)obj + 0x8);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_1412dc550

// @f4 0x1412dc5b0
namespace f4m_1412dc5b0 {
// Lock-ceremony globals (claim 115/133 family).
extern int DAT_1438cce00;
extern char DAT_1438cc980;

extern void FUN_141b0f450(void*, void*);
extern void FUN_1412dc8d0(void*);
extern void FUN_141b0f2e0(void*, void*, int);

// Holder: refcounted object pointer at +0x00.
struct P1_196 {
    void* f00;              // +0x00
};

void FUN_1412dc5b0(P1_196* p1)
{
    void* obj = p1->f00;
    if (obj && _InterlockedDecrement((long*)obj) == 0) {
        FUN_1412dc8d0(obj);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, obj, 0);
    }
}
}   // namespace f4m_1412dc5b0

// @f4 0x1412dc610
namespace f4m_1412dc610 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1412df4e0[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1412d9dc0(uint8_t* object, unsigned char* info, bool flag);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_1412dc610(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    FUN_1412d9dc0(&object->unknown010, DAT_1412df4e0, true);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_1412dc610

// @f4 0x1412dc670
namespace f4m_1412dc670 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1412df4f0[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1412d9ee0(uint8_t* object, unsigned char* info, bool flag);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_1412dc670(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    FUN_1412d9ee0(&object->unknown010, DAT_1412df4f0, true);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_1412dc670

// @f4 0x1412dc6d0
namespace f4m_1412dc6d0 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1412df4e0[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1412d9dc0(uint8_t* object, unsigned char* info, bool flag);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_1412dc6d0(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    FUN_1412d9dc0(&object->unknown010, DAT_1412df4e0, true);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_1412dc6d0

// @f4 0x1412dc730
namespace f4m_1412dc730 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct RefCountedBuffer
{
    long referenceCount;
};

void FUN_1412dca40(RefCountedBuffer* buffer);

void FUN_1412dc730(RefCountedBuffer* const* reference)
{
    RefCountedBuffer* buffer = *reference;
    if (buffer && _InterlockedDecrement(&buffer->referenceCount) == 0)
    {
        FUN_1412dca40(buffer);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0f2e0(&DAT_1438cc980, buffer, false);
    }
}
}   // namespace f4m_1412dc730

// @f4 0x1412dc790
namespace f4m_1412dc790 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1412df4e0[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1412d9dc0(uint8_t* object, unsigned char* info, bool flag);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_1412dc790(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    FUN_1412d9dc0(&object->unknown010, DAT_1412df4e0, true);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_1412dc790

// @f4 0x1412dc7f0
namespace f4m_1412dc7f0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14023a760 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
};

struct Ref_14023a760 {
    volatile long refCount;
    uint8_t unk04[4];
    uint8_t unk08[8];
    uint8_t unk10[8];
};

static inline void Release_14023a760(Ref_14023a760* ref)
{
    if (ref == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ref->refCount) != 0) {
        return;
    }
    FUN_141b41e60(&ref->unk10);
    FUN_141b41e60(&ref->unk08);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ref, false);
}

extern "C" void FUN_1412dc7f0(Cls_14023a760* self)
{
    Release_14023a760(static_cast<Ref_14023a760*>(self->ptr10));
    Release_14023a760(static_cast<Ref_14023a760*>(self->ptr08));
}
}   // namespace f4m_1412dc7f0

// @f4 0x1412dc8b0
namespace f4m_1412dc8b0 {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};
void FUN_141b41e60(void**);

// Releases both held references, the second one in tail position.
void FUN_1412dc8b0(RefSlotHolder* self)
{
    FUN_141b41e60((void**)&self->second);
    return FUN_141b41e60((void**)&self->first);
}
}   // namespace f4m_1412dc8b0

// @f4 0x1412dc8d0
namespace f4m_1412dc8d0 {
struct Object;
struct Type1_18;
struct Type2_10;
struct Type3_8;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Object
{
	char pad00[0x8];
	Type3_8* p8;
	Type2_10* p10;
	Type1_18* p18;
};

struct Type1_18
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

struct Type2_10
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

struct Type3_8
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_1412dc8d0(Object* apThis)
{
	Type1_18* v0 = apThis->p18;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	v0->k10.~BSFixedString();
	v0->k8.~BSFixedString();
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v0, false);
	}
	}
	Type2_10* v1 = apThis->p10;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u0))
	{
	v1->k10.~BSFixedString();
	v1->k8.~BSFixedString();
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v1, false);
	}
	}
	Type3_8* v2 = apThis->p8;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u0))
	{
	v2->k10.~BSFixedString();
	v2->k8.~BSFixedString();
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v2, false);
	}
	}
}
}   // namespace f4m_1412dc8d0

// @f4 0x1412dca40
namespace f4m_1412dca40 {
struct Object;
struct Type1_10;
struct Type2_8;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Member20_Object
{
	char data[0x30];
};

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Type2_8* p8;
	Type1_10* p10;
	char pad18[0x8];
	Member20_Object k20;
	Member50_Object k50;
};

struct Type1_10
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

struct Type2_8
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_1412df4d0[];
extern char DAT_1412df4e0[];
void FUN_1412d9cb0(void*, void*, unsigned char);
void FUN_1412d9dc0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);

void FUN_1412dca40(Object* apThis)
{
	FUN_1412d9cb0(&apThis->k50, DAT_1412df4d0, 1);
	FUN_1412d9dc0(&apThis->k20, DAT_1412df4e0, 1);
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	v0->k10.~BSFixedString();
	v0->k8.~BSFixedString();
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v0, false);
	}
	}
	Type2_8* v1 = apThis->p8;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u0))
	{
	v1->k10.~BSFixedString();
	v1->k8.~BSFixedString();
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v1, false);
	}
	}
}
}   // namespace f4m_1412dca40

// @f4 0x1412dcb70
namespace f4m_1412dcb70 {
struct Ref {
    volatile long ref;
};
extern "C" void FUN_1412dc7f0(Ref*);
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager*, int*);
Ref** FUN_1412dcb70(Ref** dst, Ref** src) {
    Ref* val = *src;
    Ref* old = *dst;
    if (val != old) {
        if (val) _InterlockedIncrement(&val->ref);
        *dst = val;
        if (old && _InterlockedDecrement(&old->ref) == 0) {
            FUN_1412dc7f0(old);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return dst;
}
}   // namespace f4m_1412dcb70

// @f4 0x1412dcc10
namespace f4m_1412dcc10 {
extern "C" void FUN_1426ff320(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_1412dcc10 {
    volatile long refCount;
};

struct Cls_1412dcc10 {
    void* ptr;
};

extern "C" Cls_1412dcc10* FUN_1412dcc10(Cls_1412dcc10* self, void** src)
{
    void* rax = *src;
    void* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&static_cast<RefCounted_1412dcc10*>(rax)->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&static_cast<RefCounted_1412dcc10*>(rdi)->refCount) == 0) {
                FUN_1426ff320(rdi);
                FUN_141b41e60(reinterpret_cast<uint8_t*>(rdi) + 8);
                if (DAT_1438cce00 != 2U) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_1412dcc10

// @f4 0x1412dcc90
namespace f4m_1412dcc90 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_1412dcc90 {
    volatile long refCount;
};

struct Cls_1412dcc90 {
    RefCounted_1412dcc90* ptr;
};

extern "C" Cls_1412dcc90* FUN_1412dcc90(Cls_1412dcc90* self, Cls_1412dcc90* other)
{
    RefCounted_1412dcc90* rax = other->ptr;
    RefCounted_1412dcc90* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&rdi->refCount) == 0) {
                FUN_141b41e60(reinterpret_cast<uint8_t*>(rdi) + 0x10);
                FUN_141b41e60(reinterpret_cast<uint8_t*>(rdi) + 8);
                if (DAT_1438cce00 != 2U) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_1412dcc90

// @f4 0x1412dcd10
namespace f4m_1412dcd10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void** FUN_1412dcd10(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            uint8_t* p = reinterpret_cast<uint8_t*>(old);
            FUN_141b41e60(p + 16);
            FUN_141b41e60(p + 8);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_1412dcd10

// @f4 0x1412dcdb0
namespace f4m_1412dcdb0 {
struct Ref {
    volatile long ref;
};
extern "C" void FUN_1412dc8d0(Ref*);
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager*, int*);
Ref** FUN_1412dcdb0(Ref** dst, Ref** src) {
    Ref* val = *src;
    Ref* old = *dst;
    if (val != old) {
        if (val) _InterlockedIncrement(&val->ref);
        *dst = val;
        if (old && _InterlockedDecrement(&old->ref) == 0) {
            FUN_1412dc8d0(old);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return dst;
}
}   // namespace f4m_1412dcdb0

// @f4 0x1412dce50
namespace f4m_1412dce50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1412df4e0;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void FUN_1412d9dc0(void* payload, void* info, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** FUN_1412dce50(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1412d9dc0(previous->payload, &DAT_1412df4e0, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_1412dce50

// @f4 0x1412dcef0
namespace f4m_1412dcef0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1412df4f0;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void FUN_1412d9ee0(void* payload, void* info, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** FUN_1412dcef0(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1412d9ee0(previous->payload, &DAT_1412df4f0, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_1412dcef0

// @f4 0x1412dcf90
namespace f4m_1412dcf90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1412df4e0;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void FUN_1412d9dc0(void* payload, void* info, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** FUN_1412dcf90(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1412d9dc0(previous->payload, &DAT_1412df4e0, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_1412dcf90
