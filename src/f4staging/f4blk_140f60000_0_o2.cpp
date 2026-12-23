// src/f4staging/f4blk_140f60000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include "NiPoint3.h"

// @f4 0x140f60040
namespace f4m_140f60040 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

struct NiLight {
    char pad00[0x70];
    NiPoint3 worldDirection;
    char pad7C[0x24];
    NiPoint3 worldTranslate;
    char padAC[0x8C];
    float radius;
};

struct BSLight {
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc28() = 0;
    virtual bool IsDirectional() = 0;

    char pad08[0xB0];
    NiLight* niLight;
};

struct TESObjectREFR;
struct NiAVObject;
struct TES;

struct CFilter {
    uint16_t flags;
    uint16_t systemGroup;
};

struct hkBaseObject {
    virtual ~hkBaseObject() {}
};

struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void DeleteThisReferencedObject();

    union {
        struct {
            uint16_t refCount16;
            uint16_t memSizeAndFlags16;
        };
        long refCountAndFlags;
    };

    void RemoveReference() {
        if (memSizeAndFlags16 != 0) {
            uint32_t oldVal;
            uint32_t newVal;
            do {
                oldVal = static_cast<uint32_t>(refCountAndFlags);
                newVal = (oldVal & 0xFFFF0000u) | ((oldVal - 1u) & 0xFFFFu);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(
                         &refCountAndFlags, static_cast<long>(newVal), static_cast<long>(oldVal))) != oldVal);
            if ((newVal & 0xFFFFu) == 0) {
                DeleteThisReferencedObject();
            }
        }
    }
};

struct __declspec(align(16)) SpecificItemCollector {
    void* vftable;
    char pad08[0x98];

    ~SpecificItemCollector() {
        reinterpret_cast<hkBaseObject*>(this)->hkBaseObject::~hkBaseObject();
    }
};

struct __declspec(align(16)) bhkPickData {
    char pad00[0xC0];
    hkReferencedObject* hitObject;
    char padC8[0x8];
    SpecificItemCollector* collector;
    uint32_t pickType;
    char padDC[0x4];

    ~bhkPickData() {
        if (hitObject) {
            hitObject->RemoveReference();
        }
    }
};

extern "C" {
extern TES* DAT_145aa4288;
CFilter* FUN_140d961b0(TESObjectREFR* ref, CFilter* outFilter);
bhkPickData* FUN_140105f20(bhkPickData* self, uint32_t filterInfo, const NiPoint3* from, const NiPoint3* to);
SpecificItemCollector* FUN_14063b2c0(SpecificItemCollector* self, TESObjectREFR* target);
NiAVObject* FUN_1400fbe70(TES* tes, bhkPickData* pickData);
TESObjectREFR* FUN_140408580(NiAVObject* obj);
}

// Checks whether a BSLight reaches targetPos on target without physics occlusion.
// src: reasoned name
bool CheckLightLineOfSight(void* self, BSLight* light, TESObjectREFR* target, const NiPoint3* targetPos) {
    (void)self;
    bool result;
    NiLight* niLight = light->niLight;
    if (!niLight) {
        result = true;
    } else {
        result = true;
        float radius = FLT_MAX;
        NiPoint3 lightPos;
        if (light->IsDirectional()) {
            NiPoint3 dir = niLight->worldDirection;
            lightPos = *targetPos - dir * 4096.0f;
        } else {
            lightPos = niLight->worldTranslate;
            radius = niLight->radius;
        }

        if ((*targetPos - lightPos).SqrLength() > radius * radius) {
            return false;
        }

        CFilter filter;
        CFilter* filterPtr = FUN_140d961b0(target, &filter);
        bhkPickData pickData;
        FUN_140105f20(&pickData, (static_cast<uint32_t>(filterPtr->systemGroup) << 16) | 0x29u, &lightPos, targetPos);
        SpecificItemCollector collector;
        FUN_14063b2c0(&collector, target);
        pickData.collector = &collector;
        pickData.pickType = 1;

        NiAVObject* hitObj = FUN_1400fbe70(DAT_145aa4288, &pickData);
        TESObjectREFR* hitRef = hitObj ? FUN_140408580(hitObj) : nullptr;
        if (hitRef != target && hitObj != nullptr) {
            result = false;
        }
    }
    return result;
}
}   // namespace f4m_140f60040

// @f4 0x140f60250
namespace f4m_140f60250 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f60250Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140f60250Functor& functor, uint32_t count, uint32_t itemSize);

class ActorKnowledge;
class DetectionState;

// A BSTArray<NiPointer<T>, BSTArrayHeapAllocator>.
class Unknown140f60250Array {
public:
    Unknown140f60250Array()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140f60250Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(void*));
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTPriorityQueue<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTDefaultBinaryHeap>: a heap kept in an array.
class Unknown140f60250Queue : public Unknown140f60250Array {
public:
    Unknown140f60250Queue()
    {
        Unknown140f60250Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, 0, sizeof(void*));
        functor.vtable = DAT_142c496c8;
    }
};

// A BSSpinLock that starts unlocked.
struct Unknown140f60250Lock : BSSpinLock {
    Unknown140f60250Lock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// The queue of actor knowledge waiting for a detection update and the detection states.
// src: PC_PDB_2019 DetectionManager (layout)
class DetectionManager {
public:
    // src: PC_PDB_2019 0x140f60250
    DetectionManager();

    Unknown140f60250Queue DetectionQueue;
    Unknown140f60250Lock DetectionQueueLock;
    Unknown140f60250Array UpdatedDetectionStates;
    Unknown140f60250Array DetectionStateCache;
};

DetectionManager::DetectionManager()
{
    DetectionStateCache.InitialReserve(128);
}
}   // namespace f4m_140f60250

// @f4 0x140f60620
namespace f4m_140f60620 {
class Actor;
class TESObjectREFR;
extern Actor* DAT_1459d6fd0;
extern TESObjectREFR* DAT_145aa4388;
extern float DAT_142c48d60;
extern float DAT_1437198d8;
extern Setting* DAT_14379b4e0[2][2];

class TESForm {
public:
    virtual ~TESForm();
    char formHeader[0x8];
    bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
    unsigned formFlags;
};

class BGSWorldLocation {
public:
    float GetDistanceSquared(const BGSWorldLocation& arWorldLocation) const throw();
    NiPoint3 Point;
    TESForm* pSpace;
};

class TESObjectREFR : public TESForm {
public:
    BGSWorldLocation GetWorldLocation() const throw();
    char referenceState[0x130 - 0x18];
};

class Actor : public TESObjectREFR {
public:
    volatile unsigned stateFlags;
    char actorData[0x484 - 0x134];
    unsigned nVisFlags;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    BGSObjectInstance(TESForm*, TBO_InstanceData*) throw();
    ~BGSObjectInstance()
    {
        TBO_InstanceData* p = spInstanceData;
        if (p && !_InterlockedDecrement(&p->refCount))
            delete p;
    }
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT : int;
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...) throw();
};

class DetectionManager {
public:
    bool CanRunDetection(Actor& arActor, Actor& arTarget) const;
    char detectionData[0x50];
};

static inline bool IsStillOrSleeping(const Actor& arActor)
{
    unsigned state = (arActor.stateFlags >> 14) & 7;
    return state == 0 || state == 5;
}

// src: PC_PDB_2019 0x140f60620
bool DetectionManager::CanRunDetection(Actor& arActor, Actor& arTarget) const
{
    if ((arActor.stateFlags & 0x1e0000) == 0x60000 || arTarget.IsDisabled() || arTarget.IsDeleted())
        return false;
    bool bFlag = (arActor.nVisFlags & 7) == 7 || (arTarget.nVisFlags & 7) == 7;
    bool bPlayer = &arActor == DAT_1459d6fd0 || &arTarget == DAT_1459d6fd0;
    float fRange = (IsStillOrSleeping(arActor) && IsStillOrSleeping(arTarget)) ? DAT_142c48d60 : DAT_1437198d8;
    float fActorRange = fRange * DAT_14379b4e0[bFlag][bPlayer]->uValue.f;
    float fPlayerRange = fRange * DAT_14379b4e0[bFlag][1]->uValue.f;
    BGSWorldLocation actorLocation = arActor.GetWorldLocation();
    if (actorLocation.GetDistanceSquared(DAT_145aa4388->GetWorldLocation()) > fPlayerRange * fPlayerRange)
        return false;
    if (actorLocation.GetDistanceSquared(arTarget.GetWorldLocation()) > fActorRange * fActorRange)
        return false;
    float fundetectable = 0.0f;
    BGSObjectInstance actorInstance(&arActor, 0);
    BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x80), &arTarget, &actorInstance, &fundetectable);
    return !(fundetectable > 0.0f);
}
}   // namespace f4m_140f60620

// @f4 0x140f60a40
namespace f4m_140f60a40 {
void FUN_140011500(void* target);

int32_t FUN_140f60a40(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_140f60a40

// @f4 0x140f60a70
namespace f4m_140f60a70 {
void FUN_1400115b0(void* target);

int32_t FUN_140f60a70(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_140f60a70

// @f4 0x140f60aa0
namespace f4m_140f60aa0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140f60aa0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f60aa0

// @f4 0x140f60b20
namespace f4m_140f60b20 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f60b20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f60b20

// @f4 0x140f60bd0
namespace f4m_140f60bd0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f60bd0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f60bd0

// @f4 0x140f60bf0
namespace f4m_140f60bf0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140f60bf0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140f60bf0

// @f4 0x140f60c40
namespace f4m_140f60c40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f60c40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f60c40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f60c40* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140f60c40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f60c40(void* context, Entry140f60c40** item)
{
    EntryManager140f60c40* manager = DAT_1438ccfd0;
    Entry140f60c40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f60c40

// @f4 0x140f60c90
namespace f4m_140f60c90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f60c90(ManagedObject* const& object)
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
}   // namespace f4m_140f60c90

// @f4 0x140f60d10
namespace f4m_140f60d10 {
// src: modding community (TESForm_140f60d10, formType at 0x1A)
struct TESForm_140f60d10
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_140f60d10* const& form);

struct FormTypeFilter_140f60d10
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_140f60d10(const FormTypeFilter_140f60d10* filter, TESForm_140f60d10* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_140f60d10

// @f4 0x140f60d50
namespace f4m_140f60d50 {
void FUN_1400115b0(void* apArg1);

int FUN_140f60d50(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f60d50

// @f4 0x140f60d90
namespace f4m_140f60d90 {
struct Form_140f60d90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f60d90
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f60d90** form);

struct Functor_140f60d90
{
    const uint8_t* formType;
    Collector_140f60d90** collector;

    uint32_t operator()(Form_140f60d90** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f60d90(Functor_140f60d90* self, Form_140f60d90** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f60d90

// @f4 0x140f60f50
namespace f4m_140f60f50 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140f60f50(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140f60f50

// @f4 0x140f60fa0
namespace f4m_140f60fa0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140f60fa0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140f60fa0

// @f4 0x140f60ff0
namespace f4m_140f60ff0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_140f60ff0(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140f60ff0
