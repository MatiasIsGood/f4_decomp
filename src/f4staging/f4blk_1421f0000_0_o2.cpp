// src/f4staging/f4blk_1421f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1421f0090
namespace f4m_1421f0090 {
namespace Scaleform
{

class String
{
public:
    struct NoCaseHashFunctor
    {
        size_t operator()(const String& key) const
        {
            return static_cast<size_t>(key.HeapTypeBits);
        }
    };

    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

    const char* ToCStr() const { return GetData()->Data; }

    bool operator==(const String& other) const
    {
        return strcmp(ToCStr(), other.ToCStr()) == 0;
    }

private:
    uintptr_t HeapTypeBits;
};

class StringLH : public String
{
};

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashsetCachedEntry<String, String::NoCaseHashFunctor> StringEntry;
typedef HashSetBase<String, String::NoCaseHashFunctor, String::NoCaseHashFunctor,
                    AllocatorGH<String, 2>, StringEntry> StringHashSet;

// src: PC_PDB_2019 0x1421f0090
template <>
template <>
intptr_t StringHashSet::findIndexCore<StringLH>(const StringLH& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const StringEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != StringEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value == key)
                return index;

            index = entry->NextInChain;
            if (index == StringEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return StringEntry::EndOfChain;
}
}
}   // namespace f4m_1421f0090

// @f4 0x1421f0210
namespace f4m_1421f0210 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void FUN_1421f6840(Object*, void*, void*);

void* FUN_1421f0210(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = apArg2->m18;
    FUN_1421f6840(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1421f0210

// @f4 0x1421f0270
namespace f4m_1421f0270 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void FUN_1421f6840(Object*, void*, void*);

void* FUN_1421f0270(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = apArg2->m18;
    FUN_1421f6840(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1421f0270

// @f4 0x1421f0450
namespace f4m_1421f0450 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void FUN_1421f6840(Object*, void*, void*);

void* FUN_1421f0450(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = apArg2->m18;
    FUN_1421f6840(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1421f0450

// @f4 0x1421f05f0
namespace f4m_1421f05f0 {
typedef void (*Callback1V)(uint64_t);

uint64_t * FUN_1421f05f0(uint64_t *argument1,uint64_t *argument2)
{
  int64_t value1;

  *argument1 = *argument2;
  value1 = argument2[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  argument1[1] = argument2[1];
  return argument1;
}
}   // namespace f4m_1421f05f0

// @f4 0x1421f0630
namespace f4m_1421f0630 {
typedef void (*Callback1V)(uint64_t);

uint64_t * FUN_1421f0630(uint64_t *argument1,uint64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  *argument1 = *(uint64_t *)*argument2;
  value1 = (int64_t *)argument2[1];
  value2 = *value1;
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8)))((uint64_t)(value2 + 0x10));
  }
  argument1[1] = *value1;
  return argument1;
}
}   // namespace f4m_1421f0630

// @f4 0x1421f0680
namespace f4m_1421f0680 {
extern void FUN_1421281b0(void);

uint32_t * FUN_1421f0680(uint32_t *argument1,uint32_t *argument2)
{
  int value1;
  int64_t value2;

  *argument1 = *argument2;
  value1 = argument2[2];
  argument1[2] = value1;
  value2 = *(int64_t *)(argument2 + 4);
  *(int64_t *)(argument1 + 4) = value2;
  if ((value1 == 0) && (value2 != 0)) {
    FUN_1421281b0();
  }
  return argument1;
}
}   // namespace f4m_1421f0680

// @f4 0x1421f06c0
namespace f4m_1421f06c0 {
extern void FUN_1421281b0(void);

uint32_t * FUN_1421f06c0(uint32_t *argument1,uint64_t *argument2)
{
  int value1;
  int *value2;
  int64_t value3;

  *argument1 = *(uint32_t *)*argument2;
  value2 = (int *)argument2[1];
  value1 = *value2;
  argument1[2] = value1;
  value3 = *(int64_t *)(value2 + 2);
  *(int64_t *)(argument1 + 4) = value3;
  if ((value1 == 0) && (value3 != 0)) {
    FUN_1421281b0();
  }
  return argument1;
}
}   // namespace f4m_1421f06c0

// @f4 0x1421f0700
namespace f4m_1421f0700 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void FUN_142124880(void*, void*);

void* FUN_1421f0700(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    FUN_142124880(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1421f0700

// @f4 0x1421f0730
namespace f4m_1421f0730 {
extern void FUN_142124880(uint64_t, uint64_t);

uint32_t * FUN_1421f0730(uint32_t *argument1,uint64_t *argument2)
{
  *argument1 = *(uint32_t *)*argument2;
  FUN_142124880((uint64_t)(argument1 + 2), (uint64_t)(argument2[1]));
  return argument1;
}
}   // namespace f4m_1421f0730

// @f4 0x1421f0760
namespace f4m_1421f0760 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142122aa0(void*, void*);

void* FUN_1421f0760(Object2* apArg1, Object* apArg2)
{
    FUN_142122aa0(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1421f0760

// @f4 0x1421f0790
namespace f4m_1421f0790 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142122aa0(void*, void*);

void* FUN_1421f0790(Object3* apArg1, Object* apArg2)
{
    FUN_142122aa0(apArg1, apArg2->m0);
    apArg1->m8 = apArg2->m8->m0;
    return apArg1;
}
}   // namespace f4m_1421f0790

// @f4 0x1421f08d0
namespace f4m_1421f08d0 {
// src: PC_PDB_2019 0x1421f08d0
// HashsetCachedEntry<String, NoCaseHashFunctor> copy constructor.
struct EntryStub {
	unsigned long long first;
	unsigned long long second;
	void *text;
};

void *FUN_142122aa0(void *dst, const void *src);

EntryStub *FUN_1421f08d0(EntryStub *self, const EntryStub *e)
{
	self->first = e->first;
	self->second = e->second;
	FUN_142122aa0(&self->text, &e->text);
	return self;
}
}   // namespace f4m_1421f08d0

// @f4 0x1421f0900
namespace f4m_1421f0900 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

void FUN_142122aa0(void*, void*, void*);

void* FUN_1421f0900(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    FUN_142122aa0(&apArg1->m10, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_1421f0900

// @f4 0x1421f0920
namespace f4m_1421f0920 {
typedef void (*Callback1V)(uint64_t);

uint64_t * FUN_1421f0920(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  int64_t value1;

  *argument1 = argument3;
  argument1[2] = *argument2;
  value1 = argument2[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  argument1[3] = argument2[1];
  return argument1;
}
}   // namespace f4m_1421f0920

// @f4 0x1421f0970
namespace f4m_1421f0970 {
typedef void (*Callback1V)(uint64_t);

uint64_t * FUN_1421f0970(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  int64_t *value1;
  int64_t value2;

  *argument1 = argument3;
  argument1[2] = *(uint64_t *)*argument2;
  value1 = (int64_t *)argument2[1];
  value2 = *value1;
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8)))((uint64_t)(value2 + 0x10));
  }
  argument1[3] = *value1;
  return argument1;
}
}   // namespace f4m_1421f0970

// @f4 0x1421f09c0
namespace f4m_1421f09c0 {
typedef void (*Callback1V)(uint64_t);

uint64_t * FUN_1421f09c0(uint64_t *argument1,uint64_t *argument2)
{
  int64_t value1;

  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  value1 = argument2[3];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  argument1[3] = argument2[3];
  return argument1;
}
}   // namespace f4m_1421f09c0

// @f4 0x1421f0a10
namespace f4m_1421f0a10 {
extern void FUN_142124880(uint64_t, uint64_t);

uint64_t * FUN_1421f0a10(uint64_t *argument1,uint32_t *argument2,uint64_t argument3)
{
  *argument1 = argument3;
  *(uint32_t *)(argument1 + 2) = *argument2;
  FUN_142124880((uint64_t)(argument1 + 3), (uint64_t)(argument2 + 2));
  return argument1;
}
}   // namespace f4m_1421f0a10

// @f4 0x1421f0a40
namespace f4m_1421f0a40 {
extern void FUN_142124880(uint64_t, uint64_t);

uint64_t * FUN_1421f0a40(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  *argument1 = argument3;
  *(uint32_t *)(argument1 + 2) = *(uint32_t *)*argument2;
  FUN_142124880((uint64_t)(argument1 + 3), (uint64_t)(argument2[1]));
  return argument1;
}
}   // namespace f4m_1421f0a40

// @f4 0x1421f0a70
namespace f4m_1421f0a70 {
// addr: 0x1421f0a70
// src: reasoned struct copy with string helper

namespace Scaleform {
class String final {
    uint8_t pad[0x18];
};

struct Struct_1421f0a70;

class StringLH final {
    uint8_t pad[0x18];
    friend struct Struct_1421f0a70;
    private:
    void CopyConstructHelper(const String& other);
};

struct Struct_1421f0a70 {
    uint64_t a;
    uint64_t b;
    uint32_t c;
    uint32_t pad32;
    Scaleform::StringLH str;

    void Copy1421f0a70(const Struct_1421f0a70& source) {
        a = source.a;
        b = source.b;
        c = source.c;
        str.CopyConstructHelper(reinterpret_cast<const Scaleform::String&>(source.str));
    }
};
}

extern "C" Scaleform::Struct_1421f0a70* FUN_1421f0a70(Scaleform::Struct_1421f0a70* self, const Scaleform::Struct_1421f0a70* source)
{
    self->Copy1421f0a70(*source);
    return self;
}
}   // namespace f4m_1421f0a70

// @f4 0x1421f0ab0
namespace f4m_1421f0ab0 {
// src: PC_PDB_2019 0x1421f0ab0
// Scaleform hash-set cached entry for a case-insensitive String -> bool node: stores the chain link and copies the
// node (the cached hash value is filled in by the caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String(const String& src);

private:
    void* pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> StringBoolNoCaseNode;

template <>
HashsetCachedNodeEntry<StringBoolNoCaseNode, StringBoolNoCaseNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringBoolNoCaseNode& key, __int64 next)
    : NextInChain(next), Value(key)
{
}
}
}   // namespace f4m_1421f0ab0

// @f4 0x1421f0af0
namespace f4m_1421f0af0 {
namespace Scaleform {
class String { public: String(const String& src); uintptr_t HeapTypeBits; struct NoCaseHashFunctor {}; };
template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef { const C* pFirst; const U* pSecond; };
    struct NodeHashF {};
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    C First;
    U Second;
};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    HashsetCachedNodeEntry(const typename C::NodeRef& key, intptr_t next);
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
}

using namespace Scaleform;
typedef HashNode<String, bool, String::NoCaseHashFunctor> SBNode;

// src: PC_PDB_2019 0x1421f0af0
template <>
HashsetCachedNodeEntry<SBNode, SBNode::NodeHashF>::HashsetCachedNodeEntry(const SBNode::NodeRef& key, intptr_t next) : NextInChain(next), Value(key) {
}
}   // namespace f4m_1421f0af0

// @f4 0x1421f0b40
namespace f4m_1421f0b40 {
// src: PC_PDB_2019 0x1421f0b40
// Scaleform hash-set cached entry for a case-insensitive String -> bool node: copy constructor (chain link, cached
// hash value and node).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String(const String& src);

private:
    void* pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> StringBoolNoCaseNode;

template <>
HashsetCachedNodeEntry<StringBoolNoCaseNode, StringBoolNoCaseNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace f4m_1421f0b40

// @f4 0x1421f0b90
namespace f4m_1421f0b90 {
namespace Scaleform {

class String
{
public:
    struct NoCaseHashFunctor {};
    uintptr_t pData;
};

class StringLH : public String
{
public:
    StringLH(const StringLH& src) { CopyConstructHelper(src); }
private:
    void CopyConstructHelper(const String& src);
};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF {};
    StringLH First;
    C Second;
    StringLH_HashNode(const StringLH_HashNode& o) : First(o.First), Second(o.Second) {}
};

template <class C, class H>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, int64_t next);
    int64_t NextInChain;
    uint64_t HashValue;
    C Value;
};

// src: PC_PDB_2019 0x1421f0b90
template <class C, class H>
HashsetCachedNodeEntry<C, H>::HashsetCachedNodeEntry(const C& key, int64_t next)
    : NextInChain(next), Value(key)
{
}

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> Node;
template HashsetCachedNodeEntry<Node, Node::NodeHashF>::HashsetCachedNodeEntry(const Node&, int64_t);

}
}   // namespace f4m_1421f0b90

// @f4 0x1421f0bd0
namespace f4m_1421f0bd0 {
// src: PC_PDB_2019 0x1421f0bd0
// Scaleform hash-set cached entry for a case-insensitive StringLH -> uint node, built from a node reference: stores
// the chain link and copies the referenced key and value (the cached hash value is filled in by the caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> StringLHUIntNode;

template <>
HashsetCachedNodeEntry<StringLHUIntNode, StringLHUIntNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHUIntNode::NodeRef& keyRef, __int64 next)
    : NextInChain(next), Value(keyRef)
{
}
}
}   // namespace f4m_1421f0bd0

// @f4 0x1421f0c10
namespace f4m_1421f0c10 {
// src: PC_PDB_2019 0x1421f0c10
// Scaleform hash-set cached entry for a case-insensitive StringLH -> uint node: copy constructor (chain link, cached
// hash value and node).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> StringLHUIntNode;

template <>
HashsetCachedNodeEntry<StringLHUIntNode, StringLHUIntNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace f4m_1421f0c10

// @f4 0x1421f0c60
namespace f4m_1421f0c60 {
// src: PC_PDB_2019 0x1421f0c60
// Scaleform hash-set cached entry for a case-insensitive StringLH -> ResourceHandle node: stores the chain link and
// copies the node (a pointer handle adds a reference to its resource; the cached hash value is filled in by the
// caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }

    HandleType HType;
    Resource* pResource;
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> StringLHResourceNode;

template <>
HashsetCachedNodeEntry<StringLHResourceNode, StringLHResourceNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHResourceNode& key, __int64 next)
    : NextInChain(next), Value(key)
{
}
}
}   // namespace f4m_1421f0c60

// @f4 0x1421f0cb0
namespace f4m_1421f0cb0 {
// src: PC_PDB_2019 0x1421f0cb0
// Scaleform hash-set cached entry for a case-insensitive StringLH -> ResourceHandle node, built from a node reference: stores
// the chain link and copies the referenced key and value (a pointer handle adds a reference to its resource; the cached hash value is filled in by the
// caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }

    HandleType HType;
    Resource* pResource;
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> StringLHResourceNode;

template <>
HashsetCachedNodeEntry<StringLHResourceNode, StringLHResourceNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHResourceNode::NodeRef& keyRef, __int64 next)
    : NextInChain(next), Value(keyRef)
{
}
}
}   // namespace f4m_1421f0cb0

// @f4 0x1421f0d10
namespace f4m_1421f0d10 {
// src: PC_PDB_2019 0x1421f0d10
// Scaleform hash-set cached entry for a case-insensitive StringLH -> ResourceHandle node: copy constructor (chain link, cached
// hash value and node; a pointer handle adds a reference to its resource).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }

    HandleType HType;
    Resource* pResource;
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> StringLHResourceNode;

template <>
HashsetCachedNodeEntry<StringLHResourceNode, StringLHResourceNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace f4m_1421f0d10

// @f4 0x1421f0d70
namespace f4m_1421f0d70 {
namespace Scaleform {

namespace GFx {

class Resource {
public:
    void AddRef();
};

struct ResourceId {
    struct HashOp {};
    unsigned int id;
};

struct ResourceHandle {
    unsigned int kind;
    Resource* resource;
};

}  // namespace GFx

template <class K, class V, class H>
struct HashNode {
    struct NodeHashF {};
    K First;
    V Second;
};

template <class T, class F>
class HashsetNodeEntry {
public:
    HashsetNodeEntry(const T& key, long long next);

    long long NextInChain;
    T Value;
};

// src: PC_PDB_2019 0x1421f0d70
template <class T, class F>
HashsetNodeEntry<T, F>::HashsetNodeEntry(const T& key, long long next)
{
    NextInChain = next;
    Value.First.id = key.First.id;
    Value.Second.kind = key.Second.kind;
    Value.Second.resource = key.Second.resource;
    if (Value.Second.kind == 0 && Value.Second.resource != nullptr) {
        Value.Second.resource->AddRef();
    }
}

template class HashsetNodeEntry<HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp>,
                                HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp>::NodeHashF>;

}  // namespace Scaleform
}   // namespace f4m_1421f0d70

// @f4 0x1421f0db0
namespace f4m_1421f0db0 {
extern void FUN_1421281b0(void);

uint64_t * FUN_1421f0db0(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  int value1;
  int *value2;
  int64_t value3;

  *argument1 = argument3;
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)*argument2;
  value2 = (int *)argument2[1];
  value1 = *value2;
  *(int *)(argument1 + 2) = value1;
  value3 = *(int64_t *)(value2 + 2);
  argument1[3] = value3;
  if ((value1 == 0) && (value3 != 0)) {
    FUN_1421281b0();
  }
  return argument1;
}
}   // namespace f4m_1421f0db0

// @f4 0x1421f0df0
namespace f4m_1421f0df0 {
extern void FUN_1421281b0(void);

uint64_t * FUN_1421f0df0(uint64_t *argument1,uint64_t *argument2)
{
  int value1;
  int64_t value2;

  *argument1 = *argument2;
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  value1 = *(int *)(argument2 + 2);
  *(int *)(argument1 + 2) = value1;
  value2 = argument2[3];
  argument1[3] = value2;
  if ((value1 == 0) && (value2 != 0)) {
    FUN_1421281b0();
  }
  return argument1;
}
}   // namespace f4m_1421f0df0

// @f4 0x1421f0ee0
namespace f4m_1421f0ee0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1421f0ee0(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1421f0ee0

// @f4 0x1421f0f40
namespace f4m_1421f0f40 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1421f0f40(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1421f0f40

// @f4 0x1421f0fa0
namespace f4m_1421f0fa0 {
struct RefIface_1421f0fa0
{
    virtual void v0();
    virtual void AddRef();
};

struct ShapeMeshProvider_1421f0fa0
{
    virtual void v0();
    virtual void v1();
    char unk08[8];
    RefIface_1421f0fa0 ref;
};

struct Ptr_1421f0fa0
{
    ShapeMeshProvider_1421f0fa0* pObject;
    Ptr_1421f0fa0* FUN_1421f0fa0(ShapeMeshProvider_1421f0fa0* pobj);
};

Ptr_1421f0fa0* Ptr_1421f0fa0::FUN_1421f0fa0(ShapeMeshProvider_1421f0fa0* pobj)
{
    if (pobj)
        pobj->ref.AddRef();
    pObject = pobj;
    return this;
}
}   // namespace f4m_1421f0fa0
