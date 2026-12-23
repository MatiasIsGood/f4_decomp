// src/f4staging/f4blk_142150000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14215d090
namespace f4m_14215d090 {
// src: PC_PDB_2019 0x14215d090
// Scaleform HashSetBase<AS3::Value>::Add: hashes the value and adds it to the set.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct HashFunctor
    {
        unsigned __int64 FUN_142074ea0(const Value& v) const;   // the value hash (not bound to its name)
        unsigned __int64 operator()(const Value& v) const { return FUN_142074ea0(v); }
    };

    uint8_t data[0x20];
};
}
}

typedef GFx::AS3::Value AS3Value;

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;

        unsigned __int64 GetHash() const { return HashF()(*pFirst); }
    };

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

    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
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
    void Add(void* pmemAddr, const CRef& key);

private:
    template <class K>
    __int64 findIndexAlt(const K& key) const;

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

typedef HashsetCachedEntry<AS3Value, AS3Value::HashFunctor> ValueEntry;

template <>
template <>
void HashSetBase<AS3Value, AS3Value::HashFunctor, AS3Value::HashFunctor, AllocatorGH<AS3Value, 2>, ValueEntry>::Add<AS3Value>(
    void* pmemAddr, const AS3Value& key)
{
    const unsigned __int64 hashValue = AS3Value::HashFunctor()(key);
    add(pmemAddr, key, hashValue);
}
}
}   // namespace f4m_14215d090

// @f4 0x14215d1e0
namespace f4m_14215d1e0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Value;
class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};
template <class T> class SPtr { public: T* pObject; };
namespace Instances { namespace fl { class RegExp; } }
class VM {
public:
    template <class T>
    CheckResult ConstructBuiltinObject(SPtr<T>& pobj, const char* gname, unsigned argc, const Value* argv);
private:
    CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14215d1e0
template <>
CheckResult VM::ConstructBuiltinObject<Instances::fl::RegExp>(SPtr<Instances::fl::RegExp>& pobj, const char* gname, unsigned argc, const Value* argv) {
    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
}
}   // namespace f4m_14215d1e0

// @f4 0x14215d210
namespace f4m_14215d210 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult
{
public:
    uint8_t unknown000;
};

class Value
{
public:
    CheckResult Convert2Int32(long& result) const;
};

}
}
}

void FUN_14215d210(int& output, const Scaleform::GFx::AS3::Value& object)
{
    long converted;
    if (object.Convert2Int32(converted).unknown000 != 0)
        output = converted;
}
}   // namespace f4m_14215d210

// @f4 0x14215d240
namespace f4m_14215d240 {
void FUN_142087060(void*, void*, void*);

void FUN_14215d240(void* apArg1, void* apArg2, void* apArg3)
{
    __int64 tmp;
    FUN_142087060(apArg3, &tmp, apArg2);
}
}   // namespace f4m_14215d240

// @f4 0x14215d260
namespace f4m_14215d260 {
void FUN_142088350(void*, void*, void*);

void FUN_14215d260(void* apArg1, void* apArg2, void* apArg3)
{
    __int64 tmp;
    FUN_142088350(apArg3, &tmp, apArg2);
}
}   // namespace f4m_14215d260

// @f4 0x14215d280
namespace f4m_14215d280 {
void FUN_1420872e0(void*, void*, void*);

void FUN_14215d280(void* apArg1, void* apArg2, void* apArg3)
{
    __int64 tmp;
    FUN_1420872e0(apArg3, &tmp, apArg2);
}
}   // namespace f4m_14215d280

// @f4 0x14215d2a0
namespace f4m_14215d2a0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo DAT_142ee1c10;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_utils { class ByteArray; } }

template <class To, class From>
void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14215d2a0
template <>
void Convert<Instances::fl_utils::ByteArray*, Value>(VM& vm, Instances::fl_utils::ByteArray*& to, const Value& from)
{
    Value r;
    Impl::CoerceInternal(vm, DAT_142ee1c10, r, from);
    to = (Instances::fl_utils::ByteArray*)r.object;
}

}}}
}   // namespace f4m_14215d2a0

// @f4 0x14215d3c0
namespace f4m_14215d3c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
    bool pad10[0x8];
    int m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void FUN_142087920(Object*, void*, void*);
void FUN_1421aca00(void*);

void FUN_14215d3c0(Object2* apArg1, Object* apArg2, void* apArg3)
{
    __int64 tmp;
    if ((((unsigned int)((apArg2->m0 & 0x1f) - 0xc)) <= 3 || (apArg2->m0 & 0x1f) == 0xa) && apArg2->m10 == 0)
    {
        Object5* sub;
        sub = (Object5*)&apArg1->m0->m8->m68;
        ++sub->m18;
        void* value3 = apArg1->m0;
        if (--apArg1->m0->m18 == 0)
        {
            FUN_1421aca00(value3);
        }
        apArg1->m0 = (Object3*)sub;
        return;
    }
    FUN_142087920(apArg2, &tmp, apArg1);
}
}   // namespace f4m_14215d3c0

// @f4 0x14215d430
namespace f4m_14215d430 {
// src: PC_PDB_2019 0x14215d430
// Scaleform::GFx::AS3::Convert<ASString, Value> (Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp): a null object or string
// converts to the null string, anything else through Value::Convert2String.

namespace Scaleform { namespace GFx {

    class ASStringManager;

    // src: Scaleform GFx 4 (ASStringNode)
    class ASStringNode
    {
    public:
        void AddRef() { ++RefCount; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }
        void ReleaseNode();

        const char* pData;              // 00
        ASStringManager* pManager;      // 08
        ASStringNode* pNextAlloc;       // 10
        unsigned int RefCount;          // 18
        unsigned int HashFlags;         // 1C
        unsigned int Size;              // 20
        ASStringNode* pLower;           // 28
    };

    // src: Scaleform GFx 4 (ASStringManager, reduced)
    class ASStringManager
    {
    public:
        char unk00[0x68];
        ASStringNode NullStringNode;    // 68
    };

    // src: Scaleform GFx 4 (ASConstString / ASString)
    class ASConstString
    {
    public:
        ASStringManager* GetManager() const { return pNode->pManager; }

    protected:
        void AssignNode(ASStringNode* pnode)
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        ASStringNode* pNode;    // 00
    };

    class ASString : public ASConstString
    {
    public:
        void SetNull() { AssignNode(&GetManager()->NullStringNode); }
        void SetNode(ASStringNode* pnode) { AssignNode(pnode); }
    };

namespace AS3 {

    class VM;

    // src: Scaleform GFx 4 (AS3::CheckResult)
    class CheckResult
    {
    public:
        CheckResult(bool result) : Result(result) {}

        bool Result;
    };

    // src: Scaleform GFx 4 (AS3::Value, reduced)
    class Value
    {
    public:
        enum KindType
        {
            kString = 10,
            kObject = 12,
            kClass = 13,
            kFunction = 14,
            kThunkFunction = 15
        };

        KindType GetKind() const { return (KindType)(Flags & 0x1f); }
        bool IsString() const { return GetKind() == kString; }
        bool IsObject() const { return (unsigned int)(GetKind() - kObject) <= kThunkFunction - kObject; }
        bool IsNull() const { return (IsObject() || IsString()) && pValue == 0; }

        CheckResult Convert2String(ASString& result) const;

        unsigned int Flags;     // 00
        void* Bonus;            // 08
        void* pValue;           // 10
        void* pValue2;          // 18
    };

    template <typename TO, typename FROM>
    void Convert(VM& vm, TO& to, const FROM& from);

    template <>
    void Convert<ASString, Value>(VM& vm, ASString& to, const Value& from)
    {
        if (from.IsNull())
            to.SetNull();
        else
            from.Convert2String(to);
    }

}
} }
}   // namespace f4m_14215d430

// @f4 0x14215d4a0
namespace f4m_14215d4a0 {
// src: PC_PDB_2019 0x14215d4a0

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    union Extra {
        unsigned long long _storage[1];
    } Bonus;
    union VU {
        unsigned long ul;
        unsigned long long _storage[2];
        VU() {}
        VU(unsigned long v) : ul(v) {}
    } value;
};

template<class T, class U>
void ConvertUnsafe(T& to, const U& from);

template<>
void ConvertUnsafe<Value, unsigned long>(Value& to, const unsigned long& from) {
    unsigned long v = from;
    unsigned long f = to.Flags;
    to.Flags = (f & 0xffffffe3ul) | 3ul;
    Value::VU tmp(v);
    to.value = tmp;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215d4a0

// @f4 0x14215d4d0
namespace f4m_14215d4d0 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct Value
{
    // The value type and its detail bits live in Flags.
    enum
    {
        VUT_Mask    = 0x1B,
        VUT_Number  = 4
    };

    struct Extra
    {
        void*   Ptr;
    };

    union VU
    {
        double  N;
        int     I;
        void*   Ptr;
        struct { double First; double Second; } Pair;
    };

    unsigned long   Flags;
    Extra           Bonus;
    VU              value;
};

template<class T, class U>
void ConvertUnsafe(T& to, const U& from);

// src: PC_PDB_2019 0x14215d4d0
template<>
void ConvertUnsafe<Value, double>(Value& to, const double& from)
{
    Value::VU v;
    v.N = from;
    to.Flags = (to.Flags & ~Value::VUT_Mask) | Value::VUT_Number;
    to.value = v;
}

}}}
}   // namespace f4m_14215d4d0

// @f4 0x14215d500
namespace f4m_14215d500 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14215d500(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14215d500

// @f4 0x14215d550
namespace f4m_14215d550 {
extern void FUN_142081530(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14215d550(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081530((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14215d550

// @f4 0x14215d5a0
namespace f4m_14215d5a0 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14215d5a0(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14215d5a0

// @f4 0x14215d5f0
namespace f4m_14215d5f0 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14215d5f0(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14215d5f0

// @f4 0x14215d640
namespace f4m_14215d640 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14215d640(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14215d640

// @f4 0x14215d690
namespace f4m_14215d690 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14215d690(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14215d690

// @f4 0x14215d6e0
namespace f4m_14215d6e0 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14215d6e0(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14215d6e0

// @f4 0x14215d730
namespace f4m_14215d730 {
struct Payload14215d730_14215d730
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
};

struct Target14215d730_14215d730
{
    uint32_t flags;      
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;      
    uint64_t unk18;      
};

void FUN_14215d730(Target14215d730_14215d730* target, const Payload14215d730_14215d730* payload)
{
    uint8_t first = payload->unk00;

    uint32_t flags = target->flags;
    flags &= 0xffffffe1;
    flags |= 1;
    target->flags = flags;

    uint64_t buffer[2];
    *reinterpret_cast<uint8_t*>(&buffer[0]) = first;

    target->unk10 = buffer[0];
    target->unk18 = buffer[1];
}
}   // namespace f4m_14215d730

// @f4 0x14215d780
namespace f4m_14215d780 {
struct Value_14215d780;

const Value_14215d780& FUN_1420ae1d0();
void FUN_14207dae0(const Value_14215d780* value);
void FUN_14207db50(const Value_14215d780* value);

// A tagged script value: the low five flag bits hold the kind, bit 9 marks a weak reference.
struct Value_14215d780
{
    struct Payload_14215d780
    {
        void* first;
        void* second;
    };

    Value_14215d780(const Value_14215d780& other)
        : flags(other.flags), bonus(other.bonus), payload(other.payload)
    {
        other.AddRef();
    }

    int GetKind() const { return (int)(flags & 0x1f); }
    bool IsWeakRef() const { return ((flags >> 9) & 1) != 0; }

    // Kinds above 9 hold a counted reference.
    void AddRef() const
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                FUN_14207db50(this);
            else
                FUN_14207dae0(this);
        }
    }

    unsigned int flags;
    void* bonus;
    Payload_14215d780 payload;
};

// Returns a copy of the shared undefined value.
Value_14215d780 FUN_14215d780()
{
    return FUN_1420ae1d0();
}
}   // namespace f4m_14215d780

// @f4 0x14215d930
namespace f4m_14215d930 {
namespace Scaleform {
template<class K, class V, class Hash> struct HashNode {
    K First;
    V Second;
    struct NodeHashF;
    struct NodeAltHashF {
        size_t operator()(const K& key) const { return Hash()(key); }
    };
    bool operator==(const K& key) const { return First == key; }
};

template<class T, int Stat> struct AllocatorLH;
template<class Node, class Hash> class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template<class Node, class Hash, class AltHash, class Alloc, class Entry>
class HashSetBase {
    struct TableType {
        size_t EntryCount, SizeMask;
        Entry Entries[1];
    };
    TableType* pTable;

    template<class K> intptr_t findIndexAlt(const K& key) const {
        if (!pTable)
            return -1;
        const size_t bucket = AltHash()(key) & pTable->SizeMask;
        intptr_t index = bucket;
        const Entry* entry = &pTable->Entries[index];
        if (entry->NextInChain != -2 && entry->HashValue == bucket) {
            for (;;) {
                if (entry->HashValue == bucket && entry->Value == key)
                    return index;
                index = entry->NextInChain;
                if (index == -1)
                    break;
                entry = &pTable->Entries[index];
            }
        }
        return -1;
    }
public:
    struct ConstIterator {
        const HashSetBase* pHash;
        intptr_t Index;
        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const HashSetBase* set, intptr_t i) : pHash(set), Index(i) {}
        ConstIterator& operator=(const ConstIterator& rhs) {
            pHash = rhs.pHash;
            Index = rhs.Index;
            return *this;
        }
    };
    struct Iterator : ConstIterator {
        Iterator() {}
        Iterator(const HashSetBase* set, intptr_t i) : ConstIterator(set, i) {}
    };

    // src: PC_PDB_2019 0x14215d930
    template<class K> ConstIterator FindAlt(const K& key) const {
        const intptr_t index = findIndexAlt(key);
        // Q14: Assign the iterator on both paths before returning its const view.
        Iterator it;
        if (index < 0)
            it = Iterator();
        else
            it = Iterator(this, index);
        return it;
    }
};

namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount, HashFlags, Size;
};
class ASConstString {
protected:
    ASStringNode* pNode;
public:
    unsigned GetHashCode() const { return pNode->HashFlags & 0xffffff; }
    bool operator==(const ASConstString& other) const { return pNode == other.pNode; }
};
class ASString : public ASConstString {};

namespace AS3 {
class Value {
    unsigned long Flags;
    struct Extra { void* pWeakProxy; } Bonus;
    struct VU { uintptr_t first, second; } value;
};
class Object {
public:
    struct DynAttrsKey {
        unsigned long Flags;
        ASString Name;
        bool operator==(const DynAttrsKey& other) const { return Name == other.Name; }
        struct HashFunctor {
            size_t operator()(const DynAttrsKey& key) const { return key.Name.GetHashCode(); }
        };
    };
};
}}

typedef GFx::AS3::Object::DynAttrsKey Key;
typedef HashNode<Key, GFx::AS3::Value, Key::HashFunctor> Node;
typedef HashSetBase<Node, Node::NodeHashF, Node::NodeAltHashF, AllocatorLH<Key, 2>,
                    HashsetCachedNodeEntry<Node, Node::NodeHashF> > DynAttrsSet;
template DynAttrsSet::ConstIterator DynAttrsSet::FindAlt<Key>(const Key&) const;
}
}   // namespace f4m_14215d930

// @f4 0x14215d9b0
namespace f4m_14215d9b0 {
void FUN_14215d9b0(void* unused, void** slot, void (*callback)())
{
    if (*slot != 0)
        callback();
}
}   // namespace f4m_14215d9b0

// @f4 0x14215d9c0
namespace f4m_14215d9c0 {
void FUN_14215d9c0(void* unused, void** slot, void (*callback)())
{
    if (*slot != 0)
        callback();
}
}   // namespace f4m_14215d9c0

// @f4 0x14215d9d0
namespace f4m_14215d9d0 {
void FUN_14215d9d0(void* unused, void** slot, void (*callback)())
{
    if (*slot != 0)
        callback();
}
}   // namespace f4m_14215d9d0

// @f4 0x14215d9e0
namespace f4m_14215d9e0 {
void FUN_14215d9e0(void* unused, void** slot, void (*callback)())
{
    if (*slot != 0)
        callback();
}
}   // namespace f4m_14215d9e0

// @f4 0x14215d9f0
namespace f4m_14215d9f0 {
void FUN_14215d9f0(void* unused, void** slot, void (*callback)())
{
    if (*slot != 0)
        callback();
}
}   // namespace f4m_14215d9f0

// @f4 0x14215da00
namespace f4m_14215da00 {
void FUN_14215da00(void* unused, void** slot, void (*callback)())
{
    if (*slot != 0)
        callback();
}
}   // namespace f4m_14215da00

// @f4 0x14215da10
namespace f4m_14215da10 {
void FUN_14215da10(void* unused, void** slot, void (*callback)())
{
    if (*slot != 0)
        callback();
}
}   // namespace f4m_14215da10

// @f4 0x14215dbb0
namespace f4m_14215dbb0 {
// src: PC_PDB_2019 0x14215dbb0 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSetBase<GFx::AS3::Value, Value::HashFunctor, ...>::Get<Value>(const Value&) (symbols file)

// Scaleform::GFx::AS3::Value
class Value14215dbb0
{
public:
    uint8_t data[0x20];
};

// Scaleform::GFx::AS3::Value::HashFunctor
struct HashFunctor14215dbb0
{
    // operator()(const Value&) const
    uint64_t FUN_142074ea0(const Value14215dbb0& v) const;
};

// Scaleform::HashsetCachedEntry<Value, Value::HashFunctor>
struct Entry14215dbb0
{
    int64_t NextInChain;
    uint64_t HashValue;
    Value14215dbb0 Value;
};

// Scaleform::HashSetBase<Value, Value::HashFunctor, Value::HashFunctor, AllocatorGH<Value, 2>, HashsetCachedEntry<Value, Value::HashFunctor> >
class HashSet14215dbb0
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    // findIndexCore<Value>(const Value&, UPInt) const
    int64_t FUN_142162240(const Value14215dbb0& key, uint64_t hashValue) const;

    int64_t findIndex(const Value14215dbb0& key) const
    {
        if (pTable == 0) {
            return -1;
        }
        uint64_t hashValue = HashFunctor14215dbb0().FUN_142074ea0(key) & pTable->SizeMask;
        return FUN_142162240(key, hashValue);
    }

    Entry14215dbb0& E(uint64_t index) { return ((Entry14215dbb0*)(pTable + 1))[index]; }

    Value14215dbb0* FUN_14215dbb0(const Value14215dbb0& key);

    TableType* pTable;
};

Value14215dbb0* HashSet14215dbb0::FUN_14215dbb0(const Value14215dbb0& key)
{
    int64_t index = findIndex(key);
    if (index >= 0) {
        return &E(index).Value;
    }
    return 0;
}
}   // namespace f4m_14215dbb0

// @f4 0x14215dc20
namespace f4m_14215dc20 {
// src: PC_PDB_2019 0x14215dc20
// Scaleform HashSetBase<HashNode<ConstStringKey, const ClassInfo*>>::GetAlt (const): hashes the key string
// (Bernstein hash) and returns the matching class-info node, or null when the table is empty or the key is absent.

namespace Scaleform
{
class String
{
public:
    static unsigned __int64 BernsteinHashFunction(const void* pdataIn, unsigned __int64 size,
                                                  unsigned __int64 seed = 5381);
};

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
    const char* pStr;
};

class ConstStringHashFn
{
public:
    unsigned __int64 operator()(const ConstStringKey& key) const
    {
        return String::BernsteinHashFunction(key.pStr, strlen(key.pStr));
    }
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
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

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

    template <class K>
    const C* GetAlt(const K& key) const;

private:
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

typedef GFx::AS3::Instances::fl::ConstStringKey ClassKey;
typedef HashNode<ClassKey, const GFx::AS3::ClassInfo*, GFx::AS3::Instances::fl::ConstStringHashFn> ClassNode;
typedef HashsetCachedNodeEntry<ClassNode, ClassNode::NodeHashF> ClassEntry;

template <>
template <>
const ClassNode* HashSetBase<ClassNode, ClassNode::NodeHashF, ClassNode::NodeAltHashF, AllocatorGH<ClassKey, 328>,
                             ClassEntry>::GetAlt<ClassKey>(const ClassKey& key) const
{
    if (pTable)
    {
        const unsigned __int64 hashValue = ClassNode::NodeAltHashF()(key);
        const TableType* ptable = pTable;
        __int64 index = findIndexCore(key, hashValue & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const ClassEntry*>(ptable + 1)[index].Value;
    }
    return 0;
}
}
}   // namespace f4m_14215dc20

// @f4 0x14215dca0
namespace f4m_14215dca0 {
// src: PC_PDB_2019 0x14215dca0
// Scaleform HashSetBase<HashNode<Object::DynAttrsKey, Value>>::GetAlt (const): finds a dynamic attribute by name (cached
// string hash) in the object's attribute table and returns its node, or null when it is not there.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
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
    unsigned __int64 GetHash() const { return pNode->HashFlags & 0x00FFFFFF; }
    bool operator==(const ASString& str) const { return pNode == str.pNode; }

    ASStringNode* pNode;
};

namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};

class Object
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
            unsigned __int64 operator()(const DynAttrsKey& key) const { return key.Name.GetHash(); }
        };

        bool operator==(const DynAttrsKey& other) const { return Name == other.Name; }

        unsigned int Flags;
        ASString Name;
    };
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    template <class K>
    bool operator==(const K& key) const
    {
        return First == key;
    }

    C First;
    U Second;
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

    template <class K>
    C* GetAlt(const K& key);

    template <class K>
    const C* GetAlt(const K& key) const;

private:
    Entry& E(unsigned __int64 index) const { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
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

typedef GFx::AS3::Object::DynAttrsKey AttrKey;
typedef HashNode<AttrKey, GFx::AS3::Value, AttrKey::HashFunctor> AttrNode;
typedef HashsetCachedNodeEntry<AttrNode, AttrNode::NodeHashF> AttrEntry;

template <>
template <>
const AttrNode* HashSetBase<AttrNode, AttrNode::NodeHashF, AttrNode::NodeAltHashF, AllocatorLH<AttrKey, 2>,
                      AttrEntry>::GetAlt<AttrKey>(const AttrKey& key) const
{
    __int64 index = findIndexAlt(key);
    if (index >= 0)
        return &E(index).Value;
    return 0;
}
}
}   // namespace f4m_14215dca0

// @f4 0x14215dd10
namespace f4m_14215dd10 {
// src: PC_PDB_2019 0x14215dd10

namespace Scaleform {

template <class T, int SID = 2>
struct AllocatorLH {};

template <class C, class HashF>
class HashsetEntry {
public:
    __int64 NextInChain;
    C Value;
};

namespace GFx {

typedef struct {
    char pad[0x1c];
    unsigned int HashFlags;
} ASStringNode;

typedef struct {
    ASStringNode* pNode;
} ASString;

namespace AS3 {

namespace Instances {
namespace fl {
class Namespace;
}
}

namespace Abc {
enum NamespaceKind : unsigned int {
    NS_Public = 0
};
}

struct NamespaceKey {
    Abc::NamespaceKind Kind;
    ASString URI;
};

namespace NamespaceInstanceFactory {
class NamespaceHashFunc {
public:
    inline size_t operator()(const NamespaceKey& key) const {
        return ((key.URI.pNode->HashFlags & 0xffffff) << 2) ^ (size_t)key.Kind;
    }
};
} // namespace NamespaceInstanceFactory

} // namespace AS3
} // namespace GFx

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    typedef struct {
        size_t EntryCount;
        size_t SizeMask;
        Entry Entries[1];
    } TableType;

    TableType* pTable;

    template <class K>
    bool GetAlt(const K& key, C* pval) const;

private:
    template <class K>
    __int64 findIndexCore(const K& key, size_t hashValue) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
bool HashSetBase<C, HashF, AltHashF, Allocator, Entry>::GetAlt(const K& key, C* pval) const
{
    TableType* const tbl = pTable;
    if (tbl)
    {
        size_t hash = AltHashF()(key);
        hash &= tbl->SizeMask;
        __int64 index = findIndexCore(key, hash);
        if (index >= 0)
        {
            if (pval)
                *pval = tbl->Entries[index].Value;
            return true;
        }
    }
    return false;
}

} // namespace Scaleform

typedef Scaleform::GFx::AS3::Instances::fl::Namespace* NamespacePtr;
typedef Scaleform::GFx::AS3::NamespaceInstanceFactory::NamespaceHashFunc NSHashFunc;

template bool Scaleform::HashSetBase<
    NamespacePtr,
    NSHashFunc,
    NSHashFunc,
    Scaleform::AllocatorLH<NamespacePtr, 2>,
    Scaleform::HashsetEntry<NamespacePtr, NSHashFunc>
>::GetAlt<Scaleform::GFx::AS3::NamespaceKey>(
    Scaleform::GFx::AS3::NamespaceKey const&,
    NamespacePtr*
) const;
}   // namespace f4m_14215dd10

// @f4 0x14215dd80
namespace f4m_14215dd80 {
namespace Scaleform {
namespace GFx { namespace AS3 { class Value { public: uint32_t Flags; void* Bonus; void* v[2]; }; } }
template <class T> class FixedSizeHash {};
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {};
    struct NodeAltHashF {};
};
template <class C, int SID> struct AllocatorDH {};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
    template <class K> const C* GetAlt(const K& key) const {
        intptr_t index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template <class K> intptr_t findIndexAlt(const K& key) const;
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
}

using namespace Scaleform;
typedef HashNode<unsigned __int64, GFx::AS3::Value, FixedSizeHash<unsigned __int64> > VNode;
typedef HashSetBase<VNode, VNode::NodeHashF, VNode::NodeAltHashF, AllocatorDH<VNode, 2>, HashsetCachedNodeEntry<VNode, VNode::NodeHashF> > VHash;

// src: PC_PDB_2019 0x14215dd80
template const VNode* VHash::GetAlt<unsigned __int64>(const unsigned __int64& key) const;
}   // namespace f4m_14215dd80

// @f4 0x14215dde0
namespace f4m_14215dde0 {
struct Value_14215d780;

struct Value_14215dde0;

const Value_14215dde0& FUN_1420a95a0();
void FUN_14207dae0(const Value_14215d780*);
void FUN_14207db50(const Value_14215d780*);

// A tagged script value: the low five flag bits hold the kind, bit 9 marks a weak reference.
struct Value_14215dde0
{
    struct Payload_14215dde0
    {
        void* first;
        void* second;
    };

    Value_14215dde0(const Value_14215dde0& other)
        : flags(other.flags), bonus(other.bonus), payload(other.payload)
    {
        other.AddRef();
    }

    int GetKind() const { return (int)(flags & 0x1f); }
    bool IsWeakRef() const { return ((flags >> 9) & 1) != 0; }

    // Kinds above 9 hold a counted reference.
    void AddRef() const
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                FUN_14207db50(reinterpret_cast<const Value_14215d780*>(this));
            else
                FUN_14207dae0(reinterpret_cast<const Value_14215d780*>(this));
        }
    }

    unsigned int flags;
    void* bonus;
    Payload_14215dde0 payload;
};

// Returns a copy of the shared undefined value.
Value_14215dde0 FUN_14215dde0()
{
    return FUN_1420a95a0();
}
}   // namespace f4m_14215dde0

// @f4 0x14215de40
namespace f4m_14215de40 {
// src: PC_PDB_2019 0x14215de40 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetUndefined() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value FUN_14215de40()
{
    return Value(Value::GetUndefined());
}
}   // namespace f4m_14215de40

// @f4 0x14215dea0
namespace f4m_14215dea0 {
// src: PC_PDB_2019 0x14215dea0 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetNull() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value FUN_14215dea0()
{
    return Value(Value::GetNull());
}
}   // namespace f4m_14215dea0

// @f4 0x14215df00
namespace f4m_14215df00 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class StringManager;
			namespace Instances { namespace fl { class Array; } }

			class Value
			{
			public:
				Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
				{
					uint32_t f = other.Flags;
					if (static_cast<int32_t>(f & 0x1F) > 9) {
						if (other.IsWeakRef())
							other.AddRefWeakRef();
						else
							other.AddRefInternal();
					}
				}

				static const Value& GetUndefined();

				int8_t GetKind() const { return static_cast<int8_t>(Flags & 0x1F); }
				static bool IsRefCounted(int8_t kind) { return kind > 9; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

				struct VU { void* first; void* second; };

				uint32_t Flags;  // 00
				void* Bonus;     // 08
				VU value;        // 10

			private:
				void AddRefWeakRef() const;
				void AddRefInternal() const;
			};

			namespace Impl
			{
				template <class T, size_t N, size_t M, class R> Value GetMethodDefArg(StringManager& sm);

				// src: PC_PDB_2019 0x14215df00
				template <>
				Value GetMethodDefArg<Instances::fl::Array, 17, 0, const Value&>(StringManager&)
				{
					return Value::GetUndefined();
				}
			}
		}
	}
}
}   // namespace f4m_14215df00

// @f4 0x14215df60
namespace f4m_14215df60 {
// src: PC_PDB_2019 0x14215df60 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetNull() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value FUN_14215df60()
{
    return Value(Value::GetNull());
}
}   // namespace f4m_14215df60

// @f4 0x14215dfc0
namespace f4m_14215dfc0 {
// src: PC_PDB_2019 0x14215dfc0 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetUndefined() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value FUN_14215dfc0()
{
    return Value(Value::GetUndefined());
}
}   // namespace f4m_14215dfc0
