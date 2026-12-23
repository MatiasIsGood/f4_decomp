// src/f4staging/f4blk_1422b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422be2a0
namespace f4m_1422be2a0 {
// src: PC_PDB_2019 0x1422be2a0
// Scaleform AS3 Vector.<String>.toLocaleString: joins the elements with the VM's built-in "," string and stores the
// result in the caller's string.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class ASStringManager
{
public:
    const ASString& GetBuiltin(int index) const { return Builtins[index]; }

    ASString Builtins[15];
};

class VM
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    ASStringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const;
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    void AS3toLocaleString(ASString& result);

    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;
    uint8_t unk30[0x40 - 0x30];
    ArrayBase V;
};

void Vector_String::AS3toLocaleString(ASString& result)
{
    result = V.ToString(GetVM().GetStringManager().GetBuiltin(14));
}
}
}
}
}
}
}   // namespace f4m_1422be2a0

// @f4 0x1422be300
namespace f4m_1422be300 {
// src: PC_PDB_2019 0x1422be300
// Scaleform AS3 Vector.<double>.toLocaleString: joins the elements with the VM's built-in "," string and stores the
// result in the caller's string.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class ASStringManager
{
public:
    const ASString& GetBuiltin(int index) const { return Builtins[index]; }

    ASString Builtins[15];
};

class VM
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    ASStringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const;
};

namespace Instances
{
namespace fl_vec
{
class Vector_double
{
public:
    void AS3toLocaleString(ASString& result);

    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;
    uint8_t unk30[0x40 - 0x30];
    ArrayBase V;
};

void Vector_double::AS3toLocaleString(ASString& result)
{
    result = V.ToString(GetVM().GetStringManager().GetBuiltin(14));
}
}
}
}
}
}
}   // namespace f4m_1422be300

// @f4 0x1422be360
namespace f4m_1422be360 {
// src: PC_PDB_2019 0x1422be360
// Scaleform AS3 Vector.<int>.toLocaleString: joins the elements with the VM's built-in "," string and stores the
// result in the caller's string.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class ASStringManager
{
public:
    const ASString& GetBuiltin(int index) const { return Builtins[index]; }

    ASString Builtins[15];
};

class VM
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    ASStringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const;
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3toLocaleString(ASString& result);

    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;
    uint8_t unk30[0x40 - 0x30];
    ArrayBase V;
};

void Vector_int::AS3toLocaleString(ASString& result)
{
    result = V.ToString(GetVM().GetStringManager().GetBuiltin(14));
}
}
}
}
}
}
}   // namespace f4m_1422be360

// @f4 0x1422be420
namespace f4m_1422be420 {
// src: PC_PDB_2019 0x1422be420
// Scaleform AS3 Vector.<uint>.toLocaleString: joins the elements with the VM's built-in "," string and stores the
// result in the caller's string.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class ASStringManager
{
public:
    const ASString& GetBuiltin(int index) const { return Builtins[index]; }

    ASString Builtins[15];
};

class VM
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    ASStringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const;
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3toLocaleString(ASString& result);

    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;
    uint8_t unk30[0x40 - 0x30];
    ArrayBase V;
};

void Vector_uint::AS3toLocaleString(ASString& result)
{
    result = V.ToString(GetVM().GetStringManager().GetBuiltin(14));
}
}
}
}
}
}
}   // namespace f4m_1422be420

// @f4 0x1422be4e0
namespace f4m_1422be4e0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void ReleaseNode();

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }

    void AssignNode(ASStringNode* pnode) {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASString& operator=(const ASString& src) {
        AssignNode(src.pNode);
        return *this;
    }
};

namespace AS3 {

class StringManager {
public:
    uint8_t pad00[0x70];
    ASString BuiltinComma;
};

class VM {
public:
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;
};

class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};

class ArrayBase {
public:
    ASString ToString(const ASString& sep) const;
};

template <typename T>
class VectorBase : public ArrayBase {
public:
    uint8_t pad00[0x38];
};

namespace Instances {

namespace fl {

class Object {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x10];
};

} // namespace fl

namespace fl_vec {

class Vector_double : public fl::Object {
public:
    VectorBase<double> V;

    void AS3toString(ASString& result);
};

// src: PC_PDB_2019 0x1422be4e0
void Vector_double::AS3toString(ASString& result) {
    result = V.ToString(pTraits->pVM->StringManagerRef->BuiltinComma);
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422be4e0

// @f4 0x1422be5a0
namespace f4m_1422be5a0 {
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int RefCount;   // 18
};
class ASString {
public:
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* pnode) {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
    ASString& operator=(const ASString& src) { AssignNode(src.pNode); return *this; }
    ASStringNode* pNode;
};
namespace AS3 {
enum BuiltinType { AS3Builtin_comma = 14 };
class StringManager {
public:
    const ASString& GetBuiltin(BuiltinType btype) const { return Builtins[btype]; }
    ASString Builtins[15];   // 00
};
class VM {
public:
    StringManager& GetStringManager() const { return *StringManagerRef; }
    uint64_t unk00;
    uint64_t unk08;
    StringManager* StringManagerRef;   // 10
};
class Traits {
public:
    VM& GetVM() const { return *pVM; }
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
    VM* pVM;   // 80
};
class ArrayBase {
public:
    ASString ToString(const ASString& sep) const;
};
class Object {
public:
    virtual ~Object();
    VM& GetVM() const { return GetTraits().GetVM(); }
    Traits& GetTraits() const { return *pTraits; }
    StringManager& GetStringManager() const { return GetVM().GetStringManager(); }
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;   // 28
    uint64_t unk30;
    uint64_t unk38;
};
namespace Instances { namespace fl_vec {
class Vector_object : public Object {
public:
    void AS3toString(ASString& result);
    ArrayBase V;   // 40
};
}}
}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3::Instances::fl_vec;

// src: PC_PDB_2019 0x1422be5a0
void Vector_object::AS3toString(ASString& result) {
    result = V.ToString(GetStringManager().GetBuiltin(AS3::AS3Builtin_comma));
}
}   // namespace f4m_1422be5a0

// @f4 0x1422bea80
namespace f4m_1422bea80 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append_1422bea80(const ArrayDH<long>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<long>::Append_1422bea80(const ArrayDH<long>& other) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < other.Data.Size; ++i) {
        V.PushBack(other.Data.Data[i]);
    }
}
}   // namespace f4m_1422bea80

// @f4 0x1422beb70
namespace f4m_1422beb70 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append_1422beb70(const VectorBase<unsigned long>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<unsigned long>::Append_1422beb70(const VectorBase<unsigned long>& other) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < static_cast<uint32_t>(other.V.Size); ++i) {
        V.PushBack(other.V.Data[i]);
    }
}
}   // namespace f4m_1422beb70

// @f4 0x1422bec70
namespace f4m_1422bec70 {
// src: PC_PDB_2019 0x1422bec70
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Append
namespace Scaleform {

struct ArrayDefaultPolicy {
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SI>
struct AllocatorDH {
    static void Construct(T* p, const T& v) { if (p) *p = v; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;                 // +0x00
    uint64_t Size;           // +0x08
    SizePolicy Policy;       // +0x10

    uint64_t GetCapacity() const { return Policy.GetCapacity(); }

    void Reserve(const void* heap, uint64_t newCapacity);

    void ResizeNoConstruct(const void* heap, uint64_t newSize) {
        const uint64_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (GetCapacity() >> 1))
                Reserve(heap, newSize);
        } else if (newSize > GetCapacity()) {
            Reserve(heap, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, int SI, class P>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, SI>, P> {
    const void* pHeap;       // +0x18

    uint64_t GetSize() const { return this->Size; }
    const T& operator[](uint64_t i) const { return this->Data[i]; }

    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        AllocatorDH<T, SI>::Construct(this->Data + this->Size - 1, val);
    }
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();
    uint8_t pad[0x18];
    uint32_t refCount;       // +0x18
};

struct ASString {
    ASStringNode* node;      // +0x00
    ~ASString() {
        ASStringNode* n = node;
        if (--n->refCount == 0)
            n->ReleaseNode();
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID { SecurityError = 0x466 };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        uint64_t reserved;   // +0x00
        ASString message;    // +0x08
    };

    void ThrowSecurityError(const Error& e);

    uint64_t reserved0;      // +0x00
    uint8_t sealed;          // +0x08
    uint8_t pad[7];
    VM* self;                // +0x10
};

template <class T>
class VectorBase : public VM {
public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // +0x18
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

typedef Scaleform::ArrayDH<unsigned long, 2, Scaleform::ArrayDefaultPolicy> ArrT;
typedef Scaleform::GFx::AS3::VectorBase<unsigned long> VecT;

void FUN_1422bec70(VecT* self, const ArrT& arr) {
    if (self->sealed) {
        Scaleform::GFx::AS3::VM* vm = self->self;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::SecurityError, *vm));
    }
    if (self->sealed)
        return;
    uint64_t i = 0;
    while (i < arr.GetSize()) {
        self->ValueA.PushBack(arr[i]);
        ++i;
    }
}
}   // namespace f4m_1422bec70

// @f4 0x1422bed60
namespace f4m_1422bed60 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append_1422bed60(const VectorBase<double>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<double>::Append_1422bed60(const VectorBase<double>& other) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < static_cast<uint32_t>(other.V.Size); ++i) {
        V.PushBack(other.V.Data[i]);
    }
}
}   // namespace f4m_1422bed60

// @f4 0x1422bee50
namespace f4m_1422bee50 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append_1422bee50(const ArrayDH<double>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<double>::Append_1422bee50(const ArrayDH<double>& other) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < other.Data.Size; ++i) {
        V.PushBack(other.Data.Data[i]);
    }
}
}   // namespace f4m_1422bee50
