// src/f4staging/f4blk_141e00000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141e06030
namespace f4m_141e06030 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141e250e0(void* apThis);

void FUN_141e06030(void* apThis)
{
	if (apThis)
		FUN_141e250e0(apThis);
}
}   // namespace f4m_141e06030

// @f4 0x141e06050
namespace f4m_141e06050 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e06050(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06050

// @f4 0x141e06060
namespace f4m_141e06060 {
void FUN_141e250e0(void* pObject, int flag);

void* FUN_141e06060()
{
    char object[0x60];
    FUN_141e250e0(object, 0);
    return *(void**)object;
}
}   // namespace f4m_141e06060

// @f4 0x141e06160
namespace f4m_141e06160 {
// Empty stub: returns immediately without touching any state.
void FUN_141e06160() {
}
}   // namespace f4m_141e06160

// @f4 0x141e06170
namespace f4m_141e06170 {
// Empty stub: returns immediately without touching any state.
void FUN_141e06170() {
}
}   // namespace f4m_141e06170

// @f4 0x141e06180
namespace f4m_141e06180 {
// Empty stub: returns immediately without touching any state.
void FUN_141e06180() {
}
}   // namespace f4m_141e06180

// @f4 0x141e06190
namespace f4m_141e06190 {
// Empty stub: returns immediately without touching any state.
void FUN_141e06190() {
}
}   // namespace f4m_141e06190

// @f4 0x141e061a0
namespace f4m_141e061a0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e061a0() {
}
}   // namespace f4m_141e061a0

// @f4 0x141e061b0
namespace f4m_141e061b0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e061b0() {
}
}   // namespace f4m_141e061b0

// @f4 0x141e061c0
namespace f4m_141e061c0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e061c0() {
}
}   // namespace f4m_141e061c0

// @f4 0x141e061d0
namespace f4m_141e061d0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e061d0() {
}
}   // namespace f4m_141e061d0

// @f4 0x141e061e0
namespace f4m_141e061e0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e061e0() {
}
}   // namespace f4m_141e061e0

// @f4 0x141e061f0
namespace f4m_141e061f0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e061f0() {
}
}   // namespace f4m_141e061f0

// @f4 0x141e06200
namespace f4m_141e06200 {
// Empty stub: returns immediately without touching any state.
void FUN_141e06200() {
}
}   // namespace f4m_141e06200

// @f4 0x141e06210
namespace f4m_141e06210 {
// Empty stub: returns immediately without touching any state.
void FUN_141e06210() {
}
}   // namespace f4m_141e06210

// @f4 0x141e06220
namespace f4m_141e06220 {
// Empty stub: returns immediately without touching any state.
void FUN_141e06220() {
}
}   // namespace f4m_141e06220

// @f4 0x141e06230
namespace f4m_141e06230 {
void FUN_141df6320();

void FUN_141e06230(void)
{
    FUN_141df6320();
    return;
}
}   // namespace f4m_141e06230

// @f4 0x141e06240
namespace f4m_141e06240 {
// src: PC_PDB_2019 0x141e06240
class hclBoneSpaceDeformer {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclBoneSpaceDeformer::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e06240

// @f4 0x141e06250
namespace f4m_141e06250 {
extern uint32_t DAT_145b02960;
extern void *DAT_142c175d0;

struct DeferredTask_141e06250
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ThreadContext_141e06250
{
    uint8_t unk00[0x58];
    DeferredTask_141e06250* unk58;
};

void FUN_141e06250(DeferredTask_141e06250* task)
{
    if (task == 0)
        return;
    void* tls = ((void* (*)(uint32_t))DAT_142c175d0)(DAT_145b02960);
    ThreadContext_141e06250* context = (ThreadContext_141e06250*)tls;
    DeferredTask_141e06250* queue = context->unk58;
    void** vtable = *(void***)queue;
    ((void (__stdcall *)(DeferredTask_141e06250*, DeferredTask_141e06250*, uint32_t))vtable[2])(queue, task, 0x58);
}
}   // namespace f4m_141e06250

// @f4 0x141e06290
namespace f4m_141e06290 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141df6320(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141e06290(void* self, uint32_t flags) {
    FUN_141df6320(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace f4m_141e06290

// @f4 0x141e062f0
namespace f4m_141e062f0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dd1ac8;

void FUN_141e062f0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dd1ac8;
    }
}
}   // namespace f4m_141e062f0

// @f4 0x141e06310
namespace f4m_141e06310 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e06310(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06310

// @f4 0x141e06320
namespace f4m_141e06320 {
extern unsigned char DAT_142dd1ac8[];

void* FUN_141e06320()
{
    return DAT_142dd1ac8;
}
}   // namespace f4m_141e06320

// @f4 0x141e06330
namespace f4m_141e06330 {
extern uint8_t DAT_142dd1a78;

void FUN_141e06330(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dd1a78;
    }
}
}   // namespace f4m_141e06330

// @f4 0x141e06350
namespace f4m_141e06350 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e06350(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06350

// @f4 0x141e06360
namespace f4m_141e06360 {
extern unsigned char DAT_142dd1a78[];

void* FUN_141e06360()
{
    return DAT_142dd1a78;
}
}   // namespace f4m_141e06360

// @f4 0x141e06370
namespace f4m_141e06370 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd1a78[];

Object* FUN_141e06370(Object* apArg1)
{
    apArg1->m0 = DAT_142dd1a78;
    return apArg1;
}
}   // namespace f4m_141e06370

// @f4 0x141e06380
namespace f4m_141e06380 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd1ac8[];

Object* FUN_141e06380(Object* apArg1)
{
    apArg1->m0 = DAT_142dd1ac8;
    return apArg1;
}
}   // namespace f4m_141e06380

// @f4 0x141e06390
namespace f4m_141e06390 {
// src: PC_PDB_2019 0x141e06390
class hknpGroupCollisionFilter {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpGroupCollisionFilter::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e06390

// @f4 0x141e063a0
namespace f4m_141e063a0 {
void* FUN_141e063a0(__int64, void* p)
{
    return p;
}
}   // namespace f4m_141e063a0

// @f4 0x141e063b0
namespace f4m_141e063b0 {
extern unsigned char DAT_146574cc0[];

void* FUN_141e063b0()
{
    return DAT_146574cc0;
}
}   // namespace f4m_141e063b0

// @f4 0x141e063c0
namespace f4m_141e063c0 {
extern uint8_t DAT_142dba678;

void FUN_141e063c0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dba678;
    }
}
}   // namespace f4m_141e063c0

// @f4 0x141e063e0
namespace f4m_141e063e0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e063e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e063e0

// @f4 0x141e063f0
namespace f4m_141e063f0 {
extern unsigned char DAT_142dba678[];

void* FUN_141e063f0()
{
    return DAT_142dba678;
}
}   // namespace f4m_141e063f0

// @f4 0x141e06400
namespace f4m_141e06400 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dba678[];

Object* FUN_141e06400(Object* apArg1)
{
    apArg1->m0 = DAT_142dba678;
    return apArg1;
}
}   // namespace f4m_141e06400

// @f4 0x141e06410
namespace f4m_141e06410 {
// src: PC_PDB_2019 0x141e06410
class hknpLinearSurfaceVelocity {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpLinearSurfaceVelocity::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e06410

// @f4 0x141e06420
namespace f4m_141e06420 {
extern unsigned char DAT_146574d40[];

void* FUN_141e06420()
{
    return DAT_146574d40;
}
}   // namespace f4m_141e06420

// @f4 0x141e06430
namespace f4m_141e06430 {
extern unsigned char DAT_146574d90[];

void* FUN_141e06430()
{
    return DAT_146574d90;
}
}   // namespace f4m_141e06430

// @f4 0x141e06440
namespace f4m_141e06440 {
// Empty stub: returns immediately without touching any state.
void FUN_141e06440() {
}
}   // namespace f4m_141e06440

// @f4 0x141e06450
namespace f4m_141e06450 {
class hkFinishLoadedObjectFlag
{
public:
    int unk00;
};

class hknpLodShape
{
public:
    hknpLodShape(hkFinishLoadedObjectFlag finishing) throw();
};

// src: PC_PDB_2019 0x141e06450
void finishLoadedObjecthknpLodShape(hknpLodShape* p, int finishing)
{
    if (p)
    {
        hkFinishLoadedObjectFlag flag;
        flag.unk00 = finishing;
        new (p) hknpLodShape(flag);
    }
}
}   // namespace f4m_141e06450

// @f4 0x141e06470
namespace f4m_141e06470 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e06470(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06470

// @f4 0x141e06480
namespace f4m_141e06480 {
// src: PC_PDB_2019 0x141e06480

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
    int m_finishing; // 0x00
};

class hknpLodShape
{
public:
    hknpLodShape(hkFinishLoadedObjectFlag flag);

    void* m_unknown00;
    void* m_unknown08;
    void* m_unknown10;
    void* m_unknown18;
    void* m_unknown20;
    void* m_unknown28;
    void* m_unknown30;
    void* m_unknown38;
    void* m_unknown40;
    void* m_unknown48;
    void* m_unknown50;
    void* m_unknown58;
    void* m_unknown60;
    void* m_unknown68;
    void* m_unknown70;
    void* m_unknown78;
    void* m_unknown80;
    void* m_unknown88;
    void* m_unknown90;
    void* m_unknown98;
    void* m_unknowna0;
    void* m_unknowna8;
    void* m_unknownb0;
    void* m_unknownb8;
    void* m_unknownc0;
    void* m_unknownc8;
    void* m_unknownd0;
    void* m_unknownd8;
    void* m_unknowne0;
    void* m_unknowne8;
    void* m_unknownf0;
    void* m_unknownf8;
    void* m_unknown100;
    void* m_unknown108;
    void* m_unknown110;
    void* m_unknown118;
    void* m_unknown120;
    void* m_unknown128;
    void* m_unknown130;
    void* m_unknown138;
};

void* FUN_141e06480()
{
    const hkFinishLoadedObjectFlag flag = hkFinishLoadedObjectFlag();
    hknpLodShape local(flag);
    return local.m_unknown00;
}
}   // namespace f4m_141e06480

// @f4 0x141e064d0
namespace f4m_141e064d0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e064d0() {
}
}   // namespace f4m_141e064d0

// @f4 0x141e064e0
namespace f4m_141e064e0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e064e0() {
}
}   // namespace f4m_141e064e0

// @f4 0x141e064f0
namespace f4m_141e064f0 {
void FUN_141f93440(void* object);

void FUN_141e064f0(void* object)
{
    if (object != 0)
        FUN_141f93440(object);
}
}   // namespace f4m_141e064f0

// @f4 0x141e06510
namespace f4m_141e06510 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e06510(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06510

// @f4 0x141e06520
namespace f4m_141e06520 {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag_141de9030
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void FUN_141f93440(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag_141de9030 flag);
}

void* FUN_141e06520()
{
    hkFinishLoadedObjectFlag_141de9030 flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    FUN_141f93440(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141e06520

// @f4 0x141e06590
namespace f4m_141e06590 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141e14890(void* apThis);

void FUN_141e06590(void* apThis)
{
	if (apThis)
		FUN_141e14890(apThis);
}
}   // namespace f4m_141e06590

// @f4 0x141e065b0
namespace f4m_141e065b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e065b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e065b0

// @f4 0x141e065c0
namespace f4m_141e065c0 {
// src: PC_PDB_2019 0x141e065c0
// getVtablehknpMaskedShapeMaskWrapper
// Returns the vtable pointer a freshly constructed masked shape wrapper carries in
// its first word.

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishLoadedObject(0) {}

    int m_finishLoadedObject;
};

class hknpMaskedShape
{
public:
    class MaskWrapper
    {
    public:
        void* m_vtable;              // 0x00, set by the constructor
        unsigned char m_data[0x8];   // 0x08
    };
};

void FUN_141e14890(hknpMaskedShape::MaskWrapper* wrapper, hkFinishLoadedObjectFlag flag);

void* getVtablehknpMaskedShapeMaskWrapper()
{
    hknpMaskedShape::MaskWrapper u;
    FUN_141e14890(&u, hkFinishLoadedObjectFlag());
    return u.m_vtable;
}
}   // namespace f4m_141e065c0

// @f4 0x141e065e0
namespace f4m_141e065e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141e14460(void* apThis);

void FUN_141e065e0(void* apThis)
{
	if (apThis)
		FUN_141e14460(apThis);
}
}   // namespace f4m_141e065e0

// @f4 0x141e06600
namespace f4m_141e06600 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e06600(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06600

// @f4 0x141e06610
namespace f4m_141e06610 {
// src: REASONED 0x141e06610
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hknpMaskedShape
{
public:
	hknpMaskedShape(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtablehknpMaskedShape()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hknpMaskedShape obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141e06610

// @f4 0x141e06660
namespace f4m_141e06660 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141e06660;

struct Object_141e06660
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_142dba190[];

void FUN_141e06660(Object_141e06660* apArg1)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = DAT_142dba190;
        apArg1->m10 = 0;
        apArg1->m18 = 0;
        apArg1->m20 = 0;
    }
}
}   // namespace f4m_141e06660

// @f4 0x141e06690
namespace f4m_141e06690 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e06690(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06690

// @f4 0x141e066a0
namespace f4m_141e066a0 {
extern unsigned char DAT_142dba190[];

void* FUN_141e066a0()
{
    return DAT_142dba190;
}
}   // namespace f4m_141e066a0

// @f4 0x141e066b0
namespace f4m_141e066b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_142dba190[];

Object* FUN_141e066b0(Object* apArg1)
{
    apArg1->m0 = DAT_142dba190;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    return apArg1;
}
}   // namespace f4m_141e066b0

// @f4 0x141e066d0
namespace f4m_141e066d0 {
// src: PC_PDB_2019 0x141e066d0
class hknpMaterialLibrary {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpMaterialLibrary::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e066d0

// @f4 0x141e066e0
namespace f4m_141e066e0 {
extern unsigned char DAT_146575060[];

void* FUN_141e066e0()
{
    return DAT_146575060;
}
}   // namespace f4m_141e066e0

// @f4 0x141e066f0
namespace f4m_141e066f0 {
extern uint8_t DAT_142e918f8;

void FUN_141e066f0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e918f8;
    }
}
}   // namespace f4m_141e066f0

// @f4 0x141e06710
namespace f4m_141e06710 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e06710(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06710

// @f4 0x141e06720
namespace f4m_141e06720 {
extern unsigned char DAT_142e918f8[];

void* FUN_141e06720()
{
    return DAT_142e918f8;
}
}   // namespace f4m_141e06720

// @f4 0x141e068f0
namespace f4m_141e068f0 {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl DAT_14382a4d0;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (hkBaseObject)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}
    virtual const void* getClassType() const;
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const throw();  // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable long m_countAndSize;  // 08
        struct
        {
            short m_referenceCount;            // 08
            unsigned short m_memSizeAndFlags;  // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: Havok (hkArrayUtil::destruct)
namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            t[i].~T();
    }
}

// src: Havok (hkArray layout and flags)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    __forceinline ~hkArray() { clearAndDeallocate(); }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    __forceinline void releaseMemory()
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    }

    __forceinline void clearAndDeallocate()
    {
        clear();
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    ~hkStringPtr() throw();

    const char* m_stringAndFlag;
};

class hknpMaterial : public hkReferencedObject
{
};

// src: Havok (hknpMaterialDescriptor, 24 bytes)
struct hknpMaterialDescriptor
{
    hkStringPtr m_name;                   // 00
    hkRefPtr<hknpMaterial> m_material;    // 08
    unsigned short m_materialId;          // 10
};

// src: PC_PDB_2019 (class hknpMaterialPalette, 32 bytes)
class __declspec(novtable) hknpMaterialPalette : public hkReferencedObject
{
public:
    virtual ~hknpMaterialPalette() throw();

    hkArray<hknpMaterialDescriptor, hkContainerHeapAllocator> m_entries;  // 10
};

// src: PC_PDB_2019 0x141e068f0
hknpMaterialPalette::~hknpMaterialPalette() throw()
{
}
}   // namespace f4m_141e068f0

// @f4 0x141e069e0
namespace f4m_141e069e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141e069e0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e069e0

// @f4 0x141e06a30
namespace f4m_141e06a30 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void FUN_141e068f0(hkReferencedObject* self);

void* FUN_141e06a30(hkReferencedObject* self, unsigned int flags)
{
    FUN_141e068f0(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141e06a30

// @f4 0x141e06d50
namespace f4m_141e06d50 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1416e6fb0(void* apThis);

void FUN_141e06d50(void* apThis)
{
	if (apThis)
		FUN_1416e6fb0(apThis);
}
}   // namespace f4m_141e06d50

// @f4 0x141e06d70
namespace f4m_141e06d70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e06d70(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06d70

// @f4 0x141e06d80
namespace f4m_141e06d80 {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag_141de9030
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void FUN_1416e6fb0(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag_141de9030 flag);
}

void* FUN_141e06d80()
{
    hkFinishLoadedObjectFlag_141de9030 flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    FUN_1416e6fb0(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141e06d80

// @f4 0x141e06dd0
namespace f4m_141e06dd0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e06dd0() {
}
}   // namespace f4m_141e06dd0

// @f4 0x141e06de0
namespace f4m_141e06de0 {
void FUN_1418ebb90(void* object);

void FUN_141e06de0(void* object)
{
    if (object != 0)
        FUN_1418ebb90(object);
}
}   // namespace f4m_141e06de0

// @f4 0x141e06e00
namespace f4m_141e06e00 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e06e00(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06e00

// @f4 0x141e06e10
namespace f4m_141e06e10 {
// src: PC_PDB_2019 0x141e06e10

// The Havok flag a class instance is built with when it is created from a loaded object.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The pair collision filter. Only its constructor call and its vtable pointer are used here.
class hknpPairCollisionFilter
{
public:
    hknpPairCollisionFilter(hkFinishLoadedObjectFlag flag);

    void* m_vtable;
    uint8_t m_body[0x20];
};

// src: PC_PDB_2019 0x141e06e10
const void* getVtablehknpPairCollisionFilter()
{
    hknpPairCollisionFilter u((hkFinishLoadedObjectFlag()));
    return u.m_vtable;
}
}   // namespace f4m_141e06e10

// @f4 0x141e06e70
namespace f4m_141e06e70 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f93850(void* apThis);

void FUN_141e06e70(void* apThis)
{
	if (apThis)
		FUN_141f93850(apThis);
}
}   // namespace f4m_141e06e70

// @f4 0x141e06e90
namespace f4m_141e06e90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e06e90(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06e90

// @f4 0x141e06ea0
namespace f4m_141e06ea0 {
// addr: 0x141de5db0
// src: reasoned from disassembly of hkGeometry construction

struct hkFinishLoadedObjectFlag_141de5db0
{
    int m_finishing;
};

struct Geometry_141de5db0
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void FUN_141f93850(Geometry_141de5db0* self, hkFinishLoadedObjectFlag_141de5db0 flag);
}

void* FUN_141e06ea0()
{
    hkFinishLoadedObjectFlag_141de5db0 flag = {0};
    Geometry_141de5db0 obj;
    FUN_141f93850(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141e06ea0

// @f4 0x141e06ec0
namespace f4m_141e06ec0 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t FUN_1416a3fb0(uint64_t);

extern unsigned char DAT_142e91ec0[];

void FUN_141e06ec0(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e91ec0);
        FUN_1416a3fb0((arg1 + 16));
    }
}
}   // namespace f4m_141e06ec0

// @f4 0x141e06ef0
namespace f4m_141e06ef0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e06ef0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06ef0

// @f4 0x141e06f00
namespace f4m_141e06f00 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct Target
{
    void* m_vtable;
    __int64 m_pad0;
    unsigned __int64 m_base[31];
};

extern "C" char DAT_142e91ec0;
extern "C" void FUN_1416a3fb0(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x141e06f00
void* getVtablehknpRefWorldCinfo()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    Target u;
    u.m_vtable = &DAT_142e91ec0;
    FUN_1416a3fb0(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace f4m_141e06f00

// @f4 0x141e06f60
namespace f4m_141e06f60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1416a3fc0(void*);

void* FUN_141e06f60(Object* apArg1)
{
    FUN_1416a3fc0(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e06f60

// @f4 0x141e06fb0
namespace f4m_141e06fb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141e06fb0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e06fb0
