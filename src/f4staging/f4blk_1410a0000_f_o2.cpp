// src/f4staging/f4blk_1410a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410af210
namespace f4m_1410af210 {
struct Object;
struct TESObjectREFR;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172(void*);
};

struct TESObjectREFR
{
    float m0;
    float m4;
    float m8;
};

struct StackObj60
{
    float m0;
    float m4;
    float m8;
};

struct StackObj40
{
    float m0;
    float m4;
    float m8;
};

struct StackObj50
{
    float m0;
    float m4;
    float m8;
};

extern "C" void FUN_1410aed90(void*, void*, int, float);
extern "C" void FUN_1410af320(void*, void*, void*, void*, float, float, unsigned char);

void* FUN_1410af210(void* aStartLocation, TESObjectREFR* apTarget, Object* afProjectileSpeed, float afProjectileGravity, float aeLOSLocation, int abHighArc, unsigned char apArg7)
{
    StackObj50 targetLoc;
    StackObj40 targetVelocity;
    StackObj60 tmp3;
    FUN_1410aed90(&targetLoc, afProjectileSpeed, abHighArc, afProjectileGravity);
    afProjectileSpeed->vf172(&targetVelocity);
    (&tmp3.m0)[0] = targetVelocity.m0;
    (&tmp3.m4)[0] = targetVelocity.m4;
    (&tmp3.m8)[0] = targetVelocity.m8;
    (&targetVelocity.m0)[0] = targetLoc.m0;
    (&targetVelocity.m4)[0] = targetLoc.m4;
    (&targetVelocity.m8)[0] = targetLoc.m8;
    (&targetLoc.m0)[0] = apTarget->m0;
    (&targetLoc.m4)[0] = apTarget->m4;
    (&targetLoc.m8)[0] = apTarget->m8;
    FUN_1410af320(aStartLocation, &targetLoc, &targetVelocity, &tmp3, afProjectileGravity, aeLOSLocation, apArg7);
    return aStartLocation;
}
}   // namespace f4m_1410af210

// @f4 0x1410afb60
namespace f4m_1410afb60 {
extern "C" float FUN_142936c7a(float x);

extern "C" float FUN_1410afb60(float a, float b, float c)
{
    float denom = FUN_142936c7a(b) * c;
    return a / denom;
}
}   // namespace f4m_1410afb60

// @f4 0x1410afba0
namespace f4m_1410afba0 {
// A 3D point.  src: modding community (NiPoint3)
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

struct MovementController;

struct MovingActor {
    void FUN_1410afba0(const NiPoint3& target, bool immediate);

    uint8_t unk00[0xd0];
    NiPoint3 position;
};

MovementController* FUN_140fce280(MovingActor* actor);
float FUN_140fce7d0(MovingActor* actor);
void FUN_1410afc50(MovementController* controller, const NiPoint3& from, const NiPoint3& to, bool immediate, float speed);

// Moves the actor from its position toward target at its current speed.
void MovingActor::FUN_1410afba0(const NiPoint3& target, bool immediate) {
    MovementController* controller = FUN_140fce280(this);
    NiPoint3 to = target;
    NiPoint3 from = position;
    FUN_1410afc50(controller, from, to, immediate, FUN_140fce7d0(this));
}
}   // namespace f4m_1410afba0

// @f4 0x1410afe60
namespace f4m_1410afe60 {
struct NiPoint3_1410afe60 {
	float x, y, z;
};

class Projectile_1410afe60 {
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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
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
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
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
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual void Unk3D();
	virtual void Unk3E();
	virtual void Unk3F();
	virtual void Unk40();
	virtual void Unk41();
	virtual void Unk42();
	virtual void Unk43();
	virtual void Unk44();
	virtual void Unk45();
	virtual void Unk46();
	virtual void Unk47();
	virtual void Unk48();
	virtual void Unk49();
	virtual void Unk4A();
	virtual void Unk4B();
	virtual void Unk4C();
	virtual void Unk4D();
	virtual void Unk4E();
	virtual void Unk4F();
	virtual void Unk50();
	virtual void Unk51();
	virtual void Unk52();
	virtual void Unk53();
	virtual void Unk54();
	virtual void Unk55();
	virtual void Unk56();
	virtual void Unk57();
	virtual void Unk58();
	virtual void Unk59();
	virtual void Unk5A();
	virtual void Unk5B();
	virtual void Unk5C();
	virtual void Unk5D();
	virtual void Unk5E();
	virtual void Unk5F();
	virtual void Unk60();
	virtual void Unk61();
	virtual void Unk62();
	virtual void Unk63();
	virtual void Unk64();
	virtual void Unk65();
	virtual void Unk66();
	virtual void Unk67();
	virtual void Unk68();
	virtual void Unk69();
	virtual void Unk6A();
	virtual void Unk6B();
	virtual void Unk6C();
	virtual void Unk6D();
	virtual void Unk6E();
	virtual void Unk6F();
	virtual void Unk70();
	virtual void Unk71();
	virtual void Unk72();
	virtual void Unk73();
	virtual void Unk74();
	virtual void Unk75();
	virtual void Unk76();
	virtual void Unk77();
	virtual void Unk78();
	virtual void Unk79();
	virtual void Unk7A();
	virtual void Unk7B();
	virtual void Unk7C();
	virtual void Unk7D();
	virtual void Unk7E();
	virtual void Unk7F();
	virtual void Unk80();
	virtual void Unk81();
	virtual void Unk82();
	virtual void Unk83();
	virtual void Unk84();
	virtual void Unk85();
	virtual void Unk86();
	virtual void Unk87();
	virtual void Unk88();
	virtual void Unk89();
	virtual void Unk8A();
	virtual void Unk8B();
	virtual void Unk8C();
	virtual void Unk8D();
	virtual void Unk8E();
	virtual void Unk8F();
	virtual void Unk90();
	virtual void Unk91();
	virtual void Unk92();
	virtual void Unk93();
	virtual void Unk94();
	virtual void Unk95();
	virtual void Unk96();
	virtual void Unk97();
	virtual void Unk98();
	virtual void Unk99();
	virtual void Unk9A();
	virtual void Unk9B();
	virtual void Unk9C();
	virtual void Unk9D();
	virtual void Unk9E();
	virtual void Unk9F();
	virtual void UnkA0();
	virtual void UnkA1();
	virtual void UnkA2();
	virtual void UnkA3();
	virtual void UnkA4();
	virtual void UnkA5();
	virtual void UnkA6();
	virtual void UnkA7();
	virtual void UnkA8();
	virtual void UnkA9();
	virtual void UnkAA();
	virtual void UnkAB();
	virtual NiPoint3_1410afe60 GetVelocity() const;
	virtual void UnkAD();
	virtual void UnkAE();
	virtual void UnkAF();
	virtual void UnkB0();
	virtual void UnkB1();
	virtual void UnkB2();
	virtual void UnkB3();
	virtual void UnkB4();
	virtual void UnkB5();
	virtual void UnkB6();
	virtual void UnkB7();
	virtual void UnkB8();
	virtual void UnkB9();
	virtual void UnkBA();
	virtual void UnkBB();
	virtual void UnkBC();
	virtual void UnkBD();
	virtual void UnkBE();
	virtual void UnkBF();
	virtual void UnkC0();
	virtual void UnkC1();
	virtual void UnkC2();
	virtual void UnkC3();
	virtual void UnkC4();
	virtual void UnkC5();
	virtual void UnkC6();
	virtual void UnkC7();
	virtual void UnkC8();
	virtual void UnkC9();
	virtual void UnkCA();
	virtual void UnkCB();
	virtual void UnkCC();
	virtual void UnkCD();
	virtual void UnkCE();
	virtual void UnkCF();
	virtual void UnkD0();
	virtual void UnkD1();
	virtual void UnkD2();
	virtual void UnkD3();
	virtual void UnkD4();
	virtual void UnkD5();
	virtual void UnkD6();
	virtual void UnkD7();
	virtual void UnkD8();
	virtual float GetGravity() const;
	char pad0[0xd0 - sizeof(void*)];
	NiPoint3_1410afe60 position;
};

extern float DAT_145ad87c0;

// addr: 0x1410afe60
// src: reasoned from PC_PDB_2019 0x1410afe60, CombatUtilities CalculateProjectileTrajectory
void FUN_1410afe60(const Projectile_1410afe60& arProjectile, float afTime, NiPoint3_1410afe60& arTrajectoryLocation)
{
	NiPoint3_1410afe60 projectileVelocity = arProjectile.GetVelocity();
	float fGravity = arProjectile.GetGravity();

	float fZ = projectileVelocity.z * afTime + arProjectile.position.z;
	float fY = projectileVelocity.y * afTime + arProjectile.position.y;
	float fX = projectileVelocity.x * afTime + arProjectile.position.x;
	NiPoint3_1410afe60 location;
	location.x = fX;
	location.y = fY;
	location.z = fZ;
	arTrajectoryLocation = location;

	float fDrop = 0.0f;
	if (fGravity > 0.0f) {
		fGravity = fGravity * 0.5f * DAT_145ad87c0;
		float fDeltaX = arProjectile.position.x - location.x;
		float fDeltaY = arProjectile.position.y - location.y;
		fDrop = (fDeltaX * fDeltaX + fDeltaY * fDeltaY) * fGravity / (projectileVelocity.x * projectileVelocity.x + projectileVelocity.y * projectileVelocity.y);
	}
	arTrajectoryLocation.z = location.z - fDrop;
}
}   // namespace f4m_1410afe60
