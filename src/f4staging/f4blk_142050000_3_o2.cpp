// src/f4staging/f4blk_142050000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x142053090
namespace f4m_142053090 {
// The object whose flags select the path.
struct Self
{
    unsigned char padB8[0xb8];
    uint32_t flags;           // 0xb8
};

extern "C" void FUN_142203f40(Self* self);
extern "C" int32_t FUN_14226b950(Self* self, char flag);

// Runs the check and either clears the failure or calls the next stage.
extern "C" void FUN_142053090(Self* self)
{
    uint32_t flags = self->flags;
    bool first = ((flags >> 0x15) & 1) != 0;
    bool second = ((flags >> 0x16) & 1) != 0;
    int32_t result = FUN_14226b950(self, first && !second);
    if (result != -1)
    {
        if (result == 1)
            FUN_142203f40(self);
        return;
    }
    self->flags |= 0x400000;
}
}   // namespace f4m_142053090

// @f4 0x142053100
namespace f4m_142053100 {
// FUN_142053100: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142053100 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_142053100 a_pred);

void FUN_142053100(void* a_first, void* a_last, Less_142053100 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_142053100

// @f4 0x142053110
namespace f4m_142053110 {
// FUN_142053110: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be050. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142053110 {
};

void FUN_1420be050(void* a_first, void* a_last, Less_142053110 a_pred);

void FUN_142053110(void* a_first, void* a_last, Less_142053110 a_pred)
{
    FUN_1420be050(a_first, a_last, a_pred);
}
}   // namespace f4m_142053110

// @f4 0x142053120
namespace f4m_142053120 {
// FUN_142053120: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142053120 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_142053120 a_pred);

void FUN_142053120(void* a_first, void* a_last, Less_142053120 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_142053120

// @f4 0x142053130
namespace f4m_142053130 {
// src: PC_PDB_2019 0x142053130
namespace Scaleform { namespace GFx { namespace AS3 {
struct Array531;
struct SPtr531 { Array531*  pObject; };
struct Value531 {
 volatile uint32_t Flags;
 uint8_t pad04[4];
 uint64_t Bonus;
 uint64_t value0;
 volatile uint64_t value1;
 void PickUnsafe(SPtr531& v);
};
struct Uninitialized531 { uint64_t a; volatile uint64_t x; Uninitialized531() {} };
void Value531::PickUnsafe(SPtr531& v) {
 Uninitialized531 u;
 uint32_t f = Flags;
 uint64_t p = (uint64_t)v.pObject;
 Flags=(f&0xffffffec)|0xc; value0=p; value1=u.x; v.pObject=nullptr;
}
} } }
}   // namespace f4m_142053130

// @f4 0x142053160
namespace f4m_142053160 {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union ValuePayload_142053160
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	ValuePayload_142053160(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct TaggedValue_142053160
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  m_bonus;       // 08
	ValuePayload_142053160 m_payload;     // 10

	void FUN_142053160(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void TaggedValue_142053160::FUN_142053160(void* a_pointer)
{
	m_kind = 12;
	m_payload = ValuePayload_142053160(a_pointer);
}
}   // namespace f4m_142053160

// @f4 0x142053180
namespace f4m_142053180 {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union ValuePayload_142053180
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	ValuePayload_142053180(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct TaggedValue_142053180
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  m_bonus;       // 08
	ValuePayload_142053180 m_payload;     // 10

	void FUN_142053180(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void TaggedValue_142053180::FUN_142053180(void* a_pointer)
{
	m_kind = 12;
	m_payload = ValuePayload_142053180(a_pointer);
}
}   // namespace f4m_142053180

// @f4 0x1420531a0
namespace f4m_1420531a0 {
// FUN_1420531a0: a sort entry point: passes the range and the (empty) comparison object on to FUN_14219a230. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1420531a0 {
};

void FUN_14219a230(void* a_first, void* a_last, Less_1420531a0 a_pred);

void FUN_1420531a0(void* a_first, void* a_last, Less_1420531a0 a_pred)
{
    FUN_14219a230(a_first, a_last, a_pred);
}
}   // namespace f4m_1420531a0

// @f4 0x1420531b0
namespace f4m_1420531b0 {
// FUN_1420531b0: a sort entry point: passes the range and the (empty) comparison object on to FUN_14219a1d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1420531b0 {
};

void FUN_14219a1d0(void* a_first, void* a_last, Less_1420531b0 a_pred);

void FUN_1420531b0(void* a_first, void* a_last, Less_1420531b0 a_pred)
{
    FUN_14219a1d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1420531b0

// @f4 0x1420531c0
namespace f4m_1420531c0 {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union ValuePayload_1420531c0
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	ValuePayload_1420531c0(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct TaggedValue_1420531c0
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  m_bonus;       // 08
	ValuePayload_1420531c0 m_payload;     // 10

	void FUN_1420531c0(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void TaggedValue_1420531c0::FUN_1420531c0(void* a_pointer)
{
	m_kind = 12;
	m_payload = ValuePayload_1420531c0(a_pointer);
}
}   // namespace f4m_1420531c0

// @f4 0x1420531e0
namespace f4m_1420531e0 {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union ValuePayload_1420531e0
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	ValuePayload_1420531e0(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct TaggedValue_1420531e0
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  m_bonus;       // 08
	ValuePayload_1420531e0 m_payload;     // 10

	void FUN_1420531e0(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void TaggedValue_1420531e0::FUN_1420531e0(void* a_pointer)
{
	m_kind = 12;
	m_payload = ValuePayload_1420531e0(a_pointer);
}
}   // namespace f4m_1420531e0

// @f4 0x142053200
namespace f4m_142053200 {
// FUN_142053200: a sort entry point: passes the range and the (empty) comparison object on to FUN_14219a1f0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142053200 {
};

void FUN_14219a1f0(void* a_first, void* a_last, Less_142053200 a_pred);

void FUN_142053200(void* a_first, void* a_last, Less_142053200 a_pred)
{
    FUN_14219a1f0(a_first, a_last, a_pred);
}
}   // namespace f4m_142053200

// @f4 0x142053210
namespace f4m_142053210 {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union ValuePayload_142053210
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	ValuePayload_142053210(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct TaggedValue_142053210
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  m_bonus;       // 08
	ValuePayload_142053210 m_payload;     // 10

	void FUN_142053210(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void TaggedValue_142053210::FUN_142053210(void* a_pointer)
{
	m_kind = 12;
	m_payload = ValuePayload_142053210(a_pointer);
}
}   // namespace f4m_142053210

// @f4 0x1420533f0
namespace f4m_1420533f0 {
struct ResourceKey
{
    void* dispatch;
    void* owner;
    uint64_t state;
    uint32_t referenceCount;

    void FUN_1421aca00();
};

struct KeyReference
{
    ResourceKey* key;

    void Release()
    {
        ResourceKey* retainedKey = key;
        if (--retainedKey->referenceCount == 0)
            retainedKey->FUN_1421aca00();
    }
};

struct ResourceLibrary;
struct ResourceData;
struct ResourceOwner
{
    virtual void* GetType();
    virtual void AddRef();
    virtual void Release();
    virtual void* GetName();
    virtual KeyReference* GetKey(KeyReference* result);

    uint8_t ownerState[0xc0];
    ResourceData* resource;
};

struct ResourceRequest
{
    uint8_t requestState[0xc8];
    ResourceOwner* owner;
};

struct ResourceContext
{
    uint8_t contextState[0x30];
    ResourceLibrary* library;
};

void FUN_14207a0f0(ResourceLibrary** library, KeyReference* key,
                   ResourceData* resource, ResourceRequest** request);

struct ResourceLoader
{
    uint8_t loaderState[0x198];
    ResourceContext* context;

    ResourceRequest** FUN_1420533f0(ResourceRequest** output, ResourceRequest* request);
};

ResourceRequest** ResourceLoader::FUN_1420533f0(ResourceRequest** output, ResourceRequest* request)
{
    ResourceContext* resourceContext = context;
    ResourceOwner* owner = request->owner;
    ResourceData* resource = owner->resource;
    ResourceRequest* entry;
    KeyReference key;
    KeyReference* resourceKey = owner->GetKey(&key);
    entry = request;
    FUN_14207a0f0(&resourceContext->library, resourceKey, resource, &entry);
    key.Release();
    *output = request;
    return output;
}
}   // namespace f4m_1420533f0

// @f4 0x1420534d0
namespace f4m_1420534d0 {
namespace Scaleform { namespace GFx {

// src: Scaleform SDK (ASStringNode: data, manager, next, ref count)
struct ASStringNode
{
    const char* data;        // 00
    void* manager;           // 08
    ASStringNode* nextAlloc; // 10
    uint32_t refCount;       // 18

    void Release()
    {
        if (--refCount == 0)
            FUN_1421aca00(this);
    }
    static void FUN_1421aca00(ASStringNode* node) throw();
};

// src: Scaleform SDK (ASString: a ref-counted handle to an ASStringNode)
class ASString
{
public:
    ~ASString() throw() { node->Release(); }

    ASStringNode* node;
};

namespace AS3 {

class Traits;

// An AS3 object: its traits sit at +0xc8.
struct Object
{
    char unknown[0xc8];
    Traits* traits;  // c8
};

class Traits
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual ASString GetName() const throw();

    char unknown[0xc0];
    void* ns;  // c8
};

void FUN_14207a0f0(void* entries, const ASString& name, void* ns, Object* const& object) throw();

struct ObjectTable
{
    void Add(const ASString& name, void* ns, Object* object)
    {
        FUN_14207a0f0(entries, name, ns, object);
    }

    char unknown[0x30];
    char entries[1];  // 30
};


struct ObjectRef
{
    ObjectRef(Object* object) : object(object) {}
    Object* object;
};

class Owner
{
public:
    ObjectRef FUN_1420534d0(Object* object);

    char unknown[0x198];
    ObjectTable* table;  // 198
};

ObjectRef Owner::FUN_1420534d0(Object* object)
{
    ObjectTable* t = table;
    Traits* traits = object->traits;
    void* ns = traits->ns;
    t->Add(traits->GetName(), ns, object);
    return ObjectRef(object);
}

}}}
}   // namespace f4m_1420534d0

// @f4 0x142053620
namespace f4m_142053620 {
// FUN_142053620
struct Counted_142053620 {
    char pad[0x18];
    int refCount;
};

struct Inner_142053620 {
    char pad[0xc8];
    void* field_c8;
};

struct Mid_142053620 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* GetThing(Counted_142053620** out);
    char pad[0xc8 - 8];
    void* field_c8;
};

struct Arg_142053620 {
    char pad[0xc8];
    Mid_142053620* mid;
};

struct Sub_142053620 {
    char pad[0x30];
    char table[1];
};

struct Owner_142053620 {
    char pad[0x198];
    Sub_142053620* sub;
};

struct Wrap_142053620 {
    Arg_142053620* p;
    Wrap_142053620(Arg_142053620* a) : p(a) {}
    Wrap_142053620(const Wrap_142053620& o) : p(o.p) {}
};
void FUN_14207a0f0(void* table, void* a, void* b, Wrap_142053620 c);
void FUN_1421aca00(void* p);

struct Out_142053620 {
    Arg_142053620* arg;
};

struct Holder_142053620 {
    char pad[0x198];
    Sub_142053620* sub;
    Out_142053620* FUN_142053620(Out_142053620* out, Arg_142053620* arg);
};

Out_142053620* Holder_142053620::FUN_142053620(Out_142053620* out, Arg_142053620* arg)
{
    Sub_142053620* s = sub;
    Mid_142053620* mid = arg->mid;
    void* fld = mid->field_c8;
    Counted_142053620* tmp;
    void* r = mid->GetThing(&tmp);
    FUN_14207a0f0(s->table, r, fld, Wrap_142053620(arg));
    Counted_142053620* t = tmp;
    if (--t->refCount == 0)
        FUN_1421aca00(t);
    out->arg = arg;
    return out;
}
}   // namespace f4m_142053620

// @f4 0x142053850
namespace f4m_142053850 {
struct Owner;

// FUN_14207a0f0 and FUN_1421aca00 are engine helpers bound by address in the symbol map.
void FUN_14207a0f0(void* a1, void* a2, void* a3, Owner** a4);
void FUN_1421aca00(void* a1);

// A handle whose lifetime is tracked by a reference count at offset 0x18.
struct RefCounted {
    char reserved[0x18];
    uint32_t refCount;
};

// An interface whose fifth virtual slot hands out a reference-counted handle and
// returns an auxiliary context pointer.  src: vtable layout at the call site.
struct HandleProvider {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void* acquire(RefCounted** out) = 0;

    char reserved[0xc0];
    void* sibling;
};

// The owner object referenced by the third argument.
struct Owner {
    char reserved[0xc8];
    HandleProvider* provider;
};

// The sub-object of the first argument's node whose address is handed onward.
struct Node {
    char reserved[0x30];
    char entry[8];
};

struct Self {
    char reserved[0x198];
    Node* node;
};

// FUN_142053850: name kept at the bound address; real name unknown (Q9).
Owner** FUN_142053850(Self* self, Owner** out, Owner* value) {
    Node* node = self->node;
    HandleProvider* provider = value->provider;
    void* sibling = provider->sibling;
    Owner* slot;
    RefCounted* ref;
    void* context = provider->acquire(&ref);
    slot = value;
    FUN_14207a0f0(&node->entry, context, sibling, &slot);
    RefCounted* doomed = ref;
    if (--doomed->refCount == 0)
        FUN_1421aca00(doomed);
    *out = value;
    return out;
}
}   // namespace f4m_142053850

// @f4 0x1420539a0
namespace f4m_1420539a0 {
struct ResourceKey
{
    void* dispatch;
    void* owner;
    uint64_t state;
    uint32_t referenceCount;

    void FUN_1421aca00();
};

struct KeyReference
{
    ResourceKey* key;

    void Release()
    {
        ResourceKey* retainedKey = key;
        if (--retainedKey->referenceCount == 0)
            retainedKey->FUN_1421aca00();
    }
};

struct ResourceLibrary;
struct ResourceData;
struct ResourceOwner
{
    virtual void* GetType();
    virtual void AddRef();
    virtual void Release();
    virtual void* GetName();
    virtual KeyReference* GetKey(KeyReference* result);

    uint8_t ownerState[0xc0];
    ResourceData* resource;
};

struct ResourceRequest
{
    uint8_t requestState[0xc8];
    ResourceOwner* owner;
};

struct ResourceContext
{
    uint8_t contextState[0x30];
    ResourceLibrary* library;
};

void FUN_14207a0f0(ResourceLibrary** library, KeyReference* key,
                   ResourceData* resource, ResourceRequest** request);

struct ResourceLoader
{
    uint8_t loaderState[0x198];
    ResourceContext* context;

    ResourceRequest** FUN_1420539a0(ResourceRequest** output, ResourceRequest* request);
};

ResourceRequest** ResourceLoader::FUN_1420539a0(ResourceRequest** output, ResourceRequest* request)
{
    ResourceContext* resourceContext = context;
    ResourceOwner* owner = request->owner;
    ResourceData* resource = owner->resource;
    ResourceRequest* entry;
    KeyReference key;
    KeyReference* resourceKey = owner->GetKey(&key);
    entry = request;
    FUN_14207a0f0(&resourceContext->library, resourceKey, resource, &entry);
    key.Release();
    *output = request;
    return output;
}
}   // namespace f4m_1420539a0

// @f4 0x142053c30
namespace f4m_142053c30 {
// src: PC_PDB_2019 0x142053c30

struct HashEntry {
    int64_t NextInChain;
    uint64_t Index;
    uint64_t Key;
    uint64_t Value;
};

struct HashTable {
    uint64_t EntryCount;
    uint64_t SizeMask;
    HashEntry Entries[1];
};

struct HashSetBase {
    HashTable* pTable;
};

static inline uint64_t hashPtr(const void* keyPtr) {
    const uint8_t* p = (const uint8_t*)keyPtr;
    uint64_t i = 8;
    uint64_t h = 0x1505;
    while (i) {
        --i;
        h = h * 0x1003f + p[i];
    }
    return h;
}

void target_142053c30(HashSetBase* self, const uint64_t* key) {
    HashTable* t = self->pTable;
    if (!t) {
        return;
    }

    uint64_t hash = hashPtr(key);
    uint64_t idx = hash & t->SizeMask;
    HashEntry* e = &t->Entries[idx];
    if (e->NextInChain == -2 || e->Index != idx) {
        return;
    }

    uint64_t rootIdx = idx;
    int64_t prevIdx = -1;
    for (;;) {
        if (e->Index == rootIdx && e->Key == *key) {
            int64_t next = e->NextInChain;
            if (rootIdx == idx) {
                if (next != -1) {
                    e->NextInChain = -2;
                    HashEntry* n = &t->Entries[next];
                    *e = *n;
                    e = n;
                }
            } else {
                t->Entries[prevIdx].NextInChain = next;
            }
            e->NextInChain = -2;
            --self->pTable->EntryCount;
            return;
        }
        prevIdx = (int64_t)idx;
        idx = (uint64_t)e->NextInChain;
        if ((int64_t)idx == -1) {
            return;
        }
        e = &t->Entries[idx];
    }
}
}   // namespace f4m_142053c30

// @f4 0x142053e60
namespace f4m_142053e60 {
// src: PC_PDB_2019 0x142053e60
// Removes the node with a matching key from a dynamic-attribute hash set: finds the
// key's bucket, follows the collision chain and moves a chained node into a freed slot.

extern "C" void FUN_142068ad0(void* pnode);                    // ~HashNode<DynAttrsKey, Value, HashFunctor>
extern "C" void FUN_14205af00(void* pnode, const void* psrc);  // HashNode<...>(const HashNode&)

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Interned string node; the cached hash word lives at +0x1c.
class ASStringNode
{
public:
    char            Text[0x1c];
    unsigned int    HashCode;
};

// Handle to an interned string node.
class ASString
{
public:
    unsigned __int64 GetHash() const { return pNode->HashCode & 0xffffff; }
    bool operator==(const ASString& other) const { return pNode == other.pNode; }

    ASStringNode*   pNode;
};

// Key of a dynamic property: the attribute flags plus the property name.
struct DynAttrsKey
{
    struct HashFunctor
    {
        unsigned __int64 operator()(const DynAttrsKey& key) const { return key.Name.GetHash(); }
    };

    bool operator==(const DynAttrsKey& other) const { return Name == other.Name; }

    mutable unsigned long Flags;
    ASString              Name;
};

// Storage of one ActionScript value; only its size matters for a node copy.
struct Value
{
    char    Storage[0x20];
};

} // AS3
} // GFx

// One (key, value) pair of a hash table.
template<class K, class V, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template<class T>
        unsigned __int64 operator()(const T& data) const { return data.GetHash(); }
    };

    struct NodeAltHashF
    {
        template<class T>
        unsigned __int64 operator()(const T& data) const { return HashF()(data); }
    };

    template<class T>
    bool operator==(const T& src) const { return First == src; }

    K   First;
    V   Second;
};

// Hash table entry that caches the hash of its node.
template<class Node, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue)
    {
        FUN_14205af00(&Value, &e.Value);
    }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

    void Clear()
    {
        FUN_142068ad0(&Value);
        NextInChain = -2;
    }

    __int64             NextInChain;
    unsigned __int64    HashValue;
    Node                Value;
};

typedef HashNode<GFx::AS3::DynAttrsKey, GFx::AS3::Value, GFx::AS3::DynAttrsKey::HashFunctor> DynAttrsNode;
typedef HashsetCachedNodeEntry<DynAttrsNode, DynAttrsNode::NodeHashF> DynAttrsEntry;

// Dynamic-attribute hash set of an AS3 Object.
struct DynAttrsSet
{
    struct TableType
    {
        unsigned __int64    EntryCount;
        unsigned __int64    SizeMask;
    };

    DynAttrsEntry& E(unsigned __int64 index)
    {
        return *(((DynAttrsEntry*)(pTable + 1)) + index);
    }

    TableType*  pTable;
};

} // Scaleform

void FUN_142053e60(Scaleform::DynAttrsSet* self, const Scaleform::GFx::AS3::DynAttrsKey& key)
{
    typedef Scaleform::DynAttrsEntry Entry;

    if (self->pTable == NULL)
        return;

    unsigned __int64 hashValue = Scaleform::DynAttrsNode::NodeAltHashF()(key);
    __int64          index     = (__int64)(hashValue & self->pTable->SizeMask);

    Entry* e = &self->E((unsigned __int64)index);

    if (e->IsEmpty() || (e->GetCachedHash(self->pTable->SizeMask) != (unsigned __int64)index))
        return;

    __int64 naturalIndex = index;
    __int64 prevIndex    = -1;

    while ((e->GetCachedHash(self->pTable->SizeMask) != (unsigned __int64)naturalIndex) ||
           !(e->Value == key))
    {
        prevIndex = index;
        index     = e->NextInChain;
        if (index == -1)
            return;
        e = &self->E((unsigned __int64)index);
    }

    if (naturalIndex == index)
    {
        if (!e->IsEndOfChain())
        {
            Entry* enext = &self->E((unsigned __int64)e->NextInChain);
            e->Clear();
            new (e) Entry(*enext);
            e = enext;
        }
    }
    else
    {
        self->E((unsigned __int64)prevIndex).NextInChain = e->NextInChain;
    }

    e->Clear();
    self->pTable->EntryCount--;
}
}   // namespace f4m_142053e60

// @f4 0x142053f70
namespace f4m_142053f70 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;

    namespace GFx
    {
        struct ASStringNode
        {
            const char* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            UInt32 GetHash() const { return pNode->HashFlags & 0xFFFFFF; }
            bool operator==(const ASString& o) const { return pNode == o.pNode; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        enum NamespaceKind { NS_Public = 0 };

                        NamespaceKind GetKind() const { return static_cast<NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }
                        bool operator==(const Namespace& o) const { return o.Uri == Uri && Kind == o.Kind; }
                        UPInt GetHash() const { return (UInt32)GetKind() ^ (Uri.GetHash() << 2); }

                        void* unk00[5];
                        SPInt Kind : 4;
                        void* unk30;
                        ASString Uri;
                    };
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }

            struct Key
            {
                bool operator==(const Key& o) const { return Name == o.Name && *o.pNs == *pNs; }

                ASString Name;
                const Instances::fl::Namespace* pNs;
            };

            struct KeyHashF
            {
                UPInt operator()(const Key& k) const
                {
                    return k.Name.GetHash() ^ k.pNs->GetHash();
                }
            };

            struct Node
            {
                bool operator==(const Key& k) const { return First == k; }

                Key First;
                ClassTraits::Traits* Second;
            };

            struct Entry
            {
                bool IsEmpty() const { return NextInChain == -2; }
                bool IsEndOfChain() const { return NextInChain == -1; }
                UPInt GetCachedHash(UPInt) const { return HashValue; }
                // Clear()
                void FUN_142084810();
                // HashsetCachedNodeEntry(const HashsetCachedNodeEntry&)
                void FUN_14205ba50(const Entry& e);

                SPInt NextInChain;
                UPInt HashValue;
                Node Value;
            };

            struct HashSet
            {
                struct TableType
                {
                    UPInt EntryCount;
                    UPInt SizeMask;
                };

                Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }

                void FUN_142053f70(const Key& key);

                TableType* pTable;
            };

            // src: PC_PDB_2019 0x142053f70 (HashSetBase<...MultinameHash<Traits*,329>::Key...>::RemoveAlt<Key>)
            void HashSet::FUN_142053f70(const Key& key)
            {
                if (pTable == 0)
                    return;

                UPInt hashValue = KeyHashF()(key);
                SPInt index = hashValue & pTable->SizeMask;

                Entry* e = &E(index);

                if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != (UPInt)index))
                    return;

                SPInt naturalIndex = index;
                SPInt prevIndex = -1;

                while ((e->GetCachedHash(pTable->SizeMask) != (UPInt)naturalIndex) || !(e->Value == key))
                {
                    prevIndex = index;
                    index = e->NextInChain;
                    if (index == -1)
                        return;
                    e = &E(index);
                }

                if (naturalIndex == index)
                {
                    if (!e->IsEndOfChain())
                    {
                        Entry* enext = &E(e->NextInChain);
                        e->FUN_142084810();
                        e->FUN_14205ba50(*enext);
                        e = enext;
                    }
                }
                else
                {
                    E(prevIndex).NextInChain = e->NextInChain;
                }

                e->FUN_142084810();
                pTable->EntryCount--;
            }
        }
    }
}
}   // namespace f4m_142053f70
