// src/f4staging/f4blk_142170000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142171290
namespace f4m_142171290 {
// src: PC_PDB_2019 0x142171290
// Scaleform::GFx::AS3::Instances::fl::XML::AS3Replace
// The XML instance does not implement Replace; the operation reports success.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Multiname
{
public:
	char m_data[48];
};

class Value
{
public:
	char m_data[32];
};

// Result of an AS3 operation: one boolean.
class CheckResult
{
public:
	CheckResult(bool a_result) : m_result(a_result) {}

private:
	bool m_result;
};

namespace Instances
{
namespace fl
{

class XML
{
public:
	virtual CheckResult AS3Replace(const Multiname& prop_name, const Value& value);
};

CheckResult XML::AS3Replace(const Multiname& prop_name, const Value& value)
{
	return CheckResult(true);
}

}   // namespace fl
}   // namespace Instances
}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_142171290

// @f4 0x142171540
namespace f4m_142171540 {
struct Variant_142171540 {
    int32_t bits;              
    uint64_t value;            
    uint64_t extra;            

    inline void Release();
};

struct Resolver_142171540 {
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
    virtual void resolve(Variant_142171540* out, int32_t flag, Variant_142171540* input, bool extraFlag);
};

struct Mid_142171540 {
    uint8_t unk00[0xc8];       
    void* unkc8;               

    inline void* GetUnkc8() const;
};

struct SubObject_142171540 {
    uint8_t unk00[0xa8];       
    uint8_t flagA8;            
    uint8_t unkA9[0x137];      
    Mid_142171540* unk1e0;     
};

struct Outer_142171540 {
    uint8_t unk00[0x80];       
    SubObject_142171540* unk80; 
};

struct Self_142171540 {
    void** vtbl;               
    uint8_t unk08[0x20];       
    Outer_142171540* unk28;    
};

typedef void (*ProcessFn_142171540)(Self_142171540* self, uint64_t value);

Resolver_142171540* FUN_1420a3b70(void* arg);
void FUN_1421a02a0(void* context, Self_142171540* self);
void FUN_1420c6b30(Variant_142171540* variant);
void FUN_1420c6890(Variant_142171540* variant);

inline void* Mid_142171540::GetUnkc8() const
{
    return unkc8;
}

inline void Variant_142171540::Release()
{
    int32_t type = bits;
    if ((type & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)type >> 9) & 1)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
}

void FUN_142171540(Self_142171540* self, void* context, Variant_142171540* variant)
{
    uint32_t type = (uint32_t)variant->bits & 0x1f;
    if (type != 0) {
        if (!(((type - 0xc) <= 3 || type == 0xa) && variant->extra == 0)) {
            Outer_142171540* outer = self->unk28;
            SubObject_142171540* sub = outer->unk80;
            Variant_142171540 local;
            local.bits = 0;
            local.value = 0;
            Mid_142171540* mid = sub->unk1e0;
            Resolver_142171540* resolver = FUN_1420a3b70(mid->GetUnkc8());
            resolver->resolve(&local, 1, variant, true);
            if (sub->flagA8 != 0) {
                local.Release();
                return;
            }
            ((ProcessFn_142171540)self->vtbl[0x15])(self, local.extra);
            local.Release();
        }
    }
    FUN_1421a02a0(context, self);
}
}   // namespace f4m_142171540

// @f4 0x142171670
namespace f4m_142171670 {
struct RefCounted_1421768b0;

struct RefCounted_142171670 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Owner_142171670 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void** unk58;
    uint64_t unk60;
};

struct Result_142171670 {
    uint64_t unk00;
    RefCounted_142171670* unk08;
};

void* FUN_14205fb80(void* out, uint32_t id, void* arg);
void FUN_1420d8800(void* arg, void* value);
void FUN_1421aca00(RefCounted_1421768b0*);
void FUN_142171540(void* arg);

Result_142171670* FUN_142171670(Owner_142171670* owner, Result_142171670* result)
{
    result->unk00 = 0;

    if (owner->unk60 != 1) {
        void* arg = *(void**)((uint8_t*)owner->unk28 + 0x80);
        uint8_t buffer[0x10];
        void* ret = FUN_14205fb80(buffer, 0x43e, arg);
        FUN_1420d8800(arg, ret);
        RefCounted_142171670* ref = *(RefCounted_142171670**)(buffer + 8);
        if (--ref->refCount == 0)
            FUN_1421aca00((RefCounted_1421768b0*)ref);
    } else {
        FUN_142171540(*owner->unk58);
    }

    return result;
}
}   // namespace f4m_142171670

// @f4 0x1421716f0
namespace f4m_1421716f0 {
// src: PC_PDB_2019 0x1421716f0 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void FUN_142171540(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void FUN_1421716f0(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        FUN_142171540(*self->children, first, second);
    }
}
}   // namespace f4m_1421716f0

// @f4 0x142171760
namespace f4m_142171760 {
struct Object;

struct Object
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
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22(void*);
};


void FUN_142171760(Object* apArg1)
{
    __int64 tmp;
    apArg1->vf22(&tmp);
}
}   // namespace f4m_142171760

// @f4 0x142171780
namespace f4m_142171780 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};


namespace AS3 {

class Value;

class VM
{
public:
    enum ErrorID { eXMLOnlyWorksWithOneItemLists = 0x43e };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

    void ThrowUninitializedError(const Error& err) throw();
};

struct VMHolder
{
    char pad[0x80];
    VM* vm;                         // 0x80
};

namespace Instances {
namespace fl {

class XML;
struct XMLPtr { XML* pObject; };

class Object
{
public:
    char pad00[0x28];
    VMHolder* pTraits;              // 0x28
    VM& GetVM() { return *pTraits->vm; }
    char pad30[0x40 - 0x30];
};

class XML : public Object
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void AS3appendChild(XMLPtr& result, const Value& child);
};

class XMLList : public Object
{
public:
    XMLPtr AS3appendChild(const Value& child);

    char pad40[0x58 - 0x40];
    XMLPtr* ListData;               // 0x58
    uint64_t ListSize;              // 0x60
};

// src: PC_PDB_2019 0x142171780
XMLPtr XMLList::AS3appendChild(const Value& child)
{
    XMLPtr result;
    result.pObject = 0;
    if (ListSize != 1) {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eXMLOnlyWorksWithOneItemLists, vm));
    } else {
        XMLPtr tmp;
        ListData[0].pObject->AS3appendChild(tmp, child);
    }
    return result;
}

}
}
}
}
}
}   // namespace f4m_142171780

// @f4 0x142171800
namespace f4m_142171800 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x28];
    Object4* m58;
    void* m60;
    void FUN_142171800() throw();
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    uint32_t m18;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf3();
    virtual void vf4();
    virtual void vf6();
    virtual void vf2();
    virtual void vf5() throw();
    virtual void vf8();
    virtual void vf7();
    virtual void vf10();
    virtual void vf9();
    virtual void vf13();
    virtual void vf12();
    virtual void vf11();
    virtual void vf18();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf19();
    virtual void vf20();
    virtual void vf17();
    virtual void vf21() throw();
    virtual void* vf22(void*) throw();
};

struct StackObj20
{
    int8_t pad0[0x8];
    Object3* __restrict m8;
};

extern "C" void* FUN_14205fb80(void*, uint32_t, void*);
extern "C" void* FUN_1420d8800(void*, void*);
extern "C" void FUN_1421aca00(void*);

void Object::FUN_142171800()
{
    __int64 tmp2;
    StackObj20 tmp;
    if ((unsigned __int64)this->m60 != 1)
    {
        void* value = this->m28->m80;
        FUN_1420d8800(value, FUN_14205fb80(&tmp, 0x43eu, value));
        Object3* node = tmp.m8;
        if (--node->m18 != 0)
        {
            return;
        }
        FUN_1421aca00(node);
        return;
    }
    (&this->m58->m0)[0]->vf22(&tmp2);
}
}   // namespace f4m_142171800

// @f4 0x142171870
namespace f4m_142171870 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142171890(void*, Object*);

void* FUN_142171870(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142171890(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142171870

// @f4 0x142171b60
namespace f4m_142171b60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142171b80(void*, Object*);

void* FUN_142171b60(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142171b80(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142171b60

// @f4 0x142171b80
namespace f4m_142171b80 {
extern const void* const DAT_142ec25a0[];

void* FUN_142080150(void* arg);
void FUN_142060270(void* object, void* arg);
void FUN_1420c6790(void* object);

struct RefCounted_142171b80
{
    uint8_t unk00[0x20];
    uint32_t refAndFlags;   
};

struct Holder_142171b80
{
    void* ptr;   
};

struct Inner_142171b80
{
    uint8_t unk00[0x38];
    void* unk38;   
};

struct Outer_142171b80
{
    uint8_t unk00[0x80];
    Inner_142171b80* unk80;   
};

struct Owner_142171b80
{
    uint8_t unk00[0x28];
    Outer_142171b80* unk28;   
};

struct Self_142171b80
{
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160(void* arg);
};

void FUN_142171b80(Self_142171b80* self, Holder_142171b80* holder)
{
    Owner_142171b80* owner = (Owner_142171b80*)self;
    Outer_142171b80* outer = owner->unk28;
    Inner_142171b80* inner = outer->unk80;
    void* unk38 = inner->unk38;
    void* vtable = *(void**)unk38;
    void* result = ((void* (*)(void*))(*((void***)vtable + 12)))(unk38);
    void* arg = *(void**)((uint8_t*)result + 0xc8);

    void* object = FUN_142080150(arg);
    void* created;
    if (object)
    {
        FUN_142060270(object, arg);
        *(const void* const**)object = DAT_142ec25a0;
        *(void**)((uint8_t*)object + 0x40) = 0;
        *(void**)((uint8_t*)object + 0x48) = 0;
        *(void**)((uint8_t*)object + 0x50) = 0;
        *(void**)((uint8_t*)object + 0x58) = 0;
        *(void**)((uint8_t*)object + 0x60) = 0;
        *(void**)((uint8_t*)object + 0x68) = 0;
        created = object;
    }
    else
    {
        created = object;
    }

    void* old = holder->ptr;
    if (created != old)
    {
        if (old)
        {
            if ((uintptr_t)old & 1)
            {
                holder->ptr = (void*)((uintptr_t)old - 1);
            }
            else
            {
                RefCounted_142171b80* rc = (RefCounted_142171b80*)old;
                uint32_t count = rc->refAndFlags;
                if ((count & 0x3fffff) != 0)
                {
                    rc->refAndFlags = count - 1;
                    FUN_1420c6790(rc);
                }
            }
        }
        holder->ptr = created;
    }

    void* selfVtable = *(void**)self;
    ((void (*)(void*, void*))(*((void***)selfVtable + 44)))(self, created);
}
}   // namespace f4m_142171b80
