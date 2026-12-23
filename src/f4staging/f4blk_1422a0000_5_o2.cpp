// src/f4staging/f4blk_1422a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1422a5000
namespace f4m_1422a5000 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ValueDetail
{
struct Extra { uint64_t data[2]; };
struct VU { uint64_t data[2]; };
}
struct Value
{
    uint64_t Flags;
    ValueDetail::Extra Bonus;
    ValueDetail::VU value;
};
namespace Instances
{
namespace fl
{
struct Object { uint64_t vtable; };
}
namespace fl_utils
{
struct ByteArrayArrayData
{
    uint64_t field50;
    uint64_t Capacity;
    uint64_t Data;
};
struct ByteArray : fl::Object
{
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint32_t EncodingAndEndian;
    uint32_t Position;
    uint32_t Length;
    uint32_t field4c;
    ByteArrayArrayData Data;

    // src: PC_PDB_2019 0x1422a5000
    void clear(Value const& result);
};
}
}
}
}
}

extern "C" void FUN_1421d9890(void* data, const void* source, size_t count);

void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::clear(Value const& result)
{
    ByteArray* obj = this;
    ByteArrayArrayData* data = &obj->Data;
    if (data->Capacity > 0 && (data->Data & 0xFFFFFFFFFFFFFFFEull) > 0)
        FUN_1421d9890(data, data, 0);
    data->Capacity = 0;
    obj->Position = 0;
    obj->Length = 0;
}
}   // namespace f4m_1422a5000

// @f4 0x1422a5050
namespace f4m_1422a5050 {
struct Object_1422a6770;

struct State_1422a5050 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint32_t unk40; 
    uint32_t unk44; 
    uint32_t count; 
    uint32_t unk4c; 
    void* buffer;   
};

struct Allocator_1422a5050 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* object);
    virtual void unk68();
    virtual void* unk70(void* owner, uint64_t size, uint32_t flags);
};

extern void* DAT_146577eb0;

void FUN_14259b3a0(void* destination, uint64_t* size, void* source, uint32_t count, int mode);
void FUN_1422a4e90(Object_1422a6770*, double*, uint32_t);

void FUN_1422a5050(State_1422a5050* state)
{
    if (state->count == 0)
        return;

    uint64_t size = (uint32_t)(((state->count * 3) >> 1) + 0x20);
    void* result = (*reinterpret_cast<Allocator_1422a5050**>(&DAT_146577eb0))->unk70(state, size, 0);

    FUN_14259b3a0(result, &size, state->buffer, state->count, 9);

    state->count = 0;
    if (state->unk44 > 0)
        state->unk44 = 0;

    FUN_1422a4e90(reinterpret_cast<Object_1422a6770*>(state), reinterpret_cast<double*>(result), (uint32_t)size);
    (*reinterpret_cast<Allocator_1422a5050**>(&DAT_146577eb0))->unk60(result);
}
}   // namespace f4m_1422a5050

// @f4 0x1422a50e0
namespace f4m_1422a50e0 {
struct Data_1422a50e0 { unsigned char unknown[0x50]; unsigned value; };
struct Binding_1422a50e0 { unsigned char unknown[0x5c]; unsigned fallback; unsigned char gap[8]; Data_1422a50e0* data; };

void FUN_1422a50e0(const Binding_1422a50e0* self, unsigned* result)
{
    *result = self->data ? self->data->value : self->fallback;
}
}   // namespace f4m_1422a50e0

// @f4 0x1422a5100
namespace f4m_1422a5100 {
struct Record_1422a5100
{
    unsigned char unknown[0x50];
    unsigned value;
};

void FUN_1422a5100(const Record_1422a5100* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a5100

// @f4 0x1422a5110
namespace f4m_1422a5110 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct Inner_1422a5110 {
    uint8_t unk00[0x80];   
    void* item;            
};

struct Context_1422a5110 {
    uint8_t unk00[0x28];       
    Inner_1422a5110* inner;    
    uint8_t unk30[0x20];       
    uint32_t mode;             
};

struct RefCounted_1422a5110 {
    uint8_t unk00[0x18];       
    uint32_t refCount;         
};

struct Local_1422a5110 {
    uint8_t unk00[0x08];            
    RefCounted_1422a5110* object;   
};
void* FUN_14205fb80(FindResult_1422a5590*,uint32_t,void*);
void FUN_1420d87c0(void* item, void* result);
void FUN_1421aca00(RefObject_1422a5590*);

void FUN_1422a5110(Context_1422a5110* context, void* unused, uint32_t value)
{
    if (value == 0 || value == 3) {
        context->mode = value;
        return;
    }

    Local_1422a5110 local;
    void* item = context->inner->item;
    void* result = FUN_14205fb80((FindResult_1422a5590*)&local, 0x422, item);
    FUN_1420d87c0(item, result);
    RefCounted_1422a5110* refObj = local.object;
    if (--refObj->refCount == 0)
        FUN_1421aca00((RefObject_1422a5590*)refObj);
}
}   // namespace f4m_1422a5110

// @f4 0x1422a5170
namespace f4m_1422a5170 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
    void deflate(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::ByteArray::deflate() is not implemented"
void ByteArray::deflate(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::ByteArray::deflate() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422a5170

// @f4 0x1422a51a0
namespace f4m_1422a51a0 {
struct Record_1422a51a0
{
    unsigned char unknown[0x60];
    unsigned __int64 value;
};

void FUN_1422a51a0(const Record_1422a51a0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a51a0

// @f4 0x1422a51b0
namespace f4m_1422a51b0 {
struct Record_1422a51b0
{
    unsigned char unknown[0x60];
    double value;
};

void FUN_1422a51b0(Record_1422a51b0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1422a51b0

// @f4 0x1422a51c0
namespace f4m_1422a51c0 {
struct ASStringNode
{
    char reserved[0x18];
    int RefCount;
};

struct ASString
{
    ASStringNode* Node;
};

struct EndianManagerHost
{
    char reserved[0x208];
    void* Manager;
    void* GetManager() const { return Manager; }
};

struct EndianVM
{
    char reserved[0x10];
    EndianManagerHost* Host;
};

struct EndianObject
{
    char reserved[0x80];
    EndianVM* VM;
};

struct EndianByteArray
{
    char reserved0[0x28];
    EndianObject* Object;
    char reserved1[0x10];
    unsigned char Flags;
    char reserved2[0x37];
};

extern "C" ASStringNode* FUN_1421abe60(void* manager, const char* text, unsigned __int64 length, unsigned __int64 hash);
extern "C" void FUN_1421aca00(ASStringNode* node);

void FUN_1422a51c0(EndianByteArray* self, ASString& result)
{
    ASStringNode* node;
    if (!(self->Flags & 0x18))
        node = FUN_1421abe60(self->Object->VM->Host->GetManager(), "bigEndian", 9, 0);
    else
        node = FUN_1421abe60(self->Object->VM->Host->GetManager(), "littleEndian", 12, 0);
    node->RefCount += 2;
    ASStringNode* previous = result.Node;
    if (--previous->RefCount == 0)
        FUN_1421aca00(previous);
    result.Node = node;
    if (--node->RefCount == 0)
        FUN_1421aca00(node);
}
}   // namespace f4m_1422a51c0

// @f4 0x1422a5240
namespace f4m_1422a5240 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct StringEntry_1422a5240 {
    const char* name;                              
};

struct EndianHolder_1422a5240 {
    StringEntry_1422a5240* entry;                  
};

struct ErrorSource_1422a5240 {
    uint8_t unk00[0x80];                           
    void* unk80;                                   
};

struct FlagsObject_1422a5240 {
    uint8_t unk00[0x28];                           
    ErrorSource_1422a5240* unk28;                  
    uint8_t unk30[0x10];                           
    uint32_t flags;                                
};

struct RefCounter_1422a5240 {
    uint8_t unk00[0x18];                           
    uint32_t refCount;                             
};

struct LocalState_1422a5240 {
    uint64_t unk00;                                
    RefCounter_1422a5240* unk08;                   
};

extern char DAT_142ec8810[];
extern char DAT_142ec8820[];

extern "C" int FUN_142936e16(const char* left, const char* right);
void* FUN_14205fb80(FindResult_1422a5590*, uint32_t, void*);
void FUN_1420d83e0(void*, void*);
void FUN_1421aca00(RefObject_1422a5590*);

void FUN_1422a5240(FlagsObject_1422a5240* object, void* context, EndianHolder_1422a5240* holder)
{
    const char* name = holder->entry->name;

    if (FUN_142936e16(name, DAT_142ec8810) == 0)
    {
        object->flags &= ~0x18u;
        return;
    }

    if (FUN_142936e16(name, DAT_142ec8820) == 0)
    {
        object->flags &= ~0x10u;
        object->flags |= 8u;
        return;
    }

    void* source = object->unk28->unk80;
    LocalState_1422a5240 state;
    void* result = FUN_14205fb80(reinterpret_cast<FindResult_1422a5590*>(&state), 0x5e4, source);
    FUN_1420d83e0(source, result);

    RefCounter_1422a5240* counter = state.unk08;
    if (--counter->refCount == 0)
        FUN_1421aca00(reinterpret_cast<RefObject_1422a5590*>(counter));
}
}   // namespace f4m_1422a5240

// @f4 0x1422a52e0
namespace f4m_1422a52e0 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct ObjectB_1422a52e0;

struct ObjectA_1422a52e0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    ObjectB_1422a52e0* inner;           
};

struct ObjectB_1422a52e0 {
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
    void* target;                       
};

struct RefCounted_1422a52e0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint32_t refCount;                  
};

struct Handle_1422a52e0 {
    uint64_t unk00;                     
    RefCounted_1422a52e0* object;       
};
void* FUN_14205fb80(FindResult_1422a5590*,uint32_t,void*);
void FUN_1420d83f0(void* target, void* result);
void FUN_1421aca00(RefObject_1422a5590*);

void FUN_1422a52e0(ObjectA_1422a52e0* outer)
{
    void* target = outer->inner->target;
    Handle_1422a52e0 handle;
    void* result = FUN_14205fb80((FindResult_1422a5590*)&handle, 0x82a, target);
    FUN_1420d83f0(target, result);
    RefCounted_1422a52e0* object = handle.object;
    if (--object->refCount == 0)
        FUN_1421aca00((RefObject_1422a5590*)object);
}
}   // namespace f4m_1422a52e0

// @f4 0x1422a5330
namespace f4m_1422a5330 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct Counted_1422a5330 {
    uint32_t unk00;    
    uint32_t unk04;    
    uint32_t unk08;    
    uint32_t unk0c;    
    uint32_t unk10;    
    uint32_t unk14;    
    uint32_t refCount; 
};

struct Local_1422a5330 {
    void* unk00;                   
    Counted_1422a5330* refObject;  
};

struct Inner_1422a5330 {
    void* unk00; 
    void* unk08; 
    void* unk10; 
    void* unk18; 
    void* unk20; 
    void* unk28; 
    void* unk30; 
    void* unk38; 
    void* unk40; 
    void* unk48; 
    void* unk50; 
    void* unk58; 
    void* unk60; 
    void* unk68; 
    void* unk70; 
    void* unk78; 
    void* obj;   
};

struct Outer_1422a5330 {
    void* unk00;            
    void* unk08;            
    void* unk10;            
    void* unk18;            
    void* unk20;            
    Inner_1422a5330* inner; 
};
void* FUN_14205fb80(FindResult_1422a5590*,uint32_t,void*);
void FUN_1420d83f0(void* obj, void* arg);
void FUN_1421aca00(RefObject_1422a5590*);

void FUN_1422a5330(Outer_1422a5330* self)
{
    Inner_1422a5330* inner = self->inner;
    Local_1422a5330 local;
    void* obj = inner->obj;
    void* result = FUN_14205fb80((FindResult_1422a5590*)&local, 0x82c, obj);
    FUN_1420d83f0(obj, result);
    Counted_1422a5330* counted = local.refObject;
    if (--counted->refCount == 0)
        FUN_1421aca00((RefObject_1422a5590*)counted);
}
}   // namespace f4m_1422a5330

// @f4 0x1422a5380
namespace f4m_1422a5380 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefCounted_1422a5380 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    int32_t refCount;    
};

struct Local_1422a5380 {
    uint64_t unk00;                  
    RefCounted_1422a5380* object;    
};

struct Mid_1422a5380 {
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
    void* unk80;     
};

struct Context_1422a5380 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    Mid_1422a5380* unk28;    
};
void* FUN_14205fb80(FindResult_1422a5590*,uint32_t,void*);
void FUN_1420d83f0(void* resource, void* value);
void FUN_1421aca00(RefObject_1422a5590*);

void FUN_1422a5380(Context_1422a5380* self)
{
    Local_1422a5380 local;
    void* resource = self->unk28->unk80;
    void* value = FUN_14205fb80((FindResult_1422a5590*)&local, 0x82d, resource);
    FUN_1420d83f0(resource, value);
    RefCounted_1422a5380* object = local.object;
    if (--object->refCount == 0)
        FUN_1421aca00((RefObject_1422a5590*)object);
}
}   // namespace f4m_1422a5380

// @f4 0x1422a53d0
namespace f4m_1422a53d0 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefObj_1422a53d0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint32_t refCount;                 
};

struct Local_1422a53d0 {
    void* unk00;                       
    RefObj_1422a53d0* target;          
};

struct MidObj_1422a53d0 {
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
    void* unk80;                       
};

struct Context_1422a53d0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    MidObj_1422a53d0* unk28;           
};
void* FUN_14205fb80(FindResult_1422a5590*,uint32_t,void*);
void FUN_1420d83f0(void* node, void* result);
void FUN_1421aca00(RefObject_1422a5590*);

void FUN_1422a53d0(Context_1422a53d0* context)
{
    void* node = context->unk28->unk80;
    Local_1422a53d0 local;
    void* result = FUN_14205fb80((FindResult_1422a5590*)&local, 0x828, node);
    FUN_1420d83f0(node, result);
    RefObj_1422a53d0* target = local.target;
    if (--target->refCount == 0)
        FUN_1421aca00((RefObject_1422a5590*)target);
}
}   // namespace f4m_1422a53d0

// @f4 0x1422a5420
namespace f4m_1422a5420 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct TargetObject_1422a5420 {
    uint64_t unk00; 
};

struct MidObject_1422a5420 {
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
    TargetObject_1422a5420* target; 
};

struct OuterObject_1422a5420 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    MidObject_1422a5420* mid; 
};

struct RefCounted_1422a5420 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    int refCount; 
};

struct LocalStruct_1422a5420 {
    uint64_t unk00; 
    RefCounted_1422a5420* object; 
};
void* FUN_14205fb80(FindResult_1422a5590*,uint32_t,void*);
void FUN_1420d83f0(void*,void*);
void FUN_1421aca00(RefObject_1422a5590*);

void FUN_1422a5420(OuterObject_1422a5420* self)
{
    MidObject_1422a5420* mid = self->mid;
    TargetObject_1422a5420* target = mid->target;
    LocalStruct_1422a5420 local;
    void* value = FUN_14205fb80((FindResult_1422a5590*)&local, 0x82b, (void*)target);
    FUN_1420d83f0((void*)target, value);
    RefCounted_1422a5420* object = local.object;
    if (--object->refCount == 0)
        FUN_1421aca00((RefObject_1422a5590*)object);
}
}   // namespace f4m_1422a5420

// @f4 0x1422a5470
namespace f4m_1422a5470 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_utils {

class Proxy
{
public:
    void isAttribute(bool& result, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Proxy::flash_proxyisAttribute() is not implemented"
void Proxy::isAttribute(bool&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Proxy::flash_proxyisAttribute() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422a5470

// @f4 0x1422a54a0
namespace f4m_1422a54a0 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefCounted_1422a54a0
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    int32_t refCount;           
};

struct Holder_1422a54a0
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
    RefCounted_1422a54a0* unk80; 
};

struct Source_1422a54a0
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    Holder_1422a54a0* unk28;    
};

struct Local_1422a54a0
{
    void* unk00;                        
    RefCounted_1422a54a0* unk08;        
};
void* FUN_14205fb80(FindResult_1422a5590*,uint32_t,void*);
void FUN_1420d83f0(void*,void*);
void FUN_1421aca00(RefObject_1422a5590*);

void FUN_1422a54a0(Source_1422a54a0* self)
{
    Holder_1422a54a0* holder = self->unk28;
    RefCounted_1422a54a0* obj = holder->unk80;

    Local_1422a54a0 local;
    void* value = FUN_14205fb80((FindResult_1422a5590*)&local, 0x83a, (void*)obj);
    FUN_1420d83f0((void*)obj, value);

    RefCounted_1422a54a0* released = local.unk08;
    if (--released->refCount == 0)
        FUN_1421aca00((RefObject_1422a5590*)released);
}
}   // namespace f4m_1422a54a0

// @f4 0x1422a54f0
namespace f4m_1422a54f0 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefCounted_1422a54f0 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint32_t refCount;                       
};

struct Local_1422a54f0 {
    uint64_t unk00;                          
    RefCounted_1422a54f0* refObj;            
};

struct Inner_1422a54f0 {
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
    void* unk80;                             
};

struct Outer_1422a54f0 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
    uint64_t unk20;                          
    Inner_1422a54f0* inner;                  
};
void* FUN_14205fb80(FindResult_1422a5590*,uint32_t,void*);
void FUN_1420d83f0(void* object, void* value);
void FUN_1421aca00(RefObject_1422a5590*);

void FUN_1422a54f0(Outer_1422a54f0* self)
{
    Inner_1422a54f0* inner = self->inner;
    Local_1422a54f0 local;
    void* object = inner->unk80;
    void* result = FUN_14205fb80((FindResult_1422a5590*)&local, 0x839, object);
    FUN_1420d83f0(object, result);
    RefCounted_1422a54f0* refObj = local.refObj;
    if (--refObj->refCount == 0)
        FUN_1421aca00((RefObject_1422a5590*)refObj);
}
}   // namespace f4m_1422a54f0

// @f4 0x1422a5540
namespace f4m_1422a5540 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefObj_1422a5540 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint32_t refCount;   
};

struct LocalResult_1422a5540 {
    uint64_t unk00;                     
    RefObj_1422a5540* object;           
};

struct Table_1422a5540 {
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
    void* entry;         
};

struct Source_1422a5540 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    Table_1422a5540* table;             
};
void* FUN_14205fb80(FindResult_1422a5590*,uint32_t,void*);
void FUN_1420d83f0(void* entry, void* result);
void FUN_1421aca00(RefObject_1422a5590*);

void FUN_1422a5540(Source_1422a5540* source)
{
    Table_1422a5540* table = source->table;
    void* entry = table->entry;

    LocalResult_1422a5540 result;
    void* found = FUN_14205fb80((FindResult_1422a5590*)&result, 0x83b, entry);

    FUN_1420d83f0(entry, found);

    RefObj_1422a5540* object = result.object;
    if (--object->refCount == 0)
        FUN_1421aca00((RefObject_1422a5590*)object);
}
}   // namespace f4m_1422a5540

// @f4 0x1422a5590
namespace f4m_1422a5590 {
struct RefObject_1422a5590
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    uint32_t refCount;               
};

struct Inner_1422a5590
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    void* unk28;                     
    void* unk30;                     
    void* unk38;                     
    void* unk40;                     
    void* unk48;                     
    void* unk50;                     
    void* unk58;                     
    void* unk60;                     
    void* unk68;                     
    void* unk70;                     
    void* unk78;                     
    RefObject_1422a5590* target;     
};

struct Outer_1422a5590
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    Inner_1422a5590* inner;          
};

struct FindResult_1422a5590
{
    void* first;                     
    RefObject_1422a5590* second;     
};

void* FUN_14205fb80(FindResult_1422a5590* out, uint32_t id, void* obj);
void FUN_1420d83f0(void* first, void* second);
void FUN_1421aca00(RefObject_1422a5590* obj);

void FUN_1422a5590(Outer_1422a5590* self)
{
    RefObject_1422a5590* target = self->inner->target;
    FindResult_1422a5590 result;
    void* found = FUN_14205fb80(&result, 0x829, target);
    FUN_1420d83f0(target, found);
    RefObject_1422a5590* obj = result.second;
    if (--obj->refCount == 0)
        FUN_1421aca00(obj);
}
}   // namespace f4m_1422a5590

// @f4 0x1422a55e0
namespace f4m_1422a55e0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
    void inflate(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::ByteArray::inflate() is not implemented"
void ByteArray::inflate(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::ByteArray::inflate() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422a55e0

// @f4 0x1422a5610
namespace f4m_1422a5610 {
struct Record_1422a5610
{
    unsigned char unknown[0x48];
    unsigned value;
};

void FUN_1422a5610(const Record_1422a5610* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a5610

// @f4 0x1422a5620
namespace f4m_1422a5620 {
void FUN_1422a4540(void*, int, int);

void FUN_1422a5620(void* apArg1, void* apArg2, int apArg3)
{
    FUN_1422a4540(apArg1, apArg3, apArg3);
}
}   // namespace f4m_1422a5620

// @f4 0x1422a5630
namespace f4m_1422a5630 {
struct FlagsHolder_1422a5630
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;      
};

void FUN_1422a5630(FlagsHolder_1422a5630* holder, int* out)
{
    *out = (int)(holder->flags << 29) >> 29;
}
}   // namespace f4m_1422a5630

// @f4 0x1422a5640
namespace f4m_1422a5640 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x10];
    int m40;
    void FUN_1422a5640(void* apArg2, int apArg3);
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

extern "C" void* FUN_14205fb80(void*, int, void*);
extern "C" void FUN_1420d87c0(void*, void*);
extern "C" void FUN_1421aca00(void*);

void Object::FUN_1422a5640(void* apArg2, int apArg3)
{
    StackObj20 tmp;
    if (apArg3 != 0 && apArg3 != 3)
    {
        void* value = this->m28->m80;
        FUN_1420d87c0(value, FUN_14205fb80(&tmp, 0x422, value));
        Object3* node = tmp.m8;
        if (--node->m18 != 0)
        {
            return;
        }
        FUN_1421aca00(node);
        return;
    }
    (&this->m40)[0] &= -8;
    (&this->m40)[0] |= 7 & apArg3;
}
}   // namespace f4m_1422a5640

// @f4 0x1422a56b0
namespace f4m_1422a56b0 {
struct Record_1422a56b0
{
    unsigned char unknown[0x44];
    unsigned value;
};

void FUN_1422a56b0(const Record_1422a56b0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a56b0

// @f4 0x1422a56c0
namespace f4m_1422a56c0 {
struct Record_1422a56c0
{
    unsigned char unknown[0x44];
    unsigned value;
};

void FUN_1422a56c0(Record_1422a56c0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_1422a56c0

// @f4 0x1422a56d0
namespace f4m_1422a56d0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
protected:
    void ThrowEOFError();

public:

    void readBoolean(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unk40;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readBoolean" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readBoolean(bool& result)
{
    const uint64_t index = position;
    if (index >= length)
    {
        ThrowEOFError();
        return;
    }
    ++position;
    result = pData[index] != 0;
}

}
}
}
}
}
}   // namespace f4m_1422a56d0

// @f4 0x1422a5700
namespace f4m_1422a5700 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
protected:
    void ThrowEOFError();

public:

    void readByte(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unk40;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readByte" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readByte(SInt32& result)
{
    const uint64_t index = position;
    if (index >= length)
    {
        ThrowEOFError();
        return;
    }
    ++position;
    result = static_cast<signed char>(pData[index]);
}

}
}
}
}
}
}   // namespace f4m_1422a5700

// @f4 0x1422a5730
namespace f4m_1422a5730 {
namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;
typedef unsigned long UInt32;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorLH_POD {};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class ArrayDataType>
class ArrayBase {
public:
    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }

    ArrayDataType Data;
};

template <class T, int SID, class SizePolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > {
public:
    T* GetDataPtr() { return this->Data.Data; }
};

namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Instances {
namespace fl {
class Object {
public:
    virtual ~Object();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
};
} // namespace fl

namespace fl_utils {
class ByteArray : public fl::Object {
public:
    void readBytes(const Value& result, ByteArray* bytes, UInt32 offset, UInt32 length);

protected:
    void ThrowEOFError();

public:
    UInt32 GetBytesAvailable() const { return static_cast<UInt32>(Data.GetSize()) - Position; }

    void Resize(UInt32 len) {
        const UPInt size = Data.GetSize();
        if (len > size) {
            Data.Resize(len);
            memset(Data.GetDataPtr() + size, 0, len - size);
        }
        Length = len;
        if (Position > Length) {
            Position = Length;
        }
    }

    unsigned int Encoding : 3;
    unsigned int Endian : 2;
    UInt32 Position;
    UInt32 Length;
    ArrayLH_POD<UByte, 2, ArrayDefaultPolicy> Data;
};

// src: PC_PDB_2019 0x1422a5730
void ByteArray::readBytes(const Value& result, ByteArray* bytes, UInt32 offset, UInt32 length) {
    const UInt32 available = GetBytesAvailable();
    if (length == 0) {
        length = available;
    } else if (length > available) {
        return ThrowEOFError();
    }

    const UInt32 newLength = offset + length;
    if (newLength >= bytes->Data.GetSize()) {
        bytes->Resize(newLength);
    }

    if (Position + length > Data.GetSize()) {
        return ThrowEOFError();
    }

    memcpy(bytes->Data.GetDataPtr() + offset, Data.GetDataPtr() + Position, length);
    Position += length;
}
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a5730

// @f4 0x1422a5800
namespace f4m_1422a5800 {
namespace Scaleform {
namespace Alg {
namespace ByteUtil {
double SwapOrder(double value);
}
}

namespace GFx {
namespace AS3 {
class CheckResult {
    bool Result;

public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};

namespace Instances {
namespace fl_utils {
class ByteArray {
    enum { EndianMask = 0x18, LittleEndian = 0x08 };

    unsigned GetFlags() const
    {
        return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x40);
    }

    unsigned& Position()
    {
        return *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 0x44);
    }

    const unsigned char* GetData() const
    {
        return *reinterpret_cast<unsigned char* const*>(reinterpret_cast<const char*>(this) + 0x50);
    }

    size_t GetSize() const
    {
        return *reinterpret_cast<const size_t*>(reinterpret_cast<const char*>(this) + 0x58);
    }

    CheckResult ReadAtPosition(void* buffer, unsigned long width)
    {
        const unsigned position = Position();
        if (position + width > GetSize()) {
            ThrowEOFError();
            return false;
        }
        memcpy(buffer, GetData() + position, width);
        return true;
    }

protected:
    void ThrowEOFError();

public:
    void readDouble(double& result);
};

// src: PC_PDB_2019 0x1422a5800
void ByteArray::readDouble(double& result)
{
    if (ReadAtPosition(&result, sizeof(result))) {
        const unsigned flags = GetFlags();
        Position() += sizeof(result);
        if ((flags & EndianMask) != LittleEndian)
            result = Alg::ByteUtil::SwapOrder(result);
    }
}
}
}
}
}
}
}   // namespace f4m_1422a5800

// @f4 0x1422a5ad0
namespace f4m_1422a5ad0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

inline UInt32 SwapBytes(UInt32 number)
{
    return (number >> 24) | ((number & 0x00FF0000) >> 8) | ((number & 0x0000FF00) << 8) | (number << 24);
}

inline float SwapBytes(float number)
{
    union
    {
        float asFloat;
        UInt32 asBits;
    };
    asFloat = number;
    asBits = SwapBytes(asBits);
    return asFloat;
}

class ByteArray
{
public:
    enum { Endian_Big, Endian_Little };

protected:
    void ThrowEOFError();

public:
    // Copies the next bytes of the data; false, with an ActionScript error, when there are not enough.
    bool ReadBytes(void* target, UInt32 size)
    {
        if (position + size > length)
        {
            ThrowEOFError();
            return false;
        }
        memcpy(target, pData + position, size);
        position += size;
        return true;
    }


    void readFloat(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unkBits : 3, endian : 2;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readFloat" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readFloat(double& result)
{
    float number;
    if (ReadBytes(&number, sizeof(number)))
    {
        if (endian != Endian_Little)
            number = SwapBytes(number);
        result = number;
    }
}

}
}
}
}
}
}   // namespace f4m_1422a5ad0

// @f4 0x1422a5b50
namespace f4m_1422a5b50 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

inline UInt32 SwapBytes(UInt32 number)
{
    return (number >> 24) | ((number & 0x00FF0000) >> 8) | ((number & 0x0000FF00) << 8) | (number << 24);
}

class ByteArray
{
public:
    enum { Endian_Big, Endian_Little };

protected:
    void ThrowEOFError();

public:
    // Copies the next bytes of the data; false, with an ActionScript error, when there are not enough.
    bool ReadBytes(void* target, UInt32 size)
    {
        if (position + size > length)
        {
            ThrowEOFError();
            return false;
        }
        memcpy(target, pData + position, size);
        position += size;
        return true;
    }


    void readInt(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unkBits : 3, endian : 2;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readInt" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readInt(SInt32& result)
{
    if (ReadBytes(&result, sizeof(result)) && endian != Endian_Little)
        result = SwapBytes(result);
}

}
}
}
}
}
}   // namespace f4m_1422a5b50

// @f4 0x1422a5e80
namespace f4m_1422a5e80 {
extern "C" void* FUN_14205fb80(void*, int, void*);
extern "C" void FUN_1420d83f0(void*, void*);
extern "C" void FUN_1421aca00(void*);

struct AS3VM_1422a5e80
{
    uint8_t pad0[0x80];
    void* m80;
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    int RefCount;
};

struct ASString
{
    ASStringNode* pNode;
};

struct ErrorObject
{
    uint8_t pad0[8];
    ASString First;
};

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Object
{
public:
    uint8_t pad0[0x28];
    void* m28;
};
}

namespace fl_utils {

class ByteArray : public fl::Object
{
public:
    void readObject(void* result);
};

}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_utils {

// src: PC_PDB_2019 0x1422a5e80
void ByteArray::readObject(void* result)
{
    AS3VM_1422a5e80* vmHolder = (AS3VM_1422a5e80*)m28;
    void* vm = vmHolder->m80;
    ErrorObject error;
    void* err = FUN_14205fb80(&error, 0x3e9, vm);
    FUN_1420d83f0(vm, err);
    ASStringNode* node = error.First.pNode;
    if (--node->RefCount == 0)
        FUN_1421aca00(node);
}

}
}
}
}
}
}   // namespace f4m_1422a5e80

// @f4 0x1422a5ed0
namespace f4m_1422a5ed0 {
namespace Scaleform
{
template <class T>
struct ArrayDefaultPolicy;

template <class T, int SID, class Policy>
struct ArrayLH_POD
{
    T* Data;
    size_t Size;
    size_t Capacity;

    size_t GetSize() const { return Size; }
};

namespace GFx
{
namespace AS3
{
struct CheckResult
{
    bool Result;

    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    virtual ~Object();

private:
    unsigned char objectState[0x38];
};
} // namespace fl

namespace fl_utils
{
class ByteArray : public fl::Object
{
public:
    void readShort(long& result);

protected:
    void ThrowEOFError();

private:
    enum EndianType
    {
        endianBig = 0,
        endianLittle = 1
    };

    CheckResult Read(void* dest, unsigned long size)
    {
        if (Position + size > Data.GetSize())
        {
            ThrowEOFError();
            return false;
        }
        memcpy(dest, Data.Data + Position, size);
        Position += size;
        return true;
    }

    short ReadS16()
    {
        short value;
        if (Read(&value, sizeof(value)))
        {
            if (Endian != endianLittle)
            {
                unsigned short bits = static_cast<unsigned short>(value);
                value = static_cast<short>((bits << 8) | (bits >> 8));
            }
        }
        return value;
    }

    unsigned long Encoding : 3;
    unsigned long Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy<unsigned char> > Data;
};
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422a5ed0
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readShort(long& result)
{
    result = ReadS16();
}
}   // namespace f4m_1422a5ed0

// @f4 0x1422a5f30
namespace f4m_1422a5f30 {
// src: PC_PDB_2019 0x1422a5f30

namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class CheckResult {
    bool ok;
public:
    CheckResult(bool b = false) : ok(b) {}
    operator bool() const { return ok; }
    void DoNotCheck() const {}
};

namespace Instances {
namespace fl {
class Object {
    char pad[0x40];
};
}

namespace fl_utils {

class ByteArray : public Instances::fl::Object {
public:
    enum EndianType {
        endianBig = 0,
        endianLittle = 1
    };

    unsigned int Encoding : 3;
    unsigned int Endian : 2;
    unsigned int Position;
    unsigned int Length;

    struct DataStorage {
        unsigned char* Data;
        size_t Size;
        size_t Policy;
        const unsigned char* GetDataPtr() const { return Data; }
        unsigned char* GetDataPtr() { return Data; }
        size_t GetSize() const { return Size; }
    } Data;

    EndianType GetEndian() const { return (EndianType)Endian; }
    static EndianType GetNativeEndian() { return endianLittle; }

    template <typename T>
    void AdjustByteOrder(T& v) const
    {
        if (GetEndian() != GetNativeEndian())
            v = (v >> 8) | (v << 8);
    }

protected:
    void ThrowEOFError();
    CheckResult ReadUTFBytes(Scaleform::GFx::ASString& result, unsigned long length);

    __forceinline CheckResult Read(void* dest, unsigned int buff_size)
    {
        if (Position + buff_size > Data.GetSize())
        {
            ThrowEOFError();
            return false;
        }

        memcpy(dest, Data.GetDataPtr() + Position, buff_size);
        Position += buff_size;

        return true;
    }

    __forceinline unsigned short ReadU16()
    {
        unsigned short v;

        if (!Read(&v, sizeof(v)))
            return v;

        AdjustByteOrder(v);
        return v;
    }

public:
    void readUTF(Scaleform::GFx::ASString& result);
};

void ByteArray::readUTF(Scaleform::GFx::ASString& result)
{
    ReadUTFBytes(result, ReadU16()).DoNotCheck();
}

} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a5f30

// @f4 0x1422a5fa0
namespace f4m_1422a5fa0 {
void FUN_1422a4400(void*, void*, void*, int);

void FUN_1422a5fa0(void* apArg1, void* apArg2, int apArg3)
{
    __int64 tmp;
    FUN_1422a4400(apArg1, &tmp, apArg2, apArg3);
}
}   // namespace f4m_1422a5fa0

// @f4 0x1422a5fc0
namespace f4m_1422a5fc0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
protected:
    void ThrowEOFError();

public:

    void readUnsignedByte(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unk40;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readUnsignedByte" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readUnsignedByte(UInt32& result)
{
    const uint64_t index = position;
    if (index >= length)
    {
        ThrowEOFError();
        return;
    }
    ++position;
    result = pData[index];
}

}
}
}
}
}
}   // namespace f4m_1422a5fc0

// @f4 0x1422a5ff0
namespace f4m_1422a5ff0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_utils {

class ByteArray {
public:
    void readUnsignedInt(unsigned long& result);

protected:
    void ThrowEOFError();

private:
    enum { EndianMask = 0x18, LittleEndian = 0x08 };

    unsigned char ObjectState[0x40];
    unsigned Flags;
    unsigned Position;
    void* BufferOwner;
    const unsigned char* Data;
    size_t Size;

    bool ReadAtPosition(void* buffer, unsigned width)
    {
        const unsigned position = Position;
        if (position + width > Size) {
            ThrowEOFError();
            return false;
        }
        memcpy(buffer, Data + position, width);
        return true;
    }
};

// src: PC_PDB_2019 0x1422a5ff0
void ByteArray::readUnsignedInt(unsigned long& result)
{
    const unsigned width = sizeof(result);
    if (!ReadAtPosition(&result, width)) {
        return;
    }
    const unsigned flags = Flags;
    Position += width;
    if ((flags & EndianMask) != LittleEndian) {
        const unsigned long data = result;
        result = (((data & 0x00ff0000) | (data >> 16)) >> 8) |
                 (((data & 0x0000ff00) | (data << 16)) << 8);
    }
}

} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a5ff0
