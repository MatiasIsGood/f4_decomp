// src/f4staging/f4blk_142070000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142079520
namespace f4m_142079520 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142079520()
{
    return true;
}
}   // namespace f4m_142079520

// @f4 0x142079530
namespace f4m_142079530 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_142079530()
{
    return false;
}
}   // namespace f4m_142079530

// @f4 0x142079540
namespace f4m_142079540 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {
class EventDispatcher { public: bool HasButtonHandlers() const; };
}}}}}
using Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher;
struct ObjPrefix { void* p00; void* p08; };

bool FUN_142079540(void* obj)
{
    ObjPrefix* pre = reinterpret_cast<ObjPrefix*>(static_cast<char*>(obj) - 0x30);
    void* x = pre->p08;
    if (!x && reinterpret_cast<uintptr_t>(pre->p00) == reinterpret_cast<uintptr_t>(x))
        return true;
    void* p = reinterpret_cast<uintptr_t>(pre->p08) ? x : reinterpret_cast<void**>(obj)[-6];
    if (reinterpret_cast<uintptr_t>(p) & 1)
        p = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
    return static_cast<EventDispatcher*>(p)->HasButtonHandlers();
}
}   // namespace f4m_142079540

// @f4 0x142079570
namespace f4m_142079570 {
namespace Scaleform { namespace GFx {
class DisplayObject;
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
};
class AvmInteractiveObjBase {
public:
    virtual ~AvmInteractiveObjBase();
    virtual bool ActsAsButton() const;
};
namespace AS3 {
class VMAppDomain;
namespace Instances { namespace fl_events {
class EventDispatcher {
public:
    bool HasButtonHandlers() const;
};
} namespace fl_display {
class DisplayObject : public fl_events::EventDispatcher {};
}}
template<class T> class SPtr {
public:
    T* pointer;
};
class AvmDisplayObj : public AvmDisplayObjBase {
protected:
    typedef Instances::fl_display::DisplayObject ASObject;
    SPtr<ASObject> collectible;
    ASObject* raw;
    GFx::DisplayObject* displayObject;
    char* className;
    VMAppDomain* appDomain;
    unsigned char flags;
    bool HasAS3Obj() const { return raw || collectible.pointer; }
    ASObject* GetAS3Obj() const {
        ASObject* object = raw ? raw : collectible.pointer;
        uintptr_t address = reinterpret_cast<uintptr_t>(object);
        return address & 1 ? reinterpret_cast<ASObject*>(address - 1) : object;
    }
};
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase {
public:
    virtual bool ActsAsButton() const {
        if (!HasAS3Obj())
            return true;
        return GetAS3Obj()->HasButtonHandlers();
    }
};
class AvmSprite : public AvmInteractiveObj {
    bool ButtonMode() const { return (*(reinterpret_cast<const unsigned char*>(this) + 0x68) & 1) != 0; }
public:
    virtual bool ActsAsButton() const;
};

// src: PC_PDB_2019 0x142079570
bool AvmSprite::ActsAsButton() const
{
    if (ButtonMode())
        return true;
    if (!HasAS3Obj())
        return false;
    return AvmInteractiveObj::ActsAsButton();
}
}}}
}   // namespace f4m_142079570

// @f4 0x1420795d0
namespace f4m_1420795d0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420795d0()
{
    return false;
}
}   // namespace f4m_1420795d0

// @f4 0x1420795e0
namespace f4m_1420795e0 {
void FUN_1420cbf50(void* self, void* data, uint64_t count);
void FUN_142086300(void* element, void* arg);

struct Element_1420795e0 {
    uint8_t unk00[0x20];
};

struct Container_1420795e0 {
    Element_1420795e0* data;   
    uint64_t count;            
    uint8_t unk10[8];          
    void* unk18;               
};

void FUN_1420795e0(void* self, void* arg)
{
    Container_1420795e0* container = (Container_1420795e0*)((uint8_t*)self + 0xa8);
    FUN_1420cbf50(container, container->unk18, container->count + 1);
    Element_1420795e0* element = container->data + container->count - 1;
    FUN_142086300(element, arg);
}
}   // namespace f4m_1420795e0

// @f4 0x142079630
namespace f4m_142079630 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class Traits;

class AbsoluteIndex
{
public:
	explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

	bool IsValid() const { return Index >= 0; }
	__int64 Get() const { return Index; }

private:
	__int64 Index;
};

class SlotInfo
{
public:
	enum BindingType
	{
		BT_Code = 11,
		BT_Get = 12,
		BT_Set = 13,
		BT_GetSet = 14
	};

	void SetCppBinding(bool cpp) { CppBinding = cpp; }
	BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
	AbsoluteIndex GetValueInd() const { return AbsoluteIndex(ValueInd); }
	void Bind(BindingType dt, AbsoluteIndex ind)
	{
		BindType = dt;
		ValueInd = static_cast<long>(ind.Get());
	}

private:
	long ReadOnly : 2;
	long DontEnum : 2;
	long DontDelete : 2;
	long Internal : 2;
	long CppBinding : 2;
	long BindType : 5;
	long ValueInd : 17;
};

class VTable
{
	friend class Traits;

private:
	void SetMethod(AbsoluteIndex ind, const Value& m, SlotInfo::BindingType bt);
	AbsoluteIndex AddMethod(const Value& m, SlotInfo::BindingType bt);
};

class Traits
{
public:
	VTable& GetVT() const;

private:
	void Add2VT(SlotInfo& si, const Value& v, SlotInfo::BindingType new_bt);
};

// src: PC_PDB_2019 0x142079630
void Traits::Add2VT(SlotInfo& si, const Value& v, SlotInfo::BindingType new_bt)
{
	VTable& vt = GetVT();

	AbsoluteIndex ind = si.GetValueInd();
	si.SetCppBinding(true);

	if (ind.IsValid())
	{
		const SlotInfo::BindingType bt = si.GetBindingType();

		if (bt == SlotInfo::BT_Code && new_bt != bt)
			return;

		vt.SetMethod(ind, v, new_bt);

		SlotInfo::BindingType result_bt = bt;
		if ((bt == SlotInfo::BT_Get && new_bt == SlotInfo::BT_Set) || (bt == SlotInfo::BT_Set && new_bt == SlotInfo::BT_Get))
			result_bt = SlotInfo::BT_GetSet;

		if (result_bt != bt)
			si.Bind(result_bt, ind);
	}
	else
	{
		ind = vt.AddMethod(v, new_bt);
		si.Bind(new_bt, ind);
	}
}

}}}
}   // namespace f4m_142079630

// @f4 0x142079710
namespace f4m_142079710 {
void FUN_142079630(__int64, __int64, __int64, int);
void FUN_14207a930(__int64, __int64, __int64);
void FUN_1420daba0(__int64, __int64, __int64, __int64, int);

void FUN_142079710(__int64 a0, __int64 a1, __int64 a2, __int64 a3, __int64 a4, int a5)
{
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    unsigned int v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1033;
    __int64 v1034;
    v1007 = (__int64)((__int64)(a2));
    v1008 = (__int64)((__int64)(a1));
    v1009 = (__int64)((__int64)(a1));
    v1010 = (__int64)((__int64)(a0));
    v1012 = (__int64)((__int64)(a0) + (__int64)40);
    {
        int v_lh0;
        v1011 = (__int64)((__int64)&v_lh0);
        FUN_14207a930((__int64)(v1012), (__int64)(v1011), (__int64)(v1009));
        v1026 = (unsigned int)(v_lh0);
    }
    v1027 = (unsigned int)((int)(a5));
    v1028 = (__int64)(v1026 - (__int64)*(__int64*)((char*)(v1010) + 40));
    v1029 = (__int64)((__int64)(a4));
    v1030 = (__int64)(v1007);
    v1031 = (__int64)(v1008);
    v1032 = (__int64)(v1010);
    v1033 = (__int64)(v1028 * (__int64)56);
    v1034 = (__int64)(v1033 + (__int64)*(__int64*)((char*)(v1010) + 56));
    FUN_1420daba0((__int64)(v1032), (__int64)(v1031), (__int64)(v1030), (__int64)(v1029), (int)((int)(v1027)));
    FUN_142079630((__int64)(v1010), (__int64)(v1034 + 16), (__int64)(a4), (int)((int)(v1027)));
}
}   // namespace f4m_142079710

// @f4 0x142079d70
namespace f4m_142079d70 {
namespace Scaleform
{
template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    struct NodeHashF;
    struct NodeAltHashF;

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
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

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key, size_t hashValue)
    {
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template <class CRef>
    void Add(const CRef& key, size_t hashValue)
    {
        BaseType::Add(this, key, hashValue);
    }
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    void Add(const C& key, const U& value);

    Container mHash;
};


template <class T>
class FixedSizeHash
{
public:
    size_t operator()(const T& key) const
    {
        const unsigned char* data = reinterpret_cast<const unsigned char*>(&key);
        size_t hash = 5381;
        size_t size = sizeof(T);
        do
        {
            const unsigned char byte = data[--size];
            hash = hash * 65599 + byte;
        } while (size);
        return hash;
    }
};

namespace GFx
{
namespace AS3
{
namespace Abc
{
enum MultinameKind : int;

class Multiname
{
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;
};
}

namespace Instances
{
namespace fl
{
class Namespace;
}
}

template <class T>
class SPtr
{
    T* pObject;
};

template <class T, int SID>
class AbcMultinameHash
{
public:
    struct Key
    {
        Key(const Abc::Multiname& mn) : Ind(mn.Ind), NextIndex(mn.NextIndex) {}

        intptr_t Ind;
        intptr_t NextIndex;
    };

    typedef FixedSizeHash<Key> KeyHash;
    typedef HashNode<Key, T, KeyHash> Node;
    typedef AllocatorLH<Key, SID> Allocator;
    typedef HashsetCachedNodeEntry<Node, typename Node::NodeHashF> Entry;
    typedef HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, Allocator, Entry> Set;

    void Add(const Abc::Multiname& mn, const T& val);

private:
    Hash<Key, T, KeyHash, Allocator, Node, Entry, Set> Entries;
};

typedef SPtr<Instances::fl::Namespace> NamespacePtr;
typedef AbcMultinameHash<NamespacePtr, 340> NamespaceHash;

// src: PC_PDB_2019 0x142079d70
template <>
void NamespaceHash::Add(const Abc::Multiname& mn, const NamespacePtr& val)
{
    const Key key(mn);
    const Node::NodeRef e = { &key, &val };
    Entries.mHash.Add(e, KeyHash()(key));
}
}
}
}
}   // namespace f4m_142079d70

// @f4 0x142079dd0
namespace f4m_142079dd0 {
namespace Scaleform
{
template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    struct NodeHashF;
    struct NodeAltHashF;

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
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

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key, size_t hashValue)
    {
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template <class CRef>
    void Add(const CRef& key, size_t hashValue)
    {
        BaseType::Add(this, key, hashValue);
    }
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    void Add(const C& key, const U& value);

    Container mHash;
};


template <class T>
class FixedSizeHash
{
public:
    size_t operator()(const T& key) const
    {
        const unsigned char* data = reinterpret_cast<const unsigned char*>(&key);
        size_t hash = 5381;
        size_t size = sizeof(T);
        do
        {
            const unsigned char byte = data[--size];
            hash = hash * 65599 + byte;
        } while (size);
        return hash;
    }
};

namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{
class Namespace;
}
}

template <class T>
class SPtr
{
    T* pObject;
};

template <class T, int SID>
class AbcMultinameHash
{
public:
    struct Key
    {
        Key(size_t nsInd) : Ind(nsInd), NextIndex(-1) {}

        intptr_t Ind;
        intptr_t NextIndex;
    };

    typedef FixedSizeHash<Key> KeyHash;
    typedef HashNode<Key, T, KeyHash> Node;
    typedef AllocatorLH<Key, SID> Allocator;
    typedef HashsetCachedNodeEntry<Node, typename Node::NodeHashF> Entry;
    typedef HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, Allocator, Entry> Set;

    void Add(size_t nsInd, const T& val);

private:
    Hash<Key, T, KeyHash, Allocator, Node, Entry, Set> Entries;
};

typedef SPtr<Instances::fl::Namespace> NamespacePtr;
typedef AbcMultinameHash<NamespacePtr, 340> NamespaceHash;

// src: PC_PDB_2019 0x142079dd0
template <>
void NamespaceHash::Add(size_t nsInd, const NamespacePtr& val)
{
    const Key key(nsInd);
    const Node::NodeRef e = { &key, &val };
    Entries.mHash.Add(e, KeyHash()(key));
}
}
}
}
}   // namespace f4m_142079dd0

// @f4 0x142079e30
namespace f4m_142079e30 {
void FUN_1420561e0(void* arg0, void* arg1, void* arg2, int64_t count);

void FUN_142079e30(void* arg0, int* countPtr, void* arg2)
{
    int64_t count = *countPtr;
    void* local[2];
    local[0] = countPtr;
    local[1] = arg2;
    FUN_1420561e0(arg0, arg0, local, count);
}
}   // namespace f4m_142079e30

// @f4 0x142079e60
namespace f4m_142079e60 {
// Scaleform::Hash<...>::Add(const C& key, const U& value), key size 4
// src: PC_PDB_2019 0x142079e60
struct Key_142079e60 { char bytes[4]; };
struct Value_142079e60 { void* p; };

// HashNode<C, U, HashF>::NodeRef
struct NodeRef_142079e60
{
    const Key_142079e60* pFirst;
    const Value_142079e60* pSecond;
    NodeRef_142079e60(const Key_142079e60& f, const Value_142079e60& s) : pFirst(&f), pSecond(&s) {}
};

// Scaleform::FixedSizeHash<C>: SDBM hash of the key's bytes
inline unsigned __int64 SDBM_Hash_142079e60(const void* dataIn, unsigned __int64 size)
{
    const unsigned char* data = (const unsigned char*)dataIn;
    unsigned __int64 h = 5381;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (unsigned __int64)data[size];
    }
    return h;
}

struct HashSet_142079e60
{
    void* pTable;
    void FUN_1420563b0(void* pheapAddr, const NodeRef_142079e60& key, unsigned __int64 hashValue); // HashSetBase::add<NodeRef>
};

struct Hash_142079e60
{
    HashSet_142079e60 mHash;
    void FUN_142079e60(const Key_142079e60& key, const Value_142079e60& value);
};

void Hash_142079e60::FUN_142079e60(const Key_142079e60& key, const Value_142079e60& value)
{
    NodeRef_142079e60 e(key, value);
    mHash.FUN_1420563b0(this, e, SDBM_Hash_142079e60(&key, sizeof(Key_142079e60)));
}
}   // namespace f4m_142079e60

// @f4 0x142079eb0
namespace f4m_142079eb0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};

void FUN_142056570(void*, void*, void*, int);

void FUN_142079eb0(void* apArg1, Object* apArg2, void* apArg3)
{
    StackObj20 tmp;
    Object2* value = apArg2->m0;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    FUN_142056570(apArg1, apArg1, &tmp, value->m1c);
}
}   // namespace f4m_142079eb0

// @f4 0x142079ee0
namespace f4m_142079ee0 {
// Scaleform::Hash<...>::Add(const C& key, const U& value), key size 8
// src: PC_PDB_2019 0x142079ee0
struct Key_142079ee0 { char bytes[8]; };
struct Value_142079ee0 { void* p; };

// HashNode<C, U, HashF>::NodeRef
struct NodeRef_142079ee0
{
    const Key_142079ee0* pFirst;
    const Value_142079ee0* pSecond;
    NodeRef_142079ee0(const Key_142079ee0& f, const Value_142079ee0& s) : pFirst(&f), pSecond(&s) {}
};

// Scaleform::FixedSizeHash<C>: SDBM hash of the key's bytes
inline unsigned __int64 SDBM_Hash_142079ee0(const void* dataIn, unsigned __int64 size)
{
    const unsigned char* data = (const unsigned char*)dataIn;
    unsigned __int64 h = 5381;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (unsigned __int64)data[size];
    }
    return h;
}

struct HashSet_142079ee0
{
    void* pTable;
    void FUN_142056700(void* pheapAddr, const NodeRef_142079ee0& key, unsigned __int64 hashValue); // HashSetBase::add<NodeRef>
};

struct Hash_142079ee0
{
    HashSet_142079ee0 mHash;
    void FUN_142079ee0(const Key_142079ee0& key, const Value_142079ee0& value);
};

void Hash_142079ee0::FUN_142079ee0(const Key_142079ee0& key, const Value_142079ee0& value)
{
    NodeRef_142079ee0 e(key, value);
    mHash.FUN_142056700(this, e, SDBM_Hash_142079ee0(&key, sizeof(Key_142079ee0)));
}
}   // namespace f4m_142079ee0

// @f4 0x142079f30
namespace f4m_142079f30 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142056890(void*, void*, void*, void*);

void FUN_142079f30(void* apArg1, Object* apArg2, void* apArg3)
{
    StackObj20 tmp;
    void* value = apArg2->m0;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    FUN_142056890(apArg1, apArg1, &tmp, value);
}
}   // namespace f4m_142079f30

// @f4 0x142079f60
namespace f4m_142079f60 {
// Scaleform::Hash<...>::Add(const C& key, const U& value), key size 16
// src: PC_PDB_2019 0x142079f60
struct Key_142079f60 { char bytes[16]; };
struct Value_142079f60 { void* p; };

// HashNode<C, U, HashF>::NodeRef
struct NodeRef_142079f60
{
    const Key_142079f60* pFirst;
    const Value_142079f60* pSecond;
    NodeRef_142079f60(const Key_142079f60& f, const Value_142079f60& s) : pFirst(&f), pSecond(&s) {}
};

// Scaleform::FixedSizeHash<C>: SDBM hash of the key's bytes
inline unsigned __int64 SDBM_Hash_142079f60(const void* dataIn, unsigned __int64 size)
{
    const unsigned char* data = (const unsigned char*)dataIn;
    unsigned __int64 h = 5381;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (unsigned __int64)data[size];
    }
    return h;
}

struct HashSet_142079f60
{
    void* pTable;
    void FUN_142056c30(void* pheapAddr, const NodeRef_142079f60& key, unsigned __int64 hashValue); // HashSetBase::add<NodeRef>
};

struct Hash_142079f60
{
    HashSet_142079f60 mHash;
    void FUN_142079f60(const Key_142079f60& key, const Value_142079f60& value);
};

void Hash_142079f60::FUN_142079f60(const Key_142079f60& key, const Value_142079f60& value)
{
    NodeRef_142079f60 e(key, value);
    mHash.FUN_142056c30(this, e, SDBM_Hash_142079f60(&key, sizeof(Key_142079f60)));
}
}   // namespace f4m_142079f60

// @f4 0x142079fb0
namespace f4m_142079fb0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
struct Traits {
    char pad[0x1c];
    uint32_t flags : 24;
};
}
}
}
}
typedef Scaleform::GFx::AS3::ClassTraits::Traits Traits;

struct Multiname {
    char pad[0x28];
    int64_t bits : 4;
    char pad2[0x8];
    Traits* traits;
};

struct Key {
    Traits* first;
    Multiname* second;
};

struct NodeRef {
    NodeRef(const Key* k, const void* t) : key(k), traitsRef(t) {}
    const Key* key;
    const void* traitsRef;
};

struct HashSetBase {
    char pad[8];
    void* node;
};

extern "C" void FUN_142056e20(HashSetBase* self, void* node, const NodeRef& ref, uint64_t hash);

void FUN_142079fb0(HashSetBase* self, const Key* key, const void* traitsRef)
{
    uint64_t hash = (uint32_t)key->second->bits
                  ^ (uint32_t)(key->second->traits->flags << 2)
                  ^ (uint32_t)key->first->flags;
    FUN_142056e20(self, self->node, NodeRef(key, traitsRef), hash);
}
}   // namespace f4m_142079fb0
