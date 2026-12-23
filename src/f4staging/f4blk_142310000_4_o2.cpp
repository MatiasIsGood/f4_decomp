// src/f4staging/f4blk_142310000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142314030
namespace f4m_142314030 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142314030(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142314030

// @f4 0x142314180
namespace f4m_142314180 {
// src: PC_PDB_2019 0x142314180
// Scaleform HashSetBase<StringLH_HashNode<unsigned int, NoCaseHashFunctor>>::GetAlt<String> (const): hashes the
// key case-insensitively and returns the matching node, or null when the table is empty or the key is absent.

namespace Scaleform
{
class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile int RefCount;
        char Data[1];
    };

    struct NoCaseHashFunctor
    {
        unsigned __int64 operator()(const String& data) const
        {
            unsigned __int64 size = data.GetSize();
            const char* chr = data.ToCStr();
            return String::BernsteinHashFunctionCIS(chr, size);
        }
    };

    static unsigned __int64 BernsteinHashFunctionCIS(const void* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed = 5381);

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(unsigned __int64)3); }
    unsigned __int64 GetSize() const { return GetData()->Size & 0x7FFFFFFFFFFFFFFF; }
    const char* ToCStr() const { return GetData()->Data; }

    unsigned __int64 pData;
};

class StringLH : public String
{
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class U, class HashF>
struct StringLH_HashNode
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

    StringLH First;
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

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> ClassNode;
typedef HashsetCachedNodeEntry<ClassNode, ClassNode::NodeHashF> ClassEntry;

template <>
template <>
const ClassNode* HashSetBase<ClassNode, ClassNode::NodeHashF, ClassNode::NodeAltHashF, AllocatorLH<unsigned int, 2>,
                             ClassEntry>::GetAlt<String>(const String& key) const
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
}   // namespace f4m_142314180

// @f4 0x142314210
namespace f4m_142314210 {
extern "C" void* FUN_142314180(void* self, void* arg2);

// src: reasoned name
struct Result
{
    uint8_t  m_auGap00[8];
    uint32_t m_uField8;  // 0x08
};

// src: reasoned name — copies the found value into the optional out parameter.
bool FUN_142314210(void* self, void* arg2, uint32_t* out)
{
    Result* result = (Result*)FUN_142314180(self, arg2);
    if (result)
    {
        if (out)
            *out = result->m_uField8;
        return true;
    }

    return false;
}
}   // namespace f4m_142314210

// @f4 0x142314250
namespace f4m_142314250 {
// src: PC_PDB_2019 0x142314250 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; names of the library's hash table templates)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class ValT, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (class String: the data word, the string data header, the size, the hash function)
    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            int RefCount;
            char Data[1];

            static UPInt GetLengthFlagBit() { return UPInt(1) << 63; }
            UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        };

        DataDesc* GetData() const
        {
            union DataWord
            {
                DataDesc* pData;
                UPInt HeapTypeBits;
            } word;
            word.pData = pData;
            word.HeapTypeBits = word.HeapTypeBits & ~(UPInt)3;
            return word.pData;
        }
        UPInt GetSize() const { return GetData()->GetSize(); }
        operator const char*() const { return GetData()->Data; }

        void operator=(const String& src);
        bool operator==(const String& other) const { return strcmp(GetData()->Data, other.GetData()->Data) == 0; }

        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

        // src: PDB 1.10.155 (struct, the case-insensitive hash functor)
        struct NoCaseHashFunctor
        {
            UPInt operator()(const String& data) const
            {
                UPInt size = data.GetSize();
                return String::BernsteinHashFunctionCIS((const char*)data, size);
            }
        };

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class StringLH: assignment forwards to the base)
    class StringLH : public String
    {
    public:
        void operator=(const String& src) { String::operator=(src); }
    };

    // src: PDB 1.10.155 (struct template of the library's string hash node, its nested reference and functors)
    template <class ValT, class HashT>
    struct StringLH_HashNode
    {
        StringLH First;
        ValT Second;

        struct NodeRef
        {
            const String* pFirst;
            const ValT* pSecond;

            NodeRef(const String& f, const ValT& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashT()(*pFirst); }
            operator const String&() const { return *pFirst; }
        };

        template <class QueryT>
        bool operator==(const QueryT& src) const { return First == src; }

        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        template <class QueryT>
        static UPInt CalcHash(const QueryT& data) { return HashT()(data); }
        UPInt GetHash() const { return HashT()(First); }

        struct NodeHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return data.GetHash(); }
        };
        struct NodeAltHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return StringLH_HashNode<ValT, HashT>::CalcHash(data); }
        };
    };

    // src: PDB 1.10.155 (class template, the chained table entry that caches the hash)
    template <class ValT, class HashT>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }

        SPInt NextInChain;
        UPInt HashValue;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, members pTable, Set, findIndexCore, add)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        EntryT& E(UPInt index) const
        {
            return *(((EntryT*)(pTable + 1)) + index);
        }

    private:
        template <class QueryT>
        SPInt findIndexCore(const QueryT& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const EntryT* e = &E(index);

            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;

            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;

                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;

                e = &E(index);
            }
            return -1;
        }

        template <class QueryT>
        void add(void* pmemAddr, const QueryT& key, UPInt hashValue);

    public:
        template <class RefT>
        void Set(void* pmemAddr, const RefT& key)
        {
            UPInt hashValue = HashT()(key);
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

        TableType* pTable;
    };

    typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NoCaseNode;
    typedef HashSetBase<NoCaseNode, NoCaseNode::NodeHashF, NoCaseNode::NodeAltHashF,
        AllocatorLH<unsigned int, 2>, HashsetCachedNodeEntry<NoCaseNode, NoCaseNode::NodeHashF> > NoCaseSetBase;

    template void NoCaseSetBase::Set<NoCaseNode::NodeRef>(void*, const NoCaseNode::NodeRef&);
}
}   // namespace f4m_142314250

// @f4 0x142314310
namespace f4m_142314310 {
struct Object
{
    uint8_t unknown000[8];
    void* unknown008;
};

void FUN_142314330(void* object, void* reserved, void* data, void* source, void* context);

void FUN_142314310(Object* object, void* source, void* context)
{
    FUN_142314330(object, 0, object->unknown008, source, context);
}
}   // namespace f4m_142314310

// @f4 0x142314330
namespace f4m_142314330 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

struct ArrayDefaultPolicy {};

template <class T, int SID, class SizePolicy>
class ArrayDH_POD
{
public:
    const T& operator[](UPInt index) const { return Data.Data[index]; }

    struct ArrayDataType
    {
        T* Data;
        UPInt Size;
        SizePolicy Policy;
    } Data;
};

namespace GFx { namespace TimelineSnapshot { struct SnapshotElement; } }

namespace Alg {

template <class Array, class Value, class Less>
UPInt UpperBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less);

// src: PC_PDB_2019 0x142314330
template <>
UPInt UpperBoundSliced(const ArrayDH_POD<GFx::TimelineSnapshot::SnapshotElement*, 2, ArrayDefaultPolicy>& arr, UPInt start, UPInt end,
    const int& val, int (*less)(int, const GFx::TimelineSnapshot::SnapshotElement*))
{
    SPInt first = (SPInt)start;
    SPInt len = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (less(val, arr[middle]))
        {
            len = half;
        }
        else
        {
            first = middle + 1;
            len = len - half - 1;
        }
    }
    return (UPInt)first;
}

} }
}   // namespace f4m_142314330

// @f4 0x1423143d0
namespace f4m_1423143d0 {
extern uint64_t FUN_142124630(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_1423144e0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_1423143d0(int64_t *argument1,uint64_t *argument2)
{
  uint64_t value1;
  uint64_t value2;

  if (*argument1 == 0) {
    return 0xffffffffffffffff;
  }
  value1 = FUN_142124630((uint64_t)((int64_t)(*argument2 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  value2 = FUN_1423144e0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(*argument1 + 8) & value1));
  return value2;
}
}   // namespace f4m_1423143d0

// @f4 0x142314440
namespace f4m_142314440 {
// Scaleform::String: tagged pointer to the shared data block (low two bits = heap type).
struct StringData_142314440
{
    uint64_t size;          // 0x00
    int32_t refCount;       // 0x08
    char data[1];           // 0x0c
};

struct String_142314440
{
    const char* ToCStr() const { return ((StringData_142314440*)(heapTypeBits & ~(uintptr_t)3))->data; }

    uintptr_t heapTypeBits;
};

struct StringKey_142314440
{
    const String_142314440* string;
};

inline bool operator==(const String_142314440& value, const StringKey_142314440& key)
{
    return strcmp(value.ToCStr(), key.string->ToCStr()) == 0;
}

struct Entry_142314440
{
    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return hashValue; }

    int64_t nextInChain;            // 0x00: -2 empty, -1 end of chain
    uint64_t hashValue;             // 0x08
    String_142314440 value;         // 0x10
    void* data;                     // 0x18
};

struct TableType_142314440
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry_142314440 entries[1];     // 0x10
};

// Scaleform HashSetBase::findIndexCore over a string-keyed set.
struct HashSet_142314440
{
    Entry_142314440& E(uint64_t index) const { return pTable->entries[index]; }

    int64_t FUN_142314440(const StringKey_142314440& key, uint64_t hashValue) const;

    TableType_142314440* pTable;
};

int64_t HashSet_142314440::FUN_142314440(const StringKey_142314440& key, uint64_t hashValue) const
{
    uint64_t index = hashValue;
    const Entry_142314440* e = &E(index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != index)
        return -1;
    for (;;)
    {
        if (e->GetCachedHash(pTable->sizeMask) == hashValue && e->value == key)
            return index;
        index = e->nextInChain;
        if (index == (uint64_t)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}   // namespace f4m_142314440

// @f4 0x1423144e0
namespace f4m_1423144e0 {
// One slot of a chained name table: the next slot of its chain (-1 ends it, -2 marks a free slot), the chain's
// home index, and a tagged pointer to the name.
struct NameSlot {
    int64_t next;
    int64_t home;
    uintptr_t name;
    uint64_t value;
};

// A name table: a header, then its slots.
struct NameTable {
    uint64_t unk00;
    uint64_t unk08;
    NameSlot slots[1];
};

// The text of a tagged name pointer.
inline const char* GetText(uintptr_t name) {
    return reinterpret_cast<const char*>(name & ~static_cast<uintptr_t>(3)) + 0xC;
}

struct NameTableRef {
    NameTable* table;
};

// Returns the slot that holds name in the chain starting at home, or -1.
int64_t FUN_1423144e0(NameTableRef* ref, const uintptr_t* name, int64_t home) {
    NameTable* table = ref->table;
    NameSlot* slot = &table->slots[home];
    int64_t index = home;
    if (slot->next == -2 || slot->home != home) {
        return -1;
    }
    for (;;) {
        if (slot->home == home && strcmp(GetText(slot->name), GetText(*name)) == 0) {
            return index;
        }
        index = slot->next;
        if (index == -1) {
            return -1;
        }
        slot = &table->slots[index];
    }
}
}   // namespace f4m_1423144e0

// @f4 0x142314600
namespace f4m_142314600 {
struct Object
{
	void** pVtable;
	unsigned char u8;
};
extern void* DAT_142eea250[];

Object* FUN_142314600(Object* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142eea250;
	return apThis;
}
}   // namespace f4m_142314600

// @f4 0x142314620
namespace f4m_142314620 {
// The initialised object.  src: reasoned name
struct InitialisedObject {
    uint8_t m_pad000[0x10];
    int32_t m_nField10;    // +0x10
    uint64_t m_uField18;   // +0x18
    uint64_t m_uField20;   // +0x20
    uint64_t m_uField28;   // +0x28
    uint64_t m_uField30;   // +0x30
    uint64_t m_uField38;   // +0x38
    uint64_t m_uField40;   // +0x40
    uint64_t m_uField48;   // +0x48
    uint64_t m_uField50;   // +0x50
    uint64_t m_uField58;   // +0x58
    uint64_t m_uField60;   // +0x60
    uint8_t m_ucField68;   // +0x68
    uint8_t m_ucField69;   // +0x69
};

// Initialises the object's counters and pointers.  src: reasoned name
InitialisedObject* FUN_142314620(InitialisedObject* self)
{
    self->m_nField10 = -1;
    self->m_uField18 = 0;
    self->m_uField20 = 0;
    self->m_uField28 = 0;
    self->m_uField30 = 0;
    self->m_uField38 = 0;
    self->m_uField40 = 0;
    self->m_uField48 = 0;
    self->m_uField50 = 0;
    self->m_uField58 = 0;
    self->m_uField60 = 0;

    uint8_t* pucFlags = &self->m_ucField68;
    pucFlags[0] = 0xff;
    pucFlags[1] = 0;

    return self;
}
}   // namespace f4m_142314620

// @f4 0x142314660
namespace f4m_142314660 {
struct Object_142314660
{
    Object_142314660* FUN_142314660();

    void* values[10]; // 0x00
};

// Constructor: clears every pointer.
Object_142314660* Object_142314660::FUN_142314660()
{
    for (int i = 0; i < 10; ++i)
    {
        values[i] = NULL;
    }
    return this;
}
}   // namespace f4m_142314660

// @f4 0x142314690
namespace f4m_142314690 {
extern void* const DAT_142eafc20[];
extern void* const DAT_142eea2b0[];

struct CounterView_142314690
{
    uint32_t unk00;
    BSSpinLock counter;
};

struct Object_142314690
{
    void* vfptr;
    uint32_t refCount;
    uint64_t unk10;
    uint32_t flags;
    void* source;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint8_t unk58;
};

// src: placeholder name; the PDB names this Scaleform::GFx::SpriteDef::SpriteDef
Object_142314690* FUN_142314690(Object_142314690* object, void* source)
{
    object->vfptr = (void*)DAT_142eafc20;

    CounterView_142314690* view = (CounterView_142314690*)object;
    uint32_t first = view->counter.lockCount;
    uint32_t second;
    second = view->counter.lockCount;
    view->counter.lockCount = 1;

    object->unk10 = 0;
    object->flags = 262144;
    (&object->source)[0] = source;

    (&object->vfptr)[0] = (void*)DAT_142eea2b0;
    object->unk28 = 0;
    (&object->unk30)[0] = 0;
    object->unk38 = 0;
    object->unk40 = 0;
    object->unk48 = 0;
    object->unk50 = 0;
    object->unk58 = 0;

    return object;
}
}   // namespace f4m_142314690

// @f4 0x1423146f0
namespace f4m_1423146f0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};



Object* FUN_1423146f0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_1423146f0

// @f4 0x142314710
namespace f4m_142314710 {
extern uint8_t DAT_142eafc20[];   // vtable of the base papyrus type
extern uint8_t DAT_142eea1c0[];   // vtable of this type

// A papyrus VM type: vtable, a state word shared with the VM, the owning object and its flags.  src: reasoned name
struct VMType {
    void* vtable;             // 0x00
    volatile int32_t state;   // 0x08
    void* owner;              // 0x10
    uint32_t flags;           // 0x18
};

typedef volatile int32_t StateWord;

// Initialises the type: installs the base vtable, seeds the state word and then the derived vtable.
// src: reasoned name (RTTI: "[class ThunkClosure]" beside the base vtable)
VMType* initializeVMType(VMType* self)
{
    void** vtable = &self->vtable;
    StateWord* state = &self->state;
    self->vtable = DAT_142eafc20;
    (void)*state;
    (void)*state;
    *state = 1;
    self->owner = 0;
    self->flags = 0x40000;
    *vtable = DAT_142eea1c0;
    return self;
}
}   // namespace f4m_142314710

// @f4 0x142314750
namespace f4m_142314750 {
void FUN_1421ad990(void* object);

struct Settings_142314750
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    uint64_t unk20;                
    uint64_t unk28;                
    uint32_t unk30;                
    uint32_t unk34;                
    uint32_t unk38;                
    uint32_t unk3c;                
    uint64_t unk40;                
    uint64_t unk48;                
    uint32_t unk50;                
    uint32_t unk54;                
    uint64_t unk58;                
    uint32_t unk60;                
    uint8_t unk64;
    uint8_t unk64_hi;                
};

Settings_142314750* FUN_142314750(Settings_142314750* self)
{
    FUN_1421ad990(self);

    self->unk28 = 0;
    self->unk30 = 0;
    self->unk3c = 0;
    self->unk40 = 0;
    self->unk20 = 0x3f800000;
    *(uint64_t*)&self->unk34 = 0x3f800000;
    (&self->unk50)[0] = 0x40000;
    self->unk60 = 0;
    self->unk48 = 0;
    self->unk58 = 0;
    self->unk64 = 0x0; self->unk64_hi = 0x1;

    return self;
}
}   // namespace f4m_142314750

// @f4 0x142314820
namespace f4m_142314820 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142eba370[];
}

void FUN_142314820(void* self)
{
    *(void**)self = DAT_142eba370;
}
}   // namespace f4m_142314820

// @f4 0x142314830
namespace f4m_142314830 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142eba370[];
}

void FUN_142314830(void* self)
{
    *(void**)self = DAT_142eba370;
}
}   // namespace f4m_142314830

// @f4 0x142314840
namespace f4m_142314840 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142eba370[];
}

void FUN_142314840(void* self)
{
    *(void**)self = DAT_142eba370;
}
}   // namespace f4m_142314840

// @f4 0x142314850
namespace f4m_142314850 {
extern "C" {
void FUN_14239d820(void* element);
void FUN_1421f3110(void* base);
extern void* DAT_146577eb0;
extern char DAT_142eea2b0;
extern char DAT_142eafc20;
}

struct AllocVtbl {
    void* reserved[12];
    void (*deallocate)(void* self, void* ptr);
};

struct Allocator {
    AllocVtbl* vtbl;
};

struct Element {
    char bytes[16];
};

struct Target {
    void* vtable;
    char reserved0[0x20];
    BSSpinLock lock;
    char reserved1[0x08];
    Element* elements;
    size_t count;
    char reserved2[0x08];
    void* spare;
};

// The scalar deleting destructor takes an unused flags argument.
void FUN_142314850(Target* self, unsigned int destructorFlags)
{
    unsigned int i = 0;
    self->vtable = &DAT_142eea2b0;
    for (; i < self->count; ++i) {
        FUN_14239d820(&self->elements[i]);
    }
    ((Allocator*)DAT_146577eb0)->vtbl->deallocate((Allocator*)DAT_146577eb0, self->spare);
    ((Allocator*)DAT_146577eb0)->vtbl->deallocate((Allocator*)DAT_146577eb0, self->elements);
    FUN_1421f3110(&self->lock);
    self->vtable = &DAT_142eafc20;
}
}   // namespace f4m_142314850

// @f4 0x142314970
namespace f4m_142314970 {
void FUN_140003110(void *object);

extern void *DAT_142eba370;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_142314970(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eba370;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_142314970

// @f4 0x1423149a0
namespace f4m_1423149a0 {
// The global memory heap interface.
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* memory);
};

extern MemoryHeap* DAT_146577eb0;

struct HeapObject;
void FUN_142314850(HeapObject* object);

// Object allocated from the global heap.
struct HeapObject
{
    HeapObject* FUN_1423149a0(uint32_t flags);
};

// Deleting destructor: destroys the object, then returns it to the global heap when asked to.
HeapObject* HeapObject::FUN_1423149a0(uint32_t flags)
{
    FUN_142314850(this);
    if (flags & 1)
        DAT_146577eb0->Free(this);
    return this;
}
}   // namespace f4m_1423149a0

// @f4 0x1423149e0
namespace f4m_1423149e0 {
class DispatchInterface1423149e0_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_142eafc20[];
extern uint64_t DAT_146577eb0;

uint64_t FUN_1423149e0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eafc20);
    if ((static_cast<uint8_t>(arg2) & 1) == 0) {
        return arg1;
    }
    const uint64_t value2 = DAT_146577eb0;
    reinterpret_cast<DispatchInterface1423149e0_25*>(value2)->Invoke(arg1);
    return arg1;
}
}   // namespace f4m_1423149e0

// @f4 0x142314b50
namespace f4m_142314b50 {
// src: PC_PDB_2019 0x142314b50 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

    // src: PDB 1.10.155 (member, DataDesc, GetData, ToCStr, GetLength, operator[], operator==)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            uint8_t unknown008[0x4];
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        // the two low bits of the pointer tell the heap kind
        DataDesc* GetData() const
        {
            return reinterpret_cast<DataDesc*>(reinterpret_cast<unsigned __int64>(pData) & ~static_cast<unsigned __int64>(3));
        }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetLength() const;

        const char& operator[](int index) const { return GetData()->Data[index]; }
        bool operator==(const char* str) const { return SFstrcmp(GetData()->Data, str) == 0; }

        DataDesc* pData;
    };

    // src: PDB 1.10.155 (size)
    class StringLH : public String
    {
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members, NodeRef, NodeHashF, NodeAltHashF)
    template <class Item, class Hashing>
    struct StringLH_HashNode
    {
        struct NodeRef
        {
            NodeRef(const String& first, const Item& second) : pFirst(&first), pSecond(&second) {}

            const String* pFirst;
            const Item* pSecond;
        };

        struct NodeHashF
        {
        };

        struct NodeAltHashF
        {
        };

        StringLH First;
        Item Second;
    };

    template <class Node, class Hashing>
    class HashsetCachedNodeEntry
    {
    };

    // src: PDB 1.10.155 (member, GetAlt, Set)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        template <class Arg>
        const T* GetAlt(const Arg& key) const;

        template <class Ref>
        void Set(void* heapAddress, const Ref& key);

        void* pTable;
    };

    // src: PDB 1.10.155 (base, Set)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>
    {
    public:
        template <class Ref>
        void Set(const Ref& key) { HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>::Set(this, key); }
    };

    // src: PDB 1.10.155 (member, GetAlt, Set)
    template <class Item, int Id, class Hashing, class Node, class EntryType>
    class StringHashLH
    {
    public:
        bool GetAlt(const String& key, Item* valueOut) const
        {
            const Node* p = mHash.GetAlt(key);
            if (p)
            {
                if (valueOut)
                {
                    *valueOut = p->Second;
                }
                return true;
            }
            return false;
        }

        void Set(const String& key, const Item& value)
        {
            typename Node::NodeRef ref(key, value);
            mHash.Set(ref);
        }

        HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<Item, Id>, EntryType> mHash;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slot, LogError)
        template <class T>
        class LogBase
        {
        public:
            virtual ~LogBase();

            void LogError(const char* fmt, ...) const;
        };

        // src: PDB 1.10.155 (slot, size)
        class State
        {
        public:
            virtual ~State();

            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (bases)
        class LogState : public State, public LogBase<LogState>
        {
        };

        typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> FrameNameNode;

        // src: PDB 1.10.155 (members, AddFrameName)
        class SpriteDef
        {
        public:
            virtual void AddFrameName(const String& name, LogState* plog);

            uint8_t unknown008[0x20];
            StringHashLH<unsigned int, 2, String::NoCaseHashFunctor, FrameNameNode,
                         HashsetCachedNodeEntry<FrameNameNode, FrameNameNode::NodeHashF> > NamedFrames;
            int FrameCount;
            int LoadingFrame;
            uint8_t unknown038[0x20];
            unsigned char Flags;
        };

        void SpriteDef::AddFrameName(const String& name, LogState* plog)
        {
            if (LoadingFrame < 0 || LoadingFrame >= FrameCount)
            {
                if (plog)
                {
                    plog->LogError("AddFrameName(%d, '%s') -- frame is out of range (frameCount = %d; skipping",
                                   LoadingFrame, name.ToCStr(), FrameCount);
                }
                return;
            }

            unsigned int previousFrame = 0;
            if (NamedFrames.GetAlt(name, &previousFrame))
            {
                if (plog)
                {
                    plog->LogError("AddFrameName(%d, '%s') -- frame name already assigned to frame %d; overriding",
                                   LoadingFrame, name.ToCStr(), previousFrame);
                }
            }

            // labels that start with an underscore may name a button state
            if (name.GetLength() > 0 && name[0] == '_')
            {
                if (name == "_up")
                {
                    Flags |= 1;
                }
                else if (name == "_down")
                {
                    Flags |= 2;
                }
                else if (name == "_over")
                {
                    Flags |= 4;
                }
            }
            NamedFrames.Set(name, LoadingFrame);
        }
    }
}
}   // namespace f4m_142314b50

// @f4 0x142314ce0
namespace f4m_142314ce0 {
// src: PC_PDB_2019 0x142314ce0

extern "C" {
extern char DAT_142c55330[];
}

namespace Scaleform {
namespace GFx {

class TimelineSnapshot;
class GFxPlaceObjectUnpacked;

struct PlaceObjectVtblBase {
    virtual void tag0() {}
    virtual void tag1() {}
    virtual void tag2() {}
    virtual void tag3() {}
    virtual void tag4() {}
    virtual void tag5() {}
    virtual void tag6() {}
    virtual void tag7(void* arg) {}
    void* basePad;
};

struct CharPosInfo {
    unsigned char gap[0x4c];
    __int32 key;
};

class TimelineSnapshot {
public:
    struct SourceTags {
        GFxPlaceObjectUnpacked* tags[10];
        unsigned char clearByte;
        unsigned char flags;
        void SetType(unsigned char t) { clearByte = t; }
        void SetFlag() { flags |= 1; }
        void Assign(GFxPlaceObjectUnpacked* tag) {
            tags[9] = tag;
            tags[8] = tag;
            tags[7] = tag;
            tags[6] = tag;
            tags[5] = tag;
            tags[4] = tag;
            tags[3] = tag;
            tags[2] = tag;
            tags[1] = tag;
            tags[0] = tag;
        }
    };
    struct SnapshotElement {
        unsigned char pad0[0x10];
        unsigned int storedFrame;
        __int32 sortKey;
        SourceTags Tags;
    };

    SnapshotElement* Add(int key);
    unsigned char snapshotHeap[0x28];
    SnapshotElement** sortedData;
    __int64 sortedCount;
};

typedef TimelineSnapshot::SnapshotElement SnapshotElement;

class GFxPlaceObjectUnpacked : public PlaceObjectVtblBase {
public:
    virtual void AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned int frame);
    CharPosInfo Pos;
};

void GFxPlaceObjectUnpacked::AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned int frame)
{
    tag7(&DAT_142c55330);

    const __int32 key = Pos.key;
    __int64 count = psnapshot->sortedCount;
    __int64 low = 0;

    while (count > 0) {
        __int64 half = count >> 1;
        __int64 idx = low + half;
        SnapshotElement* mid = psnapshot->sortedData[idx];
        if (key < mid->sortKey) {
            count = half;
        } else {
            low = idx + 1;
            count = count - half - 1;
        }
    }

    SnapshotElement* pse = 0;
    if (low != 0) {
        SnapshotElement* element = psnapshot->sortedData[low - 1];
        if (psnapshot->sortedData[low-1]->sortKey == key && psnapshot->sortedData[low-1] && !(element->Tags.flags & 2))
            pse = element;
    }
    if (!pse) {
        pse = psnapshot->Add(key);
        pse->Tags.Assign(this);
        pse->storedFrame = frame;
        pse->Tags.SetType(0);
        pse->Tags.SetFlag();
        return;
    }
    pse->Tags.Assign(this);
    pse->storedFrame = frame;
    pse->Tags.SetFlag();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142314ce0

// @f4 0x142314e00
namespace f4m_142314e00 {
// Note: SourceTags::Assign/Union use __forceinline, which is what the library's SF_INLINE expands to on MSVC (Kernel/SF_Types.h:388).
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, PlaceObject2Tag::AddToTimelineSnapshot
// src: PC_PDB_2019 0x142314e00

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;

namespace Scaleform {

namespace Alg {

template<class Array, class Value, class Less>
UPInt UpperBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(val, arr[middle]))
        {
            len = half;
        }
        else
        {
            first = middle + 1;
            len   = len - half - 1;
        }
    }
    return (UPInt)first;
}

template<class Array, class Value, class Less>
UPInt UpperBound(const Array& arr, const Value& val, Less less)
{
    return UpperBoundSliced(arr, 0, arr.GetSize(), val, less);
}

}

template<class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template<class T>
class ArrayDH_POD {
public:
    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;

    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }
    T& operator[](UPInt index) { return Data[index]; }
};

namespace GFx {

struct StreamContext
{
    const UByte*    pData;
    UPInt           DataSize;
    UPInt           CurByteIndex;
    unsigned        CurBitIndex;

    StreamContext(const UByte* pdata, UPInt sz = (UPInt)-1) :
    pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0) {}

    UInt16      ReadU16();
    UInt8       ReadU8();
    void        Align();
    void        Skip(UInt32 d);
};

inline void StreamContext::Align()
{
    if (CurBitIndex != 0)
        ++CurByteIndex;
    CurBitIndex = 0;
}

inline UInt16 StreamContext::ReadU16()
{
    Align();
    UInt16 v = (UInt16((pData[CurByteIndex]) | (UInt32(pData[CurByteIndex+1])<<8)));
    CurByteIndex += sizeof(UInt16);
    return v;
}

inline UInt8 StreamContext::ReadU8()
{
    Align();
    return pData[CurByteIndex++];
}

inline void StreamContext::Skip(UInt32 d)
{
    Align();
    CurByteIndex += d;
}

struct CharPosInfoFlags
{
    enum
    {
        Flags_HasDepth          = 0x001,
        Flags_HasCharacterId    = 0x002,
        Flags_HasMatrix         = 0x004,
        Flags_HasCxform         = 0x008,
        Flags_HasRatio          = 0x010,
        Flags_HasFilters        = 0x020,
        Flags_HasClipDepth      = 0x040,
        Flags_HasBlendMode      = 0x080,
        Flags_HasClassName      = 0x100,
        Flags_HasVisibility     = 0x200
    };

    UInt16               Flags;

    CharPosInfoFlags() : Flags(0) {}
    CharPosInfoFlags(UInt16 flags) : Flags(flags) {}

    bool HasMatrix() const      { return (Flags & Flags_HasMatrix) != 0; }
    bool HasCxform() const      { return (Flags & Flags_HasCxform) != 0; }
    bool HasBlendMode() const   { return (Flags & Flags_HasBlendMode) != 0; }
    bool HasFilters() const     { return (Flags & Flags_HasFilters) != 0; }
    bool HasDepth() const       { return (Flags & Flags_HasDepth) != 0; }
    bool HasClipDepth() const   { return (Flags & Flags_HasClipDepth) != 0; }
    bool HasRatio() const       { return (Flags & Flags_HasRatio) != 0; }
    bool HasCharacterId() const { return (Flags & Flags_HasCharacterId) != 0; }
    bool HasClassName() const   { return (Flags & Flags_HasClassName) != 0; }
};

class GFxPlaceObjectBase {
public:
    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02
    };

    virtual ~GFxPlaceObjectBase();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void Trace(const char* str);
    virtual void s08();
    virtual void s09();
    virtual CharPosInfoFlags GetFlags() const;
};

class TimelineSnapshot {
public:
    enum PlaceType
    {
        Place_Add       = GFxPlaceObjectBase::Place_Add,
        Place_Move      = GFxPlaceObjectBase::Place_Move,
        Place_Replace   = GFxPlaceObjectBase::Place_Replace
    };
    enum FlagsType
    {
        Flags_NoReplaceAllowed = 0x1,
        Flags_DeadOnArrival    = 0x2
    };
    struct SourceTags
    {
        GFxPlaceObjectBase*         pMainTag;
        GFxPlaceObjectBase*         pMatrixTag;
        GFxPlaceObjectBase*         pCxFormTag;
        GFxPlaceObjectBase*         pFiltersTag;
        GFxPlaceObjectBase*         pBlendModeTag;
        GFxPlaceObjectBase*         pDepthTag;
        GFxPlaceObjectBase*         pClipDepthTag;
        GFxPlaceObjectBase*         pRatioTag;
        GFxPlaceObjectBase*         pCharIdTag;
        GFxPlaceObjectBase*         pClassNameTag;

        __forceinline void Assign(GFxPlaceObjectBase* ptag)
        {
            pMainTag = pMatrixTag = pCxFormTag = pFiltersTag =
                pBlendModeTag = pDepthTag = pClipDepthTag = pRatioTag =
                pCharIdTag = pClassNameTag = ptag;
        }
        __forceinline void Union(GFxPlaceObjectBase* ptag)
        {
            CharPosInfoFlags flags = ptag->GetFlags();
            if (flags.HasMatrix())      pMatrixTag = ptag;
            if (flags.HasCxform())      pCxFormTag = ptag;
            if (flags.HasFilters())     pFiltersTag = ptag;
            if (flags.HasBlendMode())   pBlendModeTag = ptag;
            if (flags.HasDepth())       pDepthTag = ptag;
            if (flags.HasClipDepth())   pClipDepthTag = ptag;
            if (flags.HasRatio())       pRatioTag = ptag;
            if (flags.HasCharacterId()) pCharIdTag = ptag;
            if (flags.HasClassName())   pClassNameTag = ptag;
        }
    };
    struct SnapshotElement : public ListNode<SnapshotElement>
    {
        unsigned                    CreateFrame;
        int                         Depth;
        SourceTags                  Tags;
        UInt8                       PlaceType;
        UInt8                       Flags;
    };

    char SnapshotHeap[0x28];
    ArrayDH_POD<SnapshotElement*>       SnapshotSortedArray;
    ListNode<SnapshotElement>           SnapshotList;
    void*                               pOwnerSprite;

    SnapshotElement* FindDepth(int depth, UPInt* pidx = 0)
    {
        UPInt i = Alg::UpperBound(SnapshotSortedArray, depth, DepthLess);
        if (i != 0)
        {
            --i;
            if (SnapshotSortedArray[UPInt(i)]->Depth == depth)
            {
                if (pidx)
                    *pidx = i;
                return SnapshotSortedArray[UPInt(i)];
            }
        }
        return 0;
    }
private:
    static int DepthLess(int depth, const SnapshotElement* pse)
    {
        return (depth < pse->Depth);
    }
public:
    SnapshotElement* FUN_142314a20(int depth);
    SnapshotElement* Add(int depth) { return FUN_142314a20(depth); }
};

class PlaceObject2Tag : public GFxPlaceObjectBase {
public:
    enum PlaceObject2Flags
    {
        PO2_HasActions      = 0x80,
        PO2_HasClipBracket  = 0x40,
        PO2_HasName         = 0x20,
        PO2_HasRatio        = 0x10,
        PO2_HasCxform       = 0x08,
        PO2_HasMatrix       = 0x04,
        PO2_HasChar         = 0x02,
        PO2_FlagMove        = 0x01
    };

    UByte               pData[1];

    void                AddToTimelineSnapshot(TimelineSnapshot* snapshot, unsigned frame);

protected:
    UInt16              GetDepth() const;
    PlaceActionType     GetPlaceType() const;
};

inline UInt16 PlaceObject2Tag::GetDepth() const
{
    StreamContext    sc(pData);
    UByte po2Flags = sc.ReadU8();
    if (po2Flags & PO2_HasActions)
        sc.Skip(sizeof(void*));
    return (sc.ReadU16());
}

inline GFxPlaceObjectBase::PlaceActionType PlaceObject2Tag::GetPlaceType() const
{
    StreamContext    sc(pData);
    UByte po2Flags = sc.ReadU8();
    bool    hasChar         = (po2Flags & PO2_HasChar) != 0;
    bool    flagMove        = (po2Flags & PO2_FlagMove) != 0;
    if (hasChar && flagMove)
        return Place_Replace;
    else if (!hasChar && flagMove)
        return Place_Move;
    return Place_Add;
}

void PlaceObject2Tag::AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned frame)
{
    Trace("\n");
    UInt16 depth = GetDepth();
    UInt8  placeType = (UInt8)GetPlaceType();
    TimelineSnapshot::SnapshotElement* pse = psnapshot->FindDepth(depth);
    if (pse && pse->Flags & TimelineSnapshot::Flags_DeadOnArrival)
        pse = 0;

    if (!pse)
    {
        pse = psnapshot->Add(depth);
        pse->PlaceType   = placeType;
        pse->Tags.Assign(this);
        pse->CreateFrame = frame;
    }
    else
    {
        switch(placeType)
        {
        case Place_Move:
            pse->Tags.Union(this);
            break;
        case Place_Replace:
            if (pse->PlaceType != TimelineSnapshot::Place_Add)
                pse->PlaceType = Place_Replace;
            pse->Tags.Union(this);
            pse->CreateFrame = frame;
            break;
        default:
            pse->Tags.Assign(this);
            pse->CreateFrame = frame;
        }
    }
}

}}
}   // namespace f4m_142314e00
