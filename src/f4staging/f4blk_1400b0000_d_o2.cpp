// src/f4staging/f4blk_1400b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stddef.h>
#include "BSExtraData.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSSimpleList.h"
#include "BSPointerHandle.h"

// @f4 0x1400bd080
namespace f4m_1400bd080 {
extern "C" const uint8_t DAT_142c537d0;

// src: vtable identifies ExtraEditorRefMoveData.
void* InitializeExtraEditorRefMoveData(void* storage, const void* reference)
{
    uint8_t* data = static_cast<uint8_t*>(storage);
    data[0x12] = 0x4B;
    *reinterpret_cast<uint64_t*>(data + 0x08) = 0;
    *reinterpret_cast<uint16_t*>(data + 0x10) = 0;
    *reinterpret_cast<const void**>(data) = &DAT_142c537d0;

    if (reference) {
        const uint8_t* source = static_cast<const uint8_t*>(reference);
        uint32_t* angles = reinterpret_cast<uint32_t*>(data + 0x18);
        const uint32_t* sourceAngles = reinterpret_cast<const uint32_t*>(source + 0xC0);
        angles[0] = sourceAngles[0];
        angles[1] = sourceAngles[1];
        angles[2] = sourceAngles[2];

        uint32_t* position = reinterpret_cast<uint32_t*>(data + 0x24);
        const uint32_t* sourcePosition = reinterpret_cast<const uint32_t*>(source + 0xD0);
        position[0] = sourcePosition[0];
        position[1] = sourcePosition[1];
        position[2] = sourcePosition[2];

        uint32_t* savedPosition = reinterpret_cast<uint32_t*>(data + 0x30);
        savedPosition[0] = position[0];
        savedPosition[1] = position[1];
        savedPosition[2] = position[2];
    }

    return storage;
}
}   // namespace f4m_1400bd080

// @f4 0x1400bd100
namespace f4m_1400bd100 {
class ExtraHasNoRumors  // src: RTTI ??_7ExtraHasNoRumors@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t pad[5];
    uint8_t unk18;
    virtual ~ExtraHasNoRumors() {}
    ExtraHasNoRumors() {}
};

ExtraHasNoRumors* FUN_1400bd100(ExtraHasNoRumors* self, uint8_t a)
{
    self->type = 0x4d;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraHasNoRumors::ExtraHasNoRumors();
    return self;
}
}   // namespace f4m_1400bd100

// @f4 0x1400bd130
namespace f4m_1400bd130 {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: modding community (CommonLibF4 BSSoundHandle)
struct BSSoundHandle
{
    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    uint32_t soundID;     // 00
    bool assumeSuccess;   // 04
    int8_t state;         // 05
};

// src: RTTI
class ExtraSound : public BSExtraData
{
public:
    ExtraSound(BSSoundHandle handle);
    virtual ~ExtraSound();

    BSSoundHandle handle;   // 18
};

ExtraSound::ExtraSound(BSSoundHandle handle) : BSExtraData(0x4e)
{
    this->handle = handle;
}
}   // namespace f4m_1400bd130

// @f4 0x1400bd170
namespace f4m_1400bd170 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400bd170(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bd170

// @f4 0x1400bd190
namespace f4m_1400bd190 {
struct SaveBuffer;

extern "C" {
void FUN_140d0a110(SaveBuffer* buffer, uint32_t requiredCapacity);
void FUN_140d09eb0(SaveBuffer* buffer, const void* data, uint32_t size,
                   uint32_t elementSize, uint32_t flags);
}

// src: reasoned name
void SaveFloatAndField(const void* object, SaveBuffer* buffer)
{
    const uint8_t* fields = static_cast<const uint8_t*>(object);
    uint8_t* storage = reinterpret_cast<uint8_t*>(buffer);
    uint32_t& offset = *reinterpret_cast<uint32_t*>(storage + 0x14);
    const uint32_t end = offset + 4;
    const float value = *reinterpret_cast<const float*>(fields + 0x24);

    if (end > *reinterpret_cast<const uint32_t*>(storage + 0x10))
        FUN_140d0a110(buffer, end);

    uint8_t* data = *reinterpret_cast<uint8_t**>(storage + 0x08);
    *reinterpret_cast<float*>(data + offset) = value;
    offset = end;
    FUN_140d09eb0(buffer, fields + 0x28, 4, 4, 0);
}
}   // namespace f4m_1400bd190

// @f4 0x1400bd210
namespace f4m_1400bd210 {
void FUN_140d06e20(void* stream, void* data, uint32_t size, uint32_t alignment);

struct Object_1400bd210
{
    void FUN_1400bd210(void* stream);

    char pad0[0x24];
    uint32_t first;     // 0x24
    uint32_t second;    // 0x28
};

void Object_1400bd210::FUN_1400bd210(void* stream)
{
    FUN_140d06e20(stream, &first, 4, 4);
    FUN_140d06e20(stream, &second, 4, 4);
}
}   // namespace f4m_1400bd210

// @f4 0x1400bd260
namespace f4m_1400bd260 {
extern "C" float DAT_142c4b194;

// src: reasoned name from the float tolerance and value comparison.
bool DifferInFloatOrValue(const void* left, const void* right)
{
    const uint8_t* lhs = static_cast<const uint8_t*>(left);
    const uint8_t* rhs = static_cast<const uint8_t*>(right);
    const float rightValue = *reinterpret_cast<const float*>(rhs + 0x24);
    const float leftValue = *reinterpret_cast<const float*>(lhs + 0x24);

    const bool withinTolerance = leftValue > rightValue
        ? !(leftValue - rightValue >= DAT_142c4b194)
        : !(rightValue - leftValue >= DAT_142c4b194);

    if (withinTolerance &&
        *reinterpret_cast<const uint32_t*>(lhs + 0x28) ==
        *reinterpret_cast<const uint32_t*>(rhs + 0x28))
        return false;

    return true;
}
}   // namespace f4m_1400bd260

// @f4 0x1400bd2b0
namespace f4m_1400bd2b0 {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: modding community (CommonLibF4 BSSoundHandle)
struct BSSoundHandle
{
    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    uint32_t soundID;     // 00
    bool assumeSuccess;   // 04
    int8_t state;         // 05
};

// src: RTTI
class ExtraCreatureMovementSound : public BSExtraData
{
public:
    ExtraCreatureMovementSound(BSSoundHandle handle);
    virtual ~ExtraCreatureMovementSound();

    BSSoundHandle handle;   // 18
};

ExtraCreatureMovementSound::ExtraCreatureMovementSound(BSSoundHandle handle) : BSExtraData(0x86)
{
    this->handle = handle;
}
}   // namespace f4m_1400bd2b0

// @f4 0x1400bd2f0
namespace f4m_1400bd2f0 {
class __declspec(novtable) BSExtraData  // src: RTTI
{
public:
	BSExtraData(uint8_t a_type) : next(0), unk10(0), type(a_type) {}

	virtual void Unk00();

	BSExtraData* next;   // 08
	uint16_t     unk10;  // 10
	uint8_t      type;   // 12
};

struct BSSoundHandle
{
	BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

	uint32_t soundID;  // 00
	bool     assumeSuccess;  // 04
	uint8_t  state;          // 05
	uint16_t pad06;    // 06
};

// src: RTTI (ExtraActivateLoopSound) - constructor
class ExtraActivateLoopSound : public BSExtraData
{
public:
	ExtraActivateLoopSound(BSSoundHandle a_handle);

	virtual void Unk00();

	BSSoundHandle handle;  // 18
};

ExtraActivateLoopSound::ExtraActivateLoopSound(BSSoundHandle a_handle) :
	BSExtraData(0x83)
{
	handle = a_handle;
}
}   // namespace f4m_1400bd2f0

// @f4 0x1400bd330
namespace f4m_1400bd330 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400bd330(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bd330

// @f4 0x1400bd350
namespace f4m_1400bd350 {
class ExtraCanTalkToPlayer  // src: RTTI ??_7ExtraCanTalkToPlayer@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t pad[5];
    uint8_t unk18;
    virtual ~ExtraCanTalkToPlayer() {}
    ExtraCanTalkToPlayer() {}
};

ExtraCanTalkToPlayer* FUN_1400bd350(ExtraCanTalkToPlayer* self)
{
    self->type = 0x54;
    self->unk18 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCanTalkToPlayer::ExtraCanTalkToPlayer();
    return self;
}
}   // namespace f4m_1400bd350

// @f4 0x1400bd380
namespace f4m_1400bd380 {
class ExtraCanTalkToPlayer  // src: RTTI ??_7ExtraCanTalkToPlayer@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t pad[5];
    uint8_t unk18;
    virtual ~ExtraCanTalkToPlayer() {}
    ExtraCanTalkToPlayer() {}
};

ExtraCanTalkToPlayer* FUN_1400bd380(ExtraCanTalkToPlayer* self, uint8_t a)
{
    self->type = 0x54;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCanTalkToPlayer::ExtraCanTalkToPlayer();
    return self;
}
}   // namespace f4m_1400bd380

// @f4 0x1400bd3d0
namespace f4m_1400bd3d0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

class ExtraDataBase_1400a95f0
{
public:
    explicit ExtraDataBase_1400a95f0(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual ~ExtraDataBase_1400a95f0();

    ExtraDataBase_1400a95f0* next;   // 0x08
    uint16_t flags;                  // 0x10
    uint8_t type;                    // 0x12
};

class Array_1400bd3d0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00 {};

class ExtraFactionChanges : public ExtraDataBase_1400a95f0
{
public:
    ExtraFactionChanges();
    virtual ~ExtraFactionChanges();

    uint8_t flag18;                                     // 0x18
    Array_1400bd3d0 entries;
    uint64_t field38;                                   // 0x38
};

ExtraFactionChanges::ExtraFactionChanges() : ExtraDataBase_1400a95f0(0x5b), flag18(0), field38(0)
{
}
}   // namespace f4m_1400bd3d0

// @f4 0x1400bd430
namespace f4m_1400bd430 {
struct Object;
struct Arg1;

struct Member20_Object
{
	char data[0x18];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	unsigned char u12;
	char pad13[0x5];
	unsigned char u18;
	char pad19[0x7];
	Member20_Object k20;
	unsigned __int64 u38;
};

struct Member20_Arg1
{
	char data[0x18];
};

struct Arg1
{
	char pad00[0x18];
	unsigned char u18;
	char pad19[0x7];
	Member20_Arg1 k20;
	unsigned __int64 u38;
};

extern void* DAT_142c53870[];
void FUN_1400d1470(void*, void*);

Object* FUN_1400bd430(Object* apThis, Arg1* apArg1)
{
	apThis->u12 = 0x5b;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->pVtable = DAT_142c53870;
	apThis->u18 = (unsigned char)apArg1->u18;
	FUN_1400d1470(&apThis->k20, &apArg1->k20);
	apThis->u38 = apArg1->u38;
	return apThis;
}
}   // namespace f4m_1400bd430

// @f4 0x1400bd4f0
namespace f4m_1400bd4f0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400bd540(void* heap, void* block, unsigned int flags) throw();
struct ContextScope {
    ContextScope(unsigned int context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ContextScope() { DAT_146a8c9c0 = saved; }
    unsigned int saved;
};
void FUN_1400bd4f0(void* heap, void* block)
{
    ContextScope scope(0x5e);
    if (block)
        FUN_1400bd540(heap, block, -1);
}
}   // namespace f4m_1400bd4f0

// @f4 0x1400bd5e0
namespace f4m_1400bd5e0 {
struct Entry
{
    const void* key;
    bool enabled;
    uint32_t metadata;
};

struct EntryList
{
    char listState[0x20];
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    bool FUN_1400bd5e0(const void* key, bool enabled);
};

bool EntryList::FUN_1400bd5e0(const void* key, bool enabled)
{
    uint32_t size = count;
    Entry* end = 0;
    Entry* current = end;
    if (size)
    {
        current = entries;
        end = current + size;
    }
    bool found = false;
    for (; current != end; ++current)
    {
        found = current->key == key;
        if (found)
        {
            current->enabled = enabled;
            break;
        }
    }
    return found;
}
}   // namespace f4m_1400bd5e0

// @f4 0x1400bd630
namespace f4m_1400bd630 {
// Finds an entry with the given key in the object's entry range.
// src: PDB 1.10.155

struct Entry_1400bd630
{
    unsigned long long key; // +0x00
    unsigned long long pad; // +0x08
};

struct Object_1400bd630
{
    unsigned char pad00[0x20]; // +0x00..+0x1f
    Entry_1400bd630* entries;   // +0x20
    unsigned char pad28[8];     // +0x28..+0x2f
    unsigned int count;         // +0x30
};

bool FUN_1400bd630(Object_1400bd630* self, unsigned long long key)
{
    unsigned int count = self->count;
    Entry_1400bd630* end = 0;
    Entry_1400bd630* p = end;

    if (count != 0)
    {
        p = self->entries;
        end = p + count;
    }

    bool found = false;
    while (p != end)
    {
        found = (key == p->key);
        if (found)
            break;
        ++p;
    }

    return found;
}
}   // namespace f4m_1400bd630

// @f4 0x1400bd680
namespace f4m_1400bd680 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }
};

class TESFaction;

struct FACTION_RANK
{
    TESFaction* pFaction;   // 00
    signed char cRank;      // 08
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    uint64_t pNext;   // 08
    uint64_t unk10;   // 10
};

class ExtraFactionChanges : public BSExtraData
{
public:
    bool GetIsExpelled(const TESFaction* apFaction) const;
    bool bRemoveCrimeFaction;                    // 18
    BSTArray<FACTION_RANK> FactionChangesA;      // 20
    TESFaction* pCrimeFaction;                   // 38
};

// src: PC_PDB_2019 0x1400bd680
bool ExtraFactionChanges::GetIsExpelled(const TESFaction* apFaction) const
{
    FACTION_RANK* pIter = FactionChangesA.begin();
    FACTION_RANK* pEnd = FactionChangesA.end();
    bool bFound = false;
    for (; pIter != pEnd; ++pIter)
    {
        bFound = apFaction == pIter->pFaction;
        if (bFound)
            break;
    }
    return bFound && pIter->cRank == -1;
}
}   // namespace f4m_1400bd680

// @f4 0x1400bd6e0
namespace f4m_1400bd6e0 {
struct Element {
    void* key;          // +0x00
    int8_t value;       // +0x08
    uint8_t unk09[7];
};

struct ElementArray {
    uint8_t unk00[0x20];
    Element* data;      // +0x20
    uint8_t unk28[0x08];
    uint32_t count;     // +0x30

    Element* begin() const { return count ? data : nullptr; }
    Element* end() const { return count ? data + count : nullptr; }
};

// Looks up `key` and stores the element's value, or -1 when there is no such element.
bool FUN_1400bd6e0(const ElementArray* self, const void* key, int* out) {
    *out = -1;
    Element* end = nullptr;
    Element* it = nullptr;
    if (self->count) {
        it = self->data;
        end = self->data + self->count;
    }
    bool found = false;
    for (; it != end; ++it) {
        found = (key == it->key);
        if (found) {
            *out = it->value;
            break;
        }
    }
    return found;
}
}   // namespace f4m_1400bd6e0

// @f4 0x1400bd900
namespace f4m_1400bd900 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400bd900Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFaction;

// A faction and the rank held in it.  src: PC_PDB_2019 0x1400bd900
struct FACTION_RANK {
    TESFaction* pFaction;
    int8_t cRank;
};

// A position in a BSTArray.
template <class T>
class Unknown1400bd900Iterator {
public:
    explicit Unknown1400bd900Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown1400bd900Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1400bd900Iterator& other) const { return item != other.item; }

    T* item;
};

// The engine's dynamic array.  src: PC_PDB_2019 0x1400bd900
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    Unknown1400bd900Iterator<T> begin() const
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(this->data);
        }
        return Unknown1400bd900Iterator<T>(first);
    }
    Unknown1400bd900Iterator<T> end() const
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + size;
        }
        return Unknown1400bd900Iterator<T>(last);
    }

    void Add(const T& item)
    {
        Unknown1400bd900Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};

// The base of every extra data entry.
class BSExtraData {
public:
    void* vtable;
    BSExtraData* next;
    uint64_t unk10;
};

// The faction changes of a reference.  src: PC_PDB_2019 0x1400bd900
class ExtraFactionChanges : public BSExtraData {
public:
    void AddFactionChanges(const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arOther);

    bool bRemoveCrimeFaction;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionChangesA;
    TESFaction* pCrimeFaction;
};

// src: PC_PDB_2019 0x1400bd900
void ExtraFactionChanges::AddFactionChanges(const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arOther)
{
    for (auto& other : arOther) {
        bool bFound = false;
        for (auto& change : FactionChangesA) {
            bFound = change.pFaction == other.pFaction;
            if (bFound) {
                change.cRank = other.cRank;
            }
        }
        if (!bFound) {
            FactionChangesA.Add(other);
        }
    }
}
}   // namespace f4m_1400bd900

// @f4 0x1400bda20
namespace f4m_1400bda20 {
bool FUN_1400bda20(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400bda20

// @f4 0x1400bda30
namespace f4m_1400bda30 {
struct A
{
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    uint8_t fc;
};

void FUN_1400bda30(A* dst, A* src)
{
    if (src)
    {
        dst->f0 = src->f0;
        dst->f4 = src->f4;
        dst->f8 = src->f8;
        dst->fc = src->fc;
    }
}
}   // namespace f4m_1400bda30

// @f4 0x1400bda60
namespace f4m_1400bda60 {
struct A
{
    uint8_t unk00[0x18];
    uint64_t f18;
    uint64_t f20;
};

bool FUN_1400bda60(A* a, A* b)
{
    uint64_t d = a->f18 - b->f18;
    if (d == 0)
        d = a->f20 - b->f20;
    return d != 0;
}
}   // namespace f4m_1400bda60

// @f4 0x1400bda80
namespace f4m_1400bda80 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool FUN_1400bda80(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_1400bda80(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400bda80

// @f4 0x1400bdaa0
namespace f4m_1400bdaa0 {
class TESForm;

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: PC_PDB_2019 (NiColorA)
struct NiColorA
{
    float r, g, b, a;
};

// the color saved with every primitive (real name unknown)
extern const NiColorA DAT_1458d4ae8;

// src: PC_PDB_2019 (BGSPrimitive)
class BGSPrimitive
{
public:
    // src: PC_PDB_2019 (BGSPrimitive::PRIMITIVE_TYPE)
    enum PRIMITIVE_TYPE
    {
    };

    virtual ~BGSPrimitive();

    // src: reasoned name
    PRIMITIVE_TYPE eType;   // 08
    // src: reasoned name
    NiPoint3 Radii;         // 0c
};

// src: RTTI (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;     // 08
    uint8_t ucType;         // 10
    uint8_t pad11[0x18 - 0x11];
};

// src: PC_PDB_2019 (ExtraPrimitive)
class ExtraPrimitive : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    BGSPrimitive* pPrimitive;   // 18
};

// src: PC_PDB_2019 0x1400bdaa0
void ExtraPrimitive::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    BGSPrimitive::PRIMITIVE_TYPE type = pPrimitive->eType;
    NiPoint3 radii = pPrimitive->Radii;
    NiColorA color = DAT_1458d4ae8;
    apSaveGameBuffer->SaveDataEndian(&type, 4, 4, 0);
    apSaveGameBuffer->Write(radii);
    apSaveGameBuffer->Write(color);
}
}   // namespace f4m_1400bdaa0

// @f4 0x1400bdbb0
namespace f4m_1400bdbb0 {
struct Resource {
    virtual void Destroy(uint32_t flags);
};

struct ResourceHolder {
    void* field00;
    void* field08;
    void* field10;
    Resource* resource;
};

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

struct Reader;
void FUN_140d06e20(Reader* reader, void* output, uint32_t size, uint32_t alignment);
Resource* FUN_1401bbc00(uint32_t type, Vector3* firstVector, Vector4* secondVector);

void FUN_1400bdbb0(ResourceHolder* holder, Reader* reader)
{
    if (holder->resource) {
        holder->resource->Destroy(1);
    }
    holder->resource = 0;
    uint32_t type;
    Vector3 firstVector;
    Vector4 secondVector = { 0, 0, 0, 0 };
    FUN_140d06e20(reader, &type, 4, 4);
    FUN_140d06e20(reader, &firstVector, 12, 4);
    FUN_140d06e20(reader, &secondVector, 16, 4);
    holder->resource = FUN_1401bbc00(type, &firstVector, &secondVector);
}
}   // namespace f4m_1400bdbb0

// @f4 0x1400bdc60
namespace f4m_1400bdc60 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool FUN_1400bdc60(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_1400bdc60(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400bdc60

// @f4 0x1400bdc80
namespace f4m_1400bdc80 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" char DAT_142c4bdf0[];
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, void*);
extern "C" void FUN_141b10fc0(void*);
extern "C" void FUN_141b11250(void*);

extern "C" char DAT_142c525e8[];
extern "C" void FUN_1400bdcb0(void*);
struct S { void* vtbl; };
void* FUN_1400bdc80(S* self)
{
    self->vtbl = DAT_142c525e8;
    FUN_1400bdcb0(self);
    self->vtbl = DAT_142c4bdf0;
    return self->vtbl;
}
}   // namespace f4m_1400bdc80

// @f4 0x1400bdcb0
namespace f4m_1400bdcb0 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" char DAT_142c4bdf0[];
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, void*);
extern "C" void FUN_141b10fc0(void*);
extern "C" void FUN_141b11250(void*);

extern "C" void FUN_140723af0(void*);
struct S { char pad[0x18]; void* field18; };
void FUN_1400bdcb0(S* self)
{
    void* p = self->field18;
    if (p) {
        FUN_140723af0(p);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, p, nullptr);
    }
    self->field18 = nullptr;
}
}   // namespace f4m_1400bdcb0

// @f4 0x1400bdd30
namespace f4m_1400bdd30 {
// Compares this patrol extra data with another: when both hold data, FUN_140723b50 compares them; when only one
// does, they differ; when neither does, true.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

bool FUN_140723b50(const void* data, const void* otherData);

// src: CommonLibF4 BSExtraData.h (slots 00-01 and members)
class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& compare) const;

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: RTTI (ExtraPatrolRefData); its field is named by its offset
class ExtraPatrolRefData : public BSExtraData
{
public:
    bool CompareImpl(const BSExtraData& compare) const;   // src: CommonLibF4 BSExtraData.h (BSExtraData slot 01; vtable from the f4decomp symbol map)

    void* unknown018;   // 18
};

bool ExtraPatrolRefData::CompareImpl(const BSExtraData& compare) const
{
    const ExtraPatrolRefData& other = static_cast<const ExtraPatrolRefData&>(compare);
    if (unknown018)
    {
        if (other.unknown018)
            return FUN_140723b50(unknown018, other.unknown018);
        return true;
    }
    return other.unknown018 == NULL ? true : false;
}
}   // namespace f4m_1400bdd30

// @f4 0x1400bdd60
namespace f4m_1400bdd60 {
struct PatrolSrc_dd60 {
    char pad[0x14];
    uint32_t field14;
};

class ExtraPatrolRefInUseData {
public:
    virtual ~ExtraPatrolRefInUseData();
    void* unk08;
    uint16_t unk10;
    uint8_t type12;
    uint32_t unk14;
    uint32_t field18;
};

ExtraPatrolRefInUseData* FUN_1400bdd60(ExtraPatrolRefInUseData* self, PatrolSrc_dd60* src)
{
    self->unk08 = nullptr;
    self->type12 = 0x84;
    self->ExtraPatrolRefInUseData::ExtraPatrolRefInUseData();
    self->unk10 = 0;
    if (src) {
        self->field18 = src->field14;
        return self;
    }
    self->field18 = 0;
    return self;
}
}   // namespace f4m_1400bdd60

// @f4 0x1400bdda0
namespace f4m_1400bdda0 {
// Enumerations from the 1.10.155 symbols (not yet in a shared header).
enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3,
    PROCESS_TYPE_COUNT = 4
};

enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2,
    ACTOR_LIFE_STATE_UNCONSCIOUS = 3,
    ACTOR_LIFE_STATE_REANIMATE = 4,
    ACTOR_LIFE_STATE_RECYCLE = 5,
    ACTOR_LIFE_STATE_RESTRAINED = 6,
    ACTOR_LIFE_STATE_ESSENTIAL_DOWN = 7,
    ACTOR_LIFE_STATE_BLEEDOUT = 8
};

// TESForm::GetFormByNumericID (0x140152c90, static; not declared in shared TESForm.h).
TESForm* FUN_140152c90(unsigned int auiFormID);

// Actor::GetProcessLevel (0x140db8920; not bound in the shared symbol map).
PROCESS_TYPE FUN_140db8920(const Actor* apActor);

// TESObjectREFR's vtable slots beyond TESForm (shared TESObjectREFR.h does not emit a vtable), up to IsDead at slot 192 (+0x600).
class PatrolRefDeadView : public TESObjectREFR
{
public:
    virtual void UnkVFunc4A();
    virtual void UnkVFunc4B();
    virtual void UnkVFunc4C();
    virtual void UnkVFunc4D();
    virtual void UnkVFunc4E();
    virtual void UnkVFunc4F();
    virtual void UnkVFunc50();
    virtual void UnkVFunc51();
    virtual void UnkVFunc52();
    virtual void UnkVFunc53();
    virtual void UnkVFunc54();
    virtual void UnkVFunc55();
    virtual void UnkVFunc56();
    virtual void UnkVFunc57();
    virtual void UnkVFunc58();
    virtual void UnkVFunc59();
    virtual void UnkVFunc5A();
    virtual void UnkVFunc5B();
    virtual void UnkVFunc5C();
    virtual void UnkVFunc5D();
    virtual void UnkVFunc5E();
    virtual void UnkVFunc5F();
    virtual void UnkVFunc60();
    virtual void UnkVFunc61();
    virtual void UnkVFunc62();
    virtual void UnkVFunc63();
    virtual void UnkVFunc64();
    virtual void UnkVFunc65();
    virtual void UnkVFunc66();
    virtual void UnkVFunc67();
    virtual void UnkVFunc68();
    virtual void UnkVFunc69();
    virtual void UnkVFunc6A();
    virtual void UnkVFunc6B();
    virtual void UnkVFunc6C();
    virtual void UnkVFunc6D();
    virtual void UnkVFunc6E();
    virtual void UnkVFunc6F();
    virtual void UnkVFunc70();
    virtual void UnkVFunc71();
    virtual void UnkVFunc72();
    virtual void UnkVFunc73();
    virtual void UnkVFunc74();
    virtual void UnkVFunc75();
    virtual void UnkVFunc76();
    virtual void UnkVFunc77();
    virtual void UnkVFunc78();
    virtual void UnkVFunc79();
    virtual void UnkVFunc7A();
    virtual void UnkVFunc7B();
    virtual void UnkVFunc7C();
    virtual void UnkVFunc7D();
    virtual void UnkVFunc7E();
    virtual void UnkVFunc7F();
    virtual void UnkVFunc80();
    virtual void UnkVFunc81();
    virtual void UnkVFunc82();
    virtual void UnkVFunc83();
    virtual void UnkVFunc84();
    virtual void UnkVFunc85();
    virtual void UnkVFunc86();
    virtual void UnkVFunc87();
    virtual void UnkVFunc88();
    virtual void UnkVFunc89();
    virtual void UnkVFunc8A();
    virtual void UnkVFunc8B();
    virtual void UnkVFunc8C();
    virtual void UnkVFunc8D();
    virtual void UnkVFunc8E();
    virtual void UnkVFunc8F();
    virtual void UnkVFunc90();
    virtual void UnkVFunc91();
    virtual void UnkVFunc92();
    virtual void UnkVFunc93();
    virtual void UnkVFunc94();
    virtual void UnkVFunc95();
    virtual void UnkVFunc96();
    virtual void UnkVFunc97();
    virtual void UnkVFunc98();
    virtual void UnkVFunc99();
    virtual void UnkVFunc9A();
    virtual void UnkVFunc9B();
    virtual void UnkVFunc9C();
    virtual void UnkVFunc9D();
    virtual void UnkVFunc9E();
    virtual void UnkVFunc9F();
    virtual void UnkVFuncA0();
    virtual void UnkVFuncA1();
    virtual void UnkVFuncA2();
    virtual void UnkVFuncA3();
    virtual void UnkVFuncA4();
    virtual void UnkVFuncA5();
    virtual void UnkVFuncA6();
    virtual void UnkVFuncA7();
    virtual void UnkVFuncA8();
    virtual void UnkVFuncA9();
    virtual void UnkVFuncAA();
    virtual void UnkVFuncAB();
    virtual void UnkVFuncAC();
    virtual void UnkVFuncAD();
    virtual void UnkVFuncAE();
    virtual void UnkVFuncAF();
    virtual void UnkVFuncB0();
    virtual void UnkVFuncB1();
    virtual void UnkVFuncB2();
    virtual void UnkVFuncB3();
    virtual void UnkVFuncB4();
    virtual void UnkVFuncB5();
    virtual void UnkVFuncB6();
    virtual void UnkVFuncB7();
    virtual void UnkVFuncB8();
    virtual void UnkVFuncB9();
    virtual void UnkVFuncBA();
    virtual void UnkVFuncBB();
    virtual void UnkVFuncBC();
    virtual void UnkVFuncBD();
    virtual void UnkVFuncBE();
    virtual void UnkVFuncBF();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)
};

static inline bool IsFormDisabled(const TESForm* apForm)
{
    return ((apForm->iFormFlags >> 11) & 1) != 0;
}

static inline bool IsFormDeleted(const TESForm* apForm)
{
    return ((apForm->iFormFlags >> 5) & 1) != 0;
}

static inline Actor* CastToActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

class ExtraPatrolRefInUseData : public BSExtraData
{
public:
    bool GetCanBeUsedBy(const TESObjectREFR* apPotentialUser);

    unsigned int User;   // 0x18: form ID of the reference currently holding the patrol data
};

// src: PC_PDB_2019 0x1400bdda0
// Returns true if apPotentialUser already holds this patrol data, or if the recorded user is no longer a valid
// high-process active actor (in which case User is cleared to 0).
bool ExtraPatrolRefInUseData::GetCanBeUsedBy(const TESObjectREFR* apPotentialUser)
{
    bool bResult = false;
    if (apPotentialUser && apPotentialUser->GetFormID() == User)
    {
        bResult = true;
    }
    else
    {
        TESForm* pForm = FUN_140152c90(User);
        TESObjectREFR* pRef = pForm ? pForm->IsReference() : 0;
        // Q14: manual ref-counting avoids emitting an EH frame under /EHsc (the original unit was built without /EHsc).
        if (pRef)
        {
            pRef->IncRefCount();
        }

        // Q14: splitting the release conditions into three else-if arms causes the constant-zero CSE live range to
        // occupy rsi during register allocation before rematerialization, placing `this` in rbp as in the binary.
        if (!pRef || static_cast<PatrolRefDeadView*>(pRef)->IsDead(false) || IsFormDisabled(pRef) || IsFormDeleted(pRef))
        {
            User = 0;
            bResult = true;
        }
        else if (!CastToActor(pRef))
        {
            User = 0;
            bResult = true;
        }
        else if (CastToActor(pRef)->nLifeState == ACTOR_LIFE_STATE_RESTRAINED
            || CastToActor(pRef)->nLifeState == ACTOR_LIFE_STATE_UNCONSCIOUS
            || FUN_140db8920(CastToActor(pRef)) != PROCESS_TYPE_HIGH)
        {
            User = 0;
            bResult = true;
        }

        if (pRef)
        {
            pRef->DecRefCount();
        }
    }
    return bResult;
}
}   // namespace f4m_1400bdda0

// @f4 0x1400bdea0
namespace f4m_1400bdea0 {
bool FUN_1400bdea0(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400bdea0

// @f4 0x1400bdeb0
namespace f4m_1400bdeb0 {
struct ExtraOcclusionPlaneRefData {
    uint8_t unknown_00[0x18];
    const uint32_t* values;
};

bool FUN_1400bdeb0(ExtraOcclusionPlaneRefData* self, const ExtraOcclusionPlaneRefData* other)
{
    if (!self->values && !other->values)
        return false;
    if (!self->values || !other->values)
        return true;

    const uint32_t* lhs = self->values;
    const uint32_t* rhs = other->values;
    for (int64_t i = 0; i < 4; ++i) {
        if (lhs[i] != rhs[i])
            return true;
    }
    return false;
}
}   // namespace f4m_1400bdeb0

// @f4 0x1400bdf00
namespace f4m_1400bdf00 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    BSExtraData* pNext;         // 0x08
    uint16_t usFlags;           // 0x10
    uint8_t cEtype;             // 0x12
};

struct PortalLinkedRefData
{
    uint32_t refs[2];
};

// src: PC_PDB_2019 0x1400bdf00
class ExtraPortalRefData : public BSExtraData
{
public:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    PortalLinkedRefData* pData;     // 0x18
};

bool ExtraPortalRefData::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraPortalRefData& other = static_cast<const ExtraPortalRefData&>(arCompare);
    bool differ = false;
    if (!pData && !other.pData)
        return differ;
    if (!pData || !other.pData)
        return true;
    for (int i = 0; i < 2; ++i)
    {
        if (pData->refs[i] != other.pData->refs[i])
            return true;
    }
    return differ;
}
}   // namespace f4m_1400bdf00

// @f4 0x1400bdf50
namespace f4m_1400bdf50 {
class ExtraRoomRefData {
public:
    virtual ~ExtraRoomRefData();
    void* unk08;
    uint16_t unk10;
    uint8_t type12;
    uint64_t field18;
};

ExtraRoomRefData* FUN_1400bdf50(ExtraRoomRefData* self)
{
    self->unk08 = nullptr;
    self->type12 = 0x77;
    self->ExtraRoomRefData::ExtraRoomRefData();
    self->unk10 = 0;
    self->field18 = 0;
    return self;
}
}   // namespace f4m_1400bdf50

// @f4 0x1400bdf80
namespace f4m_1400bdf80 {
class ExtraRoomRefData {
public:
    virtual ~ExtraRoomRefData();
    void* unk08;
    uint16_t unk10;
    uint8_t type12;
    uint64_t field18;
};

ExtraRoomRefData* FUN_1400bdf80(ExtraRoomRefData* self, uint64_t value)
{
    self->type12 = 0x77;
    self->field18 = value;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraRoomRefData::ExtraRoomRefData();
    return self;
}
}   // namespace f4m_1400bdf80

// @f4 0x1400bdfb0
namespace f4m_1400bdfb0 {
class BGSLightingTemplate;
class TESImageSpace;
class TESObjectREFR;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class RoomRefData
{
public:
    BSSimpleList<ObjectRefHandle> PortalList;
    BSSimpleList<ObjectRefHandle> RoomList;
    unsigned char cMaster;
    BGSLightingTemplate* pLightingTemplate;
    TESImageSpace* pImageSpace;
};

class ExtraRoomRefData : public BSExtraData
{
public:
    RoomRefData* pData;

private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
};

// src: PC_PDB_2019 0x1400bdfb0
bool ExtraRoomRefData::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraRoomRefData& kOther = static_cast<const ExtraRoomRefData&>(arCompare);
    bool bDifferent = false;

    if (pData || kOther.pData)
    {
        if (!pData || !kOther.pData)
            bDifferent = true;

        if (!bDifferent)
        {
            // Q14: bitwise xor matches the original's byte xor instruction on cMaster
            if (kOther.pData->cMaster ^ pData->cMaster)
                bDifferent = true;
        }

        if (!bDifferent)
        {
            const BSSimpleList<ObjectRefHandle>* pThisNode = &pData->RoomList;
            const BSSimpleList<ObjectRefHandle>* pOtherNode = &kOther.pData->RoomList;

            if ((pThisNode == nullptr) != (pOtherNode == nullptr))
                bDifferent = true;

            if (!bDifferent)
            {
                while (!bDifferent)
                {
                    if (!pThisNode || !pOtherNode)
                        break;
                    if (!(pThisNode->m_item == pOtherNode->m_item))
                        bDifferent = true;
                    pOtherNode = pOtherNode->m_pkNext;
                    pThisNode = pThisNode->m_pkNext;
                }
            }
        }

        if (!bDifferent)
        {
            if (pData->pLightingTemplate != kOther.pData->pLightingTemplate)
                bDifferent = true;
        }

        if (!bDifferent)
        {
            if (pData->pImageSpace != kOther.pData->pImageSpace)
                bDifferent = true;
        }
    }

    return bDifferent;
}
}   // namespace f4m_1400bdfb0
