// src/f4staging/f4blk_1422f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422f4090
namespace f4m_1422f4090 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0(int);
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0xa8];
    void* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x230];
    unsigned char m230; // +0x230
};

void FUN_1422f4d80(void*, Object*);
void FUN_14241e6e0(void*, Object*, void*);

void FUN_1422f4090(Object2* apArg1, Object* apArg2)
{
    FUN_1422f4d80(apArg2->mc8, apArg2);
    apArg2->vf0(0);
    FUN_14241e6e0(&apArg1->m230, apArg2, apArg2->m18);
}
}   // namespace f4m_1422f4090

// @f4 0x1422f40e0
namespace f4m_1422f40e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_14241d890(void*);

void FUN_1422f40e0(Object* apArg1)
{
    FUN_14241d890(apArg1->m8);
}
}   // namespace f4m_1422f40e0

// @f4 0x1422f40f0
namespace f4m_1422f40f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
    class SysAllocPaged
    {
    public:
        virtual void unknown000();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual bool unknown028(void* ptr, uint64_t size, uint64_t align);
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void unknown060();
        virtual void unknown068();
        virtual void unknown070();
    };

    namespace HeapPT
    {
        class SysAllocWrapper : public SysAllocPaged
        {
        public:
            bool FUN_1422f40f0(void* ptr, uint64_t size, uint64_t align);

            uint8_t unknown008[0x138];
            SysAllocPaged* pSrcAlloc;
            SysAllocPaged* pSysAlloc;
            uint64_t SysGranularity;
            uint64_t MinAlign;
            uint64_t UsedSpace;
        };
    }
}

bool Scaleform::HeapPT::SysAllocWrapper::FUN_1422f40f0(void* ptr, uint64_t size, uint64_t align)
{
    UsedSpace -= size;
    return pSysAlloc->unknown028(ptr, size, align);
}
}   // namespace f4m_1422f40f0

// @f4 0x1422f41a0
namespace f4m_1422f41a0 {
typedef void (*Callback0V)(void);

void FUN_1422f41a0(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  *(int64_t *)(argument1 + 0x30) = *(int64_t *)(argument1 + 0x30) - argument3;
                     ((Callback0V)(*(uint64_t *)(*(int64_t *)**(uint64_t **)(argument1 + 8) + 0x28)))();
  return;
}
}   // namespace f4m_1422f41a0

// @f4 0x1422f41c0
namespace f4m_1422f41c0 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1422f41c0(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  uint64_t value1;
  int64_t value2;

  value1 = *(uint64_t *)(argument1 + 0x150);
  value2 = ((argument3 + -1 + value1) / value1) * value1;
  *(int64_t *)(argument1 + 0x160) = *(int64_t *)(argument1 + 0x160) - value2;
                     ((Callback4V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x140) + 0x28)))((uint64_t)(*(int64_t **)(argument1 + 0x140)), (uint64_t)(argument2), (uint64_t)(value2), (uint64_t)(*(uint64_t *)(argument1 + 0x158)));
  return;
}
}   // namespace f4m_1422f41c0

// @f4 0x1422f4200
namespace f4m_1422f4200 {
namespace Scaleform {
class SysAllocPaged {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool FreeSysDirect(void* ptr, size_t size, size_t alignment);
};
namespace HeapPT {
class SysAllocWrapper : public SysAllocPaged {
public:
    virtual bool FreeSysDirect(void* ptr, size_t size, size_t alignment);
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    SysAllocPaged* pSrcAlloc;      // 148
    uint64_t unk150;
    uint64_t unk158;
    size_t SysDirectFootprint;     // 160
};
}}

// src: PC_PDB_2019 0x1422f4200
bool Scaleform::HeapPT::SysAllocWrapper::FreeSysDirect(void* ptr, size_t size, size_t alignment) {
    SysDirectFootprint -= size;
    return pSrcAlloc->FreeSysDirect(ptr, size, alignment);
}
}   // namespace f4m_1422f4200

// @f4 0x1422f4220
namespace f4m_1422f4220 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
};


void FUN_1422f4220(Object* apArg1)
{
    apArg1->m0->vf9();
}
}   // namespace f4m_1422f4220

// @f4 0x1422f4230
namespace f4m_1422f4230 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
};


void FUN_1422f4230(Object* apArg1)
{
    apArg1->m8->m0->vf9();
}
}   // namespace f4m_1422f4230

// @f4 0x1422f4240
namespace f4m_1422f4240 {
struct Object;

struct Object
{
    uint8_t pad0[0x650];
    void* m650; // +0x650
};


void* FUN_1422f4240(Object* apArg1)
{
    return apArg1->m650;
}
}   // namespace f4m_1422f4240

// @f4 0x1422f4250
namespace f4m_1422f4250 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
};


void* FUN_1422f4250(Object* apArg1)
{
    return apArg1->m90;
}
}   // namespace f4m_1422f4250

// @f4 0x1422f4260
namespace f4m_1422f4260 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
};


void* FUN_1422f4260(Object* apArg1)
{
    return apArg1->m90;
}
}   // namespace f4m_1422f4260

// @f4 0x1422f4270
namespace f4m_1422f4270 {
struct Inner_1422f4270
{
    uint8_t unk00[0x90];
    uint64_t value;              
};

struct Outer_1422f4270
{
    uint64_t unk00;
    Inner_1422f4270* inner;      
    uint8_t unk10[0x20];
    uint64_t offset;             
};

uint64_t FUN_1422f4270(Outer_1422f4270* self)
{
    return self->inner->value + self->offset;
}
}   // namespace f4m_1422f4270

// @f4 0x1422f4280
namespace f4m_1422f4280 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x148];
    Object2* m148; // +0x148
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
};


void FUN_1422f4280(Object* apArg1)
{
    apArg1->m148->vf11();
}
}   // namespace f4m_1422f4280

// @f4 0x1422f4290
namespace f4m_1422f4290 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned char m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};


void* FUN_1422f4290(Object2* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    apArg2->m10 = 0;
    apArg2->m18 = apArg1->m10;
    void* value = apArg1->m18;
    apArg2->m28 = 1;
    apArg2->m20 = value;
    return value;
}
}   // namespace f4m_1422f4290

// @f4 0x1422f42c0
namespace f4m_1422f42c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(Object*);
};


void FUN_1422f42c0(Object2* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    apArg2->m10 = 0;
    apArg2->m18 = 0;
    apArg2->m20 = 0;
    apArg2->m28 = 0;
    apArg1->m148->vf3(apArg2);
}
}   // namespace f4m_1422f42c0

// @f4 0x1422f42f0
namespace f4m_1422f42f0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
};


void FUN_1422f42f0(Object* apArg1)
{
    apArg1->m0->vf10();
}
}   // namespace f4m_1422f42f0

// @f4 0x1422f4300
namespace f4m_1422f4300 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
};


void FUN_1422f4300(Object* apArg1)
{
    apArg1->m8->m0->vf10();
}
}   // namespace f4m_1422f4300

// @f4 0x1422f43e0
namespace f4m_1422f43e0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

uint8_t * FUN_1422f43e0(uint8_t *self,uint64_t a1)
{
    struct { uint8_t * v; } w_lpCriticalSection;

    w_lpCriticalSection.v = (uint8_t *)(self + 0x888);
    EnterCriticalSection(w_lpCriticalSection.v);
    if (a1 != 0) {
        self = *(uint8_t **)(*(int64_t *)(self + 0x8b0) + -8 + a1 * 8);
    }
    LeaveCriticalSection(w_lpCriticalSection.v);
    return (uint8_t *)self;
}
}   // namespace f4m_1422f43e0

// @f4 0x1422f44c0
namespace f4m_1422f44c0 {
struct Inner_1422f44c0 {
    uint8_t unk00[0x90];
    uint64_t unk90;   
    uint64_t unk98;   
    uint8_t unkA0[0x20];
    uint64_t unkC0;   
};

struct Outer_1422f44c0 {
    uint64_t unk00;   
    Inner_1422f44c0* inner;  
    uint8_t unk10[0x20];
    uint64_t unk30;   
};

uint64_t FUN_1422f44c0(Outer_1422f44c0* obj)
{
    Inner_1422f44c0* inner = obj->inner;
    uint64_t shift = inner->unk98;
    uint64_t scaled = inner->unkC0 << shift;
    return inner->unk90 - scaled + obj->unk30;
}
}   // namespace f4m_1422f44c0

// @f4 0x1422f44f0
namespace f4m_1422f44f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x160];
    void* m160; // +0x160
};


void* FUN_1422f44f0(Object* apArg1)
{
    return apArg1->m160;
}
}   // namespace f4m_1422f44f0

// @f4 0x1422f45e0
namespace f4m_1422f45e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_14241dac0(void*);

void FUN_1422f45e0(Object* apArg1)
{
    FUN_14241dac0(apArg1->m8);
}
}   // namespace f4m_1422f45e0

// @f4 0x1422f45f0
namespace f4m_1422f45f0 {
// src: PC_PDB_2019 0x1422f45f0
// Scaleform::HeapPT::SysAllocWrapper::ReallocInPlace

namespace Scaleform { namespace HeapPT {

class SysAllocPaged
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual bool ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align);    // slot 6 (0x30)
};

class SysAllocWrapper : public SysAllocPaged
{
public:
    virtual void reservedSlot();
    virtual bool ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align);

private:
    unsigned char m_state[0x140];       // 0x08
    SysAllocPaged* m_pagedAlloc;        // 0x148
    unsigned char m_gap[0x10];          // 0x150
    unsigned __int64 m_allocated;       // 0x160
};

bool SysAllocWrapper::ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align)
{
    m_allocated += newSize - oldSize;
    return m_pagedAlloc->ReallocInPlace(oldPtr, oldSize, newSize, align);
}

} } // namespace Scaleform::HeapPT
}   // namespace f4m_1422f45f0

// @f4 0x1422f4610
namespace f4m_1422f4610 {
// src: PC_PDB_2019 0x1422f4610
namespace Scaleform { namespace HeapPT { class Starter; } }
namespace Scaleform {
namespace HeapPT {
class PageTable {
public:
    void SetStarter(class Scaleform::HeapPT::Starter *);
};
}
}

void Scaleform::HeapPT::PageTable::SetStarter(class Scaleform::HeapPT::Starter * value)
{
    *reinterpret_cast<class Scaleform::HeapPT::Starter **>(const_cast<char*>(reinterpret_cast<const char*>(this))) = value;
}
}   // namespace f4m_1422f4610

// @f4 0x1422f4620
namespace f4m_1422f4620 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_14241dee0(void*, void*, int, int);

void FUN_1422f4620(Object* apArg1, void* apArg2)
{
    FUN_14241dee0(apArg1->m8, apArg2, 0, 1);
}
}   // namespace f4m_1422f4620

// @f4 0x1422f4640
namespace f4m_1422f4640 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x148];
    Object2* m148; // +0x148
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
};


void FUN_1422f4640(Object* apArg1)
{
    apArg1->m148->vf13();
}
}   // namespace f4m_1422f4640

// @f4 0x1422f46d0
namespace f4m_1422f46d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_14241def0(void*);

void FUN_1422f46d0(Object* apArg1)
{
    FUN_14241def0(apArg1->m8);
}
}   // namespace f4m_1422f46d0

// @f4 0x1422f46e0
namespace f4m_1422f46e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x148];
    Object2* m148; // +0x148
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
};


void FUN_1422f46e0(Object* apArg1)
{
    apArg1->m148->vf14();
}
}   // namespace f4m_1422f46e0

// @f4 0x1422f46f0
namespace f4m_1422f46f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_1422f46f0(Object* apArg1)
{
    apArg1->m0 = apArg1;
    apArg1->m8 = apArg1;
    return apArg1;
}
}   // namespace f4m_1422f46f0

// @f4 0x1422f4700
namespace f4m_1422f4700 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_1422f4700(Object* apArg1)
{
    apArg1->m0 = apArg1;
    apArg1->m8 = apArg1;
    return apArg1;
}
}   // namespace f4m_1422f4700

// @f4 0x1422f4a60
namespace f4m_1422f4a60 {
struct Allocator_1422f4a60
{
    uint64_t unk00;               
    uint64_t unk08;               
    uint64_t unk10;               
    uint64_t shift;               
    uint64_t limit;               
    uint8_t unk28[0x6c0];         
    uint8_t checkFlag;            
    uint8_t unk6e9[0x1f];         
    uint64_t threshold;           
};

extern uint32_t DAT_142ee8d28[];

void FUN_1422f4b60(Allocator_1422f4a60* allocator, uint64_t size, uint64_t count);
uint64_t FUN_1422f6090(Allocator_1422f4a60* allocator, uint32_t index);
void FUN_1422f5690(Allocator_1422f4a60* allocator, uint64_t value, uint64_t blockSize);
void FUN_1422f5f50(Allocator_1422f4a60* allocator, uint64_t value, uint64_t blockSize);

void FUN_1422f4a60(Allocator_1422f4a60* allocator, uint64_t size, uint64_t count)
{
    uint64_t limit = allocator->limit;
    if (count - 1 <= limit)
        return FUN_1422f4b60(allocator, size, count);

    uint64_t minimum = 32;
    if (size < minimum)
        size = minimum;

    uint64_t blockSize = count;
    uint64_t nextBlock = limit + 1;
    if (count < nextBlock)
        blockSize = nextBlock;
    if (size < blockSize)
        size = blockSize;

    uint64_t value = (blockSize - 1 + size) & ~(blockSize - 1);

    if (allocator->checkFlag != 0 && value <= (8ULL << allocator->shift)) {
        if (FUN_1422f6090(allocator, DAT_142ee8d28[(value - 1) >> allocator->shift]) != 0)
            return;
        if (FUN_1422f6090(allocator, DAT_142ee8d28[(value - 1) >> allocator->shift]) != 0)
            return;
    }

    if (value < allocator->threshold)
        FUN_1422f5690(allocator, value, blockSize);
    else
        FUN_1422f5f50(allocator, value, blockSize);
}
}   // namespace f4m_1422f4a60

// @f4 0x1422f4b60
namespace f4m_1422f4b60 {
namespace Scaleform { namespace HeapPT {
typedef unsigned __int64 UPInt;
class AllocEngine {
public:
    void* Alloc(UPInt size);
private:
    void* allocTiny(unsigned idx);
    void* allocBitSet(UPInt size);
    void* allocSysDirect(UPInt size, UPInt alignSize);
public:
    void* pHeap;              // 00
    void* pSysAlloc;          // 08
    void* pBookkeeper;        // 10
    UPInt MinAlignShift;      // 18
    UPInt MinAlignMask;       // 20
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    bool AllowTinyBlocks;     // 6e8
    bool AllowDynaSize;       // 6e9
    bool Valid;               // 6ea
    bool HasRealloc;          // 6eb
    UPInt SysGranularity;     // 6f0
    UPInt Granularity;        // 6f8
    UPInt Reserve;            // 700
    UPInt Threshold;          // 708
};
}}

using namespace Scaleform::HeapPT;

// src: PC_PDB_2019 0x1422f4b60
void* AllocEngine::Alloc(UPInt size) {
    if (size < 32)
        size = 32;
    size = (size + MinAlignMask) & ~MinAlignMask;
    if (AllowTinyBlocks && size <= (UPInt(8) << MinAlignShift)) {
        void* ptr = allocTiny(unsigned((size - 1) >> MinAlignShift));
        if (ptr)
            return ptr;
        ptr = allocTiny(unsigned((size - 1) >> MinAlignShift));
        if (ptr)
            return ptr;
    }
    if (size < Threshold)
        return allocBitSet(size);
    return allocSysDirect(size, 0x1000);
}
}   // namespace f4m_1422f4b60

// @f4 0x1422f4c20
namespace f4m_1422f4c20 {
namespace Scaleform {
namespace Heap {
struct HeapSegment {
    void* pPrev; void* pNext; unsigned __int64 SelfSize;
    unsigned long SegType; unsigned long Alignment; unsigned __int64 UseCount;
    void* pHeap; unsigned __int64 DataSize; unsigned char* pData;
};
}
namespace HeapPT {
class AllocBitSet2 { public: void Free(Heap::HeapSegment*, void*); private: char m[0x640]; };
struct TinyBlock { void* pHead; void* pTail; };
class AllocEngine {
    void freeSegment(Heap::HeapSegment*); void freeSegmentBitSet(Heap::HeapSegment*); void freeSegmentTiny(Heap::HeapSegment*);
public: void Free(Heap::HeapSegment*, void*);
private:
    char m_pad18[0x18]; unsigned __int64 MinAlignShift; char m_pad20[8];
public: AllocBitSet2 Allocator;
private:
    TinyBlock TinyBlocks[8]; bool b1,b2,b3,b4; char pad2[4];
    unsigned __int64 SysGranularity, Granularity, Reserve, Threshold, SysDirectThreshold, Footprint, TinyFreeSpace, SysDirectSpace;
};
}
}
extern "C" void* DAT_146591a08;
extern "C" void* DAT_142c17538;
extern "C" void* DAT_142c17530;

// src: PC_PDB_2019 0x1422f4c20
void Scaleform::HeapPT::AllocEngine::Free(Scaleform::Heap::HeapSegment* seg, void* ptr)
{
    if (seg->SegType <= 7) {
        *(void**)((char*)ptr + 0x10) = seg;
        TinyBlock* block = (TinyBlock*)((char*)this + 0x668 + ((unsigned __int64)seg->SegType * 0x10));
        void* tail = block->pTail;
        *(void**)ptr = block;
        *((void**)ptr + 1) = tail;
        *((void**)(block->pTail)) = ptr;
        block->pTail = ptr;
        unsigned int amount = (unsigned int)(seg->SegType + 1) << (unsigned __int64)MinAlignShift;
        *(unsigned __int64*)((char*)this + 0x720) += amount;
        if (--seg->UseCount == 0) return freeSegmentTiny(seg);
        return;
    }
    if (seg->SegType == 10) {
        Allocator.Free(seg, ptr);
        if (--seg->UseCount == 0) return freeSegmentBitSet(seg);
        return;
    }
    SysDirectSpace -= seg->DataSize;
    void* root = DAT_146591a08;
    ((void (*)(void*))DAT_142c17538)((char*)root + 0x888);
    freeSegment(seg);
    ((void (*)(void*))DAT_142c17530)((char*)root + 0x888);
}
}   // namespace f4m_1422f4c20

// @f4 0x1422f4d80
namespace f4m_1422f4d80 {
// src: PC_PDB_2019 0x1422f4d80

namespace Scaleform {

class MemoryHeapPT;

class SysAllocPaged {
public:
    virtual ~SysAllocPaged() {}
    virtual void vfunc1() {}
    virtual void vfunc2() {}
    virtual void vfunc3() {}
    virtual void vfunc4() {}
    virtual void Free(void* ptr, size_t size, size_t align) = 0;
    virtual void vfunc6() {}
    virtual void vfunc7() {}
    virtual void FreeSegment(void* ptr, size_t size, size_t align) = 0;
};

template <class T, class Base = T>
class List {
public:
    struct Node {
        T* pPrev;
        T* pNext;
    };

    bool IsEmpty() const { return Root.pNext == reinterpret_cast<const T*>(&Root); }
    bool IsNull(const T* node) const { return node == reinterpret_cast<const T*>(&Root); }
    T* GetFirst() { return Root.pNext; }
    static void Remove(T* node) {
        node->pPrev->pNext = node->pNext;
        node->pNext->pPrev = node->pPrev;
    }

    Node Root;
};

namespace Heap {

class HeapSegment {
public:
    HeapSegment* pPrev;
    HeapSegment* pNext;
    size_t SelfSize;
    unsigned int UseCount;
    unsigned int AlignShift;
    size_t HeadBytes;
    char pad28[8];
    size_t DataSize;
    char* pData;
};

} // namespace Heap

namespace HeapPT {

class PageTable {
public:
    void UnmapRange(void* ptr, size_t size);
};

extern "C" {
    extern PageTable* DAT_1465819f0;
}

class Bookkeeper {
public:
    void Free(void* ptr, size_t size);
};

class FreeBin {
public:
    void Reset();
    char pad00[0x10];
};

class AllocBitSet2 {
public:
    char pad00[0x10];
    FreeBin Bin;
    char pad20[0x610];
};

class LimitHandler {
public:
    virtual ~LimitHandler() {}
    virtual void vfunc1() {}
    virtual void OnFreeSegment(MemoryHeapPT* heap, size_t size) = 0;
};

class AllocEngine {
public:
    struct TinyBlock {
        TinyBlock* pPrev;
        TinyBlock* pNext;
    };

    void FreeAll();

    MemoryHeapPT* pHeap;
    SysAllocPaged* pSysAlloc;
    Bookkeeper* pBookkeeper;
    unsigned __int64 MinAlignShift;
    unsigned __int64 MinAlignMask;
    AllocBitSet2 Allocator;
    List<Heap::HeapSegment, Heap::HeapSegment> SegmentList;
    List<TinyBlock, TinyBlock> TinyBlocks[8];
    bool AllowTinyBlocks;
    bool AllowDynaSize;
    bool Valid;
    bool HasRealloc;
    unsigned __int64 SysGranularity;
    unsigned __int64 Granularity;
    unsigned __int64 Reserve;
    unsigned __int64 Threshold;
    unsigned __int64 SysDirectThreshold;
    unsigned __int64 Footprint;
    unsigned __int64 TinyFreeSpace;
    unsigned __int64 SysDirectSpace;
    Heap::HeapSegment* pCachedBSeg;
    Heap::HeapSegment* pCachedTSeg;
    unsigned __int64 Limit;
    LimitHandler* pLimHandler;
};

void AllocEngine::FreeAll() {
    for (Heap::HeapSegment* seg = SegmentList.GetFirst(); !SegmentList.IsNull(seg); seg = SegmentList.GetFirst()) {
        size_t dataSize = seg->DataSize;
        if (pLimHandler) {
            pLimHandler->OnFreeSegment(pHeap, dataSize);
        }
        Footprint -= dataSize;
        DAT_1465819f0->UnmapRange(seg->pData, dataSize);

        size_t align = static_cast<size_t>(1) << seg->AlignShift;
        if (seg->HeadBytes & 0x80000000U) {
            Footprint -= (seg->HeadBytes & ~0x80000000U);
            pSysAlloc->FreeSegment(
                seg->pData - (seg->HeadBytes & ~0x80000000U),
                dataSize + (seg->HeadBytes & ~0x80000000U),
                align);
        } else {
            pSysAlloc->Free(seg->pData, dataSize, align > 4096 ? align : 4096);
        }

        List<Heap::HeapSegment, Heap::HeapSegment>::Remove(seg);
        pBookkeeper->Free(seg, seg->SelfSize);
    }
    Allocator.Bin.Reset();
}

} } // namespace Scaleform::HeapPT
}   // namespace f4m_1422f4d80

// @f4 0x1422f4f70
namespace f4m_1422f4f70 {
struct Object;

struct Object
{
    uint8_t pad0[0x718];
    void* m718; // +0x718
};


void* FUN_1422f4f70(Object* apArg1)
{
    return apArg1->m718;
}
}   // namespace f4m_1422f4f70

// @f4 0x1422f4f80
namespace f4m_1422f4f80 {
extern uint64_t FUN_1422f6120(void);

void FUN_1422f4f80(int64_t argument1,int64_t *argument2)
{
  int64_t value1;
  int64_t value2;

  value2 = 0;
  *argument2 = 0;
  argument2[1] = 0;
  value1 = FUN_1422f6120();
  argument2[2] = value1;
  argument2[3] = *(int64_t *)(argument1 + 0x728);
  for (value1 = *(int64_t *)(argument1 + 0x660); value1 != argument1 + 0x658;
      value1 = *(int64_t *)(value1 + 8)) {
    *argument2 = *argument2 + 1;
    value2 = value2 + *(int64_t *)(value1 + 0x10);
    argument2[1] = value2;
  }
  return;
}
}   // namespace f4m_1422f4f80
