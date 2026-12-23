// src/f4staging/f4blk_1421c0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421c34c0
namespace f4m_1421c34c0 {
// src: PC_PDB_2019 0x1421c34c0

namespace Scaleform
{
    namespace GFx
    {
        class ASStringNode
        {
        public:
            void ReleaseNode();

            unsigned char m_reserved[0x18];
            int m_refCount;
        };

        class ASString
        {
        public:
            ~ASString()
            {
                ASStringNode* pNode = m_pNode;
                if (--pNode->m_refCount == 0)
                    pNode->ReleaseNode();
            }

            ASStringNode* m_pNode;
        };

        namespace AS3
        {
            template <class T1, class T2>
            class DefArgs2
            {
            public:
                ~DefArgs2()
                {
                }

                ASString Arg1;
                ASString Arg2;
            };
        }
    }
}

template class Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::ASString const&, Scaleform::GFx::ASString const&>;
}   // namespace f4m_1421c34c0

// @f4 0x1421c35e0
namespace f4m_1421c35e0 {
// src: PC_PDB_2019 0x1421c35e0

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    ASStringNode* pPrev;    // 0x00
    ASStringNode* pNext;    // 0x08
    char*         pData;    // 0x10
    int           RefCount; // 0x18

    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;    // 0x00

    ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }
};

namespace AS3 {

template <class A1, class A2, class A3>
class DefArgs3
{
public:
    ASString Arg1;  // 0x00
    ASString Arg2;  // 0x08

    ~DefArgs3();
};

template <class A1, class A2, class A3>
DefArgs3<A1, A2, A3>::~DefArgs3()
{
}

template class DefArgs3<ASString const&, ASString const&, bool>;

} } }
}   // namespace f4m_1421c35e0

// @f4 0x1421c3660
namespace f4m_1421c3660 {
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;   // 18
};
class ASString {
public:
    ~ASString() {
        ASStringNode* pnode = pNode;
        if (--pnode->RefCount == 0)
            pnode->ReleaseNode();
    }
    ASStringNode* pNode;
};
namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void ReleaseWeakRef();
    void FUN_1420c6890();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    void* value[2];
};
template <class T> struct ArgType { typedef T type; };
template <class T> struct ArgType<const T&> { typedef T type; };
template <class T1, class T2, class T3>
struct DefArgs3 {
    ~DefArgs3();
    typename ArgType<T1>::type _1;   // 00
    typename ArgType<T2>::type _2;   // 08
    typename ArgType<T3>::type _3;   // 10
};
}
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421c3660
template <>
AS3::DefArgs3<const ASString&, bool, const AS3::Value&>::~DefArgs3() {
}
}   // namespace f4m_1421c3660

// @f4 0x1421c39b0
namespace f4m_1421c39b0 {
// src: PC_PDB_2019 0x1421c39b0
// Scaleform HashSetBase<HashNode<ASString, SPtr<SharedObject>>>::~HashSetBase: drops the shared objects and names
// of all used entries, marks them empty, frees the table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

struct ASStringHashFunctor
{
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

namespace Instances
{
namespace fl_net
{
class SharedObject : public RefCountBaseGC<328>
{
};
}
}

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};
}
}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    ~HashSetBase();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<GFx::ASString, GFx::AS3::SPtr<GFx::AS3::Instances::fl_net::SharedObject>, GFx::ASStringHashFunctor> SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorLH<GFx::ASString, 324> SetAllocator;
typedef HashsetNodeEntry<SetC, SetHashF> SetEntry;

template <>
HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::~HashSetBase()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_1421c39b0

// @f4 0x1421c3cd0
namespace f4m_1421c3cd0 {
// src: PC_PDB_2019 0x1421c3cd0
// Scaleform AS3 UnboxArgV1<SPtr<SharedObject>, const ASString&>'s destructor: drops the unboxed string argument,
// then (unless the VM is handling an exception) boxes the returned display object into the result value, and
// finally drops the returned pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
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
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_net
{
class SharedObject : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    void FUN_142081560(Object* apObject);   // stores the object into the value
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.FUN_142081560(value.pObject);
}

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    ~UnboxArgV1();

    typename UnboxClean<A0>::type a0;
};

template <>
UnboxArgV1<SPtr<Instances::fl_net::SharedObject>, const ASString&>::~UnboxArgV1()
{
}
}
}
}
}   // namespace f4m_1421c3cd0

// @f4 0x1421c3dd0
namespace f4m_1421c3dd0 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;
};

template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1() {}

private:
    unsigned char m_pad[0x10];
    ASString m_value;   // +0x10
};

template <class T, class A, class B>
class UnboxArgV2 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV2() {}

private:
    ASString m_value;   // +0x18
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c3dd0
template class Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::Value const*,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&>;
}   // namespace f4m_1421c3dd0

// @f4 0x1421c3e40
namespace f4m_1421c3e40 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    // Drops one reference; the node frees itself when the last one goes.
    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

// A reference-counted AS3 string.
class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
} // namespace Instances

// The first unpacked argument.
template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1();

private:
    unsigned char m_state[0x20];
};

// The second unpacked argument.
template <class T, class A, class B>
class UnboxArgV2 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV2();

private:
    ASString m_value;   // +0x20
};

template <class T, class A, class B>
UnboxArgV2<T, A, B>::~UnboxArgV2()
{
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c3e40
template class Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&>;
}   // namespace f4m_1421c3e40

// @f4 0x1421c3ef0
namespace f4m_1421c3ef0 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
} // namespace Instances

template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1();

private:
    unsigned char m_state[0x20];
};

template <class T, class A, class B, class C>
class UnboxArgV3 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV3();

private:
    ASString m_value;   // +0x20
};

template <class T, class A, class B, class C>
UnboxArgV3<T, A, B, C>::~UnboxArgV3()
{
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c3ef0
template class Scaleform::GFx::AS3::UnboxArgV3<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&,
    bool>;
}   // namespace f4m_1421c3ef0

// @f4 0x1421c3f60
namespace f4m_1421c3f60 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
} // namespace Instances

template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1();

private:
    unsigned char m_state[0x20];
};

template <class T, class A, class B, class C, class D>
class UnboxArgV4 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV4();

private:
    ASString m_value;   // +0x20
};

template <class T, class A, class B, class C, class D>
UnboxArgV4<T, A, B, C, D>::~UnboxArgV4()
{
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c3f60
template class Scaleform::GFx::AS3::UnboxArgV4<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::AS3::Value&,
    bool>;
}   // namespace f4m_1421c3f60
