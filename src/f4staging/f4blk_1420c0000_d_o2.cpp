// src/f4staging/f4blk_1420c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>

// @f4 0x1420cd1f0
namespace f4m_1420cd1f0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420cd1f0() {
}
}   // namespace f4m_1420cd1f0

// @f4 0x1420cd200
namespace f4m_1420cd200 {
uint64_t FUN_1420cd200(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}
}   // namespace f4m_1420cd200

// @f4 0x1420cd230
namespace f4m_1420cd230 {
uint64_t FUN_1420cd230(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}
}   // namespace f4m_1420cd230

// @f4 0x1420cd260
namespace f4m_1420cd260 {
uint64_t FUN_1420cd260(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}
}   // namespace f4m_1420cd260

// @f4 0x1420cd290
namespace f4m_1420cd290 {
uint64_t FUN_1420cd290(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}
}   // namespace f4m_1420cd290

// @f4 0x1420cd2c0
namespace f4m_1420cd2c0 {
uint64_t FUN_1420cd2c0(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}
}   // namespace f4m_1420cd2c0

// @f4 0x1420cd2f0
namespace f4m_1420cd2f0 {
uint64_t FUN_1420cd2f0(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}
}   // namespace f4m_1420cd2f0

// @f4 0x1420cd320
namespace f4m_1420cd320 {
uint64_t FUN_1420cd320(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}
}   // namespace f4m_1420cd320

// @f4 0x1420cd350
namespace f4m_1420cd350 {
uint64_t FUN_1420cd350(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}
}   // namespace f4m_1420cd350

// @f4 0x1420cd710
namespace f4m_1420cd710 {
void FUN_142937ab0(void*, void*);

void* FUN_1420cd710(void* apArg1, void* apArg2)
{
    FUN_142937ab0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1420cd710

// @f4 0x1420cd730
namespace f4m_1420cd730 {
extern "C" int _vsnprintf_s(char* buffer, size_t sizeOfBuffer, size_t count, const char* format, va_list args);

int64_t FUN_1420cd730(char* buffer, size_t bufferSize, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = _vsnprintf_s(buffer, bufferSize, (size_t)-1, format, args);
    va_end(args);

    if (result == -1) {
        buffer[bufferSize - 1] = 0;
        return (int64_t)(bufferSize - 1);
    }
    return result;
}
}   // namespace f4m_1420cd730

// @f4 0x1420cd7d0
namespace f4m_1420cd7d0 {
namespace Scaleform { namespace GFx { namespace AS3 {

template<int SIZE> class RefCountCollector;

template<int SIZE> class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    bool IsMarked() const { return (refCount & 0x70000000) != 0; }
    void ClearMark() { refCount &= ~0x70000000; }

    uint64_t unk08;
    RefCountBaseGC* prev;           // 0x10
    RefCountBaseGC* next;           // 0x18
    union                           // 0x20
    {
        mutable unsigned int refCount;
        struct
        {
            unsigned int count : 22;
            unsigned int buffered : 1;
            unsigned int unkBit23 : 1;
            unsigned int inList : 1;
            unsigned int unkBits25 : 3;
            unsigned int state : 3;
            unsigned int unkBit31 : 1;
        } bits;
    };
};
template<int SIZE> class RefCountCollector
{
public:
    void AddToList(const RefCountBaseGC<SIZE>* object);
    void ReinsertToList(const RefCountBaseGC<SIZE>* object);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78;
    RefCountBaseGC<SIZE>* currentRoot;      // 0x80
};

// Visitor of the cycle collector: gives back the reference the parent holds on the child and moves a listed child
// to the end of the current list.
void FUN_1420cd7d0(RefCountCollector<328>* collector, RefCountBaseGC<328>* const* child)
{
    ++(*child)->refCount;
    if ((*child)->IsMarked())
    {
        (*child)->ClearMark();
        RefCountBaseGC<328>* object = *child;
        if (object->bits.inList)
        {
            object->next->prev = object->prev;
            object->prev->next = object->next;
            object->next = collector->currentRoot->prev->next;
            object->prev = collector->currentRoot->prev;
            collector->currentRoot->prev->next = object;
            collector->currentRoot->prev = object;
        }
    }
}

} } }
}   // namespace f4m_1420cd7d0

// @f4 0x1420cd850
namespace f4m_1420cd850 {
namespace Scaleform { namespace GFx { namespace AS3 {

template<int SIZE> class RefCountCollector;

template<int SIZE> class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    unsigned int GetState() const { return (refCount >> 28) & 7; }
    void SetState(unsigned int newState) { refCount &= 0x8fffffff; refCount |= newState << 28; }

    uint64_t unk08;
    RefCountBaseGC* prev;           // 0x10
    RefCountBaseGC* next;           // 0x18
    union                           // 0x20
    {
        mutable unsigned int refCount;
        struct
        {
            unsigned int count : 22;
            unsigned int buffered : 1;
            unsigned int unkBit23 : 1;
            unsigned int inList : 1;
            unsigned int unkBits25 : 3;
            unsigned int state : 3;
            unsigned int unkBit31 : 1;
        } bits;
    };
};
template<int SIZE> class RefCountCollector
{
public:
    void AddToList(const RefCountBaseGC<SIZE>* object);
    void ReinsertToList(const RefCountBaseGC<SIZE>* object);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78;
    RefCountBaseGC<SIZE>* currentRoot;      // 0x80
};

// Visitor of the cycle collector: gives back the reference the parent holds on the child and lists a child that
// still takes part in the collection again.
void FUN_1420cd850(RefCountCollector<328>* collector, RefCountBaseGC<328>* const* child)
{
    ++(*child)->refCount;
    const unsigned int state = (*child)->GetState();
    if (state != 5 && state != 0)
    {
        (*child)->SetState(5);
        collector->ReinsertToList(*child);
    }
}

} } }
}   // namespace f4m_1420cd850

// @f4 0x1420cd8a0
namespace f4m_1420cd8a0 {
struct Inner_1420cd8a0
{
    uint8_t unk00[0xe0];
    uint32_t value;
};

struct Middle_1420cd8a0
{
    uint8_t unk00[0x20];
    Inner_1420cd8a0* inner;
};

struct Outer_1420cd8a0
{
    uint8_t unk00[0x40];
    Middle_1420cd8a0* middle;
};

void FUN_1420cd8a0(Outer_1420cd8a0* outer, int mode)
{
    switch (mode)
    {
    case 0:
        mode = 8;
        break;
    case 1:
        mode = 0x10;
        break;
    case 2:
        mode = 0x20;
        break;
    default:
        mode = 0;
        break;
    }

    Middle_1420cd8a0* middle = outer->middle;
    Inner_1420cd8a0* inner = middle->inner;
    inner->value = (mode & 0xfffffffb) | 8;
}
}   // namespace f4m_1420cd8a0

// @f4 0x1420cd8e0
namespace f4m_1420cd8e0 {
// src: PC_PDB_2019 0x1420cd8e0
namespace Scaleform {
namespace GFx {
namespace AS3 {

class SocketBuffer {
public:
    virtual int Seek(int offset, int origin);
private:
    __int64 unk08;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    int readPosition;
};

int SocketBuffer::Seek(int offset, int origin) {
    readPosition = offset;
    return offset;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420cd8e0

// @f4 0x1420cd8f0
namespace f4m_1420cd8f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(int, int);
};


void FUN_1420cd8f0(Object* apArg1)
{
    apArg1->vf14(0, 0);
}
}   // namespace f4m_1420cd8f0

// @f4 0x1420cd920
namespace f4m_1420cd920 {
// src: reasoned (bit array: set or clear one bit of self->m_pBits[index >> 3])

struct Bits
{
    unsigned char* m_pBits;      // +0x00
};

void FUN_1420cd920(Bits* self, unsigned int index, bool set)
{
    if (set)
        self->m_pBits[index >> 3] |= (unsigned char)(1 << (index & 7));
    else
        self->m_pBits[index >> 3] &= (unsigned char)~(1 << (index & 7));
}
}   // namespace f4m_1420cd920

// @f4 0x1420cd970
namespace f4m_1420cd970 {
struct BitArray
{
    uint8_t* data;
};

void FUN_1420cd970(const BitArray* array, uint32_t index)
{
    array->data[index >> 3] |= static_cast<uint8_t>(1U << (index & 7));
}
}   // namespace f4m_1420cd970

// @f4 0x1420cd990
namespace f4m_1420cd990 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_1420543a0(void*, void*, void*);

void FUN_1420cd990(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    FUN_1420543a0(apArg1, apArg1, &tmp);
}
}   // namespace f4m_1420cd990

// @f4 0x1420cd9b0
namespace f4m_1420cd9b0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_142054490(Object*, void*, void*);

void FUN_1420cd9b0(Object* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m0 = apArg2;
    void* value = apArg1->m8;
    tmp.m8 = apArg3;
    FUN_142054490(apArg1, value, &tmp);
}
}   // namespace f4m_1420cd9b0

// @f4 0x1420cd9e0
namespace f4m_1420cd9e0 {
struct Node_1420cd9e0
{
    uint8_t unk00[0x18];
    int32_t refCount;
    uint32_t hash;
};

struct NodeValue_1420cd9e0
{
    Node_1420cd9e0* node;
    uint64_t value;
};

struct Entry_1420cd9e0
{
    int64_t next;
    NodeValue_1420cd9e0 data;
};

struct Table_1420cd9e0
{
    uint64_t unk00;
    uint64_t mask;
    Entry_1420cd9e0 entries[1];
};

struct Context_1420cd9e0
{
    Table_1420cd9e0* table;
    uint64_t FUN_1420cd9e0(Node_1420cd9e0** __restrict keyPtr, uint64_t* valuePtr) throw();
};

struct Local_1420cd9e0
{
    Node_1420cd9e0** keyPtr;
    uint64_t* valuePtr;
};

extern "C" void FUN_1421aca00(Node_1420cd9e0* node);
extern "C" uint64_t FUN_142057420(Context_1420cd9e0* first, Context_1420cd9e0* second, Local_1420cd9e0* args, uint64_t hash) throw();
uint64_t Context_1420cd9e0::FUN_1420cd9e0(Node_1420cd9e0** keyPtr, uint64_t* valuePtr)
{
    Node_1420cd9e0* __restrict key = *keyPtr;
    Table_1420cd9e0* table = this->table;
    uint64_t* value = valuePtr;
    uint64_t hash = key->hash;
    Context_1420cd9e0* self = this;
    Local_1420cd9e0 args;
    (&args.keyPtr)[0] = keyPtr;
    args.valuePtr = valuePtr;

    if (table == 0)
        goto fail;

    uint64_t mask = table->mask;
    uint64_t index = mask & hash;
    int64_t slot = (int64_t)index;
    Entry_1420cd9e0* entry = &table->entries[index];

    if ((&entry->next)[0] == -2)
        goto fail;

    Node_1420cd9e0* node = entry->data.node;
    if (((&node->hash)[0] & mask) != index)
        goto fail;

    for (;;)
    {
        node = entry->data.node;
        if (((&node->hash)[0] & mask) == index && node == key)
        {
            if (slot < 0)
                goto fail;
            key->refCount++;
            NodeValue_1420cd9e0* data = &table->entries[slot].data;
            Node_1420cd9e0* old = data->node;
            if (--old->refCount == 0)
                FUN_1421aca00(old);
            (&data->node)[0] = key;
            uint64_t result = *value;
            (&data->value)[0] = result;
            return result;
        }
        int64_t next = (&entry->next)[0];
        if (-1 == next)
            goto fail;
        slot = next;
        entry = &*((&table->entries)[0] + next);
    }

fail:
    return FUN_142057420(self, self, &args, hash);
}
}   // namespace f4m_1420cd9e0

// @f4 0x1420cdae0
namespace f4m_1420cdae0 {
// src: PC_PDB_2019 0x1420cdae0

namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

namespace GFx {

struct ASStringNode {
    char pad[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;

    void ReleaseNode();

    void AddRef() {
        RefCount++;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ASString& operator=(const ASString& src) {
        ASStringNode* pnew = src.pNode;
        pnew->AddRef();
        pNode->Release();
        pNode = pnew;
        return *this;
    }

    bool operator==(const ASString& str) const {
        return pNode == str.pNode;
    }
};

struct ASStringHashFunctor {
    UPInt operator()(const ASString& data) const {
        return data.pNode->HashFlags;
    }
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];

    void Assign(const Value& other);
};

} // namespace AS3
} // namespace GFx

template <class T, int SID>
struct AllocatorLH {};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeRef {
        const C* pFirst;
        const U* pSecond;

        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
    };

    struct NodeHashF {
        UPInt operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
        UPInt operator()(const NodeRef& data) const {
            return HashF()(*data.pFirst);
        }
    };

    struct NodeAltHashF {};

    void operator=(const NodeRef& src) {
        const C* pFirst = src.pFirst;
        const U* pSecond = src.pSecond;
        First = *pFirst;
        Second.Assign(*pSecond);
    }

    bool operator==(const NodeRef& src) const {
        return First == *src.pFirst;
    }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    SPInt NextInChain;
    T Value;

    bool IsEmpty() const {
        return NextInChain == -2;
    }

    bool IsEndOfChain() const {
        return NextInChain == -1;
    }

    UPInt GetCachedHash(UPInt maskValue) const {
        return HashF()(Value) & maskValue;
    }
};

template <class T, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
        Entry Entries[1];
    };

    TableType* pTable;

    Entry& E(UPInt index) {
        return pTable->Entries[index];
    }

    const Entry& E(UPInt index) const {
        return pTable->Entries[index];
    }

    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const {
        UPInt index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index)) {
            return -1;
        }
        for (;;) {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key)) {
                return (SPInt)index;
            }
            index = (UPInt)e->NextInChain;
            if ((SPInt)index == -1) {
                break;
            }
            e = &E(index);
        }
        return -1;
    }

    template <class K>
    void Set(void* pmemAddr, const K& key, UPInt hashValue) {
        SPInt index = (SPInt)-1;
        if (pTable != 0) {
            index = findIndexCore(key, hashValue & pTable->SizeMask);
        }
        if (index >= 0) {
            E((UPInt)index).Value = key;
        } else {
            add(pmemAddr, key, hashValue);
        }
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, UPInt hashValue);
};

template <class T, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<T, HashF, AltHashF, Allocator, Entry> {
public:
    template <class K>
    void Set(void* pmemAddr, const K& key, UPInt hashValue) {
        HashSetBase<T, HashF, AltHashF, Allocator, Entry>::Set(pmemAddr, key, hashValue);
    }
};

template <
    class C,
    class U,
    class HashF,
    class Allocator,
    class HashNodeT,
    class Entry,
    class Container
>
class Hash {
public:
    Container mHash;

    void Set(const C& key, const U& value);
};

typedef HashNode<GFx::ASString, GFx::AS3::Value, GFx::ASStringHashFunctor> AS3ValueHashNode;
typedef HashsetNodeEntry<AS3ValueHashNode, AS3ValueHashNode::NodeHashF> AS3ValueHashEntry;
typedef HashSet<
    AS3ValueHashNode,
    AS3ValueHashNode::NodeHashF,
    AS3ValueHashNode::NodeAltHashF,
    AllocatorLH<GFx::ASString, 324>,
    AS3ValueHashEntry
> AS3ValueHashSet;

template <>
void Hash<
    GFx::ASString,
    GFx::AS3::Value,
    GFx::ASStringHashFunctor,
    AllocatorLH<GFx::ASString, 324>,
    AS3ValueHashNode,
    AS3ValueHashEntry,
    AS3ValueHashSet
>::Set(const GFx::ASString& key, const GFx::AS3::Value& value) {
    UPInt hashValue = GFx::ASStringHashFunctor()(key);
    mHash.Set(this, AS3ValueHashNode::NodeRef(key, value), hashValue);
}

} // namespace Scaleform
}   // namespace f4m_1420cdae0

// @f4 0x1420cdcb0
namespace f4m_1420cdcb0 {
struct Counter_1420c65c0;
struct RefCounted_1420c65f0;

struct Object_1420cdcb0
{
    uint8_t unk00[0x18];              
    uint32_t refCount;                
};

struct Handle_1420cdcb0
{
    uint8_t unk00[0x20];              
    uint32_t count;                   
};

struct Context_1420cdcb0
{
    uint8_t unk00[8];                 
    void* unk08;                      
};

struct WorkState_1420cdcb0
{
    Object_1420cdcb0* entry;           
    Handle_1420cdcb0* handle;         
};

struct CallArgs_1420cdcb0
{
    WorkState_1420cdcb0* state;       
    void* fourth;                     
};

void FUN_142054490(Context_1420cdcb0* context, void* target, CallArgs_1420cdcb0* args, void* fourth);
void FUN_1420c6790(RefCounted_1420c65f0*);
void FUN_1421aca00(Counter_1420c65c0*);

void FUN_1420cdcb0(Context_1420cdcb0* context, Object_1420cdcb0** entryPtr, Handle_1420cdcb0* handle, void* fourth)
{
    CallArgs_1420cdcb0 args;
    WorkState_1420cdcb0 state;

    state.entry = *entryPtr;
    ++state.entry->refCount;
    state.handle = handle;

    if (handle)
        handle->count = (handle->count + 1) & 0x8fbfffff;

    args.state = &state;
    args.fourth = fourth;
    FUN_142054490(context, context->unk08, &args, fourth);

    handle = state.handle;
    if (handle)
    {
        if ((uintptr_t)handle & 1)
            state.handle = (Handle_1420cdcb0*)((uintptr_t)handle - 1);
        else
        {
            uint32_t count = handle->count;
            if ((count & 0x3fffff) != 0)
            {
                handle->count = count - 1;
                FUN_1420c6790((RefCounted_1420c65f0*)handle);
            }
        }
    }

    Object_1420cdcb0* entry = state.entry;
    if (--entry->refCount == 0)
        FUN_1421aca00((Counter_1420c65c0*)entry);
}
}   // namespace f4m_1420cdcb0

// @f4 0x1420cdd40
namespace f4m_1420cdd40 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

// src: PC_PDB_2019 0x1420cdd40
RCntPtr** target_1420cdd40(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1420cdd40

// @f4 0x1420cddb0
namespace f4m_1420cddb0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1420cddb0(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1420cddb0

// @f4 0x1420cde20
namespace f4m_1420cde20 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1420cde20(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1420cde20

// @f4 0x1420cde90
namespace f4m_1420cde90 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1420cde90(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1420cde90

// @f4 0x1420cdf00
namespace f4m_1420cdf00 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1420cdf00(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1420cdf00

// @f4 0x1420cdf70
namespace f4m_1420cdf70 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1420cdf70(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1420cdf70

// @f4 0x1420cdfe0
namespace f4m_1420cdfe0 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int Stat>
			class RefCountBaseGC
			{
			public:
				void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
				void Release()
				{
					if ((RefCount & 0x3FFFFF) != 0) {
						--RefCount;
						ReleaseInternal();
					}
				}
				uint8_t unk00[0x20];
				uint32_t RefCount;  // 20

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl { class Object : public RefCountBaseGC<328> {}; }
				namespace fl { class Namespace : public Object {}; }
			}

			template <class T>
			class SPtr
			{
			public:
				SPtr(const SPtr& other) : pObject(other.pObject)
				{
					if (pObject)
						pObject->AddRef();
				}
				~SPtr()
				{
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
				T* GetPtr() const { return pObject; }
				SPtr& Set(const SPtr& other);
				T* pObject;
			};

			// src: PC_PDB_2019 0x1420cdfe0
			template <>
			SPtr<Instances::fl::Namespace>& SPtr<Instances::fl::Namespace>::Set(const SPtr<Instances::fl::Namespace>& other)
			{
				if (&other != this) {
					if (other.pObject)
						other.pObject->AddRef();
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
					pObject = other.pObject;
				}
				return *this;
			}
		}
	}
}
}   // namespace f4m_1420cdfe0
