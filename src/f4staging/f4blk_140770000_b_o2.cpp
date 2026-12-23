// src/f4staging/f4blk_140770000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x14077b0e0
namespace f4m_14077b0e0 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_14077b0e0(Arg* first, Arg* second);
};

void FUN_14077b310(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_14077b0e0(Arg* first, Arg* second)
{
    FUN_14077b310(&member, first, &second);
    return true;
}
}   // namespace f4m_14077b0e0

// @f4 0x14077b100
namespace f4m_14077b100 {
struct Entry_14077b100
{
    uint32_t key;       // 0x00
    uint32_t pad04;
    uint64_t value;     // 0x08
    void* next;         // 0x10
};

struct Table_14077b100
{
    uint32_t pad00;
    uint32_t capacity;      // 0x04
    uint32_t freeCount;     // 0x08
    uint32_t lastFree;      // 0x0c
    uint64_t pad10;
    Entry_14077b100 inlineEntries[0x40];    // 0x18
    Entry_14077b100* entries;               // 0x618

    void FUN_14077b100();
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed) throw();
void FUN_14077b1c0(Table_14077b100* table, Entry_14077b100* entries, uint32_t hash, Entry_14077b100* entry) throw();

// Doubles the capacity (0x40 initially), switches back to the inline storage and re-inserts the old entries.
void Table_14077b100::FUN_14077b100()
{
    uint32_t oldCapacity = capacity;
    Entry_14077b100* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 0x40;
    entries = inlineEntries;
    capacity = newCapacity;
    freeCount = newCapacity;
    lastFree = newCapacity;
    if (entries && newCapacity)
    {
        Entry_14077b100* entry = entries;
        for (uint32_t i = newCapacity; i > 0; --i, ++entry)
            entry->next = 0;
    }
    if (oldEntries && oldCapacity)
    {
        uint32_t remaining = oldCapacity;
        do
        {
            --remaining;
            if (oldEntries->next)
            {
                uint32_t hash;
                FUN_141b107a0(&hash, oldEntries->key, 0);
                FUN_14077b1c0(this, entries, hash, oldEntries);
            }
            ++oldEntries;
        } while (remaining);
    }
}
}   // namespace f4m_14077b100

// @f4 0x14077b1c0
namespace f4m_14077b1c0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14077aef0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14077b1c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14077aef0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14077b1c0

// @f4 0x14077b310
namespace f4m_14077b310 {
struct BSTScatterTableEntry;
struct IBSTCreatorBase;

// Tag type telling the insert step that the replaced value is discarded.
struct NoOpPreviousValueFunctor
{
};

// BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingLockData> const*,
//   BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
//   BSTStaticHashMapBase<...>::Allocator, 64> >   // src: PDB 1.10.155
class BSTScatterTableBase
{
public:
    // src: PDB 1.10.155
    bool SetAtImpl(uint32_t* a_key, IBSTCreatorBase* const* a_value);

private:
    // the insert kernel (size, free count, last-free slot, terminator) and the inline 64-entry storage
    uint8_t m_kernelAndStorage[0x618];
    BSTScatterTableEntry* pTable;  // 0x618, the entry array the kernel inserts into
};

extern void FUN_141b107a0(uint32_t* a_crc, uint32_t a_data, uint32_t a_seed);  // BSCRC32::GenerateCRC
extern bool FUN_14077a5c0(BSTScatterTableBase* a_table, BSTScatterTableEntry* a_entries, uint32_t a_hash,
                          uint32_t* a_key, IBSTCreatorBase* const* a_value,
                          NoOpPreviousValueFunctor& a_prevValueFunctor);
extern void FUN_14077b100(BSTScatterTableBase* a_table);

bool BSTScatterTableBase::SetAtImpl(uint32_t* a_key, IBSTCreatorBase* const* a_value)
{
    // the CRC goes through an out-parameter; the hash kept for the retry survives the calls
    uint32_t hash;
    {
        uint32_t crc;
        FUN_141b107a0(&crc, *a_key, 0);
        hash = crc;
    }

    NoOpPreviousValueFunctor prevValueFunctor;
    bool result = FUN_14077a5c0(this, this->pTable, hash, a_key, a_value, prevValueFunctor);
    while (!result) {
        FUN_14077b100(this);
        result = FUN_14077a5c0(this, this->pTable, hash, a_key, a_value, prevValueFunctor);
    }
    return result;
}
}   // namespace f4m_14077b310

// @f4 0x14077b420
namespace f4m_14077b420 {
// src: PC_PDB_2019 0x14077b420

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

struct BSTDefaultScatterTable {};

template <class K, class V, class Table>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    __forceinline const entry_type* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        const entry_type* pFound = 0;
        if (pTable) {
            const entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const K& akKey, V& arValue) const
    {
        const entry_type* pEntry = Find(akKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    char pad20[0x08];
    entry_type* pTable;
};

class BSPathingNumericIDVisitor
{
public:
    virtual void FixupNumericID(unsigned int& arInOutID) = 0;
};

class PathingNumericIDVisitor : public BSPathingNumericIDVisitor
{
public:
    virtual void FixupNumericID(unsigned int& arInOutID);

    const BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable>& CheckinIDRemap;
};

void PathingNumericIDVisitor::FixupNumericID(unsigned int& arInOutID)
{
    unsigned int uiNewID = arInOutID;
    CheckinIDRemap.GetAt(arInOutID, uiNewID);
    arInOutID = uiNewID;
}
}   // namespace f4m_14077b420

// @f4 0x14077b4d0
namespace f4m_14077b4d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cffe50;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14077b4d0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cffe50;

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
}   // namespace f4m_14077b4d0

// @f4 0x14077b520
namespace f4m_14077b520 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cffe50;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14077b520(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cffe50;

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
}   // namespace f4m_14077b520

// @f4 0x14077b570
namespace f4m_14077b570 {
extern char DAT_142cffe88;

struct VtableObject {
    void* vtable;
};

void FUN_1424c1f50(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14077b570(VtableObject* object)
{
    FUN_1424c1f50(object);
    object->vtable = &DAT_142cffe88;
    return object;
}
}   // namespace f4m_14077b570

// @f4 0x14077b5a0
namespace f4m_14077b5a0 {
struct DispatchObject14077b5a0 { const void* dispatch; };
extern const char DAT_142cffe88[];
void FUN_1424c2110(DispatchObject14077b5a0* self);

void FUN_14077b5a0(DispatchObject14077b5a0* self)
{
    self->dispatch = DAT_142cffe88;
    FUN_1424c2110(self);
}
}   // namespace f4m_14077b5a0

// @f4 0x14077b5c0
namespace f4m_14077b5c0 {
extern "C" void FUN_1424c1f50(void* self);
extern "C" void FUN_1424c22b0(void* self, void* arg);
extern "C" void* DAT_142cffe88;

extern "C" void* FUN_14077b5c0(void* self, void* arg)
{
    FUN_1424c1f50(self);
    *(void**)self = &DAT_142cffe88;
    FUN_1424c22b0(arg, self);
    return self;
}
}   // namespace f4m_14077b5c0

// @f4 0x14077b600
namespace f4m_14077b600 {
extern int DAT_145a07448;
void FUN_141b10470(void*, const char*, int, int);

int FUN_14077b600()
{
    if (DAT_145a07448 == 0)
    {
        FUN_141b10470(&DAT_145a07448, "PathingRequest", 0, 0);
    }
    return DAT_145a07448;
}
}   // namespace f4m_14077b600

// @f4 0x14077b640
namespace f4m_14077b640 {
extern int DAT_145a07448;
void FUN_141b10470(void*, const char*, int, int);

int FUN_14077b640()
{
    if (DAT_145a07448 == 0)
    {
        FUN_141b10470(&DAT_145a07448, "PathingRequest", 0, 0);
    }
    return DAT_145a07448;
}
}   // namespace f4m_14077b640

// @f4 0x14077b680
namespace f4m_14077b680 {
void FUN_1424c2480();

void FUN_14077b680(void)
{
    FUN_1424c2480();
    return;
}
}   // namespace f4m_14077b680

// @f4 0x14077b690
namespace f4m_14077b690 {
void FUN_1424c25b0();

void FUN_14077b690(void)
{
    FUN_1424c25b0();
    return;
}
}   // namespace f4m_14077b690

// @f4 0x14077b6a0
namespace f4m_14077b6a0 {
class PathingRequest;
class BSPathingRequest;

template <class Derived, class Base>
struct BSTDerivedCreator
{
};

// Registry that maps keys to the factories creating pathing requests.
template <class Product, int Buckets>
class BSTSmartPointerPathingFactoryManager
{
public:
    // Hash map from key to factory.
    class FactoryMap
    {
    public:
        void FUN_14028ab10(const uint32_t& key, void* const& factory);
    };

    static BSTSmartPointerPathingFactoryManager* FUN_14028a410();

    void* vtable;
    FactoryMap factories;
};

// Factory that registers itself with the manager under its key when constructed.
template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::FUN_14028a410()->factories.FUN_14028ab10(key, this);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, BSPathingRequest>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, BSPathingRequest>, Manager>(key)
    {
    }

    AutoRegisterCreator* FUN_14077b6a0(const uint32_t& key);
};

typedef AutoRegisterCreator<PathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64> >
    PathingRequestCreator;

// Constructs the creator for pathing requests and registers it under key.
template <>
PathingRequestCreator* PathingRequestCreator::FUN_14077b6a0(const uint32_t& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_14077b6a0

// @f4 0x14077b6f0
namespace f4m_14077b6f0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequest;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequest, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_14077b6f0

// @f4 0x14077b740
namespace f4m_14077b740 {
extern const uint8_t DAT_142cffef0;
extern const uint8_t DAT_142cfff30;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_14077b740(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142cffef0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142cfff30;
    return factory;
}
}   // namespace f4m_14077b740

// @f4 0x14077b850
namespace f4m_14077b850 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14077b850(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_14077b850

// @f4 0x14077b8a0
namespace f4m_14077b8a0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeCreator(void* creator)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, creator, false);
}

class BSPathingRequest;

template<class Request>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Request* Create() = 0;

    IBSTCreator* FUN_14077b8a0(uint32_t flags);
};

template<>
IBSTCreator<BSPathingRequest>* IBSTCreator<BSPathingRequest>::FUN_14077b8a0(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
        FreeCreator(this);
    return this;
}
}   // namespace f4m_14077b8a0

// @f4 0x14077b8f0
namespace f4m_14077b8f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14077b8f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_14077b8f0

// @f4 0x14077b940
namespace f4m_14077b940 {
class BSPathingRequest;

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
//   BSTDerivedCreator<PathingRequest, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14077b940

// @f4 0x14077b990
namespace f4m_14077b990 {
struct PathingRequest
{
    const void* const* vtable;
};

struct MemoryManager;
extern const void* const DAT_142cffe88[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1424c2110(PathingRequest* request);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

PathingRequest* FUN_14077b990(PathingRequest* request, uint32_t deletionFlags)
{
    request->vtable = DAT_142cffe88;
    FUN_1424c2110(request);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, request, false);
    }
    return request;
}
}   // namespace f4m_14077b990

// @f4 0x14077b9f0
namespace f4m_14077b9f0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cffe88[];
void FUN_141b0f450(void*, void*);
void FUN_1424c1f50(Result1*);

Result1* FUN_14077b9f0()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x140, 0, false));
	if (r1)
	{
	FUN_1424c1f50(r1);
	r1->pVtable = DAT_142cffe88;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14077b9f0

// @f4 0x14077ba60
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_14077ba60 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_14077ba60(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_14077ba60
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14077ba80
namespace f4m_14077ba80 {
struct RC { unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct PathingSpace : RC { virtual ~PathingSpace(); void* m10; unsigned int m18; PathingSpace(); };
// src: RTTI
PathingSpace::PathingSpace() : m10(0), m18(0xffffffff) {}
}   // namespace f4m_14077ba80

// @f4 0x14077bab0
namespace f4m_14077bab0 {
struct WorldSpace;

struct Cell
{
    void* vtable;
    uint8_t formState[0x38];
    uint16_t flags;
    uint8_t cellState[0x86];
    WorldSpace* worldSpace;
};

struct PathingReference
{
    uint32_t referenceCount;

    PathingReference() : referenceCount(0) {}
};

struct PathingSpace : PathingReference
{
    enum Kind
    {
        Invalid = -1,
        InteriorCell = 0,
        ExteriorWorld = 1
    };

    virtual ~PathingSpace();
    PathingSpace(WorldSpace* worldSpace, Cell* cell);

    void* space;
    Kind kind;
};

inline PathingSpace::PathingSpace(WorldSpace* worldSpace, Cell* cell)
    : kind(Invalid)
{
    if (worldSpace)
    {
        space = worldSpace;
        kind = PathingSpace::ExteriorWorld;
        return;
    }

    if (!(cell->flags & 1))
    {
        WorldSpace* cellWorld = cell->worldSpace;
        if (cellWorld)
        {
            space = cellWorld;
            kind = PathingSpace::ExteriorWorld;
            return;
        }
    }

    space = cell;
    kind = PathingSpace::InteriorCell;
}

PathingSpace* FUN_14077bab0(PathingSpace* pathingSpace, WorldSpace* worldSpace, Cell* cell)
{
    pathingSpace->PathingSpace::PathingSpace(worldSpace, cell);
    return pathingSpace;
}
}   // namespace f4m_14077bab0

// @f4 0x14077bb10
namespace f4m_14077bb10 {
// The destructor of BSPathingSpace: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSPathingSpace {
public:
    virtual ~BSPathingSpace();
};

BSPathingSpace::~BSPathingSpace()
{
}
}   // namespace f4m_14077bb10

// @f4 0x14077bb30
namespace f4m_14077bb30 {
extern "C" void FUN_141b10470(int* out, const char* name, uint32_t a, uint32_t b);

// src: reasoned name — looks up a named pathing-space id.
int FUN_14077bb30(int unused)
{
    int value = 0;
    FUN_141b10470(&value, "PathingSpace", 0, 0);
    return value;
}
}   // namespace f4m_14077bb30

// @f4 0x14077bb70
namespace f4m_14077bb70 {
uint64_t FUN_141b10470(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142cfffa8[];

uint32_t FUN_14077bb70()
{
    uint32_t outputValue1;
    outputValue1 = 0;
    FUN_141b10470(reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(DAT_142cfffa8), 0, 0);
    const uint32_t value3 = outputValue1;
    return value3;
}
}   // namespace f4m_14077bb70

// @f4 0x14077bbb0
namespace f4m_14077bbb0 {
// src: PC_PDB_2019 0x14077bbb0

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr) {
            RefManager::Acquire(pPtr);
        }
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject) {
            RefManager::Release(pObject);
        }
    }
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESWorldSpace;
class TESObjectCELL;

class BSPathingSpace
{
public:
    virtual unsigned int QType() const;
    virtual void Unk01();
    virtual void Unk02();
    virtual ~BSPathingSpace();
    virtual bool IsEqual(const BSTSmartPointer<BSPathingSpace>& aspSpace) const = 0;
    volatile long uiRefCount;
};

class PathingSpace : public BSPathingSpace
{
public:
    enum PATHING_SPACE_TYPE
    {
        TYPE_WORLDSPACE = 0,
        TYPE_INTERIOR = 1
    };

    virtual bool IsEqual(const BSTSmartPointer<BSPathingSpace>& aspSpace) const;

    union {
        TESWorldSpace* pWorldSpace;
        TESObjectCELL* pInteriorCell;
    };                              // +0x10
    PATHING_SPACE_TYPE eType;       // +0x18
};

bool PathingSpace::IsEqual(const BSTSmartPointer<BSPathingSpace>& aspSpace) const
{
    bool bResult = false;
    if (aspSpace->QType() == QType()) {
        BSTSmartPointer<PathingSpace> spOther(static_cast<PathingSpace*>(aspSpace.get()));
        bResult = spOther->eType == eType && spOther->pWorldSpace == pWorldSpace;
    }
    return bResult;
}
}   // namespace f4m_14077bbb0

// @f4 0x14077bc50
namespace f4m_14077bc50 {
struct Arg3;
struct Object;

struct Arg3
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

unsigned char FUN_1404974f0(unsigned __int64);

unsigned char FUN_14077bc50(Object* apThis, void*, void*, Arg3* apArg3)
{
	apArg3->u0 = 0xff7fffff;
	if (apThis->u18 == 1)
	{
	unsigned char r0 = FUN_1404974f0(apThis->u10);
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14077bc50

// @f4 0x14077bca0
namespace f4m_14077bca0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14077bca0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14077bca0

// @f4 0x14077bd70
namespace f4m_14077bd70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14077bd70(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14077bd70

// @f4 0x14077bd90
namespace f4m_14077bd90 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14077bd90(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14077bd90

// @f4 0x14077be30
namespace f4m_14077be30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfff60;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14077be30(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfff60;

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
}   // namespace f4m_14077be30

// @f4 0x14077be80
namespace f4m_14077be80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfff60;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14077be80(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfff60;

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
}   // namespace f4m_14077be80

// @f4 0x14077bee0
namespace f4m_14077bee0 {
extern int DAT_145a060e8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_14077bee0()
{
    if (DAT_145a060e8 == 0)
    {
        FUN_141b10470(&DAT_145a060e8, "PathingStreamMasterFileRead", 0, 0);
    }
    return DAT_145a060e8;
}
}   // namespace f4m_14077bee0

// @f4 0x14077bf20
namespace f4m_14077bf20 {
// src: RTTI
class PathingStreamMasterFileRead
{
public:
    bool FUN_14077bf20(uint8_t* value);

    uint64_t       unk00;
    const uint8_t* cursor; // 0x08
};

// Virtual slot 10: reads one byte.
bool PathingStreamMasterFileRead::FUN_14077bf20(uint8_t* value)
{
    memcpy_s(value, 1, cursor, 1);
    ++cursor;
    return true;
}
}   // namespace f4m_14077bf20

// @f4 0x14077bf60
namespace f4m_14077bf60 {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool FUN_14077bf60(Buffer* object, uint8_t* destination)
{
    memcpy_s(destination, 1, object->unknown008, 1);
    ++object->unknown008;
    return true;
}
}   // namespace f4m_14077bf60

// @f4 0x14077bfa0
namespace f4m_14077bfa0 {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool FUN_14077bfa0(Buffer* object, uint8_t* destination)
{
    memcpy_s(destination, 1, object->unknown008, 1);
    ++object->unknown008;
    return true;
}
}   // namespace f4m_14077bfa0

// @f4 0x14077bfe0
namespace f4m_14077bfe0 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool FUN_14077bfe0(Stream* object, void* destination)
{
    memcpy_s(destination, 2, object->source, 2);
    object->source += 2;
    return true;
}
}   // namespace f4m_14077bfe0
