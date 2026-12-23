#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "Setting.h"
#include "TESObjectREFR.h"

// src: PC_PDB_2019 0x140fd23a0 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names of the stand-in types,
// and the layouts of the stand-in types whose members are named; untouched ranges are gaps named by their offset)
class BGSExplosion;
class BGSSoundDescriptorForm;
class BGSProjectile;
class BGSTextureSet;
class BGSCollisionLayer;
class TESObjectLIGH;
class TESObjectWEAP;

// fBS2HkScaleSC, the Havok scale constant (src: PDB 1.10.155); the shared map does not name it, so it is read through its placeholder
extern const float DAT_145ad6ef8;

// src: PDB 1.10.155 (enumeration, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_HAVOK_SHAPE = 0x37
};

// src: PDB 1.10.155 (member, constructor, destructor, Enter, Leave and their parameters)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x30)
class hknpShape : public hkReferencedObject
{
public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    void* m_properties;
    uint8_t unknown028[0x8];
};

// src: PDB 1.10.155 (class, the base, the size, 0x40, and createSphereShape with its parameters)
class hknpSphereShape : public hknpShape
{
public:
    static hknpSphereShape* createSphereShape(const hkVector4f& center, float radius);

    uint8_t unknown030[0x40 - 0x30];
};

// src: PDB 1.10.155 (class, the base, the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x90)
struct BGSProjectileData
{
    unsigned int iFlags;
    float fGravity;
    float fSpeed;
    float fRange;
    TESObjectLIGH* pLight;
    TESObjectLIGH* pMuzzleFlashLight;
    float fExplosionProximity;
    float fExplosionTimer;
    BGSExplosion* pExplosionType;
    BGSSoundDescriptorForm* pActiveSoundLoop;
    float fMuzzleFlashDuration;
    float fFadeOutTime;
    float fForce;
    BGSSoundDescriptorForm* pCountdownSound;
    BGSSoundDescriptorForm* pDeactivateSound;
    TESObjectWEAP* pDefaultWeaponSource;
    float fConeSpread;
    float fCollisionRadius;
    float fLifetime;
    float fRelaunchInterval;
    BGSTextureSet* pDecalData;
    BGSCollisionLayer* pCollisionLayer;
    BGSProjectile* pVATSProjectile;
    unsigned char ucTracerFrequency;
    uint8_t unknown089[0x7];
};

// src: PDB 1.10.155 (class, the base, member, the size, 0x188)
class BGSProjectile : public TESBoundObject
{
public:
    uint8_t unknown068[0x58];
    BGSProjectileData Data;
    uint8_t unknown150[0x38];
};

// The class's static members, read through their addresses at their uses (src: PDB 1.10.155):
// Projectile::spPreCachedShape1S, spPreCachedShape2S, spPreCachedShape3S and spAtLargeCachedShapeS (the shared map does
// not name them) and the thresholds fMostCommonRadius1S, fMostCommonRadius2S and fMostCommonRadius3S (the map names
// them in a qualified global form no source can spell; declared as the class's static members the text does not
// match, measured, so they stay behind their placeholders).
extern hkRefPtr<hknpSphereShape> DAT_145ad6f18;
extern hkRefPtr<hknpSphereShape> DAT_145ad6f20;
extern hkRefPtr<hknpSphereShape> DAT_145ad6f28;
extern hkRefPtr<hknpSphereShape> DAT_145ad6f30;
extern SettingT<INISettingCollection> DAT_1437b2e98;
extern SettingT<INISettingCollection> DAT_1437b2eb0;
extern SettingT<INISettingCollection> DAT_1437b2ec8;

// src: PDB 1.10.155 (class, the base, the size, 0x270)
class Projectile : public TESObjectREFR
{
public:
    virtual hknpShape* GetCollisionShape();
};

// src: PC_PDB_2019 0x140fd23a0
hknpShape* Projectile::GetCollisionShape()
{
    float fCollisionRadius = static_cast<BGSProjectile*>(data.pObjectReference)->Data.fCollisionRadius;   // Q14: the collision radius read from the projectile base data, kept for the bytes (the PDB lists no such local); 301 B with it, 316 B with the radius read again at each use
    hknpShape* pResult;   // Q14: the shape chosen by the radius guards, kept for the bytes (the PDB lists no such local); 301 B with it, 300 B and no match without it (the early-return spellings)
    if (!(fCollisionRadius > DAT_1437b2e98.uValue.f))
        pResult = DAT_145ad6f18.val();
    else if (!(fCollisionRadius > DAT_1437b2eb0.uValue.f))
        pResult = DAT_145ad6f20.val();
    else if (!(fCollisionRadius > DAT_1437b2ec8.uValue.f))
        pResult = DAT_145ad6f28.val();
    else
    {
        if (!DAT_145ad6f30.val() || DAT_145ad6ef8 * fCollisionRadius != DAT_145ad6f30.val()->m_convexRadius)
        {
            AutoMemContext memContext(MC_HAVOK_SHAPE, false, __FILE__, __LINE__);
            DAT_145ad6f30.setAndDontIncrementRefCount(hknpSphereShape::createSphereShape(hkVector4f::getZero(), DAT_145ad6ef8 * fCollisionRadius));
        }
        pResult = DAT_145ad6f30.val();
    }
    return pResult;
}
