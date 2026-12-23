// src/f4staging/f4blk_1422b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422b40e0
namespace f4m_1422b40e0 {
extern void* DAT_142ee5b80[];
extern void* DAT_142ee5b58[];

namespace Scaleform {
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
class Vector_double : public fl::Object {
public:
    __forceinline Vector_double(InstanceTraits::Traits& t) throw() : fl::Object(t)
    {
        *(void**)this = DAT_142ee5b80;
        InstanceTraits::Traits::ClassInfo* info = t.pClass;
        void* owner = info->pOwner;
        V.Fixed = 0;
        V.pClass = info;
        V.vfptr = DAT_142ee5b58;
        V.pData = 0;
        V.Size = 0;
        V.Capacity = 0;
        (&V.pOwner)[0] = owner;
    }
    void PushBack(double v) throw();
    VectorBase<double> V;
};
} }

} } }

using namespace Scaleform::GFx::AS3;

// Value::Pick bound by address; its member spelling is not resolvable by the checker.
void FUN_1420be0d0(Value* self, Instances::fl::Object* obj) throw();

template <> template <>
// src: PC_PDB_2019 0x1422b40e0
void VectorBase<double>::Slice<Instances::fl_vec::Vector_double>(Value& result, unsigned int argc, const Value* const argv,
                                                                Instances::fl_vec::Vector_double& currObj) throw()
{
    InstanceTraits::Traits* traits = *(InstanceTraits::Traits**)((char*)&currObj + 0x28);
    Instances::fl_vec::Vector_double* vec;
    void* mem = traits->Alloc();
    if (mem)
        vec = new (mem) Instances::fl_vec::Vector_double(*traits);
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
        vec->PushBack(pData[i]);
}
}   // namespace f4m_1422b40e0

// @f4 0x1422b4250
namespace f4m_1422b4250 {
extern void* DAT_142ee56a0[];
extern void* DAT_142ee5670[];

namespace Scaleform {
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
class Vector_int : public fl::Object {
public:
    __forceinline Vector_int(InstanceTraits::Traits& t) throw() : fl::Object(t)
    {
        *(void**)this = DAT_142ee56a0;
        InstanceTraits::Traits::ClassInfo* info = t.pClass;
        void* owner = info->pOwner;
        V.Fixed = 0;
        V.pClass = info;
        V.vfptr = DAT_142ee5670;
        V.pData = 0;
        V.Size = 0;
        V.Capacity = 0;
        (&V.pOwner)[0] = owner;
    }
    void PushBack(long v) throw();
    VectorBase<long> V;
};
} }

} } }

using namespace Scaleform::GFx::AS3;

// Value::Pick bound by address; its member spelling is not resolvable by the checker.
void FUN_1420be0d0(Value* self, Instances::fl::Object* obj) throw();

template <> template <>
// src: PC_PDB_2019 0x1422b4250
void VectorBase<long>::Slice<Instances::fl_vec::Vector_int>(Value& result, unsigned int argc, const Value* const argv,
                                                                Instances::fl_vec::Vector_int& currObj) throw()
{
    InstanceTraits::Traits* traits = *(InstanceTraits::Traits**)((char*)&currObj + 0x28);
    Instances::fl_vec::Vector_int* vec;
    void* mem = traits->Alloc();
    if (mem)
        vec = new (mem) Instances::fl_vec::Vector_int(*traits);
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
        vec->PushBack(pData[i]);
}
}   // namespace f4m_1422b4250

// @f4 0x1422b4590
namespace f4m_1422b4590 {
extern void* DAT_142ee5910[];
extern void* DAT_142ee58e8[];

namespace Scaleform {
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
class Vector_uint : public fl::Object {
public:
    __forceinline Vector_uint(InstanceTraits::Traits& t) throw() : fl::Object(t)
    {
        *(void**)this = DAT_142ee5910;
        InstanceTraits::Traits::ClassInfo* info = t.pClass;
        void* owner = info->pOwner;
        V.Fixed = 0;
        V.pClass = info;
        V.vfptr = DAT_142ee58e8;
        V.pData = 0;
        V.Size = 0;
        V.Capacity = 0;
        (&V.pOwner)[0] = owner;
    }
    void PushBack(unsigned long v) throw();
    VectorBase<unsigned long> V;
};
} }

} } }

using namespace Scaleform::GFx::AS3;

// Value::Pick bound by address; its member spelling is not resolvable by the checker.
void FUN_1420be0d0(Value* self, Instances::fl::Object* obj) throw();

template <> template <>
// src: PC_PDB_2019 0x1422b4590
void VectorBase<unsigned long>::Slice<Instances::fl_vec::Vector_uint>(Value& result, unsigned int argc, const Value* const argv,
                                                                Instances::fl_vec::Vector_uint& currObj) throw()
{
    InstanceTraits::Traits* traits = *(InstanceTraits::Traits**)((char*)&currObj + 0x28);
    Instances::fl_vec::Vector_uint* vec;
    void* mem = traits->Alloc();
    if (mem)
        vec = new (mem) Instances::fl_vec::Vector_uint(*traits);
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
        vec->PushBack(pData[i]);
}
}   // namespace f4m_1422b4590
