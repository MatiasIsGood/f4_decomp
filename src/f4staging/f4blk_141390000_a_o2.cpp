// src/f4staging/f4blk_141390000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14139a020
namespace f4m_14139a020 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a020(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a020

// @f4 0x14139a080
namespace f4m_14139a080 {
extern unsigned char DAT_1438cc980[];  // MemoryManager allocation buffer
extern unsigned DAT_1438cce00;         // MemoryManager initialization fence

extern void FUN_141b0f450(void* cbuffer, void* initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void* cbuffer, void* ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155
extern void FUN_14270dc70(void* self);                          // NativeFunctionBase::~NativeFunctionBase  // src: PDB 1.10.155

// BSScript::NativeFunction1<Actor,int,TESFaction *>::`scalar deleting destructor'  // src: PDB 1.10.155
void* FUN_14139a080(void* thisPtr, int shouldDeallocate)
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
}   // namespace f4m_14139a080

// @f4 0x14139a0e0
namespace f4m_14139a0e0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a0e0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a0e0

// @f4 0x14139a140
namespace f4m_14139a140 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a140(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a140

// @f4 0x14139a1a0
namespace f4m_14139a1a0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a1a0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a1a0

// @f4 0x14139a200
namespace f4m_14139a200 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a200(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a200

// @f4 0x14139a260
namespace f4m_14139a260 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a260(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a260

// @f4 0x14139a2c0
namespace f4m_14139a2c0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a2c0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a2c0

// @f4 0x14139a320
namespace f4m_14139a320 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a320(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a320

// @f4 0x14139a380
namespace f4m_14139a380 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a380(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a380

// @f4 0x14139a3e0
namespace f4m_14139a3e0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a3e0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a3e0

// @f4 0x14139a440
namespace f4m_14139a440 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a440(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a440

// @f4 0x14139a4a0
namespace f4m_14139a4a0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a4a0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a4a0

// @f4 0x14139a500
namespace f4m_14139a500 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a500(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a500

// @f4 0x14139a560
namespace f4m_14139a560 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a560(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a560

// @f4 0x14139a5c0
namespace f4m_14139a5c0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a5c0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a5c0

// @f4 0x14139a620
namespace f4m_14139a620 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a620(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a620

// @f4 0x14139a680
namespace f4m_14139a680 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a680(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a680

// @f4 0x14139a6e0
namespace f4m_14139a6e0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a6e0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a6e0

// @f4 0x14139a740
namespace f4m_14139a740 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a740(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a740

// @f4 0x14139a7a0
namespace f4m_14139a7a0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a7a0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a7a0

// @f4 0x14139a800
namespace f4m_14139a800 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a800(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a800

// @f4 0x14139a860
namespace f4m_14139a860 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a860(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a860

// @f4 0x14139a8c0
namespace f4m_14139a8c0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a8c0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a8c0

// @f4 0x14139a920
namespace f4m_14139a920 {
struct MemoryManager;
struct ManagedObject;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_14270dc70(ManagedObject* object);

ManagedObject* FUN_14139a920(ManagedObject* object, uint32_t flags)
{
    FUN_14270dc70(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14139a920

// @f4 0x14139a980
namespace f4m_14139a980 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a980(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a980

// @f4 0x14139a9e0
namespace f4m_14139a9e0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139a9e0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a9e0

// @f4 0x14139aa40
namespace f4m_14139aa40 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139aa40(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139aa40

// @f4 0x14139aaa0
namespace f4m_14139aaa0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139aaa0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139aaa0

// @f4 0x14139ab00
namespace f4m_14139ab00 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139ab00(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139ab00

// @f4 0x14139ab60
namespace f4m_14139ab60 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139ab60(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139ab60

// @f4 0x14139abc0
namespace f4m_14139abc0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139abc0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139abc0

// @f4 0x14139ac20
namespace f4m_14139ac20 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139ac20(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139ac20

// @f4 0x14139ac80
namespace f4m_14139ac80 {
struct MemoryManager;
struct Resource;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_14270dc70(Resource* resource);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

struct Resource
{
    void* vtable;

    Resource* FUN_14139ac80(uint32_t flags);
};

// Scalar deleting destructor: tears the object down and frees its memory when bit 0 of flags is set.
Resource* Resource::FUN_14139ac80(uint32_t flags)
{
    FUN_14270dc70(this);
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace f4m_14139ac80

// @f4 0x14139ace0
namespace f4m_14139ace0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139ace0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139ace0

// @f4 0x14139ad40
namespace f4m_14139ad40 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139ad40(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139ad40

// @f4 0x14139ada0
namespace f4m_14139ada0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139ada0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139ada0

// @f4 0x14139ae00
namespace f4m_14139ae00 {
struct MemoryManager;
struct ScriptObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_14270dc70(ScriptObject* object);

struct ScriptObject
{
    ScriptObject* FUN_14139ae00(uint32_t deletionFlags);
};

ScriptObject* ScriptObject::FUN_14139ae00(uint32_t deletionFlags)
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
}   // namespace f4m_14139ae00

// @f4 0x14139ae60
namespace f4m_14139ae60 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139ae60(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139ae60

// @f4 0x14139aec0
namespace f4m_14139aec0 {
struct MemoryManager;
struct NativeFunctionBase
{
    NativeFunctionBase* FUN_14139aec0(uint32_t flags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14270dc70(NativeFunctionBase* function);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

NativeFunctionBase* NativeFunctionBase::FUN_14139aec0(uint32_t flags)
{
    FUN_14270dc70(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14139aec0

// @f4 0x14139af20
namespace f4m_14139af20 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139af20(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139af20

// @f4 0x14139af80
namespace f4m_14139af80 {
struct MemoryManager;
struct NativeFunction;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_14270dc70(NativeFunction* resource);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

struct NativeFunction
{
    void* vtable;

    NativeFunction* FUN_14139af80(uint32_t flags);
};

// Scalar deleting destructor: tears the object down and frees its memory when bit 0 of flags is set.
NativeFunction* NativeFunction::FUN_14139af80(uint32_t flags)
{
    FUN_14270dc70(this);
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace f4m_14139af80

// @f4 0x14139afe0
namespace f4m_14139afe0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_14139afe0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139afe0
