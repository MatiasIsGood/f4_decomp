// src/f4staging/f4blk_1400b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1400b9000
namespace f4m_1400b9000 {
extern "C" bool FUN_1401e33b0(const void* left, const void* right);

// src: reasoned name
bool CompareOptionalEntries(const void* const* left, const void* const* right)
{
    const void* leftEntry = left[3];
    if (!leftEntry) {
        if (right[3] != leftEntry) {
            return true;
        }
    } else if (FUN_1401e33b0(leftEntry, right[3])) {
        return true;
    }

    return false;
}
}   // namespace f4m_1400b9000

// @f4 0x1400b9040
namespace f4m_1400b9040 {
// ExtraEncounterZone's constructor: an empty extra-data entry of type 0x70 with no zone set.
// src: RTTI (??_7ExtraEncounterZone@@6B@)

class BGSEncounterZone;

class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), unk10(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
};

class ExtraEncounterZone : public BSExtraData {
public:
    ExtraEncounterZone();

    BGSEncounterZone* zone;
};

ExtraEncounterZone::ExtraEncounterZone() : BSExtraData(0x70), zone(0)
{
}
}   // namespace f4m_1400b9040

// @f4 0x1400b9070
namespace f4m_1400b9070 {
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
    bool FUN_1400b9070(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_1400b9070(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400b9070

// @f4 0x1400b9090
namespace f4m_1400b9090 {
// src: PC_PDB_2019 0x1400b9090 (declaration types; members are read and written at byte offsets)

// BSPointerHandle<Actor>: a 32-bit handle into the object handle table.
struct ActorHandle_1400b9090
{
    ActorHandle_1400b9090(const ActorHandle_1400b9090& a_rhs) : handle(a_rhs.handle) {}

    uint32_t handle;
};

// BSPointerHandle<TESObjectREFR>: built from an actor handle.
struct RefHandle_1400b9090
{
    RefHandle_1400b9090(const RefHandle_1400b9090& a_rhs) : handle(a_rhs.handle) {}
    RefHandle_1400b9090(const ActorHandle_1400b9090& a_rhs) : handle(a_rhs.handle) {}

    uint32_t handle;
};

extern float DAT_145ac7a08;
extern const RefHandle_1400b9090 DAT_1438cce04;

// A game-time stamp: unset until started.
struct Timer_1400b9090
{
    Timer_1400b9090() : value(-3.402823466e+38F) {}
    void Start(float a_delay) { value = DAT_145ac7a08 + a_delay; }

    float value;
};

struct Actor_1400b9090
{
    ActorHandle_1400b9090 FUN_140d89690();
};

// MarkerUsedData(unsigned int, Actor*, float)
struct FUN_1400b9090
{
    RefHandle_1400b9090 actor;
    uint32_t marker;
    Timer_1400b9090 time;

    FUN_1400b9090(uint32_t a_marker, Actor_1400b9090* a_actor, float a_delay);
};

FUN_1400b9090::FUN_1400b9090(uint32_t a_marker, Actor_1400b9090* a_actor, float a_delay)
    : actor(a_actor ? a_actor->FUN_140d89690() : DAT_1438cce04), marker(a_marker)
{
    time.Start(a_delay);
}
}   // namespace f4m_1400b9090

// @f4 0x1400b9160
namespace f4m_1400b9160 {
struct Record_1400b9160
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned int value;
};

unsigned int FUN_1400b9160(const Record_1400b9160* record)
{
    return record->value > 0u;
}
}   // namespace f4m_1400b9160

// @f4 0x1400b9170
namespace f4m_1400b9170 {
// src: PC_PDB_2019 0x1400b9170
class Actor;
template<unsigned IndexBits, unsigned FlagBits>
class BSUntypedPointerHandle {
    unsigned iBits;
};
template<class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
class AITimeStamp {
    float fTimeStamp;
};
struct MarkerUsedData {
    BSPointerHandle<Actor> hActorinMarker;
    unsigned uiMarkerId;
    AITimeStamp Expiration;
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

template<class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* current) : pCurrent(current) {}
    bool operator!=(const BSTArrayConstIterator& rhs) const { return pCurrent != rhs.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
private:
    const T* pCurrent;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    bool empty() const { return size == 0; }
    const T* GetData() const { return static_cast<const T*>(this->data); }
    const_iterator begin() const { return const_iterator(empty() ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(empty() ? 0 : GetData() + size); }
};

class ExtraUsedMarkers : public BSExtraData {
public:
    bool GetMarkerUsed(unsigned int auiMarkerIndex) const;
    BSTArray<MarkerUsedData> UsedMarkerArray;
};

bool ExtraUsedMarkers::GetMarkerUsed(unsigned int auiMarkerIndex) const
{
    for (const MarkerUsedData& marker : UsedMarkerArray) {
        if (auiMarkerIndex == marker.uiMarkerId)
            return true;
    }
    return false;
}
}   // namespace f4m_1400b9170

// @f4 0x1400b9400
namespace f4m_1400b9400 {
struct MarkerUsedData_1400b9400
{
    uint32_t unk00;
    uint32_t markerIndex;
    float unk08;
};

struct ReservedMarkerArray_1400b9400
{
    MarkerUsedData_1400b9400* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

class BSExtraData_1400b9400
{
public:
    virtual ~BSExtraData_1400b9400() {}
};

class ExtraReservedMarkers : public BSExtraData_1400b9400
{
public:
    bool GetMarkerReserved(unsigned int auiMarkerIndex) const;

private:
    uint64_t unk08;
    uint64_t unk10;
    ReservedMarkerArray_1400b9400 ReservedMarkerArray;
};

extern float DAT_145ac7a08;
bool ExtraReservedMarkers::GetMarkerReserved(unsigned int auiMarkerIndex) const
{
    bool result = false;
    unsigned int index = 0;
    unsigned int count = ReservedMarkerArray.size;
    if (count != 0)
    {
        const MarkerUsedData_1400b9400* marker = ReservedMarkerArray.data;
        do
        {
            if (auiMarkerIndex == marker->markerIndex)
            {
                if (marker->unk08 - DAT_145ac7a08 > 0.0f)
                    result = true;
                break;
            }
            ++index;
            ++marker;
        } while (index < count);
    }
    return result;
}
}   // namespace f4m_1400b9400

// @f4 0x1400b96a0
namespace f4m_1400b96a0 {
// A handle to a reference: a 21-bit table index, a 5-bit age and a live bit.
struct ReferenceHandle
{
    ReferenceHandle() : value(0) {}

    uint32_t value;
};

struct HandleTarget
{
    void* vtable;
    uint32_t referenceAndIndex;     // 0x08: the owning table index is stored in bits 11 and up
};

struct HandleTableEntry
{
    uint32_t state;
    HandleTarget* object;           // 0x08
};

extern HandleTableEntry DAT_1438cd030[];
extern float DAT_145ac7a08;         // the current game time

// True when the handle still names a live object in the handle table.
inline bool IsLiveHandle(const ReferenceHandle& handle)
{
    uint32_t index = handle.value & 0x1fffff;
    const HandleTableEntry& entry = DAT_1438cd030[index];
    if ((entry.state & 0x04000000) && ((handle.value ^ entry.state) & 0x03e00000) == 0)
        return (entry.object->referenceAndIndex >> 11) == index;
    return false;
}

// A reference remembered under a key until a given time.
struct TimedReference
{
    ReferenceHandle handle;
    uint32_t key;                   // 0x04
    float expiresAt;                // 0x08
};

struct TimedReferenceList
{
    ReferenceHandle FUN_1400b96a0(uint32_t key) const;

    char pad00[0x18];
    TimedReference* entries;        // 0x18
    uint32_t capacity;              // 0x20
    uint32_t allocatorState;        // 0x24
    uint32_t count;                 // 0x28
};

// Returns the reference stored under key if it has not expired and is still live, otherwise an empty handle.
ReferenceHandle TimedReferenceList::FUN_1400b96a0(uint32_t key) const
{
    ReferenceHandle result;
    for (uint32_t i = 0; i < count; ++i)
    {
        const TimedReference& entry = entries[i];
        if (key == entry.key)
        {
            if (entry.expiresAt - DAT_145ac7a08 > 0.0f && IsLiveHandle(entry.handle))
                result = entry.handle;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1400b96a0

// @f4 0x1400b9740
namespace f4m_1400b9740 {
extern const unsigned char DAT_142c533f0[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(char* buffer, unsigned* initFence);
void* FUN_141b0efd0(char* buffer, unsigned size, unsigned align, bool alignFromTop);

struct BSExtraDataVtbl;

struct BSExtraData
{
    BSExtraDataVtbl* __vftable;
    BSExtraData* pNext;
    unsigned __int16 usFlags;
    unsigned __int8 cEtype;
};

struct RunOncePackList
{
    void* m_item;
    RunOncePackList* m_pkNext;
};

struct ExtraRunOncePacks : BSExtraData
{
    RunOncePackList* pPackageList;
};

// ExtraRunOncePacks::ExtraRunOncePacks  // src: PDB 1.10.155
ExtraRunOncePacks* FUN_1400b9740(ExtraRunOncePacks* inst)
{
    inst->cEtype = 27;
    inst->__vftable = (BSExtraDataVtbl*)DAT_142c533f0;
    inst->pNext = 0;
    inst->usFlags = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450((char*)DAT_1438cc980, &DAT_1438cce00);

    RunOncePackList* list = (RunOncePackList*)FUN_141b0efd0((char*)DAT_1438cc980, 16u, 0, false);
    if (list != 0)
    {
        list->m_item = 0;
        list->m_pkNext = 0;
        inst->pPackageList = list;
    }
    else
    {
        inst->pPackageList = 0;
    }
    return inst;
}
}   // namespace f4m_1400b9740

// @f4 0x1400b97d0
namespace f4m_1400b97d0 {
extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_142c533f0[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void FUN_1400aa7a0(__int64);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);

__int64 FUN_1400b97d0(__int64 obj)
{
    __int64 ptr;
    __int64 value;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    ptr = *(__int64*)((char*)obj + 0x18);
    *(__int64*)obj = (__int64)DAT_142c533f0;
    if (ptr != 0) {
        again:
        value = *(__int64*)ptr;
        if (value != 0) {
            if (*(int*)DAT_1438cce00 != 2) {
                FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
            }
            FUN_141b0f2e0((__int64)DAT_1438cc980, value, 0);
            ptr = *(__int64*)((char*)ptr + 8);
            if (ptr != 0) goto again;
        }
        ptr2 = *(__int64*)((char*)obj + 0x18);
        if (*(__int64*)((char*)ptr2 + 8) != 0) {
            do {
                ptr3 = *(__int64*)((char*)ptr2 + 8);
                value2 = *(__int64*)((char*)ptr3 + 8);
                *(__int64*)((char*)ptr3 + 8) = 0;
                value3 = *(__int64*)((char*)ptr2 + 8);
                if (value3 != 0) {
                    FUN_1400aa7a0(value3);
                    if (*(int*)DAT_1438cce00 != 2) {
                        FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
                    }
                    FUN_141b0f2e0((__int64)DAT_1438cc980, value3, 0);
                }
                *(__int64*)((char*)ptr2 + 8) = value2;
            } while (value2 != 0);
        }
        *(__int64*)ptr2 = 0;
        value4 = *(__int64*)((char*)obj + 0x18);
        if (value4 != 0) {
            FUN_1400aa7a0(value4);
            if (*(int*)DAT_1438cce00 != 2) {
                FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
            }
            FUN_141b0f2e0((__int64)DAT_1438cc980, value4, 0);
        }
        *(__int64*)obj = (__int64)DAT_142c4bdf0;
        return (__int64)DAT_142c4bdf0;
    }
    *(__int64*)obj = (__int64)DAT_142c4bdf0;
    return (__int64)DAT_142c4bdf0;
}
}   // namespace f4m_1400b97d0

// @f4 0x1400b9a80
namespace f4m_1400b9a80 {
// src: RTTI
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(nullptr), unk10(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
};

// Distant (LOD) data of a reference.  src: RTTI
class ExtraDistantData : public BSExtraData {
public:
    ExtraDistantData();
    virtual ~ExtraDistantData();

    struct Values {
        Values() : unk00(nullptr), unk08(0.97f) {}

        void* unk00;
        float unk08;
    } values;
};

ExtraDistantData::ExtraDistantData() : BSExtraData(0x13)
{
}
}   // namespace f4m_1400b9a80

// @f4 0x1400b9ab0
namespace f4m_1400b9ab0 {
// src: RTTI ??_7ExtraDistantData@@6B@
class ExtraDistantData {
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t unk13;
    uint8_t unk14, unk15, unk16, unk17;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    virtual ~ExtraDistantData() {}
    ExtraDistantData() {}
};

struct Args { uint32_t a, b, c; };

ExtraDistantData* FUN_1400b9ab0(ExtraDistantData* self, Args* arg) {
    self->type12 = 0x13;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraDistantData::ExtraDistantData();
    self->unk18 = arg->a;
    self->unk1c = arg->b;
    self->unk20 = arg->c;
    return self;
}
}   // namespace f4m_1400b9ab0

// @f4 0x1400b9af0
namespace f4m_1400b9af0 {
struct NavigationQuery;
struct NavigationMesh;

struct Position
{
    float x;
    float y;
    float z;
};

struct ExtraData
{
    void* vtable;
    ExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

struct ExtraPlacement : ExtraData
{
    Position position;
};

bool FUN_1403a5f30(const NavigationMesh* mesh);
bool FUN_1403a5350(NavigationMesh* mesh, const NavigationQuery& query, Position* position,
                   Position* alternatePosition);

void FUN_1400b9af0(ExtraPlacement* placement, NavigationMesh* mesh, const NavigationQuery& query)
{
    if (mesh && FUN_1403a5f30(mesh))
    {
        Position position;
        Position alternatePosition;
        if (FUN_1403a5350(mesh, query, &position, &alternatePosition))
        {
            placement->position.x = position.x;
            placement->position.y = position.y;
            placement->position.z = position.z;
        }
    }
}
}   // namespace f4m_1400b9af0

// @f4 0x1400b9b70
namespace f4m_1400b9b70 {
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

// src: RTTI
class ExtraEnableStateParent : public BSExtraData
{
public:
    ExtraEnableStateParent();
    virtual ~ExtraEnableStateParent();

    bool flag;   // 18
    Field<uint32_t> value;   // 1c
};

ExtraEnableStateParent::ExtraEnableStateParent() : BSExtraData(0x36)
{
    flag = false;
}
}   // namespace f4m_1400b9b70

// @f4 0x1400b9ba0
namespace f4m_1400b9ba0 {
struct Obj {
    uint64_t u00, u08, u10;
    uint8_t f18;
    uint8_t u19, u1a, u1b;
    uint32_t f1c;
};

bool FUN_1400b9ba0(Obj* a, Obj* b) {
    return (b->f1c != a->f1c) || (b->f18 != a->f18);
}
}   // namespace f4m_1400b9ba0

// @f4 0x1400b9bc0
namespace f4m_1400b9bc0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraEnableStateChildren : BSExtraData { unsigned int m18; char pad0[4]; W<void*> m20; ExtraEnableStateChildren(); virtual ~ExtraEnableStateChildren(); };
ExtraEnableStateChildren::ExtraEnableStateChildren() : BSExtraData(0x37), m18(0), m20(0) {}
}   // namespace f4m_1400b9bc0

// @f4 0x1400b9bf0
namespace f4m_1400b9bf0 {
class MemoryManager {
public:
    void Deallocate(void* ptr, bool aligned) throw();
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*) throw();

struct List;
void FUN_1400aa980(List* list) throw();

static inline void FreeMemory(void* ptr)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(ptr, false);
}

struct List {
    int count;
    List* head;

    __forceinline void Clear() {
        while (head != nullptr)
        {
            List* next = head->head;
            head->head = nullptr;
            delete head;
            head = next;
        }
        count = 0;
    }

    ~List() {
        FUN_1400aa980(this);
    }

    void operator delete(void* ptr) {
        FreeMemory(ptr);
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData() {}
    uint64_t a;
    uint64_t b;
};

class ExtraEnableStateChildren : public BSExtraData {
public:
    ~ExtraEnableStateChildren();
    List list;
};

ExtraEnableStateChildren::~ExtraEnableStateChildren()
{
    list.Clear();
}
}   // namespace f4m_1400b9bf0

// @f4 0x1400b9cb0
namespace f4m_1400b9cb0 {
bool FUN_1400b9cb0(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400b9cb0

// @f4 0x1400b9cc0
namespace f4m_1400b9cc0 {
// src: RTTI ??_7ExtraRandomTeleportMarker@@6B@
class BSExtraData {
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    virtual ~BSExtraData() {}
    BSExtraData(uint64_t z) : unk08(z), unk10(0) {}
};

class ExtraRandomTeleportMarker : public BSExtraData {
public:
    uint64_t unk18;

    ExtraRandomTeleportMarker() : BSExtraData(0) { unk18 = 0; }
};

ExtraRandomTeleportMarker* FUN_1400b9cc0(ExtraRandomTeleportMarker* self) {
    self->type12 = 0x3a;
    self->ExtraRandomTeleportMarker::ExtraRandomTeleportMarker();
    return self;
}
}   // namespace f4m_1400b9cc0

// @f4 0x1400b9cf0
namespace f4m_1400b9cf0 {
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
    bool FUN_1400b9cf0(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_1400b9cf0(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400b9cf0

// @f4 0x1400b9d10
namespace f4m_1400b9d10 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraAshPileRef : BSExtraData { W<unsigned int> m18; ExtraAshPileRef(); virtual ~ExtraAshPileRef(); };
ExtraAshPileRef::ExtraAshPileRef() : BSExtraData(0x85), m18(0) {}
}   // namespace f4m_1400b9d10

// @f4 0x1400b9d40
namespace f4m_1400b9d40 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator); // constructor
void FUN_141b10d00(BSTArrayBase* base);               // constructor
// Allocates room for the first items.
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// src: RTTI
class BSExtraData
{
public:
    BSExtraData() : next(NULL), unk10(0) {}
    virtual ~BSExtraData() {}

    BSExtraData* next;  // 0x08
    uint16_t     unk10; // 0x10
    uint8_t      type;  // 0x12
};

struct RefArray_1400b9d40
{
    // Constructs the array with room for the given number of items.
    void Construct(uint32_t count)
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, count, 8);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

// src: RTTI
class ExtraLocationRefType : public BSExtraData
{
public:
    ExtraLocationRefType() { type = 0x8B; }
    virtual ~ExtraLocationRefType() {}
    ExtraLocationRefType* FUN_1400b9d40();

    RefArray_1400b9d40 refTypes; // 0x18
};

// Constructor: an empty list with room for one item.
ExtraLocationRefType* ExtraLocationRefType::FUN_1400b9d40()
{
    this->ExtraLocationRefType::ExtraLocationRefType();
    refTypes.Construct(1);
    return this;
}
}   // namespace f4m_1400b9d40

// @f4 0x1400b9dd0
namespace f4m_1400b9dd0 {
class BGSLocationRefType;

// The block every extra data of an object is chained from.  src: PDB 2019-10-20
class BSExtraData
{
public:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    BSExtraData* pNext; // 0x08
    uint16_t usFlags;   // 0x10
    uint8_t cEtype;     // 0x12
};

// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aiIndex) { return ((T*)data)[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return ((const T*)data)[aiIndex]; }
};

// The location reference types a placed reference carries.  src: PDB 2019-10-20
class ExtraLocationRefType : public BSExtraData
{
public:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator> LocRefTypeA; // 0x18
};

// True when the two blocks hold different location reference types.
// src: PC_PDB_2019 0x1400b9dd0
bool ExtraLocationRefType::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraLocationRefType& rhs = (const ExtraLocationRefType&)arCompare;
    bool bEqual = false;
    if (LocRefTypeA.size == rhs.LocRefTypeA.size)
    {
        bEqual = true;
        for (uint32_t i = 0; i < rhs.LocRefTypeA.size && bEqual; ++i)
            bEqual = rhs.LocRefTypeA[i] == LocRefTypeA[i];
    }
    return !bEqual;
}
}   // namespace f4m_1400b9dd0

// @f4 0x1400b9e40
namespace f4m_1400b9e40 {
// src: RTTI ??_7ExtraLeveledItemBase@@6B@
class BSExtraData {
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    virtual ~BSExtraData() {}
    BSExtraData(uint64_t z) : unk08(z), unk10(0) {}
};

class ExtraLeveledItemBase : public BSExtraData {
public:
    uint64_t unk18;

    ExtraLeveledItemBase() : BSExtraData(0) { unk18 = 0; }
};

ExtraLeveledItemBase* FUN_1400b9e40(ExtraLeveledItemBase* self) {
    self->type12 = 0x90;
    self->ExtraLeveledItemBase::ExtraLeveledItemBase();
    return self;
}
}   // namespace f4m_1400b9e40

// @f4 0x1400b9e70
namespace f4m_1400b9e70 {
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
    bool FUN_1400b9e70(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_1400b9e70(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400b9e70

// @f4 0x1400b9e90
namespace f4m_1400b9e90 {
// ExtraLinkedRef vtable.  src: RTTI (??_7ExtraLinkedRef@@6B@)
extern "C" char DAT_142c534f0[];

// The array base constructor.  src: traced callee
extern "C" void FUN_141b10d00(void* pBase);

// The extra linked-reference object.  src: RTTI (ExtraLinkedRef)
struct ExtraLinkedRef {
    void* m_pVTable;          // +0x00
    void* m_pField08;         // +0x08
    uint16_t m_uField10;      // +0x10
    uint8_t m_ucField12;      // +0x12
    uint8_t m_pad013[5];
    uint32_t m_uField18;      // +0x18
    uint8_t m_pad01c[0x14];
    uint8_t m_pad030[8];
    uint8_t m_ucField38;      // +0x38
};

// Constructs the extra linked-reference object.  src: RTTI (ExtraLinkedRef)
ExtraLinkedRef* FUN_1400b9e90(ExtraLinkedRef* self)
{
    self->m_ucField12 = 0x50;
    self->m_pField08 = 0;
    self->m_uField10 = 0;

    void** pVTable = &self->m_pVTable;
    *pVTable = DAT_142c534f0;
    self->m_uField18 = 0x80000000;

    FUN_141b10d00((char*)self + 0x30);
    self->m_ucField38 = 0;
    return self;
}
}   // namespace f4m_1400b9e90

// @f4 0x1400b9ee0
namespace f4m_1400b9ee0 {
extern void* DAT_1458df790;
extern void* DAT_1458df6b0;

struct Obj { void* ptr; };

bool FUN_1400b9ee0(Obj* self) {
    void* p = self->ptr;
    void* a = DAT_1458df790;
    void* b = DAT_1458df6b0;
    if ((a && p == a) || (b && p == b))
        return true;
    return false;
}
}   // namespace f4m_1400b9ee0

// @f4 0x1400b9f20
namespace f4m_1400b9f20 {
class TESObjectREFR;
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    virtual void Func00(); virtual void Func01(); virtual void Func02(); virtual void Func03(); virtual void Func04();
    virtual void Func05(); virtual void Func06(); virtual void Func07(); virtual void Func08(); virtual void Func09();
    virtual void Func10(); virtual void Func11(); virtual void Func12(); virtual void Func13(); virtual void Func14();
    virtual void Func15(); virtual void Func16(); virtual void Func17(); virtual void Func18(); virtual void Func19();
    virtual void Func20(); virtual void Func21(); virtual void Func22(); virtual void Func23(); virtual void Func24();
    virtual void Func25(); virtual void Func26(); virtual void Func27(); virtual void Func28(); virtual void Func29();
    virtual void Func30(); virtual void Func31(); virtual void Func32(); virtual void Func33(); virtual void Func34();
    virtual void Func35(); virtual void Func36(); virtual void Func37(); virtual void Func38(); virtual void Func39();
    virtual void Func40(); virtual void Func41(); virtual void Func42(); virtual void Func43(); virtual void Func44();
    virtual void Func45(); virtual void Func46(); virtual void Func47(); virtual void Func48(); virtual void Func49();
    virtual void Func50();
    virtual TESObjectREFR* AsReference();   // 0x198
};
class BGSKeyword : public TESForm {};

extern BGSKeyword* DAT_1458df790;
extern BGSKeyword* DAT_1458df6b0;

class BSExtraData
{
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;   // 08
    uint8_t ucType;       // 10
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    T* data() const { return (uiCapacity & 0x80000000) ? (T*)&Local : Heap; }
    T* begin() const { return uiSize == 0 ? 0 : data(); }
    T* end() const { return uiSize == 0 ? 0 : data() + uiSize; }
    uint32_t uiCapacity;  // 00
    union
    {
        T* Heap;
        T Local[N];
    };                    // 08
    uint32_t uiSize;      // 18
};

class ExtraLinkedRef : public BSExtraData
{
public:
    struct LinkedRef
    {
        BGSKeyword* pKeyword;
        union
        {
            TESObjectREFR* pRef;
            unsigned int uiFormID;
        };
    };

    static bool IsTransientLinkedRefKeyword(const BGSKeyword* apKeyword)
    {
        const BGSKeyword* pKeyword1 = DAT_1458df790;
        const BGSKeyword* pKeyword2 = DAT_1458df6b0;
        return (pKeyword1 && apKeyword == pKeyword1) || (pKeyword2 && apKeyword == pKeyword2);
    }
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKey, bool abWarn) const;

protected:
    TESObjectREFR* GetReferenceFromData(const LinkedRef& arData, bool abWarn) const
    {
        TESObjectREFR* pRef = 0;
        if (!bTransientRefs && !IsTransientLinkedRefKeyword(arData.pKeyword))
            pRef = arData.pRef;
        else if (arData.uiFormID)
        {
            TESForm* pForm = TESForm::GetFormByNumericID(arData.uiFormID);
            if (pForm)
                pRef = pForm->AsReference();
        }
        return pRef;
    }

public:
    BSTSmallArray<LinkedRef, 1> LinkedRefsA;   // 18
    bool bTransientRefs;                        // 38
};

// src: PC_PDB_2019 0x1400b9f20
TESObjectREFR* ExtraLinkedRef::GetLinkedRef(BGSKeyword* apKey, bool abWarn) const
{
    TESObjectREFR* pResult = 0;
    for (const LinkedRef* pIt = LinkedRefsA.begin(), *pEnd = LinkedRefsA.end(); pIt != pEnd; ++pIt)
    {
        if (pIt->pKeyword == apKey)
        {
            pResult = GetReferenceFromData(*pIt, abWarn);
            break;
        }
    }
    return pResult;
}
}   // namespace f4m_1400b9f20

// @f4 0x1400b9ff0
namespace f4m_1400b9ff0 {
class BGSKeyword;
class TESObjectREFR;

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint64_t unk010;
};

template <class T, uint32_t InlineCount>
class BSTSmallArrayHeapAllocator {
public:
    const T* QBuffer() const
    {
        if (capacity & 0x80000000u)
            return reinterpret_cast<const T*>(inlineBuffer);
        return data;
    }

    uint32_t capacity;
    uint32_t pad04;
    union {
        T* data;
        uint8_t inlineBuffer[sizeof(T) * InlineCount];
    };
};

template <class T, uint32_t InlineCount>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, InlineCount>, public BSTArrayBase {
public:
    uint32_t QSize() const { return this->size; }

    const T* begin() const
    {
        if (!QSize())
            return 0;
        return this->QBuffer();
    }

    const T* end() const
    {
        if (!QSize())
            return 0;
        return this->QBuffer() + QSize();
    }
};

class ExtraLinkedRef : public BSExtraData {
public:
    struct LinkedRef {
        BGSKeyword* pKeyword;
        TESObjectREFR* pLinkedRef;
    };

    BSTSmallArray<LinkedRef, 1> LinkedRefsA;
    bool bTransientRefs;

    bool HasLinkedRef(BGSKeyword* apKey) const;
};

// src: PC_PDB_2019 0x1400b9ff0
bool ExtraLinkedRef::HasLinkedRef(BGSKeyword* apKey) const
{
    bool found = false;
    for (const LinkedRef* it = LinkedRefsA.begin(), *end = LinkedRefsA.end(); it != end; ++it) {
        if (it->pKeyword == apKey) {
            found = it->pLinkedRef != 0;
            break;
        }
    }
    return found;
}
}   // namespace f4m_1400b9ff0
