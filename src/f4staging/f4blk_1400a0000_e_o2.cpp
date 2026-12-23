// src/f4staging/f4blk_1400a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1400ae020
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1400ae020 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_1400ae020(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae020
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1400ae090
namespace f4m_1400ae090 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400dfee0(void* object);

void* FUN_1400ae090(void* object, unsigned int flags)
{
    FUN_1400dfee0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae090

// @f4 0x1400ae0f0
namespace f4m_1400ae0f0 {
struct MemoryPool;

void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);

extern MemoryPool DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_1400ae0f0(void* object, int flags)
{
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400ae0f0

// @f4 0x1400ae140
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400ae140 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400ae140(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae140
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae190
namespace f4m_1400ae190 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_142c52548[];
extern unsigned char DAT_1438cc980[];
void* FUN_140699cc0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1400ae190(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c52548;
    if (apArg1->m18 != 0)
    {
        void* value = apArg1->m18;
        apArg1->m18 = 0;
        FUN_140699cc0(value);
    }
    if (apArg1->m18 != 0)
    {
        FUN_140699cc0(apArg1->m18);
    }
    apArg1->m0 = DAT_142c4bdf0;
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
}   // namespace f4m_1400ae190

// @f4 0x1400ae220
namespace f4m_1400ae220 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* a, void* b, int zero);
extern "C" void FUN_140e25a70(void* p);
extern "C" void* DAT_142c4bdf0;
void* FUN_1400ae220(void* self, uint32_t flag)
{
    FUN_140e25a70((char*)self + 0x18);
    *(void**)self = &DAT_142c4bdf0;
    if (flag & 1) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400ae220

// @f4 0x1400ae290
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400ae290 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400ae290(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae290
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae2e0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400ae2e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400ae2e0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae2e0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae330
namespace f4m_1400ae330 {
extern "C" {
void FUN_1400b37c0();
void FUN_1400a6d50(void* member, void (*callback)(), bool destroy);
void FUN_141b0f450(void* allocator, uint32_t* state);
void FUN_141b0f2e0(void* allocator, void* object, uint32_t flags);

extern const uintptr_t DAT_142c4bdf0[];
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

// src: reasoned name from the BSExtraData vtable and conditional deallocation.
void* DestroyExtraData(uint8_t* object, uint32_t flags)
{
    FUN_1400a6d50(object + 0x20, FUN_1400b37c0, true);
    *reinterpret_cast<const uintptr_t**>(object) = DAT_142c4bdf0;

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400ae330

// @f4 0x1400ae3a0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400ae3a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400ae3a0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae3a0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae3f0
namespace f4m_1400ae3f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_1400aa980(void* a);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, int c);
class BSExtraData { public: virtual void f() {} char pad[8]; };
BSExtraData* FUN_1400ae3f0(BSExtraData* self, uint32_t flags)
{
    FUN_1400aa980((char*)self + 0x60);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400ae3f0

// @f4 0x1400ae460
namespace f4m_1400ae460 {
class ExtraAttachedArrows3D {
public:
    void* FUN_1400ae460(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400c15b0(void* object);

void* ExtraAttachedArrows3D::FUN_1400ae460(unsigned int flags)
{
    FUN_1400c15b0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400ae460

// @f4 0x1400ae4c0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400ae4c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400ae4c0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae4c0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae510
namespace f4m_1400ae510 {
class ExtraBoneScaleMap {
public:
    void* FUN_1400ae510(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400abd50(void* object);

void* ExtraBoneScaleMap::FUN_1400ae510(unsigned int flags)
{
    FUN_1400abd50(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400ae510

// @f4 0x1400ae570
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400ae570 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400ae570(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae570
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae5c0
namespace f4m_1400ae5c0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_1401690c0(void* a);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, int c);
class BSExtraData { public: virtual void f() {} char pad[8]; };
BSExtraData* FUN_1400ae5c0(BSExtraData* self, uint32_t flags)
{
    FUN_1401690c0((char*)self + 0x18);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400ae5c0

// @f4 0x1400ae630
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400ae630 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400ae630(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae630
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae680
namespace f4m_1400ae680 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, int c);
class ExtraCollisionData { public: virtual void f() {} char pad[8]; };
class BSExtraData { public: virtual void g() {} char pad[8]; };
char* FUN_1400ae680(char* self, uint32_t flags)
{
    void* p = *(void**)(self + 0x18);
    ((ExtraCollisionData*)self)->ExtraCollisionData::ExtraCollisionData();
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400ae680

// @f4 0x1400ae730
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400ae730 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400ae730(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae730
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae780
namespace f4m_1400ae780 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_1400ab390(void* a);
void FUN_141b10fc0(void* a);
void FUN_141b11250(void* a);
void FUN_140034fd0(void* a);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, int c);
class BSExtraData { public: virtual void f() {} char pad[8]; };
char* FUN_1400ae780(char* self, uint32_t flags)
{
    FUN_1400ab390(self + 0x68);
    BSTArrayHeapAllocator* a = (BSTArrayHeapAllocator*)(self + 0x48);
    if (a->data) {
        a->Deallocate();
        *(uint32_t*)(self + 0x58) = 0;
    }
    FUN_141b10fc0(self + 0x58);
    FUN_141b11250(self + 0x48);
    FUN_140034fd0(self + 0x20);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400ae780

// @f4 0x1400ae820
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400ae820 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400ae820(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae820
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae870
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400ae870 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400ae870(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae870
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae8c0
namespace f4m_1400ae8c0 {
class ExtraCulledBone {
public:
    void* FUN_1400ae8c0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400b78e0(void* object);

void* ExtraCulledBone::FUN_1400ae8c0(unsigned int flags)
{
    FUN_1400b78e0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400ae8c0

// @f4 0x1400ae920
namespace f4m_1400ae920 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1401f67e0(void* object);

void* FUN_1400ae920(void* object, unsigned int flags)
{
    FUN_1401f67e0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae920

// @f4 0x1400ae980
namespace f4m_1400ae980 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(void* a);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, int c);
class BSExtraData { public: virtual void f() {} char pad[8]; };
BSExtraData* FUN_1400ae980(BSExtraData* self, uint32_t flags)
{
    FUN_141b41e60((char*)self + 0x18);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400ae980

// @f4 0x1400ae9f0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400ae9f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400ae9f0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae9f0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aea40
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400aea40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400aea40(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400aea40
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aea90
namespace f4m_1400aea90 {
class ExtraFXPickNodes {
public:
    void* FUN_1400aea90(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400abf70(void* object);

void* ExtraFXPickNodes::FUN_1400aea90(unsigned int flags)
{
    FUN_1400abf70(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400aea90

// @f4 0x1400aeaf0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400aeaf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400aeaf0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400aeaf0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aeb40
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400aeb40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400aeb40(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400aeb40
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aeb90
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400aeb90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400aeb90(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400aeb90
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aebe0
namespace f4m_1400aebe0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b111f0(void*);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

class BSExtraData {
public:
    virtual ~BSExtraData() {}
};

struct Arr {
    void* data;
    uint64_t pad;
    uint32_t size;
};

struct S : BSExtraData {
    char pad[0x10];
    Arr arr;
};

void* FUN_1400aebe0(S* self, uint32_t flags)
{
    if (self->arr.data) {
        FUN_141b111f0(&self->arr);
        self->arr.size = 0;
    }
    FUN_141b10fc0(&self->arr.size);
    FUN_141b11250(&self->arr);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400aebe0

// @f4 0x1400aec70
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400aec70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400aec70(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400aec70
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aecc0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400aecc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400aecc0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400aecc0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aed10
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400aed10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400aed10(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400aed10
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aed60
namespace f4m_1400aed60 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

class ExtraGIDBuffer { public: virtual ~ExtraGIDBuffer() {} };
class BSExtraData { public: virtual ~BSExtraData() {} };

struct S {
    char pad[0x18];
    void* sub;
};

void* FUN_1400aed60(S* self, uint32_t flags)
{
    void* sub = self->sub;
    ((ExtraGIDBuffer*)self)->ExtraGIDBuffer::ExtraGIDBuffer();
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, sub, 0);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400aed60

// @f4 0x1400aee10
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400aee10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400aee10(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400aee10
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aee60
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400aee60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400aee60(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400aee60
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aeeb0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400aeeb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400aeeb0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400aeeb0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aef00
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400aef00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400aef00(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400aef00
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aef50
namespace f4m_1400aef50 {
extern const unsigned char DAT_142c4bdf0[];  // BSExtraData vftable
extern unsigned char DAT_1438cc980[];        // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;           // MemoryManager initFence

extern void FUN_141b0f450(void *cbuffer, void *initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void *cbuffer, void *ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// ExtraHealth::`scalar deleting destructor'  // src: PDB 1.10.155
void *FUN_1400aef50(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<const void **>(thisPtr) = DAT_142c4bdf0;

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_1400aef50

// @f4 0x1400aefa0
namespace f4m_1400aefa0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400aefa0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bdf0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400aefa0

// @f4 0x1400aeff0
namespace f4m_1400aeff0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b111f0(void*);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

class BSExtraData {
public:
    virtual ~BSExtraData() {}
};

struct Arr {
    void* data;
    uint64_t pad;
    uint32_t size;
};

struct S : BSExtraData {
    char pad[0x10];
    Arr arr;
};

void* FUN_1400aeff0(S* self, uint32_t flags)
{
    if (self->arr.data) {
        FUN_141b111f0(&self->arr);
        self->arr.size = 0;
    }
    FUN_141b10fc0(&self->arr.size);
    FUN_141b11250(&self->arr);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400aeff0
