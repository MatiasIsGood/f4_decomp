// src/f4staging/f4blk_1420c0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420ce730
namespace f4m_1420ce730 {
namespace Scaleform {
class MemoryHeap {
    struct VTable {
        void* beforeFree[12];
        void (*Free)(MemoryHeap*, void*);
    };
    const VTable* methods;

public:
    void Free(void* allocation) { methods->Free(this, allocation); }
};
}
extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
extern "C" void FUN_1420c6890(Value*);

class Value {
    struct WeakProxy {
        unsigned RefCount;

        void Release()
        {
            if (--RefCount == 0)
                DAT_146577eb0->Free(this);
        }
    };
    enum KindType { LastImmediate = 9 };
    enum { KindMask = 31, WeakShift = 9 };
    unsigned Flags;
    WeakProxy* Bonus;
    uintptr_t Data[2];

public:
    Value() : Flags(0), Bonus(nullptr) {}
    ~Value()
    {
        const unsigned flags = Flags;
        if (static_cast<KindType>(flags & KindMask) > LastImmediate) {
            if (static_cast<unsigned char>(flags >> WeakShift) & 1) {
                Bonus->Release();
                Flags &= ~(KindMask | (1 << WeakShift));
                Bonus = nullptr;
                Data[0] = Data[1] = 0;
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

namespace Instances { namespace fl_display {
class BitmapData;

class Bitmap {
public:
    void bitmapDataSet(const Value& result, BitmapData* data);
    void SetBitmapData(BitmapData* data);
};

// src: PC_PDB_2019 0x1420ce730
void Bitmap::SetBitmapData(BitmapData* data)
{
    Value result;
    bitmapDataSet(result, data);
}
}}}}}
}   // namespace f4m_1420ce730

// @f4 0x1420ce890
namespace f4m_1420ce890 {
class MemoryHeap
{
public:
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Free(void* ptr) {}
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class StringDataPtr
{
public:
    const char* pStr;
    unsigned __int64 Size;

    StringDataPtr(const char* str, unsigned __int64 size)
        : pStr(str)
        , Size(size)
    {
    }
};

namespace GFx {

class ASMovieRootBase;

template <class T>
class Ptr
{
public:
    T* pObject;
};

class Movie
{
public:
    uint64_t vtableField;
    uint64_t movieField08;
    uint64_t movieField10;
    Ptr<ASMovieRootBase> pASMovieRoot;
};

class MovieImpl : public Movie
{
};

namespace AS3 {

class VMAppDomain;
class Class;
class Traits;
class WeakProxy;
class VM;
class Multiname;

namespace ClassTraits {
class Traits
{
public:
    bool IsOfType(const Traits& other) const;
};
}

template <class T>
class SPtr
{
public:
    T* pObject;
};

template <int Stat>
class RefCountBaseGC
{
public:
    virtual void ForEachChild_GC() {}
    virtual ~RefCountBaseGC() {}
    virtual void Finalize_GC() {}

    void Release() const
    {
        unsigned int refCount = RefCount;
        if ((refCount & 0x3FFFFF) != 0)
        {
            const_cast<RefCountBaseGC*>(this)->RefCount = refCount - 1;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    void* pRCC;
    const RefCountBaseGC* pNext;
    const RefCountBaseGC* pPrev;
    unsigned int RefCount;
};

typedef RefCountBaseGC<328> GASRefCountBase;

class WeakProxy
{
public:
    int RefCount;
    GASRefCountBase* pObject;
};

namespace Abc {
enum MultinameKind
{
    MN_QName = 0,
};
}

class Value
{
public:
    union Extra
    {
        WeakProxy* pWeakProxy;
    };
    union VU
    {
        double VNumber;
        struct VStruct
        {
            void* first;
            void* second;
        } VS;
    };

    ~Value()
    {
        if ((int)(Flags & 0x1F) > 9)
        {
            if (((unsigned char)(Flags >> 9)) & 1)
            {
                WeakProxy* pProxy = Bonus.pWeakProxy;
                if (--pProxy->RefCount == 0)
                    DAT_146577eb0->Free(pProxy);
                memset(&Bonus, 0, 24);
                Flags &= ~0x21Fu;
            }
            else
            {
                ReleaseInternal();
            }
        }
    }

private:
    void ReleaseInternal();

public:
    unsigned int Flags;
    Extra Bonus;
    VU value;
};

class Object : public GASRefCountBase
{
public:
    SPtr<Traits> pTraits;
};

class Instance : public Object
{
};

class Class : public Object
{
};

class Traits : public GASRefCountBase
{
public:
    virtual bool IsGlobal() { return false; }
    virtual void* GetName() { return 0; }
    virtual void* GetQualifiedName() { return 0; }
    virtual unsigned int GetFixedMemSize() { return 0; }
    virtual void* GetFilePtr() { return 0; }
    virtual void* SetupSlotValues() { return 0; }
    virtual void* GetGlobalObjectScript() { return 0; }
    virtual void InitOnDemand() {}

    Class& GetClass()
    {
        if (pConstructor.pObject == 0)
            InitOnDemand();
        return *pConstructor.pObject;
    }

    uint64_t traitsField28;
    uint64_t traitsField30;
    uint64_t traitsField38;
    uint64_t traitsField40;
    uint64_t traitsField48;
    uint64_t traitsField50;
    uint64_t traitsField58;
    uint64_t traitsField60;
    uint64_t traitsField68;
    uint64_t traitsField70;
    uint64_t traitsField78;
    uint64_t traitsField80;
    SPtr<Class> pConstructor;
};

namespace Instances {
namespace fl {
class Object : public Instance
{
};
}
namespace fl_utils {
class ByteArray : public fl::Object
{
public:
    void lengthSet(unsigned long value);
};
}
}

class VM
{
public:
    uint64_t vmFields[0x34];
    SPtr<VMAppDomain> CurrentDomain;

    const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);
};

class ASVM : public VM
{
};

template <class T>
class AutoPtr
{
public:
    T* pObject;
    bool Owner;
};

class MovieRoot
{
public:
    uint64_t rootField00;
    uint64_t rootField08;
    uint64_t rootField10;
    uint64_t rootField18;
    uint64_t rootField20;
    uint64_t rootField28;
    uint64_t rootField30;
    uint64_t rootField38;
    uint64_t rootField40;
    AutoPtr<ASVM> pAVM;
};

struct TaggedObjPtr
{
    GASRefCountBase* pObject;
    ~TaggedObjPtr()
    {
        if (pObject != 0 && ((unsigned __int64)pObject & 1) == 0)
            pObject->Release();
    }
};

class Multiname
{
public:
    Abc::MultinameKind Kind;
    TaggedObjPtr Obj;
    Value Name;

    Multiname(const VM& vm, const StringDataPtr& qname);

    ~Multiname()
    {
    }
};

} // namespace AS3

namespace Value {

class ObjectInterface
{
public:
    virtual ~ObjectInterface() {}
    GFx::MovieImpl* pMovieRoot;

    void SetByteArraySize(void* pdata, unsigned __int64 setSize);
};

} // namespace Value
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420ce890
void Scaleform::GFx::Value::ObjectInterface::SetByteArraySize(void* pdata, unsigned __int64 setSize)
{
    AS3::Instances::fl_utils::ByteArray* ba = static_cast<AS3::Instances::fl_utils::ByteArray*>(pdata);
    AS3::VM* pVM = ((AS3::MovieRoot*)pMovieRoot->pASMovieRoot.pObject)->pAVM.pObject;
    AS3::Multiname mn(*pVM, StringDataPtr("flash.utils.ByteArray", sizeof("flash.utils.ByteArray") - 1));
    const AS3::ClassTraits::Traits* ct = pVM->Resolve2ClassTraits(mn, *pVM->CurrentDomain.pObject);
    if (ct != 0)
    {
        const AS3::ClassTraits::Traits& objCt = *(const AS3::ClassTraits::Traits*)ba->pTraits.pObject->GetClass().pTraits.pObject;
        if (objCt.IsOfType(*ct))
        {
            unsigned int sz = static_cast<unsigned int>(setSize);
            ba->lengthSet(sz);
        }
    }
}
}   // namespace f4m_1420ce890

// @f4 0x1420cebf0
namespace f4m_1420cebf0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount;

    void AddRef() {
        ++RefCount;
    }
    void Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(const ASString& src) : pNode(src.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    char pad00[0x20];
    mutable unsigned int RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }
    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr(T* p) : pObject(p) {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

namespace ClassTraits {
class Traits;
}

template <class T, int Stat>
class MultinameHash {
public:
    struct Key {
        struct HashFunctor {};
        ASString Name;
        SPtr<RefCountBaseGC<328> > Ns;

        Key(const ASString& name, RefCountBaseGC<328>* ns) : Name(name), Ns(ns) {}
    };
};

}
}

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;

        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
    };
    struct NodeHashF {};
    struct NodeAltHashF {};
};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class HashF>
class HashsetCachedNodeEntry {};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    void* pTable;
    template <class K>
    void Set(void* pmemAddr, const K& key);
};

template <class C, class U, class HashF, int SID>
class HashDH {
public:
    typedef HashNode<C, U, HashF> Node;
    typedef HashSetBase<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorDH<Node, SID>, HashsetCachedNodeEntry<Node, typename Node::NodeHashF> > ContainerType;
    ContainerType Hash;
    void* pHeap;

    void Set(const C& key, const U& value) {
        typename Node::NodeRef e(key, value);
        Hash.Set(pHeap, e);
    }
};

}

typedef Scaleform::GFx::AS3::MultinameHash<Scaleform::GFx::AS3::ClassTraits::Traits*, 329> MH;

struct MyObj2 {
    char pad00[0x30];
    Scaleform::HashDH<MH::Key, Scaleform::GFx::AS3::ClassTraits::Traits*, MH::Key::HashFunctor, 329> Table;

    void Set(const Scaleform::GFx::ASString& name, Scaleform::GFx::AS3::RefCountBaseGC<328>* ns, Scaleform::GFx::AS3::ClassTraits::Traits* val);
};

void MyObj2::Set(const Scaleform::GFx::ASString& name, Scaleform::GFx::AS3::RefCountBaseGC<328>* ns, Scaleform::GFx::AS3::ClassTraits::Traits* val) {
    MH::Key key(name, ns);
    Table.Set(key, val);
}
}   // namespace f4m_1420cebf0
