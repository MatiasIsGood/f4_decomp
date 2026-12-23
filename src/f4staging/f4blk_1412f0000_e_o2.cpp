// src/f4staging/f4blk_1412f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1412fe010
namespace f4m_1412fe010 {
void FUN_1426ed160(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1412fe010(char* arg0, char* arg1, char* arg2, char* arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg2);
    if (value2 != 0) {
        FUN_1426ed160(value2);
    }
    char* value5 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value5;
    char* value6 = *reinterpret_cast<char**>(arg3);
    if (value6 != 0) {
        long value7 = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace f4m_1412fe010

// @f4 0x1412fe230
namespace f4m_1412fe230 {
void FUN_1426ed160(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1412fe230(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        FUN_1426ed160(value2);
    }
    return arg0;
}
}   // namespace f4m_1412fe230

// @f4 0x1412fe4d0
namespace f4m_1412fe4d0 {
extern char DAT_142d8eba8;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1412fe4d0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8eba8;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412fe4d0

// @f4 0x1412fe510
namespace f4m_1412fe510 {
extern char DAT_142d8eb90;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1412fe510(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8eb90;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412fe510

// @f4 0x1412fe550
namespace f4m_1412fe550 {
extern char DAT_142d8eb78;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1412fe550(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8eb78;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412fe550

// @f4 0x1412fe590
namespace f4m_1412fe590 {
extern char DAT_142d8ebd8;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1412fe590(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8ebd8;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412fe590

// @f4 0x1412fe5d0
namespace f4m_1412fe5d0 {
extern char DAT_142d8ebc0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1412fe5d0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8ebc0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412fe5d0

// @f4 0x1412fea30
namespace f4m_1412fea30 {
struct ArrayHeap;
struct ArrayCount;
void FUN_141b10fd0(ArrayHeap* heap) throw();
void FUN_141b10d00(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { FUN_141b10fd0(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { FUN_141b10d00(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A value (starts at zero) and an array.  src: reasoned name
struct Tracker1412fea30 {
    uint32_t value;
    Array array;

    Tracker1412fea30();
};

Tracker1412fea30::Tracker1412fea30()
    : value(0)
{
}
}   // namespace f4m_1412fea30

// @f4 0x1412feae0
namespace f4m_1412feae0 {
struct ArrayHeap;
struct ArrayCount;
void FUN_141b10fd0(ArrayHeap* heap) throw();
void FUN_141b10d00(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { FUN_141b10fd0(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { FUN_141b10d00(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A value (starts at zero) and an array.  src: reasoned name
struct Tracker1412feae0 {
    uint32_t value;
    Array array;

    Tracker1412feae0();
};

Tracker1412feae0::Tracker1412feae0()
    : value(0)
{
}
}   // namespace f4m_1412feae0

// @f4 0x1412feb70
namespace f4m_1412feb70 {
struct GameScript_Anonymous_namespace_HitFilter;  // GameScript::`anonymous_namespace'::HitFilter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<GameScript::`anonymous_namespace'::HitFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_HitFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1412feb70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void GameScript_Anonymous_namespace_HitFilterArray::FUN_1412feb70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1412feb70

// @f4 0x1412febb0
namespace f4m_1412febb0 {
struct GameScript_Anonymous_namespace_MagicEffectApplyFilter;  // GameScript::`anonymous_namespace'::MagicEffectApplyFilter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<GameScript::`anonymous_namespace'::MagicEffectApplyFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_MagicEffectApplyFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1412febb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void GameScript_Anonymous_namespace_MagicEffectApplyFilterArray::FUN_1412febb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1412febb0

// @f4 0x1412feeb0
namespace f4m_1412feeb0 {
extern "C" void FUN_1413013b0(void* self, int flag);
extern "C" int FUN_1426ed210(void* self);
extern "C" void FUN_1426ebfa0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct FUN_1412feeb0_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_1412feeb0(FUN_1412feeb0_Struct* self)
{
    void* ref = self->unk08;
    if (ref != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(ref)) == 0) {
            FUN_1413013b0(ref, 1);
        }
    }
    void* obj = self->unk00;
    if (obj != nullptr) {
        if (FUN_1426ed210(obj) == 0) {
            FUN_1426ebfa0(obj);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_1412feeb0

// @f4 0x1412fef30
namespace f4m_1412fef30 {
extern "C" void FUN_1413014b0(void* self, int flag);
extern "C" int FUN_1426ed210(void* self);
extern "C" void FUN_1426ebfa0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct FUN_1412feeb0_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_1412fef30(FUN_1412feeb0_Struct* self)
{
    void* ref = self->unk08;
    if (ref != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(ref)) == 0) {
            FUN_1413014b0(ref, 1);
        }
    }
    void* obj = self->unk00;
    if (obj != nullptr) {
        if (FUN_1426ed210(obj) == 0) {
            FUN_1426ebfa0(obj);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_1412fef30

// @f4 0x1412fefb0
namespace f4m_1412fefb0 {
extern int DAT_1438cce00; extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* state);
void FUN_1412f9b80(void* p, void (*fn)(), bool flag); void FUN_1413033b0();
struct SharedBlock_1412fefb0 { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder_1412fefb0 { void* owner; SharedBlock_1412fefb0* block; void Release(); };
void SharedHolder_1412fefb0::Release() { SharedBlock_1412fefb0* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { FUN_1412f9b80(b->data, &FUN_1413033b0, true); if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00); ((MemoryManager*)DAT_1438cc980)->Deallocate(b, false); } }
}   // namespace f4m_1412fefb0
