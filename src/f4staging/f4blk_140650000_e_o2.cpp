// src/f4staging/f4blk_140650000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x14065e090
namespace f4m_14065e090 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14065e090(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14065e090

// @f4 0x14065e110
namespace f4m_14065e110 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14065e110(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14065e110

// @f4 0x14065e1a0
namespace f4m_14065e1a0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14065e1a0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14065e1a0

// @f4 0x14065e1c0
namespace f4m_14065e1c0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14065e1c0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14065e1c0

// @f4 0x14065e230
namespace f4m_14065e230 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_14065e230(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14065e230

// @f4 0x14065e280
namespace f4m_14065e280 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14065e280(ManagedObject* const& object)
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
}   // namespace f4m_14065e280

// @f4 0x14065e5e0
namespace f4m_14065e5e0 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_14065e3b0(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_14065e5e0(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_14065e3b0(sorter, data, low, high);
            if (pivot != 0)
                FUN_14065e5e0(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_14065e5e0

// @f4 0x14065e740
namespace f4m_14065e740 {
enum ENUM_FORM_ID {
    kFormID_None = 0
};

class TESForm {
public:
    uint64_t pad00[45];
    uint32_t pad168;
    uint32_t uFlags;
    uint32_t eAVType;
};

class ActorValueInfo : public TESForm {
public:
    bool IsRestricted() const {
        return ((uFlags >> 1) & 1) != 0;
    }
};

class Actor {
public:
    float GetActorValuePercentage(const ActorValueInfo& arInfo) const;
};

struct StimpakFunctor {
    Actor* pActor;
    float* pfLowestPct;
    ActorValueInfo** ppResult;

    void operator()(ActorValueInfo* apInfo) const {
        float fPct = pActor->GetActorValuePercentage(*apInfo);
        if (fPct >= *pfLowestPct) {
            return;
        }
        *pfLowestPct = fPct;
        *ppResult = apInfo;
    }
};

struct ForEachActorValueLambda {
    const int32_t* peAVType;
    const StimpakFunctor* pFunctor;

    void operator()(TESForm* apForm) const {
        ActorValueInfo* pInfo = static_cast<ActorValueInfo*>(apForm);
        if (pInfo) {
            int32_t eType = *peAVType;
            if (eType == 10 || static_cast<int32_t>(pInfo->eAVType) == eType) {
                if (!pInfo->IsRestricted()) {
                    (*pFunctor)(pInfo);
                }
            }
        }
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* pCur;
        iterator(T* apCur = nullptr) : pCur(apCur) {}
        T& operator*() const { return *pCur; }
        iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };
    iterator begin() {
        T* pResult = nullptr;
        if (size) {
            pResult = static_cast<T*>(data);
        }
        return iterator(pResult);
    }
    iterator end() {
        T* pResult = nullptr;
        if (size) {
            pResult = static_cast<T*>(data) + size;
        }
        return iterator(pResult);
    }
};

class TESDataHandler {
public:
    uint64_t eventSourceData[11];
    uint64_t singletonPad;
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];

    // src: PC_PDB_2019 0x14065e740
    void FUN_14065e740(ENUM_FORM_ID aeType, const ForEachActorValueLambda& arFunc);
};

void TESDataHandler::FUN_14065e740(ENUM_FORM_ID aeType, const ForEachActorValueLambda& arFunc) {
    for (TESForm* pForm : pFormArrayA[aeType]) {
        arFunc(pForm);
    }
}
}   // namespace f4m_14065e740

// @f4 0x14065e800
namespace f4m_14065e800 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_14065e3b0(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_14065e5e0(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_14065e800(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_14065e3b0(list, context, 0, last);
            if (pivot != 0)
                FUN_14065e5e0(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_14065e5e0(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_14065e800

// @f4 0x14065e880
namespace f4m_14065e880 {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x18.  src: reasoned name
struct SortedArray {
    char unknown000[0x18];
    uint32_t size;

    void FUN_14065e880();
};

uint32_t FUN_14065e3b0(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void FUN_14065e5e0(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = FUN_14065e3b0(array, compare, 0, high);
            if (0 < pivot)
                FUN_14065e5e0(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                FUN_14065e5e0(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::FUN_14065e880()
{
    SortAll(this, &Less());
}
}   // namespace f4m_14065e880

// @f4 0x14065e900
namespace f4m_14065e900 {
void FUN_14065e920(void* apThis);

void* FUN_14065e900(void* apThis)
{
	FUN_14065e920(apThis);
	return apThis;
}
}   // namespace f4m_14065e900

// @f4 0x14065e920
namespace f4m_14065e920 {
class BSScrapArrayAllocator {
};

extern void FUN_141b10d00(BSTArrayBase*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);

class Owner_14065e920 : public BSScrapArrayAllocator {
public:
    uint64_t f00;
    uint64_t f08;
    uint32_t f10;
    uint32_t unk14;
    BSTArrayBase base;

    Owner_14065e920* FUN_14065e920(uint32_t a2, uint32_t a3);
};

Owner_14065e920* Owner_14065e920::FUN_14065e920(uint32_t a2, uint32_t a3)
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&base);
    uint32_t cap = a2 > a3 ? a2 : a3;
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool ok = FUN_141b10d50(&base, functor, cap, 0x18);
    if (ok && a3 != 0) { base.size = a3; }
    return this;
}
}   // namespace f4m_14065e920

// @f4 0x14065e9d0
namespace f4m_14065e9d0 {
struct FollowerDist;  // FollowerDist
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<FollowerDist, BSScrapArrayAllocator>
struct FollowerDistArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_14065e9d0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void FollowerDistArrayScrap::FUN_14065e9d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_14065e9d0

// @f4 0x14065ea00
namespace f4m_14065ea00 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14065ea00();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14065ea00()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14065ea00

// @f4 0x14065ead0
namespace f4m_14065ead0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14065ead0(bool enable);
};

void NiCamera::FUN_14065ead0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14065ead0

// @f4 0x14065eb30
namespace f4m_14065eb30 {
class ScrapArray_14065eb30 : public BSScrapArrayAllocator
{
public:
    void FUN_14065eb30(uint32_t count);

    BSTArrayBase base;      // 0x18
};

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Reserves room for count 24-byte items.
void ScrapArray_14065eb30::FUN_14065eb30(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(&base, functor, count, 0x18);
}
}   // namespace f4m_14065eb30

// @f4 0x14065eb70
namespace f4m_14065eb70 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable, addressed directly
// (the checker compares resolved addresses).
extern char DAT_142c49db8;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Base14065eb70 {
    uint32_t size;          // +0x00
};

class Cls14065eb70 {
public:
    void* unk00;            // +0x00
    void* unk08;            // +0x08
    void* unk10;            // +0x10
    Base14065eb70 f18;      // +0x18

    void FUN_14065eb70(uint32_t a2, uint32_t a3);
};

struct FunctorF_14065eb70 {
    void* vtbl;
    void* owner;
};

extern bool FUN_141b10d50(Base14065eb70*, FunctorF_14065eb70*, uint32_t, uint32_t);

void Cls14065eb70::FUN_14065eb70(uint32_t a2, uint32_t a3)
{
    FunctorF_14065eb70 functor;
    functor.owner = this;
    f18.size = 0;
    functor.vtbl = &DAT_142c49db8;
    uint32_t m = a2 > a3 ? a2 : a3;
    bool ok = FUN_141b10d50(&f18, &functor, m, 0x18);
    if (ok && a3 != 0) {
        f18.size = a3;
    }
}
}   // namespace f4m_14065eb70

// @f4 0x14065ebd0
namespace f4m_14065ebd0 {
struct LookupResult
{
    uint64_t unk00[3];
    void*    value; // 0x18
};

struct LookupSource;
LookupResult* FUN_14006b1f0(LookupSource* source);

// Returns the value field of the source's lookup result.
void* FUN_14065ebd0(LookupSource* source)
{
    return FUN_14006b1f0(source)->value;
}
}   // namespace f4m_14065ebd0

// @f4 0x14065ec00
namespace f4m_14065ec00 {
// FUN_14065ec00: the pointer at +0xC0 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_14065ec00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    void*    value;  // C0
};

Inner_14065ec00* FUN_14006b1f0();

void* FUN_14065ec00()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_14065ec00

// @f4 0x14065ec20
namespace f4m_14065ec20 {
// FUN_14065ec20: the pointer at +0x1E0 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_14065ec20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    void*    value;  // 1E0
};

Inner_14065ec20* FUN_14006b1f0();

void* FUN_14065ec20()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_14065ec20

// @f4 0x14065ec40
namespace f4m_14065ec40 {
// FUN_14065ec40: the pointer at +0x1D0 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_14065ec40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    void*    value;  // 1D0
};

Inner_14065ec40* FUN_14006b1f0();

void* FUN_14065ec40()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_14065ec40

// @f4 0x14065ec60
namespace f4m_14065ec60 {
// FUN_14065ec60: the pointer at +0x248 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_14065ec60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    void*    value;  // 248
};

Inner_14065ec60* FUN_14006b1f0();

void* FUN_14065ec60()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_14065ec60

// @f4 0x14065ec80
namespace f4m_14065ec80 {
struct FollowerDist;  // FollowerDist
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<FollowerDist, BSScrapArrayAllocator>
struct FollowerDistArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool FollowerDistArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 24  /* sizeof(FollowerDist) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 24  /* sizeof(FollowerDist) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14065ec80

// @f4 0x14065ed10
namespace f4m_14065ed10 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    uint8_t unknown000[8];
    Entry* entries;
};

void FUN_141b11260(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void FUN_14065ed10(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    FUN_141b11260(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace f4m_14065ed10

// @f4 0x14065ed50
namespace f4m_14065ed50 {
void FUN_141b11260(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void FUN_14065ed50(void* apA, void* apB)
{
	char acBuffer[24];
	FUN_141b11260(apA, apB, acBuffer, 24);
}
}   // namespace f4m_14065ed50

// @f4 0x14065ed90
namespace f4m_14065ed90 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_14065ed90(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14065ed90

// @f4 0x14065edf0
namespace f4m_14065edf0 {
// FUN_14065edf0: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14065edf0;

class Checker_14065edf0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14065edf0* a_item);  // 20
};

struct Callback_14065edf0 {
    bool*              result;   // 00
    Checker_14065edf0* checker;  // 08

    uint32_t FUN_14065edf0(void* a_key, Item_14065edf0* a_item);
};

uint32_t Callback_14065edf0::FUN_14065edf0(void* a_key, Item_14065edf0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14065edf0

// @f4 0x14065ef90
namespace f4m_14065ef90 {
struct Object_14065ef90;

struct Object_14065ef90
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual unsigned char unk50();
};

extern float DAT_143728478;
extern float DAT_143728490;
extern float DAT_1437284a8;
extern float DAT_1437284c0;

float FUN_14065ef90(Object_14065ef90* apArg1, float apArg2)
{
    if (apArg1 != 0)
    {
        if (apArg1->unk50() != 0)
        {
            return ((DAT_1437284c0 - DAT_1437284a8) * (apArg2 * 0.01f)) + DAT_1437284a8;
        }
    }
    return ((DAT_143728490 - DAT_143728478) * (apArg2 * 0.01f)) + DAT_143728478;
}
}   // namespace f4m_14065ef90
