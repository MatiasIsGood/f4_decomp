// src/f4staging/f4blk_1422b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422be000
namespace f4m_1422be000 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void FUN_1422b3ee0(void*);

void FUN_1422be000(Object* apArg1)
{
    FUN_1422b3ee0(&apArg1->m40);
}
}   // namespace f4m_1422be000

// @f4 0x1422be010
namespace f4m_1422be010 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void FUN_1422b3d40(void*);

void FUN_1422be010(Object* apArg1)
{
    FUN_1422b3d40(&apArg1->m40);
}
}   // namespace f4m_1422be010

// @f4 0x1422be020
namespace f4m_1422be020 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};
}
}
}

// The vector method the thunk forwards to (no name in the shared symbol map).
void FUN_1422b3f60(void* pVectorBase, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv, void* pVector);

// src: PC_PDB_2019 0x1422be020
void FUN_1422bdaa0(void* pVector, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv)
{
    FUN_1422b3f60((char*)pVector + 0x40, result, argc, argv, pVector);
}
}   // namespace f4m_1422be020

// @f4 0x1422be040
namespace f4m_1422be040 {
// src: REASONED 0x1422be040 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Slice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_double
{
public:
    void AS3slice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<double> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3slice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Slice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(result, argc, argv, *this);
}
}   // namespace f4m_1422be040

// @f4 0x1422be060
namespace f4m_1422be060 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};
}
}
}

// The vector method the thunk forwards to (no name in the shared symbol map).
void FUN_1422b4250(void* pVectorBase, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv, void* pVector);

// src: PC_PDB_2019 0x1422be060
void FUN_1422be060(void* pVector, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv)
{
    FUN_1422b4250((char*)pVector + 0x40, result, argc, argv, pVector);
}
}   // namespace f4m_1422be060

// @f4 0x1422be080
namespace f4m_1422be080 {
void FUN_1422b43d0(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void FUN_1422be080(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    FUN_1422b43d0((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422be080

// @f4 0x1422be0a0
namespace f4m_1422be0a0 {
// src: PC_PDB_2019 0x1422be0a0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Slice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3slice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3slice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Slice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, argc, argv, *this);
}
}   // namespace f4m_1422be0a0

// @f4 0x1422be0c0
namespace f4m_1422be0c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char FUN_1422ceec0(void*, void*, void*, void*);

void FUN_1422be0c0(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = FUN_1422ceec0(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be0c0

// @f4 0x1422be0f0
namespace f4m_1422be0f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char FUN_1422ceec0(void*, void*, void*, void*);

void FUN_1422be0f0(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = FUN_1422ceec0(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be0f0

// @f4 0x1422be120
namespace f4m_1422be120 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char FUN_1422ceec0(void*, void*, void*, void*);

void FUN_1422be120(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = FUN_1422ceec0(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be120

// @f4 0x1422be150
namespace f4m_1422be150 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char FUN_1422ceec0(void*, void*, void*, void*);

void FUN_1422be150(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = FUN_1422ceec0(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be150

// @f4 0x1422be180
namespace f4m_1422be180 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char FUN_1422ceec0(void*, void*, void*, void*);

void FUN_1422be180(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = FUN_1422ceec0(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be180

// @f4 0x1422be1b0
namespace f4m_1422be1b0 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
template <class T> class Ptr;
namespace GFx {

struct ASStringNode;

namespace AS3 {

class Value;
template <class T> class SPtr;

// The elements of a typed vector.
template <class T>
class VectorBase
{
public:
    template <class V>
    void Sort(SPtr<V>& result, const Value& compare, V& vector);
};

namespace Instances {
namespace fl_vec {

class Vector_String
{
public:
    void sort(SPtr<fl_vec::Vector_String>& result, const Value& compare);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    VectorBase<Ptr<ASStringNode>> elements;
};

// src: STRING "sort" (method of the ActionScript class __AS3__.vec.Vector_String)
void Vector_String::sort(SPtr<fl_vec::Vector_String>& result, const Value& compare)
{
    elements.Sort(result, compare, *this);
}

}
}
}
}
}
}   // namespace f4m_1422be1b0

// @f4 0x1422be1c0
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace f4m_1422be1c0 {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_double { public: unsigned char unknown[0x40]; VectorBase<double> elements; };
}}}}}

void FUN_1422be1c0(Scaleform::GFx::AS3::Instances::fl_vec::Vector_double* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>& result, const Scaleform::GFx::AS3::Value& compare)
{
    self->elements.Sort(result, compare, *self);
}
}   // namespace f4m_1422be1c0
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be1d0
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace f4m_1422be1d0 {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_int { public: unsigned char unknown[0x40]; VectorBase<long> elements; };
}}}}}

void FUN_1422be1d0(Scaleform::GFx::AS3::Instances::fl_vec::Vector_int* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>& result, const Scaleform::GFx::AS3::Value& compare)
{
    self->elements.Sort(result, compare, *self);
}
}   // namespace f4m_1422be1d0
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be1e0
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace f4m_1422be1e0 {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_object { public: unsigned char unknown[0x40]; VectorBase<Value> elements; };
}}}}}

void FUN_1422be1e0(Scaleform::GFx::AS3::Instances::fl_vec::Vector_object* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>& result, const Scaleform::GFx::AS3::Value& compare)
{
    self->elements.Sort(result, compare, *self);
}
}   // namespace f4m_1422be1e0
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be1f0
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace f4m_1422be1f0 {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_uint { public: unsigned char unknown[0x40]; VectorBase<unsigned long> elements; };
}}}}}

void FUN_1422be1f0(Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>& result, const Scaleform::GFx::AS3::Value& compare)
{
    self->elements.Sort(result, compare, *self);
}
}   // namespace f4m_1422be1f0
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be200
namespace f4m_1422be200 {
void FUN_1422b76d0(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void FUN_1422be200(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    FUN_1422b76d0((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422be200

// @f4 0x1422be220
namespace f4m_1422be220 {
void FUN_1422b7870(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void FUN_1422be220(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    FUN_1422b7870((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422be220

// @f4 0x1422be240
namespace f4m_1422be240 {
// src: REASONED 0x1422be240 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Splice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3splice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3splice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, argc, argv, *this);
}
}   // namespace f4m_1422be240

// @f4 0x1422be260
namespace f4m_1422be260 {
// src: PC_PDB_2019 0x1422be260
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3splice
// Forwards the AS3 splice request to the vector base member of the instance.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Value
    {
    public:
        unsigned long Flags;            // 0x00
        unsigned __int64 m_bonus[3];    // 0x08
    };

    template <typename T>
    class VectorBase
    {
    public:
        template <typename T_OBJECT>
        void Splice(Value& result, unsigned int argc, Value const* const argv, T_OBJECT& object);
    };

    namespace Instances
    {
    namespace fl_vec
    {
        class Vector_object
        {
        public:
            void AS3splice(Value& result, unsigned int argc, Value const* const argv);

        private:
            unsigned char m_inheritedState[0x40];
            VectorBase<Value> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3splice(Scaleform::GFx::AS3::Value& result, unsigned int argc, Scaleform::GFx::AS3::Value const* const argv)
{
    V.Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>(result, argc, argv, *this);
}
}   // namespace f4m_1422be260

// @f4 0x1422be280
namespace f4m_1422be280 {
// src: PC_PDB_2019 0x1422be280

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Splice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3splice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3splice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, argc, argv, *this);
}
}   // namespace f4m_1422be280

// @f4 0x1422be3c0
namespace f4m_1422be3c0 {
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class ASString
{
public:
    ASString() throw() {}
    ASString(const ASString& o) throw() : pNode(o.pNode) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASString& operator=(const ASString& o) throw()
    {
        ASStringNode* node = o.pNode;
        ++node->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }
    ASStringNode* pNode;
};

namespace AS3 {

struct StringManager
{
    char pad[0x70];
    ASString comma;     // 0x70
};

class VM
{
public:
    char pad0[0x10];
    StringManager* pStringManager;      // 0x10
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM;                            // 0x80
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const throw();
};

namespace Instances {

namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Traits* pTraits;                    // 0x28
    char pad30[0x10];
};
}

namespace fl_vec {

class Vector_object : public fl::Object
{
public:
    void AS3toLocaleString(ASString& result);
    ArrayBase V;                        // 0x40
};

// src: PC_PDB_2019 0x1422be3c0
void Vector_object::AS3toLocaleString(ASString& result)
{
    VM& vm = *pTraits->pVM;
    result = V.ToString(vm.pStringManager->comma);
}

}}}}}
}   // namespace f4m_1422be3c0

// @f4 0x1422be480
namespace f4m_1422be480 {
// src: reasoned 0x1422be480
struct ASStringNode_x { char pad[0x18]; int RefCount; void FUN_1421aca00(); };
struct ASStr_x { ASStringNode_x* pNode; };
struct Holder2 { char pad[0x10]; char* h; };
struct Vm_x { char pad[0x80]; Holder2* h; };
struct ArrayBase_x;
ASStr_x* FUN_1422cf250(const ArrayBase_x* ab, ASStr_x* ret, const ASStr_x* sep);
struct ArrayBase_x { char b; };
struct Vec_x {
    char pad[0x28]; Vm_x* vm28; char pad2[0x40 - 0x30]; ArrayBase_x V;
};
void FUN_1422be480(Vec_x* self, ASStr_x* result)
{
    ASStr_x tmp;
    ASStr_x* r = FUN_1422cf250(&self->V, &tmp, (const ASStr_x*)(self->vm28->h->h + 0x70));
    ASStringNode_x* n = r->pNode;
    n->RefCount++;
    ASStringNode_x* old = result->pNode;
    if (--old->RefCount == 0) old->FUN_1421aca00();
    result->pNode = n;
    ASStringNode_x* t = tmp.pNode;
    if (--t->RefCount == 0) t->FUN_1421aca00();
}
}   // namespace f4m_1422be480

// @f4 0x1422be540
namespace f4m_1422be540 {
// src: reasoned 0x1422be540
struct ASStringNode_x { char pad[0x18]; int RefCount; void FUN_1421aca00(); };
struct ASStr_x { ASStringNode_x* pNode; };
struct Holder2 { char pad[0x10]; char* h; };
struct Vm_x { char pad[0x80]; Holder2* h; };
struct ArrayBase_x;
ASStr_x* FUN_1422cf250(const ArrayBase_x* ab, ASStr_x* ret, const ASStr_x* sep);
struct ArrayBase_x { char b; };
struct Vec_x {
    char pad[0x28]; Vm_x* vm28; char pad2[0x40 - 0x30]; ArrayBase_x V;
};
void FUN_1422be540(Vec_x* self, ASStr_x* result)
{
    ASStr_x tmp;
    ASStr_x* r = FUN_1422cf250(&self->V, &tmp, (const ASStr_x*)(self->vm28->h->h + 0x70));
    ASStringNode_x* n = r->pNode;
    n->RefCount++;
    ASStringNode_x* old = result->pNode;
    if (--old->RefCount == 0) old->FUN_1421aca00();
    result->pNode = n;
    ASStringNode_x* t = tmp.pNode;
    if (--t->RefCount == 0) t->FUN_1421aca00();
}
}   // namespace f4m_1422be540

// @f4 0x1422be600
namespace f4m_1422be600 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
    void ReleaseNode() throw();
};

class ASString
{
public:
    ASString(const ASString& other) throw() : pNode(other.pNode) { ++pNode->refCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->refCount == 0)
            node->ReleaseNode();
    }
    ASString& operator=(const ASString& other) throw()
    {
        ASStringNode* node = other.pNode;
        ++node->refCount;
        ASStringNode* old = pNode;
        if (--old->refCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

struct StringManager { char pad[0x70]; ASString Comma; };
struct VMImpl { char pad[0x10]; StringManager* pStringManager; };
struct VMHolder { char pad[0x80]; VMImpl* pVM; };

namespace AS3 {

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const throw();
};

template <class T>
class VectorBase : public ArrayBase { };

namespace Instances {

class Object
{
public:
    char pad[0x28];
    VMHolder* pTraits;                  // 0x28
    char pad30[0x10];
};

namespace fl_vec {

class Vector_uint : public Object
{
public:
    VectorBase<unsigned long> V;        // 0x40
    char pad[0x38];
    void AS3toString(ASString& result) throw();
};

// src: PC_PDB_2019 0x1422be600
void Vector_uint::AS3toString(ASString& result) throw()
{
    result = V.ToString(pTraits->pVM->pStringManager->Comma);
}

} } } } }
}   // namespace f4m_1422be600

// @f4 0x1422be6f0
namespace f4m_1422be6f0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
}}}
void FUN_1420c6890(Scaleform::GFx::AS3::Value* v);   // Value::ReleaseInternal (unnamed)
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { class Traits; }
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kSNodeIDX, kThunk, kVTableInd, kThunkFunction, kKindMask = 0x1f };
    union V {
        V() {}
        V(uint32_t v) { VU = v; }
        double VNumber;
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
    void SetUInt32(uint32_t v) {
        Release();
        SetKind(kUInt);
        value = V(v);
    }
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
class VM {
public:
    const ClassTraits::Traits& GetClassTraitsNumber() const { return *TraitsNumber; }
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
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    ClassTraits::Traits* TraitsNumber;   // 1f8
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
template <class T>
class VectorBase {
public:
    void Unshift(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr);
    size_t GetSize() const { return Size; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    T* Data;       // 18
    size_t Size;   // 20
};
class Object {
public:
    virtual ~Object();
    VM& GetVM() const { return pTraits->GetVM(); }
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;   // 28
    uint64_t unk30;
    uint64_t unk38;
};
namespace Instances { namespace fl_vec {
class Vector_double : public Object {
public:
    void AS3unshift(Value& result, unsigned argc, const Value* const argv);
    VectorBase<double> V;   // 40
};
}}
}}}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_vec;

// src: PC_PDB_2019 0x1422be6f0
void Vector_double::AS3unshift(Value& result, unsigned argc, const Value* const argv) {
    V.Unshift(argc, argv, GetVM().GetClassTraitsNumber());
    result.SetUInt32(static_cast<uint32_t>(V.GetSize()));
}
}   // namespace f4m_1422be6f0

// @f4 0x1422be780
namespace f4m_1422be780 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    namespace ClassTraits
    {
        class Traits;
    }

    class Value
    {
    public:
        union VU
        {
            uint32_t VUInt;
            struct
            {
                void* first;
                void* second;
            } VS;
        };

        union
        {
            uint32_t Flags;
            struct
            {
                uint32_t kind : 5;
                uint32_t unused : 4;
                uint32_t weakRef : 1;
                uint32_t rest : 22;
            } bits;
        };
        uint64_t Bonus;
        VU value;

        int GetKind() const { return bits.kind; }
        bool IsRefCounted() const { return GetKind() > 9; }
        bool IsWeakRef() const { return bits.weakRef != 0; }

        void Release()
        {
            if (IsRefCounted())
            {
                if (IsWeakRef())
                    ReleaseWeakRef();
                else
                    FUN_1420c6890();
            }
        }

        void SetUInt32(uint32_t v)
        {
            Release();
            Flags = (Flags & ~0x1cu) | 3;
            VU number;
            number.VUInt = v;
            value = number;
        }

    private:
        void ReleaseWeakRef();
        void FUN_1420c6890();
    };

    template <class T>
    class VectorBase
    {
    public:
        const void* const* vtable;
        bool Fixed;
        void* unk10;
        T* Data;
        uint64_t Size;
        uint64_t Policy;
        void* pHeap;

        uint64_t GetSize() const { return Size; }
        void Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& traits);
    };

    class VM;

    // The class traits for int live at +0x200 in the VM.
    inline const ClassTraits::Traits& GetClassTraitsSInt(const VM& vm)
    {
        return **reinterpret_cast<ClassTraits::Traits* const*>(reinterpret_cast<const char*>(&vm) + 0x200);
    }

    class Traits
    {
    public:
        const void* const* vtable;

        // The owning VM is stored at +0x80.
        VM& GetVM() const { return **reinterpret_cast<VM* const*>(reinterpret_cast<const char*>(this) + 0x80); }
    };

namespace Instances
{
namespace fl
{
    class Object
    {
    public:
        const void* const* vtable;
        void* unk08;
        void* unk10;
        void* unk18;
        uint32_t RefCount;
        Traits* pTraits;
        void* unk30;
        void* unk38;

        VM& GetVM() const { return pTraits->GetVM(); }
    };
}

namespace fl_vec
{
    class Vector_int : public fl::Object
    {
    public:
        VectorBase<long> V;

        void AS3unshift(Value& result, unsigned int argc, const Value* const argv);
    };

    // Inserts the arguments at the front of the vector and returns the new length.
    // src: PC_PDB_2019 0x1422be780
    void Vector_int::AS3unshift(Value& result, unsigned int argc, const Value* const argv)
    {
        V.Unshift(argc, argv, GetClassTraitsSInt(GetVM()));
        result.SetUInt32(static_cast<uint32_t>(V.GetSize()));
    }
}
}
}
}
}
}   // namespace f4m_1422be780

// @f4 0x1422be810
namespace f4m_1422be810 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ClassTraits
{
class Traits;
}

struct TraitsLink2
{
    unsigned char m_pad_0000[0xd0];         // +0x00
    ClassTraits::Traits* m_pTraits;         // +0xd0
};

struct TraitsLink1
{
    unsigned char m_pad_0000[0x28];         // +0x00
    TraitsLink2* m_pLink;                   // +0x28
};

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
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

template <class T>
class VectorBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
    unsigned __int64 m_uiSize;              // +0x20
};

namespace Instances
{
namespace fl_vec
{
class Vector_object
{
public:
    void AS3unshift(Value& result, unsigned int argc, const Value* const argv);

    unsigned char m_pad_0000[0x28];         // +0x00
    TraitsLink1* m_pTraitsLink;             // +0x28
    unsigned char m_pad_0030[0x10];         // +0x30
    VectorBase<Scaleform::GFx::AS3::Value> V; // +0x40
};
}
}
}
}
}

extern "C" void* FUN_1420a3bb0(void* apTraits);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1422cf960(void* apVector, unsigned int argc, const void* apValues, const void* apTraits);

// src: PC_PDB_2019 0x1422be810
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3unshift(
    Scaleform::GFx::AS3::Value& result, unsigned int argc, const Scaleform::GFx::AS3::Value* const argv)
{
    void* pConstructor = FUN_1420a3bb0(m_pTraitsLink);
    const Scaleform::GFx::AS3::ClassTraits::Traits* pTraits =
        reinterpret_cast<Scaleform::GFx::AS3::TraitsLink2*>(
            reinterpret_cast<Scaleform::GFx::AS3::TraitsLink1*>(pConstructor)->m_pLink)->m_pTraits;
    FUN_1422cf960(&V, argc, argv, pTraits);
    const unsigned __int64 uiSize = V.m_uiSize;
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }
    result.Flags &= 0xffffffe3;
    result.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = static_cast<unsigned int>(uiSize);
    result.value = temp;
}
}   // namespace f4m_1422be810

// @f4 0x1422be980
namespace f4m_1422be980 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat> struct AllocatorDH {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, int N, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, N>, SizePolicy>
{
    void* pHeap;        // 0x18

    unsigned int GetSize() const { return (unsigned int)this->Size; }

    void PushBack(const T& val)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, oldSize + 1);
        T* slot = this->Data + this->Size - 1;
        if (slot)
            *slot = val;
    }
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
    void Append(const VectorBase<T>& other);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422be980
template <class T>
void VectorBase<T>::Append(const VectorBase<T>& other)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed)
    {
        for (UPInt i = 0; i < other.ValueA.GetSize(); ++i)
            ValueA.PushBack(other.ValueA.Data[i]);
    }
}

template void VectorBase<long>::Append(const VectorBase<long>& other);

} } }
}   // namespace f4m_1422be980

// @f4 0x1422bef40
namespace f4m_1422bef40 {
namespace Scaleform {

namespace GFx { struct ASStringNode; }

template <class T>
class Ptr
{
public:
    Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->RefCount++;
        pObject = other.pObject;
    }

    T* pObject;
};

typedef unsigned __int64 UPInt;

template <class T, int Stat> struct AllocatorDH {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

template <class T, int N, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, N>, SizePolicy>
{
    void* pHeap;        // 0x18

    unsigned int GetSize() const { return (unsigned int)this->Size; }

    void PushBack(const T& val)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, oldSize + 1);
        T* slot = this->Data + this->Size - 1;
        if (slot)
            new (slot) T(val);
    }
};

namespace GFx {

struct ASStringNode
{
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
    void Append(const VectorBase<T>& other);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422bef40
template <class T>
void VectorBase<T>::Append(const VectorBase<T>& other)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed)
    {
        for (UPInt i = 0; i < other.ValueA.GetSize(); ++i)
            ValueA.PushBack(other.ValueA.Data[i]);
    }
}

template void VectorBase<Ptr<ASStringNode> >::Append(const VectorBase<Ptr<ASStringNode> >& other);

} } }
}   // namespace f4m_1422bef40
