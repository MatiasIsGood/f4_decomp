// src/f4staging/f4blk_140840000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <new>

// @f4 0x140845060
namespace f4m_140845060 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140845060(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140845060

// @f4 0x1408450e0
namespace f4m_1408450e0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408450e0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408450e0

// @f4 0x140845190
namespace f4m_140845190 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140845190(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140845190

// @f4 0x1408451b0
namespace f4m_1408451b0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1408451b0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1408451b0

// @f4 0x140845200
namespace f4m_140845200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140845200(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140845200

// @f4 0x140845250
namespace f4m_140845250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140845250(ManagedObject* const& object)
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
}   // namespace f4m_140845250

// @f4 0x140845310
namespace f4m_140845310 {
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
int FUN_140845310(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140845310

// @f4 0x140845350
namespace f4m_140845350 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_140845350(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_140845350

// @f4 0x140845390
namespace f4m_140845390 {
// Appends one equipped weapon to a BSTArray<EquippedWeapon, BSScrapArrayAllocator>.
extern void FUN_1400115b0(void* pArray, const void* pWeapon);

// Form type byte stored at the head of the captured form.  // src: reasoned
struct FormTypeRef {
    unsigned char cFormType; // 0x00
};

// Form of an equipped object.  // src: PDB 1.10.155
struct TESForm {
    void* vftable;           // 0x00
    void* unk08;             // 0x08
    void* unk10;             // 0x10
    unsigned short unk18;    // 0x18
    unsigned char cFormType; // 0x1a
};

// Equipped weapon handed to the filter.  // src: PDB 1.10.155
struct EquippedWeapon {
    TESForm* pObject;        // 0x00
};

// Weapon array held by the item's instance data.  // src: reasoned
struct WeaponArrayHolder {
    void* pWeapons;          // 0x00
};

// Instance-data slot that owns the weapon array holder.  // src: reasoned
struct InstanceDataSlot {
    WeaponArrayHolder* pHolder; // 0x00
};

// State the filter captures: the item's form type byte and its instance data.  // src: reasoned
struct WeaponFilterCapture {
    const FormTypeRef* pFormType;        // 0x00
    const InstanceDataSlot* pInstance;   // 0x08
};

// EquippedItem::FilterWeaponsByType::__l::operator()  // src: reasoned
int FUN_140845390(const WeaponFilterCapture* apCapture, const EquippedWeapon* apWeapon)
{
    if (apWeapon->pObject->cFormType == apCapture->pFormType->cFormType) {
        FUN_1400115b0(apCapture->pInstance->pHolder->pWeapons, apWeapon);
    }
    return 1;
}
}   // namespace f4m_140845390

// @f4 0x140845430
namespace f4m_140845430 {
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    const void* GetData() const {
        if (usesInlineStorage) {
            return storage.inlineData;
        }
        return storage.heapData;
    }

private:
    uint32_t capacity : 31;
    uint32_t usesInlineStorage : 1;

    union {
        void* heapData;
        uint8_t inlineData[InlineBytes];
    } storage;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }

    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};

class AimModelPlayerComponent {
public:
    class ActorTarget {
    public:
        uint64_t spActor;
        uint64_t hCollisionQuery;
        float fAimDeviation;
        bool bOcclusionChecked;
        bool bOccluded;
        uint16_t pad16;
    };
};

// src: PC_PDB_2019 0x140845430
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
                                         const Value& arValue,
                                         Functor& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted<
    AimModelPlayerComponent::ActorTarget,
    int(const AimModelPlayerComponent::ActorTarget&, const AimModelPlayerComponent::ActorTarget&),
    BSTSmallArrayHeapAllocator<96>,
    AimModelPlayerComponent::ActorTarget>(
    const BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96> >& arArray,
    const AimModelPlayerComponent::ActorTarget& arValue,
    int (&arFunctor)(const AimModelPlayerComponent::ActorTarget&, const AimModelPlayerComponent::ActorTarget&)) {
    uint32_t uiFound = 0xFFFFFFFFu;
    int32_t iLow = 0;
    uint32_t uiSize = arArray.QSize();
    if (uiSize == 0) {
        uiFound = 0;
    } else {
        int32_t iHigh = static_cast<int32_t>(uiSize) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            int32_t iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<uint32_t>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<uint32_t>(iLow);
        }
    }
    return uiFound;
}
}   // namespace f4m_140845430

// @f4 0x1408454e0
namespace f4m_1408454e0 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    const void* GetData() const {
        return (uiCapacity & 0x80000000u) ? static_cast<const void*>(&kData) : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};

class Actor;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface;
// Inner fields of the two handle types are guessed; only the ActorTarget offsets (24-byte element) are known.
template <class T> class BSPointerHandleSmartPointer {
public:
    uint32_t uiHandle;
};
class bhkCollisionQueryResultHandle {
public:
    uint64_t uiUnknown00; // meaning unknown
};

namespace AimModelPlayerComponent {
class ActorTarget {
public:
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spActor;
    bhkCollisionQueryResultHandle hCollisionQuery;
    float fAimDeviation;
    bool bOcclusionChecked;
    bool bOccluded;
};
}

// src: PC_PDB_2019 0x1408454e0
template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue,
                                         Functor& arFunctor, bool& arbFoundExact)
{
    unsigned int found = 0xffffffffu;
    arbFoundExact = false;
    if (!arArray.size) {
        found = 0;
    } else {
        int low = 0;
        int high = arArray.size - 1;
        while (low <= high && found == 0xffffffffu) {
            int mid = low + ((high - low) >> 1);
            int comparison = arFunctor(arValue, arArray[mid]);
            if (comparison > 0)
                low = mid + 1;
            else if (comparison < 0)
                high = mid - 1;
            else {
                found = mid;
                arbFoundExact = true;
            }
        }
        if (found == 0xffffffffu)
            found = low;
    }
    return found;
}

typedef AimModelPlayerComponent::ActorTarget ActorTarget;
typedef int ActorTargetCompare(const ActorTarget&, const ActorTarget&);

template unsigned int FindFirstGreaterEqualSorted<ActorTarget, ActorTargetCompare, BSTSmallArrayHeapAllocator<96>,
    ActorTarget>(const BSTArray<ActorTarget, BSTSmallArrayHeapAllocator<96> >&, const ActorTarget&,
    ActorTargetCompare&, bool&);
}   // namespace f4m_1408454e0

// @f4 0x140845590
namespace f4m_140845590 {
struct Object
{
    uint8_t unknown000[0x40];
    uint32_t* items;
    uint8_t unknown048[0x8];
    uint32_t count;
};

bool FUN_1408448d0(void* destination, uint32_t* element, uint32_t* items);

void FUN_140845590(Object* object, void* destination)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < object->count && keepGoing; ++index)
        keepGoing = FUN_1408448d0(destination, &object->items[index], object->items);
}
}   // namespace f4m_140845590

// @f4 0x1408455e0
namespace f4m_1408455e0 {
class SortedArray;
struct ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry& left, const ArrayEntry& right);

extern int32_t FUN_140845430(const SortedArray* entries, const ArrayEntry& entry, EntryCompare compare);
extern void FUN_140845c50(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t FUN_1408455e0(SortedArray* entries, const ArrayEntry& entry, EntryCompare compare)
{
    const int32_t index = FUN_140845430(entries, entry, compare);
    if (index != -1)
        FUN_140845c50(entries, index, entry);
    return index;
}
}   // namespace f4m_1408455e0

// @f4 0x140845620
namespace f4m_140845620 {
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142d08be0;

struct FUN_140845620_Struct {
    uint32_t unk00;
    uint32_t pad04;
    uint64_t unk08[12];
    BSTArrayBase array;
};

extern "C" FUN_140845620_Struct* FUN_140845620(FUN_140845620_Struct* self, uint32_t count)
{
    self->unk00 = 0x80000000U;
    FUN_141b10d00(&self->array);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142d08be0;
    functor.allocator = self;
    FUN_141b10d50(&self->array, &functor, count, 0x18);
    return self;
}
}   // namespace f4m_140845620

// @f4 0x1408456a0
namespace f4m_1408456a0 {
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142d08be0;

struct FUN_140845620_Struct {
    uint32_t unk00;
    uint32_t pad04;
    uint64_t unk08[12];
    BSTArrayBase array;
};

extern "C" FUN_140845620_Struct* FUN_1408456a0(FUN_140845620_Struct* self, uint32_t count)
{
    self->unk00 = 0x80000000U;
    FUN_141b10d00(&self->array);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142d08be0;
    functor.allocator = self;
    FUN_141b10d50(&self->array, &functor, count, 0x18);
    return self;
}
}   // namespace f4m_1408456a0

// @f4 0x1408457a0
namespace f4m_1408457a0 {
struct ObjectReferenceCount {
    virtual void Destroy();
    virtual void DeleteThis();

    long referenceCount;

    void Release()
    {
        if (((_InterlockedExchangeAdd(&referenceCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct WorldObject {
    unsigned char objectState[0x20];
    ObjectReferenceCount handle;
};

struct TrackedEntry {
    WorldObject* object;
    void* context;
    uint64_t trackingState;

    void Release()
    {
        WorldObject* retained = object;
        if (retained)
            retained->handle.Release();
    }
};

struct InlineStorage {
    uint32_t capacityFlags;
    union {
        TrackedEntry* allocated;
        TrackedEntry embedded[4];
    };

    TrackedEntry* Data()
    {
        return (capacityFlags >> 31) ? embedded : allocated;
    }
};

void FUN_141b11be0(InlineStorage* storage);
void FUN_141b10fc0(uint32_t* size);

struct TrackedArray {
    InlineStorage storage;
    uint32_t count;

    void FUN_1408457a0();
};

void TrackedArray::FUN_1408457a0()
{
    if (storage.Data())
    {
        const uint32_t size = count;
        TrackedEntry* entry = storage.Data();
        if (size)
        {
            size_t remaining = size;
            do
            {
                entry->Release();
                ++entry;
            } while (--remaining);
        }
        FUN_141b11be0(&storage);
        count = 0;
    }
    return FUN_141b10fc0(&count);
}
}   // namespace f4m_1408457a0

// @f4 0x1408458a0
namespace f4m_1408458a0 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HandleTargetReference {
    uint8_t unk00[0x20];
    HandleRefObject handleRef;  // 20
};

// src: reasoned name. An object with a member at +0x10 and a reference at +0xe0.
struct ReferenceKeeperE0 {
    char unk00[0x10];
    char member[8];                    // 10
    char unk18[0xc8];
    HandleTargetReference* reference;  // E0
};

void FUN_1408457a0(void* member);           // the member's destructor
void FUN_1408421f0(ReferenceKeeperE0* object);  // the base part's destructor

// src: reasoned name (a destructor, written out). Drops the reference, destroys the member, then the base part.
void FUN_1408458a0(ReferenceKeeperE0* object)
{
    if (object->reference) {
        HandleRefObject* ref = &object->reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
    FUN_1408457a0(object->member);
    FUN_1408421f0(object);
}
}   // namespace f4m_1408458a0

// @f4 0x140845940
namespace f4m_140845940 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140845940(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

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
}   // namespace f4m_140845940

// @f4 0x140845990
namespace f4m_140845990 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_140108ae0)(void*);

struct RefCounted_140108ae0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_140108ae0_Struct {
    RefCounted_140108ae0* ptr;
};

extern "C" FUN_140108ae0_Struct* FUN_140845990(FUN_140108ae0_Struct* self, int flags)
{
    RefCounted_140108ae0* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted_140108ae0* base = reinterpret_cast<RefCounted_140108ae0*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR_140108ae0 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_140108ae0>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140845990

// @f4 0x140845a10
namespace f4m_140845a10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xcf];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1408421f0(void*);
void* FUN_1408457a0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140845a10(Object* apArg1, int apArg2)
{
    if (apArg1->me0 != 0)
    {
        Object3* sub = (Object3*)&apArg1->me0->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    FUN_1408457a0(&apArg1->m10);
    FUN_1408421f0(apArg1);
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
}   // namespace f4m_140845a10

// @f4 0x140845aa0
namespace f4m_140845aa0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_140845aa0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 96); }
}   // namespace f4m_140845aa0

// @f4 0x140845ab0
namespace f4m_140845ab0 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_140845ab0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0x60);
}
}   // namespace f4m_140845ab0

// @f4 0x140845ac0
namespace f4m_140845ac0 {
extern "C" void FUN_141b11be0(void* self);

struct RefCounted_140845ac0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_140845ac0 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x58];
    uint32_t count;
};

extern "C" void FUN_140845ac0(Cls_140845ac0* self, uint8_t flag)
{
    uint32_t eax = self->flags >> 0x1f;
    void** rbx = &self->data;
    void* rcx;
    if (eax != 0) {
        rcx = rbx;
    } else {
        rcx = *rbx;
    }
    if (rcx == nullptr) {
        return;
    }
    uint32_t ecx = self->count;
    if (eax == 0) {
        rbx = static_cast<void**>(*rbx);
    }
    if (ecx != 0) {
        uint64_t rdi = ecx;
        do {
            void* p = *rbx;
            if (p != nullptr) {
                RefCounted_140845ac0* rc = reinterpret_cast<RefCounted_140845ac0*>(reinterpret_cast<uint8_t*>(p) + 0x20);
                long old = _InterlockedExchangeAdd(&rc->refCount, -1);
                long val = old - 1;
                if ((val & 0x3ff) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(rc);
                    reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
                }
            }
            rbx += 3;
            --rdi;
        } while (rdi != 0);
    }
    if (flag != 0) {
        FUN_141b11be0(self);
    }
    self->count = 0;
}
}   // namespace f4m_140845ac0

// @f4 0x140845b60
namespace f4m_140845b60 {
class ForwardTarget;

void* FUN_141b11be0(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* FUN_140845b60(ForwardOwner8* owner)
{
    return FUN_141b11be0(owner->target);
}
}   // namespace f4m_140845b60

// @f4 0x140845b70
namespace f4m_140845b70 {
void FUN_141b11be0();

void FUN_140845b70(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_140845b70

// @f4 0x140845b80
namespace f4m_140845b80 {
template <class T> class NiPointer {
    T* ptr;
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
};

class AimModelPlayerComponent {
public:
    class ActorTarget {
        NiPointer<Actor> target;
        unsigned char targetState[16];
    };
};

template <unsigned int N> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>
    : public BSTSmallArrayHeapAllocator<96>, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x140845b80
void BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef AimModelPlayerComponent::ActorTarget Item;
    void* data = (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        item[i].~Item();
}
}   // namespace f4m_140845b80

// @f4 0x140845c10
namespace f4m_140845c10 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x60 bytes inline, seen as its allocator and base parts.
struct SmallArrayParts60 {
    BSTSmallArrayHeapAllocator<0x60> allocator;  // 00
    BSTArrayBase base;                            // after the inline space
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTSmallArray<T>::reserve, one instance of the template). Makes room for count items of 0x18
// bytes through the small-array allocator's functor.
void FUN_140845c10(SmallArrayParts60* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60>>(&array->allocator), count, 0x18);
}
}   // namespace f4m_140845c10

// @f4 0x140845c50
namespace f4m_140845c50 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct Shared_140845c50
{
    char pad00[0x28];
    volatile long refCount;     // 0x28
};

struct Element_140845c50
{
    Element_140845c50(const Element_140845c50& other)
    {
        shared = other.shared;
        Shared_140845c50* p = other.shared;
        if (p)
            _InterlockedIncrement(&p->refCount);
        shared = p;
        second = other.second;
        third = other.third;
        flagA = other.flagA;
        flagB = other.flagB;
    }

    Shared_140845c50* shared;   // 0x00
    void* second;               // 0x08
    uint32_t third;             // 0x10
    uint8_t flagA;              // 0x14
    uint8_t flagB;              // 0x15
};

struct ElementArray_140845c50 : public BSTSmallArrayHeapAllocator<0x60>
{
    BSTArrayBase base;          // 0x68

    bool FUN_140845c50(uint32_t index, const Element_140845c50* element);
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool ElementArray_140845c50::FUN_140845c50(uint32_t index, const Element_140845c50* element)
{
    uint32_t capacity = GetCapacity();
    void* data = GetData();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60> > functor(this);
    bool ok = FUN_141b10e10(&base, &functor, data, capacity, index, sizeof(Element_140845c50));
    if (ok)
    {
        Element_140845c50* slot = &((Element_140845c50*)GetData())[index];
        if (slot)
            new (slot) Element_140845c50(*element);
    }
    return ok;
}
}   // namespace f4m_140845c50

// @f4 0x140845d30
namespace f4m_140845d30 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x60 bytes inline (count after the inline space).
struct SmallArray60 : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
};

void FUN_141b10e10(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTSmallArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x18-byte items, passing the current items (inline or on the heap) and capacity with the allocator functor.
void FUN_140845d30(SmallArray60* array, uint32_t count)
{
    uint32_t flags = array->capacityAndFlag;
    uint32_t capacity = flags & 0x7fffffff;
    void* data = (flags & 0x80000000) ? array->inlineData : array->heapData;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60> > allocator(array);
    FUN_141b10e10(array, allocator, data, capacity, count, 0x18);
}
}   // namespace f4m_140845d30

// @f4 0x140845e00
namespace f4m_140845e00 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void FUN_141b11a60(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x60-byte elements.
void FUN_140845e00(BlockStoreOwner* owner, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    FUN_141b11a60(owner->store, first, second, third, fourth, fifth, 0x60);
}
}   // namespace f4m_140845e00

// @f4 0x140845e30
namespace f4m_140845e30 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void FUN_141b11a60(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x60-byte elements.
void FUN_140845e30(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    FUN_141b11a60(store, first, second, third, fourth, fifth, 0x60);
}
}   // namespace f4m_140845e30

// @f4 0x140845e60
namespace f4m_140845e60 {
struct Cls_140845e60 {
    uint32_t flags;
    uint8_t unk04[0x4];
    void* data;
    uint8_t unk10[0x58];
    uint32_t count;
};

struct Ref_140845e60 {
    void* vtable;
    volatile long refCount;
};

extern "C" void FUN_140845e60(Cls_140845e60* self)
{
    uint32_t idx = self->count - 1;
    void** table;
    if (self->flags & 0x80000000U) {
        table = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    } else {
        table = static_cast<void**>(self->data);
    }
    uint64_t slot = static_cast<uint64_t>(idx) * 3;
    Ref_140845e60* obj = static_cast<Ref_140845e60*>(table[slot]);
    if (obj != nullptr) {
        obj = reinterpret_cast<Ref_140845e60*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if (((prev - 1) & 0x3FF) == 0) {
            void** vt = static_cast<void**>(obj->vtable);
            reinterpret_cast<void(*)(Ref_140845e60*)>(vt[1])(obj);
        }
    }
    --self->count;
}
}   // namespace f4m_140845e60

// @f4 0x140845f20
namespace f4m_140845f20 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140845f20(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140845f20

// @f4 0x140845f70
namespace f4m_140845f70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140845f70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140845f70

// @f4 0x140845fc0
namespace f4m_140845fc0 {
// One entry of the table: a key and a scalar value.  src: reasoned name
struct TableElement {
    int32_t m_iKey;             // 0x00
    float m_fValue;             // 0x04
};

// A counted table of keyed values.  src: reasoned name
struct KeyedTable {
    TableElement* m_pData;      // 0x00
    uint8_t m_Pad08[8];         // 0x08
    uint32_t m_uiCount;         // 0x10
};

// A held search result; -1 means "no entry".  src: reasoned name
struct SearchResult {
    uint32_t m_uiIndex;         // 0x00
};

// The value added to an entry.  src: reasoned name
extern "C" float DAT_145ac7a08;

// Finds the entry for a key, appending one when missing.  src: reasoned name
extern "C" int32_t FUN_140854690(KeyedTable* self, const int32_t* key);

// Accumulates delta into the value of the entry for key.  src: reasoned name
void FUN_140845fc0(KeyedTable* self, const int32_t* key, float delta)
{
    uint32_t count = self->m_uiCount;
    SearchResult found;
    found.m_uiIndex = (uint32_t)-1;

    uint32_t i = 0;
    while (i < count && found.m_uiIndex == (uint32_t)-1) {
        if (self->m_pData[i].m_iKey == *key)
            found.m_uiIndex = i;
        ++i;
    }

    uint32_t index = found.m_uiIndex;
    if (index == (uint32_t)-1) {
        int32_t lookupKey = *key;
        index = (uint32_t)FUN_140854690(self, &lookupKey);
    }

    float value = DAT_145ac7a08;
    value += delta;
    self->m_pData[index].m_fValue = value;
}
}   // namespace f4m_140845fc0
