// src/f4staging/f4blk_140380000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14038fc60
namespace f4m_14038fc60 {
float FUN_142936c7a(float, float, float, float);
float FUN_142936c80(float);

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

float FUN_14038fc60(float arg1, float arg2, uint64_t arg3)
{
    const float value61 = DAT_145c08da0;
    *reinterpret_cast<float*>(arg3) = value61;
    const float value291 = DAT_145c08da4;
    *reinterpret_cast<float*>(arg3 + 0x4) = value291;
    const float value551 = DAT_145c08da8;
    *reinterpret_cast<float*>(arg3 + 0x8) = value551;
    const float callResult691 = FUN_142936c7a(arg2, arg2, value551, value291);
    *reinterpret_cast<float*>(arg3) = (callResult691 * arg1);
    const float callResult851 = FUN_142936c80(arg2);
    const float value991 = *reinterpret_cast<const float*>(arg3 + 0x8);
    *reinterpret_cast<float*>(arg3 + 0x4) = (callResult851 * arg1);
    *reinterpret_cast<float*>(arg3 + 0x8) = (arg1 * value991);
    return (callResult851 * arg1);
}
}   // namespace f4m_14038fc60

// @f4 0x14038fcf0
namespace f4m_14038fcf0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14038fcf0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14038fcf0

// @f4 0x14038fd10
namespace f4m_14038fd10 {
uint64_t FUN_140151bd0(uint8_t, uint64_t);

extern unsigned char DAT_142c845d8[];

uint64_t FUN_14038fd10(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c845d8);
    FUN_140151bd0(0x3b, arg1);
    return arg1;
}
}   // namespace f4m_14038fd10

// @f4 0x14038fd80
namespace f4m_14038fd80 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern const void* const DAT_142c84300[];

void FUN_14038fee0(void* self);

struct Object_14038fd80
{
    float x;  
    float y;  
    float z;  
};

struct CubeEmitter_14038fd80
{
    const void* dispatch;          
    uint8_t unk08[0xf08];          
    Object_14038fd80 points[6];    
    uint64_t unkF58;               
    uint32_t unkF60;               
    float unkF64;                  
};

CubeEmitter_14038fd80* FUN_14038fd80(CubeEmitter_14038fd80* self)
{
    FUN_14038fee0(self);
    self->dispatch = DAT_142c84300;

    for (int i = 0; i < 6; ++i)
    {
        self->points[i].x = DAT_145c08da0;
        self->points[i].y = DAT_145c08da4;
        self->points[i].z = DAT_145c08da8;
    }

    self->unkF58 = 0;
    self->unkF60 = 0;
    self->unkF64 = 1.0f;
    return self;
}
}   // namespace f4m_14038fd80

// @f4 0x14038fee0
namespace f4m_14038fee0 {
extern long DAT_145c08e70;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
};

struct BSParticleShaderEmitterSlot {
    BSParticleShaderEmitterSlot()
        : f00(0.0f), f04(0.0f), f08(0.0f), f0c(0.0f), f10(0.0f), f14(0.0f), f18(0.0f), f1c(0.0f), f20(0.0f), f24(0.0f),
          f28(0.0f), f2c(0.0f) {}

    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
};

class BSParticleShaderEmitter : public NiRefObject {
public:
    enum EMITTER_TYPE {
        EMITTER_TYPE_0
    };

    virtual ~BSParticleShaderEmitter();

protected:
    BSParticleShaderEmitter(EMITTER_TYPE eType);

public:
    void* unk10;
    uint16_t usType;
    uint16_t unk1a;
    float unk1c;
    float unk20;
    float unk24;
    void* unk28;
    BSParticleShaderEmitterSlot slots[78];
};

// src: PC_PDB_2019 0x14038fee0
BSParticleShaderEmitter::BSParticleShaderEmitter(EMITTER_TYPE eType)
    : unk10(0), usType(static_cast<uint16_t>(eType)), unk1a(0), unk1c(1.0f), unk20(0.5f), unk24(1.0f), unk28(0) {}
}   // namespace f4m_14038fee0

// @f4 0x14038ff60
namespace f4m_14038ff60 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142c84328[];
void FUN_14038fd80(Object*, unsigned int);

Object* FUN_14038ff60(Object* apThis)
{
	FUN_14038fd80(apThis, 4);
	apThis->pVtable = DAT_142c84328;
	return apThis;
}
}   // namespace f4m_14038ff60

// @f4 0x14038ff90
namespace f4m_14038ff90 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142c84350[];
void FUN_14038fd80(Object*, unsigned int);

Object* FUN_14038ff90(Object* apThis)
{
	FUN_14038fd80(apThis, 3);
	apThis->pVtable = DAT_142c84350;
	return apThis;
}
}   // namespace f4m_14038ff90

// @f4 0x14038ffe0
namespace f4m_14038ffe0 {
struct BSEffectShaderPropertyColorController;  // BSEffectShaderPropertyColorController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSEffectShaderPropertyColorController*, BSTArrayHeapAllocator>
struct BSEffectShaderPropertyColorControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14038ffe0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSEffectShaderPropertyColorControllerPtrArray::FUN_14038ffe0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14038ffe0
