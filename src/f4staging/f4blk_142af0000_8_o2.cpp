// src/f4staging/f4blk_142af0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x142af8000
namespace f4m_142af8000 {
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
extern Setting DAT_143853828;   // INISetting "bDrawClothDeformedBones:Cloth"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c00170();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawClothDeformedBones:Cloth": registers it with the INISettingCollection.
// src: STRING "bDrawClothDeformedBones:Cloth" (the key of the setting at DAT_143853828)
void InitINISetting_bDrawClothDeformedBones_Cloth()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143853828);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c00170);
}
}   // namespace f4m_142af8000

// @f4 0x142af8060
namespace f4m_142af8060 {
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
extern Setting DAT_143853840;   // INISetting "bDrawParticleStepPositions:Cloth"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c001b0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawParticleStepPositions:Cloth": registers it with the INISettingCollection.
// src: STRING "bDrawParticleStepPositions:Cloth" (the key of the setting at DAT_143853840)
void InitINISetting_bDrawParticleStepPositions_Cloth()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143853840);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c001b0);
}
}   // namespace f4m_142af8060

// @f4 0x142af80c0
namespace f4m_142af80c0 {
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
extern Setting DAT_143853870;   // INISetting "bEnablePrediction:Cloth"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c001f0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnablePrediction:Cloth": registers it with the INISettingCollection.
// src: STRING "bEnablePrediction:Cloth" (the key of the setting at DAT_143853870)
void InitINISetting_bEnablePrediction_Cloth()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143853870);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c001f0);
}
}   // namespace f4m_142af80c0

// @f4 0x142af8120
namespace f4m_142af8120 {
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
extern Setting DAT_143853888;   // INISetting "bEnableScaling:Cloth"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c00230();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableScaling:Cloth": registers it with the INISettingCollection.
// src: STRING "bEnableScaling:Cloth" (the key of the setting at DAT_143853888)
void InitINISetting_bEnableScaling_Cloth()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143853888);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c00230);
}
}   // namespace f4m_142af8120

// @f4 0x142af8180
namespace f4m_142af8180 {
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
extern Setting DAT_143853810;   // INISetting "bLoadLocalSetupData:Cloth"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c00270();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bLoadLocalSetupData:Cloth": registers it with the INISettingCollection.
// src: STRING "bLoadLocalSetupData:Cloth" (the key of the setting at DAT_143853810)
void InitINISetting_bLoadLocalSetupData_Cloth()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143853810);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c00270);
}
}   // namespace f4m_142af8180

// @f4 0x142af81e0
namespace f4m_142af81e0 {
extern float DAT_143853808;
extern float DAT_146544238;

// Derives one global setting from another at startup.
void FUN_142af81e0()
{
    DAT_146544238 = 1.0f / DAT_143853808;
}
}   // namespace f4m_142af81e0

// @f4 0x142af8350
namespace f4m_142af8350 {
extern float DAT_146544238;
extern float DAT_146544240;
extern float DAT_146544244;
extern float DAT_146544248;

void FUN_142af8350()
{
	DAT_146544240 = DAT_146544238;
	DAT_146544244 = DAT_146544238;
	DAT_146544248 = DAT_146544238;
}
}   // namespace f4m_142af8350

// @f4 0x142af8380
namespace f4m_142af8380 {
extern float DAT_143853a08;
extern float DAT_146544250;

// Derives one global setting from another at startup.
void FUN_142af8380()
{
    DAT_146544250 = 1.0f / DAT_143853a08;
}
}   // namespace f4m_142af8380

// @f4 0x142af83a0
namespace f4m_142af83a0 {
extern float DAT_146544250;
extern float DAT_146544260;
extern float DAT_146544264;
extern float DAT_146544268;

void FUN_142af83a0()
{
	DAT_146544260 = DAT_146544250;
	DAT_146544264 = DAT_146544250;
	DAT_146544268 = DAT_146544250;
}
}   // namespace f4m_142af83a0

// @f4 0x142af83d0
namespace f4m_142af83d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146544278;
extern TypeInfo DAT_146542c58;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkWorldM type by name.  src: STRING "bhkWorldM"
void FUN_142af83d0()
{
    FUN_141ba6400(&DAT_146544278, "bhkWorldM", &DAT_146542c58);
}
}   // namespace f4m_142af83d0

// @f4 0x142af83f0
namespace f4m_142af83f0 {
extern float DAT_143853ae4;
extern float DAT_146544270;

// Derives one global setting from another at startup.
void FUN_142af83f0()
{
    DAT_146544270 = 1.0f / DAT_143853ae4;
}
}   // namespace f4m_142af83f0

// @f4 0x142af8410
namespace f4m_142af8410 {
extern float DAT_146544270;
extern float DAT_146544290;
extern float DAT_146544294;
extern float DAT_146544298;

void FUN_142af8410()
{
    const float component = DAT_146544270;
    DAT_146544290 = component;
    DAT_146544294 = component;
    DAT_146544298 = component;
}
}   // namespace f4m_142af8410

// @f4 0x142af8590
namespace f4m_142af8590 {
extern float DAT_143853b10;
extern float DAT_1465442a0;

// Derives one global setting from another at startup.
void FUN_142af8590()
{
    DAT_1465442a0 = 1.0f / DAT_143853b10;
}
}   // namespace f4m_142af8590

// @f4 0x142af85b0
namespace f4m_142af85b0 {
extern float DAT_1465442a0;
extern float DAT_1465442b0;
extern float DAT_1465442b4;
extern float DAT_1465442b8;

void FUN_142af85b0()
{
	DAT_1465442b0 = DAT_1465442a0;
	DAT_1465442b4 = DAT_1465442a0;
	DAT_1465442b8 = DAT_1465442a0;
}
}   // namespace f4m_142af85b0

// @f4 0x142af85e0
namespace f4m_142af85e0 {
void FUN_142c00430();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af85e0()
{
    FUN_142936bcc(FUN_142c00430);
}
}   // namespace f4m_142af85e0

// @f4 0x142af85f0
namespace f4m_142af85f0 {
void FUN_142c00460();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af85f0()
{
    FUN_142936bcc(FUN_142c00460);
}
}   // namespace f4m_142af85f0

// @f4 0x142af8600
namespace f4m_142af8600 {
class BSFixedString;

extern BSFixedString DAT_1465442d8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c00470();

// src: The initializer's string literal supplies the name.
void InitializeBSThreadFixedString()
{
    FUN_141b41d40(&DAT_1465442d8, "BSThread");
    FUN_142936bcc(FUN_142c00470);
}
}   // namespace f4m_142af8600

// @f4 0x142af8630
namespace f4m_142af8630 {
extern float DAT_142c48d60;
extern float DAT_143853c70;
extern float DAT_1465442d0;

void FUN_142af8630()
{
    DAT_1465442d0 = DAT_142c48d60 / DAT_143853c70;
}
}   // namespace f4m_142af8630

// @f4 0x142af8650
namespace f4m_142af8650 {
extern float DAT_1465442d0;
extern float DAT_1465442e0;
extern float DAT_1465442e4;
extern float DAT_1465442e8;

void FUN_142af8650()
{
	DAT_1465442e0 = DAT_1465442d0;
	DAT_1465442e4 = DAT_1465442d0;
	DAT_1465442e8 = DAT_1465442d0;
}
}   // namespace f4m_142af8650

// @f4 0x142af8680
namespace f4m_142af8680 {
// src: PC_PDB_2019 0x142af8680
// Dynamic initializer of the anonymous-namespace ClosestRequestA pool
// (BSHavok/bhkCollisionQuery.cpp).

struct RequestEntry
{
    __m128 from;          // +0x00
    __m128 to;            // +0x10
    __m128 unset;         // +0x20
    void* owner;          // +0x30
    void* filter;         // +0x38
    unsigned int state;   // +0x40
    unsigned int type;    // +0x44
    unsigned int handle;  // +0x48
    unsigned int pad;     // +0x4c
};

extern RequestEntry DAT_14655a3c0[255];
extern __m128 DAT_143828470;

void FUN_142c00480();
void FUN_142936bcc(void (*callback)());

void FUN_142af8680()
{
    __m128 zero = DAT_143828470;
    RequestEntry* entry = DAT_14655a3c0;
    int remaining = 255;

    do
    {
        --remaining;
        entry->from = zero;
        entry->to = zero;
        entry->owner = 0;
        entry->filter = 0;
        entry->state = 0;
        entry->handle = 0xffffffff;
        entry->type = 7;
        ++entry;
    } while (remaining >= 0);

    FUN_142936bcc(&FUN_142c00480);
}
}   // namespace f4m_142af8680

// @f4 0x142af86e0
namespace f4m_142af86e0 {
// src: reasoned from the collision result's invalid body and material identifiers.
struct hknpBodyIdTag;
struct hknpMaterialIdTag;
typedef hkHandle<uint32_t, 0x7fffffff, hknpBodyIdTag> hknpBodyId;
typedef hkHandle<uint16_t, 0xffff, hknpMaterialIdTag> hknpMaterialId;

// src: PC_PDB_2019, with field names inferred from the collision result layout.
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() throw();

        hknpBodyId bodyId;
        hknpMaterialId materialId;
        uint32_t shapeKey;
        uint32_t collisionFilterInfo;
        uint64_t userData;
    };

    hknpCollisionResult() throw()
    {
        querySpecificData = 0;
        position.setZero();
        normal.setZero();
        fraction = 3.40282e+38f;
        queryBodyInfo.bodyId = hknpBodyId::invalid();
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.materialId = hknpMaterialId::invalid();
        queryBodyInfo.collisionFilterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId = hknpBodyId::invalid();
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.materialId = hknpMaterialId::invalid();
        hitBodyInfo.collisionFilterInfo = 0;
        hitBodyInfo.userData = 0;
    }

    hkVector4f position;
    hkVector4f normal;
    float fraction;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t querySpecificData;
};

extern hknpCollisionResult DAT_14655f3c0[256];

// src: PC_PDB_2019 0x142af86e0
void InitializeClosestResultA()
{
    ::new (DAT_14655f3c0) hknpCollisionResult[256];
}
}   // namespace f4m_142af86e0

// @f4 0x142af87a0
namespace f4m_142af87a0 {
// src: PC_PDB_2019 0x142af87a0
// Dynamic initializer of the anonymous-namespace RayCastRequestA pool
// (BSHavok/bhkCollisionQuery.cpp).

struct RequestEntry
{
    __m128 from;          // +0x00
    __m128 to;            // +0x10
    __m128 unset;         // +0x20
    void* owner;          // +0x30
    void* filter;         // +0x38
    unsigned int state;   // +0x40
    unsigned int type;    // +0x44
    unsigned int handle;  // +0x48
    unsigned int pad;     // +0x4c
};

extern RequestEntry DAT_1465443c0[255];
extern __m128 DAT_143828470;

void FUN_142c00500();
void FUN_142936bcc(void (*callback)());

void FUN_142af87a0()
{
    __m128 zero = DAT_143828470;
    RequestEntry* entry = DAT_1465443c0;
    int remaining = 255;

    do
    {
        --remaining;
        entry->from = zero;
        entry->to = zero;
        entry->owner = 0;
        entry->filter = 0;
        entry->state = 0;
        entry->handle = 0xffffffff;
        entry->type = 7;
        ++entry;
    } while (remaining >= 0);

    FUN_142936bcc(&FUN_142c00500);
}
}   // namespace f4m_142af87a0

// @f4 0x142af8800
namespace f4m_142af8800 {
// src: reasoned from the collision result's invalid body and material identifiers.
struct hknpBodyIdTag;
struct hknpMaterialIdTag;
typedef hkHandle<uint32_t, 0x7fffffff, hknpBodyIdTag> hknpBodyId;
typedef hkHandle<uint16_t, 0xffff, hknpMaterialIdTag> hknpMaterialId;

// src: PC_PDB_2019, with field names inferred from the collision result layout.
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() throw();

        hknpBodyId bodyId;
        hknpMaterialId materialId;
        uint32_t shapeKey;
        uint32_t collisionFilterInfo;
        uint64_t userData;
    };

    hknpCollisionResult() throw()
    {
        querySpecificData = 0;
        position.setZero();
        normal.setZero();
        fraction = 3.40282e+38f;
        queryBodyInfo.bodyId = hknpBodyId::invalid();
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.materialId = hknpMaterialId::invalid();
        queryBodyInfo.collisionFilterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId = hknpBodyId::invalid();
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.materialId = hknpMaterialId::invalid();
        hitBodyInfo.collisionFilterInfo = 0;
        hitBodyInfo.userData = 0;
    }

    hkVector4f position;
    hkVector4f normal;
    float fraction;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t querySpecificData;
};

extern hknpCollisionResult DAT_1465493c0[256];

// src: PC_PDB_2019 0x142af86e0
void FUN_142af8800()
{
    ::new (DAT_1465493c0) hknpCollisionResult[256];
}
}   // namespace f4m_142af8800

// @f4 0x142af88c0
namespace f4m_142af88c0 {
extern unsigned char DAT_1465443b0[];
void FUN_141b10910(void*);

void FUN_142af88c0()
{
    FUN_141b10910(DAT_1465443b0);
}
}   // namespace f4m_142af88c0

// @f4 0x142af88d0
namespace f4m_142af88d0 {
// src: PC_PDB_2019 0x142af88d0
// Dynamic initializer of the 255-entry request pool in bhkCollisionQuery.cpp.

struct RequestEntry
{
    __m128 from;          // 0x00
    __m128 to;            // 0x10
    __m128 unset;         // 0x20
    void* owner;          // 0x30
    void* filter;         // 0x38
    unsigned int state;   // 0x40
    unsigned int type;    // 0x44
    unsigned int handle;  // 0x48
    unsigned int pad;     // 0x4c
};

extern RequestEntry DAT_14654f3c0[255];
extern __m128 DAT_143828470;

void FUN_142c00580();
void FUN_142936bcc(void (*callback)());

void FUN_142af88d0()
{
    __m128 zero = DAT_143828470;
    RequestEntry* entry = DAT_14654f3c0;
    int remaining = 255;

    do
    {
        --remaining;
        entry->from = zero;
        entry->to = zero;
        entry->owner = 0;
        entry->filter = 0;
        entry->state = 0;
        entry->handle = 0xffffffff;
        entry->type = 7;
        ++entry;
    } while (remaining >= 0);

    FUN_142936bcc(&FUN_142c00580);
}
}   // namespace f4m_142af88d0

// @f4 0x142af8930
namespace f4m_142af8930 {
// src: reasoned from the collision result's invalid body and material identifiers.
struct hknpBodyIdTag;
struct hknpMaterialIdTag;
typedef hkHandle<uint32_t, 0x7fffffff, hknpBodyIdTag> hknpBodyId;
typedef hkHandle<uint16_t, 0xffff, hknpMaterialIdTag> hknpMaterialId;

// src: PC_PDB_2019, with field names inferred from the collision result layout.
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() throw();

        hknpBodyId bodyId;
        hknpMaterialId materialId;
        uint32_t shapeKey;
        uint32_t collisionFilterInfo;
        uint64_t userData;
    };

    hknpCollisionResult() throw()
    {
        querySpecificData = 0;
        position.setZero();
        normal.setZero();
        fraction = 3.40282e+38f;
        queryBodyInfo.bodyId = hknpBodyId::invalid();
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.materialId = hknpMaterialId::invalid();
        queryBodyInfo.collisionFilterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId = hknpBodyId::invalid();
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.materialId = hknpMaterialId::invalid();
        hitBodyInfo.collisionFilterInfo = 0;
        hitBodyInfo.userData = 0;
    }

    hkVector4f position;
    hkVector4f normal;
    float fraction;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t querySpecificData;
};

extern hknpCollisionResult DAT_1465543c0[256];

// src: PC_PDB_2019 0x142af86e0
void FUN_142af8930()
{
    ::new (DAT_1465543c0) hknpCollisionResult[256];
}
}   // namespace f4m_142af8930

// @f4 0x142af89f0
namespace f4m_142af89f0 {
// Static initializer: with the thread's context value temporarily set to 99, registers the setting at
// DAT_143854f60 with the INI setting collection, then queues its exit-time teardown.

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct SettingCollectionBase
{
	virtual void Unk00();
	virtual void AddSetting(void* a_setting);
};

extern SettingCollectionBase* DAT_145edb528;

struct SettingData
{
	uint64_t unk00;  // 00
};

extern SettingData DAT_143854f60;

void FUN_140024120();
void FUN_142c00600();
int FUN_142936bcc(void (*a_func)());

void FUN_142af89f0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->AddSetting(&DAT_143854f60);
	DAT_146a8c9c0 = saved;
	FUN_142936bcc(FUN_142c00600);
}
}   // namespace f4m_142af89f0

// @f4 0x142af8a50
namespace f4m_142af8a50 {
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
extern Setting DAT_143854f48;   // INISetting "bDrawVDBContactResults:CollisionQuery"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c00640();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawVDBContactResults:CollisionQuery": registers it with the INISettingCollection.
// src: STRING "bDrawVDBContactResults:CollisionQuery" (the key of the setting at DAT_143854f48)
void InitINISetting_bDrawVDBContactResults_CollisionQuery()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143854f48);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c00640);
}
}   // namespace f4m_142af8a50

// @f4 0x142af8ab0
namespace f4m_142af8ab0 {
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
extern Setting DAT_143854f30;   // INISetting "bDrawVDBRaycastResults:CollisionQuery"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c00680();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawVDBRaycastResults:CollisionQuery": registers it with the INISettingCollection.
// src: STRING "bDrawVDBRaycastResults:CollisionQuery" (the key of the setting at DAT_143854f30)
void InitINISetting_bDrawVDBRaycastResults_CollisionQuery()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143854f30);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c00680);
}
}   // namespace f4m_142af8ab0

// @f4 0x142af8b10
namespace f4m_142af8b10 {
struct INISetting;

struct INISettings
{
    virtual void Destroy();
    virtual void Add(INISetting* setting);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern INISettings* DAT_145edb528;
extern INISetting DAT_143854f18;

void FUN_140024120();
void FUN_142c006c0();
int FUN_142936bcc(void (*cleanup)());

int FUN_142af8b10()
{
    int32_t* context = &DAT_146a8c9c0;
    int32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143854f18);
    *context = previous;

    return FUN_142936bcc(FUN_142c006c0);
}
}   // namespace f4m_142af8b10

// @f4 0x142af8b70
namespace f4m_142af8b70 {
extern float DAT_143854f10;
extern float DAT_1465443a8;

// Derives one global setting from another at startup.
void FUN_142af8b70()
{
    DAT_1465443a8 = 1.0f / DAT_143854f10;
}
}   // namespace f4m_142af8b70

// @f4 0x142af8b90
namespace f4m_142af8b90 {
extern float DAT_1465443a8;
extern float DAT_1465653c0;
extern float DAT_1465653c4;
extern float DAT_1465653c8;

void FUN_142af8b90()
{
	DAT_1465653c0 = DAT_1465443a8;
	DAT_1465653c4 = DAT_1465443a8;
	DAT_1465653c8 = DAT_1465443a8;
}
}   // namespace f4m_142af8b90

// @f4 0x142af8bc0
namespace f4m_142af8bc0 {
extern float DAT_143854fac;
extern float DAT_1465653d0;

// Derives one global setting from another at startup.
void FUN_142af8bc0()
{
    DAT_1465653d0 = 1.0f / DAT_143854fac;
}
}   // namespace f4m_142af8bc0

// @f4 0x142af8be0
namespace f4m_142af8be0 {
extern float DAT_1465653d0;
extern float DAT_1465653e0;
extern float DAT_1465653e4;
extern float DAT_1465653e8;

void FUN_142af8be0()
{
	DAT_1465653e0 = DAT_1465653d0;
	DAT_1465653e4 = DAT_1465653d0;
	DAT_1465653e8 = DAT_1465653d0;
}
}   // namespace f4m_142af8be0

// @f4 0x142af8c10
namespace f4m_142af8c10 {
struct GlobalObject;
extern GlobalObject DAT_1438550a8;
void FUN_141b10d00(GlobalObject* object);
void FUN_142c00700();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142af8c10()
{
    FUN_141b10d00(&DAT_1438550a8);
    return FUN_142936bcc(FUN_142c00700);
}
}   // namespace f4m_142af8c10

// @f4 0x142af8c30
namespace f4m_142af8c30 {
extern int DAT_1465653fc;

void FUN_142af8c30()
{
    DAT_1465653fc = 0;
}
}   // namespace f4m_142af8c30

// @f4 0x142af8c40
namespace f4m_142af8c40 {
extern float DAT_143854ff0;
extern float DAT_1465653f0;

// Derives one global setting from another at startup.
void FUN_142af8c40()
{
    DAT_1465653f0 = 1.0f / DAT_143854ff0;
}
}   // namespace f4m_142af8c40

// @f4 0x142af8c60
namespace f4m_142af8c60 {
extern float DAT_1465653f0;
extern float DAT_146565400;
extern float DAT_146565404;
extern float DAT_146565408;

void FUN_142af8c60()
{
	DAT_146565400 = DAT_1465653f0;
	DAT_146565404 = DAT_1465653f0;
	DAT_146565408 = DAT_1465653f0;
}
}   // namespace f4m_142af8c60

// @f4 0x142af8c90
namespace f4m_142af8c90 {
extern int DAT_146565444;

void FUN_142af8c90()
{
    DAT_146565444 = 0;
}
}   // namespace f4m_142af8c90

// @f4 0x142af8ca0
namespace f4m_142af8ca0 {
void FUN_142c00760();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af8ca0()
{
    FUN_142936bcc(FUN_142c00760);
}
}   // namespace f4m_142af8ca0

// @f4 0x142af8cb0
namespace f4m_142af8cb0 {
extern int DAT_14656544c;

void FUN_142af8cb0()
{
    DAT_14656544c = 0;
}
}   // namespace f4m_142af8cb0

// @f4 0x142af8cc0
namespace f4m_142af8cc0 {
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
extern Setting DAT_143855208;   // INISetting "bHavokDebug:HAVOK"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c007c0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bHavokDebug:HAVOK": registers it with the INISettingCollection.
// src: STRING "bHavokDebug:HAVOK" (the key of the setting at DAT_143855208)
void InitINISetting_bHavokDebug_HAVOK()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143855208);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c007c0);
}
}   // namespace f4m_142af8cc0

// @f4 0x142af8d20
namespace f4m_142af8d20 {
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
extern Setting DAT_1438551f0;   // INISetting "bRegisterAllVDBViewers:HAVOK"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c00800();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRegisterAllVDBViewers:HAVOK": registers it with the INISettingCollection.
// src: STRING "bRegisterAllVDBViewers:HAVOK" (the key of the setting at DAT_1438551f0)
void InitINISetting_bRegisterAllVDBViewers_HAVOK()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438551f0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c00800);
}
}   // namespace f4m_142af8d20

// @f4 0x142af8d80
namespace f4m_142af8d80 {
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
extern Setting DAT_143855220;   // INISetting "bshowDisabledAsserts:HAVOK"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c00840();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bshowDisabledAsserts:HAVOK": registers it with the INISettingCollection.
// src: STRING "bshowDisabledAsserts:HAVOK" (the key of the setting at DAT_143855220)
void InitINISetting_bshowDisabledAsserts_HAVOK()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143855220);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c00840);
}
}   // namespace f4m_142af8d80

// @f4 0x142af8de0
namespace f4m_142af8de0 {
extern float DAT_1438551d8;
extern float DAT_146565428;

// Derives one global setting from another at startup.
void FUN_142af8de0()
{
    DAT_146565428 = 1.0f / DAT_1438551d8;
}
}   // namespace f4m_142af8de0

// @f4 0x142af8e00
namespace f4m_142af8e00 {
extern float DAT_146565428;
extern float DAT_146565460;
extern float DAT_146565464;
extern float DAT_146565468;

void FUN_142af8e00()
{
	DAT_146565460 = DAT_146565428;
	DAT_146565464 = DAT_146565428;
	DAT_146565468 = DAT_146565428;
}
}   // namespace f4m_142af8e00

// @f4 0x142af8e30
namespace f4m_142af8e30 {
extern float DAT_1438551d8;
extern float DAT_146565450;
extern float DAT_146565454;
extern float DAT_146565458;

void FUN_142af8e30()
{
	DAT_146565450 = DAT_1438551d8;
	DAT_146565454 = DAT_1438551d8;
	DAT_146565458 = DAT_1438551d8;
}
}   // namespace f4m_142af8e30

// @f4 0x142af8e60
namespace f4m_142af8e60 {
extern __m128 DAT_142dd1ef0;
extern __m128 DAT_146565480;

// src: REASONED; Copies the static scalar value.
void FUN_142af8e60() {
    DAT_146565480 = DAT_142dd1ef0;
}
}   // namespace f4m_142af8e60

// @f4 0x142af8e70
namespace f4m_142af8e70 {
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
extern Setting DAT_143855240;   // INISetting "bUseCharRBExtrapolation:HAVOK"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c00880();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCharRBExtrapolation:HAVOK": registers it with the INISettingCollection.
// src: STRING "bUseCharRBExtrapolation:HAVOK" (the key of the setting at DAT_143855240)
void InitINISetting_bUseCharRBExtrapolation_HAVOK()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143855240);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c00880);
}
}   // namespace f4m_142af8e70

// @f4 0x142af8ed0
namespace f4m_142af8ed0 {
extern float DAT_143855238;
extern float DAT_146565470;

// Derives one global setting from another at startup.
void FUN_142af8ed0()
{
    DAT_146565470 = 1.0f / DAT_143855238;
}
}   // namespace f4m_142af8ed0

// @f4 0x142af8ef0
namespace f4m_142af8ef0 {
extern float DAT_146565470;
extern float DAT_146565490;
extern float DAT_146565494;
extern float DAT_146565498;

void FUN_142af8ef0()
{
	DAT_146565490 = DAT_146565470;
	DAT_146565494 = DAT_146565470;
	DAT_146565498 = DAT_146565470;
}
}   // namespace f4m_142af8ef0

// @f4 0x142af8f20
namespace f4m_142af8f20 {
extern float DAT_143855450;
extern float DAT_1465654a0;

// Derives one global setting from another at startup.
void FUN_142af8f20()
{
    DAT_1465654a0 = 1.0f / DAT_143855450;
}
}   // namespace f4m_142af8f20

// @f4 0x142af8f40
namespace f4m_142af8f40 {
extern float DAT_1465654a0;
extern float DAT_1465654b0;
extern float DAT_1465654b4;
extern float DAT_1465654b8;

void FUN_142af8f40()
{
	DAT_1465654b0 = DAT_1465654a0;
	DAT_1465654b4 = DAT_1465654a0;
	DAT_1465654b8 = DAT_1465654a0;
}
}   // namespace f4m_142af8f40

// @f4 0x142af8f70
namespace f4m_142af8f70 {
void DAT_142c008c0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142af8f70()
{
    return FUN_142936bcc(DAT_142c008c0);
}
}   // namespace f4m_142af8f70

// @f4 0x142af8f80
namespace f4m_142af8f80 {
void DAT_142c008d0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142af8f80()
{
    return FUN_142936bcc(DAT_142c008d0);
}
}   // namespace f4m_142af8f80

// @f4 0x142af8f90
namespace f4m_142af8f90 {
void DAT_142c008e0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142af8f90()
{
    return FUN_142936bcc(DAT_142c008e0);
}
}   // namespace f4m_142af8f90

// @f4 0x142af8fc0
namespace f4m_142af8fc0 {
extern float DAT_14656551c;
extern float DAT_1465654fc;

// Derives one global setting from another at startup.
void FUN_142af8fc0()
{
    DAT_1465654fc = DAT_14656551c * 10.0f;
}
}   // namespace f4m_142af8fc0

// @f4 0x142af8fe0
namespace f4m_142af8fe0 {
extern float DAT_14656551c;
extern float DAT_1465654dc;

// Derives one global setting from another at startup.
void FUN_142af8fe0()
{
    DAT_1465654dc = DAT_14656551c * 120.0f;
}
}   // namespace f4m_142af8fe0
