// src/f4staging/f4blk_1400b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1400b8010
namespace f4m_1400b8010 {
struct MemoryManager;
struct LockData;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options) throw();

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

class ExtraLock : public BSExtraData
{
public:
    ~ExtraLock() throw();
    void FUN_1400b8010();

    LockData* lock;
};

inline ExtraLock::~ExtraLock() throw()
{
    LockData* data = lock;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, data, 0);
}

void ExtraLock::FUN_1400b8010()
{
    this->ExtraLock::~ExtraLock();
}
}   // namespace f4m_1400b8010

// @f4 0x1400b8080
namespace f4m_1400b8080 {
// src: PC_PDB_2019 0x1400b8080

// The lock levels a reference can be locked at, in the order the game's numeric lock values map onto them.
enum LOCK_LEVEL
{
	kLockLevel_Unlocked = 0,
	kLockLevel_VeryEasy = 1,
	kLockLevel_Easy = 2,
	kLockLevel_Average = 3,
	kLockLevel_Hard = 4,
	kLockLevel_VeryHard = 5,
	kLockLevel_Inaccessible = 6,
	kLockLevel_RequiresKey = 7,
	kLockLevel_Barred = 8
};

class TESKey;

// The lock state of one reference: its level code, the key that opens it, its flags and its lock value.
class REFR_LOCK
{
public:
	static LOCK_LEVEL NumericValueToEnum(int iValue);

	uint8_t		ucLevel;	// 0x00
	TESKey*		pKey;		// 0x08
	uint8_t		ucFlags;	// 0x10
	int32_t		iValue;		// 0x14
};

class BSExtraData
{
public:
	virtual ~BSExtraData();
	virtual bool CompareImpl(const BSExtraData& arCompare) const;

	BSExtraData*	pNext;		// 0x08
	uint16_t		usFlags;	// 0x10
	uint8_t			cEtype;		// 0x12
};

class ExtraLock : public BSExtraData
{
private:
	virtual bool CompareImpl(const BSExtraData& arCompare) const;
public:
	REFR_LOCK*		pLock;		// 0x18
};

// True when the two locks differ: their flags, their key, their level or their lock value.
bool ExtraLock::CompareImpl(const BSExtraData& arCompare) const
{
	REFR_LOCK* pOtherLock = ((const ExtraLock&)arCompare).pLock;
	REFR_LOCK* pThisLock = pLock;
	if (pThisLock->ucFlags != pOtherLock->ucFlags)
		return true;
	if (pThisLock->pKey != pOtherLock->pKey)
		return true;
	LOCK_LEVEL eThisLevel = REFR_LOCK::NumericValueToEnum(pThisLock->ucLevel);
	if (eThisLevel != REFR_LOCK::NumericValueToEnum(pOtherLock->ucLevel))
		return true;
	if (pThisLock->iValue != pOtherLock->iValue)
		return true;
	return false;
}
}   // namespace f4m_1400b8080

// @f4 0x1400b80f0
namespace f4m_1400b80f0 {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// The base and template a leveled actor was built from.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraLeveledCreature : public BSExtraData {
public:
    ExtraLeveledCreature();
    ~ExtraLeveledCreature();

    void* originalBase;
    uint8_t templates[0x68];
};

// src: modding community (Buffout 4 PDB)
ExtraLeveledCreature::ExtraLeveledCreature() : BSExtraData(0x2d), originalBase(0)
{
    memset(templates, 0, sizeof(templates));
}
}   // namespace f4m_1400b80f0

// @f4 0x1400b8140
namespace f4m_1400b8140 {
class ExtraTeleport  // src: RTTI ??_7ExtraTeleport@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraTeleport() {}
    ExtraTeleport() {}
};

ExtraTeleport* FUN_1400b8140(ExtraTeleport* self, uint64_t a)
{
    self->type = 0x2b;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraTeleport::ExtraTeleport();
    return self;
}
}   // namespace f4m_1400b8140

// @f4 0x1400b8200
namespace f4m_1400b8200 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

struct MapMarkerData;
extern bool FUN_1400e0660(const MapMarkerData* marker, const MapMarkerData* other);

class ExtraMapMarker : public BSExtraData
{
public:
    bool FUN_1400b8200(const BSExtraData& other) const;
private:
    MapMarkerData* mapMarkerData;
};

bool ExtraMapMarker::FUN_1400b8200(const BSExtraData& other) const
{
    return FUN_1400e0660(mapMarkerData, static_cast<const ExtraMapMarker&>(other).mapMarkerData);
}
}   // namespace f4m_1400b8200

// @f4 0x1400b8220
namespace f4m_1400b8220 {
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
    bool FUN_1400b8220(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_1400b8220(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400b8220

// @f4 0x1400b8240
namespace f4m_1400b8240 {
class ExtraMapMarker  // src: RTTI ??_7ExtraMapMarker@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraMapMarker() {}
    ExtraMapMarker() {}
};

ExtraMapMarker* FUN_1400b8240(ExtraMapMarker* self, uint64_t a)
{
    self->type = 0x2c;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraMapMarker::ExtraMapMarker();
    return self;
}
}   // namespace f4m_1400b8240

// @f4 0x1400b8300
namespace f4m_1400b8300 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

struct MapMarkerData;
extern bool FUN_1400de990(const MapMarkerData* marker, const MapMarkerData* other);

class ExtraMapMarker : public BSExtraData
{
public:
    bool FUN_1400b8300(const BSExtraData& other) const;
private:
    MapMarkerData* mapMarkerData;
};

bool ExtraMapMarker::FUN_1400b8300(const BSExtraData& other) const
{
    return FUN_1400de990(mapMarkerData, static_cast<const ExtraMapMarker&>(other).mapMarkerData);
}
}   // namespace f4m_1400b8300

// @f4 0x1400b8320
namespace f4m_1400b8320 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraAction : BSExtraData { unsigned char m18; char pad0[7]; void* m20; ExtraAction(); virtual ~ExtraAction(); };
ExtraAction::ExtraAction() : BSExtraData(0xd), m18(1), m20(0) {}
}   // namespace f4m_1400b8320

// @f4 0x1400b8350
namespace f4m_1400b8350 {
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
class ExtraAction : public BSExtraData
{
public:
    ExtraAction(uint8_t action);
    virtual ~ExtraAction();

    uint8_t action;   // 18
    void* actionRef;   // 20
};

ExtraAction::ExtraAction(uint8_t action) : BSExtraData(0xd), action(action), actionRef(0)
{}
}   // namespace f4m_1400b8350

// @f4 0x1400b8380
namespace f4m_1400b8380 {
class ExtraAction  // src: RTTI ??_7ExtraAction@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint8_t unk18;
    uint8_t unk19;
    uint16_t unk1a;
    uint32_t unk1c;
    uint64_t unk20;

    virtual ~ExtraAction() {}
    ExtraAction() {}
};

ExtraAction* FUN_1400b8380(ExtraAction* self, uint64_t a)
{
    self->type = 0xd;
    self->unk18 = 1;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraAction::ExtraAction();
    self->unk20 = a;
    return self;
}
}   // namespace f4m_1400b8380

// @f4 0x1400b83b0
namespace f4m_1400b83b0 {
class ExtraAction  // src: RTTI ??_7ExtraAction@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint8_t unk18;
    uint8_t unk19;
    uint16_t unk1a;
    uint32_t unk1c;
    uint64_t unk20;

    virtual ~ExtraAction() {}
    ExtraAction() {}
};

ExtraAction* FUN_1400b83b0(ExtraAction* self, uint8_t a, uint64_t b)
{
    self->type = 0xd;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraAction::ExtraAction();
    self->unk20 = b;
    return self;
}
}   // namespace f4m_1400b83b0

// @f4 0x1400b83e0
namespace f4m_1400b83e0 {
// Compares this extra data with another of the same type: true when they differ.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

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

// src: RTTI (ExtraAction)
class ExtraAction : public BSExtraData
{
public:
    bool CompareImpl(const BSExtraData& compare) const;   // src: CommonLibF4 BSExtraData.h (BSExtraData slot 01; vtable from the f4decomp symbol map)

    uint8_t unknown018;   // 18
};

bool ExtraAction::CompareImpl(const BSExtraData& compare) const
{
    return static_cast<const ExtraAction&>(compare).unknown018 != unknown018;
}
}   // namespace f4m_1400b83e0

// @f4 0x1400b8400
namespace f4m_1400b8400 {
class BGSLocation;

struct TESObjectREFR {
    char _pad[0xc0];
    uint32_t vC0;
    uint32_t vC4;
    uint32_t vC8;
    char _pad2[4];
    uint32_t vD0;
    uint32_t vD4;
    uint32_t vD8;
    BGSLocation* GetCurrentLocation() const;
};

struct ExtraStartingPositionBase {
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    ExtraStartingPositionBase() {
        unk12 = 0x0e;
        unk08 = 0;
        unk10 = 0;
    }
};

class ExtraStartingPosition : public ExtraStartingPositionBase {
public:
    uint32_t field18;
    uint32_t field1c;
    uint32_t field20;
    uint32_t field24;
    uint32_t field28;
    uint32_t field2c;
    void* location;
    ExtraStartingPosition(TESObjectREFR* refr);
    virtual ~ExtraStartingPosition() {}
};

// src: PDB 1.10.155
ExtraStartingPosition::ExtraStartingPosition(TESObjectREFR* refr) {
    field18 = refr->vD0;
    field1c = refr->vD4;
    field20 = refr->vD8;
    field24 = refr->vC0;
    field28 = refr->vC4;
    field2c = refr->vC8;
    location = refr->GetCurrentLocation();
    return;
}
}   // namespace f4m_1400b8400

// @f4 0x1400b8480
namespace f4m_1400b8480 {
extern "C" int __cdecl memcmp(const void*, const void*, size_t);

// Position and rotation of the starting placement.
struct Placement_1400b8480
{
    float x, y, z;
    float rx, ry, rz;
};

// ExtraStartingPosition (owner of this virtual, slot 1 = IsNotEqual)
struct StartingPosition_1400b8480
{
    char reserved1[24];
    Placement_1400b8480 pos;
    void* location;
};

bool FUN_1400b8480(const StartingPosition_1400b8480& self, const StartingPosition_1400b8480& rhs)
{
    return rhs.location != self.location || memcmp(&self.pos, &rhs.pos, sizeof(self.pos)) != 0;
}
}   // namespace f4m_1400b8480

// @f4 0x1400b84c0
namespace f4m_1400b84c0 {
bool FUN_1400b84c0(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400b84c0

// @f4 0x1400b84d0
namespace f4m_1400b84d0 {
extern "C" void FUN_1401317f0(void* reader, void* buffer, uint32_t size);

// src: reasoned name
void ReadRecordFields(void* record, void* reader)
{
    uint32_t fields[3];
    fields[0] = 0;
    fields[1] = 0;
    reinterpret_cast<uint8_t*>(fields)[8] = 0;

    FUN_1401317f0(reader, fields, sizeof(fields));

    uint8_t* destination = static_cast<uint8_t*>(record);
    *reinterpret_cast<uint64_t*>(destination + 0x18) = fields[0];
    *reinterpret_cast<uint32_t*>(destination + 0x20) = fields[1];
    destination[0x24] = reinterpret_cast<const uint8_t*>(fields)[8];
}
}   // namespace f4m_1400b84d0

// @f4 0x1400b8520
namespace f4m_1400b8520 {
struct TESObjectREFR;

// src: PDB 1.10.155 (TESForm virtual table layout)
struct TESForm;

struct TESFormVtbl
{
	void* slot0_50[51];
	TESObjectREFR* (*IsReference_2)(TESForm*); // slot 51 -> 0x198
};

// src: PDB 1.10.155
struct TESForm
{
	TESFormVtbl* vtable;
	unsigned char pad0[0xC];
	unsigned int iFormID; // 0x14
};

// src: PDB 1.10.155
struct OWNERSHIP_DATA
{
	TESForm* pOwner;
	unsigned int uiRefOwnerID;
};

// src: PDB 1.10.155
struct ExtraOwnership
{
	unsigned char base[0x18];
	OWNERSHIP_DATA Data; // 0x18
};

// src: PDB 1.10.155 ExtraOwnership::SetOwner
void FUN_1400b8520(ExtraOwnership* apThis, TESForm* apOwner)
{
	if (apOwner != nullptr && apOwner->vtable->IsReference_2(apOwner) != nullptr)
	{
		apThis->Data.pOwner = nullptr;
		apThis->Data.uiRefOwnerID = apOwner->iFormID;
	}
	else
	{
		apThis->Data.pOwner = apOwner;
		apThis->Data.uiRefOwnerID = 0;
	}
}
}   // namespace f4m_1400b8520

// @f4 0x1400b8580
namespace f4m_1400b8580 {
struct Object
{
	char pad00[0x18];
	unsigned __int64 uiValue;
	int iCount;
};

void FUN_1400b8580(Object* apThis, unsigned int auiValue)
{
	apThis->iCount = 0;
	apThis->uiValue = auiValue;
}
}   // namespace f4m_1400b8580

// @f4 0x1400b85a0
namespace f4m_1400b85a0 {
struct ExtraCmp85A0
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

bool FUN_1400b85a0(const ExtraCmp85A0* a, const ExtraCmp85A0* b)
{
    return b->unk18 != a->unk18 || b->unk20 != a->unk20 || b->unk24 != a->unk24;
}
}   // namespace f4m_1400b85a0

// @f4 0x1400b85d0
namespace f4m_1400b85d0 {
class ExtraLockList  // src: RTTI ??_7ExtraLockList@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraLockList() {}
    ExtraLockList() {}
};

ExtraLockList* FUN_1400b85d0(ExtraLockList* self, uint64_t a)
{
    self->type = 0xa3;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraLockList::ExtraLockList();
    return self;
}
}   // namespace f4m_1400b85d0

// @f4 0x1400b8600
namespace f4m_1400b8600 {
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
    bool FUN_1400b8600(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_1400b8600(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400b8600

// @f4 0x1400b8620
namespace f4m_1400b8620 {
class ExtraGlobal  // src: RTTI ??_7ExtraGlobal@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraGlobal() {}
    ExtraGlobal() {}
};

ExtraGlobal* FUN_1400b8620(ExtraGlobal* self, uint64_t a)
{
    self->type = 0x22;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraGlobal::ExtraGlobal();
    return self;
}
}   // namespace f4m_1400b8620

// @f4 0x1400b8650
namespace f4m_1400b8650 {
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
    bool FUN_1400b8650(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_1400b8650(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400b8650

// @f4 0x1400b8670
namespace f4m_1400b8670 {
class ExtraRank  // src: RTTI ??_7ExtraRank@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint32_t unk18;

    virtual ~ExtraRank() {}
    ExtraRank() {}
};

ExtraRank* FUN_1400b8670(ExtraRank* self, uint32_t a)
{
    self->type = 0x23;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraRank::ExtraRank();
    return self;
}
}   // namespace f4m_1400b8670

// @f4 0x1400b86a0
namespace f4m_1400b86a0 {
bool FUN_1400b86a0(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400b86a0

// @f4 0x1400b86b0
namespace f4m_1400b86b0 {
class ExtraCount  // src: RTTI ??_7ExtraCount@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;

    virtual ~ExtraCount() {}
    ExtraCount() {}
};

ExtraCount* FUN_1400b86b0(ExtraCount* self, uint16_t a)
{
    self->type = 0x24;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCount::ExtraCount();
    return self;
}
}   // namespace f4m_1400b86b0

// @f4 0x1400b86e0
namespace f4m_1400b86e0 {
// Compares this extra data with another of the same type: true when they differ.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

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

// src: RTTI (ExtraCount)
class ExtraCount : public BSExtraData
{
public:
    bool CompareImpl(const BSExtraData& compare) const;   // src: CommonLibF4 BSExtraData.h (BSExtraData slot 01; vtable from the f4decomp symbol map)

    uint16_t count;   // 18 (our word)
};

bool ExtraCount::CompareImpl(const BSExtraData& compare) const
{
    return static_cast<const ExtraCount&>(compare).count != count;
}
}   // namespace f4m_1400b86e0

// @f4 0x1400b8700
namespace f4m_1400b8700 {
class ExtraGhost  // src: RTTI ??_7ExtraGhost@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint8_t unk18;

    virtual ~ExtraGhost() {}
    ExtraGhost() {}
};

ExtraGhost* FUN_1400b8700(ExtraGhost* self)
{
    self->type = 0x1f;
    self->unk18 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraGhost::ExtraGhost();
    return self;
}
}   // namespace f4m_1400b8700

// @f4 0x1400b8730
namespace f4m_1400b8730 {
class ExtraGhost  // src: RTTI ??_7ExtraGhost@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint8_t unk18;

    virtual ~ExtraGhost() {}
    ExtraGhost() {}
};

ExtraGhost* FUN_1400b8730(ExtraGhost* self, uint8_t a)
{
    self->type = 0x1f;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraGhost::ExtraGhost();
    return self;
}
}   // namespace f4m_1400b8730

// @f4 0x1400b8760
namespace f4m_1400b8760 {
class ExtraShouldWear  // src: RTTI ??_7ExtraShouldWear@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;

    virtual ~ExtraShouldWear() {}
    ExtraShouldWear() {}
};

ExtraShouldWear* FUN_1400b8760(ExtraShouldWear* self)
{
    self->type = 0x96;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraShouldWear::ExtraShouldWear();
    return self;
}
}   // namespace f4m_1400b8760

// @f4 0x1400b8790
namespace f4m_1400b8790 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400b8790(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400b8790

// @f4 0x1400b87b0
namespace f4m_1400b87b0 {
class ExtraCannotWear  // src: RTTI ??_7ExtraCannotWear@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;

    virtual ~ExtraCannotWear() {}
    ExtraCannotWear() {}
};

ExtraCannotWear* FUN_1400b87b0(ExtraCannotWear* self)
{
    self->type = 0x3d;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCannotWear::ExtraCannotWear();
    return self;
}
}   // namespace f4m_1400b87b0

// @f4 0x1400b87e0
namespace f4m_1400b87e0 {
// src: RTTI (class ExtraHealth, type descriptor ??_R0?AVExtraHealth@@@8); method name reasoned from the class.
// Vtable of ExtraHealth, bound by address.
extern char DAT_142c521e8[];

struct ExtraHealth {
    void*    vtable;     // 0x00
    uint64_t unk08;      // 0x08
    uint16_t unk10;      // 0x10
    uint8_t  typeTag;    // 0x12
    uint8_t  unk13;      // 0x13
    uint32_t unk14;      // 0x14
    float    health;     // 0x18

    ExtraHealth* Init(float value);
};

ExtraHealth* ExtraHealth::Init(float value) {
    this->health = value;
    this->typeTag = 0x25;
    this->unk08 = 0;
    this->unk10 = 0;
    this->vtable = DAT_142c521e8;
    return this;
}
}   // namespace f4m_1400b87e0

// @f4 0x1400b8830
namespace f4m_1400b8830 {
class ExtraTimeLeft  // src: RTTI ??_7ExtraTimeLeft@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    float unk18;

    virtual ~ExtraTimeLeft() {}
    ExtraTimeLeft() {}
};

ExtraTimeLeft* FUN_1400b8830(ExtraTimeLeft* self, float a)
{
    self->unk18 = a;
    self->type = 0x27;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraTimeLeft::ExtraTimeLeft();
    return self;
}
}   // namespace f4m_1400b8830

// @f4 0x1400b8880
namespace f4m_1400b8880 {
struct ExtraCharge {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    float unk18;

    ExtraCharge() {}
};

ExtraCharge* FUN_1400b8880(ExtraCharge* self, float f) {
    self->unk18 = f;
    self->type12 = 0x28;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCharge::ExtraCharge();
    return self;
}
}   // namespace f4m_1400b8880

// @f4 0x1400b88d0
namespace f4m_1400b88d0 {
struct ExtraSoul {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint8_t unk18;

    ExtraSoul() {}
};

ExtraSoul* FUN_1400b88d0(ExtraSoul* self, uint8_t v) {
    self->type12 = 0x9c;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraSoul::ExtraSoul();
    return self;
}
}   // namespace f4m_1400b88d0

// @f4 0x1400b8900
namespace f4m_1400b8900 {
// The object whose byte at +0x18 is compared.  src: reasoned name
struct TaggedA {
    char pad00[0x18];
    uint8_t m_ucTag;   // +0x18
};

// The other object whose byte at +0x18 is compared.  src: reasoned name
struct TaggedB {
    char pad00[0x18];
    uint8_t m_ucTag;   // +0x18
};

// Reports whether the two tags differ.  src: reasoned name
bool FUN_1400b8900(TaggedA* pLeft, TaggedB* pRight)
{
    return pRight->m_ucTag != pLeft->m_ucTag;
}
}   // namespace f4m_1400b8900

// @f4 0x1400b8940
namespace f4m_1400b8940 {
struct Record_1400b8940
{
    unsigned __int64 field00, field08, field10;
    unsigned char value;
};

// src: reasoned - compares the records' byte values for inequality.
bool RecordBytesDiffer(const Record_1400b8940* left, const Record_1400b8940* right)
{
    return right->value != left->value;
}
}   // namespace f4m_1400b8940

// @f4 0x1400b8960
namespace f4m_1400b8960 {
struct ExtraSeed {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint8_t unk18;

    ExtraSeed() {}
};

ExtraSeed* FUN_1400b8960(ExtraSeed* self, uint8_t v) {
    self->type12 = 0x30;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraSeed::ExtraSeed();
    return self;
}
}   // namespace f4m_1400b8960

// @f4 0x1400b8990
namespace f4m_1400b8990 {
struct Record_1400b8990
{
    unsigned __int64 field00, field08, field10;
    unsigned char value;
};

// src: reasoned - compares the records' byte values for inequality.
bool RecordBytesDiffer_1400b8990(const Record_1400b8990* left, const Record_1400b8990* right)
{
    return right->value != left->value;
}
}   // namespace f4m_1400b8990

// @f4 0x1400b89b0
namespace f4m_1400b89b0 {
struct ExtraPackageStartLocation {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];

    ExtraPackageStartLocation() {}
};

ExtraPackageStartLocation* FUN_1400b89b0(ExtraPackageStartLocation* self) {
    self->type12 = 0x18;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraPackageStartLocation::ExtraPackageStartLocation();
    return self;
}
}   // namespace f4m_1400b89b0

// @f4 0x1400b89e0
namespace f4m_1400b89e0 {
struct ExtraPackageStartLocation {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    void* unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    float unk2c;

    ExtraPackageStartLocation() {}
};

ExtraPackageStartLocation* FUN_1400b89e0(ExtraPackageStartLocation* self, void* a2, void* a3, uint32_t* a4, float a5) {
    self->type12 = 0x18;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraPackageStartLocation::ExtraPackageStartLocation();
    self->unk18 = a2 ? a2 : a3;
    self->unk20 = a4[0];
    self->unk24 = a4[1];
    self->unk28 = a4[2];
    self->unk2c = a5;
    return self;
}
}   // namespace f4m_1400b89e0

// @f4 0x1400b8a30
namespace f4m_1400b8a30 {
class TESForm;

// Where a package starts: a location form, a position and an angle.
struct PackageStartLocation {
    TESForm* location;
    NiPoint3 position;
    float angle;
};

// Extra data holding where a package starts.  src: RTTI
class ExtraPackageStartLocation {
public:
    bool FUN_1400b8a30(const ExtraPackageStartLocation& other) const;

    void* vtable;
    void* next;
    uint64_t unk10;
    PackageStartLocation start;
};

// True when the two extras hold a different start location.
bool ExtraPackageStartLocation::FUN_1400b8a30(const ExtraPackageStartLocation& other) const {
    return memcmp(&start, &other.start, sizeof(start)) != 0;
}
}   // namespace f4m_1400b8a30

// @f4 0x1400b8a60
namespace f4m_1400b8a60 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class ExtraReferenceHandles : public BSExtraData
{
public:
    bool FUN_1400b8a60(const BSExtraData& other) const;
private:
    uint32_t originalRef;
    uint32_t containerRef;
};

bool ExtraReferenceHandles::FUN_1400b8a60(const BSExtraData& other) const
{
    const ExtraReferenceHandles& handles = static_cast<const ExtraReferenceHandles&>(other);
    return handles.originalRef != originalRef || handles.containerRef != containerRef;
}
}   // namespace f4m_1400b8a60

// @f4 0x1400b8a80
namespace f4m_1400b8a80 {
struct ExtraMasterFileCell {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraMasterFileCell() {}
};

ExtraMasterFileCell* FUN_1400b8a80(ExtraMasterFileCell* self, uint64_t v) {
    self->type12 = 0x33;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraMasterFileCell::ExtraMasterFileCell();
    return self;
}
}   // namespace f4m_1400b8a80

// @f4 0x1400b8ab0
namespace f4m_1400b8ab0 {
struct ExtraLocation {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraLocation() {}
};

ExtraLocation* FUN_1400b8ab0(ExtraLocation* self, uint64_t v) {
    self->type12 = 0x89;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraLocation::ExtraLocation();
    return self;
}
}   // namespace f4m_1400b8ab0

// @f4 0x1400b8ae0
namespace f4m_1400b8ae0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSLocation;

class ExtraLocation : public BSExtraData
{
public:
    bool FUN_1400b8ae0(const BSExtraData& other) const;
private:
    BGSLocation* location;
};

bool ExtraLocation::FUN_1400b8ae0(const BSExtraData& other) const
{
    return static_cast<const ExtraLocation&>(other).location != location;
}
}   // namespace f4m_1400b8ae0

// @f4 0x1400b8b00
namespace f4m_1400b8b00 {
struct ExtraMasterLocation {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraMasterLocation() {}
};

ExtraMasterLocation* FUN_1400b8b00(ExtraMasterLocation* self, uint64_t v) {
    self->type12 = 0x8a;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraMasterLocation::ExtraMasterLocation();
    return self;
}
}   // namespace f4m_1400b8b00

// @f4 0x1400b8b30
namespace f4m_1400b8b30 {
extern "C" uint32_t DAT_1438cce04;

struct ExtraPackage {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint16_t unk28;
    uint8_t unk2a;

    ExtraPackage() {}
};

ExtraPackage* FUN_1400b8b30(ExtraPackage* self) {
    self->type12 = 0x19;
    self->ExtraPackage::ExtraPackage();
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0xffffffff;
    self->unk24 = DAT_1438cce04;
    self->unk28 = 0;
    self->unk2a = 0;
    return self;
}
}   // namespace f4m_1400b8b30

// @f4 0x1400b8b70
namespace f4m_1400b8b70 {
// A package attached to a reference as extra data.  The class names, the extra-data type value
// (0x19) and the base vtable come from the executable's RTTI and vtables.  src: RTTI
class TESPackage;

class BSExtraData
{
public:
    BSExtraData(uint8_t a_type) : next(0), unk10(0), type(a_type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 0x08
    uint16_t unk10;      // 0x10
    uint8_t type;        // 0x12
};

// The four-byte tag an ExtraPackage carries; a package that receives no tag starts with a zeroed one.
class PackageTag
{
public:
    PackageTag() : value(0) {}

    int32_t value;
};

class ExtraPackage : public BSExtraData
{
public:
    ExtraPackage(TESPackage* package, int32_t value, const PackageTag* tag, bool flagA, bool flagB, bool flagC);

    TESPackage* m_package;   // 0x18
    int32_t m_value;         // 0x20
    PackageTag m_tag;        // 0x24
    bool m_flagA;            // 0x28
    bool m_flagB;            // 0x29
    bool m_flagC;            // 0x2a
};

ExtraPackage::ExtraPackage(TESPackage* package, int32_t value, const PackageTag* tag, bool flagA, bool flagB, bool flagC)
    : BSExtraData(0x19)
{
    m_package = package;
    m_value = value;
    m_tag = *tag;
    m_flagA = flagA;
    m_flagB = flagB;
    m_flagC = flagC;
}
}   // namespace f4m_1400b8b70

// @f4 0x1400b8bc0
namespace f4m_1400b8bc0 {
struct ExtraTresPassPackage {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraTresPassPackage() {}
};

ExtraTresPassPackage* FUN_1400b8bc0(ExtraTresPassPackage* self, uint64_t v) {
    self->type12 = 0x1a;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraTresPassPackage::ExtraTresPassPackage();
    return self;
}
}   // namespace f4m_1400b8bc0

// @f4 0x1400b8bf0
namespace f4m_1400b8bf0 {
struct TrespassPackage
{
    virtual ~TrespassPackage();
};

struct ExtraTrespassPackage
{
    const void* const* vtable;
    ExtraTrespassPackage* next;
    uint8_t type;
    uint32_t flags;
    TrespassPackage* package;
};

extern const void* DAT_142c522e8;
extern const void* DAT_142c4bdf0;

void FUN_140717d00(TrespassPackage* package, bool terminate);

void FUN_1400b8bf0(ExtraTrespassPackage* extra)
{
    extra->vtable = &DAT_142c522e8;
    if (extra->package)
    {
        FUN_140717d00(extra->package, true);
        delete extra->package;
    }
    extra->vtable = &DAT_142c4bdf0;
}
}   // namespace f4m_1400b8bf0

// @f4 0x1400b8c40
namespace f4m_1400b8c40 {
struct Object;
struct Result1;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	unsigned char u12;
	char pad13[0x5];
	Result1* p18;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c53330[];
void FUN_141b0f450(void*, void*);

Object* FUN_1400b8c40(Object* apThis)
{
	apThis->u12 = 0x34;
	apThis->pVtable = DAT_142c53330;
	apThis->u8 = 0;
	apThis->u10 = 0;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u0 = 0;
	r1->u8 = 0;
	apThis->p18 = r1;
	return apThis;
	}
	apThis->p18 = 0;
	return apThis;
}
}   // namespace f4m_1400b8c40

// @f4 0x1400b8cd0
namespace f4m_1400b8cd0 {
struct MemoryManager;
struct CrimeList;

struct ExtraPlayerCrimeList
{
    const void* vtable;
    void* nextExtra;
    uint8_t extraType;
    uint32_t flags;
    CrimeList* crimes;
};

extern const void* DAT_142c53330[];
extern const void* DAT_142c4bdf0[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1400aa840(CrimeList* list);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

void FUN_1400b8cd0(ExtraPlayerCrimeList* extra)
{
    extra->vtable = DAT_142c53330;
    CrimeList* crimes = extra->crimes;
    if (crimes)
    {
        FUN_1400aa840(crimes);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, crimes, false);
    }
    extra->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400b8cd0

// @f4 0x1400b8d60
namespace f4m_1400b8d60 {
struct Crime;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateCrimeNode(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct CrimeNode
{
    Crime* crime;
    CrimeNode* next;

    CrimeNode(Crime* value = nullptr) : crime(value), next(nullptr) {}

};

extern const void* DAT_142c53330[];

struct ExtraPlayerCrimeList
{
    const void** vtable;
    ExtraPlayerCrimeList* next;
    uint16_t flags;
    uint8_t type;
    CrimeNode* crimes;
};

ExtraPlayerCrimeList* FUN_1400b8d60(ExtraPlayerCrimeList* extra, Crime* crime)
{
    extra->type = 0x34;
    extra->vtable = DAT_142c53330;
    extra->next = nullptr;
    extra->flags = 0;

    void* storage = AllocateCrimeNode(sizeof(CrimeNode));
    extra->crimes = storage ? new (storage) CrimeNode : nullptr;
    if (crime)
    {
        CrimeNode* head = extra->crimes;
        if (head->crime)
        {
            void* followingStorage = AllocateCrimeNode(sizeof(CrimeNode));
            CrimeNode* following = followingStorage ? new (followingStorage) CrimeNode(head->crime) : nullptr;
            following->next = head->next;
            head->next = following;
        }
        head->crime = crime;
    }
    return extra;
}
}   // namespace f4m_1400b8d60

// @f4 0x1400b8e60
namespace f4m_1400b8e60 {
struct ExtraLeveledItem {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint32_t unk18;

    ExtraLeveledItem() {}
};

ExtraLeveledItem* FUN_1400b8e60(ExtraLeveledItem* self, uint32_t v) {
    self->type12 = 0x2e;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraLeveledItem::ExtraLeveledItem();
    return self;
}
}   // namespace f4m_1400b8e60

// @f4 0x1400b8e90
namespace f4m_1400b8e90 {
// src: RTTI
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(nullptr), unk10(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
};

// The outfit item an actor wears.  src: RTTI
class ExtraOutfitItem : public BSExtraData {
public:
    ExtraOutfitItem(uint32_t item);
    virtual ~ExtraOutfitItem();

    uint32_t item;
};

ExtraOutfitItem::ExtraOutfitItem(uint32_t item) : BSExtraData(0x8E), item(item)
{
}
}   // namespace f4m_1400b8e90

// @f4 0x1400b8ec0
namespace f4m_1400b8ec0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraPersistentCell : BSExtraData { void* m18; ExtraPersistentCell(); virtual ~ExtraPersistentCell(); };
ExtraPersistentCell::ExtraPersistentCell() : BSExtraData(0xb), m18(0) {}
}   // namespace f4m_1400b8ec0

// @f4 0x1400b8ef0
namespace f4m_1400b8ef0 {
struct ExtraPersistentCell {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraPersistentCell() {}
};

ExtraPersistentCell* FUN_1400b8ef0(ExtraPersistentCell* self, uint64_t v) {
    self->type12 = 0xb;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraPersistentCell::ExtraPersistentCell();
    return self;
}
}   // namespace f4m_1400b8ef0

// @f4 0x1400b8f20
namespace f4m_1400b8f20 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400b8f20(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400b8f20

// @f4 0x1400b8f40
namespace f4m_1400b8f40 {
// src: RTTI ??_7ExtraRagDollData@@6B@
class BSExtraData {
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    virtual ~BSExtraData() {}
    BSExtraData(uint64_t z) : unk08(z), unk10(0) {}
};

class ExtraRagDollData : public BSExtraData {
public:
    uint64_t unk18;
    ExtraRagDollData() : BSExtraData(0) { unk18 = 0; }
};

ExtraRagDollData* FUN_1400b8f40(ExtraRagDollData* self) {
    self->type12 = 0x14;
    self->ExtraRagDollData::ExtraRagDollData();
    return self;
}
}   // namespace f4m_1400b8f40
