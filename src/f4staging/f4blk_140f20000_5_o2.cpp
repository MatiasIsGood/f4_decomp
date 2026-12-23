// src/f4staging/f4blk_140f20000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140f253a0
namespace f4m_140f253a0 {
class MovementAvoidanceManager;

// src: reasoned layout: the two-part result (both parts -2 when there is nothing to report)
struct AvoidanceResult {
    int32_t first;
    int32_t second;
};

extern AvoidanceResult DAT_1438a92e0;  // the empty result (-2, -2)

// src: reasoned layout from this function: a form (its type byte at +0x1A; 0x41 is the type this needs)
struct AvoidanceForm {
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

// src: reasoned layout from this function: the actor's value interface at +0x128 of the form (slots 5 and 14)
class AvoidanceActorValues {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual float v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13();
    virtual float v14();
};

AvoidanceForm* FUN_140152c90(uint32_t formID);  // TESForm::GetFormByID (modding-community name)
void FUN_140f255b0(MovementAvoidanceManager* manager, AvoidanceForm* form, uint32_t formID, float a, float b,
                   AvoidanceResult* result);  // the avoidance computation for the form

// src: RTTI (slot 3 of MovementAvoidanceManager's vtable); the function's name is not known. Clears the result,
// then fills it for the form with that ID (type 0x41) from the two values its interface at +0x128 gives.
void FUN_140f253a0(MovementAvoidanceManager* manager, uint32_t formID, AvoidanceResult* result)
{
    result->first = DAT_1438a92e0.first;
    result->second = DAT_1438a92e0.second;
    AvoidanceForm* form = FUN_140152c90(formID);
    if (form && form->formType == 0x41) {
        AvoidanceActorValues* values = reinterpret_cast<AvoidanceActorValues*>(reinterpret_cast<char*>(form) + 0x128);
        FUN_140f255b0(manager, form, formID, values->v14(), values->v05(), result);
    }
}
}   // namespace f4m_140f253a0

// @f4 0x140f25460
namespace f4m_140f25460 {
class MovementAvoidanceManager;

// src: reasoned layout: the two-part result (both parts -2 when there is nothing to report)
struct AvoidanceResult {
    int32_t first;
    int32_t second;
};

extern AvoidanceResult DAT_1438a92e0;  // the empty result (-2, -2)

// src: reasoned layout from this function: a form (its type byte at +0x1A; 0x41 is the type this needs)
struct AvoidanceForm {
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

AvoidanceForm* FUN_140152c90(uint32_t formID);  // TESForm::GetFormByID (modding-community name)
void FUN_140f255b0(MovementAvoidanceManager* manager, AvoidanceForm* form, uint32_t formID, float a, float b,
                   AvoidanceResult* result);  // the avoidance computation for the form

// src: RTTI (slot 2 of MovementAvoidanceManager's vtable); the function's name is not known. Clears the result,
// then fills it for the form with that ID when the form has type 0x41.
void FUN_140f25460(MovementAvoidanceManager* manager, uint32_t formID, float a, float b, AvoidanceResult* result)
{
    result->first = DAT_1438a92e0.first;
    result->second = DAT_1438a92e0.second;
    AvoidanceForm* form = FUN_140152c90(formID);
    if (form && form->formType == 0x41) {
        FUN_140f255b0(manager, form, formID, a, b, result);
    }
}
}   // namespace f4m_140f25460

// @f4 0x140f254f0
namespace f4m_140f254f0 {
class TESWorldSpace;

class TESForm
{
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual void V192();
    virtual void V193();
    virtual void V194();
    virtual void V195();
    virtual void V196();
    virtual void V197();
    virtual void V198();
    virtual void V199();
    virtual void V200();
    virtual void V201();
    virtual void V202();
    virtual void V203();
    virtual void V204();
    virtual void V205();
    virtual void V206();
    virtual void V207();
    virtual void V208();
    virtual void V209();
    virtual void V210();
    virtual void V211();
    virtual void V212();
    virtual void V213();
    virtual void V214();
    virtual void V215();
    virtual void V216();
    virtual void V217();
    virtual void V218();
    virtual void V219();
    virtual void V220();
    virtual void V221();
    virtual void V222();
    virtual void V223();
    virtual void V224();
    virtual void V225();
    virtual void V226();
    virtual void V227();
    virtual void V228();
    virtual void V229();
    virtual void V230();
    virtual void V231();
    virtual void V232();
    virtual void V233();
    virtual void V234();
    virtual void V235();
    virtual void V236();
    virtual void V237();
    virtual void V238();
    virtual void V239();
    virtual void V240();
    virtual void V241();
    virtual TESWorldSpace* GetWorldspace() const;     // slot 242 (+0x790)
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    char pad08[0xc];
    unsigned int iFormID;       // +0x14
    char pad18[2];
    unsigned char cFormType;    // +0x1a
};

class Actor : public TESForm
{
public:
    bool CanDetectActor(Actor* apTarget);
    bool QFlag26() const { return (uiActorFlags >> 26) & 1; }
    char pad20[0x2d0 - 0x20];
    unsigned int uiActorFlags;  // +0x2d0
};

extern Actor* DAT_145aa4388;   // the player

class IMovementAvoidanceManager
{
public:
    virtual ~IMovementAvoidanceManager();
    virtual bool CanActorDetectActorForAvoidance(unsigned int aiThisActor, unsigned int aiOtherActor) const = 0;
};

class MovementAvoidanceManager : public IMovementAvoidanceManager
{
public:
    virtual bool CanActorDetectActorForAvoidance(unsigned int aiThisActor, unsigned int aiOtherActor) const;
};


static inline bool CanDetectPlayerInWorld(Actor* apActor)
{
    if (DAT_145aa4388->GetWorldspace())
    {
        Actor* pPlayer = DAT_145aa4388;
        if (apActor->GetWorldspace() == pPlayer->GetWorldspace())
            return true;
    }
    return apActor->CanDetectActor(DAT_145aa4388);
}

// src: PC_PDB_2019 0x140f254f0
bool MovementAvoidanceManager::CanActorDetectActorForAvoidance(unsigned int aiThisActor, unsigned int aiOtherActor) const
{
    bool bResult = true;
    if (aiOtherActor == DAT_145aa4388->iFormID)
    {
        TESForm* pForm = TESForm::GetFormByNumericID(aiThisActor);
        if (pForm && pForm->cFormType == 0x41)
        {
            Actor* pActor = static_cast<Actor*>(pForm);
            bResult = pActor->QFlag26() ? true : CanDetectPlayerInWorld(pActor);
        }
    }
    return bResult;
}
}   // namespace f4m_140f254f0

// @f4 0x140f255b0
namespace f4m_140f255b0 {
extern "C" bool FUN_140db9270(void* self);
extern "C" void* FUN_140dadbf0(void* self);
extern "C" bool FUN_140f28d80(void* self);
extern "C" float DAT_142c4b1b8;
extern "C" uint32_t DAT_1438a92e0;
extern "C" uint32_t DAT_1438a92e4;
extern "C" uint32_t DAT_1438a92e8;
extern "C" uint32_t DAT_1438a92ec;
extern "C" uint32_t DAT_146594b38;
extern "C" uint32_t DAT_146594b3c;

struct OutPair_140f255b0 {
    uint32_t a;
    uint32_t b;
};

extern "C" void FUN_140f255b0(void* self, void* obj, uint32_t arg3, float arg4, float arg5, OutPair_140f255b0* out)
{
    void** vtbl = *reinterpret_cast<void***>(obj);
    bool r = reinterpret_cast<bool(*)(void*, uint32_t)>(vtbl[0xc0])(obj, 0);
    if (!r) {
        if (FUN_140db9270(obj)) {
            void* p = FUN_140dadbf0(obj);
            if (*reinterpret_cast<void**>(p) != nullptr) {
                void* q = FUN_140dadbf0(obj);
                if (FUN_140f28d80(*reinterpret_cast<void**>(q))) {
                    void* r2 = FUN_140dadbf0(obj);
                    uint8_t* base = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(r2)) + 0x128;
                    void** vtbl2 = *reinterpret_cast<void***>(base);
                    bool r3 = reinterpret_cast<bool(*)(uint8_t*)>(vtbl2[4])(base);
                    if (r3 && arg5 >= DAT_142c4b1b8) {
                        out->a = static_cast<uint32_t>(static_cast<int64_t>(arg4));
                        out->b = arg3;
                        return;
                    }
                    out->a = DAT_1438a92e0;
                    out->b = DAT_1438a92e4;
                    return;
                }
            }
            out->a = DAT_1438a92e8;
            out->b = DAT_1438a92ec;
            return;
        }
    }
    out->a = DAT_146594b38;
    out->b = DAT_146594b3c;
}
}   // namespace f4m_140f255b0

// @f4 0x140f256f0
namespace f4m_140f256f0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f256f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f256f0

// @f4 0x140f25770
namespace f4m_140f25770 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f25770(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f25770

// @f4 0x140f25800
namespace f4m_140f25800 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f25800(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f25800

// @f4 0x140f25820
namespace f4m_140f25820 {
struct ResourceRegistry;
struct ResourceHandle;

extern ResourceRegistry* DAT_1438ccfd8;

bool FUN_140004050(ResourceRegistry* registry, const ResourceHandle& handle);

bool FUN_140f25820(const ResourceHandle& handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f25820

// @f4 0x140f25870
namespace f4m_140f25870 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f25870 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f25870 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f25870* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140f25870* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f25870(void* context, Entry140f25870** item)
{
    EntryManager140f25870* manager = DAT_1438ccfd0;
    Entry140f25870* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f25870

// @f4 0x140f258c0
namespace f4m_140f258c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f258c0(ManagedObject* const& object)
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
}   // namespace f4m_140f258c0

// @f4 0x140f25920
namespace f4m_140f25920 {
// The allocator a scrap array hands to BSTArrayBase.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    uint32_t m_uiUnused00;  // +0x00
    uint32_t m_uiUnused04;  // +0x04
};

// One avoidance record: six floats, three integer fields and two more floats.
// src: reasoned name
struct AvoidanceRecord
{
    float m_f00;    // +0x00
    float m_f04;    // +0x04
    float m_f08;    // +0x08
    float m_f0c;    // +0x0c
    float m_f10;    // +0x10
    float m_f14;    // +0x14
    int32_t m_i18;  // +0x18
    int32_t m_i1c;  // +0x1c
    int32_t m_i20;  // +0x20
    float m_f24;    // +0x24
    float m_f28;    // +0x28
};

// The avoidance storage: a scrap array of 0x30-byte records.  src: reasoned name
struct AvoidanceStorage : public BSScrapArrayAllocator
{
public:
    void* m_pItems;          // +0x08
    uint32_t m_uiCapacity;   // +0x10
    uint32_t m_uiUnused14;   // +0x14
    BSTArrayBase m_base;     // +0x18
};

void ConstructWeightedAvoidanceRecords(AvoidanceStorage* self, uint32_t index,
                                       uint32_t count, const AvoidanceRecord& record,
                                       float weight);

// Appends one avoidance record and fills it in, returning its index or -1.
// src: reasoned name
uint32_t FUN_140f25920(AvoidanceStorage* self, const AvoidanceRecord* record, float weight)
{
    uint32_t capacity = self->m_uiCapacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(self);
    uint32_t index = self->m_base.AddUninitialized(allocator, capacity, 0x30);
    if (index != 0xFFFFFFFF)
    {
        AvoidanceRecord copy;
        copy.m_f00 = record->m_f00;
        copy.m_f04 = record->m_f04;
        copy.m_f08 = record->m_f08;
        copy.m_f0c = record->m_f0c;
        copy.m_f10 = record->m_f10;
        copy.m_f14 = record->m_f14;
        copy.m_i18 = record->m_i18;
        copy.m_i1c = record->m_i1c;
        copy.m_i20 = record->m_i20;
        copy.m_f24 = record->m_f24;
        copy.m_f28 = record->m_f28;
        ConstructWeightedAvoidanceRecords(self, index, 1, copy, weight);
    }
    return index;
}
}   // namespace f4m_140f25920

// @f4 0x140f25b90
namespace f4m_140f25b90 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_140f25a20(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_140f25b90(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_140f25a20(sorter, data, low, high);
            if (pivot != 0)
                FUN_140f25b90(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_140f25b90

// @f4 0x140f25c20
namespace f4m_140f25c20 {
struct AvoidancePoint {
    float x, y, z;
    AvoidancePoint(const AvoidancePoint &p) : x(p.x), y(p.y), z(p.z) {}
};

struct ObstacleKey {
    int index;
    unsigned detail;
    ObstacleKey(const ObstacleKey &key) : index(key.index), detail(key.detail) {}
};

struct AvoidanceRecord {
    AvoidancePoint position;
    AvoidancePoint direction;
    ObstacleKey obstacle;
    unsigned actorHandle;
    float parameterA, parameterB;
};

void FUN_140f25c20(AvoidanceRecord **storage, unsigned first, unsigned count, const AvoidanceRecord &value) {
    AvoidanceRecord *next = *storage + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) AvoidanceRecord(value);
}
}   // namespace f4m_140f25c20

// @f4 0x140f25e30
namespace f4m_140f25e30 {
struct AvoidancePoint {
    float x, y, z;
    AvoidancePoint(const AvoidancePoint &p) : x(p.x), y(p.y), z(p.z) {}
};

struct ObstacleKey {
    int index;
    unsigned detail;
    ObstacleKey(const ObstacleKey &key) : index(key.index), detail(key.detail) {}
};

struct AvoidanceRecord {
    AvoidancePoint position;
    AvoidancePoint direction;
    ObstacleKey obstacle;
    unsigned actorHandle;
    float parameterA, parameterB;
};

struct WeightedAvoidanceRecord {
    AvoidanceRecord obstacle;
    float weight;

    WeightedAvoidanceRecord(const AvoidanceRecord& value, float weight)
        : obstacle(value), weight(weight) {}
};

class ScrapHeap;
struct AvoidanceStorage {
    ScrapHeap* heap;
    WeightedAvoidanceRecord* entries;
};

// src: reasoned from the neighboring avoidance record constructor
void ConstructWeightedAvoidanceRecords(AvoidanceStorage* storage, unsigned first, unsigned count,
                                      const AvoidanceRecord& value, float weight)
{
    WeightedAvoidanceRecord* next = storage->entries + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) WeightedAvoidanceRecord(value, weight);
}
}   // namespace f4m_140f25e30
