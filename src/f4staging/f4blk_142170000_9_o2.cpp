// src/f4staging/f4blk_142170000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142179290
namespace f4m_142179290 {
struct RefCounted_1421768b0;

struct RefCounted_142179290 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Owner_142179290 {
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

struct Result_142179290 {
    uint64_t unk00;
    RefCounted_142179290* unk08;
};

void* FUN_14205fb80(void* out, uint32_t id, void* arg);
void FUN_1420d8800(void* arg, void* value);
void FUN_1421aca00(RefCounted_1421768b0*);
void FUN_1421790e0(void* arg);

Result_142179290* FUN_142179290(Owner_142179290* owner, Result_142179290* result)
{
    result->unk00 = 0;

    if (owner->unk60 != 1) {
        void* arg = *(void**)((uint8_t*)owner->unk28 + 0x80);
        uint8_t buffer[0x10];
        void* ret = FUN_14205fb80(buffer, 0x43e, arg);
        FUN_1420d8800(arg, ret);
        RefCounted_142179290* ref = *(RefCounted_142179290**)(buffer + 8);
        if (--ref->refCount == 0)
            FUN_1421aca00((RefCounted_1421768b0*)ref);
    } else {
        FUN_1421790e0(*owner->unk58);
    }

    return result;
}
}   // namespace f4m_142179290

// @f4 0x142179310
namespace f4m_142179310 {
// src: PC_PDB_2019 0x142179310 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void FUN_1421790e0(void *child, void *first, void *second) throw();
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

void FUN_142179310(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        FUN_1421790e0(*self->children, first, second);
    }
}
}   // namespace f4m_142179310

// @f4 0x142179380
namespace f4m_142179380 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1420d16d0(void*, void*);
void FUN_14219d570(void*, void*);

void FUN_142179380(Object* apArg1, void* apArg2)
{
    FUN_14219d570(&apArg1->m40, apArg2);
    FUN_1420d16d0(apArg2, apArg1);
}
}   // namespace f4m_142179380

// @f4 0x142179690
namespace f4m_142179690 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template <class T>
class SPtr {
public:
    SPtr& SetPtr(T* p);
    SPtr& operator=(T* p) { return SetPtr(p); }
    T* pObject;
};
namespace Instances { namespace fl {
class XML {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual void VUnk046();
    virtual void VUnk047();
    virtual void VUnk048();
    virtual void VUnk049();
    virtual void VUnk050();
    virtual void VUnk051();
    virtual void VUnk052();
    virtual void SetChildren(const Value& value);

    void AS3setChildren(SPtr<XML>& result, const Value& value);
};
}}
}}}

// src: PC_PDB_2019 0x142179690
void Scaleform::GFx::AS3::Instances::fl::XML::AS3setChildren(SPtr<XML>& result, const Value& value) {
    SetChildren(value);
    result = this;
}
}   // namespace f4m_142179690

// @f4 0x1421796d0
namespace f4m_1421796d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1421796f0(void*, Object*);

void* FUN_1421796d0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_1421796f0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1421796d0

// @f4 0x1421796f0
namespace f4m_1421796f0 {
struct RefCounted_1421768b0;

struct RefCounted_1421796f0 {
    uint8_t unk00[0x18];                     
    long refCount;                           
};

struct Local_1421796f0 {
    uint64_t unk00;                          
    RefCounted_1421796f0* refTarget;         
};

struct Holder_1421796f0 {
    uint8_t unk00[0x80];                     
    void* inner;                             
};

struct Inner_1421796f0 {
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
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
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
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8(void* context);
};

struct Object_1421796f0 {
    uint8_t unk00[0x28];                     
    Holder_1421796f0* unk28;                 
    uint8_t unk30[0x28];                     
    Inner_1421796f0** unk58;                 
    uint64_t unk60;                          
};
void* FUN_14205fb80(void*,uint32_t,void*);
void FUN_1420d8800(void* inner, void* result);
void FUN_1421aca00(RefCounted_1421768b0*);
void FUN_1421a02a0(void*,void*);

void FUN_1421796f0(Object_1421796f0* obj, void* target, void* context)
{
    if (obj->unk60 != 1)
    {
        Local_1421796f0 local;
        void* inner = obj->unk28->inner;
        void* result = FUN_14205fb80((void*)&local, 0x43e, inner);
        FUN_1420d8800(inner, result);
        RefCounted_1421796f0* refTarget = local.refTarget;
        if (--refTarget->refCount == 0)
            FUN_1421aca00((RefCounted_1421768b0*)refTarget);
        return;
    }

    Inner_1421796f0* inner = *obj->unk58;
    inner->unk1a8(context);
    FUN_1421a02a0(target, (void*)inner);
}
}   // namespace f4m_1421796f0

// @f4 0x142179780
namespace f4m_142179780 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry
    {
        DateEntryZero = 0,
        DateEntryOne = 1,
        DateEntryTwo = 2
    };
    int GetLocalTZA(void) const;
    void applyDateArgs(Value& result, unsigned int argc, Value const* const argv, DateEntry entry, double offset);
    void FUN_142179780(Value& result, unsigned int argc, Value const* const argv);
};
}}}}}

void Scaleform::GFx::AS3::Instances::fl::Date::FUN_142179780(Value& result, unsigned int argc, Value const* const argv)
{
    double offset = (double)GetLocalTZA();
    applyDateArgs(result, argc, argv, DateEntryTwo, offset);
}
}   // namespace f4m_142179780

// @f4 0x1421797f0
namespace f4m_1421797f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {

class Date
{
public:
    uint8_t unknown000[0x40];
    int LocalTZA;
    bool UseDST;
    uint8_t unknown045[0x3];
    double TimeValue;

    enum DateEntry
    {
        FullYear = 0
    };

    int GetLocalTZA(void) const;
    void applyDateArgs(Value& result, unsigned int argc, Value const* const argv, DateEntry entry, double value);
    void FUN_1421797f0(Value& result, unsigned int argc, Value const* const argv);
};

} } } } }

void Scaleform::GFx::AS3::Instances::fl::Date::FUN_1421797f0(Value& result, unsigned int argc, Value const* const argv)
{
    double offset = static_cast<double>(GetLocalTZA());
    applyDateArgs(result, argc, argv, FullYear, offset);
}
}   // namespace f4m_1421797f0

// @f4 0x142179860
namespace f4m_142179860 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
namespace Instances { namespace fl {
class Object { public: virtual ~Object(); char pad[0x38]; };
class Date : public Object
{
public:
    enum TimeEntry { teHours = 0 };
    int LocalTZA;
    bool UseDST;
    double TimeValue;
    void AS3setHours(Value& result, unsigned int argc, const Value* const argv);
    int GetLocalTZA() const;
    void applyTimeArgs(Value& result, unsigned int argc, const Value* const argv, TimeEntry te, double offset);
};

// src: PC_PDB_2019 0x142179860
void Date::AS3setHours(Value& result, unsigned int argc, const Value* const argv)
{
    applyTimeArgs(result, argc, argv, teHours, GetLocalTZA());
}
}}}}}
}   // namespace f4m_142179860

// @f4 0x1421798d0
namespace f4m_1421798d0 {
struct RefCounted_1421768b0;

struct Counted_1421798d0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint32_t refCount;                  
};

struct Holder_1421798d0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
    Counted_1421798d0* counted;         
};

struct Source_1421798d0 {
    uint8_t flags;                      
    uint8_t unk01;                      
    uint16_t unk02;                     
    uint32_t unk04;                     
    uint64_t unk08;                     
    Holder_1421798d0* holder;           
};

struct Outer_1421798d0 {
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
    void* inner;                        
};

struct Local_1421798d0 {
    uint64_t unk00;                     
};

struct TempResult_1421798d0 {
    uint64_t unk00;                     
    Counted_1421798d0* counted;         
};

struct FlagResult_1421798d0 {
    uint8_t flag;                       
};

class Context_1421798d0 {
public:
    virtual void virt00();
    virtual void virt01();
    virtual void virt02();
    virtual void virt03();
    virtual void virt04();
    virtual void virt05();
    virtual void virt06();
    virtual void virt07();
    virtual void virt08();
    virtual void virt09();
    virtual void virt0a();
    virtual void virt0b();
    virtual void virt0c();
    virtual void virt0d();
    virtual void virt0e();
    virtual void virt0f();
    virtual void virt10();
    virtual void virt11();
    virtual void virt12();
    virtual void virt13();
    virtual void virt14();
    virtual void virt15();
    virtual void virt16();
    virtual void virt17();
    virtual void virt18();
    virtual void virt19();
    virtual uint32_t getType();

    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    Outer_1421798d0* outer;             
    uint64_t unk30;                     
    uint64_t unk38;                     
    Counted_1421798d0* counted;         
};

bool FUN_1420b5180(Source_1421798d0* source);
void FUN_142087920(Source_1421798d0* source, Local_1421798d0* local, Counted_1421798d0** slot);
FlagResult_1421798d0* FUN_1421968e0(Local_1421798d0* local, Counted_1421798d0** slot);
void* FUN_14205fb80(void*, uint32_t, void*);
void FUN_1420d8800(void* inner, void* value);
void FUN_1421aca00(RefCounted_1421768b0*);

void FUN_1421798d0(Context_1421798d0* context, void* unused, Source_1421798d0* source)
{
    Local_1421798d0 local;

    uint32_t kind = context->getType();
    if (kind == 2 || kind == 3)
        return;

    void* inner = context->outer->inner;

    if (FUN_1420b5180(source)) {
        Counted_1421798d0* newCounted = source->holder->counted;
        ++newCounted->refCount;
        Counted_1421798d0* oldCounted = context->counted;
        if (--oldCounted->refCount == 0)
            FUN_1421aca00(reinterpret_cast<RefCounted_1421768b0*>(oldCounted));
        context->counted = newCounted;
    } else {
        if (source->flags & 0x1f)
            FUN_142087920(source, &local, &context->counted);
    }

    if (FUN_1421968e0(&local, &context->counted)->flag == 0) {
        TempResult_1421798d0 temp;
        void* value = FUN_14205fb80(&temp, 0x45d, inner);
        FUN_1420d8800(inner, value);
        Counted_1421798d0* counted = temp.counted;
        if (--counted->refCount == 0)
            FUN_1421aca00(reinterpret_cast<RefCounted_1421768b0*>(counted));
    }
}
}   // namespace f4m_1421798d0

// @f4 0x1421799a0
namespace f4m_1421799a0 {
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
    void AS3setLocalName(const Value& result, const Value& name) throw();
};

struct XMLPtr { XML* pObject; };

class XMLList : public Object
{
public:
    void AS3setLocalName(const Value& result, const Value& name);

    char pad40[0x58 - 0x40];
    XMLPtr* ListData;               // 0x58
    uint64_t ListSize;              // 0x60
};

// src: PC_PDB_2019 0x1421799a0
void XMLList::AS3setLocalName(const Value& result, const Value& name)
{
    if (ListSize != 1) {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eXMLOnlyWorksWithOneItemLists, vm));
        return;
    }
    ListData[0].pObject->AS3setLocalName(result, name);
}

}
}
}
}
}
}   // namespace f4m_1421799a0

// @f4 0x142179a10
namespace f4m_142179a10 {
int FUN_142192b60(void* context, void* item, uint32_t index, void* data);
void FUN_1421a41d0(void* context, void* item, uint32_t index, void* data, int kind, double value);

void FUN_142179a10(void* context, void* item, uint32_t index, void* data)
{
    int result = FUN_142192b60(context, item, index, data);
    FUN_1421a41d0(context, item, index, data, 3, (double)result);
}
}   // namespace f4m_142179a10

// @f4 0x142179a80
namespace f4m_142179a80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {

class Date
{
public:
    enum TimeEntry
    {
        minute = 1
    };

    int GetLocalTZA(void) const;
    void applyTimeArgs(Value& result, unsigned int count, Value const* const args, TimeEntry entry, double offset);
    void FUN_142179a80(Value& result, unsigned int count, Value const* const args);
};

} } } } }

void Scaleform::GFx::AS3::Instances::fl::Date::FUN_142179a80(Value& result, unsigned int count, Value const* const args)
{
    int localTZA = GetLocalTZA();
    applyTimeArgs(result, count, args, minute, (double)localTZA);
}
}   // namespace f4m_142179a80

// @f4 0x142179af0
namespace f4m_142179af0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {

class Object
{
public:
    char pad[0x40];
};

class Date : public Object
{
public:
    enum DateEntry
    {
        deYear,
        deMonth,
        deDate
    };

    void AS3setMonth(Value& result, unsigned int argc, const Value* const argv);
    int GetLocalTZA() const;
    void applyDateArgs(Value& result, unsigned int argc, const Value* const argv, DateEntry de, double tza);

    int LocalTZA;
    bool UseDST;
    double TimeValue;
};

// src: PC_PDB_2019 0x142179af0
void Date::AS3setMonth(Value& result, unsigned int argc, const Value* const argv)
{
    applyDateArgs(result, argc, argv, deMonth, GetLocalTZA());
}

} }

} } }
}   // namespace f4m_142179af0

// @f4 0x142179d20
namespace f4m_142179d20 {
extern uint64_t FUN_1420ae1d0(void);
extern void FUN_142179b60(uint64_t, uint64_t, uint64_t);

void FUN_142179d20(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = FUN_1420ae1d0();
  FUN_142179b60((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_142179d20

// @f4 0x142179d50
namespace f4m_142179d50 {
// src: PC_PDB_2019 0x142179d50 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void FUN_142179b60(void *child, void *first, void *second) throw();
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

void FUN_142179d50(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        FUN_142179b60(*self->children, first, second);
    }
}
}   // namespace f4m_142179d50

// @f4 0x142179eb0
namespace f4m_142179eb0 {
// src: PC_PDB_2019 0x142179eb0 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void FUN_142179dc0(void *child, void *first, void *second) throw();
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

void FUN_142179eb0(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        FUN_142179dc0(*self->children, first, second);
    }
}
}   // namespace f4m_142179eb0

// @f4 0x142179f20
namespace f4m_142179f20 {
// src: PC_PDB_2019 0x142179f20
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {
class Date
{
public:
    enum TimeEntry { V0, V1, V2 };
    void AS3setSeconds(Value& result, unsigned int argc, const Value* const argv);
    int GetLocalTZA() const;
    void applyTimeArgs(Value& result, unsigned int argc, const Value* const argv, TimeEntry te, double tza);
};

void Date::AS3setSeconds(Value& result, unsigned int argc, const Value* const argv)
{
    applyTimeArgs(result, argc, argv, V2, GetLocalTZA());
}
} }

} } }
}   // namespace f4m_142179f20
