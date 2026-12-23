// src/f4staging/f4blk_142170000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421760c0
namespace f4m_1421760c0 {
struct RefCounted_1421768b0;

struct RefCounted_1421760c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Owner_1421760c0 {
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

struct Result_1421760c0 {
    uint64_t unk00;
    RefCounted_1421760c0* unk08;
};

void* FUN_14205fb80(void* out, uint32_t id, void* arg);
void FUN_1420d8800(void* arg, void* value);
void FUN_1421aca00(RefCounted_1421768b0*);
void FUN_142175c30(void* arg);

Result_1421760c0* FUN_1421760c0(Owner_1421760c0* owner, Result_1421760c0* result)
{
    result->unk00 = 0;

    if (owner->unk60 != 1) {
        void* arg = *(void**)((uint8_t*)owner->unk28 + 0x80);
        uint8_t buffer[0x10];
        void* ret = FUN_14205fb80(buffer, 0x43e, arg);
        FUN_1420d8800(arg, ret);
        RefCounted_1421760c0* ref = *(RefCounted_1421760c0**)(buffer + 8);
        if (--ref->refCount == 0)
            FUN_1421aca00((RefCounted_1421768b0*)ref);
    } else {
        FUN_142175c30(*owner->unk58);
    }

    return result;
}
}   // namespace f4m_1421760c0

// @f4 0x142176140
namespace f4m_142176140 {
// src: PC_PDB_2019 0x142176140 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void FUN_142175c30(void *child, void *first, void *second) throw();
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

void FUN_142176140(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        FUN_142175c30(*self->children, first, second);
    }
}
}   // namespace f4m_142176140

// @f4 0x142176290
namespace f4m_142176290 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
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
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class XMLBase
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
};

namespace Instances
{
namespace fl
{
class XML : public XMLBase
{
public:
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);

    void AS3insertChildAfter(Value& result, const Value& child1, const Value& child2);
};
}
}
}
}
}

extern "C" void FUN_1420812d0(void* apValue, void* apObject);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142176290
void Scaleform::GFx::AS3::Instances::fl::XML::AS3insertChildAfter(
    Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::AS3::Value& child1,
    const Scaleform::GFx::AS3::Value& child2)
{
    if (InsertChildAfter(child1, child2).Result)
    {
        FUN_1420812d0(&result, this);
        return;
    }
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }
    result.Flags &= 0xffffffe0;
}
}   // namespace f4m_142176290

// @f4 0x142176380
namespace f4m_142176380 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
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
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class XMLBase
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
};

namespace Instances
{
namespace fl
{
class XML : public XMLBase
{
public:
    virtual void Unused40();
    virtual CheckResult InsertChildBefore(const Value& child1, const Value& child2);

    void AS3insertChildBefore(Value& result, const Value& child1, const Value& child2);
};
}
}
}
}
}

extern "C" void FUN_1420812d0(void* apValue, void* apObject);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142176380
void Scaleform::GFx::AS3::Instances::fl::XML::AS3insertChildBefore(
    Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::AS3::Value& child1,
    const Scaleform::GFx::AS3::Value& child2)
{
    if (InsertChildBefore(child1, child2).Result)
    {
        FUN_1420812d0(&result, this);
        return;
    }
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }
    result.Flags &= 0xffffffe0;
}
}   // namespace f4m_142176380

// @f4 0x142176400
namespace f4m_142176400 {
// src: PC_PDB_2019 0x142176400 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void FUN_142176380(void *child, void *first, void *second) throw();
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

void FUN_142176400(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        FUN_142176380(*self->children, first, second);
    }
}
}   // namespace f4m_142176400

// @f4 0x142176890
namespace f4m_142176890 {
void FUN_142176890(void*, unsigned* result)
{
    *result = 1;
}
}   // namespace f4m_142176890

// @f4 0x1421768a0
namespace f4m_1421768a0 {
// Same code as 0x1422cfb80 (matched). Original name unknown.

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class Object {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

namespace fl_vec {

template <typename T>
class VectorBase {
public:
    T* Data;
    unsigned Count;
    unsigned Capacity;
    void* unk50;
    void* unk58;
    unsigned long Length;
    unsigned long unk64;
    unsigned long unk68;
    unsigned long unk6c;
    void* unk70;
};

class Vector_uint : public Object {
public:
    VectorBase<unsigned long> V;
    void FUN_1421768a0(unsigned long& result);
};

void Vector_uint::FUN_1421768a0(unsigned long& result)
{
    result = V.Length;
}

}
}
}
}
}
}   // namespace f4m_1421768a0

// @f4 0x1421768b0
namespace f4m_1421768b0 {
struct RefCounted_1421768b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_1421768b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted_1421768b0* target;   
};

void FUN_1421aca00(RefCounted_1421768b0* object);

void FUN_1421768b0(Owner_1421768b0* owner, RefCounted_1421768b0** slot)
{
    RefCounted_1421768b0* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_1421768b0* previous = *slot;
    if (--previous->refCount == 0)
        FUN_1421aca00(previous);

    *slot = incoming;
}
}   // namespace f4m_1421768b0

// @f4 0x1421768f0
namespace f4m_1421768f0 {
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
    ASString& operator=(const ASString& src) throw()
    {
        ASStringNode* node = src.pNode;
        node->RefCount++;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) old->ReleaseNode();
        pNode = node;
        return *this;
    }
    ASStringNode* pNode;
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
    ASString LocalName;             // 0x40
};

struct XMLPtr { XML* pObject; };

class XMLList : public Object
{
public:
    void AS3localName(ASString& result);

    char pad40[0x58 - 0x40];
    XMLPtr* ListData;               // 0x58
    uint64_t ListSize;              // 0x60
};

// src: PC_PDB_2019 0x1421768f0
void XMLList::AS3localName(ASString& result)
{
    if (ListSize != 1) {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eXMLOnlyWorksWithOneItemLists, vm));
        return;
    }
    result = ListData[0].pObject->LocalName;
}

}
}
}
}
}
}   // namespace f4m_1421768f0
