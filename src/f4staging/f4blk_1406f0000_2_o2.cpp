// src/f4staging/f4blk_1406f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1406f2030
namespace f4m_1406f2030 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373fe90[];

const char* FUN_1406f2030(const void*, uint32_t index)
{
    return DAT_14373fe90[index].name;
}
}   // namespace f4m_1406f2030

// @f4 0x1406f2050
namespace f4m_1406f2050 {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo DAT_14373fe98[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* FUN_1406f2050(const void* object, uint32_t index)
{
    return DAT_14373fe98[index].name;
}
}   // namespace f4m_1406f2050

// @f4 0x1406f2070
namespace f4m_1406f2070 {
// FUN_1406f2070: calls virtual function 1 of the object in entry a_index of the table DAT_14373fe98.
// src: reasoned (name unknown)
class Inner_1406f2070 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406f2070 {
    Inner_1406f2070* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406f2070 DAT_14373fe98[];

struct Object_1406f2070 {
    uint64_t unk00;  // 00

    void FUN_1406f2070(uint32_t a_index);
};

void Object_1406f2070::FUN_1406f2070(uint32_t a_index)
{
    DAT_14373fe98[a_index].object->Unk01();
}
}   // namespace f4m_1406f2070

// @f4 0x1406f2090
namespace f4m_1406f2090 {
struct Inner1406f2090 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
    uint8_t value;
};

struct Outer1406f2090 {
    Inner1406f2090* inner;
};

uint8_t FUN_1406f2090(const Outer1406f2090* self)
{
    return self->inner->value;
}
}   // namespace f4m_1406f2090

// @f4 0x1406f20a0
namespace f4m_1406f20a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t unk34;
};

unsigned int FUN_1406f20a0(UnkObject* self) {
    return self->unk34;
}
}   // namespace f4m_1406f20a0

// @f4 0x1406f20b0
namespace f4m_1406f20b0 {
class BSFixedString;
extern BSFixedString DAT_145a031c0;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedurePatrolParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes> {
public:
    virtual const BSFixedString& FUN_1406f20b0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::FUN_1406f20b0() const
{
    return DAT_145a031c0;
}
}   // namespace f4m_1406f20b0

// @f4 0x1406f20c0
namespace f4m_1406f20c0 {
class BSFixedString;
extern BSFixedString DAT_145a031c8;

class BGSProcedurePatrolExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406f20c0() const;
};

const BSFixedString& BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState>::FUN_1406f20c0() const
{
    return DAT_145a031c8;
}
}   // namespace f4m_1406f20c0

// @f4 0x1406f20d0
namespace f4m_1406f20d0 {
// Returns the address of the static data object bound at this address.
extern "C" const char DAT_145a031c0;

const char* FUN_1406f20d0()
{
    return &DAT_145a031c0;
}
}   // namespace f4m_1406f20d0

// @f4 0x1406f20e0
namespace f4m_1406f20e0 {
// Returns the address of the static data object bound at this address.
extern "C" const char DAT_145a03200;

const char* FUN_1406f20e0()
{
    return &DAT_145a03200;
}
}   // namespace f4m_1406f20e0

// @f4 0x1406f20f0
namespace f4m_1406f20f0 {
struct Self1406f20f0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint16_t unk28;
    uint8_t flags;
};

bool FUN_1406f20f0(const Self1406f20f0* self)
{
    return (self->flags & 2) > 0;
}
}   // namespace f4m_1406f20f0

// @f4 0x1406f2100
namespace f4m_1406f2100 {
struct PointerAtStart {
  char *pointer;
};

char *FUN_1406f2100(PointerAtStart *object) {
  char *target = object->pointer;
  target[0x33] = 1;
  return target;
}
}   // namespace f4m_1406f2100

// @f4 0x1406f2110
namespace f4m_1406f2110 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint8_t unk32;
    uint8_t unk33;
};

void FUN_1406f2110(UnkObject* self) {
    self->unk33 = 1;
}
}   // namespace f4m_1406f2110

// @f4 0x1406f2120
namespace f4m_1406f2120 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406f2120(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406f2120

// @f4 0x1406f2140
namespace f4m_1406f2140 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406f2140(void **item);
};

bool HolderStub::FUN_1406f2140(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406f2140

// @f4 0x1406f2180
namespace f4m_1406f2180 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406f2180(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406f2180

// @f4 0x1406f2190
namespace f4m_1406f2190 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406f2190(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406f2190

// @f4 0x1406f21e0
namespace f4m_1406f21e0 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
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
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool FUN_1406f21e0(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406f21e0

// @f4 0x1406f2230
namespace f4m_1406f2230 {
// src: RTTI .?AVBGSProcedurePursue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedurePursue {
public:
    virtual uint32_t FUN_1406f2230();  // vtable slot 17
};

// Returns the constant 4 for this class.
uint32_t BGSProcedurePursue::FUN_1406f2230()
{
    return 4;
}
}   // namespace f4m_1406f2230

// @f4 0x1406f2240
namespace f4m_1406f2240 {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class BGSLoadGameBuffer_1406e8500;
class IProcedureTreeExecState_1406e8500;

// BSFixedString::BSFixedString
void FUN_141b41ca0(void* apString) throw();
// BSFixedString::~BSFixedString
void FUN_141b41e60(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void FUN_140d06e20(BGSLoadGameBuffer_1406e8500* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void FUN_140d06d40(BGSLoadGameBuffer_1406e8500* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void FUN_141b10830(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString_1406e8500
{
public:
    BSFixedString_1406e8500() { FUN_141b41ca0(this); }
    ~BSFixedString_1406e8500() { FUN_141b41e60(this); }

    const char* m_pData;
};

class IProcedureTreeExecState_1406e8500
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer_1406e8500* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator_1406e8500
{
    virtual void Unk00();
    virtual IProcedureTreeExecState_1406e8500* Create() const throw();
};

struct FactoryEntry_1406e8500
{
    BSFixedString_1406e8500 key;
    IBSTCreator_1406e8500* value;
    FactoryEntry_1406e8500* next;
};

class BSTFactoryManager_1406e8500
{
public:
    const FactoryEntry_1406e8500* FindEntry(const BSFixedString_1406e8500& arKey, unsigned int& uiHash) const
    {
        FUN_141b10830(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry_1406e8500* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry_1406e8500* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry_1406e8500* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
BSTFactoryManager_1406e8500& FUN_1406bf130() throw();

extern BSFixedString_1406e8500 DAT_145a03140;

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* FUN_1406f2240(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::FUN_1406f2240()
{
    unsigned int uiHash;
    IProcedureTreeExecState_1406e8500* pState = 0;
    const FactoryEntry_1406e8500* pEntry = FUN_1406bf130().FindEntry(DAT_145a03140, uiHash);
    if (pEntry)
    {
        IBSTCreator_1406e8500* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace f4m_1406f2240

// @f4 0x1406f24b0
namespace f4m_1406f24b0 {
extern "C" void* FUN_1406c09e0(void* self, uint64_t key, void* arg);
extern "C" void FUN_140716f70(void* self, void* arg);

extern "C" void FUN_1406f24b0(void* self, void* keyPtr, void* out)
{
    void* vtable = *reinterpret_cast<void**>(keyPtr);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    void* result = FUN_1406c09e0(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            FUN_140716f70(out, obj);
        }
    }
}
}   // namespace f4m_1406f24b0

// @f4 0x1406f25b0
namespace f4m_1406f25b0 {
class IProcedure;
class BGSProcedurePursue;

class BSFixedString
{
public:
    const char* data;
};

BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_141b41e60(BSFixedString* string);
BSFixedString* FUN_141b41fc0(BSFixedString* string, BSFixedString* source);
void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);

inline uint32_t HashKey(const BSFixedString& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key.data, 0);
    return hash;
}

template<class Derived, class Base>
struct BSTDerivedCreator
{
};

struct FactoryEntry
{
    BSFixedString key;
    void* factory;
    FactoryEntry* next;
};

template<class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        uint32_t allocatorFlags;
        uint32_t capacity;
        uint32_t freeCount;
        uint32_t freeHint;
        FactoryEntry* chainEnd;
        FactoryEntry localEntries[Buckets];
        FactoryEntry* entries;

        bool FUN_140010200(FactoryEntry* table, uint32_t hash, const Key& key, void* const& factory,
                           bool& inserted);
        void FUN_140012400();

        __forceinline void Insert(const Key& key, void* const& factory)
        {
            const uint32_t hash = HashKey(key);
            bool inserted;
            while (!FUN_140010200(entries, hash, key, factory, inserted))
                FUN_140012400();
        }
    };

    static BSTCreateFactoryManager* FUN_140012080();

    void* vtable;
    FactoryMap factories;
};

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    __forceinline AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        typename Manager::FactoryMap* map = &Manager::FUN_140012080()->factories;
        map->Insert(key, factory);
    }
};

template<class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    __forceinline AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>(key)
    {
    }
};

typedef AutoRegisterCreator<BGSProcedurePursue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256> >
    PursueCreator;

extern BSFixedString DAT_145a031d0;
extern PursueCreator DAT_145a05770;
extern uint32_t DAT_145a05778;

void DAT_142bbb530();
int FUN_142936bcc(void (*function)());

void FUN_1406f25b0()
{
    {
        BSFixedString name;
        FUN_141b41fc0(&DAT_145a031d0, FUN_141b41d40(&name, "Pursue"));
        FUN_141b41e60(&name);
    }
    if (!(DAT_145a05778 & 1))
    {
        DAT_145a05778 |= 1;
        DAT_145a05770.AutoRegisterCreator::AutoRegisterCreator(DAT_145a031d0);
        FUN_142936bcc(DAT_142bbb530);
    }
}
}   // namespace f4m_1406f25b0

// @f4 0x1406f26f0
namespace f4m_1406f26f0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406f26f0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406f26f0

// @f4 0x1406f2720
namespace f4m_1406f2720 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406f2720(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406f2720

// @f4 0x1406f2740
namespace f4m_1406f2740 {
struct BSFixedString_1406f2740 {
    const char* data;
};

struct _Obj_1406f2740 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406f2740 {
    void** vtbl;
    _Obj_1406f2740* GetObj() {
        typedef _Obj_1406f2740* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406f2740 {
    const char* key;
    _Val_1406f2740* val;
    _Entry_1406f2740* next;
};

extern "C" {
    extern BSFixedString_1406f2740 DAT_145a031d0;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406f2740 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406f2740* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406f2740* entries;

    _Entry_1406f2740* Find(uint32_t h, const BSFixedString_1406f2740& key) {
        _Entry_1406f2740* res = 0;
        if (entries) {
            _Entry_1406f2740* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1406f2740* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406f2740() {
    _Table_1406f2740* tbl = FUN_140012080();
    const BSFixedString_1406f2740& k = DAT_145a031d0;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406f2740* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406f2740* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406f2740

// @f4 0x1406f2800
namespace f4m_1406f2800 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406f2800(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406f2800

// @f4 0x1406f2880
namespace f4m_1406f2880 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406f2880(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406f2880

// @f4 0x1406f2930
namespace f4m_1406f2930 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406f2930(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406f2930

// @f4 0x1406f2950
namespace f4m_1406f2950 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406f2950(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406f2950

// @f4 0x1406f29a0
namespace f4m_1406f29a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1406f29a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1406f29a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1406f29a0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1406f29a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1406f29a0(void* context, Entry1406f29a0** item)
{
    EntryManager1406f29a0* manager = DAT_1438ccfd0;
    Entry1406f29a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1406f29a0

// @f4 0x1406f29f0
namespace f4m_1406f29f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406f29f0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406f29f0

// @f4 0x1406f2a70
namespace f4m_1406f2a70 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1406f2a70(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406f2a70

// @f4 0x1406f2ab0
namespace f4m_1406f2ab0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406f2ab0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406f2ab0

// @f4 0x1406f2af0
namespace f4m_1406f2af0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1406f2af0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406f2af0

// @f4 0x1406f2b20
namespace f4m_1406f2b20 {
class BGSProcedurePursue;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140012820(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140012080();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePursue, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedurePursue, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        FUN_140012080()->creators.FUN_140012820(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedurePursue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePursue, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedurePursue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePursue, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406f2b20

// @f4 0x1406f2b70
namespace f4m_1406f2b70 {
class BSFixedString;

extern const void* DAT_142cf7f38[];

// IBSTCreator<IProcedure>: the creator interface the factory manager stores.
struct ProcedureCreator
{
    const void* const* vtable;
};

struct CreatorMap
{
    void FUN_140012820(const BSFixedString& name, ProcedureCreator* const& creator);
};

struct CreateFactoryManager
{
    uint64_t unk00;
    CreatorMap creators;
};

CreateFactoryManager* FUN_140012080();

// AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePursue, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// src: RTTI (vtable ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@VBGSProcedurePursue@@VIProcedure@@@@...)
struct PursueAutoRegisterFactory : ProcedureCreator
{
    PursueAutoRegisterFactory* FUN_1406f2b70(const BSFixedString& name);
};

// Constructor: sets the vtable and registers this creator with the factory manager under its name.
PursueAutoRegisterFactory* PursueAutoRegisterFactory::FUN_1406f2b70(const BSFixedString& name)
{
    vtable = DAT_142cf7f38;
    ProcedureCreator* creator = this;
    FUN_140012080()->creators.FUN_140012820(name, creator);
    return this;
}
}   // namespace f4m_1406f2b70

// @f4 0x1406f2bc0
namespace f4m_1406f2bc0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedurePursueParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406f2bc0 {
    ParamArray_1406f2bc0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406f2bc0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406f2bc0 {
    ParamList_1406f2bc0() { flag = false; }

    ParamArray_1406f2bc0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406f2bc0  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406f2bc0

// @f4 0x1406f2c20
namespace f4m_1406f2c20 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedurePursue)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedurePursue : public BGSProcedureBase
{
public:
    BGSProcedurePursue();
};

BGSProcedurePursue::BGSProcedurePursue()
{
}
}   // namespace f4m_1406f2c20

// @f4 0x1406f2cc0
namespace f4m_1406f2cc0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406f2cc0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406f2cc0

// @f4 0x1406f2d10
namespace f4m_1406f2d10 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406f2d10(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406f2d10

// @f4 0x1406f2d60
namespace f4m_1406f2d60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406f2d60(void* apArg1, int apArg2)
{
    FUN_140010cf0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406f2d60

// @f4 0x1406f2dc0
namespace f4m_1406f2dc0 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedurePursue, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedurePursue_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406f2dc0

// @f4 0x1406f2e10
namespace f4m_1406f2e10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406f2e10(void* apArg1, int apArg2)
{
    FUN_140010cf0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406f2e10

// @f4 0x1406f2f10
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406f2f10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406f2f10(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406f2f10
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406f2f30
namespace f4m_1406f2f30 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_143740260[];

uint8_t FUN_1406f2f30(const void*, uint32_t index)
{
    return DAT_143740260[index].type;
}
}   // namespace f4m_1406f2f30

// @f4 0x1406f2f50
namespace f4m_1406f2f50 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_143740260[];

const char* FUN_1406f2f50(const void*, uint32_t index)
{
    return DAT_143740260[index].name;
}
}   // namespace f4m_1406f2f50

// @f4 0x1406f2f70
namespace f4m_1406f2f70 {
extern "C" {
    extern void* DAT_143740268[];
}

extern "C" void* FUN_1406f2f70(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_143740268[index];
}
}   // namespace f4m_1406f2f70

// @f4 0x1406f2f90
namespace f4m_1406f2f90 {
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08();
};

struct Entry {
  VirtualObject *object;
  uint64_t first;
  uint64_t second;
};

extern Entry DAT_143740268[];

void FUN_1406f2f90(void *, uint32_t index) {
  DAT_143740268[index].object->Unknown08();
}
}   // namespace f4m_1406f2f90

// @f4 0x1406f2fb0
namespace f4m_1406f2fb0 {
class BSFixedString;
extern BSFixedString DAT_145a031d0;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedurePursueParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes> {
public:
    virtual const BSFixedString& FUN_1406f2fb0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::FUN_1406f2fb0() const
{
    return DAT_145a031d0;
}
}   // namespace f4m_1406f2fb0

// @f4 0x1406f2fc0
namespace f4m_1406f2fc0 {
// Returns the address of the static data object bound at this address.
extern "C" const char DAT_145a031d0;

const char* FUN_1406f2fc0()
{
    return &DAT_145a031d0;
}
}   // namespace f4m_1406f2fc0

// @f4 0x1406f2fd0
namespace f4m_1406f2fd0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406f2fd0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406f2fd0

// @f4 0x1406f2ff0
namespace f4m_1406f2ff0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406f2ff0(void **item);
};

bool HolderStub::FUN_1406f2ff0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406f2ff0
