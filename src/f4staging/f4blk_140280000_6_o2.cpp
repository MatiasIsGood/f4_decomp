// src/f4staging/f4blk_140280000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140286020
namespace f4m_140286020 {
struct UnkValueReader_140286020;
// A value name: one pointer-sized handle.
struct UnkValueKey_140286020
{
    const char* name;                  // 00
};
struct UnkScaledValue_140286020;

// The object whose embedded key names the scale value.
struct UnkScaleSource_140286020
{
    uint64_t unk00;                    // 00
    UnkValueKey_140286020 key;         // 08
};

extern UnkValueKey_140286020 DAT_1458d52c0;
extern UnkValueKey_140286020 DAT_1458d52c8;
extern UnkValueKey_140286020 DAT_1458d52d0;
extern UnkValueKey_140286020 DAT_1458d52d8;
extern UnkValueKey_140286020 DAT_1458d5310;
extern UnkValueKey_140286020 DAT_1458d5318;
extern UnkValueKey_140286020 DAT_1458d5320;
extern UnkValueKey_140286020 DAT_1458d5328;
extern const float DAT_1438a52f8;

bool FUN_140800120(UnkValueReader_140286020* reader, UnkValueKey_140286020* key, void* value, int32_t flags);
UnkScaleSource_140286020* FUN_140802bb0();
void FUN_140800dc0(UnkValueReader_140286020* reader, float scale, UnkScaledValue_140286020* value);
void FUN_140800fc0(UnkValueReader_140286020* reader, float scale, UnkScaledValue_140286020* value);
void FUN_1408011d0(UnkValueReader_140286020* reader, float scale, UnkScaledValue_140286020* value);

void FUN_140286020(UnkValueReader_140286020* reader, float base, float* low, float* high, float* altLow, float* altHigh,
                   float* limits, bool* hasScale, UnkScaledValue_140286020* first, UnkScaledValue_140286020* second,
                   UnkScaledValue_140286020* third)
{
    if (!FUN_140800120(reader, &DAT_1458d52c0, low, 0))
    {
        *low = 0.0f;
    }
    if (!FUN_140800120(reader, &DAT_1458d52c8, high, 0))
    {
        float value = base - DAT_1438a52f8;
        *high = value > 0.0f ? value : 0.0f;
    }
    if (!FUN_140800120(reader, &DAT_1458d52d0, altLow, 0))
    {
        *altLow = *low;
    }
    if (!FUN_140800120(reader, &DAT_1458d52d8, altHigh, 0))
    {
        *altHigh = *high;
    }

    float scale = 0.0f;
    bool found = FUN_140800120(reader, &FUN_140802bb0()->key, &scale, 0);
    *hasScale = found;
    if (found)
    {
        FUN_140800dc0(reader, scale, first);
        FUN_140800fc0(reader, scale, second);
        FUN_1408011d0(reader, scale, third);
    }

    if (!FUN_140800120(reader, &DAT_1458d5310, &limits[0], 0))
    {
        limits[0] = -3.402823466e+38f;
    }
    if (!FUN_140800120(reader, &DAT_1458d5318, &limits[1], 0))
    {
        limits[1] = -3.402823466e+38f;
    }
    if (!FUN_140800120(reader, &DAT_1458d5320, &limits[2], 0))
    {
        limits[2] = -3.402823466e+38f;
    }
    if (!FUN_140800120(reader, &DAT_1458d5328, &limits[3], 0))
    {
        limits[3] = -3.402823466e+38f;
    }

    if (*low >= *high)
    {
        *low = 0.0f;
        float value = base - DAT_1438a52f8;
        *high = value;
        if (!(value > 0.0f))
        {
            *high = base;
        }
    }
}
}   // namespace f4m_140286020

// @f4 0x140286240
namespace f4m_140286240 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140286240(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140286240

// @f4 0x1402862c0
namespace f4m_1402862c0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402862c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402862c0

// @f4 0x140286350
namespace f4m_140286350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140286350(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140286350

// @f4 0x1402863a0
namespace f4m_1402863a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402863a0(ManagedObject* const& object)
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
}   // namespace f4m_1402863a0

// @f4 0x140286420
namespace f4m_140286420 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140286420(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140286420

// @f4 0x140286440
namespace f4m_140286440 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140286440(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140286440

// @f4 0x140286540
namespace f4m_140286540 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140286540(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140286540

// @f4 0x140286590
namespace f4m_140286590 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140286590(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140286590

// @f4 0x1402865f0
namespace f4m_1402865f0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402865f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402865f0

// @f4 0x140286670
namespace f4m_140286670 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140286670(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140286670

// @f4 0x140286720
namespace f4m_140286720 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140286720(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140286720

// @f4 0x140286770
namespace f4m_140286770 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140286770(ManagedObject* const& object)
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
}   // namespace f4m_140286770

// @f4 0x1402867f0
namespace f4m_1402867f0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402867f0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402867f0

// @f4 0x140286810
namespace f4m_140286810 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140286810(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140286810

// @f4 0x140286940
namespace f4m_140286940 {
extern "C" void* DAT_142c698d8;
extern "C" float DAT_140288510;
extern "C" void FUN_140287350(void* self, float* value, bool flag);
extern "C" void FUN_140152030(void* self);

struct NavMeshObstacleCoverManager_140286940 {
    void* vtable;
    uint8_t unk08[0x20];
    uint8_t unk28[0x28];
};

extern "C" void FUN_140286940(NavMeshObstacleCoverManager_140286940* self)
{
    self->vtable = &DAT_142c698d8;
    FUN_140287350(&self->unk28[0], &DAT_140288510, false);
    FUN_140287350(&self->unk28[0], &DAT_140288510, true);
    FUN_140152030(self);
}
}   // namespace f4m_140286940

// @f4 0x1402869a0
namespace f4m_1402869a0 {
// src: PC_PDB_2019 0x1402869a0 (NavMeshObstacleCoverManager::IsObstacle, Shared/Pathfinding/Obstacle/NavMeshObstacleCoverManager.cpp)
// An object is an obstacle if its form says so (virtual slot 34), or if it carries the "cut navmesh when landed"
// keyword or the power armor keyword.

class BGSKeyword;
class TBO_InstanceData;

// src: RTTI (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm;

// src: RTTI (BGSKeywordForm: BaseFormComponent, IKeywordFormBase at +8)
class BGSKeywordForm
{
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);

    void* BaseFormComponentVtable;   // 00
    IKeywordFormBase KeywordFormBase;  // 08
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual bool Unk34() const;   // 34: name unknown; the shared TESForm implementation
};

class TESBoundObject : public TESForm
{
};

// InteractionUtils::GetCutNavmeshWhenLandedKeyword and PowerArmor::GetPipboyLightOverrideKeyword (src: PC_PDB_2019);
// not in the shared symbol map yet, so called by placeholder.
const BGSKeyword* FUN_14019bf50();
const BGSKeyword* FUN_1401e29d0();

// src: PC_PDB_2019 (NavMeshObstacleCoverManager)
class NavMeshObstacleCoverManager
{
public:
    bool IsObstacle(const TESBoundObject& arBoundObject);
};

bool NavMeshObstacleCoverManager::IsObstacle(const TESBoundObject& arBoundObject)
{
    bool bResult = arBoundObject.Unk34();
    if (!bResult)
    {
        const BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordFormConst(&arBoundObject);
        if (pKeywordForm)
        {
            if (pKeywordForm->KeywordFormBase.HasKeyword(FUN_14019bf50(), 0)
                || pKeywordForm->KeywordFormBase.HasKeyword(FUN_1401e29d0(), 0))
                return true;
        }
        return false;
    }
    return bResult;
}
}   // namespace f4m_1402869a0

// @f4 0x140286e70
namespace f4m_140286e70 {
extern char DAT_140288510[];
void FUN_140287350(unsigned __int64, void*, unsigned int);

void FUN_140286e70(unsigned __int64 auiArg0)
{
	FUN_140287350(auiArg0 + 0x28, DAT_140288510, 0);
}
}   // namespace f4m_140286e70
