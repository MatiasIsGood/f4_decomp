// src/f4staging/f4blk_1421c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1421c7170
namespace f4m_1421c7170 {
namespace Scaleform {
namespace GFx {
class SharedObjectVisitor;
namespace AS3 {
namespace Instances {
namespace fl_net {
class SharedObject;
}
}
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_net {
class SharedObject {
protected:
    bool FlushImpl(Scaleform::GFx::SharedObjectVisitor * writer);
};
}
}
}
}
}

extern int64_t * DAT_146577eb0;
uint8_t FUN_1421c9220(int64_t *, uint64_t);

// src: PC_PDB_2019 0x1421c7170
bool Scaleform::GFx::AS3::Instances::fl_net::SharedObject::FlushImpl(Scaleform::GFx::SharedObjectVisitor * writer)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)writer;
    uint64_t v1;
    int64_t v2;
    int64_t v3;
    struct { int64_t f0; uint64_t f1; uint8_t *f2; } m_s28;

    if (a1 == (uint8_t *)0x0) {
        return false;
    }
    v1 = *(uint64_t *)(self + 0x58);
    m_s28.f1 = *(uint64_t *)(*(int64_t *)(self + 0x28) + 0x80);
    m_s28.f0 = 0;
    v3 = 0;
    m_s28.f2 = a1;
    (*(void (**)(uint8_t *))(*(int64_t *)a1 + 8))(a1);
    FUN_1421c9220(&m_s28.f0,v1);
    (*(void (**)(uint8_t *))(*(int64_t *)a1 + 0x38))(a1);
    if (m_s28.f0 != 0) {
        v2 = *(int64_t *)(m_s28.f0 + 8) + 1;
        do {
            if (*(int64_t *)(v3 + 0x10 + m_s28.f0) != -2) {
                *(uint64_t *)(v3 + 0x10 + m_s28.f0) = 0xfffffffffffffffe;
            }
            v3 = v3 + 0x18;
            v2 = v2 + -1;
        } while (v2 != 0);
        if (m_s28.f0 != 0) {
            (*(void (**)(int64_t *, int64_t))(*DAT_146577eb0 + 0x60))(DAT_146577eb0,m_s28.f0);
        }
    }
    return true;
}
}   // namespace f4m_1421c7170

// @f4 0x1421c7230
namespace f4m_1421c7230 {
// src: PC_PDB_2019 0x1421c7230

namespace Scaleform
{
    template <class T>
    class SPtr
    {
    public:
        const T* pObject;   // +0x00
    };

    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            class Class
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padClass[0x48];  // +0x08
            };

            // Keys are string objects; a free slot holds this marker instead.
            const void* const kEmptyKey = (const void*)-2;

            // A hash table of string keyed values, chained over one table of
            // nodes.
            template <class T>
            class ASStringHash
            {
            public:
                typedef unsigned long long UPInt;
                typedef long long          SPInt;

                struct Node
                {
                    const void* Key;    // +0x00
                    UPInt       Hash;   // +0x08
                    T           Value;  // +0x10
                };

                struct Table
                {
                    char  m_pad00[0x08];    // +0x00
                    UPInt Size;             // +0x08
                    Node  Nodes[1];         // +0x10
                };

                class ConstIterator
                {
                public:
                    ConstIterator() : pHash(0), Index(0) {}

                    ConstIterator(const ASStringHash* phash, UPInt index)
                        : pHash(phash), Index(index) {}

                    // The slot count is compared as a signed offset: a walk
                    // that has run past the table has a larger index than any
                    // table can hold.
                    bool IsEnd() const
                    {
                        return !pHash || !pHash->pTable ||
                               (SPInt)Index > (SPInt)pHash->pTable->Size;
                    }

                    const Node* operator->() const
                    {
                        return &pHash->pTable->Nodes[Index];
                    }

                    ConstIterator& operator++()
                    {
                        if ((SPInt)Index > (SPInt)pHash->pTable->Size)
                            return *this;

                        ++Index;

                        while (Index <= pHash->pTable->Size &&
                               pHash->pTable->Nodes[Index].Key == kEmptyKey)
                            ++Index;

                        return *this;
                    }

                private:
                    const ASStringHash* pHash;  // +0x00
                    UPInt               Index;  // +0x08
                };

                // The first occupied slot, or an iterator that is at its end
                // when the table has no slots at all.
                ConstIterator Begin() const
                {
                    if (!pTable)
                        return ConstIterator(0, 0);

                    UPInt index = 0;
                    while (index <= pTable->Size && pTable->Nodes[index].Key == kEmptyKey)
                        ++index;

                    return ConstIterator(this, index);
                }

            private:
                Table* pTable;  // +0x00
            };

            namespace Instances
            {
                namespace fl_net
                {
                    class SharedObject;
                }
            }

            namespace Classes
            {
                namespace fl_net
                {
                    class SharedObject : public Class
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        ASStringHash<SPtr<Instances::fl_net::SharedObject> > SharedObjects;  // +0x50
                    };
                }
            }
        }
    }
}

// Hands the shared objects this class keeps to the collector, after the
// references of the class itself.
void Scaleform::GFx::AS3::Classes::fl_net::SharedObject::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*pfnForEach)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    typedef Scaleform::GFx::AS3::ASStringHash<
        Scaleform::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> > HashType;

    Class::ForEachChild_GC(prcc, pfnForEach);

    HashType::ConstIterator it;
    it = SharedObjects.Begin();

    for (; !it.IsEnd(); ++it)
    {
        if (it->Value.pObject)
            pfnForEach(prcc,
                (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&it->Value);
    }
}
}   // namespace f4m_1421c7230

// @f4 0x1421c7320
namespace f4m_1421c7320 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_14209d590(void);

void FUN_1421c7320(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_14209d590();
  if (*(int64_t *)(argument1 + 0x78) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x78));
  }
  return;
}
}   // namespace f4m_1421c7320

// @f4 0x1421c7370
namespace f4m_1421c7370 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    __int64 m0; // +0x0
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void* FUN_1420c6790(void*);
void* FUN_1421aca00(void*);

void FUN_1421c7370(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object2*)((uint8_t*)apArg1->m10 - 1);
        }
        else
        {
            if ((apArg1->m10->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m10;
                apArg1->m10->m20 = apArg1->m10->m20 - 1;
                FUN_1420c6790(value2);
            }
        }
    }
    void* value4 = apArg1->m8;
    if (--apArg1->m8->m18 == 0)
    {
        FUN_1421aca00(value4);
    }
    apArg1->m0 = -2;
}
}   // namespace f4m_1421c7370

// @f4 0x1421c73c0
namespace f4m_1421c73c0 {
// src: PC_PDB_2019 0x1421c73c0
// Scaleform Hash<Instances::fl::Object*, Instances::fl::Object*>::Get: looks the object up (identity hash) and
// returns a pointer to the object stored with it, or null when it is not in the table.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{
class Object;
}
}
}
}

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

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
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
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

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = findIndexCore(key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    U* Get(const C& key);

    Container mHash;
};

typedef GFx::AS3::Instances::fl::Object* MovieDefKey;
typedef GFx::AS3::Instances::fl::Object* LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey> > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorGH<MovieDefKey, 2>, LoadedEntry>
    LoadedSet;

template <>
LoadedInfo* Hash<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey>, AllocatorGH<MovieDefKey, 2>, LoadedNode,
                 LoadedEntry, LoadedSet>::Get(const MovieDefKey& key)
{
    const LoadedNode* p = mHash.GetAlt(key);
    if (p)
        return const_cast<LoadedInfo*>(&p->Second);
    return 0;
}
}
}   // namespace f4m_1421c73c0

// @f4 0x1421c7410
namespace f4m_1421c7410 {
struct StringNode {
    void* unk00;
    void* unk08;
    void* unk10;
    unsigned long unk18;
    unsigned long m_hash; // hash value of the string
};

struct Ptr {
    StringNode* pObject;
};

struct HashHeader {
    void* unk00;
    unsigned long long m_mask;
    void* unk10;
};

struct HashNode {
    void* unk00;
    unsigned long m_value;
    unsigned long unk0c;
    void* unk10;
};

struct HashData {
    HashHeader m_header;
    HashNode m_nodes[1];
};

struct HashOwner {
    HashData* mHash;
};

long long FUN_1421c1190(HashOwner* self, const Ptr* key, unsigned long long hashValue);

// src: PC_PDB_2019 0x1421c7410
const unsigned long* FUN_1421c7410(const HashOwner* self, const Ptr* key)
{
    HashData* hash = self->mHash;
    if (hash) {
        unsigned long long hashValue = key->pObject->m_hash & hash->m_header.m_mask;
        long long index = FUN_1421c1190((HashOwner*)self, key, hashValue);
        if (index >= 0) {
            HashNode* node = hash->m_nodes + index;
            if (node)
                return &node->m_value;
        }
    }
    return 0;
}
}   // namespace f4m_1421c7410

// @f4 0x1421c75b0
namespace f4m_1421c75b0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* FUN_1421c75b0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x23);
    return apArg2;
}
}   // namespace f4m_1421c75b0

// @f4 0x1421c7600
namespace f4m_1421c7600 {
struct Obj_1421c7600
{
    char pad[64];
    char f;
    void* FUN_1421c7600();
};

void* Obj_1421c7600::FUN_1421c7600()
{
    return &f;
}
}   // namespace f4m_1421c7600

// @f4 0x1421c7610
namespace f4m_1421c7610 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class Value;

namespace Instances {
namespace fl_net {
class SharedObject;
}
}

template <class T>
class SPtr {
    T* ptr;
};

template <class T>
class UnboxArgV0 {
public:
    VM& Vm;
    Value& Result;
    SPtr<T> r;

    VM& GetVM() const;
};

// src: PC_PDB_2019 0x1421c7610
VM& UnboxArgV0<SPtr<Instances::fl_net::SharedObject> >::GetVM() const
{
    return Vm;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c7610

// @f4 0x1421c7620
namespace f4m_1421c7620 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1421c7620(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1421c7620

// @f4 0x1421c7630
namespace f4m_1421c7630 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1421c7630(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1421c7630

// @f4 0x1421c7640
namespace f4m_1421c7640 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_1421c7640(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_1421c7640

// @f4 0x1421c7660
namespace f4m_1421c7660 {
struct StrNode { const char* pData; };
struct Obj {
    char pad[0x80];
    StrNode* pNode;
};

extern "C" int strcmp(const char*, const char*);

bool FUN_1421c7660(Obj* self)
{
    return strcmp(self->pNode->pData, "binary") == 0;
}
}   // namespace f4m_1421c7660

// @f4 0x1421c76a0
namespace f4m_1421c76a0 {
// bool Scaleform::GFx::AS3::Instances::fl_net::URLLoader::IsLoadingText() const
// src: PC_PDB_2019 0x1421c76a0
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    const char* pData;
};

class ASString
{
public:
    ASStringNode* pNode;
    const char* ToCStr() const { return pNode->pData; }
};

namespace AS3 { namespace Instances { namespace fl_net {

class URLLoader
{
public:
    char pad[0x80];
    ASString dataFormat;
    bool IsLoadingText() const;
};

// src: PC_PDB_2019 0x1421c76a0
bool URLLoader::IsLoadingText() const
{
    return strcmp(dataFormat.ToCStr(), "text") == 0;
}

}}}}}
}   // namespace f4m_1421c76a0

// @f4 0x1421c76e0
namespace f4m_1421c76e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
};

struct Object2
{
    void* m0; // +0x0
};

int FUN_142936e16(void*, const char*);

bool FUN_1421c76e0(Object* apArg1)
{
    return ((FUN_142936e16(apArg1->m80->m0, "variables")) == 0);
}
}   // namespace f4m_1421c76e0

// @f4 0x1421c7720
namespace f4m_1421c7720 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec76a0[];
Object2* FUN_142080150(void*, void*);
void FUN_142216e20(Object2*, void*);

void* FUN_1421c7720(Object* apArg1, void* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142216e20(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ec76a0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421c7720

// @f4 0x1421c7790
namespace f4m_1421c7790 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* m58; // +0x58
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    unsigned char m68; // +0x68
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7ea0[];
Object* FUN_142080150(void*, void*);
void FUN_142122ec0(void*);
void FUN_142216e20(Object*, void*);

void* FUN_1421c7790(Object2* apArg1, void* apArg2)
{
    Object* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142216e20(result, apArg2);
        result->m0 = DAT_142ec7ea0;
        result->m58 = 0;
        FUN_142122ec0(&result->m60);
        FUN_142122ec0(&result->m68);
        apArg1->m0 = result;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421c7790

// @f4 0x1421c7820
namespace f4m_1421c7820 {
extern "C" const void* const DAT_142ec8690[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl_events
{
class EventDispatcher : public Traits {};
}
}

namespace Instances
{
namespace fl_net
{
class Socket;
}
}

namespace InstanceTraits
{
namespace fl_net
{
class Socket : public fl_events::EventDispatcher
{
public:
    static Pickable<Instances::fl_net::Socket> MakeInstance(Socket& t);
};
}
}

namespace Instances
{
namespace fl
{
class Object
{
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char objectState[0x38];
};
}

namespace fl_events
{
class EventDispatcher : public fl::Object
{
protected:
    __declspec(nothrow) explicit EventDispatcher(InstanceTraits::Traits& traits);

    char dispatchState[0x18];
};
}

namespace fl_net
{
class Socket : public fl_events::EventDispatcher
{
public:
    explicit Socket(InstanceTraits::Traits& traits) : EventDispatcher(traits)
    {
        vtable = DAT_142ec8690;
        status = 3;
        reserved = 0;
    }

private:
    unsigned int status : 2;
    unsigned int reserved : 3;
    unsigned int stateRest : 27;
};
}
}

namespace InstanceTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421c7820
Pickable<Instances::fl_net::Socket> Socket::MakeInstance(Socket& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_net::Socket>(
        storage ? new (storage) Instances::fl_net::Socket(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1421c7820

// @f4 0x1421c78a0
namespace f4m_1421c78a0 {
// src: PC_PDB_2019 0x1421c78a0 (declaration types; members are read and written at byte offsets)

struct Node1421c78a0 { uint8_t pad00[0x18]; uint32_t RefCount; void AddRef() { ++RefCount; } };
struct SM1421c78a0 { uint8_t pad00[0x40]; Node1421c78a0 EmptyNode; Node1421c78a0* GetEmptyStringNode() { return &EmptyNode; } };
struct BSM1421c78a0 { uint8_t pad00[0x208]; SM1421c78a0* pStringManager; SM1421c78a0& GetStringManager() const { return *pStringManager; } };
struct VM1421c78a0 { uint8_t pad00[0x10]; BSM1421c78a0* pSM; BSM1421c78a0& GetStringManager() const { return *pSM; } };
struct Traits1421c78a0 {
    uint8_t pad00[0x80];
    VM1421c78a0* pVM;
    VM1421c78a0& GetVM() const { return *pVM; }
};
struct ASString1421c78a0 {
    Node1421c78a0* pNode;
    ASString1421c78a0(Node1421c78a0* n) : pNode(n) { pNode->AddRef(); }
};
extern const void* const DAT_142ec8980[];
extern const char DAT_142d1a378[];
uint8_t* FUN_142080150(uint8_t*);
void FUN_142216e20(void*, uint8_t*) throw();
void FUN_1421ab6f0(ASString1421c78a0*, const char*) throw();

struct Base1421c78a0 {
    const void* vt;
    uint8_t pad08[0x20];
    Traits1421c78a0* pTraits;
    uint8_t pad30[0x28];
    Base1421c78a0(uint8_t* t) { FUN_142216e20(this, t); }
    Traits1421c78a0& GetTraits() const { return *pTraits; }
    VM1421c78a0& GetVM() const { return GetTraits().GetVM(); }
};
struct Value1421c78a0 {
    uint32_t Flags;
    void* Bonus;
    uint64_t V[2];
    Value1421c78a0() : Flags(0), Bonus(0) {}
};
struct Mid1421c78a0 : Base1421c78a0 {
    Mid1421c78a0(uint8_t* t) : Base1421c78a0(t) { vt = DAT_142ec8980; }
};
struct Obj1421c78a0 : Mid1421c78a0 {
    uint32_t bytesLoaded;
    uint32_t bytesTotal;
    Value1421c78a0 data;
    ASString1421c78a0 dataFormat;
    Obj1421c78a0(uint8_t* t) : Mid1421c78a0(t), bytesLoaded(), bytesTotal(), data(),
        dataFormat(GetVM().GetStringManager().GetStringManager().GetEmptyStringNode()) {
        FUN_1421ab6f0(&dataFormat, DAT_142d1a378);
    }
};

struct Pickable1421c78a0 {
    Obj1421c78a0* pV;
    explicit Pickable1421c78a0(Obj1421c78a0* p) : pV(p) {}
};

Pickable1421c78a0 FUN_1421c78a0(uint8_t* a1)
{
    return Pickable1421c78a0(new (FUN_142080150(a1)) Obj1421c78a0(a1));
}
}   // namespace f4m_1421c78a0

// @f4 0x1421c7950
namespace f4m_1421c7950 {
void *FUN_142080150(void *key);
void *FUN_1421c3100(void *parent, void *key);

void **FUN_1421c7950(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1421c3100(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1421c7950

// @f4 0x1421c79a0
namespace f4m_1421c79a0 {
extern "C" const void* const DAT_142ec91a0[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    unsigned long RefCount;
};

struct ASString
{
    ASStringNode* pNode;

    ASString& operator=(char* builtinBase)
    {
        pNode = reinterpret_cast<ASStringNode*>(builtinBase + 0x40);
        ++pNode->RefCount;
        return *this;
    }
};

struct StringManager
{
    char managerState[0x208];
    char* pBuiltinBase;
};

struct VM
{
    char vmState[0x10];
    StringManager& StringManagerRef;
};

namespace AS3
{
class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

namespace Instances
{
namespace fl
{
class Object
{
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char objectState[0x20];
    AS3::Traits* pTraits;
    char objectTail[0x10];
};
}

namespace fl_net
{
class URLRequestHeader : public fl::Object
{
public:
    __forceinline explicit URLRequestHeader(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        ((const void**)this)[0] = DAT_142ec91a0;
        name = pTraits->pVM->StringManagerRef.pBuiltinBase;
        value = pTraits->pVM->StringManagerRef.pBuiltinBase;
    }

    ASString name;
    ASString value;
};
}
}

namespace InstanceTraits
{
namespace fl_net
{
class URLRequestHeader : public fl::Object
{
public:
    static Pickable<Instances::fl_net::URLRequestHeader> MakeInstance(URLRequestHeader& t);
};

// src: PC_PDB_2019 0x1421c79a0
Pickable<Instances::fl_net::URLRequestHeader> URLRequestHeader::MakeInstance(URLRequestHeader& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_net::URLRequestHeader>(
        storage ? new (storage) Instances::fl_net::URLRequestHeader(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1421c79a0

// @f4 0x1421c7a50
namespace f4m_1421c7a50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8b00[];
Object2* FUN_142080150(void*, void*);
void FUN_142166f40(Object2*, void*);

void* FUN_1421c7a50(Object* apArg1, void* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142166f40(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ec8b00;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421c7a50

// @f4 0x1421c7ac0
namespace f4m_1421c7ac0 {
extern unsigned char DAT_142ec76a0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142216e20(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_1421c7ac0(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142216e20(created, source);
        created->unknown000 = DAT_142ec76a0;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_1421c7ac0

// @f4 0x1421c7ba0
namespace f4m_1421c7ba0 {
// src: PC_PDB_2019 0x1421c7ba0
// Scaleform/GFx/AS3/Obj/Net/AS3_Obj_Net_All.cpp

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;

struct Value
{
    void* vtable;
    char gap[0x18];
};

struct Traits
{
    void* vtable;
    char gap[0xc8];
};

namespace InstanceTraits {

struct Traits : Scaleform::GFx::AS3::Traits
{
    void* Ns;
};

} // namespace InstanceTraits

extern "C" void* FUN_142080150(const InstanceTraits::Traits* t);
extern "C" void FUN_1420be0d0(Value* v, Object* obj);
extern "C" void FUN_142216e20(void* obj, const InstanceTraits::Traits& t);
extern "C" char DAT_142ec8690[];

namespace Instances {
namespace fl_events {

struct EventDispatcher
{
    void* VTable;
    char gap[0x50];
    unsigned long Flags;
    char tail[0xd8];
};

} // namespace fl_events

namespace fl_net {

struct Socket : fl_events::EventDispatcher
{
};

} // namespace fl_net
} // namespace Instances

namespace InstanceTraits {
namespace fl_net {

struct Socket
{
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};

void Socket::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    Instances::fl_net::Socket* obj = (Instances::fl_net::Socket*)FUN_142080150(&t);
    Instances::fl_net::Socket* p = obj;
    if (p) {
        FUN_142216e20(obj, t);
        p->VTable = DAT_142ec8690;
        union { unsigned long u; struct { unsigned long bits : 32; } b; } f;
        f.b.bits = p->Flags;
        f.b.bits = f.b.bits & ~0x1Cu;
        f.b.bits = f.b.bits | 3u;
        p->Flags = f.b.bits;
    } else {
        p = 0;
    }
    FUN_1420be0d0(&result, (Object*)p);
}

} // namespace fl_net
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c7ba0

// @f4 0x1421c7cb0
namespace f4m_1421c7cb0 {
void* FUN_142080150(void* object);
void* FUN_1421c3100(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_1421c7cb0(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_1421c3100(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_1421c7cb0

// @f4 0x1421c7cf0
namespace f4m_1421c7cf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char DAT_142ec91a0[];
Object* FUN_142080150(void*);
void FUN_1420be0d0(void*, Object*);
void FUN_142166f40(Object*, void*);

void FUN_1421c7cf0(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3));
    Object* value6;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m0 = DAT_142ec91a0;
        Object5* first = (Object5*)((uint8_t*)result->m28->m80->m10->m208 + 0x40);
        result->m40 = first;
        ((Object6*)first)->m18++;
        Object5* second = (Object5*)((uint8_t*)result->m28->m80->m10->m208 + 0x40);
        result->m48 = second;
        ((Object6*)second)->m18++;
        value6 = result;
    }
    else
    {
        value6 = 0;
    }
    FUN_1420be0d0(apArg2, value6);
}
}   // namespace f4m_1421c7cf0

// @f4 0x1421c7d90
namespace f4m_1421c7d90 {
extern unsigned char DAT_142ec8b00[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142166f40(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_1421c7d90(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142166f40(created, source);
        created->unknown000 = DAT_142ec8b00;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_1421c7d90

// @f4 0x1421c7df0
namespace f4m_1421c7df0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void FUN_1421c7df0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_1421c7df0

// @f4 0x1421c7e00
namespace f4m_1421c7e00 {
struct Range_1421c7e00
{
    uint64_t unk00;
    uint64_t end;
};

void FUN_1421c8470(void* self, uint64_t value);

void FUN_1421c7e00(Range_1421c7e00* range, uint64_t value)
{
    FUN_1421c8470(range, range->end - value);
}
}   // namespace f4m_1421c7e00

// @f4 0x1421c7e10
namespace f4m_1421c7e10 {
namespace Scaleform {

typedef size_t UPInt;

template <class T, int SID>
struct AllocatorGH {
};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    void PopBack() { Data.Resize(Data.Size - 1); }
    T& Back() { return Data.Data[Data.Size - 1]; }

    ArrayData<T, AllocatorGH<T, SID>, SizePolicy> Data;
};

namespace GFx {

    class SharedObjectVisitor {
    public:
        virtual ~SharedObjectVisitor();
        virtual void PopObject() = 0;

        int RefCount;
    };

    namespace AS3 {

        class VM;

        enum BuiltinTraitsType {
            Traits_Array = 7
        };

        class Traits {
        public:
            BuiltinTraitsType GetTraitsType() const { return TraitsType; }
            bool IsInstanceTraits() const { return (~(Flags >> 5) & 1) != 0; }

            void* vtable;
            uint64_t unk08[13];
            uint8_t Flags;
            uint8_t unk7x[7];
            BuiltinTraitsType TraitsType;
        };

        namespace Instances {
        namespace fl {
            class Object {
            public:
                const Traits& GetTraits() const { return *pTraits; }

                void* vtable;
                uint64_t unk08[4];
                Traits* pTraits;
            };
        }
        }

        class ASSharedObjectLoader : public SharedObjectVisitor {
        public:
            virtual void PopObject();

            VM* pVM;
            Instances::fl::Object* pData;
            Array<Instances::fl::Object*, 2, ArrayDefaultPolicy> ObjectStack;
            bool bArrayIsTop;
        };

        // src: PC_PDB_2019 0x1421c7e10
        void ASSharedObjectLoader::PopObject()
        {
            ObjectStack.PopBack();
            const Traits& tr = ObjectStack.Back()->GetTraits();
            bArrayIsTop = tr.GetTraitsType() == Traits_Array && tr.IsInstanceTraits();
        }

    }  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
}   // namespace f4m_1421c7e10
