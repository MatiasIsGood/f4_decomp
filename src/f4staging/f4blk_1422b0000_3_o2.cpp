// src/f4staging/f4blk_1422b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422b3cc0
namespace f4m_1422b3cc0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
struct ArrayDataDH
{
    T* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(size_t index) throw();
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, N>, Policy> >
{
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    template <class R>
    void Shift(R& result);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422b3cc0
template <class T>
template <class R>
void VectorBase<T>::Shift(R& result)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed && ValueA.Size)
    {
        result = ValueA.Data[0];
        ValueA.RemoveAt(0);
    }
}

template void VectorBase<long>::Shift<long>(long& result);

} } }
}   // namespace f4m_1422b3cc0

// @f4 0x1422b3d40
namespace f4m_1422b3d40 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
struct ArrayDataDH
{
    T* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(size_t index) throw();
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, N>, Policy> >
{
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    template <class R>
    void Shift(R& result);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422b3cc0
template <class T>
template <class R>
void VectorBase<T>::Shift(R& result)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed && ValueA.Size)
    {
        result = ValueA.Data[0];
        ValueA.RemoveAt(0);
    }
}

// src: PC_PDB_2019 0x1422b3d40
template void VectorBase<unsigned long>::Shift<unsigned long>(unsigned long& result);

} } }
}   // namespace f4m_1422b3d40

// @f4 0x1422b3dc0
namespace f4m_1422b3dc0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
struct ArrayDataDH
{
    T* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(size_t index) throw();
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, N>, Policy> >
{
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    template <class R>
    void Shift(R& result);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422b3cc0
template <class T>
template <class R>
void VectorBase<T>::Shift(R& result)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed && ValueA.Size)
    {
        result = ValueA.Data[0];
        ValueA.RemoveAt(0);
    }
}

// src: PC_PDB_2019 0x1422b3dc0
template void VectorBase<double>::Shift<double>(double& result);

} } }
}   // namespace f4m_1422b3dc0

// @f4 0x1422b3e40
namespace f4m_1422b3e40 {
struct Object_1422b21b0;
struct RefCounted_1422b9bd0;
struct Variant_1422b21b0;

struct Counted_1422b3e40 {
    uint64_t unk00;                       
    uint8_t* data;                        
    uint64_t unk10;                       
    uint32_t refCount;                    
};

struct Object_1422b3e40 {
    uint64_t unk00;                       
    uint8_t flag;                         
    uint8_t unk09[7];                     
    void* unk10;                          
    Counted_1422b3e40** countedPtr;       
    uint64_t unk20;                       
};

struct Local_1422b3e40 {
    uint64_t unk00;                       
    Counted_1422b3e40* counted;           
};
Object_1422b21b0* FUN_14205fb80(Variant_1422b21b0*,uint32_t,uint8_t*);
void FUN_1420d87c0(uint8_t*,Object_1422b21b0*);
void FUN_1421aca00(RefCounted_1422b9bd0*);
void FUN_1422ccc20(Counted_1422b3e40*** owner, uint32_t value);

void FUN_1422b3e40(Object_1422b3e40* object, Counted_1422b3e40** holder)
{
    if (object->flag) {
        void* obj = object->unk10;
        Local_1422b3e40 local;
        void* result = FUN_14205fb80((Variant_1422b21b0*)&local, 0x466, (uint8_t*)obj);
        FUN_1420d87c0((uint8_t*)obj, (Object_1422b21b0*)result);
        Counted_1422b3e40* counted = local.counted;
        if (--counted->refCount == 0)
            FUN_1421aca00((RefCounted_1422b9bd0*)counted);
    }

    if (!object->flag && object->unk20 != 0) {
        Counted_1422b3e40* replacement = *object->countedPtr;
        if (replacement == 0)
            replacement = reinterpret_cast<Counted_1422b3e40*>((*holder)->data + 0x68);
        ++replacement->refCount;
        Counted_1422b3e40* previous = *holder;
        if (--previous->refCount == 0)
            FUN_1421aca00((RefCounted_1422b9bd0*)previous);
        *holder = replacement;
        FUN_1422ccc20(&object->countedPtr, 0);
    }
}
}   // namespace f4m_1422b3e40

// @f4 0x1422b3f60
namespace f4m_1422b3f60 {
extern void* DAT_142ee5dd0[];
extern void* DAT_142ee5648[];

namespace Scaleform {
namespace GFx { struct ASStringNode; }
template <class T> class Ptr { public: T* pObject; };
namespace GFx {
namespace AS3 {

class Value;
class VM;

class CheckResult {
public:
    bool Result;
    bool operator!() const throw() { return !Result; }
};

class Traits {
public:
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    char pad[0x80 - 1];
    struct ClassInfo {
        char pad[0x30];
        void* pOwner;
    }* pClass;
};
}

namespace Instances { namespace fl {
class Object {
public:
    char pad[0x40];
protected:
    explicit Object(InstanceTraits::Traits& t) throw();
public:
};
} }

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    void* Bonus;
    void* pValue;
    void* pad2;
    CheckResult Convert2Int32(long& result) const throw();
};

class ArrayBase {
public:
    void* vfptr;
    unsigned char Fixed;
    void* pClass;
};

template <class T>
class VectorBase : public ArrayBase {
public:
    template <class Obj>
    void Slice(Value& result, unsigned int argc, const Value* const argv, Obj& currObj) throw();

    T* pData;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* pOwner;
};

namespace Instances { namespace fl_vec {
class Vector_String : public fl::Object {
public:
    __forceinline Vector_String(InstanceTraits::Traits& t) throw() : fl::Object(t)
    {
        *(void**)this = DAT_142ee5dd0;
        InstanceTraits::Traits::ClassInfo* info = t.pClass;
        void* owner = info->pOwner;
        V.Fixed = 0;
        V.pClass = info;
        V.vfptr = DAT_142ee5648;
        V.pData = 0;
        V.Size = 0;
        V.Capacity = 0;
        (&V.pOwner)[0] = owner;
    }
    void PushBack(GFx::ASStringNode* v) throw();
    VectorBase<Ptr<GFx::ASStringNode> > V;
};
} }

} } }

using namespace Scaleform::GFx::AS3;

// Value::Pick bound by address; its member spelling is not resolvable by the checker.
void FUN_1420be0d0(Value* self, Instances::fl::Object* obj) throw();

template <> template <>
// src: PC_PDB_2019 0x1422b3f60
void VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Slice<Instances::fl_vec::Vector_String>(Value& result, unsigned int argc, const Value* const argv,
                                                                Instances::fl_vec::Vector_String& currObj) throw()
{
    InstanceTraits::Traits* traits = *(InstanceTraits::Traits**)((char*)&currObj + 0x28);
    Instances::fl_vec::Vector_String* vec;
    void* mem = traits->Alloc();
    if (mem)
        vec = new (mem) Instances::fl_vec::Vector_String(*traits);
    else
        vec = 0;
    FUN_1420be0d0(&result, vec);

    long startIndex = 0;
    long endIndex = 0xffffff;
    if (argc > 0) {
        if (!argv[0].Convert2Int32(startIndex))
            return;
    }
    if (argc > 1) {
        if (!argv[1].Convert2Int32(endIndex))
            return;
    }

    if (startIndex < 0)
        startIndex += (long)Size;
    startIndex = startIndex < 0 ? 0 : startIndex;
    if (endIndex < 0)
        endIndex += (long)Size;
    unsigned __int64 length = Size;
    if ((long)length < endIndex)
        endIndex = (long)length;

    for (long i = startIndex; i < endIndex; ++i)
        vec->PushBack(pData[i].pObject);
}
}   // namespace f4m_1422b3f60
