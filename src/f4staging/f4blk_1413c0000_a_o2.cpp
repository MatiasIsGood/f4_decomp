// src/f4staging/f4blk_1413c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <utility>

// @f4 0x1413ca010
namespace f4m_1413ca010 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca010(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca010

// @f4 0x1413ca070
namespace f4m_1413ca070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca070(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca070

// @f4 0x1413ca0d0
namespace f4m_1413ca0d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void FUN_14270dc70(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* FUN_1413ca0d0(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::FUN_1413ca0d0(uint32_t deletionFlags)
{
    FUN_14270dc70(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413ca0d0

// @f4 0x1413ca130
namespace f4m_1413ca130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca130(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca130

// @f4 0x1413ca190
namespace f4m_1413ca190 {
struct MemoryManager1413ca190;
extern MemoryManager1413ca190 DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager1413ca190* pool, int* initFlag);
void FUN_141b0f2e0(MemoryManager1413ca190* pool, void* block, int flags);
void FUN_14270dc70(void* object);

// src: reasoned name (scalar deleting destructor: runs the destructor, then returns the block to the heap)
void* ScalarDeletingDestructor1413ca190(void* object, unsigned int flags)
{
    FUN_14270dc70(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1413ca190

// @f4 0x1413ca1f0
namespace f4m_1413ca1f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca1f0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca1f0

// @f4 0x1413ca250
namespace f4m_1413ca250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca250(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca250

// @f4 0x1413ca2b0
namespace f4m_1413ca2b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca2b0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca2b0

// @f4 0x1413ca310
namespace f4m_1413ca310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca310(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca310

// @f4 0x1413ca370
namespace f4m_1413ca370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca370(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca370

// @f4 0x1413ca3d0
namespace f4m_1413ca3d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca3d0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca3d0

// @f4 0x1413ca430
namespace f4m_1413ca430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca430(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca430

// @f4 0x1413ca490
namespace f4m_1413ca490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca490(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca490

// @f4 0x1413ca4f0
namespace f4m_1413ca4f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca4f0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca4f0

// @f4 0x1413ca550
namespace f4m_1413ca550 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca550(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca550

// @f4 0x1413ca5b0
namespace f4m_1413ca5b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca5b0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca5b0

// @f4 0x1413ca610
namespace f4m_1413ca610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca610(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca610

// @f4 0x1413ca670
namespace f4m_1413ca670 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void FUN_14270dc70(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* FUN_1413ca670(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::FUN_1413ca670(uint32_t deletionFlags)
{
    FUN_14270dc70(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413ca670

// @f4 0x1413ca6d0
namespace f4m_1413ca6d0 {
extern unsigned char DAT_1438cc980[]; // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager initFence

extern void FUN_14270dc70(void *thisPtr);                        // BSScript::NF_util::NativeFunctionBase::~NativeFunctionBase  // src: PDB 1.10.155
extern void FUN_141b0f450(void *cbuffer, void *initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void *cbuffer, void *ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, TESForm *, float, float, float, float>::`scalar deleting destructor'  // src: PDB 1.10.155
void *FUN_1413ca6d0(void *thisPtr, int shouldDeallocate)
{
    FUN_14270dc70(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_1413ca6d0

// @f4 0x1413ca730
namespace f4m_1413ca730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca730(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca730

// @f4 0x1413ca790
namespace f4m_1413ca790 {
struct MemoryManager;
struct HeapObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);
void FUN_14270dc70(HeapObject* object);

HeapObject* FUN_1413ca790(HeapObject* object, uint32_t destroyFlags)
{
    FUN_14270dc70(object);
    if (destroyFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1413ca790

// @f4 0x1413ca7f0
namespace f4m_1413ca7f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca7f0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca7f0

// @f4 0x1413ca850
namespace f4m_1413ca850 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ca850(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413ca850

// @f4 0x1413ca8b0
namespace f4m_1413ca8b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IFadeDoneCallback, vtable slot 0 is its scalar deleting destructor)
class IFadeDoneCallback
{
public:
	virtual ~IFadeDoneCallback() {}

	void* FUN_1413ca8b0(unsigned int flags);
};

void* IFadeDoneCallback::FUN_1413ca8b0(unsigned int flags)
{
	this->IFadeDoneCallback::~IFadeDoneCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1413ca8b0

// @f4 0x1413ca900
namespace f4m_1413ca900 {
// A refcounted object with a virtual destructor.
struct RefCounted
{
    virtual ~RefCounted();
    volatile long refCount;  // 0x08
};

// The functor that plays a Bink movie.
struct PlayBinkFunctor
{
    void* vtable;            // 0x00
    unsigned char pad08[8];
    void* name;              // 0x10
    unsigned char pad18[0x10];
    RefCounted* object;      // 0x28
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" int32_t DAT_1438cce00;
extern "C" void FUN_1412d45e0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// Destroys the functor and, when deleting is set, frees its storage.
extern "C" PlayBinkFunctor* FUN_1413ca900(PlayBinkFunctor* self, uint32_t deleting)
{
    RefCounted* object = self->object;
    if (object != 0)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    FUN_141b41e60(&self->name);
    FUN_1412d45e0(self);

    if ((deleting & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }
    return self;
}
}   // namespace f4m_1413ca900

// @f4 0x1413ca990
namespace f4m_1413ca990 {
struct Variant {
    uint64_t a;
    uint64_t b;
};

extern "C" uint32_t FUN_1404de1a0(Variant* v);
extern "C" void FUN_1426f0960(Variant* v);

bool FUN_1413ca990(void* unused, uint32_t (*fn)(void*, uint32_t, uint32_t), void* arg, uint32_t n, Variant* out)
{
    uint32_t r = fn(arg, n, 0);
    uint64_t t = 0;
    ((uint32_t*)&t)[0] = 3;
    Variant tmp;
    tmp.a = t;
    tmp.b = 0;
    uint64_t val;
    if (FUN_1404de1a0(&tmp) == 3) {
        val = r;
    } else {
        val = tmp.b;
    }
    uint64_t oldA = out->a;
    out->a = tmp.a;
    uint64_t oldB = out->b;
    tmp.a = oldA;
    tmp.b = oldB;
    out->b = val;
    FUN_1426f0960(&tmp);
    return true;
}
}   // namespace f4m_1413ca990

// @f4 0x1413caa10
namespace f4m_1413caa10 {
struct Count { uint32_t value; uint32_t reserved; };
struct SwapNode { Count count; void* link; };
typedef int (*SwapCallback)(void* a, int b, void* c, void* d);
int FUN_1404de1a0(SwapNode* n);
void FUN_1426f0960(SwapNode* n);
bool FUN_1413caa10(void* unused, SwapCallback cb, void* arg3, void* arg4, int arg5, SwapNode* head)
{
    int r = cb(arg4, arg5, nullptr, arg3);
    Count tmp = {};
    tmp.value = 3;
    SwapNode scratch;
    scratch.count = tmp;
    scratch.link = nullptr;
    int st = FUN_1404de1a0(&scratch);
    uint64_t nl = (st == 3) ? (uint64_t)(uint32_t)r : (uint64_t)scratch.link;
    uint64_t oc = *(uint64_t*)&scratch.count;
    uint64_t hc = *(uint64_t*)&head->count;
    *(uint64_t*)&head->count = oc;
    *(uint64_t*)&scratch.count = hc;
    uint64_t hl = (uint64_t)head->link;
    scratch.link = (void*)hl;
    head->link = (void*)nl;
    FUN_1426f0960(&scratch);
    return true;
}
}   // namespace f4m_1413caa10

// @f4 0x1413cac50
namespace f4m_1413cac50 {
typedef uint64_t (*HelperCallback1413cac50_15)(uint64_t, uint32_t, uint32_t);
uint64_t FUN_1413c6270(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1426f0960(uint64_t, uint64_t);

uint8_t FUN_1413cac50(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = reinterpret_cast<HelperCallback1413cac50_15>(arg2)(arg3, static_cast<uint32_t>(arg4), 0);
    FUN_1413c6270(reinterpret_cast<uintptr_t>(&localState1), callResult1, arg3);
    const uint64_t value3 = localState1.value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg5);
    *reinterpret_cast<uint64_t*>(arg5) = value3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg5 + 0x8);
    localState1.value1 = value4;
    const uint64_t value8 = localState1.value2;
    localState1.value2 = value6;
    *reinterpret_cast<uint64_t*>(arg5 + 0x8) = value8;
    FUN_1426f0960(reinterpret_cast<uintptr_t>(&localState1), arg5);
    return 1;
}
}   // namespace f4m_1413cac50

// @f4 0x1413cacb0
namespace f4m_1413cacb0 {
struct Handle_1413cacb0
{
    uint64_t first;
    uint64_t second;
};

typedef void* (*Callback_1413cacb0)(void* object, int index, void* extra, float a, float b, float c, float d);

Handle_1413cacb0* FUN_1413c6270(Handle_1413cacb0* out, void* value, void* object);
void FUN_1426f0960(Handle_1413cacb0* handle);

bool FUN_1413cacb0(void* unused, Callback_1413cacb0 callback, float a, float b, float c, float d, void* object, int index, Handle_1413cacb0* result)
{
    void* value = callback(object, index, 0, a, b, c, d);
    Handle_1413cacb0 temp;
    FUN_1413c6270(&temp, value, object);
    uint64_t oldFirst = result->first;
    result->first = temp.first;
    uint64_t oldSecond = result->second;
    temp.first = oldFirst;
    uint64_t tempSecond = temp.second;
    temp.second = oldSecond;
    result->second = tempSecond;
    FUN_1426f0960(&temp);
    return true;
}
}   // namespace f4m_1413cacb0

// @f4 0x1413cad50
namespace f4m_1413cad50 {
struct SwapPair {
    uint64_t first;
    uint64_t second;
};

extern "C" {
void FUN_1413c6040(SwapPair* self, void* value, void* arg);
void FUN_1426f0960(SwapPair* self);
}

typedef uint64_t (*CallFn)(void*, int32_t, int32_t, int32_t);

bool FUN_1413cad50(void* a1, CallFn a2, int32_t a3, void* a4, int32_t a5, SwapPair* a6)
{
    uint64_t result = a2(a4, a5, 0, a3);
    SwapPair local;
    FUN_1413c6040(&local, (void*)result, a4);

    uint64_t t1 = local.first;
    uint64_t t2 = a6->first;
    a6->first = t1;
    uint64_t t3 = a6->second;
    local.first = t2;
    uint64_t t4 = local.second;
    local.second = t3;
    a6->second = t4;

    FUN_1426f0960(&local);
    return true;
}
}   // namespace f4m_1413cad50

// @f4 0x1413cadc0
namespace f4m_1413cadc0 {
struct ScriptVM;
struct ScriptObject;
struct NativeArguments;
struct NativeFunction;

struct ScriptValue
{
    uintptr_t type;
    uintptr_t payload;
};

typedef ScriptObject* (*NativeCallback)(ScriptVM*, uint32_t, void*, uint32_t,
                                       const NativeArguments*);

void FUN_1413c6040(ScriptValue* value, ScriptObject* object, ScriptVM* vm);
void FUN_1426f0960(ScriptValue* value);

bool FUN_1413cadc0(NativeFunction*, NativeCallback callback, uint32_t argumentCount,
                   const NativeArguments* arguments, ScriptVM* vm, uint32_t stackId,
                   ScriptValue* destination)
{
    ScriptValue value;
    FUN_1413c6040(&value, callback(vm, stackId, 0, argumentCount, arguments), vm);
    std::swap(destination->type, value.type);
    std::swap(value.payload, destination->payload);
    FUN_1426f0960(&value);
    return true;
}
}   // namespace f4m_1413cadc0

// @f4 0x1413cae30
namespace f4m_1413cae30 {
typedef uint64_t (*HelperCallback1413cae30_15)(uint64_t, uint32_t, uint32_t);
uint64_t FUN_1413c5e10(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1426f0960(uint64_t, uint64_t);

uint8_t FUN_1413cae30(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = reinterpret_cast<HelperCallback1413cae30_15>(arg2)(arg3, static_cast<uint32_t>(arg4), 0);
    FUN_1413c5e10(reinterpret_cast<uintptr_t>(&localState1), callResult1, arg3);
    const uint64_t value3 = localState1.value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg5);
    *reinterpret_cast<uint64_t*>(arg5) = value3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg5 + 0x8);
    localState1.value1 = value4;
    const uint64_t value8 = localState1.value2;
    localState1.value2 = value6;
    *reinterpret_cast<uint64_t*>(arg5 + 0x8) = value8;
    FUN_1426f0960(reinterpret_cast<uintptr_t>(&localState1), arg5);
    return 1;
}
}   // namespace f4m_1413cae30

// @f4 0x1413cae90
namespace f4m_1413cae90 {
// src: PC_PDB_2019 0x1413cae90

class TESObjectREFR;
class BGSListForm;

namespace BSScript
{
    struct TypeInfo
    {
        void* m_type;                                   // 0x00
    };

    class Variable
    {
    public:
        TypeInfo VarType;                               // 0x00
        unsigned __int64 uiValue;                       // 0x08
    };

    namespace Internal
    {
        class VirtualMachine;
    }
}

typedef TESObjectREFR* (*StubFn)(BSScript::Internal::VirtualMachine*, unsigned int, void*,
                                 BGSListForm*, float, float, float, float);

void FUN_1413c5e10(BSScript::Variable& out, TESObjectREFR* object, BSScript::Internal::VirtualMachine* vm);
void FUN_1426f0960(BSScript::Variable& var);

bool FUN_1413cae90(BSScript::Variable& formal, StubFn apStub, BGSListForm* p1,
                   float p2, float p3, float p4, float p5,
                   BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID,
                   BSScript::Variable& arRetValue)
{
    (void)formal;

    TESObjectREFR* object = apStub(apVM, auiStackID, 0, p1, p2, p3, p4, p5);

    BSScript::Variable value;
    FUN_1413c5e10(value, object, apVM);

    BSScript::TypeInfo const type = value.VarType;
    value.VarType = arRetValue.VarType;
    arRetValue.VarType = type;

    unsigned __int64 const uiValue = value.uiValue;
    value.uiValue = arRetValue.uiValue;
    arRetValue.uiValue = uiValue;

    FUN_1426f0960(value);

    return true;
}
}   // namespace f4m_1413cae90

// @f4 0x1413caf40
namespace f4m_1413caf40 {
class TESObjectREFR;
class TESForm;

namespace BSScript {

class IVirtualMachine;
namespace Internal { class VirtualMachine; }

struct StaticFunctionTag
{
};

// src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
class TypeInfo
{
public:
    uintptr_t uiRawType;
};

// src: PC_PDB_2019 (BSScript::Variable, 16 bytes; its destructor releases the value)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    Variable& operator=(Variable&& arRHS)
    {
        TypeInfo type = arRHS.VarType;
        arRHS.VarType = VarType;
        VarType = type;
        unsigned __int64 value = arRHS.uiValue;
        arRHS.uiValue = uiValue;
        uiValue = value;
        return *this;
    }

    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08

private:
    void Cleanup();
};

}   // namespace BSScript

// BSScript::Internal::CreateVarFromValue<TESObjectREFR> (src: PC_PDB_2019)
BSScript::Variable FUN_1413c5e10(TESObjectREFR* apValue, BSScript::IVirtualMachine& arVM);

namespace BSScript {

// src: PC_PDB_2019 (BSScript::NativeFunction5<Base, R, A1..A5>)
template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeFunction5
{
public:
    struct DummyStruct
    {
    };

    template <class T1, class T2, class T3, class T4, class T5, class T6, int N, class Dummy>
    struct StubHandler
    {
        static bool CallStub(Variable& arSelf, R (*apStub)(IVirtualMachine*, unsigned int, void*, A1, A2, A3, A4, A5),
                             A1 p1, A2 p2, A3 p3, A4 p4, A5 p5,
                             Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue);
    };
};

}   // namespace BSScript

class BSScript::IVirtualMachine
{
};

class BSScript::Internal::VirtualMachine : public BSScript::IVirtualMachine
{
};

// src: PC_PDB_2019 0x1413caf40
// Calls the static native function and stores its result in the return variable.
template <>
template <>
bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR*, TESForm*, float, float, float, float>::StubHandler<
    TESObjectREFR*, TESForm*, float, float, float, float, 1,
    BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR*, TESForm*, float, float, float, float>::DummyStruct>::
    CallStub(Variable&, TESObjectREFR* (*apStub)(IVirtualMachine*, unsigned int, void*, TESForm*, float, float, float, float),
             TESForm* p1, float p2, float p3, float p4, float p5, Internal::VirtualMachine* apVM, unsigned int auiStackID,
             Variable& arRetValue)
{
    Variable kResult = FUN_1413c5e10(apStub(apVM, auiStackID, 0, p1, p2, p3, p4, p5), *apVM);
    arRetValue = static_cast<Variable&&>(kResult);
    return true;
}
}   // namespace f4m_1413caf40

// @f4 0x1413caff0
namespace f4m_1413caff0 {
typedef uint64_t (*HelperCallback1413caff0_15)(uint64_t, uint32_t, uint32_t);
uint64_t FUN_1413c64a0(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1426f0960(uint64_t, uint64_t);

uint8_t FUN_1413caff0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = reinterpret_cast<HelperCallback1413caff0_15>(arg2)(arg3, static_cast<uint32_t>(arg4), 0);
    FUN_1413c64a0(reinterpret_cast<uintptr_t>(&localState1), callResult1, arg3);
    const uint64_t value3 = localState1.value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg5);
    *reinterpret_cast<uint64_t*>(arg5) = value3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg5 + 0x8);
    localState1.value1 = value4;
    const uint64_t value8 = localState1.value2;
    localState1.value2 = value6;
    *reinterpret_cast<uint64_t*>(arg5 + 0x8) = value8;
    FUN_1426f0960(reinterpret_cast<uintptr_t>(&localState1), arg5);
    return 1;
}
}   // namespace f4m_1413caff0
