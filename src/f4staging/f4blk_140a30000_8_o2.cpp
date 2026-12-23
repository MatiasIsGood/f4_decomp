// src/f4staging/f4blk_140a30000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140a38050
namespace f4m_140a38050 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (HUDFloatingQuestMarkers::QuestMarker), seen only as the member destroyed at +0xe8.
struct HUDFloatingQuestMarkers_QuestMarkerView {
    char unk000[0xe8];
    char member[8];  // e8
};

void FUN_141b427e0(void* member);  // the member's destructor
void FUN_1420f16d0(void* object);  // the base part (destructor of the base class)

// src: RTTI (slot 0 of HUDFloatingQuestMarkers::QuestMarker's vtable: its scalar deleting destructor, written out). Destroys the member at
// +0xe8 and the base part (destructor of the base class), then returns the memory to the engine heap when bit 0 of flags is set.
void* FUN_140a38050(HUDFloatingQuestMarkers_QuestMarkerView* object, unsigned int flags)
{
    FUN_141b427e0(object->member);
    FUN_1420f16d0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140a38050

// @f4 0x140a380c0
namespace f4m_140a380c0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t FUN_140a380c0(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_140a380c0

// @f4 0x140a38120
namespace f4m_140a38120 {
class ArrayItem;

// BSTArray<ArrayItem*, BSScrapArrayAllocator>
struct ScrapItemArray : BSScrapArrayAllocator, BSTArrayBase
{
    uint32_t FUN_140a38120(ArrayItem* const& item);
};

// Appends one pointer, growing the scrap block when needed, and returns its index.
uint32_t ScrapItemArray::FUN_140a38120(ArrayItem* const& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(ArrayItem*));
    new (static_cast<ArrayItem**>(data) + index) ArrayItem*(item);
    return index;
}
}   // namespace f4m_140a38120

// @f4 0x140a38180
namespace f4m_140a38180 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_140a38180(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a38180

// @f4 0x140a381c0
namespace f4m_140a381c0 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_140a381c0(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a381c0

// @f4 0x140a38200
namespace f4m_140a38200 {
struct Std_unique_ptrHUDFloatingQuestMarkers_QuestMarker;  // std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker>

// BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker>, BSTArrayHeapAllocator>
struct Std_unique_ptrHUDFloatingQuestMarkers_QuestMarkerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrHUDFloatingQuestMarkers_QuestMarkerArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker>) */);
}
}   // namespace f4m_140a38200

// @f4 0x140a38240
namespace f4m_140a38240 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140a38240(bool enable);
};

void NiCamera::FUN_140a38240(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140a38240

// @f4 0x140a38270
namespace f4m_140a38270 {
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140a38270(bool freeMemory);
};

// Empties the array, optionally releasing its block.
void ScrapArray::FUN_140a38270(bool freeMemory)
{
    if (data) {
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140a38270

// @f4 0x140a382a0
namespace f4m_140a382a0 {
struct OwnedObject
{
    virtual ~OwnedObject();
};

struct OwnedObjectArray
{
    OwnedObject** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void FUN_140a382a0(bool releaseStorage);
};

void FUN_141b111f0(OwnedObjectArray* array);

void OwnedObjectArray::FUN_140a382a0(bool releaseStorage)
{
    OwnedObject** entry = entries;
    if (entry)
    {
        if (count)
        {
            size_t remaining = count;
            do
            {
                delete *entry;
                ++entry;
            }
            while (--remaining);
        }

        if (releaseStorage)
        {
            FUN_141b111f0(this);
        }
        count = 0;
    }
}
}   // namespace f4m_140a382a0

// @f4 0x140a38340
namespace f4m_140a38340 {
// src: reasoned name. An object owned through a pointer slot (virtual destructor in slot 0).
class OwnedSlotObject {
public:
    virtual ~OwnedSlotObject();
};

// src: reasoned name. An array of owning pointers whose block is at +0.
struct OwnedSlotArray {
    OwnedSlotObject** data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, here owning
// pointers, so each one deletes its object).
void FUN_140a38340(OwnedSlotArray* array, uint32_t index, uint32_t count)
{
    OwnedSlotObject** slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            delete *slot;
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a38340

// @f4 0x140a383b0
namespace f4m_140a383b0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140a383b0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140a383b0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140a383b0::FUN_140a383b0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a383b0

// @f4 0x140a383f0
namespace f4m_140a383f0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140a383f0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140a383f0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140a383f0::FUN_140a383f0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a383f0

// @f4 0x140a385e0
namespace f4m_140a385e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a385e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a385e0

// @f4 0x140a38630
namespace f4m_140a38630 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a38630(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a38630

// @f4 0x140a38680
namespace f4m_140a38680 {
struct Object;

struct Object
{
	unsigned int u0;
	float f4;
	float f8;
	float fc;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
	unsigned short u34;
};

extern unsigned int DAT_1438cce04;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned __int64 DAT_145c08fd8;

Object* FUN_140a38680(Object* apThis)
{
	apThis->u0 = DAT_1438cce04;
	apThis->f4 = DAT_145c08da0;
	apThis->f8 = DAT_145c08da4;
	float v0 = DAT_145c08da8;
	apThis->fc = v0;
	unsigned __int64 v1 = DAT_145c08fd8;
	apThis->u30 = 0x5a;
	apThis->u10 = v1;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u34 = 0;
	return apThis;
}
}   // namespace f4m_140a38680

// @f4 0x140a38940
namespace f4m_140a38940 {
// src: PC_PDB_2019 0x140a38940

class BSFixedStringCS
{
public:
	void* pData;
};

namespace nsHUDMarkerData
{
	const BSFixedStringCS& QCSQuest();
	const BSFixedStringCS& QCSQuestDoor();
	const BSFixedStringCS& QCSPlayerSet();
	const BSFixedStringCS& QCSEnemy();
	const BSFixedStringCS& QCSLocation();
	const BSFixedStringCS& QCSEnemyTargeted();
	const BSFixedStringCS& QCSRecon();
}

class HUDMarkerData
{
public:
	const BSFixedStringCS& GetMajorFrame() const;

	unsigned int hMarkerTarget;  // 00
	float tMarkerLocation[3];  // 04
	float MovieCoords[2];  // 10
	float fHeading;  // 18
	float fDistanceToPlayerSqr;  // 1c
	float fMarkerDisplayDistance;  // 20
	int eMarkerIconType;  // 24
	unsigned int eRelativeMarkerHeight;  // 28
	unsigned int eMapMarkerSubCategories;  // 2c
	unsigned int eMapMarkerType;  // 30
	bool bShowFloatingQuestMarker;  // 34
	bool bHostile;  // 35
};

extern unsigned int DAT_1458d0688;
extern BSFixedStringCS DAT_1458d0680;
void FUN_141b42740(BSFixedStringCS* apString, const char* apText);
void DAT_142b543f0();
int atexit(void (*)());

const BSFixedStringCS& HUDMarkerData::GetMajorFrame() const
{
	switch (eMarkerIconType) {
	case 1:
		return nsHUDMarkerData::QCSQuest();
	case 2:
		return nsHUDMarkerData::QCSQuestDoor();
	case 3:
		return nsHUDMarkerData::QCSPlayerSet();
	case 4:
		return nsHUDMarkerData::QCSEnemy();
	case 5:
	case 7:
	case 8:
	case 9:
		return nsHUDMarkerData::QCSLocation();
	case 6:
		return nsHUDMarkerData::QCSEnemyTargeted();
	case 10:
		return nsHUDMarkerData::QCSRecon();
	}
	if (!(DAT_1458d0688 & 1)) {
		DAT_1458d0688 |= 1;
		FUN_141b42740(&DAT_1458d0680, "");
		atexit(DAT_142b543f0);
	}
	return DAT_1458d0680;
}
}   // namespace f4m_140a38940

// @f4 0x140a38b10
namespace f4m_140a38b10 {
struct BSFixedString;
enum MapMarkerType {
    kCaveMarker = 0,
    kCityMarker = 1,
    kDiamondCityMarker = 2,
    kEncampmentMarker = 3,
    kFactoryMarker = 4,
    kMonumentMarker = 5,
    kMetroMarker = 6,
    kMilitaryBaseMarker = 7,
    kLandmarkMarker = 8,
    kOfficeMarker = 9,
    kTownRuinsMarker = 10,
    kUrbanRuinsMarker = 11,
    kSancHillsMarker = 12,
    kSettlementMarker = 13,
    kSewerMarker = 14,
    kVaultMarker = 15,
    kAirfieldMarker = 16,
    kBunkerHillMarker = 17,
    kCamperMarker = 18,
    kCarMarker = 19,
    kChurchMarker = 20,
    kCountryClubMarker = 21,
    kCustomHouseMarker = 22,
    kDriveInMarker = 23,
    kElevatedHighwayMarker = 24,
    kFaneuilHallMarker = 25,
    kFarmMarker = 26,
    kFillingStationMarker = 27,
    kForestedMarker = 28,
    kGoodneighborMarker = 29,
    kGraveyardMarker = 30,
    kHospitalMarker = 31,
    kIndustrialDomeMarker = 32,
    kIndustrialStacksMarker = 33,
    kInstituteMarker = 34,
    kIrishPrideMarker = 35,
    kJunkyardMarker = 36,
    kObservatoryMarker = 37,
    kPierMarker = 38,
    kPondLakeMarker = 39,
    kQuarryMarker = 40,
    kRadioactiveAreaMarker = 41,
    kRadioTowerMarker = 42,
    kSalemMarker = 43,
    kSchoolMarker = 44,
    kShipwreckMarker = 45,
    kSubmarineMarker = 46,
    kSwanPondMarker = 47,
    kSynthHeadMarker = 48,
    kTownMarker = 49,
    kBoSMarker = 50,
    kBrownstoneMarker = 51,
    kBunkerMarker = 52,
    kCastleMarker = 53,
    kSkyscraperMarker = 54,
    kLibertaliaMarker = 55,
    kLowRiseMarker = 56,
    kMinutemenMarker = 57,
    kPoliceStationMarker = 58,
    kPrydwenMarker = 59,
    kRailroadFactionMarker = 60,
    kRailroadMarker = 61,
    kSatelliteMarker = 62,
    kSentinelMarker = 63,
    kUSSConstitutionMarker = 64,
    kMechanistMarker = 65,
    kRaiderSettlementMarker = 66,
    kVassalSettlementMarker = 67,
    kPotentialVassalSettlementMarker = 68,
    kBottlingPlantMarker = 69,
    kGalacticMarker = 70,
    kHubMarker = 71,
    kKiddieKingdomeMarker = 72,
    kMonorailMarker = 73,
    kRidesMarker = 74,
    kSafariMarker = 75,
    kWildWestMarker = 76,
    kPOIMarker = 77,
    kDisciplesMarker = 78,
    kOperatorsMarker = 79,
    kPackMarker = 80,
    kDoorMarker = 81,
    kQuestMarker = 82,
    kDoorMarkerAlternate = 83,
    kQuestMarkerAlternate = 84,
    kPlayerSetMarker = 85,
    kPlayerLocMarker = 86,
    kPowerArmorLocMarker = 87,
    kDogmeatMarker = 88,
    kTeammateMarker = 89
};

struct MapMarker {
    char markerData[0x30];
    MapMarkerType type;
};

extern BSFixedString DAT_1458d0680;
extern unsigned DAT_1458d0688;
extern const char DAT_142c4bb83[];
void FUN_141b42740(BSFixedString*, const char*);
void FUN_142b543f0();
int FUN_142936bcc(void (*cleanup)());
const BSFixedString& FUN_140a398c0();
const BSFixedString& FUN_140a39920();
const BSFixedString& FUN_140a39980();
const BSFixedString& FUN_140a399e0();
const BSFixedString& FUN_140a39a40();
const BSFixedString& FUN_140a39aa0();
const BSFixedString& FUN_140a39b00();
const BSFixedString& FUN_140a39b60();
const BSFixedString& FUN_140a39bc0();
const BSFixedString& FUN_140a39c20();
const BSFixedString& FUN_140a39c80();
const BSFixedString& FUN_140a39ce0();
const BSFixedString& FUN_140a39d40();
const BSFixedString& FUN_140a39da0();
const BSFixedString& FUN_140a39e00();
const BSFixedString& FUN_140a39e60();
const BSFixedString& FUN_140a39ec0();
const BSFixedString& FUN_140a39f20();
const BSFixedString& FUN_140a39f80();
const BSFixedString& FUN_140a39fe0();
const BSFixedString& FUN_140a3a040();
const BSFixedString& FUN_140a3a0a0();
const BSFixedString& FUN_140a3a100();
const BSFixedString& FUN_140a3a160();
const BSFixedString& FUN_140a3a1c0();
const BSFixedString& FUN_140a3a220();
const BSFixedString& FUN_140a3a280();
const BSFixedString& FUN_140a3a2e0();
const BSFixedString& FUN_140a3a340();
const BSFixedString& FUN_140a3a3a0();
const BSFixedString& FUN_140a3a400();
const BSFixedString& FUN_140a3a460();
const BSFixedString& FUN_140a3a4c0();
const BSFixedString& FUN_140a3a520();
const BSFixedString& FUN_140a3a580();
const BSFixedString& FUN_140a3a5e0();
const BSFixedString& FUN_140a3a640();
const BSFixedString& FUN_140a3a6a0();
const BSFixedString& FUN_140a3a880();
const BSFixedString& FUN_140a3a8e0();
const BSFixedString& FUN_140a3a940();
const BSFixedString& FUN_140a3a9a0();
const BSFixedString& FUN_140a3aa00();
const BSFixedString& FUN_140a3aa60();
const BSFixedString& FUN_140a3aac0();
const BSFixedString& FUN_140a3ab20();
const BSFixedString& FUN_140a3ab80();
const BSFixedString& FUN_140a3abe0();
const BSFixedString& FUN_140a3ac40();
const BSFixedString& FUN_140a3aca0();
const BSFixedString& FUN_140a3ad00();
const BSFixedString& FUN_140a3ad60();
const BSFixedString& FUN_140a3adc0();
const BSFixedString& FUN_140a3ae20();
const BSFixedString& FUN_140a3ae80();
const BSFixedString& FUN_140a3aee0();
const BSFixedString& FUN_140a3af40();
const BSFixedString& FUN_140a3afa0();
const BSFixedString& FUN_140a3b000();
const BSFixedString& FUN_140a3b060();
const BSFixedString& FUN_140a3b0c0();
const BSFixedString& FUN_140a3b120();
const BSFixedString& FUN_140a3b180();
const BSFixedString& FUN_140a3b1e0();
const BSFixedString& FUN_140a3b240();
const BSFixedString& FUN_140a3a700();
const BSFixedString& FUN_140a3a760();
const BSFixedString& FUN_140a3a7c0();
const BSFixedString& FUN_140a3a820();
const BSFixedString& FUN_140a3b540();
const BSFixedString& FUN_140a3b5a0();
const BSFixedString& FUN_140a3b600();
const BSFixedString& FUN_140a3b660();
const BSFixedString& FUN_140a3b6c0();
const BSFixedString& FUN_140a3b720();
const BSFixedString& FUN_140a3b780();
const BSFixedString& FUN_140a3b7e0();
const BSFixedString& FUN_140a3b840();
const BSFixedString& FUN_140a3b8a0();
const BSFixedString& FUN_140a3b960();
const BSFixedString& FUN_140a3b900();
const BSFixedString& FUN_140a3b2a0();
const BSFixedString& FUN_140a3b300();
const BSFixedString& FUN_140a3b360();
const BSFixedString& FUN_140a3b3c0();
const BSFixedString& FUN_140a3b420();
const BSFixedString& FUN_140a3b480();
const BSFixedString& FUN_140a3b4e0();

const BSFixedString& FUN_140a38b10(const MapMarker* marker)
{
    switch (marker->type) {
    case kCaveMarker: return FUN_140a398c0();
    case kCityMarker: return FUN_140a39920();
    case kDiamondCityMarker: return FUN_140a39980();
    case kEncampmentMarker: return FUN_140a399e0();
    case kFactoryMarker: return FUN_140a39a40();
    case kMonumentMarker: return FUN_140a39aa0();
    case kMetroMarker: return FUN_140a39b00();
    case kMilitaryBaseMarker: return FUN_140a39b60();
    case kLandmarkMarker: return FUN_140a39bc0();
    case kOfficeMarker: return FUN_140a39c20();
    case kTownRuinsMarker: return FUN_140a39c80();
    case kUrbanRuinsMarker: return FUN_140a39ce0();
    case kSancHillsMarker: return FUN_140a39d40();
    case kSettlementMarker: return FUN_140a39da0();
    case kSewerMarker: return FUN_140a39e00();
    case kVaultMarker: return FUN_140a39e60();
    case kAirfieldMarker: return FUN_140a39ec0();
    case kBunkerHillMarker: return FUN_140a39f20();
    case kCamperMarker: return FUN_140a39f80();
    case kCarMarker: return FUN_140a39fe0();
    case kChurchMarker: return FUN_140a3a040();
    case kCountryClubMarker: return FUN_140a3a0a0();
    case kCustomHouseMarker: return FUN_140a3a100();
    case kDriveInMarker: return FUN_140a3a160();
    case kElevatedHighwayMarker: return FUN_140a3a1c0();
    case kFaneuilHallMarker: return FUN_140a3a220();
    case kFarmMarker: return FUN_140a3a280();
    case kFillingStationMarker: return FUN_140a3a2e0();
    case kForestedMarker: return FUN_140a3a340();
    case kGoodneighborMarker: return FUN_140a3a3a0();
    case kGraveyardMarker: return FUN_140a3a400();
    case kHospitalMarker: return FUN_140a3a460();
    case kIndustrialDomeMarker: return FUN_140a3a4c0();
    case kIndustrialStacksMarker: return FUN_140a3a520();
    case kInstituteMarker: return FUN_140a3a580();
    case kIrishPrideMarker: return FUN_140a3a5e0();
    case kJunkyardMarker: return FUN_140a3a640();
    case kObservatoryMarker: return FUN_140a3a6a0();
    case kPierMarker: return FUN_140a3a880();
    case kPondLakeMarker: return FUN_140a3a8e0();
    case kQuarryMarker: return FUN_140a3a940();
    case kRadioactiveAreaMarker: return FUN_140a3a9a0();
    case kRadioTowerMarker: return FUN_140a3aa00();
    case kSalemMarker: return FUN_140a3aa60();
    case kSchoolMarker: return FUN_140a3aac0();
    case kShipwreckMarker: return FUN_140a3ab20();
    case kSubmarineMarker: return FUN_140a3ab80();
    case kSwanPondMarker: return FUN_140a3abe0();
    case kSynthHeadMarker: return FUN_140a3ac40();
    case kTownMarker: return FUN_140a3aca0();
    case kBoSMarker: return FUN_140a3ad00();
    case kBrownstoneMarker: return FUN_140a3ad60();
    case kBunkerMarker: return FUN_140a3adc0();
    case kCastleMarker: return FUN_140a3ae20();
    case kSkyscraperMarker: return FUN_140a3ae80();
    case kLibertaliaMarker: return FUN_140a3aee0();
    case kLowRiseMarker: return FUN_140a3af40();
    case kMinutemenMarker: return FUN_140a3afa0();
    case kPoliceStationMarker: return FUN_140a3b000();
    case kPrydwenMarker: return FUN_140a3b060();
    case kRailroadFactionMarker: return FUN_140a3b0c0();
    case kRailroadMarker: return FUN_140a3b120();
    case kSatelliteMarker: return FUN_140a3b180();
    case kSentinelMarker: return FUN_140a3b1e0();
    case kUSSConstitutionMarker: return FUN_140a3b240();
    case kDoorMarker:
    case kDoorMarkerAlternate: return FUN_140a3b2a0();
    case kQuestMarker:
    case kQuestMarkerAlternate: return FUN_140a3b300();
    case kPlayerSetMarker: return FUN_140a3b360();
    case kPlayerLocMarker: return FUN_140a3b3c0();
    case kPowerArmorLocMarker: return FUN_140a3b420();
    case kDogmeatMarker: return FUN_140a3b480();
    case kTeammateMarker: return FUN_140a3b4e0();
    case kMechanistMarker: return FUN_140a3a700();
    case kRaiderSettlementMarker: return FUN_140a3a760();
    case kVassalSettlementMarker: return FUN_140a3a7c0();
    case kPotentialVassalSettlementMarker: return FUN_140a3a820();
    case kBottlingPlantMarker: return FUN_140a3b540();
    case kGalacticMarker: return FUN_140a3b5a0();
    case kHubMarker: return FUN_140a3b600();
    case kKiddieKingdomeMarker: return FUN_140a3b660();
    case kMonorailMarker: return FUN_140a3b6c0();
    case kRidesMarker: return FUN_140a3b720();
    case kSafariMarker: return FUN_140a3b780();
    case kWildWestMarker: return FUN_140a3b7e0();
    case kPOIMarker: return FUN_140a3b840();
    case kDisciplesMarker: return FUN_140a3b8a0();
    case kPackMarker: return FUN_140a3b900();
    case kOperatorsMarker: return FUN_140a3b960();
    default:
        if (!(DAT_1458d0688 & 1)) {
            DAT_1458d0688 |= 1;
            FUN_141b42740(&DAT_1458d0680, DAT_142c4bb83);
            FUN_142936bcc(FUN_142b543f0);
        }
        return DAT_1458d0680;
    }
}
}   // namespace f4m_140a38b10
