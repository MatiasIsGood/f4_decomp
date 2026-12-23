// src/f4staging/f4blk_1423b0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <new>

// @f4 0x1423b3270
namespace f4m_1423b3270 {
// An interned Scaleform string node.  src: modding community (Scaleform ASStringNode)
struct ASStringNode {
    uint8_t unk00[0x18];
    int32_t refCount;
};

void FUN_1421aca00(ASStringNode* node);

// A counted Scaleform string.  src: modding community (Scaleform ASString)
struct ASString {
    explicit ASString(ASStringNode* node) : node(node) { ++node->refCount; }
    ~ASString() {
        if (--node->refCount == 0) {
            FUN_1421aca00(node);
        }
    }
    ASString& operator=(const ASString& other) {
        ++other.node->refCount;
        ASStringNode* old = node;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        node = other.node;
        return *this;
    }

    ASStringNode* node;
};

struct StringManager;
ASStringNode* FUN_1421abe60(StringManager* manager, const char* text, size_t length, void* unused);

struct MovieOptions {
    uint8_t unk00[0x148];
    uint8_t flags;
};

struct MovieDef {
    uint8_t unk00[0xe0];
    MovieOptions* options;
};

struct MovieRoot {
    uint8_t unk00[0x208];
    StringManager* strings;
};

struct VMHolder {
    uint8_t unk00[0x10];
    MovieRoot* root;
};

struct VMContext {
    uint8_t unk00[0x80];
    VMHolder* holder;
};

struct MovieObject {
    void FUN_1423b3270(ASString* result);

    uint8_t unk00[0x28];
    VMContext* context;
    uint8_t unk30[0x30];
    MovieDef* movie;
};

// Returns the movie's quality mode name ("advanced" or "normal").
void MovieObject::FUN_1423b3270(ASString* result) {
    const char* mode = (movie->options->flags & 0x40) ? "advanced" : "normal";
    StringManager* strings = context->holder->root->strings;
    *result = ASString(FUN_1421abe60(strings, mode, strlen(mode), 0));
}
}   // namespace f4m_1423b3270

// @f4 0x1423b39d0
namespace f4m_1423b39d0 {
struct UnkValueA;
struct UnkValueB;

void FUN_14226e920(UnkValueA* value, void* source);
void FUN_14226ea00(UnkValueA* value);
void FUN_14226e9b0(UnkValueB* value);

struct UnkValueA
{
    explicit UnkValueA(void* source) { FUN_14226e920(this, source); }
    ~UnkValueA() { FUN_14226ea00(this); }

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
};

struct UnkValueB
{
    UnkValueB() : unk00(0), unk08(1), unk10(0), unk18(0), unk20(0) {}
    ~UnkValueB() { FUN_14226e9b0(this); }

    uint64_t unk00;
    uint32_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct UnkConverterB
{
    UnkValueB FUN_142270a70(const UnkValueB& value);
};

struct UnkConverterA
{
    UnkValueA FUN_142270d30(const UnkValueA& value);
};

struct UnkTarget
{
    void FUN_142280090(const UnkValueA& value);
    void FUN_14227ffa0(const UnkValueB& value);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    UnkConverterB* converterB;  // 30
    UnkConverterA* converterA;  // 38
};

struct UnkHolder
{
    uint64_t unk00;
    uint64_t unk08;
    UnkTarget* target;  // 10
};

struct UnkNode
{
    bool FUN_142295270();

    void SetA(const UnkValueA& value)
    {
        holder->target->FUN_142280090(value);
        flags |= 0x10000;
    }

    void SetB(const UnkValueB& value)
    {
        holder->target->FUN_14227ffa0(value);
        flags |= 0x10000;
    }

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    UnkHolder* holder;  // E0
    uint64_t unkE8;
    uint64_t unkF0;
    uint32_t unkF8;
    uint32_t flags;  // FC
};

struct UnkProvider
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0A();
    virtual void v0B();
    virtual void v0C();
    virtual void v0D();
    virtual void v0E();
    virtual void v0F();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1A();
    virtual void v1B();
    virtual void v1C();
    virtual void v1D();
    virtual void v1E();
    virtual void v1F();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2A();
    virtual void v2B();
    virtual void v2C();
    virtual void v2D();
    virtual void v2E();
    virtual void v2F();
    virtual void* GetSource();  // 180
};

struct UnkLevel3
{
    uint64_t unk00;
    uint64_t unk08;
    UnkProvider* provider;  // 10
};

struct UnkLevel2
{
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    UnkLevel3* level3;  // 2D0
};

struct UnkLevel1
{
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
    UnkLevel2* level2;  // 80
};

struct UnkArgument
{
    void FUN_1423aff30(UnkValueB& out, const UnkValueA& value);
};

struct UnkOwner
{
    void FUN_1423b39d0(void* unused, UnkArgument* argument);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    UnkLevel1* level1;  // 28
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    UnkNode* node;  // 60
};

void UnkOwner::FUN_1423b39d0(void* unused, UnkArgument* argument)
{
    UnkNode* node = this->node;
    if (node->FUN_142295270())
        return;

    UnkValueA source(level1->level2->level3->provider->GetSource());
    UnkValueB extra;
    argument->FUN_1423aff30(extra, source);

    UnkTarget* target = node->holder->target;
    UnkConverterA* converterA = target->converterA;
    UnkConverterB* converterB = target->converterB;
    node->SetA(converterA->FUN_142270d30(source));
    node->SetB(converterB->FUN_142270a70(extra));
}
}   // namespace f4m_1423b39d0

// @f4 0x1423b3bd0
namespace f4m_1423b3bd0 {
namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }
#ifdef SF_HASHNODE_ASSIGN_DECLARED
    HashNode& operator=(const HashNode& src);
#endif

    UPInt GetHash() const { return HashF()(First); }

    bool operator==(const NodeRef& src) const { return (First == *src.pFirst); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    HashsetEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}
    ~HashSetBase() { Clear(); }

    struct ConstIterator
    {
        const C& operator*() const { return pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            else
                return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }

        bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask); }

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}

        const SelfType* pHash;
        SPInt Index;
    };

    void Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
    }
    void CheckExpand(void* pheapAddr);

    bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
    UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

    void SetCapacity(void* pheapAddr, UPInt newSize)
    {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pheapAddr, newRawSize);
    }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }
    ConstIterator End() const { return ConstIterator(0, 0); }

    struct Iterator : public ConstIterator
    {
        C& operator*() const { return const_cast<SelfType*>(ConstIterator::pHash)->E(ConstIterator::Index).Value; }

        Iterator() : ConstIterator(0, 0) {}
        Iterator(SelfType* h, SPInt i0) : ConstIterator(h, i0) {}
    };

    Iterator Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return Iterator(this, i0);
    }

    void Assign(void* pmemAddr, const SelfType& src);

    template <class CRef>
    void Set(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        SPInt index = (SPInt)-1;

        if (pTable != 0)
            index = findIndexCore(key, hashValue & pTable->SizeMask);

        if (index >= 0)
        {
            E(index).Value = key;
        }
        else
        {
            add(pmemAddr, key, hashValue);
        }
    }


    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt index = hashValue;
        const Entry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        while (1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }

            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }
    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
template <class C, class HashF = FixedSizeHash<C>, class AltHashF = HashF, class Allocator = AllocatorGH<C, 2>,
          class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    HashSet() {}
    ~HashSet() {}
};

template <class C, class U, class HashF = FixedSizeHash<C>, class Allocator = AllocatorGH<C, 2>,
          class HashNode = Scaleform::HashNode<C, U, HashF>,
          class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
          class Container = HashSet<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, Allocator, Entry> >
class Hash
{
public:
    typedef HashSetBase<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, Allocator, Entry> BaseType;

    struct ConstIterator : public BaseType::ConstIterator
    {
        ConstIterator(const typename BaseType::ConstIterator& it) : BaseType::ConstIterator(it) {}
        const HashNode* operator->() const { return &**this; }
    };

    ConstIterator Begin() const { return ConstIterator(mHash.Begin()); }

    Container mHash;
};

class String
{
public:
    struct DataDesc
    {
        UPInt GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFULL; }

        UPInt Size;
        volatile int RefCount;
        char Data[1];
    };

    struct NoCaseHashFunctor
    {
        UPInt operator()(const String& data) const;
    };

    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(UPInt)3); }
    const char* ToCStr() const { return GetData()->Data; }
    UPInt GetSize() const { return GetData()->GetSize(); }

    union
    {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };
};

template <class C, class U = String>
class StringHash : public Hash<C, U, String::NoCaseHashFunctor, AllocatorGH<C, 2> >
{
};

template <>
HashSetBase<HashNode<String, String, String::NoCaseHashFunctor>, HashNode<String, String, String::NoCaseHashFunctor>::NodeHashF,
            HashNode<String, String, String::NoCaseHashFunctor>::NodeAltHashF, AllocatorGH<String, 2>,
            HashsetCachedNodeEntry<HashNode<String, String, String::NoCaseHashFunctor>,
                                   HashNode<String, String, String::NoCaseHashFunctor>::NodeHashF> >::~HashSetBase();

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();

    volatile int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }

    C* pObject;
};

template <class T>
class Pickable
{
public:
    T* operator->() const { return pV; }
    T* GetPtr() const { return pV; }

    T* pV;
};

class StringDataPtr
{
public:
    template <UPInt N>
    StringDataPtr(const char (&str)[N]) : pStr(str), Size(N - 1) {}

    const char* pStr;
    UPInt Size;
};

namespace Render
{
    class Font : public RefCountVImpl
    {
    };
}

namespace GFx
{
    class MovieDef;
    class FontLib;
    class FontProvider;

    class ASStringManager;

    struct ASStringNode
    {
        void AddRef() { ++RefCount; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }
        void ReleaseNode();

        const char* pData;
        ASStringManager* pManager;
        ASStringNode* pNextAlloc;
        unsigned int RefCount;
        unsigned int HashFlags;
        unsigned int Size;
    };

    class ASStringManager
    {
    public:
        ASStringNode* CreateStringNode(const char* pstr, UPInt length);
        ASStringNode* CreateStringNode(const String& str) { return CreateStringNode(str.ToCStr(), str.GetSize()); }
    };

    class ASString
    {
    public:
        ASStringManager* GetManager() const { return pNode->pManager; }
        void AssignNode(ASStringNode* pnode)
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }
        void operator=(const String& str) { AssignNode(GetManager()->CreateStringNode(str)); }

        ASStringNode* pNode;
    };

    class State : public RefCountVImpl
    {
    public:
        enum StateType
        {
            State_FontLib = 20,
            State_FontProvider = 22
        };
    };

    class StateBag
    {
    public:
        virtual ~StateBag();
        virtual void SetState(State::StateType state, State* pstate);
        virtual State* GetStateAddRef(State::StateType state) const;
        virtual State* GetStateAddRef2(State::StateType state) const = 0;

        Ptr<FontLib> GetFontLib() const { return *(FontLib*)GetStateAddRef2(State::State_FontLib); }
        Ptr<FontProvider> GetFontProvider() const { return *(FontProvider*)GetStateAddRef2(State::State_FontProvider); }
    };

    class FontLib : public State
    {
    public:
        void LoadFonts(HashSet<Ptr<Render::Font> >& fonts);
    };

    class FontProvider : public State
    {
    public:
        virtual Render::Font* CreateFont(const char* pname, unsigned fontFlags) = 0;
        virtual void LoadFontNames(StringHash<String>& fontnames) = 0;
    };

    class ResourceVisitor;

    class Movie
    {
    public:
        virtual ~Movie();
        virtual MovieDef* GetMovieDef() const = 0;

        int RefCount;
    };

    class MovieImpl : public Movie, public StateBag
    {
    public:
        void LoadRegisteredFonts(HashSet<Ptr<Render::Font> >& fonts);
    };
}
}

// MovieDef::ResourceVisitor and the fonts visitor: unnamed vftables.
extern const void* const DAT_142eca150[];
extern const void* const DAT_142f03f20[];
extern const char DAT_142f03f30[16];   // "flash.text.Font"

namespace Scaleform
{
namespace GFx
{
    class ResourceVisitor
    {
    public:
        ResourceVisitor(const void* const* vt) { vfptr = vt; }
        ~ResourceVisitor() { vfptr = DAT_142eca150; }

        const void* const* vfptr;
    };

    class FontsVisitor : public ResourceVisitor
    {
    public:
        FontsVisitor(HashSet<Ptr<Render::Font> >& fonts) : ResourceVisitor(DAT_142f03f20), Fonts(fonts) {}

        HashSet<Ptr<Render::Font> >& Fonts;
    };

    class MovieDef
    {
    public:
        enum VisitResourceMask
        {
            ResVisit_Fonts = 0x01
        };
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void vf70();
        virtual void vf78();
        virtual void vf80();
        virtual void vf88();
        virtual void vf90();
        virtual void vf98();
        virtual void vfa0();
        virtual void vfa8();
        virtual void vfb0();
        virtual void vfb8();
        virtual void vfc0();
        virtual void vfc8();
        virtual void VisitResources(ResourceVisitor* pvisitor, unsigned visitMask) = 0;
    };

    namespace AS3
    {
        class VM;
        class Traits;
        class Class;
        class VMAppDomain;
        class MovieRoot;
        class Object;

        template <int Stat>
        class RefCountBaseGC
        {
        public:
            virtual ~RefCountBaseGC();

            void AddRef() const
            {
                ++RefCount;
                RefCount &= ~0x70400000;
            }
            void Release() const
            {
                if ((RefCount & 0x3FFFFF) != 0)
                {
                    --RefCount;
                    ReleaseInternal();
                }
            }

            void* unk08[3];
            mutable unsigned int RefCount;
            unsigned int unk24;

        private:
            void ReleaseInternal() const;
        };

        template <class T>
        class SPtr
        {
        public:
            SPtr() : pObject(NULL) {}
            ~SPtr()
            {
                if (pObject)
                {
                    if ((UPInt)pObject & 1)
                        pObject = (T*)((UPInt)pObject - 1);
                    else
                        pObject->Release();
                }
            }

            template <class U>
            SPtr& operator=(const Pickable<U>& v)
            {
                return Pick(v.GetPtr());
            }
            SPtr& Pick(T* p)
            {
                if (p != pObject)
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                    pObject = p;
                }
                return *this;
            }

            T* GetPtr() const { return pObject; }
            T* operator->() const { return pObject; }

            T* pObject;
        };

        class Value
        {
        public:
            template <class T>
            Value(const SPtr<T>& v) : Flags(0), Bonus(0)
            {
                AssignUnsafe(v.GetPtr());
            }
            enum KindType
            {
                kUndefined = 0
            };
            ~Value()
            {
                if (IsRefCounted())
                {
                    if (IsWeakRef())
                        ReleaseWeakRef();
                    else
                        ReleaseInternal();
                }
            }

            KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
            bool IsRefCounted() const { return GetKind() > 9; }
            bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            void AssignUnsafe(Object* v);

        private:
            void ReleaseWeakRef();
            void ReleaseInternal();

        public:
            unsigned Flags;
            void* Bonus;
            union
            {
                Object* VObj;
                unsigned __int64 VU64[2];
            } value;
        };

        class Traits : public RefCountBaseGC<328>
        {
        public:
            VM& GetVM() const { return *pVM; }

            char unk28[0x80 - 0x28];
            VM* pVM;
        };

        class Object : public RefCountBaseGC<328>
        {
        public:
            Traits& GetTraits() const { return *pTraits; }
            VM& GetVM() const { return pTraits->GetVM(); }

            Traits* pTraits;
            void* unk30;
            void* unk38;
        };

        class Class : public Object
        {
        };

        namespace Impl
        {
            class SparseArray
            {
            public:
                void PushBack(const Value& v);
            };
        }

        namespace Instances
        {
            namespace fl
            {
                class Object : public AS3::Object
                {
                };

                class Array : public Object
                {
                public:
                    void PushBack(const Value& v) { SA.PushBack(v); }

                    Impl::SparseArray SA;
                };
            }

            namespace fl_text
            {
                class Font : public fl::Object
                {
                public:
                    Ptr<Render::Font> pFont;
                    ASString FontName;
                };
            }
        }

        class VM
        {
        public:
            Class* GetClass(const StringDataPtr& gname, VMAppDomain& appDomain);
            Pickable<Instances::fl::Array> MakeArray() const;
        };

        class MovieRoot
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            void* unk00[2];
            MovieImpl* pMovieImpl;
        };

        class ASVM : public VM
        {
        public:
            template <class T>
            bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc = 0, const Value* argv = 0)
            {
                return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
            }

            MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }
            VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

        private:
            bool _constructInstance(SPtr<Object>& obj, Object* _class, unsigned argc, const Value* argv);

        public:
            char unk00[0x1a0];
            VMAppDomain* CurrentDomain;
            char unk1a8[0x2d0 - 0x1a8];
            MovieRoot* pMovieRoot;
        };

        namespace Classes
        {
            namespace fl_text
            {
                class Font : public Class
                {
                public:
                    void enumerateFonts(SPtr<Instances::fl::Array>& result, bool enumerateDeviceFonts);
                };

                // src: PC_PDB_2019 0x1423b3bd0
                void Font::enumerateFonts(SPtr<Instances::fl::Array>& result, bool enumerateDeviceFonts)
                {
                    ASVM& asvm = static_cast<ASVM&>(GetVM());
                    MovieImpl* proot = asvm.GetMovieImpl();
                    MovieDef* pdef = proot->GetMovieDef();

                    HashSet<Ptr<Render::Font> > fonts;
                    FontsVisitor fontsVisitor(fonts);
                    pdef->VisitResources(&fontsVisitor, MovieDef::ResVisit_Fonts);
                    proot->LoadRegisteredFonts(fonts);
                    FontLib* fl = proot->GetFontLib();
                    if (fl)
                        fl->LoadFonts(fonts);

                    Class* fontClass = asvm.GetClass(DAT_142f03f30, asvm.GetCurrentAppDomain());
                    Pickable<Instances::fl::Array> retVal = asvm.MakeArray();

                    for (HashSet<Ptr<Render::Font> >::ConstIterator iter = fonts.Begin(); !iter.IsEnd(); ++iter)
                    {
                        SPtr<Instances::fl_text::Font> font;
                        asvm.ConstructInstance(font, fontClass);
                        font->pFont = *iter;
                        retVal->PushBack(Value(font));
                    }

                    if (enumerateDeviceFonts)
                    {
                        FontProvider* fp = proot->GetFontProvider();
                        if (fp)
                        {
                            StringHash<String> deviceFontNames;
                            fp->LoadFontNames(deviceFontNames);
                            for (StringHash<String>::ConstIterator iter = deviceFontNames.Begin(); !iter.IsEnd(); ++iter)
                            {
                                SPtr<Instances::fl_text::Font> font;
                                asvm.ConstructInstance(font, fontClass);
                                font->FontName = iter->First;
                                retVal->PushBack(Value(font));
                            }
                        }
                    }

                    result = retVal;
                }
            }
        }
    }
}
}
}   // namespace f4m_1423b3bd0
