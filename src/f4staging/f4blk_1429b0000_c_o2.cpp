// src/f4staging/f4blk_1429b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1429bc130
namespace f4m_1429bc130 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dc288;
void DestroyINISetting_fWorkshopSupportedItemBoundsMult_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopSupportedItemBoundsMult:Workshop"
void InitINISetting_fWorkshopSupportedItemBoundsMult_Workshop()
{
    INISettingCollection::Register(&DAT_1436dc288, 0.9f);
    FUN_142936bcc(DestroyINISetting_fWorkshopSupportedItemBoundsMult_Workshop);
}
}   // namespace f4m_1429bc130

// @f4 0x1429bc1a0
namespace f4m_1429bc1a0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dc270;
void DestroyINISetting_fWorkshopSupportedItemRayCastLength_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopSupportedItemRayCastLength:Workshop"
void InitINISetting_fWorkshopSupportedItemRayCastLength_Workshop()
{
    INISettingCollection::Register(&DAT_1436dc270, 64.0f);
    FUN_142936bcc(DestroyINISetting_fWorkshopSupportedItemRayCastLength_Workshop);
}
}   // namespace f4m_1429bc1a0

// @f4 0x1429bc210
namespace f4m_1429bc210 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dc258;
void DestroyINISetting_fWorkshopSupportedItemRayCastStart_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopSupportedItemRayCastStart:Workshop"
void InitINISetting_fWorkshopSupportedItemRayCastStart_Workshop()
{
    INISettingCollection::Register(&DAT_1436dc258, 16.0f);
    FUN_142936bcc(DestroyINISetting_fWorkshopSupportedItemRayCastStart_Workshop);
}
}   // namespace f4m_1429bc210

// @f4 0x1429bc280
namespace f4m_1429bc280 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dc2a0;
void DestroyINISetting_fWorkshopThinItemCeilingCheckHeight_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopThinItemCeilingCheckHeight:Workshop"
void InitINISetting_fWorkshopThinItemCeilingCheckHeight_Workshop()
{
    INISettingCollection::Register(&DAT_1436dc2a0, 16.0f);
    FUN_142936bcc(DestroyINISetting_fWorkshopThinItemCeilingCheckHeight_Workshop);
}
}   // namespace f4m_1429bc280

// @f4 0x1429bc360
namespace f4m_1429bc360 {
extern int DAT_1438cce04;
extern int DAT_1458dfdb4;

void FUN_1429bc360()
{
	DAT_1458dfdb4 = DAT_1438cce04;
}
}   // namespace f4m_1429bc360

// @f4 0x1429bc370
namespace f4m_1429bc370 {
extern int DAT_1438cce04;
extern int DAT_1458dfda8;

void FUN_1429bc370()
{
	DAT_1458dfda8 = DAT_1438cce04;
}
}   // namespace f4m_1429bc370

// @f4 0x1429bc380
namespace f4m_1429bc380 {
extern int DAT_1438cce04;
extern int DAT_1458dfdbc;

void FUN_1429bc380()
{
	DAT_1458dfdbc = DAT_1438cce04;
}
}   // namespace f4m_1429bc380

// @f4 0x1429bc390
namespace f4m_1429bc390 {
extern int DAT_1438cce04;
extern int DAT_1458dfdb0;

void FUN_1429bc390()
{
	DAT_1458dfdb0 = DAT_1438cce04;
}
}   // namespace f4m_1429bc390

// @f4 0x1429bc3a0
namespace f4m_1429bc3a0 {
extern int DAT_1438cce04;
extern int DAT_1458dfdb8;

void FUN_1429bc3a0()
{
	DAT_1458dfdb8 = DAT_1438cce04;
}
}   // namespace f4m_1429bc3a0

// @f4 0x1429bc3b0
namespace f4m_1429bc3b0 {
extern int DAT_1438cce04;
extern int DAT_1458dfdac;

void FUN_1429bc3b0()
{
	DAT_1458dfdac = DAT_1438cce04;
}
}   // namespace f4m_1429bc3b0

// @f4 0x1429bc3c0
namespace f4m_1429bc3c0 {
extern int DAT_1438cce04;
extern int DAT_1458dfdc0;

void FUN_1429bc3c0()
{
	DAT_1458dfdc0 = DAT_1438cce04;
}
}   // namespace f4m_1429bc3c0

// @f4 0x1429bc3d0
namespace f4m_1429bc3d0 {
extern int DAT_1438cce04;
extern int DAT_1458df96c;

void FUN_1429bc3d0()
{
	DAT_1458df96c = DAT_1438cce04;
}
}   // namespace f4m_1429bc3d0

// @f4 0x1429bc3e0
namespace f4m_1429bc3e0 {
extern int DAT_1438cce04;
extern int DAT_1458df968;

void FUN_1429bc3e0()
{
	DAT_1458df968 = DAT_1438cce04;
}
}   // namespace f4m_1429bc3e0

// @f4 0x1429bc3f0
namespace f4m_1429bc3f0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(BSTArrayBase* apBase);                 // BSTArrayBase::BSTArrayBase
void FUN_142b60190();                                     // atexit destructor for kLastGroundInfo
int FUN_142936bcc(void (*apFunc)());                      // atexit

// Workshop's last ground info (layout from the initializer; member names are descriptive guesses).
struct WorkshopGroundInfo {
    BSTArrayHeapAllocator kHitsData;    // 0x00
    BSTArrayBase kHits;                 // 0x10
    uint32_t uiPad14;
    uint64_t uiReserved18;
    uint64_t uiReserved20;
    void* pGroundRef;                   // 0x28
    void* pGroundObject;                // 0x30
    float fMinX;                        // 0x38
    float fMinY;                        // 0x3c
    __declspec(align(16)) float fBoundMinX;   // 0x40
    float fBoundMinY;                   // 0x44
    float fBoundMinZ;                   // 0x48
    float fBoundMinW;                   // 0x4c
    uint32_t uiCellX;                   // 0x50
    uint32_t uiCellY;                   // 0x54
    uint32_t uiValid;                   // 0x58
};

extern WorkshopGroundInfo DAT_1458e08f0;   // Workshop::kLastGroundInfo

// src: PC_PDB_2019 0x1429bc3f0 (Workshop::`dynamic initializer for 'kLastGroundInfo'')
void FUN_1429bc3f0()
{
    FUN_141b10fd0(&DAT_1458e08f0.kHitsData);
    FUN_141b10d00(&DAT_1458e08f0.kHits);
    DAT_1458e08f0.pGroundRef = 0;
    DAT_1458e08f0.pGroundObject = 0;
    DAT_1458e08f0.fMinX = -3.402823466e+38f;
    DAT_1458e08f0.fMinY = -3.402823466e+38f;
    DAT_1458e08f0.fBoundMinX = -3.402823466e+38f;
    DAT_1458e08f0.fBoundMinY = -3.402823466e+38f;
    DAT_1458e08f0.fBoundMinZ = 0.0f;
    DAT_1458e08f0.fBoundMinW = 0.0f;
    DAT_1458e08f0.uiCellX = 0x7fffffff;
    DAT_1458e08f0.uiCellY = 0x7fffffff;
    DAT_1458e08f0.uiValid = 1;
    FUN_142936bcc(FUN_142b60190);
}
}   // namespace f4m_1429bc3f0

// @f4 0x1429bc470
namespace f4m_1429bc470 {
void DAT_142b601f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dc2d8 is statically initialised with the Workshop::WorkshopReferenceEventSink vtable)
// Registers the exit-time destructor of that Workshop::WorkshopReferenceEventSink object.
int RegisterExitDestructor_Workshop_WorkshopReferenceEventSink()
{
    return FUN_142936bcc(DAT_142b601f0);
}
}   // namespace f4m_1429bc470

// @f4 0x1429bc480
namespace f4m_1429bc480 {
struct Entry { char unknown000[0x38]; };
struct Globals { char unknown000[0x358]; void* first; char unknown360[8]; void* second; };
Globals* FUN_14006b1f0();
struct Table { void* first; void* second; Entry* entries[9]; };
extern Table DAT_1458e0a28;
extern Entry DAT_1458e0578[8];

// src: PC_PDB_2019 0x1429bc480
void FUN_1429bc480()
{
    DAT_1458e0a28.first = FUN_14006b1f0()->first;
    DAT_1458e0a28.second = FUN_14006b1f0()->second;
    for (int32_t i = 0; i < 8; ++i)
        DAT_1458e0a28.entries[i] = &DAT_1458e0578[i];
    memset(&DAT_1458e0a28.entries[8], 0, sizeof(Entry*));
}
}   // namespace f4m_1429bc480

// @f4 0x1429bc6b0
namespace f4m_1429bc6b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc210[];
void FUN_1400240b0();
void FUN_142b60400();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopCannotRepairItemPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopCannotRepairItemPrompt() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc210);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60400);
}
}   // namespace f4m_1429bc6b0

// @f4 0x1429bc710
namespace f4m_1429bc710 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc090[];
void FUN_1400240b0();
void FUN_142b60440();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopContainerContentsTransferred; registers the game setting and its exit handler.
int RegisterSWorkshopContainerContentsTransferred() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc090);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60440);
}
}   // namespace f4m_1429bc710

// @f4 0x1429bc770
namespace f4m_1429bc770 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc0a8[];
void FUN_1400240b0();
void FUN_142b60480();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopItemStored; registers the game setting and its exit handler.
int RegisterSWorkshopItemStored() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc0a8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60480);
}
}   // namespace f4m_1429bc770

// @f4 0x1429bc7d0
namespace f4m_1429bc7d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc0d8[];
void FUN_1400240b0();
void FUN_142b604c0();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopItemsUsed; registers the game setting and its exit handler.
int RegisterSWorkshopItemsUsed() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc0d8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b604c0);
}
}   // namespace f4m_1429bc7d0

// @f4 0x1429bc9b0
namespace f4m_1429bc9b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dbb20[];
void FUN_1400240b0();
void FUN_142b60600();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopMenuScrapText; registers the game setting and its exit handler.
int RegisterSWorkshopMenuScrapText() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dbb20);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60600);
}
}   // namespace f4m_1429bc9b0

// @f4 0x1429bca10
namespace f4m_1429bca10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc078[];
void FUN_1400240b0();
void FUN_142b60640();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopRatingBeds; registers the game setting and its exit handler.
int RegisterSWorkshopRatingBeds() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc078);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60640);
}
}   // namespace f4m_1429bca10

// @f4 0x1429bca70
namespace f4m_1429bca70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dbfe8[];
void FUN_1400240b0();
void FUN_142b60680();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopRatingFood; registers the game setting and its exit handler.
int RegisterSWorkshopRatingFood() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dbfe8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60680);
}
}   // namespace f4m_1429bca70

// @f4 0x1429bcad0
namespace f4m_1429bcad0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc000[];
void FUN_1400240b0();
void FUN_142b606c0();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopRatingHappiness; registers the game setting and its exit handler.
int RegisterSWorkshopRatingHappiness() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc000);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b606c0);
}
}   // namespace f4m_1429bcad0

// @f4 0x1429bcb30
namespace f4m_1429bcb30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc018[];
void FUN_1400240b0();
void FUN_142b60700();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopRatingPopulation; registers the game setting and its exit handler.
int RegisterSWorkshopRatingPopulation() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc018);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60700);
}
}   // namespace f4m_1429bcb30

// @f4 0x1429bcb90
namespace f4m_1429bcb90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc060[];
void FUN_1400240b0();
void FUN_142b60740();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopRatingPower; registers the game setting and its exit handler.
int RegisterSWorkshopRatingPower() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc060);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60740);
}
}   // namespace f4m_1429bcb90

// @f4 0x1429bcbf0
namespace f4m_1429bcbf0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc030[];
void FUN_1400240b0();
void FUN_142b60780();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopRatingSafety; registers the game setting and its exit handler.
int RegisterSWorkshopRatingSafety() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc030);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60780);
}
}   // namespace f4m_1429bcbf0

// @f4 0x1429bcc50
namespace f4m_1429bcc50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc048[];
void FUN_1400240b0();
void FUN_142b607c0();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopRatingWater; registers the game setting and its exit handler.
int RegisterSWorkshopRatingWater() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc048);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b607c0);
}
}   // namespace f4m_1429bcc50

// @f4 0x1429bccb0
namespace f4m_1429bccb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc0f0[];
void FUN_1400240b0();
void FUN_142b60800();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopRedundantWiresRemoved; registers the game setting and its exit handler.
int RegisterSWorkshopRedundantWiresRemoved() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc0f0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60800);
}
}   // namespace f4m_1429bccb0

// @f4 0x1429bcd10
namespace f4m_1429bcd10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc1f8[];
void FUN_1400240b0();
void FUN_142b60840();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopRepairItemPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopRepairItemPrompt() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc1f8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60840);
}
}   // namespace f4m_1429bcd10

// @f4 0x1429bcd70
namespace f4m_1429bcd70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc180[];
void FUN_1400240b0();
void FUN_142b60880();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopScrapItemPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopScrapItemPrompt() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc180);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60880);
}
}   // namespace f4m_1429bcd70

// @f4 0x1429bcdd0
namespace f4m_1429bcdd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc198[];
void FUN_1400240b0();
void FUN_142b608c0();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopScrapPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopScrapPrompt() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc198);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b608c0);
}
}   // namespace f4m_1429bcdd0

// @f4 0x1429bce30
namespace f4m_1429bce30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc1b0[];
void FUN_1400240b0();
void FUN_142b60900();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopStoreItemPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopStoreItemPrompt() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc1b0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60900);
}
}   // namespace f4m_1429bce30

// @f4 0x1429bce90
namespace f4m_1429bce90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc0c0[];
void FUN_1400240b0();
void FUN_142b60940();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopWallItemsStored; registers the game setting and its exit handler.
int RegisterSWorkshopWallItemsStored() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc0c0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60940);
}
}   // namespace f4m_1429bce90

// @f4 0x1429bcef0
namespace f4m_1429bcef0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436dc1c8[];
void FUN_1400240b0();
void FUN_142b60980();
int FUN_142936bcc(void (*callback)());

// src: string sWorkshopWire; registers the game setting and its exit handler.
int RegisterSWorkshopWire() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436dc1c8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b60980);
}
}   // namespace f4m_1429bcef0

// @f4 0x1429bcf50
namespace f4m_1429bcf50 {
void FUN_142b609c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429bcf50()
{
    FUN_142936bcc(FUN_142b609c0);
}
}   // namespace f4m_1429bcf50

// @f4 0x1429bcf60
namespace f4m_1429bcf60 {
void FUN_142b60a20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429bcf60()
{
    FUN_142936bcc(FUN_142b60a20);
}
}   // namespace f4m_1429bcf60

// @f4 0x1429bcf70
namespace f4m_1429bcf70 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436dc120;   // INISetting "uWorkshopBudgetDrawCount:Workshop"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b60a80();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWorkshopBudgetDrawCount:Workshop": registers it with the INISettingCollection.
// src: STRING "uWorkshopBudgetDrawCount:Workshop" (the key of the setting at DAT_1436dc120)
void InitINISetting_uWorkshopBudgetDrawCount_Workshop()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436dc120);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b60a80);
}
}   // namespace f4m_1429bcf70

// @f4 0x1429bcfd0
namespace f4m_1429bcfd0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436dc108;   // INISetting "uWorkshopBudgetTriangleCount:Workshop"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b60ac0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWorkshopBudgetTriangleCount:Workshop": registers it with the INISettingCollection.
// src: STRING "uWorkshopBudgetTriangleCount:Workshop" (the key of the setting at DAT_1436dc108)
void InitINISetting_uWorkshopBudgetTriangleCount_Workshop()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436dc108);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b60ac0);
}
}   // namespace f4m_1429bcfd0
