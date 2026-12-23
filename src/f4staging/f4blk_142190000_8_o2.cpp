// src/f4staging/f4blk_142190000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421981a0
namespace f4m_1421981a0 {
struct Value_1421981a0 {
    uint32_t type;                       
    uint32_t unk04;                      
    uint64_t unk08;                      
};

struct StringData_1421981a0 {
    const char* text;                    
    uint8_t unk08[0x18];                 
    uint32_t length;                     
};

struct StringCheck_1421981a0 {
    uint8_t unk00[0x20];                 
    uint32_t count;                      
};

struct Namespace_1421981a0 {
    uint8_t unk00[0x38];                 
    void* unk38;                         
    uint64_t unk40;                      
    Value_1421981a0 value;               
    StringData_1421981a0* name;          
};

struct XmlContext_1421981a0;

struct XmlObject_1421981a0 {
    uint8_t unk00[0x80];                 
    XmlContext_1421981a0* unk80;         
};

struct XmlContext_1421981a0 {
    uint8_t unk00[0x280];                
    Namespace_1421981a0* defaultNs;      
};

struct Element_1421981a0 {
    uint8_t unk00[0x28];                 
    XmlObject_1421981a0* unk28;          
};

struct StringBuffer_1421981a0 {
    uint8_t unk00;                       
};

bool FUN_1420d6340(const Value_1421981a0& lhs, const Value_1421981a0& rhs);
void FUN_142124340(StringBuffer_1421981a0* buf, const char* text, uint32_t length);
void FUN_1421240c0(StringBuffer_1421981a0* buf, unsigned long ch);

// src: PC_PDB_2019 0x1421981a0
void FUN_1421981a0(Element_1421981a0* element, StringBuffer_1421981a0* buf, Namespace_1421981a0* ns, bool checkDefaultNs)
{
    if (checkDefaultNs)
    {
        Namespace_1421981a0* defaultNs = element->unk28->unk80->defaultNs;
        if (defaultNs != 0 && defaultNs->unk38 == ns->unk38 && FUN_1420d6340(defaultNs->value, ns->value))
            return;
    }

    if ((ns->value.type & 0x1f) == 0xa)
    {
        StringData_1421981a0* data = ns->name;
        StringCheck_1421981a0* check = reinterpret_cast<StringCheck_1421981a0*>(ns->name);
        if (check->count != 0)
        {
            FUN_142124340(buf, data->text, data->length);
            FUN_1421240c0(buf, 0x3a);
        }
    }
}
}   // namespace f4m_1421981a0

// @f4 0x142198230
namespace f4m_142198230 {
struct Payload_142198230 {
    void* data;                        
    void* unk08;                       
    void* unk10;                       
    void* unk18;                       
    uint32_t count;                    
};

struct Candidate_142198230 {
    void* unk00;                       
    void* unk08;                       
    void* unk10;                       
    void* unk18;                       
    void* unk20;                       
    void* unk28;                       
    void* unk30;                       
    void* unk38;                       
    void* unk40;                       
    uint32_t unk48;                    
};

struct Table_142198230 {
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
    void* unk80;                       
    void* unk88;                       
    void* unk90;                       
    void* unk98;                       
    void* unka0;                       
    void* unka8;                       
    void* unkb0;                       
    void* unkb8;                       
    void* unkc0;                       
    void* unkc8;                       
    void* unkd0;                       
    void* unkd8;                       
    void* unke0;                       
    void* unke8;                       
    void* unkf0;                       
    void* unkf8;                       
    void* unk100;                      
    void* unk108;                      
    void* unk110;                      
    void* unk118;                      
    void* unk120;                      
    void* unk128;                      
    void* unk130;                      
    void* unk138;                      
    void* unk140;                      
    void* unk148;                      
    void* unk150;                      
    void* unk158;                      
    void* unk160;                      
    void* unk168;                      
    void* unk170;                      
    void* unk178;                      
    void* unk180;                      
    void* unk188;                      
    void* unk190;                      
    void* unk198;                      
    void* unk1a0;                      
    void* unk1a8;                      
    void* unk1b0;                      
    void* unk1b8;                      
    void* unk1c0;                      
    void* unk1c8;                      
    void* unk1d0;                      
    void* unk1d8;                      
    void* unk1e0;                      
    void* unk1e8;                      
    void* unk1f0;                      
    void* unk1f8;                      
    void* unk200;                      
    void* unk208;                      
    void* unk210;                      
    void* unk218;                      
    void* unk220;                      
    void* unk228;                      
    void* unk230;                      
    void* unk238;                      
    void* unk240;                      
    void* unk248;                      
    void* unk250;                      
    void* unk258;                      
    void* unk260;                      
    void* unk268;                      
    void* unk270;                      
    void* unk278;                      
    Candidate_142198230* unk280;       
};

struct Link_142198230 {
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
    Table_142198230* unk80;            
};

struct Object_142198230 {
    void* unk00;                       
    void* unk08;                       
    void* unk10;                       
    void* unk18;                       
    void* unk20;                       
    Link_142198230* unk28;             
};

struct Item_142198230 {
    void* unk00;                       
    void* unk08;                       
    void* unk10;                       
    void* unk18;                       
    void* unk20;                       
    void* unk28;                       
    void* unk30;                       
    void* unk38;                       
    void* unk40;                       
    uint32_t unk48;                    
    uint32_t unk4c;                    
    void* unk50;                       
    Payload_142198230* unk58;          
};

bool FUN_1420d6340(uint32_t* first, uint32_t* second);
void FUN_1421240c0(void* target, int code);
void FUN_142124340(void* target, void* data, uint32_t count);

void FUN_142198230(Object_142198230* object, void* target, Item_142198230* item, bool useCandidate)
{
    if (useCandidate)
    {
        Candidate_142198230* candidate = object->unk28->unk80->unk280;
        if (candidate != 0 && candidate->unk38 == item->unk38)
        {
            if (FUN_1420d6340(&candidate->unk48, &item->unk48))
                return;
        }
    }

    if ((item->unk48 & 0x1f) == 0xa)
    {
        Payload_142198230* payload = item->unk58;
        if (payload->count != 0)
        {
            FUN_1421240c0(target, 0x3a);
            FUN_142124340(target, payload->data, payload->count);
        }
    }
}
}   // namespace f4m_142198230

// @f4 0x1421982c0
namespace f4m_1421982c0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421982c0() {
}
}   // namespace f4m_1421982c0

// @f4 0x1421982d0
namespace f4m_1421982d0 {
void* FUN_142080150(void* object);
void* FUN_142164f00(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_1421982d0(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_142164f00(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_1421982d0

// @f4 0x142198310
namespace f4m_142198310 {
// Empty stub: returns immediately without touching any state.
void FUN_142198310() {
}
}   // namespace f4m_142198310

// @f4 0x142198320
namespace f4m_142198320 {
extern unsigned char DAT_142ebfb40[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142060270(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_142198320(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142060270(created, source);
        created->unknown000 = DAT_142ebfb40;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_142198320

// @f4 0x142198380
namespace f4m_142198380 {
// Empty stub: returns immediately without touching any state.
void FUN_142198380() {
}
}   // namespace f4m_142198380

// @f4 0x142198390
namespace f4m_142198390 {
// Empty stub: returns immediately without touching any state.
void FUN_142198390() {
}
}   // namespace f4m_142198390

// @f4 0x1421983a0
namespace f4m_1421983a0 {
struct Object_1421983a0 {
    void* vtable;          
    uint64_t unk08;        
    uint64_t unk10;        
    uint64_t unk18;        
    uint64_t unk20;        
    uint64_t unk28;        
    uint64_t unk30;        
    uint64_t unk38;        
    uint32_t unk40;        
    uint8_t unk44;         
    uint64_t unk48;        
};

extern void* DAT_142ec11e0;

void* FUN_142080150(void* arg);
void FUN_142060270(void* object, void* arg);
void FUN_1420be0d0(void* target, void* object);

void FUN_1421983a0(void* target, void* arg1, void* arg2)
{
    Object_1421983a0* object = (Object_1421983a0*)FUN_142080150(arg2);
    if (object != 0)
    {
        FUN_142060270(object, arg2);
        object->vtable = &DAT_142ec11e0;
        object->unk40 = 0;
        object->unk44 = 0;
        object->unk48 = 0;
    }
    else
    {
        object = 0;
    }
    FUN_1420be0d0(arg1, object);
}
}   // namespace f4m_1421983a0

// @f4 0x142198410
namespace f4m_142198410 {
// src: PC_PDB_2019 0x142198410 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ec2a70[];
uint8_t* FUN_142080150(uint8_t*);
uint8_t* FUN_1420a6360(uint8_t*);
void FUN_142060270(uint8_t*, uint8_t*);
void FUN_1420be0d0(uint8_t*, uint8_t*);
void FUN_142122ec0(uint8_t*);

void FUN_142198410(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* r0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    r0 = FUN_142080150(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_142060270(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142ec2a70;
        t1 = *(uint64_t*)(r0 + 0x28);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x80);
        r3 = FUN_1420a6360((uint8_t*)t2);
        *(uint64_t*)(r0 + 0x40) = (uint64_t)r3;
        if (((uint64_t)r3 != (uint64_t)0)) {
            *(uint32_t*)(r3 + 0x20) = ((*(uint32_t*)(r3 + 0x20) + 1) & 0x8fbfffffu);
            v0 = r3;
        } else {
            v0 = 0;
        }
        FUN_142122ec0((r0 + 0x48));
        *(uint64_t*)(r0 + 0x50) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x58) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x60) = (uint64_t)0;
        v1 = r0;
        v2 = 0;
    } else {
        v1 = 0;
        v2 = 0;
    }
    FUN_1420be0d0(a1, v1);
}
}   // namespace f4m_142198410

// @f4 0x1421984f0
namespace f4m_1421984f0 {
// src: PC_PDB_2019 0x1421984f0

extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

class Traits {
public:
    virtual ~Traits();
    void* Alloc() const;
};

namespace InstanceTraits {
    class Traits;
    class Function;
}

namespace Instances {
    class FunctionBase {
        friend class InstanceTraits::Function;
    protected:
        FunctionBase(InstanceTraits::Traits& t) throw();
    };
}

namespace InstanceTraits {
    class Traits : public Scaleform::GFx::AS3::Traits {
    };

    class CTraits : public Traits {
    };

    class Function : public CTraits {
    public:
        virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
    };
}

class Value {
public:
    struct VU {
        void* VObj;
        void* VRef;
        VU() {}
        VU(void* p) : VObj(p) {}
    };

    unsigned int Flags;
    void* Bonus;
    VU value;

private:
    void ReleaseWeakRef();

    bool IsWeakRef() const throw() {
        return (Flags >> 9) & 1;
    }

    void Release() throw() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    void SetFunctionUnsafe(void* f) throw() {
        Flags = (Flags & ~0x1F) | 0x0E;
        value = VU(f);
    }

public:
    void Pick(void* f) throw() {
        Release();
        SetFunctionUnsafe(f);
    }
};

void InstanceTraits::Function::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    Instances::FunctionBase* obj = (Instances::FunctionBase*)t.Alloc();
    if (obj)
        obj = new (obj) Instances::FunctionBase(*this);
    else
        obj = 0;
    result.Pick(obj);
}

} // AS3
} // GFx
} // Scaleform
}   // namespace f4m_1421984f0

// @f4 0x142198560
namespace f4m_142198560 {
// Empty stub: returns immediately without touching any state.
void FUN_142198560() {
}
}   // namespace f4m_142198560

// @f4 0x142198570
namespace f4m_142198570 {
extern unsigned char DAT_142ebea60[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142060270(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_142198570(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142060270(created, source);
        created->unknown000 = DAT_142ebea60;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_142198570

// @f4 0x1421985d0
namespace f4m_1421985d0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421985d0() {
}
}   // namespace f4m_1421985d0

// @f4 0x1421985e0
namespace f4m_1421985e0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421985e0() {
}
}   // namespace f4m_1421985e0

// @f4 0x1421985f0
namespace f4m_1421985f0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421985f0() {
}
}   // namespace f4m_1421985f0

// @f4 0x142198600
namespace f4m_142198600 {
extern unsigned char DAT_142ebea60[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142060270(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_142198600(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142060270(created, source);
        created->unknown000 = DAT_142ebea60;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_142198600

// @f4 0x142198660
namespace f4m_142198660 {
void* FUN_142080150(void* object);
void* FUN_1421675a0(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_142198660(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_1421675a0(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_142198660

// @f4 0x1421986a0
namespace f4m_1421986a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned int m48; // +0x48
    int m4c; // +0x4c
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x3];
    int m5c; // +0x5c
    int m60; // +0x60
    unsigned char m64; // +0x64
};

extern unsigned char DAT_142ec0860[];
void FUN_142060270(Object*, void*);
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void FUN_142122ec0(void*);

void FUN_1421986a0(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value5;
    if (result != 0)
    {
        FUN_142060270(result, apArg3);
        result->m40 = 0;
        result->m48 = 0xffffffff;
        result->m0 = DAT_142ec0860;
        result->m4c = 0;
        FUN_142122ec0(&result->m50);
        result->m58 = 0;
        result->m5c = 0;
        result->m60 = 0x800;
        result->m64 = 0;
        value5 = result;
    }
    else
    {
        value5 = 0;
    }
    FUN_1420be0d0(apArg2, value5);
}
}   // namespace f4m_1421986a0

// @f4 0x142198730
namespace f4m_142198730 {
// Empty stub: returns immediately without touching any state.
void FUN_142198730() {
}
}   // namespace f4m_142198730

// @f4 0x142198740
namespace f4m_142198740 {
// Empty stub: returns immediately without touching any state.
void FUN_142198740() {
}
}   // namespace f4m_142198740

// @f4 0x142198750
namespace f4m_142198750 {
// Empty stub: returns immediately without touching any state.
void FUN_142198750() {
}
}   // namespace f4m_142198750

// @f4 0x142198760
namespace f4m_142198760 {
// Empty stub: returns immediately without touching any state.
void FUN_142198760() {
}
}   // namespace f4m_142198760

// @f4 0x142198770
namespace f4m_142198770 {
extern "C" void* FUN_142080150(void*);
extern "C" void FUN_142060270(void*, void*);
extern "C" void FUN_1420be0d0(void*, void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class Object;

namespace InstanceTraits {
class Traits;
}

class Traits
{
public:
    void* Alloc() const;
};

class Instance_198770
{
public:
    Instance_198770(InstanceTraits::Traits& t);
};

class Global
{
public:
    uint8_t pad00[0x10];
    void* Support;
};

namespace InstanceTraits {
class Traits : public Scaleform::GFx::AS3::Traits
{
public:
    uint8_t pad00[0x80];
    Global* GlobalObject;
};
}

namespace Instances {
namespace fl {
class XML_198770
{
public:
    void* VTable;
    uint8_t pad08[0x38];
    void* TextNode;
    void* Parent;
};
}
}

extern const char DAT_142ec1950[];

class Value
{
public:
    void Pick(Object* obj);
};

namespace InstanceTraits {
namespace fl {
class XML_198770
{
public:
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};
}
}

// src: PC_PDB_2019 0x142198770
void InstanceTraits::fl::XML_198770::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    Instances::fl::XML_198770* obj = (Instances::fl::XML_198770*)FUN_142080150(&t);
    Instances::fl::XML_198770* made;
    if (obj)
    {
        FUN_142060270(obj, &t);
        obj->VTable = (void*)DAT_142ec1950;
        void* support = t.GlobalObject->Support;
        obj->TextNode = (uint8_t*)*(void**)((uint8_t*)support + 0x208) + 0x40;
        ++*(uint32_t*)((uint8_t*)obj->TextNode + 0x18);
        obj->Parent = 0;
        made = obj;
    }
    else
    {
        made = 0;
    }
    FUN_1420be0d0(&result, made);
}

}
}
}
}   // namespace f4m_142198770

// @f4 0x1421987f0
namespace f4m_1421987f0 {
extern unsigned char DAT_142ec25a0[];

struct CreatedObject
{
    unsigned char* unknown000;
    uint8_t unknown008[0x38];
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
};

CreatedObject* FUN_142080150(void* context);
void FUN_142060270(CreatedObject* object, void* context);
void* FUN_1420be0d0(void* source, CreatedObject* object);

void* FUN_1421987f0(void* output, void* source, void* context)
{
    CreatedObject* created = FUN_142080150(context);
    if (created != NULL)
    {
        FUN_142060270(created, context);
        created->unknown000 = DAT_142ec25a0;
        created->unknown040 = 0;
        created->unknown048 = 0;
        created->unknown050 = 0;
        created->unknown058 = 0;
        created->unknown060 = 0;
        created->unknown068 = 0;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(source, created);
}
}   // namespace f4m_1421987f0

// @f4 0x142198870
namespace f4m_142198870 {
// Empty stub: returns immediately without touching any state.
void FUN_142198870() {
}
}   // namespace f4m_142198870

// @f4 0x142198880
namespace f4m_142198880 {
// Empty stub: returns immediately without touching any state.
void FUN_142198880() {
}
}   // namespace f4m_142198880

// @f4 0x142198890
namespace f4m_142198890 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

struct Object3
{
    void* m0; // +0x0
};

void* FUN_142080150(void*, void*);
void* FUN_142164f00(void*, void*);

void* FUN_142198890(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m28->mc8;
    void* result = FUN_142080150(apArg1->m28->mc8, apArg2);
    if (result != 0)
    {
        void* result2 = FUN_142164f00(result, value);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142198890

// @f4 0x1421988f0
namespace f4m_1421988f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits;
}
}
}
uint8_t * FUN_1421988f0(uint8_t *self,uint8_t *a1);
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits {
public:
    void * Alloc() const;
};
}
}
}

extern uint8_t* DAT_142ebc988;
extern uint8_t* DAT_142ec11e0;
uint8_t FUN_142060270(uint8_t *, uint8_t *);
uint64_t FUN_142062190(uint8_t *, uint8_t *, uint8_t *, uint8_t *);

void FUN_1420c6790(uint8_t *);

inline uint8_t * acc_0x80_0(uint8_t *r) { return *(uint8_t * *)(r + 0x80); }

inline uint8_t * acc_200_1(uint8_t *r) { return *(uint8_t * *)(r + 200); }

uint8_t * FUN_1421988f0(uint8_t *self,uint8_t *a1)
{
    int64_t *v1;
    uint8_t *this_00;
    uint8_t *this_01;
    uint8_t *this_02;

    v1 = *(int64_t **)(*(int64_t *)(*(int64_t *)(self + 0x28) + 0x80) + 0x30);
    this_00 = (uint8_t *)(*(uint64_t (**)(int64_t *, uint64_t, uint64_t))(*v1 + 0x50))(v1,0xf0,0);
    if (this_00 != (uint8_t *)0x0) {
        this_01 = (uint8_t *) FUN_142062190(this_00,acc_0x80_0((uint8_t *)(*(int64_t *)(self + 0x28))), (uint8_t *)&DAT_142ebc988,(uint8_t *)self);
    }
    else {
        this_01 = (uint8_t *)0x0;
    }
    this_02 = ((uint8_t *)(((Scaleform::GFx::AS3::Traits *)(acc_200_1((uint8_t *)(*(int64_t *)(self + 0x28)))))->Alloc()));
    if (this_02 != (uint8_t *)0x0) {
        FUN_142060270(this_02,(uint8_t *)this_01);
        *(uint32_t *)(this_02 + 0x40) = 0;
        *(uint8_t ***)this_02 = &DAT_142ec11e0;
        this_02[0x44] = (uint8_t)0x0;
        *(uint64_t *)(this_02 + 0x48) = 0;
    }
    else {
        this_02 = (uint8_t *)0x0;
    }
    *(uint8_t **)a1 = this_02;
    if (((this_01 != (uint8_t *)0x0) && (((uint64_t)this_01 & 1) == 0)) && ((*(uint32_t *)(this_01 + 0x20) & 0x3fffff) != 0)) {
        *(uint32_t *)(this_01 + 0x20) = *(uint32_t *)(this_01 + 0x20) - 1;
        FUN_1420c6790(this_01);
    }
    return a1;
}
}   // namespace f4m_1421988f0

// @f4 0x1421989d0
namespace f4m_1421989d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

struct Object3
{
    void* m0; // +0x0
};

void* FUN_142080150(void*, void*);
void* FUN_1421658f0(void*, void*);

void* FUN_1421989d0(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m28->mc8;
    void* result = FUN_142080150(apArg1->m28->mc8, apArg2);
    if (result != 0)
    {
        void* result2 = FUN_1421658f0(result, value);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1421989d0

// @f4 0x142198a30
namespace f4m_142198a30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

struct Object3
{
    void* m0; // +0x0
};

void* FUN_142080150(void*, void*);
void* FUN_142166240(void*, void*);

void* FUN_142198a30(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m28->mc8;
    void* result = FUN_142080150(apArg1->m28->mc8, apArg2);
    if (result != 0)
    {
        void* result2 = FUN_142166240(result, value);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142198a30

// @f4 0x142198a90
namespace f4m_142198a90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    void* FUN_142198a90(Object4* apArg2);
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned int m48; // +0x48
    int m4c; // +0x4c
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x3];
    int m5c; // +0x5c
    int m60; // +0x60
    unsigned char m64; // +0x64
};

struct Object4
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0860[];
void FUN_142060270(Object3*, void*);
Object3* FUN_142080150(void*, void*);
void FUN_142122ec0(void*);

void* Object::FUN_142198a90(Object4* apArg2)
{
    Object3* __restrict result;
    void* value = this->m28->mc8;
    result = FUN_142080150(this->m28->mc8, apArg2);
    if (result != 0)
    {
        FUN_142060270(result, value);
        result->m40 = 0;
        result->m48 = 0xffffffff;
        result->m0 = DAT_142ec0860;
        result->m4c = 0;
        FUN_142122ec0(&result->m50);
        result->m58 = 0;
        result->m5c = 0;
        result->m60 = 0x800;
        result->m64 = 0;
        apArg2->m0 = result;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142198a90

// @f4 0x142198b30
namespace f4m_142198b30 {
struct Owner_142198b30 {
    char unk00[0x28];
    void* unk28;
};

struct Source_142198b30 {
    char unk00[0xd8];
    void* unkD8;
};

struct Result_142198b30 {
    void* vtable;
    char unk08[0x40];
    void* unk48;
};

extern char DAT_142ebef70;

void* FUN_142080150(void* source);
void FUN_142166240(Result_142198b30* result, void* source);

Result_142198b30** FUN_142198b30(Owner_142198b30* owner, Result_142198b30** out, void* arg)
{
    Source_142198b30* source = *(Source_142198b30**)((char*)owner->unk28 + 0xd8);
    Result_142198b30* result = (Result_142198b30*)FUN_142080150(source);
    if (result)
    {
        FUN_142166240(result, source);
        result->unk48 = arg;
        result->vtable = &DAT_142ebef70;
        *out = result;
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace f4m_142198b30

// @f4 0x142198bb0
namespace f4m_142198bb0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142198bb0
extern "C" double floor(double x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
struct ClassInfo
{
};
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform {
namespace GFx {
    typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    GFx::Double __cdecl FUN_1421ae900();
    inline bool __stdcall IsNaNOrInfinity(Double v)
    {
        typedef char assertion_failed___FILE___113[2*!!(sizeof(double) == sizeof(UInt64))-1] ;;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return ((u.I & 0x7FF0000000000000) == 0x7FF0000000000000);
    }
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Date : public Instances::fl::Object
    {
    public:
        enum {
            MsPerDay        = 86400000,
            HoursPerDay     = 24,
            MinutesPerHour  = 60,
            SecondsPerMinute= 60,
            MsPerSecond     = 1000,
            MsPerMinute     = MsPerSecond * SecondsPerMinute,
            MsPerHour       = MsPerMinute * MinutesPerHour
        };
        static Double   MakeTime(Double hour, Double minute, Double sec, Double ms);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    static inline double toInt(double x)
    {
        return x > 0 ? floor(x) : -floor(-x);
    }
    Double Date::MakeTime(Double hour, Double minute, Double sec, Double ms)
    {
        if (NumberUtil::IsNaNOrInfinity(hour + minute + sec + ms))
            return NumberUtil::FUN_1421ae900();
        Double time = toInt(hour) * MsPerHour + toInt(minute) * MsPerMinute +
                      toInt(sec) * MsPerSecond + toInt(ms);
        return time;
    }
}}
}}}
}   // namespace f4m_142198bb0

// @f4 0x142198d20
namespace f4m_142198d20 {
struct Inner_142198d20 {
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
    virtual void* unk60();
};

struct Middle_142198d20 {
    uint8_t unk00[0x38];
    Inner_142198d20* inner;
};

struct Outer_142198d20 {
    uint8_t unk00[0x80];
    Middle_142198d20* middle;
};

struct Root_142198d20 {
    uint8_t unk00[0x28];
    Outer_142198d20* outer;
};

void FUN_142197740(void* target, void* arg2, void* arg3, void* arg4, void* arg5, void* arg6);

void* FUN_142198d20(Root_142198d20* root, void* arg2, void* arg3, void* arg4, void* arg5, void* arg6)
{
    Inner_142198d20* inner = root->outer->middle->inner;
    void* result = inner->unk60();
    void* target = *(void**)((uint8_t*)result + 0xc8);
    FUN_142197740(target, arg2, target, arg3, arg4, arg5);
    return arg2;
}
}   // namespace f4m_142198d20

// @f4 0x142198f80
namespace f4m_142198f80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
template <class T>
class Pickable
{
public:
    Pickable(T* p) : pV(p) {}
    T* pV;
};

namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {
class XMLList;
}
}

namespace Instances {
namespace fl {
class XMLList;
}
}

struct Object4_142198f80
{
    uint8_t pad0[0xc8];
    InstanceTraits::fl::XMLList* mc8;
};

struct Object3_142198f80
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
    virtual Object4_142198f80* vf12();
};

struct Object2_142198f80
{
    uint8_t pad0[0x38];
    Object3_142198f80* m38;
};

struct Object1_142198f80
{
    uint8_t pad0[0x80];
    Object2_142198f80* m80;
};

namespace Instances {
namespace fl {
class XML
{
public:
    Pickable<XMLList> MakeXMLListInstance();
    uint8_t pad0[0x28];
    Object1_142198f80* m28;
};
}
}
}
}
}

Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> FUN_1420b7230(Scaleform::GFx::AS3::InstanceTraits::fl::XMLList*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
// src: PC_PDB_2019 0x142198f80
Pickable<XMLList> XML::MakeXMLListInstance()
{
    return FUN_1420b7230(m28->m80->m38->vf12()->mc8);
}
}
}
}
}
}
}   // namespace f4m_142198f80
