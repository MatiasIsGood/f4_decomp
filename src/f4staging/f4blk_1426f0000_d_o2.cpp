// src/f4staging/f4blk_1426f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426fd1b0
namespace f4m_1426fd1b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307a8a0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1426fd1b0(void** self, uint32_t flags) {
    *self = DAT_14307a8a0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426fd1b0

// @f4 0x1426fd200
namespace f4m_1426fd200 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_14307a990[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1426fd200 {
    const void* const* vftable;

    EventSink1426fd200* FUN_1426fd200(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1426fd200* EventSink1426fd200::FUN_1426fd200(uint32_t flags)
{
    vftable = DAT_14307a990;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1426fd200

// @f4 0x1426fd250
namespace f4m_1426fd250 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307a8b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1426fd250(void** self, uint32_t flags) {
    *self = DAT_14307a8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426fd250

// @f4 0x1426fd2a0
namespace f4m_1426fd2a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307a9c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1426fd2a0(void** self, uint32_t flags) {
    *self = DAT_14307a9c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426fd2a0

// @f4 0x1426fd2f0
namespace f4m_1426fd2f0 {
extern "C" void* FUN_140158810();
extern "C" void FUN_141b41d70(void* self, void* ptr);

struct Cls_1426fd2f0 {
    uint16_t unk00;
    uint16_t unk02;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

extern "C" Cls_1426fd2f0* FUN_1426fd2f0(Cls_1426fd2f0* self, uint32_t mode)
{
    self->unk00 = static_cast<uint16_t>(mode);
    self->unk02 = 1;
    if (mode == 2) {
        void** slot = &self->unk08;
        if (slot != nullptr) {
            void* p = FUN_140158810();
            FUN_141b41d70(slot, p);
        }
    } else {
        self->unk10 = nullptr;
        self->unk08 = nullptr;
    }
    return self;
}
}   // namespace f4m_1426fd2f0

// @f4 0x1426fd350
namespace f4m_1426fd350 {
// src: PC_PDB_2019 0x1426fd350
namespace BSScript
{
    class BoundScript
    {
    public:
        enum DiffType : unsigned int;

        class SimpleValue
        {
        public:
            ~SimpleValue();

        private:
            void DestructValue();

            unsigned int eType : 16;
            DiffType eDiffType : 16;
            __int64 data[2];
        };
    };
}

// src: PC_PDB_2019 0x1426fd350
BSScript::BoundScript::SimpleValue::~SimpleValue()
{
    DestructValue();
}
}   // namespace f4m_1426fd350

// @f4 0x1426fd5f0
namespace f4m_1426fd5f0 {
void FUN_1426fd360(void*, void*);
void FUN_1426fe570(void*, void*);

void* FUN_1426fd5f0(void* apArg1, void* apArg2)
{
    if (apArg2 != apArg1)
    {
        FUN_1426fe570(apArg1, apArg2);
        if (apArg1 != 0)
        {
            FUN_1426fd360(apArg1, apArg2);
        }
    }
    return apArg1;
}
}   // namespace f4m_1426fd5f0

// @f4 0x1426fd680
namespace f4m_1426fd680 {
struct Object_1426fd680 {
    uint16_t kind;  // 00
};
void FUN_1426fe570(Object_1426fd680* object);

// Releases the contents (FUN_1426fe570) and resets the kind to 0.
void FUN_1426fd680(Object_1426fd680* object)
{
    FUN_1426fe570(object);
    object->kind = 0;
}
}   // namespace f4m_1426fd680

// @f4 0x1426fd6a0
namespace f4m_1426fd6a0 {
extern "C" {
    void FUN_1426fe570(void* self, void* arg);
}

struct TargetObject_1426fd6a0 {
    uint16_t flags;
    uint8_t unk02[6];
    void* volatile unk08;
};

void FUN_1426fd6a0(TargetObject_1426fd6a0* self, void* arg_rdx) {
    void* rdi = arg_rdx;
    TargetObject_1426fd6a0* rbx = self;

    FUN_1426fe570(rbx, rdi);

    rbx->flags = 1;
    rbx->unk08 = rdi;
}
}   // namespace f4m_1426fd6a0

// @f4 0x1426fd6e0
namespace f4m_1426fd6e0 {
namespace BSScript
{
    class Variable
    {
    public:
        uint16_t type;
        uint16_t unk02;
        uint32_t unk04;
        union
        {
            int32_t i;
            uint32_t u;
            float f;
            bool b;
            void* p;
        } value;

        void FUN_1426fe570();

        void FUN_1426fd6e0(int32_t newValue);
    };
}

// Releases the current contents, then holds an integer.
void BSScript::Variable::FUN_1426fd6e0(int32_t newValue)
{
    FUN_1426fe570();
    type = 3;
    value.i = newValue;
}
}   // namespace f4m_1426fd6e0

// @f4 0x1426fd710
namespace f4m_1426fd710 {
struct Object;

struct Object
{
	unsigned short u0;
	char pad02[0x6];
	float f8;
};

void FUN_1426fe570();

void FUN_1426fd710(Object* apThis, float afArg1)
{
	FUN_1426fe570();
	apThis->f8 = afArg1;
	apThis->u0 = 4;
}
}   // namespace f4m_1426fd710

// @f4 0x1426fd750
namespace f4m_1426fd750 {
// A pointer-sized slot holding an intrusive reference-counted object.
struct RefHandleSlot {
    void* object;
};

void FUN_141b41ed0(RefHandleSlot* dst, RefHandleSlot* src);
void FUN_141b41d70(RefHandleSlot* dst, RefHandleSlot* src);
void FUN_1426fe570(void* value);

// A tagged value whose type-2 alternative is a reference-counted handle.
struct TaggedValue {
    uint16_t type;
    uint16_t unk02;
    uint32_t unk04;
    RefHandleSlot handle;

    // src: reasoned - assigns the type-2 handle alternative of a tagged value.
    void SetHandle(RefHandleSlot* src);
};

void TaggedValue::SetHandle(RefHandleSlot* src) {
    if (this->type == 2) {
        FUN_141b41ed0(&this->handle, src);
    } else {
        FUN_1426fe570(this);
        RefHandleSlot* slot = &this->handle;
        if (slot) {
            FUN_141b41d70(slot, src);
        }
    }
    this->type = 2;
}
}   // namespace f4m_1426fd750

// @f4 0x1426fd7c0
namespace f4m_1426fd7c0 {
// FUN_1426fd7c0: 44 bytes.
// Tagged object initializer: runs the base initializer
// FUN_1426fe570 on the object, then stamps the tag word at
// offset 0 with 5 and records the caller's flag byte at
// offset 8. Only the fields written are modelled; the shared
// headers do not define the enclosing class yet.

struct TaggedObject
{
    unsigned short tag;
    char reserved[6];
    unsigned char flagByte;
};

void FUN_1426fe570(TaggedObject* object);

void FUN_1426fd7c0(TaggedObject* object, unsigned char flag)
{
    FUN_1426fe570(object);
    object->tag = 5;
    object->flagByte = flag;
}
}   // namespace f4m_1426fd7c0

// @f4 0x1426fdc30
namespace f4m_1426fdc30 {
struct Variant_1426fdc30 {
    uint16_t type;  // 00
    char pad02[6];
    void* value;    // 08
};

// The pointer when the variant holds type 1, otherwise null.
void FUN_1426fdc30(const Variant_1426fdc30* variant, void** result)
{
    if (variant->type == 1) {
        *result = variant->value;
        return;
    }
    *result = 0;
}
}   // namespace f4m_1426fdc30

// @f4 0x1426fdc50
namespace f4m_1426fdc50 {
struct Variant_1426fdc50 {
    uint16_t type;   // 00
    char pad02[6];
    uint32_t value;  // 08
};

// The value when the variant holds type 3, otherwise 0.
void FUN_1426fdc50(const Variant_1426fdc50* variant, uint32_t* result)
{
    if (variant->type == 3) {
        *result = variant->value;
        return;
    }
    *result = 0;
}
}   // namespace f4m_1426fdc50

// @f4 0x1426fdc70
namespace f4m_1426fdc70 {
// Reasoned: a typed value (16-bit type at 0x00); reads its float payload (0 unless the type is 4).
struct FUN_1426fdc70_Value
{
    void FUN_1426fdc70(float* out) const;

    uint16_t type;   // 0x00
    uint8_t  unk02[6];
    float    value;  // 0x08
};

void FUN_1426fdc70_Value::FUN_1426fdc70(float* out) const
{
    *out = type == 4 ? value : 0.0f;
}
}   // namespace f4m_1426fdc70

// @f4 0x1426fdc90
namespace f4m_1426fdc90 {
extern uint64_t DAT_1458d4170;
extern int DAT_1458d4178;
extern char DAT_142b57d10;
extern void FUN_141b41d40(uint64_t*, const char*);
extern void FUN_142936bcc(char*);
extern void* FUN_141b41ed0(void*, void*);

// Stand-in for the cache owner (Q5 flagged until include/ has the class).
class Cache1426fdc90 {
public:
    uint16_t w00;      // +0x00
    uint16_t unk02;    // +0x02
    uint32_t unk04;    // +0x04
    void* slot08;      // +0x08

    void* FUN_1426fdc90(void* a2);
};

void* Cache1426fdc90::FUN_1426fdc90(void* a2)
{
    void* p;
    if (w00 == 2) {
        p = &slot08;
    } else {
        unsigned g = DAT_1458d4178;
        p = &DAT_1458d4170;
        if ((g & 1) == 0) {
            DAT_1458d4178 = g | 1;
            FUN_141b41d40(&DAT_1458d4170, "");
            FUN_142936bcc(&DAT_142b57d10);
        }
    }
    return FUN_141b41ed0(a2, p);
}
}   // namespace f4m_1426fdc90

// @f4 0x1426fdd00
namespace f4m_1426fdd00 {
struct Variant_1426fdd00 {
    uint16_t type;  // 00
    char pad02[6];
    bool value;     // 08
};

// True when the variant holds type 5 with a set flag.
void FUN_1426fdd00(const Variant_1426fdd00* variant, bool* result)
{
    if (variant->type == 5 && variant->value) {
        *result = true;
        return;
    }
    *result = false;
}
}   // namespace f4m_1426fdd00

// @f4 0x1426fdf70
namespace f4m_1426fdf70 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;
};

class ScrapHeap
{
public:
    void Deallocate(void* apMem);
};

struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class E>
class BSTScatterTableScrapAllocator;

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class K, class V>
struct BSTTuple
{
    K first;
    V second;
};

void FUN_141325b50(void* apKey, void* apValue);

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

protected:
    void ReserveImpl(unsigned int auiCount);
    bool SetAtImpl(const key_type& aKey, const mapped_type& aValue);

public:
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    entry_type* pEndOfList;
    ScrapHeap* pScrapHeap;
    entry_type* pEntries;
};

template <class Traits>
class BSTHashMapBase : public BSTScatterTableBase<Traits>
{
public:
    void reserve(unsigned int auiCount) { this->ReserveImpl(auiCount); }
    bool insert(const typename Traits::key_type& aKey, const typename Traits::mapped_type& aValue) { return this->SetAtImpl(aKey, aValue); }
};

template <class K, class V>
class BSTScrapHashMap
{
public:
    void* pPad00;
    BSTHashMapBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

namespace BSScript
{
    namespace BoundScript
    {
        enum DiffType { kDiffNone };

        class SimpleValue
        {
        public:
            ~SimpleValue() { DestructValue(); }

            void AsStruct(BSTScrapHashMap<BSFixedString, SimpleValue>& arValue) const;

        private:
            void DestructValue();

        public:
            unsigned int eType : 16;
            DiffType eDiffType : 16;
            __int64 data[2];
        };
    }
}

// src: PC_PDB_2019 0x1426fdf70
void BSScript::BoundScript::SimpleValue::AsStruct(BSTScrapHashMap<BSFixedString, SimpleValue>& arValue) const
{
    BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, SimpleValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, SimpleValue, BSTScatterTableDefaultKVStorage> >, 8> >& kTable = arValue.Table;
    if (kTable.pEntries)
    {
        BSTScatterTableEntry<BSFixedString, SimpleValue, BSTScatterTableDefaultKVStorage>* pEntry = kTable.pEntries;
        for (uint32_t i = kTable.uiCapacity; i != 0;)
        {
            --i;
            if (pEntry->pNext)
            {
                FUN_141325b50(&pEntry->key, &pEntry->value);
                pEntry->pNext = 0;
                pEntry->value.~SimpleValue();
                pEntry->key.~BSFixedString();
            }
            ++pEntry;
        }
        kTable.pScrapHeap->Deallocate(kTable.pEntries);
        kTable.pEntries = 0;
        kTable.uiCapacity = 0;
    }
    else
    {
        kTable.uiCapacity = 0;
    }
    kTable.uiFree = 0;
    kTable.uiLastFree = 0;
    if (eType == 7)
    {
        const BSTTuple<BSFixedString, SimpleValue>* pMembers = reinterpret_cast<const BSTTuple<BSFixedString, SimpleValue>*>(data[1]);
        if (pMembers)
        {
            uint32_t uiCount = static_cast<uint32_t>(data[0]);
            arValue.Table.reserve(uiCount);
            for (uint32_t i = 0; i < uiCount; ++i)
            {
                const BSTTuple<BSFixedString, SimpleValue>* pCur = reinterpret_cast<const BSTTuple<BSFixedString, SimpleValue>*>(data[1]);
                arValue.Table.insert(pCur[i].first, pCur[i].second);
            }
        }
    }
}
}   // namespace f4m_1426fdf70
