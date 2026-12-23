// src/f4staging/f4blk_1420c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420c4050
namespace f4m_1420c4050 {
// src: PC_PDB_2019 0x1420c4050
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::Array<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadPathInfo(ShapePosInfo*, float*, unsigned*)
// const, from Scaleform/GFx/AS3/AS3_All.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the light-heap arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// General purpose array of plain data: pointer, size, capacity policy.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class Array
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

// Light-heap array used for the style tables; only its size matters here.
template<class T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    ArrayDefaultPolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

    unsigned ReadUInt30(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        switch(t & 3)
        {
        case 0:
            *v = t >> 2;
            return 1;

        case 1:
            t  = t >> 2;
            *v = t | (pData->ValueAt(pos+1) << 6);
            return 2;

        case 2:
            t  = t >> 2;
            t  = t | (pData->ValueAt(pos+1) << 6);
            *v = t | (pData->ValueAt(pos+2) << 14);
            return 3;
        }
        t  = t >> 2;
        t  = t | (pData->ValueAt(pos+1) << 6);
        t  = t | (pData->ValueAt(pos+2) << 14);
        *v = t | (pData->ValueAt(pos+3) << 22);
        return 4;
    }

private:
    const ContainerType* pData;
};

// Float-backed shape data. The byte container is owned by the caller and
// referenced through Data; the style tables follow the interface subobject.
template<class ContainerType>
class ShapeDataFloatTempl
{
    enum DataTags
    {
        Tag_NewLayer = 0,
        Tag_NewPath  = 1,
        Tag_MoveTo   = 2,
        Tag_LineTo   = 3,
        Tag_QuadTo   = 4,
        Tag_CubicTo  = 5,
        Tag_EndPath  = 6,
        Tag_EndShape = 7
    };

public:
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord,
                                       unsigned* styles) const;

private:
    UPInt      RefCount;
    int        Status;
    int        Unused14;
    ArrayLH<FillStyleType>   Fills;
    ArrayLH<StrokeStyleType> Strokes;
    ContainerType*           Data;
    unsigned   StartingPos;
    float      StartX, StartY;
    float      LastX, LastY;
};

//------------------------------------------------------------------------
template<class ContainerType>
ShapePathType ShapeDataFloatTempl<ContainerType>::ReadPathInfo(
    ShapePosInfo* pos, float* coord, unsigned* styles) const
{
    if (pos->Pos >= Data->GetSize())
        return Shape_EndShape;

    ShapePathType ret = Shape_NewPath;
    PathDataDecoder<ContainerType> decoder(*Data);
    char tag = decoder.ReadChar(pos->Pos); ++pos->Pos;

    if (tag == Tag_EndShape)
        return Shape_EndShape;

    if (tag == Tag_NewLayer)
    {
        ret = Shape_NewLayer;
        tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    }

    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[0]);
    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[1]);
    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[2]);
    tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    coord[0] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
    coord[1] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
    return ret;
}

template class ShapeDataFloatTempl<
    Array<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace f4m_1420c4050

// @f4 0x1420c4360
namespace f4m_1420c4360 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {

class File
{
public:
    virtual void unknown000();
    virtual const char* unknown008();
    virtual bool unknown010();
    virtual bool unknown018();
    virtual int unknown020();
    virtual int64_t unknown028();
    virtual int unknown030();
    virtual int64_t unknown038();
    virtual int unknown040();
    virtual int unknown048();
    virtual int unknown050(unsigned char* buffer, int count);
};

}

unsigned char FUN_1420c4360(Scaleform::File* const object)
{
    unsigned char v;
    v = 0;
    object->unknown050(&v, 1);
    return v;
}
}   // namespace f4m_1420c4360

// @f4 0x1420c4430
namespace f4m_1420c4430 {
// src: PC_PDB_2019 0x1420c4430

namespace Scaleform
{
// The GFx file handle.  src: RTTI (class key); Read is the vtable entry at +0x50
class File
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual bool Read(void* pvBuffer, long lSize);

    unsigned long ReadUInt32();
};
}

unsigned long Scaleform::File::ReadUInt32()
{
    unsigned long value = 0;
    Read(&value, 4);
    return value;
}
}   // namespace f4m_1420c4430

// @f4 0x1420c4800
namespace f4m_1420c4800 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Abc { namespace Code { enum OpCode { OpCodeDummy }; } }

class Traits { public: char pad[0xc8]; };
namespace InstanceTraits { class Traits : public AS3::Traits { public: char pad2[0x40]; }; }

class Value
{
public:
    enum TraceNullType { tnNullNotAllowed = 0, tnNullAllowed = 1, tnNullUnknown = 2 };
    char pad[32];
};

class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(unsigned long long v) : Index(v) {}
    unsigned long long Index;
};

struct ClassTraitsHolder { char pad[0xc8]; InstanceTraits::Traits* pITraits; };

class VM
{
public:
    char pad[0x1f0];
    ClassTraitsHolder* pTraitsA;   // 0x1f0
    ClassTraitsHolder* pTraitsB;   // 0x1f8
    ClassTraitsHolder* pTraitsC;   // 0x200
    ClassTraitsHolder* pTraitsD;   // 0x208
    bool IsSimple(InstanceTraits::Traits& t) const
    {
        return &t == pTraitsC->pITraits || &t == pTraitsD->pITraits ||
               &t == pTraitsB->pITraits || &t == pTraitsA->pITraits;
    }
};

namespace TR { class State; }
struct TracerB { char pad[0x28]; VM* pVM; };
struct TracerA { char pad[0x28]; TracerB* pB; };
class Tracer
{
public:
    char pad[0x20];
    TracerA* pA;
private:
    void PushNewOpCode(Abc::Code::OpCode op, unsigned long long reg);
    friend class TR::State;
};

namespace TR {
class State
{
public:
    Tracer* pTracer;
    unsigned long long BCP;
    unsigned long long OpcodeCP;
    Value* RegistersData;
    void RefineOpCodeReg1(Abc::Code::OpCode opcode, InstanceTraits::Traits& type, Abc::Code::OpCode op, int reg_num);
    void ConvertRegisterTo(AbsoluteIndex index, InstanceTraits::Traits& to, Value::TraceNullType tnt);
private:
    const AS3::Traits* GetValueTraits(const Value& v) const;
public:
};
}

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {
// src: PC_PDB_2019 0x1420c4800
void State::RefineOpCodeReg1(Abc::Code::OpCode opcode, InstanceTraits::Traits& type, Abc::Code::OpCode op, int reg_num)
{
    if (GetValueTraits(RegistersData[(unsigned int)reg_num]) == &type) {
        pTracer->PushNewOpCode(op, reg_num);
    } else {
        pTracer->PushNewOpCode(opcode, reg_num);
        VM* vm = pTracer->pA->pB->pVM;
        int32_t isSimple = vm->IsSimple(type);
        ConvertRegisterTo(AbsoluteIndex(reg_num), type, isSimple ? Value::tnNullNotAllowed : Value::tnNullUnknown);
    }
}
}}}}
}   // namespace f4m_1420c4800

// @f4 0x1420c48f0
namespace f4m_1420c48f0 {
struct CmpObj_1420c48f0 {
    uint8_t unk00[0xc8];             
    void* unkC8;                     
};

struct Level3_1420c48f0 {
    uint8_t unk00[0x1f0];            
    CmpObj_1420c48f0* unk1f0;        
    CmpObj_1420c48f0* unk1f8;        
    CmpObj_1420c48f0* unk200;        
    CmpObj_1420c48f0* unk208;        
};

struct Level2_1420c48f0 {
    uint8_t unk00[0x28];             
    Level3_1420c48f0* unk28;         
};

struct Level1_1420c48f0 {
    uint8_t unk00[0x28];             
    Level2_1420c48f0* unk28;         
};

struct Root_1420c48f0 {
    uint8_t unk00[0x20];             
    Level1_1420c48f0* unk20;         
};

struct Element_1420c48f0 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
};

struct Context_1420c48f0 {
    Root_1420c48f0* unk00;           
    uint8_t unk08[0x30];             
    Element_1420c48f0* unk38;        
    uint64_t unk40;                  
};

void* FUN_1420ae6b0(Context_1420c48f0* ctx, Element_1420c48f0* elem);
void FUN_1420c2b00(Root_1420c48f0* root, uint32_t value);
void FUN_1420887e0(Context_1420c48f0* ctx, void* arg, uint32_t flag);

void FUN_1420c48f0(Context_1420c48f0* ctx, uint32_t arg2, void* arg3, uint32_t arg4)
{
    uint64_t index = ctx->unk40;
    Element_1420c48f0* elem = (ctx->unk38 - 1) + index;
    void* result = FUN_1420ae6b0(ctx, elem);
    if (result == arg3) {
        FUN_1420c2b00(ctx->unk00, arg4);
        return;
    }
    FUN_1420c2b00(ctx->unk00, arg2);

    Root_1420c48f0* root = ctx->unk00;
    Level3_1420c48f0* level3 = root->unk20->unk28->unk28;
    uint32_t match;
    if (arg3 == level3->unk200->unkC8 ||
        arg3 == level3->unk208->unkC8 ||
        arg3 == level3->unk1f8->unkC8 ||
        arg3 == level3->unk1f0->unkC8) {
        match = 1;
    } else {
        match = 0u;
    }
    uint32_t flag = 2;
    if ((uint8_t)match)
        flag = 0u;
    FUN_1420887e0(ctx, arg3, flag);
}
}   // namespace f4m_1420c48f0

// @f4 0x1420c4b80
namespace f4m_1420c4b80 {
// Empty stub: returns immediately without touching any state.
void FUN_1420c4b80() {
}
}   // namespace f4m_1420c4b80

// @f4 0x1420c4b90
namespace f4m_1420c4b90 {
struct Object;

struct Object
{
    uint8_t pad0[0x290];
    void* m290; // +0x290
};

void FUN_14219af10(void*);

void FUN_1420c4b90(Object* apArg1)
{
    FUN_14219af10(apArg1->m290);
}
}   // namespace f4m_1420c4b90

// @f4 0x1420c4ba0
namespace f4m_1420c4ba0 {
struct Counter_1420c65c0;

struct RefObject_1420c4ba0
{
    uint8_t unk00[0x18]; 
    uint32_t refCount;   
};

struct Holder_1420c4ba0
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20(void** out);
    uint8_t unk08Data[0xc0]; 
    void* unkC8;             
};

struct SourceObj_1420c4ba0
{
    uint8_t unk00[0xc8];      
    Holder_1420c4ba0* holder; 
};

struct TargetObj_1420c4ba0
{
    uint8_t unk00[0x30]; 
    uint64_t unk30;      
};

void FUN_14207a0f0(void* target, void* result, void* nested, void** local);
void FUN_1421aca00(Counter_1420c65c0*);

static inline void releaseObject_1420c4ba0(RefObject_1420c4ba0* object)
{
    if (--object->refCount == 0)
        FUN_1421aca00((Counter_1420c65c0*)object);
}

void FUN_1420c4ba0(void* unused, SourceObj_1420c4ba0* source, TargetObj_1420c4ba0* target)
{
    Holder_1420c4ba0* holder = source->holder;
    void* nested = holder->unkC8;
    void* local;
    RefObject_1420c4ba0* output;
    void* result = holder->unk20((void**)&output);
    local = source;
    FUN_14207a0f0(&target->unk30, result, nested, &local);
    releaseObject_1420c4ba0(output);
}
}   // namespace f4m_1420c4ba0

// @f4 0x1420c4c10
namespace f4m_1420c4c10 {
extern void FUN_14207a0f0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1420c4c10(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, int64_t argument5)
{
  uint64_t home20;

  home20 = argument4;
  FUN_14207a0f0((uint64_t)(argument5 + 0x30), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(&home20));
  return;
}
}   // namespace f4m_1420c4c10

// @f4 0x1420c4e10
namespace f4m_1420c4e10 {
struct Object2_1420c4e10
{
    void** entries;      
    uint64_t size;       
    uint64_t capacity;   
};

struct Object_1420c4e10
{
    uint64_t unk00;   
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
    Object2_1420c4e10 array;  
};

void FUN_1420c8040(Object2_1420c4e10* array, Object2_1420c4e10* allocator, uint64_t newCapacity);

void FUN_1420c4e10(Object_1420c4e10* object, void* value)
{
    Object2_1420c4e10* array = &object->array;
    uint64_t newSize = array->size + 1;

    if (newSize < array->size)
    {
        if (newSize < array->capacity / 2)
            FUN_1420c8040(array, array, newSize);
    }
    else if (newSize > array->capacity)
    {
        FUN_1420c8040(array, array, newSize + newSize / 4);
    }

    array->size = newSize;

    void** slot = array->entries - 1 + newSize;
    if (slot != 0)
        *slot = value;
}
}   // namespace f4m_1420c4e10

// @f4 0x1420c4e90
namespace f4m_1420c4e90 {
struct PendingEntry_1420c4e90
{
    void* unk00;
    uint64_t unk08;
};

struct Owner_1420c4e90
{
    char pad00[0xd8];
    void* entries;      
    uint64_t count;     
    char pad_e8[0x20];  
};

void FUN_1420cbe90(void* object, void* self, uint64_t newCount);
void FUN_1420615e0(void* entry, void* arg);

void FUN_1420c4e90(Owner_1420c4e90* self, void* arg)
{
    PendingEntry_1420c4e90* pending = (PendingEntry_1420c4e90*)&self->entries;

    FUN_1420cbe90(pending, pending, pending->unk08 + 1);

    PendingEntry_1420c4e90* entry = (PendingEntry_1420c4e90*)((uint8_t*)pending->unk00 - 0x30 + (pending->unk08 * 3) * 16);
    if (entry != 0)
        FUN_1420615e0(entry, arg);
}
}   // namespace f4m_1420c4e90

// @f4 0x1420c4ef0
namespace f4m_1420c4ef0 {
void FUN_1420cb7e0(void* array, void* array2, uint64_t count);

struct RefTarget_1420c4ef0
{
    char pad00[0x20];
    uint32_t flags;     
};

struct PointerArray_1420c4ef0
{
    void** data;        
    uint64_t size;      
};

struct Owner_1420c4ef0
{
    char pad00[0x78];
    PointerArray_1420c4ef0 array; 
};

void FUN_1420c4ef0(Owner_1420c4ef0* self, RefTarget_1420c4ef0** source)
{
    PointerArray_1420c4ef0* array = &self->array;

    FUN_1420cb7e0(array, array, array->size + 1);

    uint64_t size = array->size;
    void** data = array->data;
    RefTarget_1420c4ef0** slot = (RefTarget_1420c4ef0**)(data + (size - 1));
    if (slot != 0)
    {
        RefTarget_1420c4ef0* target = *source;
        *slot = target;
        if (target != 0)
        {
            uint32_t flags = target->flags;
            flags = (flags + 1) & 0x8fbfffff;
            target->flags = flags;
        }
    }
}
}   // namespace f4m_1420c4ef0

// @f4 0x1420c4f50
namespace f4m_1420c4f50 {
namespace Scaleform {

class MemoryHeap;
template<class T, int SID> struct AllocatorDH_POD {};
struct ArrayDefaultPolicy { size_t Capacity; };

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Reserve(const void* heap, size_t newCapacity);

    void ResizeNoConstruct(const void* heap, size_t newSize) {
        if (newSize < Size) {
            if (newSize < Policy.Capacity / 2)
                Reserve(heap, newSize);
        } else if (newSize > Policy.Capacity) {
            Reserve(heap, newSize + newSize / 4);
        }
        Size = newSize;
    }
};

template<class T, int SID, class Policy> struct ArrayDH_POD
    : ArrayDataBase<T, AllocatorDH_POD<T, SID>, Policy> {
    MemoryHeap* pHeap;

    void PushBack(const T& value) {
        ResizeNoConstruct(pHeap, Size + 1);
        Data[Size - 1] = value;
    }

    T& operator[](size_t index) { return Data[index]; }
};

namespace GFx { namespace AS3 {

typedef ArrayDH_POD<size_t, 328, ArrayDefaultPolicy> OpcodePositions;
class MethodInfo {
public:
    char prefix[0x10];
    size_t WordCodeSize;
};

class Tracer {
    char prefix[0x28];
    MethodInfo& MI;
    size_t CurrOffset;
    char bytecodeFields[0x18];
    const size_t CodeEnd;
    char blockFields[0x10];
    OpcodePositions OrigOpcodePos;
    OpcodePositions NewOpcodePos;
    char PosToRecalculate[0x20];
    OpcodePositions Orig2newPosMap;

    void RegisterOrigOpCode(size_t opcode_cp);
};

// src: PC_PDB_2019 0x1420c4f50
void Tracer::RegisterOrigOpCode(size_t opcode_cp) {
    if (opcode_cp < CodeEnd) {
        CurrOffset = opcode_cp;
        OrigOpcodePos.PushBack(opcode_cp);
        Orig2newPosMap[opcode_cp] = MI.WordCodeSize;
    }
}

}} // namespace GFx::AS3
} // namespace Scaleform
}   // namespace f4m_1420c4f50

// @f4 0x1420c4ff0
namespace f4m_1420c4ff0 {
struct Object_1420c4e10;
struct RefCounted_1420c65f0;

struct GC_1420c4ff0
{
    uint8_t unk00[0x20];                     
    uint32_t refCount;                       
};
void FUN_1420c6790(RefCounted_1420c65f0*);

static inline void ReleaseRef_1420c4ff0(GC_1420c4ff0* object)
{
    if (object && !((uintptr_t)object & 1)) {
        uint32_t count = object->refCount;
        if ((count & 0x3fffff) != 0) {
            object->refCount = count - 1;
            FUN_1420c6790((RefCounted_1420c65f0*)object);
        }
    }
}

struct TraitsFactory_1420c4ff0
{
    virtual void unk00() = 0;                
    virtual void unk08() = 0;                
    virtual void unk10() = 0;                
    virtual void unk18() = 0;                
    virtual void unk20() = 0;                
    virtual void unk28() = 0;                
    virtual void unk30() = 0;                
    virtual void unk38() = 0;                
    virtual void unk40() = 0;                
    virtual void unk48() = 0;                
    virtual GC_1420c4ff0* unk50(uint32_t size, void* allocator) = 0; 
};

struct Deferred_1420c4ff0
{
    virtual void unk00() = 0;                
    virtual void unk08() = 0;                
    virtual void unk10() = 0;                
    virtual void unk18() = 0;                
    virtual void unk20() = 0;                
    virtual void unk28() = 0;                
    virtual void unk30() = 0;                
    virtual void unk38() = 0;                
    virtual void unk40() = 0;                
    virtual void unk48() = 0;                
    virtual void unk50() = 0;                
    virtual void unk58() = 0;                
    virtual void unk60() = 0;                
    virtual void unk68() = 0;                
    virtual void unk70() = 0;                
    virtual void unk78() = 0;                
    virtual void unk80() = 0;                
    virtual void unk88() = 0;                
    virtual void unk90() = 0;                
    virtual void unk98() = 0;                
    virtual void unka0() = 0;             
};

struct VM_1420c4ff0
{
    uint8_t unk00[0x30];                     
    TraitsFactory_1420c4ff0* factory;        
    uint8_t unk38[0x70];                     
    uint8_t flagA8;                          
    uint8_t unkA9[0x27];                     
    Deferred_1420c4ff0** deferredArray;      
    uint64_t deferredCount;                  
};

struct AbcFile_1420c4ff0
{
    uint8_t unk00[0x140];                    
    void** scripts;                          
    uint64_t scriptCount;                    
};

struct VMAbcFile_1420c4ff0
{
    uint8_t unk00[0x28];                     
    VM_1420c4ff0* vm;                        
    uint8_t unk30[0x68];                     
    AbcFile_1420c4ff0* abc;                  
    uint8_t unkA0[8];                        
    uint64_t globalObjects;                  
};

struct Object_1420c4ff0
{
    GC_1420c4ff0* object;                    
};

GC_1420c4ff0* FUN_142166830(GC_1420c4ff0* traits, VMAbcFile_1420c4ff0* file, VM_1420c4ff0* vm, void* scriptInfo);
Object_1420c4ff0* FUN_142197420(GC_1420c4ff0* script, Object_1420c4ff0* out);
void FUN_1420c4e10(Object_1420c4e10*,void*);
void FUN_1420546f0(void* set, void* set2, GC_1420c4ff0** object);
void FUN_1421955a0(GC_1420c4ff0* object);

bool FUN_1420c4ff0(VMAbcFile_1420c4ff0* file, bool param)
{
    AbcFile_1420c4ff0* abc = file->abc;
    VM_1420c4ff0* vm = file->vm;
    uint64_t count = abc->scriptCount;

    for (uint64_t index = 0; index < count; ++index) {
        GC_1420c4ff0* result = 0;
        void* scriptInfo = abc->scripts[index];
        GC_1420c4ff0* traits = vm->factory->unk50(0x100, 0);
        if (traits) {
            GC_1420c4ff0* created = FUN_142166830(traits, file, vm, scriptInfo);
            if (created)
                result = created;
        }
        if (vm->flagA8) {
            ReleaseRef_1420c4ff0(result);
            return false;
        }
        Object_1420c4ff0 pickable;
        Object_1420c4ff0* pick = FUN_142197420(result, &pickable);
        GC_1420c4ff0* held = pick->object;
        if (vm->flagA8) {
            ReleaseRef_1420c4ff0(held);
            ReleaseRef_1420c4ff0(result);
            return false;
        }
        FUN_1420c4e10((Object_1420c4e10*)vm, (void*)held);
        FUN_1420546f0(&file->globalObjects, &file->globalObjects, &held);
        GC_1420c4ff0* stable = held;
        FUN_1421955a0(stable);
        ReleaseRef_1420c4ff0(stable);
        ReleaseRef_1420c4ff0(result);
    }

    if (param && count != 0) {
        Deferred_1420c4ff0* last = vm->deferredArray[vm->deferredCount - 1];
        last->unka0();
    }
    return vm->flagA8 == 0;
}
}   // namespace f4m_1420c4ff0
