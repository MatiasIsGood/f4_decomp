// src/f4staging/f4blk_140770000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140776160
namespace f4m_140776160 {
struct Position {
    uint32_t x;
    uint32_t y;
};

class CellBase {
public:
    CellBase()
    {
        zero = 0;
    }
    uint32_t zero;
    uint32_t spare;
};

class PathingCell : public CellBase {
public:
    PathingCell(const Position* pos);
    virtual ~PathingCell();
    uint32_t left;
    uint32_t top;
};

PathingCell::PathingCell(const Position* pos)
    : CellBase()
{
    left = pos->x;
    top = pos->y;
}
}   // namespace f4m_140776160

// @f4 0x140776190
namespace f4m_140776190 {
// The destructor of BSPathingCell: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSPathingCell {
public:
    virtual ~BSPathingCell();
};

BSPathingCell::~BSPathingCell()
{
}
}   // namespace f4m_140776190

// @f4 0x1407761b0
namespace f4m_1407761b0 {
extern int DAT_145a060f8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1407761b0()
{
    if (DAT_145a060f8 == 0)
    {
        FUN_141b10470(&DAT_145a060f8, "PathingCell", 0, 0);
    }
    return DAT_145a060f8;
}
}   // namespace f4m_1407761b0

// @f4 0x1407761f0
namespace f4m_1407761f0 {
extern int DAT_145a060f8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1407761f0()
{
    if (DAT_145a060f8 == 0)
    {
        FUN_141b10470(&DAT_145a060f8, "PathingCell", 0, 0);
    }
    return DAT_145a060f8;
}
}   // namespace f4m_1407761f0

// @f4 0x140776230
namespace f4m_140776230 {
// PathingCell stand-in: only the two fields this function reads.
struct PathingCell {
    void* vtable_0;
    uint64_t field_8;
    int field_10;
    int field_14;
};

// Stand-in for the visitor passed in: only the two virtual slots this function calls, in order.
struct CellVisitor {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int value);
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11(int value);
};

void FUN_140776230(PathingCell* cell, CellVisitor* visitor) {
    visitor->VirtualSlot11(cell->field_10);
    if (cell->field_10 != 0) {
        return visitor->VirtualSlot5(cell->field_14);
    }
    return visitor->VirtualSlot11(cell->field_14);
}
}   // namespace f4m_140776230

// @f4 0x140776280
namespace f4m_140776280 {
class PathingCell;
class PathingCellManager;

// A pathing stream as read here: slot 5 reads a form id, slot 11 a form id with a "none" flag, slot 12 a raw id,
// slot 17 gives the stream's type id.
class PathingCellStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void ReadFormID(uint32_t* id);                     // 5
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void ReadFormIDOrNone(uint32_t* id, bool* none);  // 11
    virtual void ReadRawID(uint32_t* id);                      // 12
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual uint32_t GetTypeID();                              // 17
};

// The ids a pathing cell is keyed by.
struct PathingCellIDs {
    char unk00[0x10];      // 00
    uint32_t worldID;      // 10
    uint32_t cellID;       // 14
};

extern uint32_t DAT_145a060e8;                  // the "PathingStreamMasterFileRead" type id, made on first use
extern PathingCellManager* DAT_1458cd038;       // the pathing cell manager

void FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // registers a stream type name
void* FUN_14076c940(PathingCellManager* manager, uint32_t id);                // a known pathing cell, or NULL

// The id of master-file pathing streams (registered on first use).
inline uint32_t PathingMasterFileReadType()
{
    if (!DAT_145a060e8) {
        FUN_141b10470(&DAT_145a060e8, "PathingStreamMasterFileRead", NULL, NULL);
    }
    return DAT_145a060e8;
}

// src: RTTI .?AVPathingCell@@, virtual function slot 3; the real name is not known yet.
// Loads the cell's ids: an exterior cell (no worldspace) reads a raw cell id, an interior one a form id; when the
// stream is not a master-file stream, an id the cell manager does not know is cleared.
void FUN_140776280(PathingCellIDs* ids, PathingCellStream* stream)
{
    bool none = false;
    uint32_t worldID;
    stream->ReadFormIDOrNone(&worldID, &none);
    ids->worldID = worldID;
    uint32_t cellID;
    if (!worldID && !none) {
        stream->ReadRawID(&cellID);
        const uint32_t masterType = PathingMasterFileReadType();
        if (stream->GetTypeID() != masterType && !FUN_14076c940(DAT_1458cd038, cellID)) {
            ids->cellID = 0;
            return;
        }
        ids->cellID = cellID;
        return;
    }
    stream->ReadFormID(&cellID);
    ids->cellID = cellID;
    const uint32_t masterType = PathingMasterFileReadType();
    if (stream->GetTypeID() != masterType && !FUN_14076c940(DAT_1458cd038, worldID)) {
        ids->worldID = 0;
    }
}
}   // namespace f4m_140776280

// @f4 0x1407763b0
namespace f4m_1407763b0 {
struct Cls_1407763b0 {
    uint8_t unk00[0x10];
    uint32_t field10;
    uint32_t field14;
};

extern "C" void FUN_1407763b0(Cls_1407763b0* self, void* obj)
{
    uint32_t value = self->field10;
    if (value != 0) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, uint32_t*);
        reinterpret_cast<Fn>(vtable[1])(obj, &value);
        self->field10 = value;
    } else {
        value = self->field14;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, uint32_t*);
        reinterpret_cast<Fn>(vtable[1])(obj, &value);
        self->field14 = value;
    }
}
}   // namespace f4m_1407763b0

// @f4 0x140776410
namespace f4m_140776410 {
extern "C" void* FUN_14076c940(void* self, uint32_t id);
extern "C" void* DAT_1458cd038;

struct FUN_140776410_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void* FUN_140776410(FUN_140776410_Struct* self)
{
    uint32_t id = self->unk10;
    if (id == 0) {
        id = self->unk14;
    }
    void* result = FUN_14076c940(DAT_1458cd038, id);
    if (result != nullptr) {
        uint8_t type = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1A);
        if (type != 0x3F && type != 0x4A) {
            result = nullptr;
        }
    }
    return result;
}
}   // namespace f4m_140776410

// @f4 0x140776450
namespace f4m_140776450 {
uint64_t FUN_14076c940(uint64_t, uint32_t);

extern uint64_t DAT_1458cd038;

uint64_t FUN_140776450(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = DAT_1458cd038;
    const uint64_t callResult1 = FUN_14076c940(value2, value1);
    if (!(callResult1 == 0)) {
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x1a);
        return (value4 == 0x4a) ? callResult1 : static_cast<uint64_t>(0);
    }
    return callResult1;
}
}   // namespace f4m_140776450

// @f4 0x140776490
namespace f4m_140776490 {
extern "C" void* FUN_14076c940(void* self, uint32_t id);
extern "C" void* DAT_1458cd038;

struct FUN_140776490_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void* FUN_140776490(FUN_140776490_Struct* self)
{
    void* result = nullptr;
    if (self->unk10 == 0) {
        void* obj = FUN_14076c940(DAT_1458cd038, self->unk14);
        if (obj != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x1A) == 0x3F) {
            result = obj;
        }
    }
    return result;
}
}   // namespace f4m_140776490

// @f4 0x1407764d0
namespace f4m_1407764d0 {
struct Form_1407764d0
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

extern void* DAT_1458cd038;

Form_1407764d0* FUN_14076c940(void* manager, uint32_t id);
void*           FUN_140066950(Form_1407764d0* form, uint32_t index);

struct Object_1407764d0
{
    void* FUN_1407764d0() const;

    uint8_t  unk00[0x10];
    uint32_t formID; // 0x10
    uint32_t index;  // 0x14
};

void* Object_1407764d0::FUN_1407764d0() const
{
    if (formID)
    {
        Form_1407764d0* form = FUN_14076c940(DAT_1458cd038, formID);
        if (form)
        {
            Form_1407764d0* typed = form->formType == 0x4a ? form : NULL;
            if (typed)
            {
                return FUN_140066950(typed, index);
            }
        }
    }
    return NULL;
}
}   // namespace f4m_1407764d0

// @f4 0x140776520
namespace f4m_140776520 {
class TESForm
{
public:
    uint8_t pad00[0x1a];
    uint8_t cFormType;
};

class TESObjectCELL : public TESForm
{
};

class TESWorldSpace : public TESForm
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

class Pathing
{
public:
    TESForm* GetFormByNumericID(unsigned int auiFormID) const;
};

extern Pathing* DAT_1458cd038;

template <typename T>
inline T* FormCast(TESForm* apForm, uint8_t acFormType)
{
    if (apForm)
    {
        return (apForm->cFormType == acFormType) ? static_cast<T*>(apForm) : 0;
    }
    return 0;
}

struct PathingCellInfo
{
    unsigned int uiWorldSpaceID;
    unsigned int uiCellID;
};

class BSPathingCell
{
public:
    uint8_t pad00[0x10];
};

class PathingCell : public BSPathingCell
{
public:
    PathingCellInfo Info;

    TESObjectCELL* GetCell() const;
};

// src: PC_PDB_2019 0x140776520
TESObjectCELL* PathingCell::GetCell() const
{
    if (Info.uiWorldSpaceID != 0)
    {
        TESWorldSpace* pWorldSpace = FormCast<TESWorldSpace>(DAT_1458cd038->GetFormByNumericID(Info.uiWorldSpaceID), 0x4a);
        return pWorldSpace ? pWorldSpace->GetCellFromKey(Info.uiCellID) : 0;
    }
    return FormCast<TESObjectCELL>(DAT_1458cd038->GetFormByNumericID(Info.uiCellID), 0x3f);
}
}   // namespace f4m_140776520

// @f4 0x1407765a0
namespace f4m_1407765a0 {
extern uint32_t DAT_145a060f8;
void FUN_141b10470(uint32_t* typeId, const char* name, uint32_t a, uint32_t b);

struct PathingCellHandle;

class PathingCell {
public:
    virtual void cellSlot0() = 0;
    virtual uint32_t GetType() const = 0;

    int unk08;
    int unk0C;
    int gridX;
    int gridY;

    bool operator==(const PathingCellHandle& other) const;
};

struct PathingCellHandle {
    PathingCell* cell;
};

// src: RTTI (slot 5 of ??_7PathingCell@@6B@); equality of two pathing cells.
bool PathingCell::operator==(const PathingCellHandle& other) const {
    PathingCell* p = other.cell;
    if (p != this) {
        if (p) {
            uint32_t type = DAT_145a060f8;
            if (!type) {
                FUN_141b10470(&DAT_145a060f8, "PathingCell", 0, 0);
                type = DAT_145a060f8;
            }
            if (p->GetType() != type || other.cell->gridX != gridX || other.cell->gridY != gridY)
                return false;
        } else {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1407765a0

// @f4 0x1407766e0
namespace f4m_1407766e0 {
void* FUN_140776520(void);
void FUN_1403b49a0(void*);

void FUN_1407766e0(void)
{
    void* result = FUN_140776520();
    if (result != 0)
    {
        FUN_1403b49a0(result);
    }
}
}   // namespace f4m_1407766e0

// @f4 0x140776710
namespace f4m_140776710 {
// src: reasoned name
struct Object {
    char unknown000[0x10];
    uint32_t first;
    uint32_t second;

    bool FUN_140776710() const;
};

// True when either count is non-zero.
bool Object::FUN_140776710() const
{
    return first != 0 || second != 0;
}
}   // namespace f4m_140776710

// @f4 0x140776730
namespace f4m_140776730 {
struct Result0;

struct Result0
{
	char pad00[0x44];
	unsigned char u44;
};

Result0* FUN_140776520();

unsigned char FUN_140776730()
{
	Result0* r0 = FUN_140776520();
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u44 == 8)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140776730

// @f4 0x140776760
namespace f4m_140776760 {
// Returns the current object.  src: reasoned name
extern "C" void* FUN_140776520();

// The object being tested.  src: reasoned name
struct Object
{
    char pad000[0x44];
    unsigned char m_uc44;  // 0x44
};

// Reports whether the object's type is one of the accepted kinds.
// src: reasoned name
bool FUN_140776760()
{
    Object* obj = (Object*)FUN_140776520();
    if (obj != NULL)
    {
        unsigned char type = obj->m_uc44;
        if (type == 4 || (unsigned char)(type - 7) <= 1)
            return true;
    }
    return false;
}
}   // namespace f4m_140776760

// @f4 0x140776790
namespace f4m_140776790 {
// src: PC_PDB_2019 0x140776790

namespace BSCRC32
{
    enum ForceCaseMode
    {
        FORCE_CASE_NONE = 0
    };
    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern "C" unsigned int DAT_145a060f8;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int QType() const;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell>& aspOtherCell) const = 0;
    volatile long uiRefCount;
};

struct PathingCellInfo
{
    unsigned int uiWorldSpaceID;   // +0x10
    unsigned int uiCellID;         // +0x14
};

class PathingCell : public BSPathingCell
{
public:
    static unsigned int QClassType()
    {
        if (!DAT_145a060f8) {
            BSCRC32::GenerateCRC(DAT_145a060f8, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
        }
        return DAT_145a060f8;
    }

    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell>& aspOtherCell) const;

    PathingCellInfo Info;   // +0x10
};

template <class T>
__forceinline const T* PathingCellCast(const BSTSmartPointer<BSPathingCell>& arspCell)
{
    if (arspCell.get() && arspCell.get()->QType() == T::QClassType()) {
        return static_cast<const T*>(arspCell.get());
    }
    return 0;
}

bool PathingCell::IsInSameSpace(const BSTSmartPointer<BSPathingCell>& aspOtherCell) const
{
    const PathingCell* pOther = PathingCellCast<PathingCell>(aspOtherCell);
    bool bResult = pOther != 0;
    if (bResult) {
        if (!Info.uiWorldSpaceID) {
            bResult = Info.uiCellID == pOther->Info.uiCellID;
        } else {
            bResult = Info.uiWorldSpaceID == pOther->Info.uiWorldSpaceID;
        }
    }
    return bResult;
}
}   // namespace f4m_140776790

// @f4 0x140776850
namespace f4m_140776850 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140776850(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140776850

// @f4 0x1407768e0
namespace f4m_1407768e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407768e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407768e0

// @f4 0x140776900
namespace f4m_140776900 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140776900(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140776900

// @f4 0x140776970
namespace f4m_140776970 {
struct RefCounted_140776970 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Release(int flags);
    long refCount;
};

extern "C" RefCounted_140776970** FUN_140776970(RefCounted_140776970** self, RefCounted_140776970** src)
{
    RefCounted_140776970* incoming = *src;
    RefCounted_140776970* previous = *self;
    if (incoming != nullptr) {
        _InterlockedIncrement(&incoming->refCount);
    }
    *self = incoming;
    if (previous != nullptr) {
        if (_InterlockedDecrement(&previous->refCount) == 0) {
            previous->Release(1);
        }
    }
    return self;
}
}   // namespace f4m_140776970

// @f4 0x1407769c0
namespace f4m_1407769c0 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_1407769c0(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_1407769c0

// @f4 0x140776a60
namespace f4m_140776a60 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140777390(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140776a60(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140777390(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140776a60

// @f4 0x140776bd0
namespace f4m_140776bd0 {
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140776a60(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void FUN_1407775d0(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void FUN_140776bd0(char* map, unsigned int* key, void* value, bool* inserted)
{
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, *key, 0);
    const unsigned int hash = hashOut;
    while (!FUN_140776a60(map, *(void**)(map + 0x618), hash, key, value, inserted))
    {
        FUN_1407775d0(map);
    }
}
}   // namespace f4m_140776bd0

// @f4 0x140776c80
namespace f4m_140776c80 {
class BSPathingCell;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingCell;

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
    bool FUN_140777800(uint32_t& key, IBSTCreator<BSPathingCell>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140777450();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > > : public BSTDerivedCreator<PathingCell, BSPathingCell > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingCell>* creator = this;
        FUN_140777450()->creators.FUN_140777800(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingCell, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingCell, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > >(key)
{
}
}   // namespace f4m_140776c80

// @f4 0x140776cd0
namespace f4m_140776cd0 {
class BSPathingCell;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingCell;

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
    bool FUN_140777800(uint32_t& key, IBSTCreator<BSPathingCell>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140777450();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingCell>* creator = this;
    FUN_140777450()->creators.FUN_140777800(key, creator);
}
}   // namespace f4m_140776cd0

// @f4 0x140776f20
namespace f4m_140776f20 {
void FUN_140777440(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void FUN_140776f20(char* map)
{
    char* entry = *(char**)(map + 0x618);
    if (entry)
    {
        unsigned int count = *(unsigned int*)(map + 4);
        while (count)
        {
            --count;
            if (*(void**)(entry + 0x10))
            {
                FUN_140777440(entry, (void**)(entry + 8));
                *(void**)(entry + 0x10) = 0;
            }
            entry += 0x18;
        }
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(char**)(map + 0x618) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
    else
    {
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
}
}   // namespace f4m_140776f20
