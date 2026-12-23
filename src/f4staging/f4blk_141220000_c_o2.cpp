// src/f4staging/f4blk_141220000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14122c000
namespace f4m_14122c000 {
extern uint32_t DAT_145ada964, DAT_145ada960;
extern const char DAT_142d7ab98[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t FUN_14122c000() {
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        return DAT_145ada960 = FUN_14108a550(DAT_142d7ab98);
    }
    return DAT_145ada960;
}
}   // namespace f4m_14122c000

// @f4 0x14122c040
namespace f4m_14122c040 {
extern uint32_t DAT_145ada984, DAT_145ada980;
extern const char DAT_142d7ac00[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t FUN_14122c040() {
    if (!(DAT_145ada984 & 1)) {
        DAT_145ada984 |= 1;
        return DAT_145ada980 = FUN_14108a550(DAT_142d7ac00);
    }
    return DAT_145ada980;
}
}   // namespace f4m_14122c040

// @f4 0x14122c080
namespace f4m_14122c080 {
extern uint32_t DAT_145ada97c, DAT_145ada978;
extern const char DAT_142d7abe8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t FUN_14122c080() {
    if (!(DAT_145ada97c & 1)) {
        DAT_145ada97c |= 1;
        return DAT_145ada978 = FUN_14108a550(DAT_142d7abe8);
    }
    return DAT_145ada978;
}
}   // namespace f4m_14122c080

// @f4 0x14122c0c0
namespace f4m_14122c0c0 {
extern uint32_t DAT_145ada974, DAT_145ada970;
extern const char DAT_142d7abc8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t FUN_14122c0c0() {
    if (!(DAT_145ada974 & 1)) {
        DAT_145ada974 |= 1;
        return DAT_145ada970 = FUN_14108a550(DAT_142d7abc8);
    }
    return DAT_145ada970;
}
}   // namespace f4m_14122c0c0

// @f4 0x14122c100
namespace f4m_14122c100 {
extern uint32_t DAT_145ada94c, DAT_145ada948;
extern const char DAT_142d7ab30[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t FUN_14122c100() {
    if (!(DAT_145ada94c & 1)) {
        DAT_145ada94c |= 1;
        return DAT_145ada948 = FUN_14108a550(DAT_142d7ab30);
    }
    return DAT_145ada948;
}
}   // namespace f4m_14122c100

// @f4 0x14122c140
namespace f4m_14122c140 {
extern uint32_t DAT_145ada94c, DAT_145ada948;
extern const char DAT_142d7ab30[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t FUN_14122c140() {
    if (!(DAT_145ada94c & 1)) {
        DAT_145ada94c |= 1;
        return DAT_145ada948 = FUN_14108a550(DAT_142d7ab30);
    }
    return DAT_145ada948;
}
}   // namespace f4m_14122c140

// @f4 0x14122c180
namespace f4m_14122c180 {
extern uint32_t DAT_145ada96c, DAT_145ada968;
extern const char DAT_142d7abb0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestOrbit; caches the registered type ID.
uint32_t FUN_14122c180() {
    if (!(DAT_145ada96c & 1)) {
        DAT_145ada96c |= 1;
        return DAT_145ada968 = FUN_14108a550(DAT_142d7abb0);
    }
    return DAT_145ada968;
}
}   // namespace f4m_14122c180

// @f4 0x14122c1c0
namespace f4m_14122c1c0 {
extern uint32_t DAT_145ada044, DAT_145ada040;
extern const char DAT_142d74df0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestRotatePath; caches the registered type ID.
uint32_t FUN_14122c1c0() {
    if (!(DAT_145ada044 & 1)) {
        DAT_145ada044 |= 1;
        return DAT_145ada040 = FUN_14108a550(DAT_142d74df0);
    }
    return DAT_145ada040;
}
}   // namespace f4m_14122c1c0

// @f4 0x14122c200
namespace f4m_14122c200 {
extern uint32_t DAT_145ada944, DAT_145ada940;
extern const char DAT_142d7ab10[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t FUN_14122c200() {
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        return DAT_145ada940 = FUN_14108a550(DAT_142d7ab10);
    }
    return DAT_145ada940;
}
}   // namespace f4m_14122c200

// @f4 0x14122c240
namespace f4m_14122c240 {
extern uint32_t DAT_145ada944, DAT_145ada940;
extern const char DAT_142d7ab10[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t FUN_14122c240() {
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        return DAT_145ada940 = FUN_14108a550(DAT_142d7ab10);
    }
    return DAT_145ada940;
}
}   // namespace f4m_14122c240

// @f4 0x14122c280
namespace f4m_14122c280 {
extern uint32_t DAT_145ada944, DAT_145ada940;
extern const char DAT_142d7ab10[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t FUN_14122c280() {
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        return DAT_145ada940 = FUN_14108a550(DAT_142d7ab10);
    }
    return DAT_145ada940;
}
}   // namespace f4m_14122c280

// @f4 0x14122c2c0
namespace f4m_14122c2c0 {
extern uint32_t DAT_145ada95c, DAT_145ada958;
extern const char DAT_142d7ab78[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t FUN_14122c2c0() {
    if (!(DAT_145ada95c & 1)) {
        DAT_145ada95c |= 1;
        return DAT_145ada958 = FUN_14108a550(DAT_142d7ab78);
    }
    return DAT_145ada958;
}
}   // namespace f4m_14122c2c0

// @f4 0x14122c300
namespace f4m_14122c300 {
extern uint32_t DAT_145ada954, DAT_145ada950;
extern const char DAT_142d7ab50[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t FUN_14122c300() {
    if (!(DAT_145ada954 & 1)) {
        DAT_145ada954 |= 1;
        return DAT_145ada950 = FUN_14108a550(DAT_142d7ab50);
    }
    return DAT_145ada950;
}
}   // namespace f4m_14122c300

// @f4 0x14122c340
namespace f4m_14122c340 {
extern uint32_t DAT_145ada954, DAT_145ada950;
extern const char DAT_142d7ab50[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t FUN_14122c340() {
    if (!(DAT_145ada954 & 1)) {
        DAT_145ada954 |= 1;
        return DAT_145ada950 = FUN_14108a550(DAT_142d7ab50);
    }
    return DAT_145ada950;
}
}   // namespace f4m_14122c340

// @f4 0x14122c380
namespace f4m_14122c380 {
// The function-local static type id of "CombatPathingSearchPolicyStandard" and its guard bits.
extern uint32_t DAT_145a5ce58;
extern uint32_t DAT_145a5ce5c;
// Hash a string into `hash` (BSCRC32 of a C string).
void FUN_141b10470(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

// Stand-in for CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<...Standard>>.
struct NavmeshSearch14122c380 {
    char pad000[0x238];
    char standardPolicy[8];  // 238

    void* FUN_14122c380(uint32_t typeId);
};

// src: RTTI - CombatNavmeshSearchT<...>, virtual function slot 9: the CombatPathingSearchPolicyStandard part when
// asked for its type id, else null.
void* NavmeshSearch14122c380::FUN_14122c380(uint32_t typeId)
{
    if ((DAT_145a5ce5c & 1) == 0)
    {
        DAT_145a5ce5c |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = hash;
    }
    if (DAT_145a5ce58 == typeId && this != NULL)
    {
        return standardPolicy;
    }
    return NULL;
}
}   // namespace f4m_14122c380

// @f4 0x14122c400
namespace f4m_14122c400 {
// The function-local static type id of "CombatPathingSearchPolicyStandard" and its guard bits.
extern uint32_t DAT_145a5ce58;
extern uint32_t DAT_145a5ce5c;
// Hash a string into `hash` (BSCRC32 of a C string).
void FUN_141b10470(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

// Stand-in for CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<...Standard>>.
struct NavmeshSearch14122c400 {
    char pad000[0x238];
    char standardPolicy[8];  // 238

    void* FUN_14122c400(uint32_t typeId);
};

// src: RTTI - CombatNavmeshSearchT<...>, virtual function slot 9: the CombatPathingSearchPolicyStandard part when
// asked for its type id, else null.
void* NavmeshSearch14122c400::FUN_14122c400(uint32_t typeId)
{
    if ((DAT_145a5ce5c & 1) == 0)
    {
        DAT_145a5ce5c |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = hash;
    }
    if (DAT_145a5ce58 == typeId && this != NULL)
    {
        return standardPolicy;
    }
    return NULL;
}
}   // namespace f4m_14122c400

// @f4 0x14122c480
namespace f4m_14122c480 {
void FUN_141224e10();

void FUN_14122c480(void)
{
    FUN_141224e10();
    return;
}
}   // namespace f4m_14122c480

// @f4 0x14122c490
namespace f4m_14122c490 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_14122c490(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14122c490(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 20);
}
}   // namespace f4m_14122c490

// @f4 0x14122c4d0
namespace f4m_14122c4d0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_14122c4d0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14122c4d0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_14122c4d0

// @f4 0x14122c510
namespace f4m_14122c510 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_14122c510(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14122c510(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 32);
}
}   // namespace f4m_14122c510

// @f4 0x14122c550
namespace f4m_14122c550 {
struct Element_14122c550
{
    Element_14122c550(const Element_14122c550& other) : a(other.a), b(other.b), c(other.c), d(other.d), e(other.e) {}

    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
    uint32_t e;
};

struct Array_14122c550 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_14122c550(Array_14122c550* array, uint32_t index, const Element_14122c550* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t capacity = array->capacity;
    bool inserted = FUN_141b10e10(&array->base, functor, array->data, capacity, index, sizeof(Element_14122c550));
    if (inserted)
        new (&((Element_14122c550*)array->data)[index]) Element_14122c550(*value);
    return inserted;
}
}   // namespace f4m_14122c550

// @f4 0x14122c5f0
namespace f4m_14122c5f0 {
struct ScratchHeap;
struct Entry
{
    uint32_t id;
    uint32_t flags;
    uint32_t first;
    uint32_t count;

    Entry(const Entry& source)
        : id(source.id), flags(source.flags), first(source.first), count(source.count)
    {
    }
};

class BSScrapArrayAllocator
{
public:
    ScratchHeap* heap;
    Entry* entries;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

struct ScrapArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

bool FUN_141b10e10(BSTArrayBase* count, ScrapAllocatorFunctor* allocator, Entry* entries,
                   uint32_t capacity, uint32_t position, uint32_t elementSize);

bool FUN_14122c5f0(ScrapArray* array, uint32_t position, const Entry& entry)
{
    ScrapAllocatorFunctor allocator(array);
    const bool inserted = FUN_141b10e10(&array->count, &allocator, array->entries, array->capacity, position, sizeof(Entry));
    if (inserted)
        new (array->entries + position) Entry(entry);
    return inserted;
}
}   // namespace f4m_14122c5f0

// @f4 0x14122c680
namespace f4m_14122c680 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14122c680(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_14122c680(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 20);
}
}   // namespace f4m_14122c680

// @f4 0x14122c6c0
namespace f4m_14122c6c0 {
uint32_t FUN_141b10e10(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_14122c6c0(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = FUN_141b10e10((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace f4m_14122c6c0

// @f4 0x14122c700
namespace f4m_14122c700 {
extern "C" int FUN_1411fbad0(void* self, void* param);
extern "C" void FUN_1411e6ac0(void* self, void* param);
extern "C" void FUN_14086baf0(void* self);

struct Object_1411b4080 {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool FUN_14122c700(Object_1411b4080* self, void* param)
{
    int result = FUN_1411fbad0(self->field1d0, (uint8_t*)param + 8);
    if (result == 5) {
        FUN_1411e6ac0(self, param);
        FUN_14086baf0(self);
    } else if (result == 2) {
        self->field1c0 = param;
    }
    return result == 1;
}
}   // namespace f4m_14122c700

// @f4 0x14122c770
namespace f4m_14122c770 {
extern "C" int FUN_1411fbad0(void* self, void* param);
extern "C" void FUN_1411e6ac0(void* self, void* param);
extern "C" void FUN_14086baf0(void* self);

struct Object_1411b4080 {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool FUN_14122c770(Object_1411b4080* self, void* param)
{
    int result = FUN_1411fbad0(self->field1d0, (uint8_t*)param + 8);
    if (result == 5) {
        FUN_1411e6ac0(self, param);
        FUN_14086baf0(self);
    } else if (result == 2) {
        self->field1c0 = param;
    }
    return result == 1;
}
}   // namespace f4m_14122c770

// @f4 0x14122c920
namespace f4m_14122c920 {
void FUN_1411ecfc0(char*, void*);
void FUN_1411fbd40(char*, void*);
void FUN_14122c7e0(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_14122c920(char* p0, void* p1)
{
    FUN_14122c7e0(p0);
    FUN_1411fbd40((p0 + 0x8), p1);
    FUN_1411ecfc0((p0 + 0x70), p1);
}
}   // namespace f4m_14122c920

// @f4 0x14122c960
namespace f4m_14122c960 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void FUN_14249c4f0();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        FUN_14249c4f0();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: symbol map (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x68];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationFollowActor)
class CombatPathDestinationFollowActor
{
public:
    virtual ~CombatPathDestinationFollowActor();

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad08[0x40];
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14122c960
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.FUN_140f3fa20(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.FUN_140f3fa40();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>;
}   // namespace f4m_14122c960

// @f4 0x14122cae0
namespace f4m_14122cae0 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_14122cae0(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t sub1;
};

extern "C" {
void FUN_140878840(CombatPathT* self, void* arg);
void FUN_1411e1d30(void* sub, void* arg);
void FUN_1411de390(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_14122cae0(void* arg) {
    FUN_140878840(this, arg);
    FUN_1411e1d30(&sub1, arg);
    FUN_1411de390(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_14122cae0

// @f4 0x14122cc50
namespace f4m_14122cc50 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_14122cc50(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void FUN_140878840(CombatPathT* self, void* arg);
void FUN_1411e1d30(void* sub, void* arg);
void FUN_1411dd5b0(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_14122cc50(void* arg) {
    FUN_140878840(this, arg);
    FUN_1411e1d30(&sub1_00, arg);
    FUN_1411dd5b0(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_14122cc50

// @f4 0x14122cdc0
namespace f4m_14122cdc0 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_14122cdc0(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t sub1;
};

extern "C" {
void FUN_140878840(CombatPathT* self, void* arg);
void FUN_1411e1d30(void* sub, void* arg);
void FUN_1411ddbc0(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_14122cdc0(void* arg) {
    FUN_140878840(this, arg);
    FUN_1411e1d30(&sub1, arg);
    FUN_1411ddbc0(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_14122cdc0

// @f4 0x14122cf30
namespace f4m_14122cf30 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_14122cf30(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1;
};

extern "C" {
void FUN_140878840(CombatPathT* self, void* arg);
void FUN_1411dd440(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_14122cf30(void* arg) {
    FUN_140878840(this, arg);
    FUN_1411dd440(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_14122cf30
