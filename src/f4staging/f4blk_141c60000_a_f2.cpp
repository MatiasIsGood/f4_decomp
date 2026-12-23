// src/f4staging/f4blk_141c60000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c6a2d0
namespace f4m_141c6a2d0 {
class NiPoint3;
class NiColorA;
class NiParticleSystem;

// src: PC_PDB_2019 (class and member names)
class NiParticleInfo {
public:
    uint8_t unk00[0x0c];
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    uint8_t unk18[0x20 - 0x18];
};

// src: PC_PDB_2019 (class and member names).  Reasoned: RemoveParticle is virtual slot 42.
class NiPSysData {
public:
    virtual ~NiPSysData();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void RemoveParticle(unsigned short usParticle);   // slot 42

    unsigned short GetNumParticles() const { return m_usActiveVertices; }
    NiParticleInfo* GetParticleInfo() const { return m_pkParticleInfo; }

    uint8_t unk08[0x14 - 0x08];
    unsigned short m_usActiveVertices;
    uint8_t unk16[0x90 - 0x16];
    NiParticleInfo* m_pkParticleInfo;
};

// src: PC_PDB_2019 (class and member names).  Reasoned: SpawnParticles is virtual slot 45.
class NiPSysSpawnModifier {
public:
    virtual ~NiPSysSpawnModifier();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void SpawnParticles(float fCurrentTime, float fTargetTime, unsigned short usOldIndex,
                                NiParticleSystem* pkTarget, NiPoint3* apVerts, NiColorA* apColors);   // slot 45
};

// src: PC_PDB_2019 (class and member names)
class NiPSysAgeDeathModifier {
public:
    virtual bool Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3* apNormals, NiColorA* apColors);

    uint8_t unk08[0x20 - 0x08];
    NiParticleSystem* m_pkTarget;
    uint8_t unk28[0x30 - 0x28];
    bool m_bSpawnOnDeath;
    NiPSysSpawnModifier* m_pkSpawnModifier;
};

// src: PC_PDB_2019 0x141c6a2d0
bool NiPSysAgeDeathModifier::Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3*, NiColorA* apColors)
{
    if (m_bSpawnOnDeath && m_pkSpawnModifier) {
        for (unsigned short us = pkData->GetNumParticles(); us > 0; us--) {
            const unsigned short usIndex = us - 1;
            NiParticleInfo* pkInfo = &pkData->GetParticleInfo()[usIndex];
            const float fAge = pkInfo->m_fAge + (fTime - pkInfo->m_fLastUpdate);
            pkInfo->m_fAge = fAge;
            if (fAge > pkInfo->m_fLifeSpan) {
                m_pkSpawnModifier->SpawnParticles(fTime, fTime + pkInfo->m_fLifeSpan - fAge, usIndex, m_pkTarget,
                                                  apVerts, apColors);
                pkData->RemoveParticle(usIndex);
            }
        }
    } else {
        for (unsigned short us = pkData->GetNumParticles(); us > 0; us--) {
            const unsigned short usIndex = us - 1;
            NiParticleInfo* pkInfo = &pkData->GetParticleInfo()[usIndex];
            float fDelta = fTime - pkInfo->m_fLastUpdate;
            if (fDelta < 0.0f) {
                fDelta = 0.0f;
            }
            const float fAge = pkInfo->m_fAge + fDelta;
            pkInfo->m_fAge = fAge;
            if (fAge > pkInfo->m_fLifeSpan) {
                pkData->RemoveParticle(usIndex);
            }
        }
    }
    return true;
}
}   // namespace f4m_141c6a2d0

// @f4 0x141c6a9c0
namespace f4m_141c6a9c0 {
// NiPSysBombModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the bomb object, axis, decay, strength and decay/symmetry types are the same.

struct NiObject
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30();
	virtual bool IsEqual(NiObject* other);  // slot 31
};
struct NiPSysBombModifier
{
	char pad00[0x30];
	NiObject* field30;  // +0x30
	float field38;  // +0x38
	float field3C;  // +0x3C
	float field40;  // +0x40
	float field44;  // +0x44
	float field48;  // +0x48
	uint32_t field4C;  // +0x4C
	uint32_t field50;  // +0x50
};

bool FUN_141c64ff0(NiPSysBombModifier* self, NiPSysBombModifier* other);

bool FUN_141c6a9c0(NiPSysBombModifier* self, NiPSysBombModifier* other)
{
	return FUN_141c64ff0(self, other) && !(self->field30 && !other->field30 || !self->field30 && other->field30) && (!self->field30 || !other->field30 || self->field30->IsEqual(other->field30))
		&& self->field38 == other->field38
		&& self->field3C == other->field3C
		&& self->field40 == other->field40
		&& self->field44 == other->field44
		&& self->field48 == other->field48
		&& self->field4C == other->field4C
		&& self->field50 == other->field50;
}
}   // namespace f4m_141c6a9c0
