// src/f4staging/f4blk_142160000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142162060
namespace f4m_142162060 {
// src: PC_PDB_2019 0x142162060
// Scaleform HashSetBase<HashNode<ConstStringKey, const ClassInfo*>>::findIndexCore<ConstStringKey>: walks the
// natural bucket chain (cached hashes) and returns the index of the entry whose name equals the key, or -1.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ClassInfo;

namespace Instances
{
namespace fl
{
struct ConstStringKey
{
    bool operator==(const ConstStringKey& other) const { return strcmp(pStr, other.pStr) == 0; }

    const char* pStr;
};

class ConstStringHashFn
{
};
}
}
}
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    bool operator==(const C& key) const { return First == key; }
    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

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

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef GFx::AS3::Instances::fl::ConstStringKey ClassKey;
typedef HashNode<ClassKey, const GFx::AS3::ClassInfo*, GFx::AS3::Instances::fl::ConstStringHashFn> ClassNode;
typedef HashsetCachedNodeEntry<ClassNode, ClassNode::NodeHashF> ClassEntry;

template <>
template <>
__int64 HashSetBase<ClassNode, ClassNode::NodeHashF, ClassNode::NodeAltHashF, AllocatorGH<ClassKey, 328>,
                    ClassEntry>::findIndexCore<ClassKey>(const ClassKey& key, unsigned __int64 hashValue) const
{
    unsigned __int64 index = hashValue;
    const ClassEntry* e = &E(index);
    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
        return -1;
    for (;;)
    {
        if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
            return index;
        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}
}   // namespace f4m_142162060

// @f4 0x1421620f0
namespace f4m_1421620f0 {
// src: PDB 1.10.155 - Scaleform string intern node
struct ASStringNode
{
    char pad[0x18];
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Instances::fl::Namespace
struct NamespaceObject
{
    char pad0[0x28];
    __int64 Kind : 4;
    unsigned __int64 IsInterface : 1;
    void* VMRef;
    ASStringNode* UriNode;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::NamespaceKey
struct NamespaceKey
{
    unsigned int Kind;
    char pad4[4];
    ASStringNode* UriNode;
};

// Hash of a namespace object: its kind mixed with the URI string's hash flags.
static __forceinline unsigned __int64 NamespaceHash(const NamespaceObject* ns, unsigned __int64 sizeMask)
{
    return (((unsigned __int64)(unsigned int)ns->Kind) ^
            ((unsigned __int64)((ns->UriNode->HashFlags & 0xFFFFFFu) << 2))) & sizeMask;
}

struct TableEntry
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct TableHeader
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
    TableEntry Entries[1];
};

struct NamespaceSet
{
    TableHeader* pTable;
};

// FUN_1421620f0: find the index of the namespace matching the key.
unsigned __int64 FUN_1421620f0(NamespaceSet* pSet, const NamespaceKey* key, unsigned __int64 hashValue)
{
    TableHeader* pTable = pSet->pTable;
    unsigned __int64 entryCount = hashValue;
    TableEntry* entry = &pTable->Entries[hashValue];

    if (entry->EntryCount == (unsigned __int64)-2 ||
        NamespaceHash((NamespaceObject*)entry->SizeMask, pTable->SizeMask) != hashValue)
        return (unsigned __int64)-1;

    while (NamespaceHash((NamespaceObject*)entry->SizeMask, pTable->SizeMask) != hashValue ||
           (int)((NamespaceObject*)entry->SizeMask)->Kind != (int)key->Kind ||
           ((NamespaceObject*)entry->SizeMask)->UriNode != key->UriNode)
    {
        entryCount = entry->EntryCount;
        if (entryCount == (unsigned __int64)-1)
            return (unsigned __int64)-1;
        entry = &pTable->Entries[entryCount];
    }

    return entryCount;
}
}   // namespace f4m_1421620f0

// @f4 0x142162240
namespace f4m_142162240 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned __int64 Flags;
    unsigned __int64 Bonus;
    unsigned __int64 Data[2];
};

bool StrictEqual(const Value& a, const Value& b);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

struct CachedEntry {
    __int64 Next;
    unsigned __int64 Hash;
    Scaleform::GFx::AS3::Value Value;
};

struct HashSetTable {
    unsigned char Reserved[0x10];
    CachedEntry Entries[1];
};

struct HashSet {
    HashSetTable* pTable;

    // src: PC_PDB_2019 0x142162240
    __int64 FindIndexCore(const Scaleform::GFx::AS3::Value& key, unsigned __int64 hashValue) const;
};

__int64 HashSet::FindIndexCore(const Scaleform::GFx::AS3::Value& key, unsigned __int64 hashValue) const
{
    __int64 index = (__int64)hashValue;
    const CachedEntry* entry = &pTable->Entries[index];

    if (entry->Next == -2)
        return -1;
    if (entry->Hash != hashValue)
        return -1;

    for (;;) {
        if (entry->Hash == hashValue && Scaleform::GFx::AS3::StrictEqual(entry->Value, key))
            return index;
        index = entry->Next;
        if (index == -1)
            return -1;
        entry = &pTable->Entries[index];
    }
}
}   // namespace f4m_142162240

// @f4 0x1421628c0
namespace f4m_1421628c0 {
void FUN_142087060(void*, void*, void*, void*);

void* FUN_1421628c0(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    __int64 tmp;
    FUN_142087060(apArg4, &tmp, apArg3, apArg4);
    return apArg1;
}
}   // namespace f4m_1421628c0

// @f4 0x1421628e0
namespace f4m_1421628e0 {
void FUN_142088350(void*, void*, void*, void*);

void* FUN_1421628e0(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    __int64 tmp;
    FUN_142088350(apArg4, &tmp, apArg3, apArg4);
    return apArg1;
}
}   // namespace f4m_1421628e0

// @f4 0x142162900
namespace f4m_142162900 {
void FUN_1420872e0(void*, void*, void*, void*);

void* FUN_142162900(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    __int64 tmp;
    FUN_1420872e0(apArg4, &tmp, apArg3, apArg4);
    return apArg1;
}
}   // namespace f4m_142162900

// @f4 0x142162aa0
namespace f4m_142162aa0 {
struct StringManager;

struct ASStringNode {
    char pad0[8];
    StringManager* pManager;
    char pad1[8];
    int RefCount;
};

struct StringManager {
    char pad[0x68];
    ASStringNode EmptyString;
};

struct ASString {
    ASStringNode* pNode;
};

struct Value {
    unsigned int Flags;
    char pad0[8];
    void* value;
};

struct Coerce {
    char unused;
};

struct VM {
    char unused;
};

extern "C" void FUN_1421aca00(ASStringNode* node);
extern "C" void FUN_142087920(const Value* from, ASString* out);

extern "C" Coerce* FUN_142162aa0(Coerce* self, VM& vm, ASString& to, const Value& from)
{
    Coerce* pThis = self;
    unsigned int flags = from.Flags & 0x1f;
    if (((flags - 12) <= 3) || flags == 10) {
        if (from.value == 0) {
            ASStringNode* pOld = to.pNode;
            ASStringNode* pNew = &pOld->pManager->EmptyString;
            ++pNew->RefCount;
            ASStringNode* pVictim = to.pNode;
            if (--pVictim->RefCount == 0)
                FUN_1421aca00(pVictim);
            to.pNode = pNew;
            return pThis;
        }
    }
    ASString result;
    FUN_142087920(&from, &result);
    return pThis;
}
}   // namespace f4m_142162aa0

// @f4 0x142162b30
namespace f4m_142162b30 {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    bool ok;
};

class Value
{
public:
    CheckResult Convert2Int32(long& v) const;
    char data[0x20];
};

namespace Impl {

template <class From, class To>
struct Convert
{
    Convert(To& to, const From& from);
};

// src: PC_PDB_2019 0x142162b30
template <>
Convert<Value, int>::Convert(int& to, const Value& from)
{
    long v;
    if (from.Convert2Int32(v).ok)
        to = v;
}

}}}}
}   // namespace f4m_142162b30

// @f4 0x142162b70
namespace f4m_142162b70 {
namespace Scaleform
{
namespace GFx
{

class ASConstString
{
public:
    void* m0;
    void* m8;
    int m10;
};

class ASString_162b70 : public ASConstString
{
};

namespace AS3
{

class Value_162b70
{
public:
    unsigned long Flags;
    uint8_t pad08[8];
    void* value;
};

class CheckResult_162b70
{
public:
    uint8_t data[8];
};

namespace Impl
{

template <class A, class B>
class Convert;

template <>
class Convert<Scaleform::GFx::AS3::Value_162b70, Scaleform::GFx::ASString_162b70>
{
public:
    Convert(Scaleform::GFx::ASString_162b70& to, Scaleform::GFx::AS3::Value_162b70 const& from);
};

struct ASStringNode_162b70
{
    uint8_t pad0[0x18];
    int refCount;
};

struct ASStringHolder
{
    void* m0;
    void* m8;
};

extern "C" void FUN_1421aca00(ASStringNode_162b70*);
extern "C" CheckResult_162b70 FUN_142087920(Scaleform::GFx::AS3::Value_162b70 const*, CheckResult_162b70*, Scaleform::GFx::ASString_162b70&);

// src: PC_PDB_2019 0x142162b70
Convert<Scaleform::GFx::AS3::Value_162b70, Scaleform::GFx::ASString_162b70>::Convert(Scaleform::GFx::ASString_162b70& to, Scaleform::GFx::AS3::Value_162b70 const& from)
{
    unsigned int kind = (unsigned int)from.Flags & 0x1f;
    if ((kind - 0xc) <= 3 || kind == 0xa)
    {
        if (from.value == 0)
        {
            ASStringNode_162b70* node = (ASStringNode_162b70*)((ASStringHolder*)to.m0)->m8;
            node = (ASStringNode_162b70*)((uint8_t*)node + 0x68);
            ++node->refCount;
            ASStringNode_162b70* oldNode = (ASStringNode_162b70*)to.m0;
            if (--oldNode->refCount == 0)
            {
                FUN_1421aca00(oldNode);
            }
            to.m0 = node;
            return;
        }
    }
    CheckResult_162b70 result;
    FUN_142087920(&from, &result, to);
}

}
}
}
}
}   // namespace f4m_142162b70

// @f4 0x142162c00
namespace f4m_142162c00 {
// src: PC_PDB_2019 0x142162c00
// Scaleform AS3 ConvertUnsafe<unsigned long, Value>: stores the uint into the value (kind set to uint, the value
// union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    enum
    {
        kUInt = 3,
        kKindMask = 0x1f
    };

    struct VU
    {
        unsigned long V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(unsigned long v)
    {
        SetKind(kUInt);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

namespace Impl
{
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, const From& from);
};

template <>
ConvertUnsafe<unsigned long, Value>::ConvertUnsafe(Value& to, const unsigned long& from)
{
    to.AssignUnsafe(from);
}
}
}
}
}
}   // namespace f4m_142162c00

// @f4 0x142162c30
namespace f4m_142162c30 {
// src: PC_PDB_2019 0x142162c30
// Scaleform AS3 ConvertUnsafe<double, Value>: stores the value (kind set, the value union copied whole from a
// temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    enum
    {
        kThisKind = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

namespace Impl
{
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, const From& from);
};

template <>
ConvertUnsafe<double, Value>::ConvertUnsafe(Value& to, const double& from)
{
    to.AssignUnsafe(from);
}
}
}
}
}
}   // namespace f4m_142162c30

// @f4 0x142162cd0
namespace f4m_142162cd0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void* FUN_142081530(void*, void*);
void* FUN_1420c6790(void*);

void* FUN_142162cd0(void* apArg1, void* apArg2, Object* apArg3)
{
    FUN_142081530(apArg2, apArg3->m0);
    if (apArg3->m0 != 0)
    {
        if ((((unsigned __int64)apArg3->m0) & 1) != 0)
        {
            apArg3->m0 = (Object2*)((uint8_t*)apArg3->m0 - 1);
            return apArg1;
        }
        if ((apArg3->m0->m20 & 0x3fffff) != 0)
        {
            void* value3 = apArg3->m0;
            apArg3->m0->m20 = apArg3->m0->m20 - 1;
            FUN_1420c6790(value3);
        }
    }
    return apArg1;
}
}   // namespace f4m_142162cd0

// @f4 0x142162db0
namespace f4m_142162db0 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl { class Object; } }
template <class T> class SPtr;
template <int N>
class RefCountBaseGC
{
public:
    uint32_t RefCount;
private:
    friend class Instances::fl::Object;
    void ReleaseInternal() const throw();
};

class Object : public RefCountBaseGC<328>
{
public:
    char pad[0x20 - 4];
    uint32_t refCountFlags;             // 0x20
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
public:
    void Release() const
    {
        uint32_t c = refCountFlags;
        if (c & 0x3FFFFF)
        {
            const_cast<Object*>(this)->refCountFlags = c - 1;
            ReleaseInternal();
        }
    }
};
}}

template <class T>
class SPtr
{
public:
    SPtr(const SPtr<T>& other);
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

class Value
{
public:
    void AssignUnsafe(AS3::Object* obj) throw();
    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

namespace Impl {

template <class T, class V> class ConvertUnsafe;

template <>
class ConvertUnsafe<SPtr<Instances::fl::Object>, Value>
{
public:
    ConvertUnsafe(Value& to, SPtr<Instances::fl::Object> from);
};

// src: PC_PDB_2019 0x142162db0
ConvertUnsafe<SPtr<Instances::fl::Object>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl::Object> from)
{
    to.AssignUnsafe(from.pObject);
}

}
}}}
}   // namespace f4m_142162db0

// @f4 0x142162f70
namespace f4m_142162f70 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    enum KindType { kBoolean = 1 };
    enum { kKindMask = 0x1f };

    union VU
    {
        bool BValue;
        double NValue;
        void* VObj[2];
    };

    void PickUnsafe(bool v)
    {
        Flags = (Flags & ~kKindMask) | kBoolean;
        VU t;
        t.BValue = v;
        value = t;
    }

    unsigned long Flags;
    void* Bonus;
    VU value;
};

namespace Impl {

template <class T, class V> class ConvertUnsafe;

template <>
class ConvertUnsafe<bool, Value>
{
public:
    ConvertUnsafe(Value& to, const bool& from);
};

// src: PC_PDB_2019 0x142162f70
ConvertUnsafe<bool, Value>::ConvertUnsafe(Value& to, const bool& from)
{
    to.PickUnsafe(from);
}

}
}}}
}   // namespace f4m_142162f70

// @f4 0x142162fb0
namespace f4m_142162fb0 {
struct Value_142162fb0
{
    uint32_t flags;      
    uint32_t unk04;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
};

void FUN_14207db50(Value_142162fb0* value);
void FUN_14207dae0(Value_142162fb0* value);

Value_142162fb0* FUN_142162fb0(Value_142162fb0* dest, Value_142162fb0* src)
{
    dest->flags = src->flags;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;
    dest->unk18 = src->unk18;

    uint32_t flags = src->flags;
    if ((int)(flags & 0x1F) > 9)
    {
        uint32_t shifted = flags >> 9;
        if ((uint8_t)shifted & 1)
            FUN_14207db50(src);
        else
            FUN_14207dae0(src);
    }

    return dest;
}
}   // namespace f4m_142162fb0
