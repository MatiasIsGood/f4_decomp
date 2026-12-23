// src/f4staging/f4blk_141dc0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dc9000
namespace f4m_141dc9000 {
// Empty stub: returns immediately without touching any state.
void FUN_141dc9000() {
}
}   // namespace f4m_141dc9000

// @f4 0x141dc9010
namespace f4m_141dc9010 {
// Empty stub: returns immediately without touching any state.
void FUN_141dc9010() {
}
}   // namespace f4m_141dc9010

// @f4 0x141dc9020
namespace f4m_141dc9020 {
void FUN_141dc9020(int64_t argument1)
{
  if ((*(int64_t *)(argument1 + 0x38) != 0) && (*(char *)(argument1 + 0x138) != '\0')) {
    *(uint8_t *)(argument1 + 0x138) = 0;
  }
  return;
}
}   // namespace f4m_141dc9020

// @f4 0x141dc9040
namespace f4m_141dc9040 {
struct Object_141dc9040
{
    uint8_t unk00[0xb0];   
    __m128 field_b0;       
};

void FUN_141dc9040(Object_141dc9040* obj)
{
    obj->field_b0 = _mm_setzero_ps();
}
}   // namespace f4m_141dc9040

// @f4 0x141dc9050
namespace f4m_141dc9050 {
// src: PC_PDB_2019 0x141dc9050  
struct FUN_141dc9050
{
    uint8_t pad0[0x30];   // 0x00
    int value;                // 0x30
    void set(int v);
};

void FUN_141dc9050::set(int v)
{
    value = v;
}
}   // namespace f4m_141dc9050

// @f4 0x141dc9060
namespace f4m_141dc9060 {
// src: PC_PDB_2019 0x141dc9060  void hknpBSCharacterProxy::setCollisionFilterInfo(CFilter aiFilter)
struct FUN_141dc9060
{
    uint8_t pad0[0x34];   // 0x00
    int value;                // 0x34
    void set(int v);
};

void FUN_141dc9060::set(int v)
{
    value = v;
}
}   // namespace f4m_141dc9060

// @f4 0x141dc9070
namespace f4m_141dc9070 {
struct Quat_141dc9070
{
    __m128 xyz;                   
    __m128 w;                     
};

void FUN_141dc9070(Quat_141dc9070* out, const Quat_141dc9070* in)
{
    __m128 w = in->w;
    __m128 ww = _mm_shuffle_ps(w, w, 0xff);
    ww = _mm_mul_ps(ww, w);
    __m128i sign = _mm_setzero_si128();
    sign = _mm_insert_epi16(sign, 0x8000, 1);
    __m128 xyz = _mm_add_ps(ww, in->xyz);
    out->xyz = xyz;
    sign = _mm_shuffle_epi32(sign, 0x40);
    out->w = _mm_xor_ps(_mm_castsi128_ps(sign), in->w);
}
}   // namespace f4m_141dc9070

// @f4 0x141dc90a0
namespace f4m_141dc90a0 {
struct Record_141dc90a0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    int unke0;
    int unke4;
    int unke8;
    int unkec;
    int unkf0;
    int unkf4;
    int unkf8;
    int unkfc;
    int unk100;
    int unk104;
    int unk108;
    int unk10c;
    int unk110;
    int unk114;
    int unk118;
    int unk11c;
    int unk120;
    int unk124;
    int unk128;
};
void FUN_141dc90a0(Record_141dc90a0* record, int value)
{
    record->unk128 = value;
}
}   // namespace f4m_141dc90a0

// @f4 0x141dc90b0
namespace f4m_141dc90b0 {
struct hkVector4f
{
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

struct hkRotationf
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf
{
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpCharacterProxyInternals
{
public:
    void updatePhantom();
};

class hknpCharacterProxy
{
public:
    char pad00[0x38];
    void* m_world;
    hkTransformf m_transform;
protected:
    static hknpCharacterProxyInternals* getInternals(hknpCharacterProxy* proxy);
};

class hknpBSCharacterProxy : public hknpCharacterProxy
{
public:
    void setTransform(const hkTransformf& transform);
};

// src: PC_PDB_2019 0x141dc90b0
void hknpBSCharacterProxy::setTransform(const hkTransformf& transform)
{
    m_transform = transform;
    if (m_world)
        getInternals(this)->updatePhantom();
}
}   // namespace f4m_141dc90b0

// @f4 0x141dc9100
namespace f4m_141dc9100 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0xf8];
    unsigned char m138; // +0x138
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141dc9100(Object* apArg1, void* apArg2)
{
    if ((void*)apArg1->m38 != (void*)apArg2)
    {
        if (apArg1->m38 != 0)
        {
            void* value2 = apArg1->m38;
            if (apArg1->m138 != 0)
            {
                void* value = apArg1->m38;
                apArg1->m138 = 0;
                value2 = value;
            }
            HkRemoveReference(value2);
        }
        apArg1->m38 = apArg2;
        if (apArg2 != 0)
        {
            HkAddReference(apArg2);
        }
    }
}
}   // namespace f4m_141dc9100

// @f4 0x141dc91a0
namespace f4m_141dc91a0 {
// Empty stub: returns immediately without touching any state.
void FUN_141dc91a0() {
}
}   // namespace f4m_141dc91a0

// @f4 0x141dc91b0
namespace f4m_141dc91b0 {
struct hkAabb16
{
    unsigned __int64 m_min;
    unsigned __int64 m_max;
};

// The handle of a rigid body of the physics world.
class hknpBodyId
{
public:
    operator int() const { return m_storage; }

    int m_storage;
};

// The handle of a motion of the physics world.
class hknpMotionId
{
public:
    int m_storage;
};

// The handle of a material of the physics world.
class hknpMaterialId
{
public:
    short m_storage;
};

// The handle of a body quality.
class hknpBodyQualityId
{
public:
    char m_storage;
};

// A rigid body of the physics world.
class hknpBody
{
public:
    enum SpuFlagsEnum
    {
    };

    hkTransformf m_transform;           // 0x00
    unsigned int m_flags;               // 0x40 (hknpCollisionFlags)
    unsigned int m_collisionFilterInfo; // 0x44
    const void* m_shape;                // 0x48 (const hknpShape*)
    hkAabb16 m_aabb;                    // 0x50
    hknpBodyId m_id;                    // 0x60
    hknpBodyId m_nextAttachedBodyId;    // 0x64
    hknpMotionId m_motionId;            // 0x68
    unsigned int m_broadPhaseId;        // 0x6C
    hknpMaterialId m_materialId;        // 0x70
    hknpBodyQualityId m_qualityId;      // 0x72
    unsigned char m_timAngle;           // 0x73
    unsigned short m_maxTimDistance;    // 0x74
    unsigned short m_maxContactDistance;// 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;                // 0x7C
    hkFlags<SpuFlagsEnum, unsigned char> m_spuFlags;           // 0x7E
    unsigned char m_shapeSizeDiv16;     // 0x7F
    hkPackedUnitVector<4> m_motionToBodyRotation;              // 0x80
    unsigned __int64 m_userData;        // 0x88
};

// Guards the world's data against concurrent access.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();           // src: PC_PDB_2019 0x1414b2500
    void releaseReadAccess();           // src: PC_PDB_2019 0x1414b2640

    unsigned __int64 unk00;             // 0x00
};

// Holds the read access of a thread safety check for a scope.
class hknpReadLock
{
public:
    hknpReadLock(hknpThreadSafetyCheck* a_pCheck) : m_pCheck(a_pCheck) { m_pCheck->acquireReadAccess(); }
    ~hknpReadLock() { m_pCheck->releaseReadAccess(); }

    hknpThreadSafetyCheck* m_pCheck;    // 0x00
};

// The physics world.
class hknpWorld
{
public:
    void* unk000;                       // 0x000
    void* unk008;                       // 0x008
    void* unk010;                       // 0x010
    void* unk018;                       // 0x018
    hknpBody* m_bodies;                 // 0x020
    void* unk028;                       // 0x028
    void* unk030;                       // 0x030
    void* unk038;                       // 0x038
    void* unk040;                       // 0x040
    void* unk048;                       // 0x048
    void* unk050;                       // 0x050
    void* unk058;                       // 0x058
    void* unk060;                       // 0x060
    void* unk068;                       // 0x068
    void* unk070;                       // 0x070
    void* unk078;                       // 0x078
    void* unk080;                       // 0x080
    void* unk088;                       // 0x088
    void* unk090;                       // 0x090
    void* unk098;                       // 0x098
    void* unk0A0;                       // 0x0A0
    void* unk0A8;                       // 0x0A8
    void* unk0B0;                       // 0x0B0
    void* unk0B8;                       // 0x0B8
    void* unk0C0;                       // 0x0C0
    void* unk0C8;                       // 0x0C8
    void* unk0D0;                       // 0x0D0
    void* unk0D8;                       // 0x0D8
    void* unk0E0;                       // 0x0E0
    void* unk0E8;                       // 0x0E8
    void* unk0F0;                       // 0x0F0
    void* unk0F8;                       // 0x0F8
    void* unk100;                       // 0x100
    void* unk108;                       // 0x108
    void* unk110;                       // 0x110
    void* unk118;                       // 0x118
    void* unk120;                       // 0x120
    void* unk128;                       // 0x128
    void* unk130;                       // 0x130
    void* unk138;                       // 0x138
    void* unk140;                       // 0x140
    void* unk148;                       // 0x148
    void* unk150;                       // 0x150
    void* unk158;                       // 0x158
    void* unk160;                       // 0x160
    void* unk168;                       // 0x168
    void* unk170;                       // 0x170
    void* unk178;                       // 0x178
    void* unk180;                       // 0x180
    void* unk188;                       // 0x188
    void* unk190;                       // 0x190
    void* unk198;                       // 0x198
    void* unk1A0;                       // 0x1A0
    void* unk1A8;                       // 0x1A8
    void* unk1B0;                       // 0x1B0
    void* unk1B8;                       // 0x1B8
    void* unk1C0;                       // 0x1C0
    void* unk1C8;                       // 0x1C8
    void* unk1D0;                       // 0x1D0
    void* unk1D8;                       // 0x1D8
    void* unk1E0;                       // 0x1E0
    void* unk1E8;                       // 0x1E8
    void* unk1F0;                       // 0x1F0
    void* unk1F8;                       // 0x1F8
    void* unk200;                       // 0x200
    void* unk208;                       // 0x208
    void* unk210;                       // 0x210
    void* unk218;                       // 0x218
    void* unk220;                       // 0x220
    void* unk228;                       // 0x228
    void* unk230;                       // 0x230
    void* unk238;                       // 0x238
    void* unk240;                       // 0x240
    void* unk248;                       // 0x248
    void* unk250;                       // 0x250
    void* unk258;                       // 0x258
    void* unk260;                       // 0x260
    void* unk268;                       // 0x268
    void* unk270;                       // 0x270
    void* unk278;                       // 0x278
    void* unk280;                       // 0x280
    void* unk288;                       // 0x288
    void* unk290;                       // 0x290
    void* unk298;                       // 0x298
    void* unk2A0;                       // 0x2A0
    void* unk2A8;                       // 0x2A8
    void* unk2B0;                       // 0x2B0
    void* unk2B8;                       // 0x2B8
    void* unk2C0;                       // 0x2C0
    void* unk2C8;                       // 0x2C8
    void* unk2D0;                       // 0x2D0
    void* unk2D8;                       // 0x2D8
    void* unk2E0;                       // 0x2E0
    void* unk2E8;                       // 0x2E8
    void* unk2F0;                       // 0x2F0
    void* unk2F8;                       // 0x2F8
    void* unk300;                       // 0x300
    void* unk308;                       // 0x308
    void* unk310;                       // 0x310
    void* unk318;                       // 0x318
    void* unk320;                       // 0x320
    void* unk328;                       // 0x328
    void* unk330;                       // 0x330
    void* unk338;                       // 0x338
    void* unk340;                       // 0x340
    void* unk348;                       // 0x348
    void* unk350;                       // 0x350
    void* unk358;                       // 0x358
    void* unk360;                       // 0x360
    void* unk368;                       // 0x368
    void* unk370;                       // 0x370
    void* unk378;                       // 0x378
    void* unk380;                       // 0x380
    void* unk388;                       // 0x388
    void* unk390;                       // 0x390
    void* unk398;                       // 0x398
    void* unk3A0;                       // 0x3A0
    void* unk3A8;                       // 0x3A8
    void* unk3B0;                       // 0x3B0
    void* unk3B8;                       // 0x3B8
    void* unk3C0;                       // 0x3C0
    void* unk3C8;                       // 0x3C8
    void* unk3D0;                       // 0x3D0
    void* unk3D8;                       // 0x3D8
    void* unk3E0;                       // 0x3E0
    void* unk3E8;                       // 0x3E8
    void* unk3F0;                       // 0x3F0
    void* unk3F8;                       // 0x3F8
    void* unk400;                       // 0x400
    void* unk408;                       // 0x408
    void* unk410;                       // 0x410
    void* unk418;                       // 0x418
    void* unk420;                       // 0x420
    void* unk428;                       // 0x428
    void* unk430;                       // 0x430
    void* unk438;                       // 0x438
    void* unk440;                       // 0x440
    void* unk448;                       // 0x448
    void* unk450;                       // 0x450
    void* unk458;                       // 0x458
    void* unk460;                       // 0x460
    void* unk468;                       // 0x468
    void* unk470;                       // 0x470
    void* unk478;                       // 0x478
    void* unk480;                       // 0x480
    void* unk488;                       // 0x488
    void* unk490;                       // 0x490
    void* unk498;                       // 0x498
    void* unk4A0;                       // 0x4A0
    void* unk4A8;                       // 0x4A8
    void* unk4B0;                       // 0x4B0
    void* unk4B8;                       // 0x4B8
    void* unk4C0;                       // 0x4C0
    void* unk4C8;                       // 0x4C8
    void* unk4D0;                       // 0x4D0
    void* unk4D8;                       // 0x4D8
    void* unk4E0;                       // 0x4E0
    void* unk4E8;                       // 0x4E8
    void* unk4F0;                       // 0x4F0
    void* unk4F8;                       // 0x4F8
    void* unk500;                       // 0x500
    void* unk508;                       // 0x508
    void* unk510;                       // 0x510
    void* unk518;                       // 0x518
    void* unk520;                       // 0x520
    void* unk528;                       // 0x528
    void* unk530;                       // 0x530
    void* unk538;                       // 0x538
    void* unk540;                       // 0x540
    void* unk548;                       // 0x548
    void* unk550;                       // 0x550
    void* unk558;                       // 0x558
    void* unk560;                       // 0x560
    void* unk568;                       // 0x568
    void* unk570;                       // 0x570
    void* unk578;                       // 0x578
    void* unk580;                       // 0x580
    void* unk588;                       // 0x588
    void* unk590;                       // 0x590
    void* unk598;                       // 0x598
    void* unk5A0;                       // 0x5A0
    void* unk5A8;                       // 0x5A8
    void* unk5B0;                       // 0x5B0
    void* unk5B8;                       // 0x5B8
    void* unk5C0;                       // 0x5C0
    void* unk5C8;                       // 0x5C8
    void* unk5D0;                       // 0x5D0
    void* unk5D8;                       // 0x5D8
    void* unk5E0;                       // 0x5E0
    void* unk5E8;                       // 0x5E8
    void* unk5F0;                       // 0x5F0
    void* unk5F8;                       // 0x5F8
    void* unk600;                       // 0x600
    void* unk608;                       // 0x608
    void* unk610;                       // 0x610
    void* unk618;                       // 0x618
    void* unk620;                       // 0x620
    void* unk628;                       // 0x628
    void* unk630;                       // 0x630
    void* unk638;                       // 0x638
    void* unk640;                       // 0x640
    void* unk648;                       // 0x648
    void* unk650;                       // 0x650
    void* unk658;                       // 0x658
    void* unk660;                       // 0x660
    void* unk668;                       // 0x668
    void* unk670;                       // 0x670
    void* unk678;                       // 0x678
    void* unk680;                       // 0x680
    void* unk688;                       // 0x688
    mutable hknpThreadSafetyCheck m_threadSafety;   // 0x690

    const hknpBody& getBody(hknpBodyId a_bodyId) const;   // src: PC_PDB_2019 0x140067ee0
};

const hknpBody& hknpWorld::getBody(hknpBodyId a_bodyId) const
{
    hknpReadLock lock(&m_threadSafety);
    return m_bodies[a_bodyId];
}

// The character of the physics world that a rigid body simulates.
class hknpCharacterProxy
{
public:
    void* unk000;                      // 0x000
    void* unk008;                      // 0x008
    void* unk010;                      // 0x010
    void* unk018;                      // 0x018
    void* unk020;                      // 0x020
    void* unk028;                      // 0x028
    hknpBodyId m_bodyId;                // 0x30
    unsigned int m_collisionFilterInfo; // 0x34
    hknpWorld* m_pWorld;                // 0x38
    void* unk040;                      // 0x040
    void* unk048;                      // 0x048
    void* unk050;                      // 0x050
    void* unk058;                      // 0x058
    void* unk060;                      // 0x060
    void* unk068;                      // 0x068
    void* unk070;                      // 0x070
    void* unk078;                      // 0x078
    void* unk080;                      // 0x080
    void* unk088;                      // 0x088
    void* unk090;                      // 0x090
    void* unk098;                      // 0x098
    void* unk0A0;                      // 0x0A0
    void* unk0A8;                      // 0x0A8
    void* unk0B0;                      // 0x0B0
    void* unk0B8;                      // 0x0B8
    void* unk0C0;                      // 0x0C0
    void* unk0C8;                      // 0x0C8
    void* unk0D0;                      // 0x0D0
    void* unk0D8;                      // 0x0D8
    void* unk0E0;                      // 0x0E0
    void* unk0E8;                      // 0x0E8
    void* unk0F0;                      // 0x0F0
    void* unk0F8;                      // 0x0F8
    void* unk100;                      // 0x100
    void* unk108;                      // 0x108
    void* unk110;                      // 0x110
    void* unk118;                      // 0x118
    void* unk120;                      // 0x120
    void* unk128;                      // 0x128

protected:
    void addCharacterProperty();        // src: PC_PDB_2019 0x141a6e200
};

// A character of the game.
class hknpBSCharacterProxy : public hknpCharacterProxy
{
public:
    void* m_userData;                   // 0x130 (304)
    bool m_subscribedToWorld;           // 0x138 (312)

    void syncBody();                    // src: PC_PDB_2019 0x141dc91b0
};

void hknpBSCharacterProxy::syncBody()
{
    hknpWorld* pWorld = m_pWorld;
    if (pWorld && m_bodyId != 0x7fffffff)
    {
        m_collisionFilterInfo = pWorld->getBody(m_bodyId).m_collisionFilterInfo;
        addCharacterProperty();
    }
    else
    {
        m_collisionFilterInfo = 0;
    }
}
}   // namespace f4m_141dc91b0

// @f4 0x141dc9240
namespace f4m_141dc9240 {
extern uint64_t FUN_141a6e260(void);
extern void FUN_141a6ebe0(uint64_t);

void FUN_141dc9240(int64_t argument1)
{
  uint64_t value1;

  if (*(int64_t *)(argument1 + 0x38) == 0) {
    return;
  }
  value1 = FUN_141a6e260();
  FUN_141a6ebe0((uint64_t)(value1));
  return;
}
}   // namespace f4m_141dc9240

// @f4 0x141dc9270
namespace f4m_141dc9270 {
// Empty stub: returns immediately without touching any state.
void FUN_141dc9270() {
}
}   // namespace f4m_141dc9270

// @f4 0x141dc9280
namespace f4m_141dc9280 {
// FUN_141dc9280: passes its argument to FUN_141a6e260 and that result on to FUN_141a8ae50.
// src: reasoned (name unknown)
void* FUN_141a6e260(void* a_value);
void FUN_141a8ae50(void* a_value);

void FUN_141dc9280(void* a_value)
{
    FUN_141a8ae50(FUN_141a6e260(a_value));
}
}   // namespace f4m_141dc9280

// @f4 0x141dc92b0
namespace f4m_141dc92b0 {
// Does nothing (an empty override or callback).
void FUN_141dc92b0()
{
}
}   // namespace f4m_141dc92b0

// @f4 0x141dc92c0
namespace f4m_141dc92c0 {
// Does nothing (an empty override or callback).
void FUN_141dc92c0()
{
}
}   // namespace f4m_141dc92c0

// @f4 0x141dc92d0
namespace f4m_141dc92d0 {
// Does nothing (an empty override or callback).
void FUN_141dc92d0()
{
}
}   // namespace f4m_141dc92d0

// @f4 0x141dc92e0
namespace f4m_141dc92e0 {
// Does nothing (an empty override or callback).
void FUN_141dc92e0()
{
}
}   // namespace f4m_141dc92e0

// @f4 0x141dc92f0
namespace f4m_141dc92f0 {
extern __declspec(thread) volatile int DAT_146a8c9c0;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void FUN_141dc92f0()
{
    DAT_146a8c9c0 = DAT_146a8c9c0;
}
}   // namespace f4m_141dc92f0

// @f4 0x141dc9320
namespace f4m_141dc9320 {
// Does nothing (an empty override or callback).
void FUN_141dc9320()
{
}
}   // namespace f4m_141dc9320

// @f4 0x141dc9330
namespace f4m_141dc9330 {
// Does nothing (an empty override or callback).
void FUN_141dc9330()
{
}
}   // namespace f4m_141dc9330

// @f4 0x141dc9340
namespace f4m_141dc9340 {
// Does nothing (an empty override or callback).
void FUN_141dc9340()
{
}
}   // namespace f4m_141dc9340

// @f4 0x141dc9350
namespace f4m_141dc9350 {
// Does nothing (an empty override or callback).
void FUN_141dc9350()
{
}
}   // namespace f4m_141dc9350

// @f4 0x141dc9360
namespace f4m_141dc9360 {
// Always returns -1.
int32_t FUN_141dc9360()
{
    return -1;
}
}   // namespace f4m_141dc9360

// @f4 0x141dc9370
namespace f4m_141dc9370 {
extern void* DAT_146565420;

void FUN_141dc9370(void* rcx)
{
    DAT_146565420 = rcx;
}
}   // namespace f4m_141dc9370

// @f4 0x141dc9380
namespace f4m_141dc9380 {
// Always false (a trivial override).
bool FUN_141dc9380()
{
    return false;
}
}   // namespace f4m_141dc9380

// @f4 0x141dc9390
namespace f4m_141dc9390 {
// Always false (a trivial override).
bool FUN_141dc9390()
{
    return false;
}
}   // namespace f4m_141dc9390

// @f4 0x141dc93a0
namespace f4m_141dc93a0 {
// Does nothing (an empty override or callback).
void FUN_141dc93a0()
{
}
}   // namespace f4m_141dc93a0

// @f4 0x141dc93b0
namespace f4m_141dc93b0 {
void FUN_141dc93b0()
{
}
}   // namespace f4m_141dc93b0

// @f4 0x141dc93c0
namespace f4m_141dc93c0 {
// Does nothing (an empty override or callback).
void FUN_141dc93c0()
{
}
}   // namespace f4m_141dc93c0

// @f4 0x141dc93d0
namespace f4m_141dc93d0 {
// Does nothing (an empty override or callback).
void FUN_141dc93d0()
{
}
}   // namespace f4m_141dc93d0

// @f4 0x141dc93e0
namespace f4m_141dc93e0 {
// Does nothing (an empty override or callback).
void FUN_141dc93e0()
{
}
}   // namespace f4m_141dc93e0

// @f4 0x141dc93f0
namespace f4m_141dc93f0 {
// Does nothing (an empty override or callback).
void FUN_141dc93f0()
{
}
}   // namespace f4m_141dc93f0

// @f4 0x141dc9400
namespace f4m_141dc9400 {
// Does nothing (an empty override or callback).
void FUN_141dc9400()
{
}
}   // namespace f4m_141dc9400

// @f4 0x141dc9410
namespace f4m_141dc9410 {
// Does nothing (an empty override or callback).
void FUN_141dc9410()
{
}
}   // namespace f4m_141dc9410

// @f4 0x141dc9770
namespace f4m_141dc9770 {
class Node_141dc9770
{
public:
    virtual void Dummy();
    virtual int GetId();
};

struct Result_141dc9770
{
    char pad[0x10];
    Node_141dc9770 node;
};

extern Node_141dc9770** DAT_1438551e0;
extern int DAT_1438551e8;
extern void* DAT_145b0a1a0;

int FUN_1419d1070(void* table, const char* name);

extern const char DAT_142e44018[];  // "NP Shapes (All)"
extern const char DAT_142dd1b60[];  // "NP Shapes"

inline bool HasShapeId_141dc9770(int i, const char* name)
{
    Node_141dc9770* node = DAT_1438551e0[i];
    int id = FUN_1419d1070(DAT_145b0a1a0, name);
    return node->GetId() == id;
}

Result_141dc9770* FUN_141dc9770()
{
    Result_141dc9770* result = 0;
    int i = 0;
    do
    {
        if (i >= DAT_1438551e8)
            break;
        if (HasShapeId_141dc9770(i, DAT_142e44018) || HasShapeId_141dc9770(i, DAT_142dd1b60))
        {
            Node_141dc9770* n = DAT_1438551e0[i];
            result = n ? (Result_141dc9770*)((char*)n - 0x10) : 0;
        }
        ++i;
    } while (!result);
    return result;
}
}   // namespace f4m_141dc9770

// @f4 0x141dc9850
namespace f4m_141dc9850 {
struct Target_141dc9850 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Apply(void* value, bool flag);
};

// Applies the value the second holder points to on the target the first holder points to (its virtual function 58,
// flag set); returns 1.
uint32_t FUN_141dc9850(Target_141dc9850** target, void** value)
{
    (*target)->Apply(*value, true);
    return 1;
}
}   // namespace f4m_141dc9850

// @f4 0x141dc98f0
namespace f4m_141dc98f0 {
// Constructors initialising the rigid-body controller's cinfo object.  src: RTTI
extern "C" void FUN_141d96170(void* self, bool a, bool b);
extern "C" void FUN_141a712f0(void* self);

// The vtable-bearing cinfo types.  src: RTTI
struct bhkCharacterRigidBodyCinfo {
    virtual void vf() {}
    bhkCharacterRigidBodyCinfo(int) {}
};

struct bhkCharRigidBodyControllerCinfo {
    virtual void vf() {}
    bhkCharRigidBodyControllerCinfo(int) {}
};

// Initialises a bhkCharRigidBodyControllerCinfo.  src: RTTI
extern "C" void* FUN_141dc98f0(void* self)
{
    __assume(self != nullptr);
    bhkCharRigidBodyControllerCinfo& obj = *static_cast<bhkCharRigidBodyControllerCinfo*>(self);
    FUN_141d96170(&obj, true, true);
    new (&obj) bhkCharRigidBodyControllerCinfo(0);
    char* memberBytes = reinterpret_cast<char*>(self) + 0xa0;
    __assume(memberBytes != nullptr);
    bhkCharacterRigidBodyCinfo& member = *reinterpret_cast<bhkCharacterRigidBodyCinfo*>(memberBytes);
    FUN_141a712f0(&member);
    new (&member) bhkCharacterRigidBodyCinfo(0);
    return self;
}
}   // namespace f4m_141dc98f0

// @f4 0x141dc9950
namespace f4m_141dc9950 {
struct Object
{
	void** pVtable;
	char pad08[0x98];
	void** pVtablea0;
};
extern void* DAT_142e44358[];
extern void* DAT_142c4a7c0[];
void FUN_141d966a0(Object* apThis);

void FUN_141dc9950(Object* apThis)
{
	apThis->pVtable = DAT_142e44358;
	apThis->pVtablea0 = DAT_142c4a7c0;
	FUN_141d966a0(apThis);
}
}   // namespace f4m_141dc9950

// @f4 0x141dc9980
namespace f4m_141dc9980 {
// Always returns zero.
float FUN_141dc9980()
{
    return 0.0f;
}
}   // namespace f4m_141dc9980

// @f4 0x141dc9990
namespace f4m_141dc9990 {
// Always returns zero.
float FUN_141dc9990()
{
    return 0.0f;
}
}   // namespace f4m_141dc9990

// @f4 0x141dc99a0
namespace f4m_141dc99a0 {
class bhkCharRigidBodyControllerCinfo;

// src: RTTI (slot 5 of bhkCharRigidBodyControllerCinfo's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dc99a0(bhkCharRigidBodyControllerCinfo* object)
{
}
}   // namespace f4m_141dc99a0

// @f4 0x141dc99b0
namespace f4m_141dc99b0 {
class bhkCharRigidBodyControllerCinfo;

// src: RTTI (slot 1 of bhkCharRigidBodyControllerCinfo's vtable); the function's name is not known. Stores the 16-byte
// vector it is given at +0xD0.
void FUN_141dc99b0(bhkCharRigidBodyControllerCinfo* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(reinterpret_cast<char*>(object) + 0xD0) = *value;
}
}   // namespace f4m_141dc99b0

// @f4 0x141dc99d0
namespace f4m_141dc99d0 {
class bhkCharRigidBodyControllerCinfo;

// src: RTTI (slot 2 of bhkCharRigidBodyControllerCinfo's vtable); the function's name is not known. Stores the 16-byte
// vector it is given at +0xE0.
void FUN_141dc99d0(bhkCharRigidBodyControllerCinfo* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(reinterpret_cast<char*>(object) + 0xE0) = *value;
}
}   // namespace f4m_141dc99d0

// @f4 0x141dc99f0
namespace f4m_141dc99f0 {
extern float DAT_142c48d60;

float FUN_141dc99f0()
{
    return DAT_142c48d60;
}
}   // namespace f4m_141dc99f0

// @f4 0x141dc9a00
namespace f4m_141dc9a00 {
class bhkCharRigidBodyControllerCinfo;

extern const void* DAT_142e44398[];
extern const void* DAT_142e44608[];
extern const void* DAT_142e44208[];
extern uint32_t DAT_146577360;

// Rigid-body wrapper embedded in the controller; its base part is built out of line.
struct bhkCharacterRigidBody
{
    const void* const* vtable;
    uint32_t refCount;
    uint32_t unk0C;
    void* unk10;
};

// Collector of query hits, built out of line with its capacity.
struct HitCollector
{
    void FUN_141e1ae70(int32_t capacity, void* unk1, void* unk2);
};

void FUN_141b94ee0(bhkCharacterRigidBody* object);

// Character-controller base part (vtable plus state), built out of line from the construction info.
struct CharacterControllerBase
{
    CharacterControllerBase(const bhkCharRigidBodyControllerCinfo& cinfo) { FUN_141d97ca0(cinfo); }

    void FUN_141d97ca0(const bhkCharRigidBodyControllerCinfo& cinfo);

    const void* const* vtable;
    uint8_t unk008[0x448];
};

// Rigid-body listener interface part: vtable plus a two-halfword header.
struct ListenerBase
{
    ListenerBase() : unk08(1), unk0A(0xffff) {}

    const void* const* vtable;
    uint16_t unk08;
    uint16_t unk0A;
    uint32_t unk0C;
};

struct bhkCharRigidBodyController : CharacterControllerBase, ListenerBase
{
    bhkCharRigidBodyController(const bhkCharRigidBodyControllerCinfo& cinfo);

    void FUN_141dca7d0(const bhkCharRigidBodyControllerCinfo& cinfo);

    bhkCharacterRigidBody rigidBody;
    uint64_t unk478;
    HitCollector collector;
};

// src: RTTI
bhkCharRigidBodyController::bhkCharRigidBodyController(const bhkCharRigidBodyControllerCinfo& cinfo) : CharacterControllerBase(cinfo)
{
    CharacterControllerBase::vtable = DAT_142e44398;
    ListenerBase::vtable = DAT_142e44608;
    FUN_141b94ee0(&rigidBody);
    rigidBody.vtable = DAT_142e44208;
    rigidBody.unk10 = 0;
    ++DAT_146577360;
    collector.FUN_141e1ae70(0x7fffffff, 0, 0);
    FUN_141dca7d0(cinfo);
}
}   // namespace f4m_141dc9a00

// @f4 0x141dc9c10
namespace f4m_141dc9c10 {
struct Arg1;

struct Arg1
{
	char pad00[0x98];
	unsigned int u98;
};



void FUN_141dc9c10(void*, Arg1* apArg1)
{
	apArg1->u98 = 0;
}
}   // namespace f4m_141dc9c10

// @f4 0x141dc9f10
namespace f4m_141dc9f10 {
// src: RTTI
class hknpWorld;

// src: PC_PDB_2019 hkcdManifold4
struct hkcdManifold4 {
    int m_numPoints;
    float m_minimumDistance;
    char pad08[8];
    __m128 m_normal;
    __m128 m_weldNormal;
    float m_distances[4];
    __m128 m_positions[4];
};

// src: PC_PDB_2019 hknpEventHandlerInput
struct hknpEventHandlerInput {
    hknpWorld* m_world;
    void* m_solverData;
    void* m_commandWriter;
    void* m_simulationThreadContext;
    unsigned int m_bodiesAreReversed;
};

// src: PC_PDB_2019 hknpEvent
struct hknpEvent {
    uint16_t unk00[3];
};

// src: symbol map
struct hknpBodyId {
    uint32_t m_value;
};

// src: PC_PDB_2019 hknpBinaryBodyEvent
struct hknpBinaryBodyEvent : hknpEvent {
    hknpBodyId m_bodyIds[2];
};

// src: PC_PDB_2019 hknpContactSolverEvent
struct hknpContactSolverEvent : hknpBinaryBodyEvent {
    void calculateContactPointPositions(hknpWorld* apWorld, hkcdManifold4* apManifold) const;  // src: PC_PDB_2019 0x1416dbd90
};

// src: PC_PDB_2019 bhkNonSupportContactEvent
class bhkNonSupportContactEvent {
public:
    __m128 m_contactPoint;
    hknpBodyId m_obstacleId;
    hknpWorld* m_pWorld;
};

// src: symbol map
template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);  // src: PC_PDB_2019 0x141dc8070
};

struct CharacterData_141dc9f10 {
    char unk00[0x40];
    float maxDot;
};

// src: RTTI
class bhkCharRigidBodyController {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65_141dc9f10(hknpBodyId& arBodyId);

    void OnContactImpulseEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);

    char unk008[0x80];
    BSTEventSource<bhkNonSupportContactEvent> unk088;
    char unk089[0x147];
    __m128 hkUp;
    char unk1E0[0x290];
    CharacterData_141dc9f10* unk470;
};

// src: PC_PDB_2019 0x141dc9f10
void bhkCharRigidBodyController::OnContactImpulseEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent)
{
    const hknpContactSolverEvent& contact = static_cast<const hknpContactSolverEvent&>(arEvent);
    hknpBodyId myId;
    V65_141dc9f10(myId);
    if (contact.m_bodyIds[arInput.m_bodiesAreReversed].m_value == myId.m_value) {
        const hknpBodyId otherId = contact.m_bodyIds[1 - arInput.m_bodiesAreReversed];
        hkcdManifold4 manifold;
        contact.calculateContactPointPositions(arInput.m_world, &manifold);
        const CharacterData_141dc9f10* pData = unk470;
        if (otherId.m_value != 0x7fffffff) {
            const __m128 product = _mm_mul_ps(hkUp, manifold.m_normal);
            const __m128 sum = _mm_add_ps(
                _mm_add_ps(_mm_shuffle_ps(product, product, 0x55), _mm_shuffle_ps(product, product, 0)),
                _mm_shuffle_ps(product, product, 0xaa));
            float dot = _mm_cvtss_f32(sum);
            if (arInput.m_bodiesAreReversed) {
                dot *= -1.0f;
            }
            if (!(dot > pData->maxDot)) {
                bhkNonSupportContactEvent event;
                event.m_obstacleId = otherId;
                event.m_contactPoint = manifold.m_positions[0];
                event.m_pWorld = arInput.m_world;
                unk088.Notify(event);
            }
        }
    }
}
}   // namespace f4m_141dc9f10
