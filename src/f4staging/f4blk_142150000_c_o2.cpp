// src/f4staging/f4blk_142150000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14215c070
namespace f4m_14215c070 {
struct RefCounted_14215a930;

struct RefCounted_14215c070
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Handle_14215c070
{
    uint64_t unk00;
    RefCounted_14215c070* ptr;  
};

struct Object_14215c070
{
    uint32_t flags;             
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

void* FUN_14205fb80(Handle_14215c070* out, int tag, void* context);
void FUN_1420d8800(void* target, void* value);
void FUN_1421aca00(RefCounted_14215a930*);
void FUN_1420810c0(void* target, void* value);

void FUN_14215c070(void* target, void* arg2, Object_14215c070* entry, void* arg4)
{
    if ((entry->flags & 0x1F) != 0x0B)
    {
        Handle_14215c070 handle;
        void* value = FUN_14205fb80(&handle, 0x3EC, arg2);
        FUN_1420d8800(arg2, value);

        RefCounted_14215c070* ref = handle.ptr;
        if (--ref->refCount == 0)
            FUN_1421aca00((RefCounted_14215a930*)ref);
        return;
    }

    void* payload = (uint8_t*)entry->unk10 + 0x38;
    FUN_1420810c0(arg4, payload);
}
}   // namespace f4m_14215c070

// @f4 0x14215c0d0
namespace f4m_14215c0d0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

class ASString
{
public:
    ~ASString() throw() { ASStringNode* node = pNode; if (--node->RefCount == 0) node->ReleaseNode(); }
    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;
class Value;

class VM
{
public:
    enum ErrorID { eConvertToNamespaceError = 0x3ec };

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

struct NamespaceObj
{
    char pad[0x38];
    ASString Uri;                   // 0x38
};

class Value
{
public:
    enum { kNamespace = 11 };
    void Assign(const ASString& s) throw();
    unsigned long Flags;            // 0
    unsigned long Bonus[2];         // 8
    NamespaceObj* pObject;          // 0x10
    long long pad[1];
};

namespace InstanceTraits {
namespace fl {

class Namespace
{
public:
    static void AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x14215c0d0
void Namespace::AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    if ((_this.Flags & 0x1f) != Value::kNamespace) {
        vm.ThrowUninitializedError(VM::Error(VM::eConvertToNamespaceError, vm));
        return;
    }
    result.Assign(_this.pObject->Uri);
}

}
}
}
}
}
}   // namespace f4m_14215c0d0

// @f4 0x14215c130
namespace f4m_14215c130 {
extern "C" int32_t DAT_14657daa8;
extern "C" void (*DAT_14657daa0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14215c130(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657daa0(DAT_14657daa8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14215c130

// @f4 0x14215c150
namespace f4m_14215c150 {
void FUN_14215c160();

void FUN_14215c150(void)
{
    FUN_14215c160();
    return;
}
}   // namespace f4m_14215c150

// @f4 0x14215c230
namespace f4m_14215c230 {
// src: PC_PDB_2019 0x14215c230

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    char pad00[0x18];
    unsigned int RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

enum BuiltinType {
    Builtin_empty = 0,
    Builtin_undefined = 1,
    Builtin_null = 2,
    Builtin_void = 3,
    Builtin_true = 4,
    Builtin_false = 5
};

class StringManager {
public:
    ASString Builtins[65];

    const ASString& GetBuiltin(BuiltinType b) const {
        return Builtins[b];
    }
};

class VM {
public:
    enum ErrorID {
        eInvokeOnIncompatibleObjectError = 0x3ec
    };

    class Error {
    public:
        ErrorID ID;
        ASString Message;

        Error(ErrorID id, VM& vm) throw();
    };

    void* vtable;
    char pad08[8];
    StringManager& StringManagerRef;

    StringManager& GetStringManager() const {
        return StringManagerRef;
    }

    void ThrowUninitializedError(const Error& err) throw();
};

struct ThunkInfo;

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1
    };
    enum {
        kindMask = 0x1f
    };

    uint32_t Flags;
    uint32_t pad04;
    uint64_t Bonus;
    union {
        bool VBool;
        void* VObj;
        uint64_t dummy[2];
    } value;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & kindMask);
    }
    bool AsBool() const {
        return value.VBool;
    }

    void Assign(const ASString& v);
};

namespace InstanceTraits {
namespace fl {

class Boolean {
public:
    static void AS3toString(
        ThunkInfo const& ti,
        VM& vm,
        Value const& _this,
        Value& result,
        unsigned int argc,
        Value const* argv);
};

void Boolean::AS3toString(
    ThunkInfo const& ti,
    VM& vm,
    Value const& _this,
    Value& result,
    unsigned int argc,
    Value const* argv)
{
    if (_this.GetKind() != Value::kBoolean) {
        vm.ThrowUninitializedError(VM::Error((VM::ErrorID)0x3ec, vm));
        return;
    }

    result.Assign(vm.GetStringManager().GetBuiltin(_this.AsBool() ? Builtin_true : Builtin_false));
}

} // namespace fl
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215c230

// @f4 0x14215c550
namespace f4m_14215c550 {
struct Class_14215c550;
struct VM_14215c550;

struct StringNode_14215c550 {
    uint64_t unk00;       
    uint64_t unk08;       
    uint64_t unk10;       
    uint32_t refCount;    
    uint32_t unk1c;       
};

union ValueData_14215c550 {
    uint8_t boolean;      
    void* object;         
    uint64_t words[2];    
};

struct Value_14215c550 {
    uint32_t flags;                  
    uint32_t unk04;                  
    uint64_t unk08;                  
    ValueData_14215c550 data;        
};

struct Error_14215c550 {
    uint64_t unk00;                  
    StringNode_14215c550* node;      
};

struct Handle_14215c070;
struct RefCounted_14215a930;
struct TaskState_14215f990;

extern "C" {
Class_14215c550* FUN_1420a31d0(VM_14215c550* vm);
void* FUN_1420aab10(Class_14215c550* cls);
void FUN_1420c6b30(TaskState_14215f990*, void*);
void FUN_1420c6890(TaskState_14215f990*, void*);
}

void* FUN_14205fb80(Handle_14215c070*, int, void*);
void FUN_1420d8800(void*, void*);
void FUN_1421aca00(RefCounted_14215a930*);
void FUN_142080fd0(void*, void*);

// src: PC_PDB_2019 0x14215c550
extern "C" void FUN_14215c550(void* traits, VM_14215c550* vm, Value_14215c550* thisValue, Value_14215c550* result, uint32_t argc, void* argv)
{
    uint32_t kind = thisValue->flags & 0x1f;
    if (kind >= 12u && kind <= 15u)
    {
        void* object = thisValue->data.object;
        Class_14215c550* cls = FUN_1420a31d0(vm);
        void* prototype = FUN_1420aab10(cls);
        if (object == prototype)
        {
            uint32_t oldFlags = result->flags;
            int32_t lowKind = (int32_t)(oldFlags & 0x1f);
            if (lowKind > 9)
            {
                uint8_t weakBit = (uint8_t)(oldFlags >> 9) & 1;
                if (weakBit != 0)
                    ((void(*)(Value_14215c550*))FUN_1420c6b30)(result);
                else
                    ((void(*)(Value_14215c550*))FUN_1420c6890)(result);
            }
            result->flags &= ~0x1fu;
            result->flags |= 1u;
            ValueData_14215c550 temp;
            temp.boolean = 0;
            result->data = temp;
            return;
        }
    }

    if ((thisValue->flags & 0x1f) != 1)
    {
        Error_14215c550 error;
        void* err = FUN_14205fb80((Handle_14215c070*)&error, 0x3ec, vm);
        FUN_1420d8800(vm, err);
        StringNode_14215c550* node = error.node;
        if (--node->refCount == 0)
            FUN_1421aca00((RefCounted_14215a930*)node);
    }
    else
    {
        FUN_142080fd0(result, thisValue);
    }
}
}   // namespace f4m_14215c550

// @f4 0x14215c960
namespace f4m_14215c960 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_142081560(Object*, void*);

void* FUN_14215c960(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    FUN_142081560(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_14215c960

// @f4 0x14215c9b0
namespace f4m_14215c9b0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_142081560(Object*, void*);

void* FUN_14215c9b0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    FUN_142081560(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_14215c9b0

// @f4 0x14215c9e0
namespace f4m_14215c9e0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void FUN_1420be410(Object*);

void* FUN_14215c9e0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    FUN_1420be410(apArg1);
    return apArg1;
}
}   // namespace f4m_14215c9e0

// @f4 0x14215ca20
namespace f4m_14215ca20 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_142081560(Object*, void*);

void* FUN_14215ca20(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    FUN_142081560(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_14215ca20

// @f4 0x14215ca50
namespace f4m_14215ca50 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_142081560(Object*, void*);

void* FUN_14215ca50(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    FUN_142081560(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_14215ca50

// @f4 0x14215ca80
namespace f4m_14215ca80 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void FUN_1420be410(Object*);

void* FUN_14215ca80(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    FUN_1420be410(apArg1);
    return apArg1;
}
}   // namespace f4m_14215ca80

// @f4 0x14215cac0
namespace f4m_14215cac0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1420812d0(void*, void*);

void* FUN_14215cac0(void* apArg1, Object* apArg2)
{
    FUN_1420812d0(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_14215cac0

// @f4 0x14215cae0
namespace f4m_14215cae0 {
void FUN_1420be0d0(void*);

void* FUN_14215cae0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14215cae0

// @f4 0x14215cb00
namespace f4m_14215cb00 {
void FUN_1420be0d0(void*);

void* FUN_14215cb00(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14215cb00

// @f4 0x14215cb20
namespace f4m_14215cb20 {
void FUN_1420be0d0(void*);

void* FUN_14215cb20(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14215cb20

// @f4 0x14215cb40
namespace f4m_14215cb40 {
void FUN_1420be0d0(void*);

void* FUN_14215cb40(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14215cb40

// @f4 0x14215cb60
namespace f4m_14215cb60 {
void FUN_1420be0d0(void*);

void* FUN_14215cb60(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14215cb60

// @f4 0x14215cb80
namespace f4m_14215cb80 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* pV;                                  // +0x00
};

namespace GFx
{
namespace AS3
{
namespace Instances
{
class FunctionBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
};
}

class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        char m_bytes[16];
    };

    template <class T>
    Value& operator=(Scaleform::Pickable<T> v);

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x14215cb80
template <class T>
Scaleform::GFx::AS3::Value& Scaleform::GFx::AS3::Value::operator=(Scaleform::Pickable<T> v)
{
    T* pValue = v.pV;
    if ((Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
    Flags &= 0xffffffee;
    Flags |= 0xe;
    VU temp;
    temp.pObject = pValue;
    value = temp;
    return *this;
}

template Scaleform::GFx::AS3::Value& Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::FunctionBase>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::FunctionBase>);
}   // namespace f4m_14215cb80

// @f4 0x14215cbe0
namespace f4m_14215cbe0 {
namespace Scaleform {
template <class T> struct Pickable { T* pV; };
namespace GFx {
namespace AS3 {
namespace Instances { namespace fl { class Namespace; } }

class Value
{
public:
    struct VU { void* p; void* q; VU() {} template <class T> VU(T* v) { p = v; } };
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;

    bool IsWeakRef() const throw() { return (Flags >> 9) & 1; }
    void FUN_1420c6890() throw();
    template <class T> Value& operator=(Pickable<T> v);
private:
    void ReleaseWeakRef() throw();
};

// src: PC_PDB_2019 0x14215cbe0
template <>
Value& Value::operator=<Instances::fl::Namespace>(Pickable<Instances::fl::Namespace> v)
{
    Instances::fl::Namespace* pNew = v.pV;
    if ((int)(Flags & 0x1f) > 9)
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    Flags = (Flags & ~0x14u) | 0xb;
    value = VU(pNew);
    return *this;
}
}
}
}
}   // namespace f4m_14215cbe0

// @f4 0x14215cc40
namespace f4m_14215cc40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1420812d0(void*, void*);

void* FUN_14215cc40(void* apArg1, Object* apArg2)
{
    FUN_1420812d0(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_14215cc40

// @f4 0x14215cc60
namespace f4m_14215cc60 {
void FUN_1420be0d0(void*);

void* FUN_14215cc60(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14215cc60

// @f4 0x14215cc80
namespace f4m_14215cc80 {
void FUN_1420be0d0(void*);

void* FUN_14215cc80(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14215cc80

// @f4 0x14215cca0
namespace f4m_14215cca0 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* pV;                                  // +0x00
};

namespace GFx
{
namespace AS3
{
namespace Instances
{
class FunctionBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
};

class ThunkFunction : public FunctionBase
{
};
}

class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        char m_bytes[16];
    };

    template <class T>
    Value& operator=(Scaleform::Pickable<T> v);

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x14215cca0
template <class T>
Scaleform::GFx::AS3::Value& Scaleform::GFx::AS3::Value::operator=(Scaleform::Pickable<T> v)
{
    T* pValue = v.pV;
    if ((Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
    Flags &= 0xffffffef;
    Flags |= 0xf;
    VU temp;
    temp.pObject = pValue;
    value = temp;
    return *this;
}

template Scaleform::GFx::AS3::Value& Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::ThunkFunction>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::ThunkFunction>);
}   // namespace f4m_14215cca0

// @f4 0x14215cd00
namespace f4m_14215cd00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1420812d0(void*, void*);

void* FUN_14215cd00(void* apArg1, Object* apArg2)
{
    FUN_1420812d0(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_14215cd00

// @f4 0x14215cd20
namespace f4m_14215cd20 {
void FUN_1420be0d0(void*);

void* FUN_14215cd20(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14215cd20

// @f4 0x14215cd40
namespace f4m_14215cd40 {
void FUN_1420be0d0(void*);

void* FUN_14215cd40(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14215cd40

// @f4 0x14215cee0
namespace f4m_14215cee0 {
// The hash value is derived from the namespace kind and a masked code word.
struct NSCode {
    unsigned char pad[0x1C];
    unsigned int code;
};

struct NSKey {
    unsigned char pad0[0x28];
    signed __int64 Kind : 4;
    unsigned __int64 IsInterface : 1;
    unsigned char pad1[0x38 - 0x30];
    NSCode* pCode;
};

extern "C" void FUN_1421615d0(void* thisPtr, void* pmemAddr, NSKey* const& key, unsigned __int64 hash);

void FUN_14215cee0(void* thisPtr, void* pmemAddr, NSKey* const& key)
{
    NSKey* p = key;
    unsigned __int64 kindPart = (unsigned __int64)(unsigned int)p->Kind;
    unsigned __int64 codePart = (unsigned __int64)((p->pCode->code & 0xFFFFFFu) << 2);
    FUN_1421615d0(thisPtr, pmemAddr, key, kindPart ^ codePart);
}
}   // namespace f4m_14215cee0

// @f4 0x14215cf10
namespace f4m_14215cf10 {
extern uint64_t FUN_142124600(uint64_t, uint64_t, uint64_t);
extern void FUN_142161760(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_14215cf10(uint64_t argument1,uint64_t argument2,int64_t *argument3)
{
  uint64_t value1;
  int64_t value2;

  value2 = -1;
  do {
    value2 = value2 + 1;
  } while (*(char *)(*argument3 + value2) != '\0');
  value1 = FUN_142124600((uint64_t)(*argument3), (uint64_t)(value2), (uint64_t)(0x1505));
  FUN_142161760((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_14215cf10

// @f4 0x14215cfa0
namespace f4m_14215cfa0 {
namespace Scaleform {

struct String
{
    static uint64_t BernsteinHashFunction(const void* data, uint64_t size, uint64_t seed);
};

namespace GFx { namespace AS3 {

struct ClassInfo;

namespace Instances { namespace fl {

struct ConstStringKey
{
    const char* pStr;
};

class ConstStringHashFn
{
public:
    uint64_t operator()(const ConstStringKey& key) const
    {
        const char* s = key.pStr;
        return String::BernsteinHashFunction(s, strlen(s), 5381);
    }
};

}}}}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };
};

template <class T, int Id>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetCachedNodeEntry {};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet;

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void* pTable;

private:
    friend class HashSet<C, HashF, AltHashF, Allocator, Entry>;
    template <class K>
    void add(void* pheapAddr, const K& key, uint64_t hashValue);
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    template <class K>
    void Add(const K& key);
};

typedef HashNode<GFx::AS3::Instances::fl::ConstStringKey, const GFx::AS3::ClassInfo*, GFx::AS3::Instances::fl::ConstStringHashFn> ClassNode;
typedef HashSet<ClassNode, ClassNode::NodeHashF, ClassNode::NodeAltHashF,
    AllocatorGH<GFx::AS3::Instances::fl::ConstStringKey, 328>, HashsetCachedNodeEntry<ClassNode, ClassNode::NodeHashF> > ClassHashSet;

// src: PC_PDB_2019 0x14215cfa0
template <>
template <>
void ClassHashSet::Add<ClassNode::NodeRef>(const ClassNode::NodeRef& key)
{
    this->add(this, key, GFx::AS3::Instances::fl::ConstStringHashFn()(*key.pFirst));
}

}
}   // namespace f4m_14215cfa0

// @f4 0x14215cff0
namespace f4m_14215cff0 {
extern uint64_t FUN_142124600(uint64_t, uint64_t, uint64_t);
extern void FUN_142161a10(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_14215cff0(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;
  int64_t value2;

  value2 = -1;
  do {
    value2 = value2 + 1;
  } while (*(char *)(*(int64_t *)*argument3 + value2) != '\0');
  value1 = FUN_142124600((uint64_t)(*(int64_t *)*argument3), (uint64_t)(value2), (uint64_t)(0x1505));
  FUN_142161a10((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_14215cff0
