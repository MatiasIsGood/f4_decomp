// src/f4staging/f4blk_140a30000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x140a3b000
namespace f4m_140a3b000 {
extern int DAT_145a61988;
extern unsigned char DAT_145a61980[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9250();

void* FUN_140a3b000()
{
    if ((DAT_145a61988 & 1) == 0)
    {
        DAT_145a61988 = DAT_145a61988 | 1;
        FUN_141b42740(DAT_145a61980, "PoliceStationMarker");
        FUN_142936bcc(FUN_142bc9250);
    }
    return DAT_145a61980;
}
}   // namespace f4m_140a3b000

// @f4 0x140a3b060
namespace f4m_140a3b060 {
extern int DAT_145a61998;
extern unsigned char DAT_145a61990[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9290();

void* FUN_140a3b060()
{
    if ((DAT_145a61998 & 1) == 0)
    {
        DAT_145a61998 = DAT_145a61998 | 1;
        FUN_141b42740(DAT_145a61990, "PrydwenMarker");
        FUN_142936bcc(FUN_142bc9290);
    }
    return DAT_145a61990;
}
}   // namespace f4m_140a3b060

// @f4 0x140a3b0c0
namespace f4m_140a3b0c0 {
extern int DAT_145a619a8;
extern unsigned char DAT_145a619a0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9310();

void* FUN_140a3b0c0()
{
    if ((DAT_145a619a8 & 1) == 0)
    {
        DAT_145a619a8 = DAT_145a619a8 | 1;
        FUN_141b42740(DAT_145a619a0, "RailroadFactionMarker");
        FUN_142936bcc(FUN_142bc9310);
    }
    return DAT_145a619a0;
}
}   // namespace f4m_140a3b0c0

// @f4 0x140a3b120
namespace f4m_140a3b120 {
extern int DAT_145a619b8;
extern unsigned char DAT_145a619b0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9320();

void* FUN_140a3b120()
{
    if ((DAT_145a619b8 & 1) == 0)
    {
        DAT_145a619b8 = DAT_145a619b8 | 1;
        FUN_141b42740(DAT_145a619b0, "RailroadMarker");
        FUN_142936bcc(FUN_142bc9320);
    }
    return DAT_145a619b0;
}
}   // namespace f4m_140a3b120

// @f4 0x140a3b180
namespace f4m_140a3b180 {
extern int DAT_145a619c8;
extern unsigned char DAT_145a619c0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9380();

void* FUN_140a3b180()
{
    if ((DAT_145a619c8 & 1) == 0)
    {
        DAT_145a619c8 = DAT_145a619c8 | 1;
        FUN_141b42740(DAT_145a619c0, "SatelliteMarker");
        FUN_142936bcc(FUN_142bc9380);
    }
    return DAT_145a619c0;
}
}   // namespace f4m_140a3b180

// @f4 0x140a3b1e0
namespace f4m_140a3b1e0 {
extern int DAT_145a619d8;
extern unsigned char DAT_145a619d0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc93a0();

void* FUN_140a3b1e0()
{
    if ((DAT_145a619d8 & 1) == 0)
    {
        DAT_145a619d8 = DAT_145a619d8 | 1;
        FUN_141b42740(DAT_145a619d0, "SentinelMarker");
        FUN_142936bcc(FUN_142bc93a0);
    }
    return DAT_145a619d0;
}
}   // namespace f4m_140a3b1e0

// @f4 0x140a3b240
namespace f4m_140a3b240 {
extern int DAT_145a619e8;
extern unsigned char DAT_145a619e0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9460();

void* FUN_140a3b240()
{
    if ((DAT_145a619e8 & 1) == 0)
    {
        DAT_145a619e8 = DAT_145a619e8 | 1;
        FUN_141b42740(DAT_145a619e0, "USSConstitutionMarker");
        FUN_142936bcc(FUN_142bc9460);
    }
    return DAT_145a619e0;
}
}   // namespace f4m_140a3b240

// @f4 0x140a3b2a0
namespace f4m_140a3b2a0 {
extern int DAT_145a619f8;
extern unsigned char DAT_145a619f0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8fa0();

void* FUN_140a3b2a0()
{
    if ((DAT_145a619f8 & 1) == 0)
    {
        DAT_145a619f8 = DAT_145a619f8 | 1;
        FUN_141b42740(DAT_145a619f0, "DoorMarker");
        FUN_142936bcc(FUN_142bc8fa0);
    }
    return DAT_145a619f0;
}
}   // namespace f4m_140a3b2a0

// @f4 0x140a3b300
namespace f4m_140a3b300 {
extern int DAT_145a61a08;
extern unsigned char DAT_145a61a00[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc92c0();

void* FUN_140a3b300()
{
    if ((DAT_145a61a08 & 1) == 0)
    {
        DAT_145a61a08 = DAT_145a61a08 | 1;
        FUN_141b42740(DAT_145a61a00, "QuestMarker");
        FUN_142936bcc(FUN_142bc92c0);
    }
    return DAT_145a61a00;
}
}   // namespace f4m_140a3b300

// @f4 0x140a3b360
namespace f4m_140a3b360 {
extern int DAT_145a61a18;
extern unsigned char DAT_145a61a10[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9230();

void* FUN_140a3b360()
{
    if ((DAT_145a61a18 & 1) == 0)
    {
        DAT_145a61a18 = DAT_145a61a18 | 1;
        FUN_141b42740(DAT_145a61a10, "PlayerSetMarker");
        FUN_142936bcc(FUN_142bc9230);
    }
    return DAT_145a61a10;
}
}   // namespace f4m_140a3b360

// @f4 0x140a3b3c0
namespace f4m_140a3b3c0 {
extern int DAT_145a61a28;
extern unsigned char DAT_145a61a20[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9220();

void* FUN_140a3b3c0()
{
    if ((DAT_145a61a28 & 1) == 0)
    {
        DAT_145a61a28 = DAT_145a61a28 | 1;
        FUN_141b42740(DAT_145a61a20, "PlayerLocMarker");
        FUN_142936bcc(FUN_142bc9220);
    }
    return DAT_145a61a20;
}
}   // namespace f4m_140a3b3c0

// @f4 0x140a3b420
namespace f4m_140a3b420 {
extern int DAT_145a61a38;
extern unsigned char DAT_145a61a30[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9280();

void* FUN_140a3b420()
{
    if ((DAT_145a61a38 & 1) == 0)
    {
        DAT_145a61a38 = DAT_145a61a38 | 1;
        FUN_141b42740(DAT_145a61a30, "PowerArmorLocMarker");
        FUN_142936bcc(FUN_142bc9280);
    }
    return DAT_145a61a30;
}
}   // namespace f4m_140a3b420

// @f4 0x140a3b480
namespace f4m_140a3b480 {
extern int DAT_145a61a48;
extern unsigned char DAT_145a61a40[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8f90();

void* FUN_140a3b480()
{
    if ((DAT_145a61a48 & 1) == 0)
    {
        DAT_145a61a48 = DAT_145a61a48 | 1;
        FUN_141b42740(DAT_145a61a40, "DogmeatMarker");
        FUN_142936bcc(FUN_142bc8f90);
    }
    return DAT_145a61a40;
}
}   // namespace f4m_140a3b480

// @f4 0x140a3b4e0
namespace f4m_140a3b4e0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145a61a58;
extern FixedString DAT_145a61a50;

void FUN_141b42740(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bc9430();

// The "TeammateMarker" name, built on first use and released at exit.
const FixedString* FUN_140a3b4e0()
{
    if (!(DAT_145a61a58 & 1))
    {
        DAT_145a61a58 |= 1;
        FUN_141b42740(&DAT_145a61a50, "TeammateMarker");
        FUN_142936bcc(DAT_142bc9430);
    }
    return &DAT_145a61a50;
}
}   // namespace f4m_140a3b4e0

// @f4 0x140a3b540
namespace f4m_140a3b540 {
extern int DAT_145a61a68;
extern unsigned char DAT_145a61a60[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8e90();

void* FUN_140a3b540()
{
    if ((DAT_145a61a68 & 1) == 0)
    {
        DAT_145a61a68 = DAT_145a61a68 | 1;
        FUN_141b42740(DAT_145a61a60, "BottlingPlantMarker");
        FUN_142936bcc(FUN_142bc8e90);
    }
    return DAT_145a61a60;
}
}   // namespace f4m_140a3b540

// @f4 0x140a3b5a0
namespace f4m_140a3b5a0 {
extern int DAT_145a61a78;
extern unsigned char DAT_145a61a70[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9060();

void* FUN_140a3b5a0()
{
    if ((DAT_145a61a78 & 1) == 0)
    {
        DAT_145a61a78 = DAT_145a61a78 | 1;
        FUN_141b42740(DAT_145a61a70, "GalacticMarker");
        FUN_142936bcc(FUN_142bc9060);
    }
    return DAT_145a61a70;
}
}   // namespace f4m_140a3b5a0

// @f4 0x140a3b600
namespace f4m_140a3b600 {
extern int DAT_145a61a88;
extern unsigned char DAT_145a61a80[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc90a0();

void* FUN_140a3b600()
{
    if ((DAT_145a61a88 & 1) == 0)
    {
        DAT_145a61a88 = DAT_145a61a88 | 1;
        FUN_141b42740(DAT_145a61a80, "HubMarker");
        FUN_142936bcc(FUN_142bc90a0);
    }
    return DAT_145a61a80;
}
}   // namespace f4m_140a3b600

// @f4 0x140a3b660
namespace f4m_140a3b660 {
extern const char DAT_142d164f8[];  // "KiddieKingdomeMarker"
extern unsigned char DAT_145a61a90[];  // the static KiddieKingdomeMarkerStr
extern unsigned DAT_145a61a98;         // its one-time-initialization guard

void FUN_141b42740(__int64, __int64);  // BSFixedStringCS::BSFixedStringCS(const char*)  // src: PDB 1.10.155
void FUN_142936bcc(__int64);           // register an atexit callback
void FUN_142bc9100();                  // dynamic atexit destructor for KiddieKingdomeMarkerStr  // src: PDB 1.10.155

// nsHUDMarkerData::QCSKiddieKingdomeMarker  // src: PDB 1.10.155
const unsigned char* FUN_140a3b660()
{
	if ((DAT_145a61a98 & 1) == 0)
	{
		DAT_145a61a98 |= 1;
		FUN_141b42740((__int64)DAT_145a61a90, (__int64)DAT_142d164f8);
		FUN_142936bcc((__int64)&FUN_142bc9100);
	}
	return DAT_145a61a90;
}
}   // namespace f4m_140a3b660

// @f4 0x140a3b6c0
namespace f4m_140a3b6c0 {
struct MonorailMarkerName {
    const char* text;
};

extern MonorailMarkerName DAT_145a61aa0;
extern uint32_t DAT_145a61aa8;

void FUN_141b42740(MonorailMarkerName* name, const char* text);
void FUN_142bc91a0();
int FUN_142936bcc(void (*callback)());

// src: string "MonorailMarker" used to initialize the cached marker name.
const MonorailMarkerName& GetMonorailMarkerName()
{
    const uint32_t flags = DAT_145a61aa8;
    MonorailMarkerName* name = &DAT_145a61aa0;
    if ((flags & 1) == 0) {
        DAT_145a61aa8 = flags | 1;
        FUN_141b42740(name, "MonorailMarker");
        FUN_142936bcc(FUN_142bc91a0);
    }
    return *name;
}
}   // namespace f4m_140a3b6c0

// @f4 0x140a3b720
namespace f4m_140a3b720 {
extern int DAT_145a61ab8;
extern unsigned char DAT_145a61ab0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9340();

void* FUN_140a3b720()
{
    if ((DAT_145a61ab8 & 1) == 0)
    {
        DAT_145a61ab8 = DAT_145a61ab8 | 1;
        FUN_141b42740(DAT_145a61ab0, "RidesMarker");
        FUN_142936bcc(FUN_142bc9340);
    }
    return DAT_145a61ab0;
}
}   // namespace f4m_140a3b720

// @f4 0x140a3b780
namespace f4m_140a3b780 {
extern int DAT_145a61ac8;
extern unsigned char DAT_145a61ac0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9350();

void* FUN_140a3b780()
{
    if ((DAT_145a61ac8 & 1) == 0)
    {
        DAT_145a61ac8 = DAT_145a61ac8 | 1;
        FUN_141b42740(DAT_145a61ac0, "SafariMarker");
        FUN_142936bcc(FUN_142bc9350);
    }
    return DAT_145a61ac0;
}
}   // namespace f4m_140a3b780

// @f4 0x140a3b7e0
namespace f4m_140a3b7e0 {
extern int DAT_145a61ad8;
extern unsigned char DAT_145a61ad0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc94b0();

void* FUN_140a3b7e0()
{
    if ((DAT_145a61ad8 & 1) == 0)
    {
        DAT_145a61ad8 = DAT_145a61ad8 | 1;
        FUN_141b42740(DAT_145a61ad0, "WildWestMarker");
        FUN_142936bcc(FUN_142bc94b0);
    }
    return DAT_145a61ad0;
}
}   // namespace f4m_140a3b7e0

// @f4 0x140a3b840
namespace f4m_140a3b840 {
extern int DAT_145a61ae8;
extern unsigned char DAT_145a61ae0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc91f0();

void* FUN_140a3b840()
{
    if ((DAT_145a61ae8 & 1) == 0)
    {
        DAT_145a61ae8 = DAT_145a61ae8 | 1;
        FUN_141b42740(DAT_145a61ae0, "POIMarker");
        FUN_142936bcc(FUN_142bc91f0);
    }
    return DAT_145a61ae0;
}
}   // namespace f4m_140a3b840

// @f4 0x140a3b8a0
namespace f4m_140a3b8a0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145a61af8;
extern FixedString DAT_145a61af0;

void FUN_141b42740(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bc8f70();

// The marker name, built on first use and released at exit.
const FixedString* FUN_140a3b8a0()
{
    if (!(DAT_145a61af8 & 1))
    {
        DAT_145a61af8 |= 1;
        FUN_141b42740(&DAT_145a61af0, "DisciplesMarker");
        FUN_142936bcc(DAT_142bc8f70);
    }
    return &DAT_145a61af0;
}
}   // namespace f4m_140a3b8a0

// @f4 0x140a3b900
namespace f4m_140a3b900 {
extern int DAT_145a61b08;
extern unsigned char DAT_145a61b00[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9200();

void* FUN_140a3b900()
{
    if ((DAT_145a61b08 & 1) == 0)
    {
        DAT_145a61b08 = DAT_145a61b08 | 1;
        FUN_141b42740(DAT_145a61b00, "PackMarker");
        FUN_142936bcc(FUN_142bc9200);
    }
    return DAT_145a61b00;
}
}   // namespace f4m_140a3b900

// @f4 0x140a3b960
namespace f4m_140a3b960 {
extern int DAT_145a61b18;
extern unsigned char DAT_145a61b10[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc91e0();

void* FUN_140a3b960()
{
    if ((DAT_145a61b18 & 1) == 0)
    {
        DAT_145a61b18 = DAT_145a61b18 | 1;
        FUN_141b42740(DAT_145a61b10, "OperatorsMarker");
        FUN_142936bcc(FUN_142bc91e0);
    }
    return DAT_145a61b10;
}
}   // namespace f4m_140a3b960

// @f4 0x140a3b9d0
namespace f4m_140a3b9d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a3b9d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a3b9d0

// @f4 0x140a3ba50
namespace f4m_140a3ba50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a3ba50(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a3ba50

// @f4 0x140a3bae0
namespace f4m_140a3bae0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a3bae0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a3bae0

// @f4 0x140a3bb30
namespace f4m_140a3bb30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a3bb30(ManagedObject* const& object)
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
}   // namespace f4m_140a3bb30

// @f4 0x140a3bbb0
namespace f4m_140a3bbb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a3bbb0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a3bbb0

// @f4 0x140a3bbd0
namespace f4m_140a3bbd0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a3bbd0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a3bbd0

// @f4 0x140a3bcd0
namespace f4m_140a3bcd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a3bcd0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a3bcd0

// @f4 0x140a3bd20
namespace f4m_140a3bd20 {
struct QueuedEntry {
    char pad0[0xc];
    volatile uint32_t flags;
};

struct PendingEntryQueue {
    void* head;
};

struct EntryQueueOwner {
    char pad0[0x100];
    PendingEntryQueue pendingQueue;
};

extern EntryQueueOwner* DAT_1458cd0a0;
void FUN_14000e040(PendingEntryQueue* queue, QueuedEntry* entry);

struct PendingEntryCollector {
    bool FUN_140a3bd20(QueuedEntry** entryRef);
};

// Queues the entry when its state bits read 1 or 2
// src: reasoned name
bool PendingEntryCollector::FUN_140a3bd20(QueuedEntry** entryRef)
{
    EntryQueueOwner* owner = DAT_1458cd0a0;
    QueuedEntry* entry = *entryRef;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(&owner->pendingQueue, entry);
        state = entry->flags;
    }
    return true;
}
}   // namespace f4m_140a3bd20

// @f4 0x140a3bd70
namespace f4m_140a3bd70 {
class ModeSource;

extern ModeSource* DAT_145aa4388;  // the object asked
extern float DAT_1437304a8;  // the value in mode 6
extern float DAT_143730310;  // the value otherwise

uint32_t FUN_140eb06b0(ModeSource* source);  // the current mode

// src: reasoned name. Picks the setting for the current mode (6 or any other).
float FUN_140a3bd70()
{
    if (FUN_140eb06b0(DAT_145aa4388) == 6) {
        return DAT_1437304a8;
    }
    return DAT_143730310;
}
}   // namespace f4m_140a3bd70

// @f4 0x140a3bdb0
namespace f4m_140a3bdb0 {
// src: PC_PDB_2019 0x140a3bdb0 (HUDMarkerUtils::GetHostileEnemyMaxDistance, Game/Interface/HUD/HUDMarkerUtils.cpp)
// How far away hostile enemies show on the compass: the player's Perception scaled by the compass game settings
// (the Survival ones on Survival difficulty).

enum DifficultyLevel
{
    DIFFICULTY_SURVIVAL = 6
};

class ActorValueInfo;

// src: PC_PDB_2019 (reduced: only the value this function reads)
class ActorValue
{
public:
    char pad000[0x170];
    ActorValueInfo* pPerception;  // 170
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (vtable order)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class PlayerCharacter
{
public:
    DifficultyLevel GetDifficultyLevel() const;

    char pad000[0x58];
    ActorValueOwner avOwner;  // 58
};

extern PlayerCharacter* DAT_145aa4388;   // the player singleton

extern SettingT<GameSettingCollection> fPerceptionCompassMult;
extern SettingT<GameSettingCollection> fPerceptionCompassBase;
extern SettingT<GameSettingCollection> fSurvivalPerceptionCompassMult;
extern SettingT<GameSettingCollection> fSurvivalPerceptionCompassBase;

namespace HUDMarkerUtils
{
    float GetHostileEnemyMaxDistance();
}

float HUDMarkerUtils::GetHostileEnemyMaxDistance()
{
    DifficultyLevel eDifficulty = DAT_145aa4388->GetDifficultyLevel();
    PlayerCharacter* pPlayer = DAT_145aa4388;
    const ActorValueInfo* pPerception;
    float fMult;
    float fBase;
    if (eDifficulty == DIFFICULTY_SURVIVAL) {
        pPerception = BSTSingletonImplicit<ActorValue>::QInstance().pPerception;
        fMult = fSurvivalPerceptionCompassMult.uValue.f;
        fBase = fSurvivalPerceptionCompassBase.uValue.f;
    }
    else {
        pPerception = BSTSingletonImplicit<ActorValue>::QInstance().pPerception;
        fMult = fPerceptionCompassMult.uValue.f;
        fBase = fPerceptionCompassBase.uValue.f;
    }
    return pPlayer->avOwner.GetActorValue(*pPerception) * fMult + fBase;
}
}   // namespace f4m_140a3bdb0

// @f4 0x140a3bff0
namespace f4m_140a3bff0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

class Array_140a3bff0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00 {};

struct Node_140a3bff0
{
	Node_140a3bff0();

	void* head;			// 0x00
	void* self;			// 0x08
	void* f10;
	void* f18;
	void* f20;
	void* f28;
	uint32_t f30;
	Array_140a3bff0 arr;
	uint32_t size;
};

Node_140a3bff0::Node_140a3bff0() : head(0), self(this), f10(0), f18(0), f20(0), f28(0), f30(0), size(0)
{
}
}   // namespace f4m_140a3bff0
