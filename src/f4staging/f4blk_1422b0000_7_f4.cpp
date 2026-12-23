// src/f4staging/f4blk_1422b0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422b76d0
namespace f4m_1422b76d0 {
// Scaleform GFx AS3: Vector.<String>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_String; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_String
{
public:
    static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_String : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_String TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b76d0
template <>
template <>
void VectorBase<Ptr<ASStringNode> >::Splice<Instances::fl_vec::Vector_String>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_String& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_String> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_String> r = InstanceTraits::fl_vec::Vector_String::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1422b76d0

// @f4 0x1422b7870
namespace f4m_1422b7870 {
// Scaleform GFx AS3: Vector.<Number>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_double; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_double
{
public:
    static Pickable<Instances::fl_vec::Vector_double> MakeInstance(Vector_double& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_double : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_double TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b7870
template <>
template <>
void VectorBase<double>::Splice<Instances::fl_vec::Vector_double>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_double& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_double> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_double> r = InstanceTraits::fl_vec::Vector_double::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1422b7870

// @f4 0x1422b7a10
namespace f4m_1422b7a10 {
// Scaleform GFx AS3: Vector.<int>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_int; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_int
{
public:
    static Pickable<Instances::fl_vec::Vector_int> MakeInstance(Vector_int& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_int : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_int TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b7a10
template <>
template <>
void VectorBase<SInt32>::Splice<Instances::fl_vec::Vector_int>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_int& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_int> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_int> r = InstanceTraits::fl_vec::Vector_int::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1422b7a10

// @f4 0x1422b7bb0
namespace f4m_1422b7bb0 {
// Scaleform GFx AS3: Vector.<Object>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_object; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_object
{
public:
    static Pickable<Instances::fl_vec::Vector_object> MakeInstance(Vector_object& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_object : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_object TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b7bb0
template <>
template <>
void VectorBase<Value>::Splice<Instances::fl_vec::Vector_object>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_object& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_object> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_object> r = InstanceTraits::fl_vec::Vector_object::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1422b7bb0

// @f4 0x1422b7d50
namespace f4m_1422b7d50 {
// Scaleform GFx AS3: Vector.<uint>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_uint; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_uint
{
public:
    static Pickable<Instances::fl_vec::Vector_uint> MakeInstance(Vector_uint& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_uint : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_uint TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b7d50
template <>
template <>
void VectorBase<UInt32>::Splice<Instances::fl_vec::Vector_uint>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_uint& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_uint> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_uint> r = InstanceTraits::fl_vec::Vector_uint::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1422b7d50
