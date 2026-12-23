// src/f4staging/f4blk_141c70000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c79140
namespace f4m_141c79140 {
// The shared scrap heap and its one-time setup state.
extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;
// Vtable stamped on a freshly created object.  src: RTTI (??_7NiPSysSpawnModifier@@6B@)
extern "C" char DAT_142e2c568;
// Thread-local allocation-context marker at offset 0x9c0.  src: engine TLS slot
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Saves and restores the thread-local allocation context around an allocation.
struct AllocationContext {
    uint32_t previous;

    void Enter(uint32_t context) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

extern "C" void FUN_141b0f450(void* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void FUN_141c65180(void* object);

// NiPSysSpawnModifier stand-in: named fields at their offsets.
struct NiPSysSpawnModifier {
    void* vtable;      // 0x00
    uint64_t unk08;    // 0x08
    uint64_t unk10;    // 0x10
    uint64_t unk18;    // 0x18
    uint64_t unk20;    // 0x20
    uint64_t unk28;    // 0x28
    uint16_t unk30;    // 0x30
    float unk34;       // 0x34
    uint64_t unk38;    // 0x38
    uint64_t unk40;    // 0x40
    uint32_t unk48;    // 0x48
    uint32_t unk4C;    // 0x4C
};

void* FUN_141c79140()
{
    AllocationContext context;
    context.Enter(0x3e);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, false);
    if (memory) {
        FUN_141c65180(memory);
        NiPSysSpawnModifier* object = (NiPSysSpawnModifier*)memory;
        object->unk34 = 1.0f;
        object->vtable = &DAT_142e2c568;
        object->unk38 = 0x10001;
        object->unk30 = 1;
        object->unk40 = 0;
        object->unk48 = 0;
    }
    context.Leave();
    return memory;
}
}   // namespace f4m_141c79140

// @f4 0x141c79210
namespace f4m_141c79210 {
// src: PC_PDB_2019 0x141c79210
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    void* pData;
};

class NiPSysModifier
{
public:
    virtual ~NiPSysModifier();
    char pad08[0x28];
protected:
    NiPSysModifier(const BSFixedString& kName, unsigned int uiOrder) throw();
};

class NiPSysSpawnModifier : public NiPSysModifier
{
public:
    NiPSysSpawnModifier(const char* pcName, unsigned short usNumSpawnGenerations, float fPercentageSpawned,
        unsigned short usMinNumToSpawn, unsigned short usMaxNumToSpawn, float fSpawnSpeedChaos, float fSpawnDirChaos,
        float fLifeSpan, float fLifeSpanVar);
    virtual ~NiPSysSpawnModifier();

    unsigned short m_usNumSpawnGenerations; // +0x30
    float m_fPercentageSpawned;             // +0x34
    unsigned short m_usMinNumToSpawn;       // +0x38
    unsigned short m_usMaxNumToSpawn;       // +0x3a
    float m_fSpawnSpeedChaos;               // +0x3c
    float m_fSpawnDirChaos;                 // +0x40
    float m_fLifeSpan;                      // +0x44
    float m_fLifeSpanVar;                   // +0x48
};

NiPSysSpawnModifier::NiPSysSpawnModifier(const char* pcName, unsigned short usNumSpawnGenerations, float fPercentageSpawned,
    unsigned short usMinNumToSpawn, unsigned short usMaxNumToSpawn, float fSpawnSpeedChaos, float fSpawnDirChaos,
    float fLifeSpan, float fLifeSpanVar)
    : NiPSysModifier(BSFixedString(pcName), 1000), m_usNumSpawnGenerations(usNumSpawnGenerations), m_fPercentageSpawned(fPercentageSpawned),
      m_usMinNumToSpawn(usMinNumToSpawn), m_usMaxNumToSpawn(usMaxNumToSpawn), m_fSpawnSpeedChaos(fSpawnSpeedChaos),
      m_fSpawnDirChaos(fSpawnDirChaos), m_fLifeSpan(fLifeSpan), m_fLifeSpanVar(fLifeSpanVar)
{
}
}   // namespace f4m_141c79210

// @f4 0x141c792c0
namespace f4m_141c792c0 {
class NiPSysSpawnModifier;

bool FUN_141c792c0(const NiPSysSpawnModifier*)
{
    return true;
}
}   // namespace f4m_141c792c0

// @f4 0x141c79330
namespace f4m_141c79330 {
extern "C" void FUN_141c65180(void* self);
extern "C" void* DAT_142e2c568;

struct NiPSysSpawnModifier_141c79330 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint16_t unk32;
    float unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint64_t unk40;
    uint32_t unk48;
};

extern "C" NiPSysSpawnModifier_141c79330* FUN_141c79330(NiPSysSpawnModifier_141c79330* self)
{
    FUN_141c65180(self);
    self->vtable = &DAT_142e2c568;
    self->unk30 = 1;
    self->unk34 = 1.0f;
    self->unk38 = 0x00010001;
    self->unk3c = 0;
    self->unk40 = 0;
    self->unk48 = 0;
    return self;
}
}   // namespace f4m_141c79330

// @f4 0x141c79380
namespace f4m_141c79380 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c79140();

void FUN_141c79380(void)
{
    FUN_141c79140();
    return;
}
}   // namespace f4m_141c79380

// @f4 0x141c793a0
namespace f4m_141c793a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c793a0(void* apArg1, int apArg2)
{
    FUN_141c65250(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c793a0

// @f4 0x141c79400
namespace f4m_141c79400 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c2d8;

class NiPSysSpawnModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysSpawnModifier::GetRTTI() const
{
    return &DAT_145c0c2d8;
}
}   // namespace f4m_141c79400

// @f4 0x141c794f0
namespace f4m_141c794f0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x78];
	unsigned int u78;
};

struct Arg1
{
	char pad00[0x78];
	unsigned int u78;
};

void FUN_141c7f600();

void FUN_141c794f0(Object* apThis, Arg1* apArg1)
{
	FUN_141c7f600();
	unsigned int v0 = apThis->u78;
	apArg1->u78 = v0;
}
}   // namespace f4m_141c794f0

// @f4 0x141c79520
namespace f4m_141c79520 {
// NiPSysSphereEmitter::LoadBinary (vtable slot 27): loads the base volume
// emitter data, then the radius.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void FUN_141bb9fe0(NiStream* stream);
void FUN_141b8f960(NiPoint3* point, NiStream* stream);
struct NiPSysSphereEmitter
{
	char pad00[0x78];
	float radius;  // +0x78
};

void FUN_141c7f610(NiPSysSphereEmitter* self, NiStream* stream);

void FUN_141c79520(NiPSysSphereEmitter* self, NiStream* stream)
{
	FUN_141c7f610(self, stream);
	StreamRead(stream, &self->radius, 4);
}
}   // namespace f4m_141c79520

// @f4 0x141c79570
namespace f4m_141c79570 {
void FUN_141c7f640();

void FUN_141c79570(void)
{
    FUN_141c7f640();
    return;
}
}   // namespace f4m_141c79570

// @f4 0x141c79580
namespace f4m_141c79580 {
void FUN_141c7f680();

void FUN_141c79580(void)
{
    FUN_141c7f680();
    return;
}
}   // namespace f4m_141c79580

// @f4 0x141c79590
namespace f4m_141c79590 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x78.  src: reasoned name
struct Record {
    char unknown000[0x78];
    uint32_t value;

    void FUN_141c79590(File* file);
};

void FUN_141c7f690(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c79590(File* file)
{
    FUN_141c7f690(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141c79590

// @f4 0x141c796e0
namespace f4m_141c796e0 {
class NiAVObject;

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiPSysVolumeEmitter
{
public:
    virtual ~NiPSysVolumeEmitter();

protected:
    NiPSysVolumeEmitter(const char* pcName, NiAVObject* pkEmitterObj, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);

    uint8_t data[0x70];
};

class NiPSysSphereEmitter : public NiPSysVolumeEmitter
{
public:
    NiPSysSphereEmitter(const char* pcName, NiAVObject* pkEmitterObj, float fEmitterRadius, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
    virtual ~NiPSysSphereEmitter();

    float m_fEmitterRadius;
};

// src: PC_PDB_2019 0x141c796e0
NiPSysSphereEmitter::NiPSysSphereEmitter(const char* pcName, NiAVObject* pkEmitterObj, float fEmitterRadius, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar)
    : NiPSysVolumeEmitter(pcName, pkEmitterObj, fSpeed, fSpeedVar, fDeclination, fDeclinationVar, fPlanarAngle, fPlanarAngleVar, kInitialColor, fInitialRadius, fLifeSpan, fLifeSpanVar, fRadiusVar)
    , m_fEmitterRadius(fEmitterRadius)
{
}
}   // namespace f4m_141c796e0

// @f4 0x141c797d0
namespace f4m_141c797d0 {
void FUN_141c7f730();

void FUN_141c797d0(void)
{
    FUN_141c7f730();
    return;
}
}   // namespace f4m_141c797d0

// @f4 0x141c797e0
namespace f4m_141c797e0 {
// The constructor of NiPSysSphereEmitter: builds the base part, sets its own vtable and clears the 32-bit value at +0x78.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c7f930, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_141c797e0 {
public:
    Base_141c797e0() { FUN_141c7f930(); }
    virtual ~Base_141c797e0();

    void FUN_141c7f930();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
};

// src: RTTI
class NiPSysSphereEmitter : public Base_141c797e0 {
public:
    NiPSysSphereEmitter();
    virtual ~NiPSysSphereEmitter();

    uint32_t value;  // 78
};

NiPSysSphereEmitter::NiPSysSphereEmitter() : value(0)
{
}
}   // namespace f4m_141c797e0

// @f4 0x141c79a40
namespace f4m_141c79a40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c79630();

void FUN_141c79a40(void)
{
    FUN_141c79630();
    return;
}
}   // namespace f4m_141c79a40

// @f4 0x141c79a60
namespace f4m_141c79a60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c79a60(void* apArg1, int apArg2)
{
    FUN_141c65250(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c79a60

// @f4 0x141c79ac0
namespace f4m_141c79ac0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c2f0;

class NiPSysSphereEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysSphereEmitter::GetRTTI() const
{
    return &DAT_145c0c2f0;
}
}   // namespace f4m_141c79ac0

// @f4 0x141c79bc0
namespace f4m_141c79bc0 {
struct CloneContext;

struct PhysicsObject {
    uint64_t objectState[9];
    uint32_t shapeFlags;

    void FUN_141c80c40(PhysicsObject* target, CloneContext* context) const;
    void FUN_141c79bc0(PhysicsObject* target, CloneContext* context) const;
};

void PhysicsObject::FUN_141c79bc0(PhysicsObject* target, CloneContext* context) const
{
    FUN_141c80c40(target, context);
    target->shapeFlags = shapeFlags;
}
}   // namespace f4m_141c79bc0

// @f4 0x141c79bf0
namespace f4m_141c79bf0 {
// NiPSysSphericalCollider::LoadBinary (vtable slot 27): loads the base
// collider data and the collider object link, then the radius (10.0.1.19 and up).

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void FUN_141bb9fe0(NiStream* stream);
void FUN_141b8f960(NiPoint3* point, NiStream* stream);
struct NiPSysSphericalCollider
{
	char pad00[0x48];
	float radius;  // +0x48
};

void FUN_141c80cd0(NiPSysSphericalCollider* self, NiStream* stream);

void FUN_141c79bf0(NiPSysSphericalCollider* self, NiStream* stream)
{
	FUN_141c80cd0(self, stream);
	FUN_141bb9fe0(stream);
	if (stream->fileVersion >= 0x0A000113)
		StreamRead(stream, &self->radius, 4);
}
}   // namespace f4m_141c79bf0

// @f4 0x141c79c50
namespace f4m_141c79c50 {
struct Stream{void* FUN_141bba1a0();};struct Controller{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* target;void FUN_141c80d90(Stream*);void FUN_141c79c50(Stream*);};void Controller::FUN_141c79c50(Stream* stream){FUN_141c80d90(stream);target=stream->FUN_141bba1a0();}
}   // namespace f4m_141c79c50

// @f4 0x141c79c90
namespace f4m_141c79c90 {
void FUN_141c80e00();

void FUN_141c79c90(void)
{
    FUN_141c80e00();
    return;
}
}   // namespace f4m_141c79c90

// @f4 0x141c79ca0
namespace f4m_141c79ca0 {
extern "C" void FUN_141c80e50(void* self);

struct Cls_141c79ca0 {
    uint8_t unk00[0x40];
    void* unk40;
    uint8_t unk48[0x358];
};

extern "C" void FUN_141c79ca0(Cls_141c79ca0* self, void* arg)
{
    FUN_141c80e50(self);
    void** vtbl = *reinterpret_cast<void***>(arg);
    typedef void (*Fn58)(void*, void*);
    reinterpret_cast<Fn58>(vtbl[0x58 / 8])(arg, self->unk40);
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x3a0);
    void** vtbl2 = *reinterpret_cast<void***>(rbx);
    typedef uint64_t (*Fn30)(void*, void*, uint32_t);
    uint64_t result = reinterpret_cast<Fn30>(vtbl2[0x30 / 8])(rbx, reinterpret_cast<uint8_t*>(self) + 0x48, 4);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8) += result;
}
}   // namespace f4m_141c79ca0

// @f4 0x141c79d80
namespace f4m_141c79d80 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern char     DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager
{
public:
	static MemoryManager& GetSingleton() throw()
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
		return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
	}
	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state) throw();
};

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = saved; }
	int32_t saved;
};

extern const float DAT_142c48d60;  // 1.0f

class NiObject;
struct NiPSysSpawnModifier;
struct NiAVObject;
struct NiPSysSphericalCollider;

NiPSysSphericalCollider* InitializeSphericalCollider(NiPSysSphericalCollider* apCollider, float afBounce, bool abSpawnOnCollide, bool abDieOnCollide, NiPSysSpawnModifier* apSpawn, NiAVObject* apObj, float afRadius) throw();

struct NiPSysSphericalColliderFactory
{
	static NiObject* CreateObject();
};

// src: PC_PDB_2019 0x141c79d80 (NiPSysSphericalCollider::CreateObject)
NiObject* NiPSysSphericalColliderFactory::CreateObject()
{
	AllocContext context(62);
	void* mem = MemoryManager::GetSingleton().Allocate(0xE0, 0, false);
	NiObject* result = mem ? reinterpret_cast<NiObject*>(InitializeSphericalCollider(static_cast<NiPSysSphericalCollider*>(mem), DAT_142c48d60, false, false, 0, 0, DAT_142c48d60)) : 0;
	context.Restore();
	return result;
}
}   // namespace f4m_141c79d80

// @f4 0x141c79e50
namespace f4m_141c79e50 {
struct ColliderPoint {
  float x, y, z;
  ColliderPoint &operator=(const ColliderPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct ColliderRow {
  float x, y, z, w;
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  ColliderRow &operator=(const ColliderRow &p) {
    set(p.x, p.y, p.z, p.w);
    return *this;
  }
};
struct ColliderRotation {
  ColliderRow rows[3];
};
struct ColliderTransform {
  ColliderRotation rotation;
  ColliderPoint translation;
  float scale;
};
struct NiAVObject;
struct NiPSysSpawnModifier;
struct ColliderRefObject {
  const void *methods;
  unsigned refCount;
};
struct NiPSysCollider : ColliderRefObject {
  float restitution;
  bool spawnOnCollide, dieOnCollide;
  NiPSysSpawnModifier *spawnModifier;
  ColliderPoint previousPosition;
  float collisionTime;
  void *manager;
  NiPSysCollider *next;
};
struct NiPSysSphericalCollider : NiPSysCollider {
  NiAVObject *colliderObject;
  float radius, radiusSquared, worldRadius;
  ColliderPoint center;
  ColliderTransform previous, current;
};
extern const ColliderPoint DAT_145c08da0;
extern const ColliderRotation DAT_145c08e40;
extern const void *const DAT_142e2c8d8[];
extern void FUN_141c812b0(NiPSysCollider *, float, bool, bool,
                          NiPSysSpawnModifier *);
// src: RTTI identifies the spherical particle collider vtable.
NiPSysSphericalCollider *
InitializeSphericalCollider(NiPSysSphericalCollider *sphere, float bounce,
                            bool spawn, bool die, NiPSysSpawnModifier *modifier,
                            NiAVObject *object, float radius) {
  FUN_141c812b0(sphere, bounce, spawn, die, modifier);
  sphere->methods = DAT_142e2c8d8;
  sphere->colliderObject = object;
  sphere->radius = 1.0f;
  sphere->radiusSquared = 0.0f;
  sphere->worldRadius = 1.0f;
  sphere->center = DAT_145c08da0;
  sphere->previous.scale = 1.0f;
  sphere->current.scale = 1.0f;
  if (radius >= 0.0f)
    sphere->radius = radius;
  ColliderPoint invalid = {-FLT_MAX, -FLT_MAX, -FLT_MAX};
  sphere->previous.translation = sphere->current.translation = invalid;
  sphere->previous.rotation = sphere->current.rotation = DAT_145c08e40;
  sphere->previous.scale = sphere->current.scale = -FLT_MAX;
  return sphere;
}
}   // namespace f4m_141c79e50
