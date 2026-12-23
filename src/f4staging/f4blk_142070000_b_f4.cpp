// src/f4staging/f4blk_142070000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14207b3a0
namespace f4m_14207b3a0 {
// src: PC_PDB_2019 0x14207b3a0 (Scaleform/GFx/AS3/AS3_All.cpp); body as in the Scaleform SDK (AS3_Class.cpp).

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

// src: Scaleform SDK (AllocatorLH)
template <class T, int SID>
struct AllocatorLH
{
};

// src: Scaleform SDK (HashNode, reduced)
template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}

        const C* pFirst;
        const U* pSecond;
    };

    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };
};

// src: Scaleform SDK (HashsetCachedNodeEntry)
template <class C, class HashF>
class HashsetCachedNodeEntry
{
};

// src: Scaleform SDK (HashSetBase, reduced)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    template <class CRef>
    void Set(void* pheapAddr, const CRef& key) throw();

    void* pTable;
};

// src: Scaleform SDK (Hash / HashLH, reduced)
template <class C, class U, class HashF, int SID, class Node, class Entry>
class HashLH
{
public:
    void Set(const C& key, const U& value)
    {
        typename Node::NodeRef e(key, value);
        mHash.Set(this, e);
    }

    HashSetBase<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<C, SID>, Entry> mHash;
};

namespace GFx {

// src: Scaleform SDK (ASStringNode, reduced)
struct ASStringNode
{
    void ReleaseNode() throw();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;          // 00
    void* pManager;             // 08
    ASStringNode* pNextAlloc;   // 10
    int RefCount;               // 18
};

// src: Scaleform SDK (ASString, reduced)
class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

// src: Scaleform SDK (ASStringManager, reduced)
class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags) throw();
    ASString CreateConstString(const char* pstr) { return ASString(CreateConstStringNode(pstr, strlen(pstr), 0)); }
};

namespace AS3 {

class Value;
void FUN_1420c6890(Value* value) throw();  // Value::ReleaseInternal

// src: Scaleform SDK (SlotInfo attributes)
struct SlotInfo
{
    enum Attribute
    {
        aNone = 0,
        aDontEnum = 1
    };
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::RefCountBaseGC<Stat>)
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

    char unk00[0x20];
    unsigned int RefCount;   // 20
};

// src: Scaleform SDK (AS3 weak proxy: reference count first)
struct WeakProxy
{
    int32_t RefCount;
};

class Class;

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, then the value storage)
class Value
{
public:
    enum KindType
    {
        kClass = 13
    };

    Value(Class* v);

    ~Value() throw()
    {
        if ((int)kind > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    void ReleaseWeakRef() throw()
    {
        WeakProxy* p = proxy;
        if (--p->RefCount == 0)
            DAT_146577eb0->Free(p);
        kind = 0;
        weakRef = 0;
        proxy = 0;
        value = 0;
        value2 = 0;
    }

    bool IsWeakRef() const { return weakRef != 0; }

    union
    {
        uint32_t flags;  // 00
        struct
        {
            uint32_t kind : 5;
            uint32_t unknown : 4;
            uint32_t weakRef : 1;
        };
    };
    WeakProxy* proxy;   // 08
    void* value;        // 10
    void* value2;       // 18
};

class VM;

// src: PC_PDB_2019 (field types of Scaleform::GFx::AS3::Object)
class StringManagerRef
{
public:
    char unk00[0x208];
    ASStringManager* pStringManager;   // 208
};

class VM
{
public:
    ASStringManager& GetStringManager() const { return *pStringManagerRef->pStringManager; }

    char unk00[0x10];
    StringManagerRef* pStringManagerRef;   // 10
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;   // 80
};

class Object : public RefCountBaseGC<328>
{
public:
    // src: Scaleform SDK (Object::DynAttrsKey)
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };

        DynAttrsKey(unsigned int flags, const ASString& name) : Flags(flags), Name(name) {}

        unsigned int Flags;
        ASString Name;
    };

    typedef HashNode<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsNode;
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor, 2, DynAttrsNode,
                   HashsetCachedNodeEntry<DynAttrsNode, DynAttrsNode::NodeHashF> > DynAttrsType;

    VM& GetVM() const { return pTraits->GetVM(); }
    ASStringManager& GetStringManager() const { return GetVM().GetStringManager(); }

    void AddDynamicSlotValuePair(const ASString& prop_name, const Value& v, SlotInfo::Attribute a)
    {
        DynAttrs.Set(DynAttrsKey(a, prop_name), v);
    }

    Traits* pTraits;                 // 28
    DynAttrsType DynAttrs;           // 30
    void* pUserDataHolder;           // 38
};

class Class : public Object
{
protected:
    void AddConstructor(Object& obj) const;

public:
    Class* ParentClass;      // 40
    Object* pPrototype;      // 48
};

inline Value::Value(Class* v) : flags(kClass), proxy(0)
{
    value = v;
    if (v)
        v->AddRef();
}

void Class::AddConstructor(Object& obj) const
{
    obj.AddDynamicSlotValuePair(GetStringManager().CreateConstString("constructor"), Value(const_cast<Class*>(this)), SlotInfo::aDontEnum);
}

}  // AS3
}  // GFx
}  // Scaleform
}   // namespace f4m_14207b3a0
